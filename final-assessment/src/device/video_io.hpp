#pragma once

#include <opencv2/videoio.hpp>

#include <filesystem>

struct VideoInfo {
    double fps;
    int frameCount;
};

cv::VideoCapture openInputVideo(const std::filesystem::path& input);
VideoInfo readVideoInfo(const cv::VideoCapture& capture);
cv::VideoWriter openOutputVideo(const std::filesystem::path& input,
                                const std::filesystem::path& videoPath, double fps, cv::Size size);
