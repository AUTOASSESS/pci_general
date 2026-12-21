// PCI's camera pitch gate: the carrot waits for the gimbal only while its angle is known. ROS-free.
#pragma once

#include <cmath>

namespace pitch_gate
{

constexpr double kStaleS = 1.0;  // an older cam_pitch says nothing about the gimbal now

// Whether the gimbal is within thr of the waypoint's pitch [rad]; an unknown or stale one passes.
inline bool passes(double wp_pitch, double cam_pitch, double age_s, double thr)
{
  if (!(age_s >= 0.0 && age_s <= kStaleS))
    return true;
  return std::abs(std::remainder(wp_pitch - cam_pitch, 2.0 * M_PI)) <= thr;
}

}  // namespace pitch_gate
