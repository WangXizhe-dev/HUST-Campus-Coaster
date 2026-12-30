# 紫菘与西区 · Blender 分区模型

[查看相对原作的逐项改动与推荐机位](../CHANGELOG.md)

查看完整街区时，下载整个分支，或保留下面这一组文件的相对位置。用 Blender 打开 [西区总览.blend](../models/西区总览.blend)，在时间轴输入帧号，按小键盘 `0` 切换相机视图。已用 Blender 5.3.1 测试。

```text
models/
├── 西区总览.blend
└── west/
    └── 15 个 .blend 分区文件
```

总览通过相对路径链接各分区，单独下载总览会缺少模型。场景保留 179 个机位。以下预览使用同一套文件渲染。

| 第 25 帧 · 紫菘与百惠园 | 第 1 帧 · 紫菘学生活动中心 |
| --- | --- |
| ![紫菘片区俯瞰](west/west-025.jpg) | ![学生活动中心入口](west/west-001.jpg) |
| 第 133 帧 · 西一、西二与学生公寓 | 第 173 帧 · 西庭 |
| ![食堂街](west/west-133.jpg) | ![西庭](west/west-173.jpg) |
| 第 107 帧 · 网球场 | 第 3 帧 · 能源学院与西侧实验室 |
| ![网球场](west/west-107.jpg) | ![能源学院](west/west-003.jpg) |

## 按地块编辑

可直接打开下表中的单个文件。总览中的链接对象默认只读，修改分区后保存、重新打开总览即可检查衔接。分区沿用校园世界坐标，长度单位为米，Z 轴向上。移动整栋建筑时选择名称含“总控”的父对象，避免立面与附属物错位。

| 分区 | 主要内容 | 对象数 |
| --- | --- | ---: |
| [apartments](../models/west/apartments.blend) | 紫菘 1–7、9–14、17、18 栋，能动学院、长车棚与联络路 | 950 |
| [courtyards](../models/west/courtyards.blend) | 紫菘 15 栋、西庭、快递驿站、车棚与停车坪 | 685 |
| [roundabouts](../models/west/roundabouts.blend) | 紫菘 8 栋、4 栋临街立面、西圆盘与雕塑 | 201 |
| [east-ring](../models/west/east-ring.blend) | 东圆盘、西十楼、沿街商铺、美食屋与非机动车 | 612 |
| [activity](../models/west/activity.blend) | 学生活动中心、中庭回廊、展陈、艺术学院、红楼外场 | 287 |
| [square](../models/west/square.blend) | 紫菘广场、林下步道、阅报栏、保安亭、绿色通信研究中心 | 685 |
| [baihui](../models/west/baihui.blend) | 百惠园、东西通道、充电车棚与网球场 | 571 |
| [dining](../models/west/dining.blend) | 西一、西二学生食堂、菘邻里、天桥、西华园 | 250 |
| [north](../models/west/north.blend) | 西操场、坡顶学生公寓、食堂北街及转角 | 101 |
| [redwoods](../models/west/redwoods.blend) | 网球场北侧水杉路和运动场西路接坡 | 75 |
| [grove](../models/west/grove.blend) | 紫菘林荫道树群 | 701 |
| [academic](../models/west/academic.blend) | 清洁能源大楼、煤燃烧实验室红白楼、电气学院与碳中和广场、化学与化工学院、西五楼、西七楼、沿街停车带 | 160 |
| [energy-street](../models/west/energy-street.blend) | 实验室东门、围墙、西侧实验室与休憩平台 | 45 |
| [energy-court](../models/west/energy-court.blend) | 竹岛水庭、步道、附房、设备带与林地 | 188 |
| [site](../models/west/site.blend) | 原场地、北侧路口、轻量路网、灯光与机位 | 2,396 |

前 14 个分区有 5,511 个对象，配合场地共 7,907 个。这里采用轻量版场地，部分背景材质使用顶点色，所需树叶贴图已内嵌。西区总览供独立编辑与渲染，原有 C++ 过山车路线和场景加载方式保持不变。

## 协作与检查

开始前可在 Issue 中说明地块和机位，尽量让不同贡献者修改不同的分区文件。提交时附相同机位的前后对照图，并标明模型、贴图等素材来源和许可。不要随模型提交本机路径、临时备份或参考照片。

在仓库根目录执行以下命令检查已发布文件的校验值，以及总览中的相对链接、相机和内嵌资源。第二条命令需要将 Blender 加入 PATH。

```sh
python coast.py verify
blender -b "models/西区总览.blend" --python-exit-code 1 -P tools/check_west.py
```

有意更新模型后，请同步修改 `checksums.json` 中对应文件的 SHA-256。署名与来源见 [素材许可](../LICENSES/ASSETS.md) 和 [来源说明](../NOTICE.md)。
