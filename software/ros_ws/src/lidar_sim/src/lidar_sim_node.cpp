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
    // Vytvoření publisheru na topic /uav1/lidar_sim/marker
    publisher_ = this->create_publisher<visualization_msgs::msg::Marker>(
      "/uav1/lidar_sim/marker", 10);

    // Časovač spouštějící publikování každých 100 ms (10 Hz)
    timer_ = this->create_wall_timer(
      100ms, std::bind(&LidarSimNode::timer_callback, this));

    RCLCPP_INFO(this->get_logger(), "Simulace LiDARu bezi. Publikuji bod na /uav1/lidar_sim/marker");
  }

private:
  void timer_callback()
  {
    visualization_msgs::msg::Marker marker;

    // 1. Hlavička: souřadnicový systém dronu (X = dopředu, Y = doleva, Z = nahoru)
    // Pokud chceš bod pevně ukotvený v prostoru místnosti místo před dronem, použij "uav1/world_origin"
    marker.header.frame_id = "uav1/fcu";
    marker.header.stamp = this->get_clock()->now();

    // 2. Identifikace a typ markeru (POINTS = mračno bodů)
    marker.ns = "vl53l9cx_sim";
    marker.id = 0;
    marker.type = visualization_msgs::msg::Marker::POINTS;
    marker.action = visualization_msgs::msg::Marker::ADD;

    // 3. Velikost bodu v metrech (0.15 m = 15 cm, aby byl v RViz dobře vidět)
    marker.scale.x = 0.15;
    marker.scale.y = 0.15;

    // 4. Barva bodu (červená, neprůhledná)
    marker.color.r = 1.0f;
    marker.color.g = 0.0f;
    marker.color.b = 0.0f;
    marker.color.a = 1.0f;

    // 5. Souřadnice jednoho bodu v prostoru (2 metry před dronem)
    geometry_msgs::msg::Point p;
    p.x = 2.0;
    p.y = 0.0;
    p.z = 0.0;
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
