#include <algorithm>
#include <chrono>
#include <cmath>
#include <memory>
#include <vector>

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include "sensor_msgs/msg/point_cloud2.hpp"
#include "sensor_msgs/point_cloud2_iterator.hpp"
#include "visualization_msgs/msg/marker_array.hpp"
#include "tf2/exceptions.h"
#include "tf2/LinearMath/Matrix3x3.h"
#include "tf2/LinearMath/Quaternion.h"
#include "tf2/LinearMath/Vector3.h"
#include "tf2_ros/buffer.h"
#include "tf2_ros/transform_listener.h"

using namespace std::chrono_literals;

// Struktura pro jeden strom (válec + koule)
struct Tree
{
  double x;
  double y;
  double trunk_radius;
  double trunk_height;
  double crown_center_z;
  double crown_radius;
};

// Struktura pro jednu zeď / kvádr (střed a rozměry v osách X, Y, Z)
struct Wall
{
  double x;
  double y;
  double z;
  double size_x;
  double size_y;
  double size_z;
};

class LidarSimNode : public rclcpp::Node
{
public:
  LidarSimNode() : Node("lidar_sim_node")
  {
    // 1. Definice překážek ve světě (uav1/fixed_origin)
    add_tree(12.0, 6.0, 0.3, 2.5, 3.2, 1.0);

    // Příklad zdi (střed [x, y, z], rozměry [size_x, size_y, size_z]):
    add_wall(10.0, 0.0, 1.5, 0.3, 6.0, 3.0);

    // 2. Publishery
    cloud_pub_ = this->create_publisher<sensor_msgs::msg::PointCloud2>(
      "/uav1/lidar_sim/points", 10);

    obstacle_pub_ = this->create_publisher<visualization_msgs::msg::MarkerArray>(
      "/uav1/lidar_sim/obstacle_marker", 10);

    // 3. TF2 listener pro polohu a orientaci dronu
    tf_buffer_ = std::make_shared<tf2_ros::Buffer>(this->get_clock());
    tf_listener_ = std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);

    // 4. Časovač (10 Hz)
    timer_ = this->create_wall_timer(
      100ms, std::bind(&LidarSimNode::timer_callback, this));

    RCLCPP_INFO(
      this->get_logger(),
      "LidarSimNode bezi (%zu stromu, %zu zdi).",
      trees_.size(), walls_.size());
  }

