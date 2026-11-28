#pragma once

#include <opencv2/core.hpp>
#include <string>

namespace device {

cv::Mat readImage(const std::string& image_path);

}
