#include "image_source.hpp"

#include <opencv2/imgcodecs.hpp>
#include <iostream>

namespace device {

cv::Mat readImage(const std::string& image_path)
{
    cv::Mat image = cv::imread(image_path, cv::IMREAD_COLOR);
    if (image.empty()) {
        std::cerr << "Could not read image: " << image_path << '\n';
    }
    return image;
}

}
