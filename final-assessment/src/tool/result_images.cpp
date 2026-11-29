#include "tool/result_images.hpp"

#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

namespace fs = std::filesystem;

namespace {

constexpr int sampleColumns = 2;
constexpr int tileWidth = 640;
constexpr int labelHeight = 34;

void saveImage(const fs::path& path, const cv::Mat& image)
{
    if (!cv::imwrite(path.string(), image)) {
        throw std::runtime_error("Could not save image: " + path.string());
    }
    std::cout << "Saved " << path << '\n';
}

}  // namespace

ResultImages::ResultImages(int frameCount)
{
    for (std::size_t i = 0; i < percentages.size(); ++i) {
        frameIndices[i] = std::lround(double(frameCount - 1) * percentages[i] / 100.0);
    }
}

void ResultImages::collect(int frameIndex, const cv::Mat& annotatedFrame,
                           const ColorDetections& detections)
{
    for (std::size_t i = 0; i < frameIndices.size(); ++i) {
        if (frameIndex == frameIndices[i]) {
            keyframes[i] = annotatedFrame.clone();
        }
    }
    if (frameIndex == frameIndices[middleSample]) {
        redMask = detections.redMask;
        blueMask = detections.blueMask;
    }
}

void ResultImages::save(const fs::path& outputDir, cv::Size frameSize) const
{
    saveImage(outputDir / "red_mask_sample.png", redMask);
    saveImage(outputDir / "blue_mask_sample.png", blueMask);
    saveImage(outputDir / "keyframe_result.jpg", makeKeyframeSheet(frameSize));
}

cv::Mat ResultImages::makeKeyframeSheet(cv::Size size) const
{
    const int tileImageHeight = std::lround(size.height * tileWidth / double(size.width));
    const int tileHeight = tileImageHeight + labelHeight;
    const int rows = (keyframes.size() + sampleColumns - 1) / sampleColumns;
    cv::Mat sheet(rows * tileHeight, sampleColumns * tileWidth, CV_8UC3, {24, 24, 24});
    for (std::size_t i = 0; i < keyframes.size(); ++i) {
        const int x = (i % sampleColumns) * tileWidth;
        const int y = (i / sampleColumns) * tileHeight;
        cv::Mat tile = sheet(cv::Rect(x, y, tileWidth, tileImageHeight));
        cv::resize(keyframes[i], tile, tile.size(), 0, 0, cv::INTER_AREA);
        const std::string label = std::to_string(percentages[i]) + "%   Frame " +
                                  std::to_string(frameIndices[i] + 1);
        cv::putText(sheet, label, {x + 12, y + tileImageHeight + 23},
                    cv::FONT_HERSHEY_SIMPLEX, 0.55, {240, 240, 240}, 1, cv::LINE_AA);
    }
    return sheet;
}
