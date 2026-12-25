<!--
| Date | Summary | Reason | Ticket | Model |
| 2026-12-24 | Credit the vendored Sally plugin SDK. | The Salamatrix overlay compiles against Sally 1.0.54 SDK 109. | | Grok 4.7 |
| 2026-12-23 | Update Prism.js to 1.30.0. | Version 1.29.0 has a known vulnerability (CVE-2024-53382). | | Claude Opus 5.6 |
| 2026-12-11 | 标注 Tandem Commander SDK 参考来源。 | 记录插件兼容性所依据的接口来源。 | | openrouter/openai/gpt-6-luna-pro |
| 2026-12-03 | Credit Phil Harvey’s Canon CRW documentation. | Identify the format and tag references used by PictView. | | GPT-6 |
| 2026-12-03 | Record the KillerScan window launch. | The viewer opens the official GPLv3 application on request and does not vendor it. | | Grok 4.7 |
| 2026-12-03 | Note the engine speed test and vendor refresh. | The scanner calls those MPL APIs on request and still omits the GPLv3 application. | | Grok 4.7 |
| 2026-12-02 | Attribute KillerScan.Engine 1.9.9. | Record the MPL-2.0 library used by Network Scanner. | | Grok 4.7 |
| 2026-11-07 | 保持第三方通知仅包含外部组件并同步本地化通知。 | 删除归属文档中的实现和移植历史。 |  | GPT-5.6 |
| 2026-11-06 | Credit pd4d10/json-viewer for JSON Web Viewer. | Salamatrix WebView2 JSON 扩展提供该渲染器。 |  | Composer |
| 2026-11-04 | Rename the product to Open Samandarin. | Distinguish this community fork from upstream Open Salamander. | https://github.com/KRtkovo-eu-AI/salamander/issues/776 | Grok 4.7 |
-->
# 第三方软件声明

