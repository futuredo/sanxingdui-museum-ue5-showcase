# 开源范围与清理审计

本文件记录这次公开发布时保留与排除的边界，目标是把约 3.2GB 的本地 UE 项目整理成一个适合 GitHub 公共仓库的干净展示版。

## 保留内容

- `museum.uproject`
- `Config/`
- `Source/`
- `Docs/`
- `Docs/screenshots/AutoScreenshot.png`

## 排除规则

- 不上传 `.git/`、`.DS_Store`、`Saved/`、`DerivedDataCache/`、`Binaries/`、`Intermediate/`、`Build/`
- 不上传缓存、Autosaves、SourceControl、构建产物、证书、密钥、token/secret
- 不上传任何超过 50MB 的文件
- 不上传无法确认可公开分发权利的 `Content` 二进制资源
- 不上传疑似第三方版权视频素材

## 原始项目体积概览

```text
3.2G  project root
1.4G  Content
1.2G  Intermediate
589M  Binaries
592K  Saved
132K  Source
36K   Config
28K   Docs
```

## Content 顶层目录体积

```text
541M  Content/Museum
398M  Content/Characters
368M  Content/Movies
71M   Content/Sound
33M   Content/__ExternalActors__
11M   Content/Font
11M   Content/UI
1.2M  Content/UMG
304K  Content/ThirdPerson
124K  Content/GameMode
```

## 发现的最大文件

```text
267.97 MB  Content/Movies/Vedio.mp4
100.14 MB  Content/Movies/video_三星堆宣传片（三星堆博物馆）_0_副本.mp4
36.12 MB   Content/Characters/Mannequins/Meshes/SKM_Quinn.uasset
34.31 MB   Content/Characters/Mannequins/Meshes/SKM_Manny.uasset
33.19 MB   Content/Museum/Textures/Decorations/1/MTAwMDY_.uasset
27.13 MB   Content/Museum/Mesh/architecture/Light.uasset
24.98 MB   Content/Museum/Mesh/architecture/jiashan2.uasset
```

## 为什么没有上传 Content

虽然原工程中存在一些小体积 UI/蓝图资源，但这次公开版本仍然选择 **全部不上传原始 `Content` 二进制资产**，原因如下：

- 场景、美术、角色、视频和音频资源的版权边界无法在此次整理中逐项确认。
- 多数核心展示效果依赖 `Museum`、`Characters`、`Movies` 等大目录，直接上传会让仓库迅速膨胀。
- 公开视频素材存在明确排除项，且角色/模板资源与项目自制资源混合，拆分成本高、误传风险高。
- 用文档化方式公开项目结构与实现思路，更符合这次“干净展示版”的目标。

## 已做的配置清理

- 从 `Config/DefaultEngine.ini` 中清空 `SecurityToken`
- 关闭 Android File Server 的默认启用和网络连接配置
- 新增 `.gitignore` 覆盖 UE 常见缓存、构建产物和媒体文件

## 发布前校验结论

- 发布目录中不存在 `Saved/`、`Binaries/`、`Intermediate/`、`DerivedDataCache/`、`Build/`
- 发布目录中不存在超过 50MB 的文件
- 发布目录中不包含原始视频素材
- 展示截图已从 `Saved/AutoScreenshot.png` 单独复制到 `Docs/screenshots/AutoScreenshot.png`
