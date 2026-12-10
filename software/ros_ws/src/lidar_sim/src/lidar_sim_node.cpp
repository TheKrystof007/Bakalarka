#include <chrono>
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

    RCLCPP_INFO(this->get_logger(), "Simulace prekazky bezi v prostoru (uav1/fixed_origin).");
  }

private:
  void timer_callback()
  {
    visualization_msgs::msg::Marker marker;

    // 1. ZMĚNA: Pevný souřadnicový systém světa místo těla dronu
    marker.header.frame_id = "uav1/fixed_origin";
    marker.header.stamp = this->get_clock()->now();

    // 2. Identifikace a typ markeru
    marker.ns = "vl53l9cx_sim";
    marker.id = 0;
    marker.type = visualization_msgs::msg::Marker::POINTS;
    marker.action = visualization_msgs::msg::Marker::ADD;

    // 3. Životnost markeru (0.2 s)
    marker.lifetime = rclcpp::Duration::from_seconds(0.2);

    // 4. Velikost bodu v metrech (20 cm)
    marker.scale.x = 0.2;
    marker.scale.y = 0.2;

    // 5. Barva (červená, neprůhledná)
    marker.color.r = 1.0f;
    marker.color.g = 0.0f;
    marker.color.b = 0.0f;
    marker.color.a = 1.0f;

    // 6. ZMĚNA: Souřadnice pevné překážky ve světě (uav1/fixed_origin)
    // Dron je na [5.0, 5.0, 2.0], překážku dáme např. na [5.0, 8.0, 2.0] (3 metry od něj)
    geometry_msgs::msg::Point p;
    p.x = 5.0;
    p.y = 8.0;
    p.z = 2.0;
    marker.points.push_back(p);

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