cmake_minimum_required(VERSION 3.16)
project(red_blue_video LANGUAGES CXX)

find_package(OpenCV REQUIRED COMPONENTS core imgproc imgcodecs videoio)

add_executable(color_mask_demo
    src/main.cpp
    src/app/video_task.cpp
    src/device/video_io.cpp
    src/algorithm/color_detector.cpp
    src/tool/result_images.cpp
)
target_compile_features(color_mask_demo PRIVATE cxx_std_17)
target_include_directories(color_mask_demo PRIVATE src ${OpenCV_INCLUDE_DIRS})
target_link_libraries(color_mask_demo PRIVATE ${OpenCV_LIBS})
if(TARGET opencv_geometry)
    target_link_libraries(color_mask_demo PRIVATE opencv_geometry)
endif()
