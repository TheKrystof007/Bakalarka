#pragma once

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

#include <Eigen/Dense>
#include <sensor_msgs/msg/point_cloud2.hpp>
#include <sensor_msgs/point_cloud2_iterator.hpp>

namespace safety_filter
{

namespace detail
{

struct VoxelKey
{
  int32_t x;
  int32_t y;
  int32_t z;

  bool operator==(const VoxelKey &other) const noexcept
  {
    return x == other.x && y == other.y && z == other.z;
  }
};

struct VoxelKeyHash
{
  std::size_t operator()(const VoxelKey &k) const noexcept
  {
    std::size_t seed = 0;
    seed ^= std::hash<int32_t>{}(k.x) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
    seed ^= std::hash<int32_t>{}(k.y) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
    seed ^= std::hash<int32_t>{}(k.z) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
    return seed;
  }
};

struct BufferedPoint
{
  Eigen::Vector3d pos;
  double last_seen;
  int count;
};

struct Constraint
{
  Eigen::Vector3d n;      // jednotková normála poloprostoru: n^T * a >= b
  double b;               // pravá strana nerovnosti
  Eigen::Vector3d n_obs;  // jednotkový vektor od dronu k bodu překážky
  double dist;            // vzdálenost k bodu [m]
  double margin;          // n^T * a_des - b (< 0 znamená porušení)
};

inline bool hasXYZFields(const sensor_msgs::msg::PointCloud2 &cloud)
{
  bool has_x = false;
  bool has_y = false;
  bool has_z = false;

  for (const auto &field : cloud.fields) {
    if (field.name == "x") {
      has_x = true;
    } else if (field.name == "y") {
      has_y = true;
    } else if (field.name == "z") {
      has_z = true;
    }
  }
  return has_x && has_y && has_z;
}

class ObstacleBuffer
{
public:
  std::vector<Eigen::Vector3d> updateAndGet(
      const sensor_msgs::msg::PointCloud2 &cloud,
      const Eigen::Vector3d &uav_pos,
      const double merge_size,
      const double buffer_ttl,
      const double max_buf_dist,
      const std::size_t max_points = 300)
  {
    std::lock_guard<std::mutex> lock(mutex_);

    const double safe_merge = std::max(merge_size, 0.05);
    if (std::abs(safe_merge - last_merge_size_) > 1e-6) {
      voxels_.clear();
      last_merge_size_ = safe_merge;
    }

    // Čas ze zprávy (sim_time / ROS čas); pokud není vyplněný, použij steady_clock
    double now_sec = static_cast<double>(cloud.header.stamp.sec)
                   + static_cast<double>(cloud.header.stamp.nanosec) * 1e-9;
    bool using_msg_stamp = (now_sec > 0.0);

    if (!using_msg_stamp) {
      const auto tp = std::chrono::steady_clock::now().time_since_epoch();
      now_sec = std::chrono::duration<double>(tp).count();
    }

    // Detekce restartu simulace / skoku času zpět
    if (has_last_stamp_ && using_msg_stamp && now_sec < last_stamp_sec_ - 0.5) {
      voxels_.clear();
    }

    const bool is_new_cloud = !has_last_stamp_ || !using_msg_stamp || (now_sec > last_stamp_sec_ + 1e-6);

    if (is_new_cloud) {
      last_stamp_sec_ = now_sec;
      has_last_stamp_ = true;

      // 1. Vložení nových bodů a jejich sloučení do voxelů o hraně merge_size
      const bool valid_cloud = !cloud.data.empty()
                            && cloud.width > 0
                            && cloud.height > 0
                            && hasXYZFields(cloud);

      if (valid_cloud) {
        sensor_msgs::PointCloud2ConstIterator<float> iter_x(cloud, "x");
        sensor_msgs::PointCloud2ConstIterator<float> iter_y(cloud, "y");
        sensor_msgs::PointCloud2ConstIterator<float> iter_z(cloud, "z");

        for (; iter_x != iter_x.end(); ++iter_x, ++iter_y, ++iter_z) {
          const float px = *iter_x;
          const float py = *iter_y;
          const float pz = *iter_z;

          if (!std::isfinite(px) || !std::isfinite(py) || !std::isfinite(pz)) {
            continue;
          }

          const Eigen::Vector3d pt(px, py, pz);
          const double dist = (pt - uav_pos).norm();

          // Ignorujeme body mimo rozsah bufferu a pod min. dosahem senzoru (5 cm)
          if (dist < 0.05 || dist > max_buf_dist) {
            continue;
          }

          const VoxelKey key{
            static_cast<int32_t>(std::floor(pt.x() / safe_merge)),
            static_cast<int32_t>(std::floor(pt.y() / safe_merge)),
            static_cast<int32_t>(std::floor(pt.z() / safe_merge))
          };

          auto it = voxels_.find(key);
          if (it != voxels_.end()) {
            // Sloučení blízkých bodů: klouzavý průměr s váhou omezenou na 10
            const double w = static_cast<double>(std::min(it->second.count, 10));
            it->second.pos = (it->second.pos * w + pt) / (w + 1.0);
            it->second.count = std::min(it->second.count + 1, 10);
            it->second.last_seen = now_sec;
          } else {
            voxels_.emplace(key, BufferedPoint{pt, now_sec, 1});
          }
        }
      }

      // 2. Odstranění přestárlých nebo příliš vzdálených bodů (hystereze +0.5 m)
      const double evict_dist = max_buf_dist + 0.5;
      for (auto it = voxels_.begin(); it != voxels_.end(); ) {
        const bool expired = (now_sec - it->second.last_seen) > buffer_ttl;
        const bool too_far = (it->second.pos - uav_pos).norm() > evict_dist;
        if (expired || too_far) {
          it = voxels_.erase(it);
        } else {
          ++it;
        }
      }

      // 3. Omezení maximální velikosti bufferu (ponecháme nejbližší body k dronu)
      if (voxels_.size() > max_points) {
        std::vector<std::pair<double, VoxelKey>> entries;
        entries.reserve(voxels_.size());
        for (const auto &kv : voxels_) {
          entries.emplace_back((kv.second.pos - uav_pos).squaredNorm(), kv.first);
        }
        std::sort(entries.begin(), entries.end(),
                  [](const auto &a, const auto &b) { return a.first < b.first; });
        for (std::size_t i = max_points; i < entries.size(); ++i) {
          voxels_.erase(entries[i].second);
        }
      }
    }

    std::vector<Eigen::Vector3d> pts;
    pts.reserve(voxels_.size());
    for (const auto &kv : voxels_) {
      pts.push_back(kv.second.pos);
    }
    return pts;
  }

private:
  std::mutex mutex_;
  std::unordered_map<VoxelKey, BufferedPoint, VoxelKeyHash> voxels_;
  double last_stamp_sec_  = 0.0;
  double last_merge_size_ = 0.20;
  bool has_last_stamp_    = false;
};

}  // namespace detail

inline Eigen::Vector3d computeSafeForce(
    const Eigen::Vector3d &f_desired,                  // požadovaná síla z Se3Controlleru [N] (uav1/fixed_origin)
    const Eigen::Vector3d &uav_pos,                    // aktuální poloha dronu Op [m]
    const Eigen::Vector3d &uav_vel,                    // aktuální rychlost dronu Ov [m/s]
    const sensor_msgs::msg::PointCloud2 &cloud,        // mračno bodů (v rámci uav1/fixed_origin)
    const double total_mass,                           // celková hmotnost dronu [kg]
    const double drone_span      = 0.40,               // rozpětí dronu [m] (poloměr = 0.20 m)
    const double safety_margin   = 0.25,               // dodatečná rezerva (šum, latence, náklon) [m]
    const double merge_size      = 0.20,               // hrana voxelu pro sloučení blízkých bodů [m]
    const double buffer_ttl      = 5.0,                // jak dlouho si pamatovat bod mimo zorné pole [s]
    const double max_buf_dist    = 6.0,                // max. vzdálenost ukládaných bodů od dronu [m]
    const double activation_dist = 4.0,                // vzdálenost, od které CBF vytváří omezení [m]
    const double gamma           = 1.2,                // zesílení C3BF (větší = agresivnější reakce blíž)
    const double max_accel_cmd   = 6.0)                // bezpečnostní limit výstupního zrychlení [m/s^2]
{
  if (total_mass <= 1e-6) {
    return f_desired;
  }

  // Perzistentní buffer sdílený napříč voláními Se3Controlleru
  static detail::ObstacleBuffer obstacle_buffer;

  const auto buffered_pts = obstacle_buffer.updateAndGet(
      cloud, uav_pos, merge_size, buffer_ttl, max_buf_dist);

  if (buffered_pts.empty()) {
    return f_desired;
  }

  // Efektivní poloměr bezpečné koule kolem každého sloučeného bodu:
  //   0.20 m (poloměr dronu) + 0.10 m (rezerva za sloučení) + 0.25 m (bezpečnostní rezerva) = 0.55 m
  const double r_safe = 0.5 * drone_span + 0.5 * merge_size + safety_margin;

  // Převod síly na výsledné zrychlení v ENU rámci (+Z nahoru): a = f/m - g*e3
  constexpr double kGravity = 9.81;
  const Eigen::Vector3d g_vec(0.0, 0.0, kGravity);
  const Eigen::Vector3d a_des = f_desired / total_mass - g_vec;

  // Parametry záložního 2. řádu (ECBF) pro případ v_rel -> 0 nebo proniknutí k hranici r_safe
  constexpr double kC3bfClearance = 0.15;   // [m] minimální odstup nad r_safe pro použití C3BF
  constexpr double kVelEps        = 0.10;   // [m/s] min. rychlost pro C3BF (ochrana proti dělení 0)
  constexpr double kP1            = 1.5;    // pól 1 pro ECBF
  constexpr double kP2            = 2.0;    // pól 2 pro ECBF
  constexpr double kEcbK1         = kP1 * kP2;
  constexpr double kEcbK2         = kP1 + kP2;

  const Eigen::Vector3d v_rel = -uav_vel;   // statické překážky (v_obs = 0)
  const double v_norm = v_rel.norm();

  std::vector<detail::Constraint> constraints;
  constraints.reserve(buffered_pts.size());
  bool any_violated = false;

  for (const auto &pt : buffered_pts) {
    const Eigen::Vector3d p_rel = pt - uav_pos;  // od dronu k překážce
    const double dist = p_rel.norm();

    if (dist < 1e-3 || dist > activation_dist) {
      continue;
    }

    const Eigen::Vector3d n_obs = p_rel / dist;
    Eigen::Vector3d n = Eigen::Vector3d::Zero();
    double b = 0.0;

    if (dist > r_safe + kC3bfClearance && v_norm > kVelEps) {
      // C3BF (Collision Cone CBF): brání rychlosti mířit do kolizního kužele kolem bodu
      const double s = std::sqrt(dist * dist - r_safe * r_safe);
      const double pv = p_rel.dot(v_rel);
      const double h = pv + v_norm * s;

      const Eigen::Vector3d c = -p_rel - (s / v_norm) * v_rel;
      const double c_norm = c.norm();
      if (c_norm < 1e-6) {
        continue;
      }

      const double drift = v_norm * v_norm + (v_norm / s) * pv;
      const double rhs = -drift - gamma * h;

      n = c / c_norm;
      b = rhs / c_norm;
    } else {
      // ECBF 2. řádu: bezpečný přechod při visu (v ~ 0) nebo těsně u/uvnitř r_safe
      const double v_toward = uav_vel.dot(n_obs);
      const Eigen::Vector3d v_perp = uav_vel - v_toward * n_obs;
      const double h_pos = dist - r_safe;

      n = -n_obs;
      b = kEcbK2 * v_toward - kEcbK1 * h_pos - v_perp.squaredNorm() / std::max(dist, 0.1);
    }

    const double margin = n.dot(a_des) - b;
    if (margin < 0.0) {
      any_violated = true;
    }
    constraints.push_back({n, b, n_obs, dist, margin});
  }

  // Minimálně invazivní filtr: pokud je původní povel bezpečný, nezasahujeme
  if (!any_violated || constraints.empty()) {
    return f_desired;
  }

  // Omezíme počet omezení pro rychlý výpočet (nejkritičtější omezení jdou první)
  constexpr std::size_t kMaxConstraints = 64;
  if (constraints.size() > kMaxConstraints) {
    std::partial_sort(
        constraints.begin(),
        constraints.begin() + kMaxConstraints,
        constraints.end(),
        [](const detail::Constraint &a, const detail::Constraint &b) {
          return a.margin < b.margin;
        });
    constraints.resize(kMaxConstraints);
  }

  // Řešení QP: min 0.5 * ||a - a_des||^2  s.t.  n_i^T * a >= b_i
  // Pomocí Boyle-Dykstrovy projekce (bez externích solverů)
  const std::size_t n_con = constraints.size();
  std::vector<Eigen::Vector3d> dual_z(n_con, Eigen::Vector3d::Zero());
  Eigen::Vector3d a_safe = a_des;
  double max_viol = 0.0;

  constexpr int kMaxIters = 50;
  for (int iter = 0; iter < kMaxIters; ++iter) {
    for (std::size_t i = 0; i < n_con; ++i) {
      const Eigen::Vector3d shifted = a_safe + dual_z[i];
      const double viol = constraints[i].b - constraints[i].n.dot(shifted);
      if (viol > 0.0) {
        a_safe = shifted + viol * constraints[i].n;
      } else {
        a_safe = shifted;
      }
      dual_z[i] = shifted - a_safe;
    }

    max_viol = 0.0;
    for (std::size_t i = 0; i < n_con; ++i) {
      const double viol = constraints[i].b - constraints[i].n.dot(a_safe);
      if (viol > max_viol) {
        max_viol = viol;
      }
    }

    if (max_viol < 1e-3 || !a_safe.allFinite() || a_safe.norm() > 25.0) {
      break;
    }
  }

  // Nouzový fallback pro případ protichůdných omezení (např. příliš úzká mezera < 2 * r_safe)
  if (!a_safe.allFinite() || max_viol > 0.5 || a_safe.norm() > 25.0) {
    Eigen::Vector3d esc = Eigen::Vector3d::Zero();
    for (const auto &con : constraints) {
      if (con.margin < 0.0 || con.dist < r_safe) {
        const double w = 1.0 / std::max(con.dist, 0.1);
        esc -= w * con.n_obs;
      }
    }

    a_safe = a_des;
    if (esc.norm() > 1e-6) {
      esc.normalize();
      const double a_into = -a_safe.dot(esc);
      if (a_into > 0.0) {
        a_safe += a_into * esc;
      }
      const double v_into = -uav_vel.dot(esc);
      if (v_into > 0.0) {
        a_safe += (2.5 * v_into) * esc;
      }
      a_safe += 1.0 * esc;
    } else {
      a_safe = -2.5 * uav_vel;
    }
  }

  // Omezení maximálního zrychlení (ochrana proti nadměrnému náklonu v Se3Controlleru)
  if (a_safe.norm() > max_accel_cmd) {
    a_safe = a_safe.normalized() * max_accel_cmd;
  }

  return total_mass * (a_safe + g_vec);
}

}  // namespace safety_filter
