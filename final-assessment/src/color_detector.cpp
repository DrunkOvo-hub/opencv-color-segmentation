#include "color_detector.hpp"

#include <opencv2/imgproc.hpp>
#if CV_VERSION_MAJOR >= 5
#include <opencv2/geometry/2d.hpp>
#endif

#include <vector>

namespace {

struct HsvRange {
    cv::Scalar lower;
    cv::Scalar upper;
};

const HsvRange redLow{{0, 105, 50}, {10, 255, 255}};
const HsvRange redHigh{{165, 105, 50}, {179, 255, 255}};
const HsvRange blue{{106, 128, 40}, {132, 255, 255}};

constexpr double minContourAreaFraction = 0.012;
constexpr int closeKernelSize = 17;
constexpr int openKernelSize = 9;
constexpr int boxThickness = 6;

void cleanMask(cv::Mat& mask)
{
    static const cv::Mat closeKernel = cv::getStructuringElement(
        cv::MORPH_ELLIPSE, {closeKernelSize, closeKernelSize});
    static const cv::Mat openKernel = cv::getStructuringElement(
        cv::MORPH_ELLIPSE, {openKernelSize, openKernelSize});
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
    if (largestArea < minContourAreaFraction * mask.total() || !largestContour) {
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
    cv::inRange(hsv, redLow.lower, redLow.upper, detections.redMask);
    cv::inRange(hsv, redHigh.lower, redHigh.upper, highRedMask);
    cv::bitwise_or(detections.redMask, highRedMask, detections.redMask);
    cv::inRange(hsv, blue.lower, blue.upper, detections.blueMask);

    cleanMask(detections.redMask);
    cleanMask(detections.blueMask);
    detections.redBox = findMainBox(detections.redMask);
    detections.blueBox = findMainBox(detections.blueMask);
    return detections;
}

void drawDetections(cv::Mat& frame, const ColorDetections& detections)
{
    if (!detections.redBox.empty()) {
        cv::rectangle(frame, detections.redBox, {0, 0, 255}, boxThickness);
    }
    if (!detections.blueBox.empty()) {
        cv::rectangle(frame, detections.blueBox, {255, 0, 0}, boxThickness);
    }
}
