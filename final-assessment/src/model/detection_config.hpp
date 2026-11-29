#pragma once

#include <opencv2/core.hpp>

namespace detectionConfig {

// OpenCV 的色相范围为 0–179，红色跨越色相环的接缝。
struct HsvRange {
    cv::Scalar lower;
    cv::Scalar upper;
};

inline const HsvRange redLow{{0, 105, 50}, {10, 255, 255}};
inline const HsvRange redHigh{{165, 105, 50}, {179, 255, 255}};
inline const HsvRange blue{{106, 128, 40}, {132, 255, 255}};

inline constexpr double minContourAreaFraction = 0.012;
inline constexpr int closeKernelSize = 17;
inline constexpr int openKernelSize = 9;
inline constexpr int boxThickness = 6;

}  // namespace detectionConfig
