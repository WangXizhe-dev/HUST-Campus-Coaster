# 环华科过山车 · HUST Campus Coaster

从华中科技大学南大门出发，穿过秋天的林荫道，经醉晚亭、喻园路和湖溪河，最后停在东九湖畔。

**[本分支更改说明](CHANGELOG.md) · [西区预览与分区下载](docs/west.md) · [下载模型](#直接用模型) · [重建场景](#重建和导出) · [改路线与镜头](docs/guide.md) · [署名示例](LICENSES/ASSETS.md#署名示例)**

## 紫菘与西区更新

本分支由 [shining1311](https://github.com/shining1311) 基于 [WangXizhe-dev 的原作](https://github.com/WangXizhe-dev/HUST-Campus-Coaster) 扩展。西区现可在 Blender 中按地块独立编辑，原有过山车路线保持不变。

- **生活区**　补充紫菘片区的 17 栋公寓、学生活动中心、百惠园、西一和西二食堂、菘邻里、快递驿站与车棚。
- **教学与公共空间**　完善能源学院、煤燃烧实验室、电气学院等建筑，以及双圆盘、林荫道、网球场和西操场周边。
- **原有场景与导出**　调整图书馆题字，补齐校史馆南侧标牌，为静态 GLB 的水面指定独立材质。

[查看逐项对照、机位和验证记录 →](CHANGELOG.md)　[查看 15 个分区与 6 张预览 →](docs/west.md)

## 原作概览

![公开工程在第 170 秒渲染的东九楼、银杏、花坛和湖面](docs/campus.png)

这是一套以武汉华中科技大学主校区为原型的个人三维创作。全程约 **5.46 公里**，时长 **2 分 53.5 秒**。仓库提供 29 个场景层、轨道与相机采样、5 个可独立编辑的 GLB 模型、4 个带布光的 Blender 花絮场景和一套按地块拆分的西区 Blender 模型。

*An unofficial 3D recreation of the HUST campus in Wuhan. Download individual glTF models below, explore the [west campus](docs/west.md) or the four Blender studies, or rebuild the ride from C++20 source. Native rendering uses macOS Metal. [English quick start](docs/guide.md#english-quick-start)*

## 直接用模型

**[紫菘与西区模型](docs/west.md)**　完整查看请保留 `models/西区总览.blend` 和相邻的 `models/west/` 文件夹。只编辑单个地块时，可单独下载[对应的分区文件](models/west/)。

点击下表中的文件即可下载。也可以打开 [models 目录](models/)，选中文件后点 **Download raw file**。只用这几个模型时无需编译整个项目。

| 文件 | 可编辑内容 | 网格组 | 三角面 |
| --- | --- | ---: | ---: |
| [东九楼.glb](models/东九楼.glb?raw=true) | 教学楼、连廊、北入口与前场 | 17 | 375,751 |
| [醉晚亭.glb](models/醉晚亭.glb?raw=true) | 台基、栏座、立柱、花格、梁架、藻井、瓦面、宝顶 | 8 | 127,641 |
| [黑天鹅.glb](models/黑天鹅.glb?raw=true) | 身体、卷羽、飞羽、头颈、喙与眼 | 6 | 140,910 |
| [白鹭.glb](models/白鹭.glb?raw=true) | 两翼、躯干和头部、鸟喙 | 4 | 117,264 |
| [白花.glb](models/白花.glb?raw=true) | 花枝和上下两朵花 | 3 | 184,126 |

**[下载华科花絮模型.blend](models/华科花絮模型.blend?raw=true)**，用 Blender 打开后，在顶部的场景菜单切换黑天鹅、醉晚亭、白鹭和白花。四个场景各有相机和三盏灯。东九楼独立提供为 GLB，可在 Blender 里选择「文件 → 导入 → glTF 2.0」。

![四个独立场景的 Blender 渲染预览，黑天鹅、醉晚亭、白鹭和白花](docs/models.jpg)

GLB 保留静态网格、法线、UV、顶点色和简化的 PBR 材质。请用材质预览查看颜色。花鸟模型没有骨骼绑定。水面反射、风动、植被遮罩和运动效果由专用着色器实现。

## 重建和导出

以下命令会克隆包含西区模型的分支。也可以在 GitHub 上切换到 `feat/zisong-campus`，选择 **Code → Download ZIP** 并解压。其余命令在仓库根目录执行。

```sh
git clone --depth 1 --branch feat/zisong-campus https://github.com/shining1311/HUST-Campus-Coaster.git
cd HUST-Campus-Coaster
python3 coast.py verify
python3 coast.py list
```

先从一个地标开始。生成网格需要 Python 3.9+ 与 C++20 编译器，导出 GLB 另需 NumPy。以下为 macOS 和常见 POSIX 终端的示例。

```sh
python3 -m venv .venv
source .venv/bin/activate
python3 -m pip install -r requirements.txt
python3 coast.py glb eastnine
```

输出为 `exports/eastnine.glb`。默认将模型移到局部原点附近。要把多个图层在同一坐标系里拼起来，可以这样做。

```sh
python3 coast.py glb eastnine --world
python3 coast.py glb lakeside --world
python3 coast.py glb huxi --world
```

把输出的三个 `*-world.glb` 导入同一个场景即可。有关其他图层、导出轨道、布置相机与重新生成花絮模型的方法，见 [复用指南](docs/guide.md)。

## 运行原生渲染器

![眼镜湖段的过山车第一视角，轨道穿过秋林](docs/ride.png)

在支持 Metal 的 Mac 上安装 Xcode 命令行工具和 FFmpeg。生成场景和渲染无需 NumPy。首次全量构建会生成约 1 GB 网格，另需材质缓存与成片空间。

```sh
python3 coast.py build -j 4
python3 coast.py still --time 170 --width 1536 --quality 3 --samples 4
python3 coast.py clip --time 68.5 --seconds 1 --width 960 --quality 2 --samples 2
```

样例分别生成 `exports/10200.png` 和 `exports/04110-04170.mp4`。视频为 60 fps、无声。可加 `--no-rails` 隐藏过山车轨道和车体。测试环境为 Apple Silicon、Apple Clang 和 Blender 4.5.3 LTS。其他系统可先使用预制 GLB，未经验证的平台见 [运行说明](docs/guide.md#运行环境)。

## 公开版与成片的区别

- 这里提供可重建的校园场景、模型和渲染源码。全校场景以程序和数据分层保存，西区总览与四个花絮特写是独立的 Blender 场景，不会自动加载到过山车渲染程序中。
- 公开版用简化的 H 和普通排字替代校徽与部分题字。原片的配乐、音效、剪辑母版和实拍参考素材未打包。
- 建筑与景观经过艺术重建，轨道是虚构设计。局部细节、灯光及构图可能与成片或实景有差异。本项目为非官方作品。

## 复用许可

**代码采用 [MIT](LICENSE)，作者有权授权的原创模型采用 [CC BY 4.0](LICENSES/ASSETS.md)，署名后可以修改和商用。** [查看署名示例](LICENSES/ASSETS.md#署名示例)。

地图数据 © [OpenStreetMap contributors](https://www.openstreetmap.org/copyright)（ODbL 1.0）。部分材质来自 [Poly Haven](https://polyhaven.com/)（CC0）。高程数据使用 Copernicus DEM。请同时参阅 [来源与第三方许可](NOTICE.md)。

> produced using Copernicus WorldDEM-30 © DLR e.V. 2010-2014 and © Airbus Defence and Space GmbH 2014-2018 provided under COPERNICUS by the European Union and ESA; all rights reserved.
>
> The organisations in charge of the Copernicus programme by law or by delegation do not incur any liability for any use of the Copernicus WorldDEM-30.
