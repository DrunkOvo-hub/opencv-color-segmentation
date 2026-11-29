#include "app/video_task.hpp"

#include "algorithm/color_detector.hpp"
#include "device/video_io.hpp"
#include "tool/result_images.hpp"

#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

namespace fs = std::filesystem;

void processVideo(const fs::path& input, const fs::path& outputDir)
{
    cv::VideoCapture capture = openInputVideo(input);
    cv::Mat frame;
    if (!capture.read(frame) || frame.empty()) {
        throw std::runtime_error("Input video contains no readable frames.");
    }

    const VideoInfo info = readVideoInfo(capture);
    const cv::Size size = frame.size();
    const fs::path videoPath = outputDir / "red_blue_annotated.mp4";
    cv::VideoWriter writer = openOutputVideo(input, videoPath, info.fps, size);
    ResultImages images(info.frameCount);

    std::cout << "Input " << input << ": " << size.width << 'x' << size.height
              << ", " << std::setprecision(9) << info.fps << " FPS, "
              << info.frameCount << " reported frames\n";

    int frames = 0;
    int redFrames = 0;
    int blueFrames = 0;
    int emptyFrames = 0;
    do {
        const ColorDetections detections = detectColors(frame);
        const bool hasRed = !detections.redBox.empty();
        const bool hasBlue = !detections.blueBox.empty();
        redFrames += hasRed;
        blueFrames += hasBlue;
        emptyFrames += !hasRed && !hasBlue;

        drawDetections(frame, detections);
        writer.write(frame);

        images.collect(frames, frame, detections);
        ++frames;
    } while (capture.read(frame) && !frame.empty());
    writer.release();

    if (frames != info.frameCount) {
        throw std::runtime_error("Video ended after " + std::to_string(frames) +
                                 " frames, expected " + std::to_string(info.frameCount) + ".");
    }
    std::cout << "Reached end of video. Frames written: " << frames << '\n';
    std::cout << "Red: " << redFrames << " boxes in " << redFrames << " frames\n";
    std::cout << "Blue: " << blueFrames << " boxes in " << blueFrames << " frames\n";
    std::cout << "Frames with no valid targets: " << emptyFrames << '\n';
    if (emptyFrames == frames) {
        std::cout << "No valid red or blue target was found in the entire video.\n";
    }

    std::cout << "Saved " << videoPath << '\n';
    images.save(outputDir, size);
}
