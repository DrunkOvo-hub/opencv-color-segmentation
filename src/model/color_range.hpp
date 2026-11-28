#pragma once

#include <opencv2/core.hpp>
#include <string>

namespace config {

struct ColorRange {
    std::string name;
    cv::Scalar lower_hsv;
    cv::Scalar upper_hsv;
    cv::Scalar draw_color;
};

struct ColorConfig {
    ColorRange red_low;
    ColorRange red_high;
    ColorRange blue;
    ColorRange green;
};

enum class ThresholdStage { initial, adjust1, adjust2 };

ColorConfig get_color_config(ThresholdStage stage = ThresholdStage::adjust2);

}
