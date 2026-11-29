#include "color_detector.hpp"

#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>

#include <array>
#include <cmath>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

namespace fs = std::filesystem;

namespace {

constexpr std::array<int, 5> samplePercents{5, 25, 50, 75, 95};
constexpr int sampleColumns = 2;
constexpr int tileWidth = 640;
constexpr int labelHeight = 34;

int sampleIndex(int frameCount, int percent)
{
    return static_cast<int>(std::lround((frameCount - 1) * percent / 100.0));
}

void saveImage(const fs::path& path, const cv::Mat& image)
{
    if (!cv::imwrite(path.string(), image)) {
        throw std::runtime_error("Could not save image: " + path.string());
    }
    std::cout << "Saved " << path << '\n';
}

cv::Mat makeKeyframeSheet(const std::array<cv::Mat, samplePercents.size()>& samples,
                          const std::array<int, samplePercents.size()>& frameNumbers,
                          const cv::Size& size)
{
    const int tileImageHeight = std::lround(size.height * tileWidth / double(size.width));
    const int tileHeight = tileImageHeight + labelHeight;
    const int rows = (samples.size() + sampleColumns - 1) / sampleColumns;
    cv::Mat sheet(rows * tileHeight, sampleColumns * tileWidth, CV_8UC3, {24, 24, 24});
    for (std::size_t i = 0; i < samples.size(); ++i) {
        const int x = (i % sampleColumns) * tileWidth;
        const int y = (i / sampleColumns) * tileHeight;
        cv::Mat tile = sheet(cv::Rect(x, y, tileWidth, tileImageHeight));
        cv::resize(samples[i], tile, tile.size(), 0, 0, cv::INTER_AREA);
        const std::string label = std::to_string(samplePercents[i]) + "%   Frame " +
                                  std::to_string(frameNumbers[i]);
        cv::putText(sheet, label, {x + 12, y + tileImageHeight + 23},
                    cv::FONT_HERSHEY_SIMPLEX, 0.55, {240, 240, 240}, 1, cv::LINE_AA);
    }
    return sheet;
}

void processVideo(const fs::path& input, const fs::path& outputDir)
{
    cv::VideoCapture capture(input.string());
    if (!capture.isOpened()) {
        throw std::runtime_error("Could not open input video: " + input.string());
    }

    const double fps = capture.get(cv::CAP_PROP_FPS);
    const int expectedFrames = static_cast<int>(capture.get(cv::CAP_PROP_FRAME_COUNT));
    cv::Mat frame;
    if (!capture.read(frame) || frame.empty()) {
        throw std::runtime_error("Input video contains no readable frames.");
    }
    if (!std::isfinite(fps) || fps <= 0 || expectedFrames <= 0) {
        throw std::runtime_error("Input video does not report valid FPS and frame count.");
    }

    fs::create_directories(outputDir);
    const fs::path videoPath = outputDir / "red_blue_annotated.mp4";
    if (fs::exists(videoPath) && fs::equivalent(input, videoPath)) {
        throw std::runtime_error("Input and output resolve to the same file.");
    }
    const cv::Size size = frame.size();
    cv::VideoWriter writer(videoPath.string(), cv::VideoWriter::fourcc('a', 'v', 'c', '1'),
                           fps, size);
    if (!writer.isOpened()) {
        std::cout << "H.264 encoder unavailable. Trying MPEG-4 Part 2.\n";
        writer.open(videoPath.string(), cv::VideoWriter::fourcc('m', 'p', '4', 'v'), fps, size);
    }
    if (!writer.isOpened()) {
        throw std::runtime_error("Could not create output video: " + videoPath.string());
    }

    std::cout << "Input " << input << ": " << size.width << 'x' << size.height
              << ", " << std::setprecision(9) << fps << " FPS, "
              << expectedFrames << " reported frames\n";

    std::array<cv::Mat, samplePercents.size()> samples;
    std::array<int, samplePercents.size()> frameNumbers{};
    cv::Mat redSample, blueSample;
    int frames = 0, redFrames = 0, blueFrames = 0, emptyFrames = 0;
    do {
        const ColorDetections detections = detectColors(frame);
        const bool hasRed = !detections.redBox.empty();
        const bool hasBlue = !detections.blueBox.empty();
        redFrames += hasRed;
        blueFrames += hasBlue;
        emptyFrames += !hasRed && !hasBlue;

        drawDetections(frame, detections);
        writer.write(frame);

        for (std::size_t i = 0; i < samplePercents.size(); ++i) {
            if (frames == sampleIndex(expectedFrames, samplePercents[i])) {
                samples[i] = frame.clone();
                frameNumbers[i] = frames + 1;
            }
        }
        if (frames == sampleIndex(expectedFrames, 50)) {
            redSample = detections.redMask;
            blueSample = detections.blueMask;
        }
        ++frames;
    } while (capture.read(frame) && !frame.empty());
    writer.release();

    if (frames != expectedFrames) {
        throw std::runtime_error("Video ended after " + std::to_string(frames) +
                                 " frames, expected " + std::to_string(expectedFrames) + ".");
    }
    std::cout << "Reached end of video. Frames written: " << frames << '\n';
    std::cout << "Red: " << redFrames << " boxes in " << redFrames << " frames\n";
    std::cout << "Blue: " << blueFrames << " boxes in " << blueFrames << " frames\n";
    std::cout << "Frames with no valid targets: " << emptyFrames << '\n';
    if (emptyFrames == frames) {
        std::cout << "No valid red or blue target was found in the entire video.\n";
    }

    std::cout << "Saved " << videoPath << '\n';
    saveImage(outputDir / "red_mask_sample.png", redSample);
    saveImage(outputDir / "blue_mask_sample.png", blueSample);
    saveImage(outputDir / "keyframe_result.jpg", makeKeyframeSheet(samples, frameNumbers, size));
}

}  // namespace

int main(int argc, char* argv[])
{
    if (argc > 3) {
        std::cerr << "Usage: " << argv[0] << " [input.mp4] [output_directory]\n";
        return 1;
    }

    try {
        const fs::path input = argc >= 2 ? argv[1] : "demo/input/final_assessment_red_blue.mp4";
        const fs::path outputDir = argc >= 3 ? argv[2] : "result";
        processVideo(input, outputDir);
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
