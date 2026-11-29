#include "device/video_io.hpp"

#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace fs = std::filesystem;

cv::VideoCapture openInputVideo(const fs::path& input)
{
    cv::VideoCapture capture(input.string());
    if (!capture.isOpened()) {
        throw std::runtime_error("Could not open input video: " + input.string());
    }
    return capture;
}

VideoInfo readVideoInfo(const cv::VideoCapture& capture)
{
    const double fps = capture.get(cv::CAP_PROP_FPS);
    const double frames = capture.get(cv::CAP_PROP_FRAME_COUNT);
    if (!std::isfinite(fps) || fps <= 0 || !std::isfinite(frames) ||
        frames < 1 || frames > std::numeric_limits<int>::max()) {
        throw std::runtime_error("Input video does not report valid FPS and frame count.");
    }
    return {fps, static_cast<int>(frames)};
}

cv::VideoWriter openOutputVideo(const fs::path& input, const fs::path& videoPath,
                                double fps, cv::Size size)
{
    fs::create_directories(videoPath.parent_path());
    if (fs::exists(videoPath) && fs::equivalent(input, videoPath)) {
        throw std::runtime_error("Input and output resolve to the same file.");
    }
    cv::VideoWriter writer(videoPath.string(), cv::VideoWriter::fourcc('a', 'v', 'c', '1'),
                           fps, size);
    if (!writer.isOpened()) {
        std::cout << "H.264 encoder unavailable. Trying MPEG-4 Part 2.\n";
        writer.open(videoPath.string(), cv::VideoWriter::fourcc('m', 'p', '4', 'v'), fps, size);
    }
    if (!writer.isOpened()) {
        throw std::runtime_error("Could not create output video: " + videoPath.string());
    }
    return writer;
}