private:
  // Přidá jeden strom do seznamu překážek
  void add_tree(
    double x, double y,
    double trunk_radius, double trunk_height,
    double crown_center_z, double crown_radius)
  {
    trees_.push_back({x, y, trunk_radius, trunk_height, crown_center_z, crown_radius});
  }

  // Přidá jednu zeď (kvádr) do seznamu překážek
  void add_wall(
    double x, double y, double z,
    double size_x, double size_y, double size_z)
  {
    walls_.push_back({x, y, z, size_x, size_y, size_z});
  }

  // Průsečík paprsku (orig + t*dir) s koulí. Vrací true a nejbližší t > 0.
  bool intersect_sphere(
    const tf2::Vector3 & orig,
    const tf2::Vector3 & dir,
    const tf2::Vector3 & center,
    const double radius,
    double & t_out) const
  {
    const tf2::Vector3 oc = orig - center;
    const double b = oc.dot(dir);
    const double c = oc.dot(oc) - radius * radius;
    const double disc = b * b - c;
    if (disc < 0.0) {
      return false;
    }
    const double sqrt_d = std::sqrt(disc);
    double t = -b - sqrt_d;
    if (t < 0.0) {
      t = -b + sqrt_d;
    }
    if (t < 0.0) {
      return false;
    }
    t_out = t;
    return true;
  }

  // Průsečík paprsku se svislým válcem oříznutým na výšku [z_min, z_max].
  bool intersect_cylinder(
    const tf2::Vector3 & orig,
    const tf2::Vector3 & dir,
    const double cx,
    const double cy,
    const double radius,
    const double z_min,
    const double z_max,
    double & t_out) const
  {
    const double ox = orig.x() - cx;
    const double oy = orig.y() - cy;
    const double dx = dir.x();
    const double dy = dir.y();

    const double a = dx * dx + dy * dy;
    if (a < 1e-8) {
      return false;
    }
    const double b = 2.0 * (ox * dx + oy * dy);
    const double c = ox * ox + oy * oy - radius * radius;
    const double disc = b * b - 4.0 * a * c;
    if (disc < 0.0) {
      return false;
    }

    const double sqrt_d = std::sqrt(disc);
    const double t1 = (-b - sqrt_d) / (2.0 * a);
    const double t2 = (-b + sqrt_d) / (2.0 * a);

    for (double t : {t1, t2}) {
      if (t > 0.0) {
        const double z = orig.z() + t * dir.z();
        if (z >= z_min && z <= z_max) {
          t_out = t;
          return true;
        }
      }
    }
    return false;
  }

  // Průsečík paprsku s kvádrem (zeď) zarovnaným s osami X, Y, Z (Slab method).
  bool intersect_box(
    const tf2::Vector3 & orig,
    const tf2::Vector3 & dir,
    const Wall & wall,
    double & t_out) const
  {
    const double min_b[3] = {
      wall.x - wall.size_x * 0.5,
      wall.y - wall.size_y * 0.5,
      wall.z - wall.size_z * 0.5
    };
    const double max_b[3] = {
      wall.x + wall.size_x * 0.5,
      wall.y + wall.size_y * 0.5,
      wall.z + wall.size_z * 0.5
    };
    const double o[3] = {orig.x(), orig.y(), orig.z()};
    const double d[3] = {dir.x(), dir.y(), dir.z()};

    double t_min = 0.0;
    double t_max = 1e9;

    for (int i = 0; i < 3; ++i) {
      if (std::abs(d[i]) < 1e-8) {
        // Paprsek je rovnoběžný s osou – pokud leží mimo hranice zdi, neprotne ji
        if (o[i] < min_b[i] || o[i] > max_b[i]) {
          return false;
        }
      } else {
        const double inv_d = 1.0 / d[i];
        double t1 = (min_b[i] - o[i]) * inv_d;
        double t2 = (max_b[i] - o[i]) * inv_d;
        if (t1 > t2) {
          std::swap(t1, t2);
        }
        t_min = std::max(t_min, t1);
        t_max = std::min(t_max, t2);
        if (t_min > t_max) {
          return false;
        }
      }
    }

    if (t_min <= 0.0) {
      return false;
    }
    t_out = t_min;
    return true;
  }

  // Pošle průhlednou vizualizaci všech stromů a zdí jako MarkerArray
  void publish_obstacles(const rclcpp::Time & now)
  {
    visualization_msgs::msg::MarkerArray marker_array;
    int id = 0;

    // 1. Stromy
    for (const auto & tree : trees_) {
      // Kmen (průhledný hnědý válec)
      visualization_msgs::msg::Marker trunk;
      trunk.header.frame_id = "uav1/fixed_origin";
      trunk.header.stamp = now;
      trunk.ns = "tree_obstacle";
      trunk.id = id++;
      trunk.type = visualization_msgs::msg::Marker::CYLINDER;
      trunk.action = visualization_msgs::msg::Marker::ADD;
      trunk.pose.position.x = tree.x;
      trunk.pose.position.y = tree.y;
      trunk.pose.position.z = tree.trunk_height * 0.5;
      trunk.pose.orientation.w = 1.0;
      trunk.scale.x = tree.trunk_radius * 2.0;
      trunk.scale.y = tree.trunk_radius * 2.0;
      trunk.scale.z = tree.trunk_height;
      trunk.color.r = 0.4f;
      trunk.color.g = 0.25f;
      trunk.color.b = 0.1f;
      trunk.color.a = 0.35f;
      trunk.lifetime = rclcpp::Duration::from_seconds(0.5);
      marker_array.markers.push_back(trunk);

      // Koruna (průhledná zelená koule)
      visualization_msgs::msg::Marker crown;
      crown.header.frame_id = "uav1/fixed_origin";
      crown.header.stamp = now;
      crown.ns = "tree_obstacle";
      crown.id = id++;
      crown.type = visualization_msgs::msg::Marker::SPHERE;
      crown.action = visualization_msgs::msg::Marker::ADD;
      crown.pose.position.x = tree.x;
      crown.pose.position.y = tree.y;
      crown.pose.position.z = tree.crown_center_z;
      crown.pose.orientation.w = 1.0;
      crown.scale.x = tree.crown_radius * 2.0;
      crown.scale.y = tree.crown_radius * 2.0;
      crown.scale.z = tree.crown_radius * 2.0;
      crown.color.r = 0.1f;
      crown.color.g = 0.8f;
      crown.color.b = 0.1f;
      crown.color.a = 0.3f;
      crown.lifetime = rclcpp::Duration::from_seconds(0.5);
      marker_array.markers.push_back(crown);
    }

    // 2. Zdi (průhledné šedé kvádry)
    for (const auto & wall : walls_) {
      visualization_msgs::msg::Marker w;
      w.header.frame_id = "uav1/fixed_origin";
      w.header.stamp = now;
      w.ns = "wall_obstacle";
      w.id = id++;
      w.type = visualization_msgs::msg::Marker::CUBE;
      w.action = visualization_msgs::msg::Marker::ADD;
      w.pose.position.x = wall.x;
      w.pose.position.y = wall.y;
      w.pose.position.z = wall.z;
      w.pose.orientation.w = 1.0;
      w.scale.x = wall.size_x;
      w.scale.y = wall.size_y;
      w.scale.z = wall.size_z;
      w.color.r = 1.0f;
      w.color.g = 0.5f;
      w.color.b = 0.0f;
      w.color.a = 0.35f;
      w.lifetime = rclcpp::Duration::from_seconds(0.5);
      marker_array.markers.push_back(w);
    }

    obstacle_pub_->publish(marker_array);
  }

  // Zkontroluje zorné pole dronu (raycasting 54x42) proti všem stromům i zdím
  std::vector<tf2::Vector3> raycast_obstacles(
    const tf2::Vector3 & drone_pos,
    const tf2::Matrix3x3 & drone_rot) const
  {
    const int res_x = 54;   // horizontální zóny
    const int res_y = 42;   // vertikální zóny
    const double min_range = 0.05;
    const double max_range = 8.8;
    const double half_hfov = (55.0 * 0.5) * M_PI / 180.0;
    const double half_vfov = (42.0 * 0.5) * M_PI / 180.0;

    std::vector<tf2::Vector3> visible_pts;
    visible_pts.reserve(res_x * res_y);

    for (int iy = 0; iy < res_y; ++iy) {
      const double v = (static_cast<double>(iy) / (res_y - 1)) * 2.0 - 1.0;
      const double pitch = v * half_vfov;

      for (int ix = 0; ix < res_x; ++ix) {
        const double u = (static_cast<double>(ix) / (res_x - 1)) * 2.0 - 1.0;
        const double yaw = u * half_hfov;

        // Směr paprsku v lokálních souřadnicích dronu (+X dopředu, +Y vlevo, +Z nahoru)
        const tf2::Vector3 dir_local(
          std::cos(pitch) * std::cos(yaw),
          std::cos(pitch) * std::sin(yaw),
          std::sin(pitch));

        // Otočení paprsku do světa (uav1/fixed_origin)
        const tf2::Vector3 dir_world = (drone_rot * dir_local).normalized();

        double best_t = max_range + 1.0;
        double t_hit = 0.0;

        // Test paprsku proti všem stromům
        for (const auto & tree : trees_) {
          const tf2::Vector3 crown_center(tree.x, tree.y, tree.crown_center_z);

          if (intersect_sphere(drone_pos, dir_world, crown_center, tree.crown_radius, t_hit)) {
            if (t_hit >= min_range && t_hit < best_t) {
              best_t = t_hit;
            }
          }

          if (intersect_cylinder(
                drone_pos, dir_world, tree.x, tree.y,
                tree.trunk_radius, 0.0, tree.trunk_height, t_hit))
          {
            if (t_hit >= min_range && t_hit < best_t) {
              best_t = t_hit;
            }
          }
        }

        // Test paprsku proti všem zdím
        for (const auto & wall : walls_) {
          if (intersect_box(drone_pos, dir_world, wall, t_hit)) {
            if (t_hit >= min_range && t_hit < best_t) {
              best_t = t_hit;
            }
          }
        }

        if (best_t <= max_range) {
          visible_pts.push_back(drone_pos + best_t * dir_world);
        }
      }
    }

    return visible_pts;
  }

  // Zabalí body do PointCloud2 a odešle je
  void publish_pointcloud(
    const std::vector<tf2::Vector3> & pts,
    const rclcpp::Time & now)
  {
    sensor_msgs::msg::PointCloud2 cloud;
    cloud.header.frame_id = "uav1/fixed_origin";
    cloud.header.stamp = now;

    sensor_msgs::PointCloud2Modifier modifier(cloud);
    modifier.setPointCloud2FieldsByString(1, "xyz");
    modifier.resize(pts.size());

    sensor_msgs::PointCloud2Iterator<float> iter_x(cloud, "x");
    sensor_msgs::PointCloud2Iterator<float> iter_y(cloud, "y");
    sensor_msgs::PointCloud2Iterator<float> iter_z(cloud, "z");
    

    for (const auto & pt : pts) {
      *iter_x = static_cast<float>(pt.x());
      *iter_y = static_cast<float>(pt.y());
      *iter_z = static_cast<float>(pt.z());
      ++iter_x;
      ++iter_y;
      ++iter_z;
    }

    cloud_pub_->publish(cloud);
  }

  // Hlavní smyčka volaná každých 100 ms
  void timer_callback()
  {
    const auto now = this->get_clock()->now();

    // 1. Vykresli všechny překážky
    publish_obstacles(now);

    // 2. Získej polohu a otočení dronu z TF2
    geometry_msgs::msg::TransformStamped tf;
    try {
      tf = tf_buffer_->lookupTransform(
        "uav1/fixed_origin", "uav1/fcu", tf2::TimePointZero);
    } catch (const tf2::TransformException &) {
      return;
    }

    const tf2::Vector3 drone_pos(
      tf.transform.translation.x,
      tf.transform.translation.y,
      tf.transform.translation.z);
    const tf2::Quaternion q(
      tf.transform.rotation.x,
      tf.transform.rotation.y,
      tf.transform.rotation.z,
      tf.transform.rotation.w);
    const tf2::Matrix3x3 drone_rot(q);

    // 3. Proveď raycasting a pošli výsledek jako PointCloud2
    const auto visible_pts = raycast_obstacles(drone_pos, drone_rot);
    publish_pointcloud(visible_pts, now);
  }

  std::vector<Tree> trees_;
  std::vector<Wall> walls_;
  rclcpp::Publisher<sensor_msgs::msg::PointCloud2>::SharedPtr cloud_pub_;
  rclcpp::Publisher<visualization_msgs::msg::MarkerArray>::SharedPtr obstacle_pub_;
  std::shared_ptr<tf2_ros::Buffer> tf_buffer_;
  std::shared_ptr<tf2_ros::TransformListener> tf_listener_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<LidarSimNode>());
  rclcpp::shutdown();
  return 0;
}