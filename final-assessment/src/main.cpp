#include "app/video_task.hpp"

#include <exception>
#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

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
