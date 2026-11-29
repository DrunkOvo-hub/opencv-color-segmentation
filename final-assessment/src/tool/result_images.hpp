#pragma once

#include "algorithm/color_detector.hpp"

#include <array>
#include <filesystem>

class ResultImages {
public:
    explicit ResultImages(int frameCount);
    void collect(int frameIndex, const cv::Mat& annotatedFrame, const ColorDetections& detections);
    void save(const std::filesystem::path& outputDir, cv::Size frameSize) const;

private:
    static constexpr std::array<int, 5> percentages{5, 25, 50, 75, 95};
    static constexpr std::size_t middleSample = 2;

    std::array<int, percentages.size()> frameIndices{};
    std::array<cv::Mat, percentages.size()> keyframes;
    cv::Mat redMask;
    cv::Mat blueMask;

    cv::Mat makeKeyframeSheet(cv::Size size) const;
};
