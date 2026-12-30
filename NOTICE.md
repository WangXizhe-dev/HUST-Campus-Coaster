# 素材来源与授权边界

这是个人创作的非官方校园可视化项目。项目中的建筑比例、树木位置、路面与水岸经过艺术调整。请勿将虚构的轨道或场景坐标用于测绘、导航或工程施工。

## 项目原创内容

| 内容 | 许可 |
| --- | --- |
| Python、C++、Objective-C++、Metal 源码和配套文字文档 | [MIT](LICENSE) |
| 作者有权授权的原创网格、轨道、场景美术、Blender 布光和渲染图 | [CC BY 4.0](LICENSES/ASSETS.md) |

## 第三方数据

**OpenStreetMap**　地图数据 © [OpenStreetMap contributors](https://www.openstreetmap.org/copyright)，依据 [Open Database License 1.0](https://opendatacommons.org/licenses/odbl/1-0/) 提供。

[scene/geodata/](scene/geodata/) 提供项目使用的本地坐标数据，包括路网、建筑轮廓、水岸和手工修订。该衍生数据库按 ODbL 1.0 提供。使用这些数据制作的校园画面应保留地图署名。可以写为「地图数据 © OpenStreetMap contributors · https://www.openstreetmap.org/copyright 」。数据库的使用和再发布请遵守 ODbL 条款。

**Copernicus DEM**　[scene/terrain/dem.bin](scene/terrain/dem.bin) 为本地范围的处理后高程数据。来源见 [Copernicus DEM 产品说明](https://dataspace.copernicus.eu/explore-data/data-collections/copernicus-contributing-missions/collections-description/COP-DEM)。含此高程数据的成果请保留原始声明。

> produced using Copernicus WorldDEM-30 © DLR e.V. 2010-2014 and © Airbus Defence and Space GmbH 2014-2018 provided under COPERNICUS by the European Union and ESA; all rights reserved.
>
> The organisations in charge of the Copernicus programme by law or by delegation do not incur any liability for any use of the Copernicus WorldDEM-30.

**Poly Haven**　材质与天空使用 [Poly Haven 的 CC0 资产](https://polyhaven.com/license)。[纹理索引](scene/materials/order.txt) 列出 37 项材质源。天空由 [Autumn Field Pure Sky](https://polyhaven.com/a/autumn_field_puresky) 和 [Kloofendal 48d Partly Cloudy Pure Sky](https://polyhaven.com/a/kloofendal_48d_partly_cloudy_puresky) 调整方向、曝光与色彩后混合。仓库使用为本项目转换的数值贴图。

## 实景参考

建筑、花木与水鸟建模参考了校园实拍和公开影像。黑天鹅的外观参考了南风知归处的《华中科技大学沉浸式一日游》，白花的形态参考了彭利华的《独自绽放》。实拍图像、第三方视频、平台页面、字体软件、影视配乐及音效均未随本项目分发。

场景中的文字为固定标牌的几何图形。公开版以普通排字和简化的 H 替代部分原片题字及校徽。作品中的校园名称仅用于说明地点。项目未获得校方背书，也不授予使用校方标识、既有雕塑或其他第三方作品的独立权利。

## 紫菘与西区补充模型、场馆标牌

[shining1311](https://github.com/shining1311) 在 [WangXizhe-dev 的《环华科过山车》](https://github.com/WangXizhe-dev/HUST-Campus-Coaster) 基础上补充了紫菘与西区建筑、道路、景观和机位，拆分了 Blender 场景并简化了部分原场地材质。[西区预览](docs/west.md) 由这些模型渲染。原作署名及 [CC BY 4.0 许可说明](LICENSES/ASSETS.md) 请一并保留。场地沿用的数据和素材来源见上文。场景中出现的活动名称、商标、雕塑和学校标识等仍涉及各自权利人。

图书馆的“圖書館”三个字由[芫荽 Iansui](https://github.com/ButTaiwan/iansui) 字形生成固定网格，字体版权归 The Iansui Project Authors 所有，见 [SIL OFL 1.1](LICENSES/Iansui-OFL.txt)。校史馆南立面复用项目既有的简化标记和排字。
