#include "color_range.hpp"

namespace config {

ColorConfig get_color_config(ThresholdStage stage)
{
    ColorConfig config;
    config.red_low = {
        "red_low",
        cv::Scalar(0, 90, 60),
        cv::Scalar(10, 255, 255),
        cv::Scalar(0, 0, 255)
    };
    config.red_high = {
        "red_high",
        cv::Scalar(170, 90, 60),
        cv::Scalar(179, 255, 255),
        cv::Scalar(0, 0, 255)
    };
    config.blue = {
        "blue",
        cv::Scalar(95, 80, 50),
        cv::Scalar(135, 255, 255),
        cv::Scalar(255, 0, 0)
    };
    config.green = {
        "green",
        cv::Scalar(45, 90, 55),
        cv::Scalar(85, 255, 255),
        cv::Scalar(0, 255, 0)
    };

    if (stage != ThresholdStage::initial) {
        // 调整一：降低蓝色的 H 上限，减少紫色误检。
        config.blue.upper_hsv[0] = 115;
    }
    if (stage == ThresholdStage::adjust2) {
        // 调整二：提高绿色的 H 上限，补回偏青的绿球。
        config.green.upper_hsv[0] = 94;
    }
    return config;
}

}
