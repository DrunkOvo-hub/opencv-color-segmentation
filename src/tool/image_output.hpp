#pragma once

#include <filesystem>
#include <opencv2/core.hpp>

namespace tool {

bool prepareOutputDirectory(const std::filesystem::path& directory);
bool saveImage(const std::filesystem::path& path, const cv::Mat& image);

}
