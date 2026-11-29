cmake_minimum_required(VERSION 3.16)
project(color_mask_demo LANGUAGES CXX)

find_package(OpenCV REQUIRED COMPONENTS core imgproc imgcodecs)

add_executable(color_mask_demo
    src/main.cpp
    src/app/color_mask_demo.cpp
    src/device/image_source.cpp
    src/model/color_range.cpp
    src/algorithm/color_segment_task.cpp
    src/algorithm/contour_detection.cpp
    src/tool/image_output.cpp
)
target_compile_features(color_mask_demo PRIVATE cxx_std_17)
target_include_directories(color_mask_demo PRIVATE src ${OpenCV_INCLUDE_DIRS})
target_link_libraries(color_mask_demo PRIVATE ${OpenCV_LIBS})
if(TARGET opencv_geometry)
    target_link_libraries(color_mask_demo PRIVATE opencv_geometry)
endif()
