#include "algorithm/color_detector.hpp"

#include "model/detection_config.hpp"

#include <opencv2/imgproc.hpp>
#if CV_VERSION_MAJOR >= 5
#include <opencv2/geometry/2d.hpp>
#endif

#include <vector>

namespace {

void cleanMask(cv::Mat& mask)
{
    static const cv::Mat closeKernel = cv::getStructuringElement(
        cv::MORPH_ELLIPSE, {detectionConfig::closeKernelSize, detectionConfig::closeKernelSize});
    static const cv::Mat openKernel = cv::getStructuringElement(
        cv::MORPH_ELLIPSE, {detectionConfig::openKernelSize, detectionConfig::openKernelSize});
    cv::morphologyEx(mask, mask, cv::MORPH_OPEN, openKernel);
    cv::morphologyEx(mask, mask, cv::MORPH_CLOSE, closeKernel);
}

cv::Rect findMainBox(const cv::Mat& mask)
{
    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    double largestArea = 0;
    const std::vector<cv::Point>* largestContour = nullptr;
    for (const auto& contour : contours) {
        const double area = cv::contourArea(contour);
        if (area > largestArea) {
            largestArea = area;
            largestContour = &contour;
        }
    }
    if (largestArea < detectionConfig::minContourAreaFraction * mask.total() || !largestContour) {
        return {};
    }
    return cv::boundingRect(*largestContour);
}

}  // namespace

ColorDetections detectColors(const cv::Mat& frame)
{
    cv::Mat hsv;
    cv::cvtColor(frame, hsv, cv::COLOR_BGR2HSV);

    ColorDetections detections;
    cv::Mat highRedMask;
    cv::inRange(hsv, detectionConfig::redLow.lower, detectionConfig::redLow.upper, detections.redMask);
    cv::inRange(hsv, detectionConfig::redHigh.lower, detectionConfig::redHigh.upper, highRedMask);
    cv::bitwise_or(detections.redMask, highRedMask, detections.redMask);
    cv::inRange(hsv, detectionConfig::blue.lower, detectionConfig::blue.upper, detections.blueMask);

    cleanMask(detections.redMask);
    cleanMask(detections.blueMask);
    detections.redBox = findMainBox(detections.redMask);
    detections.blueBox = findMainBox(detections.blueMask);
    return detections;
}

void drawDetections(cv::Mat& frame, const ColorDetections& detections)
{
    if (!detections.redBox.empty()) {
        cv::rectangle(frame, detections.redBox, {0, 0, 255}, detectionConfig::boxThickness);
    }
    if (!detections.blueBox.empty()) {
        cv::rectangle(frame, detections.blueBox, {255, 0, 0}, detectionConfig::boxThickness);
    }
}
