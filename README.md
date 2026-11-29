# OpenCV 彩球颜色分割与框选

在 Ubuntu 下载或克隆本仓库，再用 VS Code 的「文件 → 打开文件夹」打开项目根目录。打开的目录里应该同时看得到 `CMakeLists.txt`、`balls.png` 和 `src`。

本仓库是静态彩球图作业。红蓝视频考核位于 [opencv-red-blue-video](https://github.com/DrunkOvo-hub/opencv-red-blue-video)。

## 编译与运行

在 VS Code 的终端里，进入含有 `CMakeLists.txt` 的目录，执行：

```bash
cmake -S . -B build
cmake --build build --parallel
./build/color_mask_demo
```

默认读入 `balls.png`，使用第二次调整后的阈值，把 `red_mask.png`、`green_mask.png`、`blue_mask.png` 写进 `output/`。打开其中一张图时，白色是检测到的目标像素，黑色是背景。

程序还会从三张掩码中查找外轮廓，筛掉面积小于 1000 像素²的区域，再把红、绿、蓝矩形框画到原图副本上，保存为 `output/detection_result.png`。终端会打印三种颜色通过面积筛选的轮廓数量。相接的同色区域可能共用一个框。[查看彩球框选示例](examples/detection_result.png)

## 复现两次阈值调整

```bash
./build/color_mask_demo balls.png output/initial initial
./build/color_mask_demo balls.png output/adjust1 adjust1
./build/color_mask_demo balls.png output/adjust2 adjust2
```

| 阶段 | 改动 | 在彩球图中的效果 |
| --- | --- | --- |
| 初始 | 蓝色 H 上限 135，绿色 H 上限 85 | 一些紫球进入蓝色掩码，部分偏青的绿球没有完整检出 |
| 第一次 | 蓝色 H 上限从 135 降到 115 | 蓝色掩码里的紫球大幅减少 |
| 第二次 | 绿色 H 上限从 85 升到 94 | 补回一部分偏青的绿球像素 |

三轮使用同一张图。红色始终使用 H=0–10 和 H=170–179 两段，靠近红色的少量橙色像素也可能被选中。

## 文件分工

- `src/device/image_source.cpp` 用 OpenCV 读入原图。
- `src/model/color_range.cpp` 集中写红、绿、蓝的 HSV 阈值，两次改动也在这个文件里。
- `src/algorithm/color_segment_task.cpp` 把 BGR 转成 HSV，用一组上下限得到一张掩码。
- `src/tool/image_output.cpp` 建立输出目录并保存 PNG。
- `src/algorithm/contour_detection.cpp` 查找轮廓、按面积筛选并画出矩形框。
- `src/config/detection_config.hpp` 保存最小轮廓面积。
- `src/app/color_mask_demo.cpp` 调用读图、分割、框选和保存模块，用 `cv::bitwise_or()` 合并两张红色掩码。
- `src/main.cpp` 调用程序入口。

完成作业时，保留自己在 Ubuntu 的编译终端和运行结果截图。推送 GitHub 时，`.gitignore` 会排除构建目录和本地输出目录。
