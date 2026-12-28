#pragma once

#include <algorithm>
#include <cmath>
#include <Eigen/Dense>
#include <sensor_msgs/msg/point_cloud2.hpp>
#include <sensor_msgs/point_cloud2_iterator.hpp>

namespace safety_filter
{

inline Eigen::Vector3d computeSafeForce(
    const Eigen::Vector3d &f_desired,                   // původní síla z kontroléru [N]
    const Eigen::Vector3d &uav_pos,                     // aktuální poloha dronu (Op) [m]
    const Eigen::Vector3d &uav_vel,                     // aktuální rychlost dronu (Ov) [m/s]
    const sensor_msgs::msg::PointCloud2 &cloud,         // body překážek z PointCloud2 (uav1/fixed_origin)
    const double total_mass,                            // celková hmotnost dronu [kg]
    const double stop_distance = 1.5,                   // minimální bezpečná vzdálenost [m]
    const double max_decel     = 2.0,                   // maximální brzdné zpomalení [m/s^2]
    const double brake_gain    = 3.5)                   // síla brzdění (tlumení rychlosti)
{
  if (cloud.width * cloud.height == 0 || cloud.data.empty()) {
    return f_desired;
  }

  // 1. Najdeme nejbližší nebezpečný bod před dronem
  double min_dist = 1e9;
  Eigen::Vector3d closest_dir = Eigen::Vector3d::Zero();
  bool threat_found = false;

  sensor_msgs::PointCloud2ConstIterator<float> iter_x(cloud, "x");
  sensor_msgs::PointCloud2ConstIterator<float> iter_y(cloud, "y");
  sensor_msgs::PointCloud2ConstIterator<float> iter_z(cloud, "z");

  for (; iter_x != iter_x.end(); ++iter_x, ++iter_y, ++iter_z) {
    if (!std::isfinite(*iter_x) || !std::isfinite(*iter_y) || !std::isfinite(*iter_z)) {
      continue;
    }

    const Eigen::Vector3d pt(*iter_x, *iter_y, *iter_z);
    const Eigen::Vector3d diff = pt - uav_pos;
    const double dist = diff.norm();

    if (dist < 1e-3) {
      continue;
    }

    const Eigen::Vector3d dir = diff / dist;  // jednotkový vektor OD dronu K překážce

    // Rychlost dronu směrem k tomuto bodu (> 0 znamená, že se přibližujeme)
    const double vel_toward = uav_vel.dot(dir);

    // Dynamická brzdná dráha podle aktuální rychlosti: d_brake = v^2 / (2 * a_max)
    const double dyn_stop_dist = stop_distance + (vel_toward > 0.0 ? (vel_toward * vel_toward) / (2.0 * max_decel) : 0.0);

    if (dist < dyn_stop_dist && dist < min_dist) {
      min_dist = dist;
      closest_dir = dir;
      threat_found = true;
    }
  }

  if (!threat_found) {
    return f_desired;
  }

  // 2. Upravíme pouze složku síly mířící K překážce (svislý tah a únik stranou zůstanou nedotčené)
  Eigen::Vector3d f_safe = f_desired;

  const double f_toward = f_safe.dot(closest_dir);
  if (f_toward > 0.0) {
    // Odstraníme sílu, která by dron dál tlačila do překážky
    f_safe -= f_toward * closest_dir;
  }

  const double v_toward = uav_vel.dot(closest_dir);
  if (v_toward > 0.0) {
    // Přidáme brzdnou sílu proti směru pohybu do překážky: F = -m * k * v
    f_safe -= (total_mass * brake_gain * v_toward) * closest_dir;
  }

  return f_safe;
}

} // namespace safety_filter