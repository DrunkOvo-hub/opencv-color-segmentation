# 红蓝目标视频框选

使用 C++17、CMake 和 OpenCV，从考核视频中逐帧提取红、蓝方块，并按颜色绘制外接矩形。

## Ubuntu 22.04 LTS 编译与运行

在包含 `CMakeLists.txt` 的目录执行以下命令：

```bash
sudo apt update
sudo apt install -y build-essential cmake libopencv-dev

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel "$(nproc)"
./build/color_mask_demo demo/input/final_assessment_red_blue.mp4 result
```

提交 ZIP 已包含输入视频。通过 GitHub 获取源码时，将考核原片保存为 `demo/input/final_assessment_red_blue.mp4`，或把原片相对于项目目录的路径作为第一个参数。直接运行 `./build/color_mask_demo` 会使用上述默认路径。

## 源码分工

| 文件 | 职责 |
| --- | --- |
| `src/main.cpp` | 读取命令行参数，启动任务，显示错误 |
| `src/app/video_task.cpp` | 串起逐帧检测、视频输出、抽帧和统计 |
| `src/device/video_io.cpp` | 打开输入视频，读取帧率和帧数，创建视频输出 |
| `src/model/detection_config.hpp` | 集中保存 HSV 阈值、面积比例、形态学参数和框线宽度 |
| `src/algorithm/color_detector.cpp` | 生成红蓝掩码、查找轮廓并画出对应色框 |
| `src/tool/result_images.cpp` | 抽取并保存掩码和关键帧图 |

从 `main.cpp` 跟进 `processVideo` 可以看到完整调用顺序。需要调色时直接打开 `src/model/detection_config.hpp`。

## 处理流程

1. `cv::VideoCapture` 按顺序读取视频帧，并获取输入帧率。输出分辨率取自首帧。
2. `cv::cvtColor` 将每帧从 BGR 转为 HSV。`cv::inRange` 生成三个二值掩码，`cv::bitwise_or` 合并色相环两端的红色掩码。
3. 对两种颜色分别做开运算和闭运算。9×9 椭圆开运算去除细小碎斑和细连线，17×17 椭圆闭运算连合方块彩色表面上的窄缝。
4. `cv::findContours` 使用 `RETR_EXTERNAL` 和 `CHAIN_APPROX_SIMPLE` 提取外轮廓，`cv::contourArea` 用于面积筛选。考核画面每色有一个主要方块，因此每种颜色保留面积最大的有效轮廓，用 `cv::boundingRect` 和 `cv::rectangle` 绘制红框或蓝框。
5. `cv::VideoWriter` 按输入尺寸和帧率写出所有帧，优先使用 H.264 编码，环境缺少该编码器时使用 MPEG-4 Part 2。程序输出帧数、分颜色检测数、无目标帧数和保存路径。

## 参数与调节依据

参数集中在 `src/model/detection_config.hpp`。OpenCV 的 H 取值为 0–179，S 和 V 取值为 0–255。上下限均包含在区间内。

| 颜色 | H | S | V |
| --- | --- | --- | --- |
| 红色低段 | 0–10 | 105–255 | 50–255 |
| 红色高段 | 165–179 | 105–255 | 50–255 |
| 蓝色 | 106–132 | 128–255 | 40–255 |

红色使用两段色相范围以覆盖色相环接缝。蓝色的较高饱和度下限压掉了木板上的浅蓝反光以及背景中低饱和度的蓝灰像素。适当降低蓝色亮度下限可以保留深蓝阴影侧面。

最小轮廓面积为画面面积的 **1.2%**，即 1920×1080 时约 **24,883 像素²**。这个比例用考核视频中远处的色块、地板反光和裁到画面边缘的方块对比调定。太小会保留碎斑，太大会让只露出小部分的方块提前失去框。

## 输出和效果

提交包内的结果由 Ubuntu 22.04.5 LTS、GCC 11.4 和 OpenCV 4.5.4 生成。原片和成品均可解码 356 帧。红框出现 356 帧，蓝框出现 329 帧，无目标帧为 0。

提交 ZIP 保留程序直接生成的标注视频。GitHub 中的标注视频压缩了码率，帧数、帧率和分辨率保持一致。

| 文件 | 内容 |
| --- | --- |
| `result/red_blue_annotated.mp4` | 完整标注视频，1920×1080、约 30.006 FPS、356 帧，约 11.86 秒 |
| `result/red_mask_sample.png` | 第 179 帧的红色二值掩码 |
| `result/blue_mask_sample.png` | 第 179 帧的蓝色二值掩码 |
| `result/keyframe_result.jpg` | 5%、25%、50%、75%、95% 的标注帧，分别为第 19、90、179、267、338 帧 |

五张关键帧均能看到红框和蓝框与对应方块匹配。镜头俯拍时，蓝块一度出画，随后从边缘重新进入。当画面里没有足够面积的蓝色轮廓时，程序只输出红框，仍保留这些视频帧。两种颜色都不可见时，程序写入原画面并计入无目标帧数。

反光或白色标识会使掩码出现孔洞。同色物体贴在一起时，形态学和外轮廓可能将其连成一个区域。若改用包含多个同色方块的视频，可以按标定样本调整面积比例，保留各个合格轮廓，并用相邻帧的位置和尺寸判断粘连或短时遮挡。原片画面的方向由视频解码器读取，成品为标注画面，不含原片音轨。
