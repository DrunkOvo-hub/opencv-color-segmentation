#pragma once

#include <opencv2/core.hpp>

struct ColorDetections {
    cv::Mat redMask;
    cv::Mat blueMask;
    cv::Rect redBox;
    cv::Rect blueBox;
};

ColorDetections detectColors(const cv::Mat& frame);
void drawDetections(cv::Mat& frame, const ColorDetections& detections);
