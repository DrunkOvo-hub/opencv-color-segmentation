#pragma once

#include "model/color_range.hpp"

namespace algorithm {

struct ColorSegmentResult {
    cv::Mat mask;
    cv::Mat segmented_image;
};

ColorSegmentResult color_segment(
    const cv::Mat& image,
    const config::ColorRange& color_range
);

}
