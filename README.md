# sanxingdui-museum-ue5-showcase

![Unreal Engine](https://img.shields.io/badge/Unreal%20Engine-5.3-0E1128?logo=unrealengine&logoColor=white)
![Showcase](https://img.shields.io/badge/Project-Digital%20Museum-8B6B2E)
![Scope](https://img.shields.io/badge/Open%20Source%20Scope-Code%20%26%20Docs-brightgreen)
![Status](https://img.shields.io/badge/Release-Clean%20Public%20Showcase-blue)

一个以三星堆为主题的 Unreal Engine 5 数字展馆展示版仓库。这个公开版本聚焦于 **C++ 运行时模块、交互设计说明、项目配置、展示截图与开源边界文档**，不包含大体积或版权边界不清的场景/视频/角色资源。

English summary: a cleaned public-facing UE5 showcase package for a Sanxingdui digital museum project, focused on runtime code, project configuration, and documentation instead of shipping the full proprietary content set.

![项目截图](Docs/screenshots/AutoScreenshot.png)

## 项目定位

这个仓库不是 3.2GB 原始工程的整包镜像，而是一个适合公开分享的展示版：

- 保留 UE5 项目入口、配置、C++ 交互模块与说明文档。
- 展示数字展馆的玩法结构、UMG/Slate UI 思路、场景漫游流程与展陈系统设计。
- 明确排除缓存、构建产物、视频素材、角色资源、场景美术资源和其他无法确认可公开分发的二进制内容。

## 功能亮点

- 三星堆主题数字展馆叙事，围绕面具、神树、太阳轮、神鸟等文化意象组织体验。
- 运行时增强模块 `MuseumProject`：不直接覆盖原蓝图流程，而是以非侵入方式补充导览、问答、文物打卡、互动剧场和档案系统。
- UMG / Slate 混合式 UI 体验：开始界面增强层、探索目标 HUD、导览手册、知识问答、神纹译码、探索档案、终章结算。
- 场景漫游与展陈系统：通过互动站点推进参观节点，串联影厅、展区与结算流程。
- 技术美术处理：针对 Preview 阴影提示和演示干扰做了运行时修复，降低展示阶段的视觉噪音。
- SaveGame 本地存档能力：记录路线、问答、打卡与小游戏状态。

## 项目结构

```text
.
├── museum.uproject
├── Config/                  # UE5 项目配置（已清理 AndroidFileServer token）
├── Source/                  # C++ 运行时模块与交互逻辑
├── Docs/                    # 项目说明、玩法文档、开源边界审计、截图
├── Content/
│   └── README.md            # 说明为何不公开上传原始 Content 资源
└── .gitignore               # UE 常见忽略规则 + 媒体/缓存排除
```

## 代码与系统看点

- `MuseumFeatureDirector`：负责运行时 UI 创建、开始界面轮询、互动站点生成、欢迎播报和展示期修复逻辑。
- `MuseumExperienceWidget`：承载主要 2D 交互界面和问答/档案/小游戏逻辑。
- `MuseumWorldStation`：以轻量 Actor 触发器方式推进展馆参观节点。
- `MuseumExperienceSaveGame`：保存探索档案与进度状态。

更多背景可见：

- [`Docs/MuseumProjectGameplayGuide.md`](Docs/MuseumProjectGameplayGuide.md)
- [`Docs/MuseumExperienceExtension.md`](Docs/MuseumExperienceExtension.md)
- [`Docs/OpenSourceScope.md`](Docs/OpenSourceScope.md)

## 运行方式

1. 使用 Unreal Engine 5.3 打开 `museum.uproject`。
2. 这个公开仓库默认 **不附带原始场景、美术、视频、角色与音频大资源**。
3. 如果你只想查看代码结构、项目配置和玩法设计，当前仓库已经足够。
4. 如果你想在本地还原完整演示，需要自行补齐对应 `Content/` 资源，并确保拥有这些资源的合法使用权。

## 开源内容边界

本仓库公开上传的内容以可审计、可分享的文本和代码资产为主：

- 已包含：`museum.uproject`、`Config/`、`Source/`、`Docs/`、展示截图、占位说明文件。
- 未包含：`Saved/`、`Binaries/`、`Intermediate/`、`DerivedDataCache/`、`Build/`、全部原始视频素材、超过 50MB 的文件、缓存、构建产物、以及版权边界不清的 `Content` 二进制资源。
- 已知明确排除：`Content/Movies/Vedio.mp4`、`Content/Movies/video_三星堆宣传片（三星堆博物馆）_0_副本.mp4`。

详细审计见 [`Docs/OpenSourceScope.md`](Docs/OpenSourceScope.md)。

## 适合谁看

- 想看 UE5 数字展馆项目如何组织交互流程的人。
- 想参考 UMG / Slate 混合 UI 结构、互动导览系统、SaveGame 玩法状态管理的人。
- 想做数字文博、交互展馆、虚拟展陈或课程展示项目的人。

## 说明

仓库内容以“公开展示版”而不是“完整商用素材包”为目标，重点是展示项目方法、交互设计和技术实现。