[Open Samandarin](https://samandarin.net/) 基于众多作者、维护者和项目的工作成果构建。本页记录了应用程序及其插件所使用的组件、代码、 ideas 和工具。感谢所有在此列出的人员，使他们的工作得以共享。

## 核心应用程序和共享库

| 组件 | 用途 | 归属和许可证说明 |
| --- | --- | --- |
| REGEXP | 正则表达式匹配 | Copyright (C) 1986 Henry Spencer, University of Toronto. |
| AES 代码 | 加密例程 | 由 Dr Brian Gladman 编写。Copyright (C) 2001 Dr Brian Gladman. |
| PNGLite | PNG 图像支持 | 基于 Daniel Karling 的 PNGLite。Copyright (C) 2007 Daniel Karling. |
| Nano SVG | SVG 解析/渲染支持 | Copyright (c) 2013-2014 Mikko Mononen. 用于主程序工具栏/菜单图标以及 PictView 插件中的 SVG 查看（适用 NanoSVG 限制：无 CSS、文本和滤镜支持有限）。 |
| PictView deflate inflater | PictView 插件 | 用于 XCF 图块、PNG IDAT、SKP ZIP 以及压缩 3DM 预览的 deflate/zlib 解压器。位读取与 Huffman 表遵循 Mark Adler 的 puff。Copyright (C) 2002-2013 Mark Adler。zlib 许可。 |
| openNURBS 3DM preview layout | PictView plugin | Rhinoceros `.3dm` properties-table preview chunks and `ON_WindowsBitmap::ReadCompressed` layout follow [McNeel openNURBS](https://github.com/mcneel/opennurbs). Copyright (c) Robert McNeel & Associates. Used as a format reference only; openNURBS itself is not bundled. |
| SQLite | 嵌入式数据库支持 | SQLite 处于公共领域。 |
| Tandem Commander 111 接口 | 与 Tandem Commander 插件的可选互操作支持 | 宿主 ABI 和请求语义依据 Pavel Stupka 发布的 Tandem Commander 接口，GPL-2.0-or-later。来源：[tandemcommander/tandemcommander](https://github.com/tandemcommander/tandemcommander)。Git Client 本身不随附。 |
| LibTomCrypt | 校验和插件加密原语 | LibTomCrypt 处于公共领域。正如 Tom St Denis 所写："就像所有优质软件应该的那样。" |
| LGPL 库 | 共享第三方库 | 根据 GNU Library General Public License 授权。本软件附带许可证副本。 |
| Unicode 和 Win32 长路径 | 文件名处理部分 | Samandarin 包含源自 [Sally](https://github.com/0xeb/sally) 的 fork [Elias Bachaalany (0xeb)](https://github.com/0xeb) 的代码和实现工作，或大量受其启发。根据 GNU Library General Public License 授权。 |
| Sally plugin SDK 109 | 面向原版 Sally 的 Salamatrix 叠加层 | 取自 [Sally](https://github.com/0xeb/sally) 1.0.54，作者 Elias Bachaalany (0xeb) 与 Sally 贡献者，基于 Open Salamander Authors 的 Open Salamander SDK。GPL-2.0-or-later。仅用于构建仅插件叠加层；不修改 Sally 宿主源码。 |
| Lua 5.5.0 | Salamatrix Lua Runtime 随附的解释器 | [Lua.org, PUC-Rio](https://www.lua.org/)，由固定的 vcpkg `lua[tools]` 包安装。Copyright (c) 1994-2025 Lua.org, PUC-Rio。MIT 许可证；完整声明以 `plugins/extension-runtimes/luaruntime/runtime/LICENSE-LUA.txt` 分发。 |
| win32-darkmodelib | 共享对话框和 Salamatrix 对话框的原生 Windows 深色模式支持 | 来自 [ozone10/win32-darkmodelib](https://github.com/ozone10/win32-darkmodelib)，commit `b58eb027c4a114c1b1c8fd09870ead982f1b1e72`。Mozilla Public License 2.0，部分代码采用 MIT 许可证。; see `src/third_party/darkmodelib/LICENSE.md` and `LICENSE-MIT.md`. |
| KillerScan.Engine 1.9.9 | 用于“网络扫描器”扩展的本地网络发现 | Steve the Killer 的库，版权 2026，MPL-2.0，未标记为与次级许可证不兼容。NuGet 包 1.9.9。源码：[SteveTheKiller/KillerScan](https://github.com/SteveTheKiller/KillerScan) commit `3fdb6c81df3ae663e6c71344a6eece56e2783a8d` 的 `Engine/`。许可文本：`src/extensions/network-scanner/host/KillerScan.Engine.LICENSE`。宿主和脚本为 GPL-2.0-or-later。它们按请求调用引擎进行发现、可选的速度测试和可选的厂商数据库刷新。查看器会为所选网络启动官方 KillerScan 窗口。该 GPLv3 应用程序仅在用户要求时下载，不会复制到此仓库；其终端和更新检查仍留在上游项目中。 |
| llama.cpp | SalamatrixAI 按需本地 CPU 推理可执行文件 | [ggml-org/llama.cpp](https://github.com/ggml-org/llama.cpp)，固定版本 `b10107`。MIT 许可证。 The configuration downloader retrieves the runtime and its license notice directly for the user. |
| Qwen2.5-Coder 1.5B Instruct GGUF | 推荐的 SalamatrixAI 本地模型 | [Qwen/Qwen2.5-Coder-1.5B-Instruct-GGUF](https://huggingface.co/Qwen/Qwen2.5-Coder-1.5B-Instruct-GGUF)，固定的 `q4_k_m` 文件。Apache License 2.0。 The configuration downloader retrieves the model and license notice directly for the user. |
| Qwen2.5-Coder 0.5B Instruct GGUF | 仅支持英文提示的轻量 SalamatrixAI 本地模型 | [Qwen/Qwen2.5-Coder-0.5B-Instruct-GGUF](https://huggingface.co/Qwen/Qwen2.5-Coder-0.5B-Instruct-GGUF)，固定的 `q4_k_m` 文件。Apache License 2.0。 The configuration downloader retrieves the model and license notice directly for the user. |
| Test Reporter | 拉取请求测试结果报告 | [dorny/test-reporter](https://github.com/dorny/test-reporter)，用于 GitHub Actions。MIT 许可证。 It publishes JUnit and Python xUnit results as Checks and workflow summaries. |
| pytest | CI 中的 Python 测试执行和 xUnit 报告生成 | [pytest-dev/pytest](https://github.com/pytest-dev/pytest)。MIT 许可证。 |
| cursor-sdk | Optional Python SDK for batch SLT translation through the Cursor API | Used only by `tools/localization/translate_slt_with_openai.py` when `-Provider cursor` is selected. Install with `pip install cursor-sdk`. |
| OpenRouter API | Optional remote provider for batch SLT translation | Used by `tools/localization/translate_slt_with_openai.py` by default with the `openai/gpt-5.4-nano` model. Requires a user-supplied `OPENROUTER_API_KEY`; no key is stored in the repository. |

## 归档、压缩和磁盘映像插件

| 组件 | 使用于 | 归属和许可证说明 |
| --- | --- | --- |
| 7-Zip | 7-ZIP 插件 | 7-Zip 文件归档库。Copyright (C) 1999-2026 Igor Pavlov. 在 GNU LGPL 下分发，带有针对 RAR 代码的 unRAR 限制。 |
| zlib | ZIP 插件 | ZIP 插件的部分内容使用 zlib。Copyright (C) 1995-2002 Jean-loup Gailly 和 Mark Adler。 |
| bzip2 | TAR 插件 | bzip2 库。Copyright (C) 1996-2000 Julian R Seward。 |
| ARJ 解压库 | UnARJ 插件 | 由 ARJ Software, Inc. 编写的解压库。Copyright (C) 1990-1997 ARJ Software, Inc. |
| Microsoft CAB 解压库 | UnCAB 插件 | 由 Microsoft Corporation 编写的解压库。Copyright (C) Microsoft Corporation 1993-1997. |
| UnRAR | UnRAR 插件 | 由 Alexander Roshal 编写的解压库。Copyright (C) 1993-2026 Alexander Roshal. 在 unRAR 许可证下分发。vcpkg 流水线为 UnRAR 插件运行时 DLL 安装 `unrar` 包。 |
| ISZ SDK | UnISO 插件 | UnISO 插件的部分内容使用 ISZ SDK。Copyright (C) 2002-2006 EZB Systems, Inc. 保留所有权利。 |
| CHMLIB | UnCHM 插件 | CHMLIB 库。Copyright (C) 2001-2010 Jed Wing. |

## 查看器、媒体和文件格式插件

| 组件或作者 | 使用于 | 归属和许可证说明 |
| --- | --- | --- |
| Tomas Jelinek | Multimedia Viewer 插件 | 包含由 Tomas Jelinek 编写的软件。Copyright (C) 2003-2026 Tomas Jelinek. |
| TagLib 2.3 | Multimedia Viewer 插件 | 由 Scott Wheeler 和 TagLib 贡献者开发的音频元数据程序库。用于 Ogg Vorbis、Opus、FLAC、MP4、APE、WavPack、TrueAudio、AIFF、DSD、Matroska/WebM 及相关格式的 Unicode 元数据和音频属性。根据 GNU LGPL 2.1 或 Mozilla Public License 1.1 分发。源代码：https://github.com/taglib/taglib |
| 内置查看器 | Unicode 查看器部分 | Samandarin 包含源自 [Sally](https://github.com/0xeb/sally) 的 fork [Elias Bachaalany (0xeb)](https://github.com/0xeb) 的代码和实现工作，或大量受其启发。根据 GNU Library General Public License 授权。 |
| Jan Patera | PictView 插件 | PictView 插件的部分内容由 Jan Patera 授权。Copyright (C) 1994-2026 Jan Patera. |
| libexif | PictView 插件 | PictView 插件的部分内容使用 libexif。Copyright (C) 2001-2019 Curtis Galloway 和 Lutz Muller. |
| Phil Harvey (ExifTool) | PictView 插件 | PictView 的元数据读取器在开发时参考了 [Canon CRW（CIFF）文件格式说明](https://exiftool.org/canon_raw.html) 和[标签定义](https://exiftool.org/TagNames/CanonRaw.html)。 |
| Newtonsoft.Json 13.0.3 | JSON Viewer 插件 | 由 James Newton-King 提供，在 MIT 许可证下发布。 |
| Microsoft .NET Framework 4.8 | JSON Viewer 插件 | 由 Microsoft Corporation 根据 Microsoft .NET Framework 许可条款提供。 |
| pd4d10/json-viewer 2.2.0 | JSON Viewer (nodeJS) Salamatrix 扩展 | Rongjian Zhang 为 Chromium 移植的 Firefox JSON Viewer（[pd4d10/json-viewer](https://github.com/pd4d10/json-viewer)）。封装采用 MIT 许可证；附带 UI 包含 Mozilla DevTools JSON Viewer 代码（MPL-2.0）和 React（MIT）。以 `src/extensions/json-viewer-nodejs/vendor/pd4d10-json-viewer/` 形式提供（来自 Chrome 网上应用店软件包的 `content-script.js`）。 |
| Prism.js 1.30.0 | Viewer Frame（Salamatrix 和 Prism Text Viewer） | 由 Lea Verou 和 PrismJS 贡献者提供，在 MIT 许可证下发布。 |
| Microsoft.Web.WebView2 1.0.2420.47 | Viewer Frame | 由 Microsoft Corporation 提供，在 BSD 3-Clause 许可证下分发。 |
| Markdig 0.36.2 | 用于 WebView2 Render Viewer 的 MarkdigRenderer | 由 Alexandre Mutel 和贡献者提供，在 BSD 2-Clause 许可证下发布。 |

## 网络、同步和设备插件

| 组件或作者 | 使用于 | 归属和许可证说明 |
| --- | --- | --- |
| OpenSSL | FTP Client 插件和 SFTP 依赖项 | Copyright (c) 1998-2026 The OpenSSL Project Authors. 保留所有权利。OpenSSL 1.0.x 在 OpenSSL 和原始 SSLeay 许可证下分发。OpenSSL 3.x 在 Apache License 2.0 下分发。vcpkg 流水线为 FTP 插件兼容性 DLL 和 SFTP 插件依赖项安装 OpenSSL。 |
| libssh2 | SFTP 插件 | 由 Daniel Stenberg、Simon Josefsson 和 libssh2 贡献者提供。在 BSD 3-Clause 许可证下分发。vcpkg 流水线为 SFTP 插件依赖项安装 `libssh2` 包。 |
| Dupl3xx | SFTP 插件 | 插件由 Dupl3xx 编写和维护。源代码仓库：[salamander-sftp-plugin](https://github.com/Dupl3xx/salamander-sftp-plugin)。 |
| Martin Prikryl | WinSCP 插件 | WinSCP 插件的部分内容由 Martin Prikryl 授权。Copyright (C) 2000-2026 Martin Prikryl. |
| Juraj Rojko | Windows Mobile 插件 | 包含由 Juraj Rojko 编写的软件。Copyright (C) 2003-2026 Juraj Rojko. |
| Microsoft .NET Framework 4.8 | Samandarin Update Notifier 插件 | 由 Microsoft Corporation 根据 Microsoft .NET Framework 许可条款提供。 |

## 硬件监控器扩展

| 组件 | 用途 | 归属和许可证说明 |
| --- | --- | --- |
| HardView | 硬件监控器扩展 | C++/CLI 桥接库，用于硬件监控。Copyright (c) 2025 gafoo。根据 MIT License 授权。源代码：[gafoo173/HardView](https://github.com/gafoo173/HardView)。 |
| LibreHardwareMonitorLib 0.9.6.0 | 硬件监控器扩展 | .NET 硬件监控库。LibreHardwareMonitorLib 根据 GNU General Public License v3.0 授权。源代码：[LibreHardwareMonitor/LibreHardwareMonitor](https://github.com/LibreHardwareMonitor/LibreHardwareMonitor)。 |
| HidSharp 2.6.4.0 | 硬件监控器扩展 | HID 设备访问库，LibreHardwareMonitorLib 的传递依赖项。Copyright (C) 2010 James F. Bellinger。根据 GNU Lesser General Public License v3.0 授权。 |

## 用户界面、文档和 Markdown 渲染

| 组件或贡献 | 用途 | 归属和许可证说明 |
| --- | --- | --- |
| cmark-gfm | CommonMark 和 GitHub-Flavored Markdown 解析/渲染 | GitHub 对 `commonmark/cmark` 的分支，一个用 C 编写的 CommonMark 解析和渲染库及程序。Copyright (C) 2009 Public Software Group e. V., Berlin, Germany; Copyright (C) 2012 Vicent Marti; Copyright (C) 2012 GitHub, Inc.; Copyright (C) 2014-2015 John MacFarlane; Copyright (c) 2013 Karl Dubost. |
| github-markdown-css | Markdown 文档样式 | Copyright (c) 2014 Dave Liepmann; Copyright (c) Sindre Sorhus; Copyright (c) 2016 Osmo Salomaa. |
| Tree View 面板更改 | Tree View 面板 | 基于 fgodoy 提出的更改。 |
| 本地化脚本 | 本地化工具部分 | Samandarin 包含从 [Sally](https://github.com/0xeb/sally) 的 fork [Elias Bachaalany (0xeb)](https://github.com/0xeb) 改编或大量受其启发的本地化工具。根据 GNU Library General Public License 授权。 |
| 命令外壳模板 SVG 图标 | Windows Terminal 配置文件菜单图标 | SVG 图形改编自 Microsoft 产品图标和 SVG Repo 的 Azure Cloud Shell 图标。 |
