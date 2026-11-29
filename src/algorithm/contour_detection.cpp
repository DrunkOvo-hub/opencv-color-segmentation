#include "algorithm/contour_detection.hpp"

#include <opencv2/imgproc.hpp>
#if CV_VERSION_MAJOR >= 5
#include <opencv2/geometry/2d.hpp>
#endif

#include <vector>

namespace algorithm {

int findAndDrawContours(const cv::Mat& mask, cv::Mat& result,
                        const cv::Scalar& color, double min_area)
{
    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    int count = 0;
    for (const auto& contour : contours) {
        if (cv::contourArea(contour) < min_area) {
            continue;
        }

        cv::rectangle(result, cv::boundingRect(contour), color, 2);
        ++count;
    }
    return count;
}

}
