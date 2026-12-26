#include <chrono>
#include <cmath>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "visualization_msgs/msg/marker.hpp"
#include "geometry_msgs/msg/point.hpp"

using namespace std::chrono_literals;

class LidarSimNode : public rclcpp::Node
{
public:
  LidarSimNode() : Node("lidar_sim_node")
  {
    publisher_ = this->create_publisher<visualization_msgs::msg::Marker>(
      "/uav1/lidar_sim/marker", 10);

    timer_ = this->create_wall_timer(
      100ms, std::bind(&LidarSimNode::timer_callback, this));

    RCLCPP_INFO(this->get_logger(), "Simulace prekazky (strom) bezi v prostoru (uav1/fixed_origin).");
  }

private:
  void timer_callback()
  {
    visualization_msgs::msg::Marker marker;

    // 1. Pevný souřadnicový systém světa
    marker.header.frame_id = "uav1/fixed_origin";
    marker.header.stamp = this->get_clock()->now();

    // 2. Identifikace a typ markeru
    marker.ns = "vl53l9cx_sim";
    marker.id = 0;
    marker.type = visualization_msgs::msg::Marker::POINTS;
    marker.action = visualization_msgs::msg::Marker::ADD;

    // 3. Životnost markeru (0.2 s)
    marker.lifetime = rclcpp::Duration::from_seconds(0.2);

    // 4. Velikost bodu v metrech (10 cm pro čitelný tvar stromu)
    marker.scale.x = 0.1;
    marker.scale.y = 0.1;

    // 5. Barva (červená, neprůhledná)
    marker.color.r = 1.0f;
    marker.color.g = 0.0f;
    marker.color.b = 0.0f;
    marker.color.a = 1.0f;

    // 6. Souřadnice stromu ve světě (uav1/fixed_origin)
    const double tree_x = 20.0;
    const double tree_y = 18.0;

    // Kmen (válec: z = 0.0 až 2.5 m, poloměr = 0.3 m)
    const double trunk_radius = 0.3;
    const double trunk_height = 2.5;
    for (double z = 0.0; z <= trunk_height; z += 0.25) {
      for (double angle = 0.0; angle < 2.0 * M_PI; angle += M_PI / 4.0) {
        geometry_msgs::msg::Point p;
        p.x = tree_x + trunk_radius * std::cos(angle);
        p.y = tree_y + trunk_radius * std::sin(angle);
        p.z = z;
        marker.points.push_back(p);
      }
    }

    // Koruna (koule: střed z = 3.2 m, poloměr = 1.0 m)
    const double crown_center_z = 3.2;
    const double crown_radius = 1.0;
    for (double theta = 0.0; theta <= M_PI; theta += M_PI / 6.0) {
      for (double phi = 0.0; phi < 2.0 * M_PI; phi += M_PI / 6.0) {
        geometry_msgs::msg::Point p;
        p.x = tree_x + crown_radius * std::sin(theta) * std::cos(phi);
        p.y = tree_y + crown_radius * std::sin(theta) * std::sin(phi);
        p.z = crown_center_z + crown_radius * std::cos(theta);
        marker.points.push_back(p);
      }
    }

    publisher_->publish(marker);
  }

  rclcpp::Publisher<visualization_msgs::msg::Marker>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<LidarSimNode>());
  rclcpp::shutdown();
  return 0;
}