#include "image_output.hpp"

#include <iostream>
#include <opencv2/imgcodecs.hpp>

namespace tool {

bool prepareOutputDirectory(const std::filesystem::path& directory)
{
    std::error_code error;
    std::filesystem::create_directories(directory, error);
    if (error) {
        std::cerr << "Could not create output directory: " << directory
                  << " (" << error.message() << ")\n";
        return false;
    }
    return true;
}

bool saveImage(const std::filesystem::path& path, const cv::Mat& image)
{
    try {
        if (cv::imwrite(path.string(), image)) {
            std::cout << "Saved " << path.filename().string() << '\n';
            return true;
        }
    } catch (const cv::Exception& error) {
        std::cerr << error.what() << '\n';
    }
    std::cerr << "Could not save image: " << path << '\n';
    return false;
}

}
