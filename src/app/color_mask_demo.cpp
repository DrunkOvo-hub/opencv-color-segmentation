#include "app/color_mask_demo.hpp"

#include "algorithm/color_segment_task.hpp"
#include "algorithm/contour_detection.hpp"
#include "config/detection_config.hpp"
#include "device/image_source.hpp"
#include "model/color_range.hpp"
#include "tool/image_output.hpp"

#include <filesystem>
#include <iostream>
#include <string>

int app::runColorMaskDemo(int argc, char* argv[])
{
    using config::ThresholdStage;

    if (argc > 4) {
        std::cerr << "Usage: color_mask_demo [image_path] [output_dir]"
                  << " [initial|adjust1|adjust2]\n";
        return 2;
    }

    const std::string image_path = argc > 1 ? argv[1] : "balls.png";
    const std::filesystem::path output_dir = argc > 2 ? argv[2] : "output";
    const std::string stage_name = argc > 3 ? argv[3] : "adjust2";
    ThresholdStage stage = ThresholdStage::adjust2;
    if (stage_name == "initial") {
        stage = ThresholdStage::initial;
    } else if (stage_name == "adjust1") {
        stage = ThresholdStage::adjust1;
    } else if (stage_name != "adjust2") {
        std::cerr << "Unknown threshold stage: " << stage_name << '\n';
        return 2;
    }

    const cv::Mat image = device::readImage(image_path);
    if (image.empty() || !tool::prepareOutputDirectory(output_dir)) {
        return 1;
    }

    const config::ColorConfig colors = config::get_color_config(stage);
    const auto red_low = algorithm::color_segment(image, colors.red_low);
    const auto red_high = algorithm::color_segment(image, colors.red_high);

    // 红色色相跨过 H=0，两侧命中的像素都要保留。
    cv::Mat red_mask;
    cv::bitwise_or(red_low.mask, red_high.mask, red_mask);

    const auto green = algorithm::color_segment(image, colors.green);
    const auto blue = algorithm::color_segment(image, colors.blue);

    std::cout << "Image size: " << image.cols << 'x' << image.rows << '\n'
              << "Threshold stage: " << stage_name << '\n'
              << "Output directory: " << output_dir << '\n';

    const bool red_saved = tool::saveImage(output_dir / "red_mask.png", red_mask);
    const bool green_saved = tool::saveImage(output_dir / "green_mask.png", green.mask);
    const bool blue_saved = tool::saveImage(output_dir / "blue_mask.png", blue.mask);
    cv::Mat result = image.clone();
    const int red_count = algorithm::findAndDrawContours(
        red_mask, result, colors.red_low.draw_color, config::min_contour_area);
    const int green_count = algorithm::findAndDrawContours(
        green.mask, result, colors.green.draw_color, config::min_contour_area);
    const int blue_count = algorithm::findAndDrawContours(
        blue.mask, result, colors.blue.draw_color, config::min_contour_area);
    const bool result_saved = tool::saveImage(output_dir / "detection_result.png", result);

    std::cout << "Detected contours: red=" << red_count
              << ", green=" << green_count << ", blue=" << blue_count << '\n';
    return red_saved && green_saved && blue_saved && result_saved ? 0 : 1;
}
