#pragma once

#include <opencv2/core.hpp>

namespace algorithm {

int findAndDrawContours(const cv::Mat& mask, cv::Mat& result,
                        const cv::Scalar& color, double min_area);

}
