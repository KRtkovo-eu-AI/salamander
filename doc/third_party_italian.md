<!--
| Date | Summary | Reason | Ticket | Model |
| 2026-12-24 | Credit the vendored Sally plugin SDK. | The Salamatrix overlay compiles against Sally 1.0.54 SDK 109. | | Grok 4.7 |
| 2026-12-23 | Update Prism.js to 1.30.0. | Version 1.29.0 has a known vulnerability (CVE-2024-53382). | | Claude Opus 5.6 |
| 2026-12-11 | Attribuire il riferimento all'SDK Tandem Commander. | Documentare la fonte dell'interfaccia usata per la compatibilità dei plugin. | | openrouter/openai/gpt-6-luna-pro |
| 2026-12-03 | Credit Phil Harvey’s Canon CRW documentation. | Identify the format and tag references used by PictView. | | GPT-6 |
| 2026-12-03 | Record the KillerScan window launch. | The viewer opens the official GPLv3 application on request and does not vendor it. | | Grok 4.7 |
| 2026-12-03 | Note the engine speed test and vendor refresh. | The scanner calls those MPL APIs on request and still omits the GPLv3 application. | | Grok 4.7 |
| 2026-12-02 | Attribute KillerScan.Engine 1.9.9. | Record the MPL-2.0 library used by Network Scanner. | | Grok 4.7 |
| 2026-11-07 | Limitare gli avvisi di terze parti ai componenti esterni e sincronizzare gli avvisi localizzati. | Rimuovere la cronologia di implementazione e porting dal documento di attribuzione. |  | GPT-5.6 |
| 2026-11-06 | Credit pd4d10/json-viewer for JSON Web Viewer. | L’estensione JSON Salamatrix WebView2 fornisce questo renderer. |  | Composer |
| 2026-11-04 | Rename the product to Open Samandarin. | Distinguish this community fork from upstream Open Salamander. | https://github.com/KRtkovo-eu-AI/salamander/issues/776 | Grok 4.7 |
-->
# Avvisi sul software di terze parti

[Open Samandarin](https://samandarin.net/) builds on the work of many authors, maintainers, and
projects. This page records the components, code, ideas, and tooling that are
used by the application and its plugins. Thank you to everyone listed here for
making their work available.

## Applicazione principale e librerie condivise

| Componente | Utilizzato per | Note su attribuzione e licenza |
| --- | --- | --- |
| REGEXP | Regular expression matching | Copyright (C) 1986 Henry Spencer, University of Toronto. |
| AES code | Cryptographic routines | Written by Dr Brian Gladman. Copyright (C) 2001 Dr Brian Gladman. |
| PNGLite | PNG image support | Based on PNGLite by Daniel Karling. Copyright (C) 2007 Daniel Karling. |
| Nano SVG | SVG parsing/rendering support | Copyright (c) 2013-2014 Mikko Mononen. Utilizzato per le icone della barra degli strumenti e dei menu dell'applicazione principale e dal plugin PictView per la visualizzazione SVG (limiti NanoSVG: nessun CSS, testo e filtri limitati). |
| Inflater deflate di PictView | Plugin PictView | Inflater deflate/zlib per tile XCF, IDAT PNG, ZIP SKP e anteprime 3DM compressi. Lettore di bit e Huffman seguono puff di Mark Adler. Copyright (C) 2002-2013 Mark Adler. Licenza zlib. |
| openNURBS 3DM preview layout | PictView plugin | Rhinoceros `.3dm` properties-table preview chunks and `ON_WindowsBitmap::ReadCompressed` layout follow [McNeel openNURBS](https://github.com/mcneel/opennurbs). Copyright (c) Robert McNeel & Associates. Used as a format reference only; openNURBS itself is not bundled. |
| SQLite | Embedded database support | SQLite is in the Public Domain. |
| Interfaccia Tandem Commander 111 | Interoperabilità facoltativa con i plugin Tandem Commander | L'ABI host e la semantica delle richieste seguono l'interfaccia pubblicata di Tandem Commander di Pavel Stupka, GPL-2.0-or-later. Fonte: [tandemcommander/tandemcommander](https://github.com/tandemcommander/tandemcommander). Git Client non è incluso. |
| LibTomCrypt | Checksum plugin cryptographic primitives | LibTomCrypt is public domain. As Tom St Denis wrote: "As should all quality software be." |
| LGPL libraries | Shared third-party libraries | Licensed under the GNU Library General Public License. A copy of the license is included with this software. |
| Unicode and Win32 Long Paths | Filename handling portions | Samandarin includes filename handling code and implementation work derived from, or substantially informed by, fork [Sally](https://github.com/0xeb/sally) by [Elias Bachaalany (0xeb)](https://github.com/0xeb). Licensed under the GNU Library General Public License. |
| Sally plugin SDK 109 | Overlay Salamatrix per Sally originale | Ripreso da [Sally](https://github.com/0xeb/sally) 1.0.54 di Elias Bachaalany (0xeb) e dai contributori di Sally, basato sull'SDK Open Salamander di Open Salamander Authors. GPL-2.0-or-later. Usato solo per compilare l'overlay dei plugin; i sorgenti dell'host Sally non vengono modificati. |
| Lua 5.5.0 | Bundled interpreter for the Salamatrix Lua Runtime | [Lua.org, PUC-Rio](https://www.lua.org/), installed from the pinned vcpkg `lua[tools]` package. Copyright (c) 1994-2025 Lua.org, PUC-Rio. MIT License; the complete notice is distributed as `plugins/extension-runtimes/luaruntime/runtime/LICENSE-LUA.txt`. |
| win32-darkmodelib | Native Windows dark-mode support for shared and Salamatrix dialogs | Vendored from [ozone10/win32-darkmodelib](https://github.com/ozone10/win32-darkmodelib), commit `b58eb027c4a114c1b1c8fd09870ead982f1b1e72`. Copyright (c) 2025-2026 ozone10. Licensed under the Mozilla Public License 2.0, with portions under the MIT License; see `src/third_party/darkmodelib/LICENSE.md` and `LICENSE-MIT.md`. |
| KillerScan.Engine 1.9.9 | Individuazione della rete locale per l'estensione Scanner di rete | Libreria di Steve the Killer, copyright 2026, MPL-2.0, non contrassegnata come incompatibile con licenze secondarie. Pacchetto NuGet 1.9.9. Sorgente: [SteveTheKiller/KillerScan](https://github.com/SteveTheKiller/KillerScan) commit `3fdb6c81df3ae663e6c71344a6eece56e2783a8d` in `Engine/`. Testo della licenza: `src/extensions/network-scanner/host/KillerScan.Engine.LICENSE`. Host e script sono GPL-2.0-or-later. Chiamano il motore per l'individuazione, un test di velocità facoltativo e un aggiornamento facoltativo del database dei produttori. Il visualizzatore avvia la finestra ufficiale di KillerScan per la rete selezionata. Quella applicazione GPLv3 viene scaricata solo su richiesta dell'utente e non è copiata in questo repository; il terminale e il controllo degli aggiornamenti restano nel progetto originale. |
| llama.cpp | On-demand CPU inference executable for SalamatrixAI | [ggml-org/llama.cpp](https://github.com/ggml-org/llama.cpp), pinned release `b10107`. MIT License; the configuration downloader retrieves the runtime and its license notice directly for the user. |
| Qwen2.5-Coder 1.5B Instruct GGUF | Recommended local SalamatrixAI model | [Qwen/Qwen2.5-Coder-1.5B-Instruct-GGUF](https://huggingface.co/Qwen/Qwen2.5-Coder-1.5B-Instruct-GGUF), pinned `q4_k_m` file. Apache License 2.0; the configuration downloader retrieves the model and license notice directly for the user. |
| Qwen2.5-Coder 0.5B Instruct GGUF | Lightweight, English-prompt-only local SalamatrixAI model | [Qwen/Qwen2.5-Coder-0.5B-Instruct-GGUF](https://huggingface.co/Qwen/Qwen2.5-Coder-0.5B-Instruct-GGUF), pinned `q4_k_m` file. Apache License 2.0; the configuration downloader retrieves the model and license notice directly for the user. |
| Test Reporter | Pull-request test result reports | [dorny/test-reporter](https://github.com/dorny/test-reporter), used by GitHub Actions to publish JUnit and Python xUnit results as Checks and workflow summaries. MIT License. |
| pytest | Python test execution and xUnit report generation in pull-request CI | [pytest-dev/pytest](https://github.com/pytest-dev/pytest). MIT License. |
| cursor-sdk | Optional Python SDK for batch SLT translation through the Cursor API | Used only by `tools/localization/translate_slt_with_openai.py` when `-Provider cursor` is selected. Install with `pip install cursor-sdk`. |
| OpenRouter API | Optional remote provider for batch SLT translation | Used by `tools/localization/translate_slt_with_openai.py` by default with the `openai/gpt-5.4-nano` model. Requires a user-supplied `OPENROUTER_API_KEY`; no key is stored in the repository. |

## Plugin di archiviazione, compressione e immagini disco

| Componente | Utilizzato in | Note su attribuzione e licenza |
| --- | --- | --- |
| 7-Zip | 7-ZIP plugin | 7-Zip file archiver library. Copyright (C) 1999-2026 Igor Pavlov. Distributed under the GNU LGPL, with the unRAR restriction for the RAR code. |
| zlib | ZIP plugin | Portions of the ZIP plugin use zlib. Copyright (C) 1995-2002 Jean-loup Gailly and Mark Adler. |
| bzip2 | TAR plugin | bzip2 library. Copyright (C) 1996-2000 Julian R Seward. |
| ARJ decompression library | UnARJ plugin | Decompression library written by ARJ Software, Inc. Copyright (C) 1990-1997 ARJ Software, Inc. |
| Microsoft CAB decompression library | UnCAB plugin | Decompression library written by Microsoft Corporation. Copyright (C) Microsoft Corporation 1993-1997. |
| UnRAR | UnRAR plugin | Decompression library written by Alexander Roshal. Copyright (C) 1993-2026 Alexander Roshal. Distributed under the unRAR license. The vcpkg pipeline installs the `unrar` package for the UnRAR plugin runtime DLL. |
| ISZ SDK | UnISO plugin | Portions of the UnISO plugin use ISZ SDK. Copyright (C) 2002-2006 EZB Systems, Inc. All rights reserved. |
| CHMLIB | UnCHM plugin | CHMLIB library. Copyright (C) 2001-2010 Jed Wing. |

## Plugin per visualizzatori, contenuti multimediali e formati di file

| Componente o autore | Utilizzato in | Note su attribuzione e licenza |
| --- | --- | --- |
| Tomas Jelinek | Multimedia Viewer plugin | Includes software written by Tomas Jelinek. Copyright (C) 2003-2026 Tomas Jelinek. |
| TagLib 2.3 | Plugin Multimedia Viewer | Libreria di metadati audio di Scott Wheeler e dei collaboratori di TagLib. Utilizzata per metadati Unicode e proprietà audio nei formati Ogg Vorbis, Opus, FLAC, MP4, APE, WavPack, TrueAudio, AIFF, DSD, Matroska/WebM e correlati. Distribuita secondo GNU LGPL 2.1 o Mozilla Public License 1.1. Sorgente: https://github.com/taglib/taglib |
| Internal viewer | Unicode viewer portions | Samandarin includes code and implementation work derived from, or substantially informed by, fork [Sally](https://github.com/0xeb/sally) by [Elias Bachaalany (0xeb)](https://github.com/0xeb). Licensed under the GNU Library General Public License. |
| Jan Patera | PictView plugin | Portions of the PictView plugin are licensed from Jan Patera. Copyright (C) 1994-2026 Jan Patera. |
| libexif | PictView plugin | Portions of the PictView plugin use libexif. Copyright (C) 2001-2019 Curtis Galloway and Lutz Muller. |
| Phil Harvey (ExifTool) | Plugin PictView | La [descrizione del formato Canon CRW (CIFF)](https://exiftool.org/canon_raw.html) e le [definizioni dei tag](https://exiftool.org/TagNames/CanonRaw.html) sono servite da riferimento per lo sviluppo del lettore di metadati di PictView. |
| Newtonsoft.Json 13.0.3 | JSON Viewer plugin | By James Newton-King, released under the MIT License. |
| Microsoft .NET Framework 4.8 | JSON Viewer plugin | Provided by Microsoft Corporation under the Microsoft .NET Framework license terms. |
| pd4d10/json-viewer 2.2.0 | Estensione Salamatrix JSON Viewer (nodeJS) | Port del JSON Viewer di Firefox per Chromium di Rongjian Zhang ([pd4d10/json-viewer](https://github.com/pd4d10/json-viewer)). Licenza MIT per il wrapper; l’UI inclusa contiene codice Mozilla DevTools JSON Viewer sotto MPL-2.0 e React sotto MIT. Fornito come `src/extensions/json-viewer-nodejs/vendor/pd4d10-json-viewer/` (`content-script.js` dal pacchetto Chrome Web Store). |
| Prism.js 1.30.0 | Viewer Frame (Salamatrix e Prism Text Viewer) | Di Lea Verou e dei collaboratori PrismJS, rilasciato sotto la licenza MIT. |
| Microsoft.Web.WebView2 1.0.2420.47 | Viewer Frame | Di Microsoft Corporation, distribuito sotto la licenza BSD 3-Clause. |
| Markdig 0.36.2 | MarkdigRenderer per WebView2 Render Viewer | Di Alexandre Mutel e collaboratori, rilasciato sotto la licenza BSD 2-Clause. |

## Plugin di rete, sincronizzazione e dispositivi

| Component or author | Used in | Attribution and license notes |
| --- | --- | --- |
| OpenSSL | FTP Client plugin and SFTP dependencies | Copyright (c) 1998-2026 The OpenSSL Project Authors. All rights reserved. OpenSSL 1.0.x is distributed under the OpenSSL and original SSLeay licenses. OpenSSL 3.x is distributed under the Apache License 2.0. The vcpkg pipeline installs OpenSSL for the FTP plugin compatibility DLLs and for the SFTP plugin dependencies. |
| libssh2 | SFTP plugin | By Daniel Stenberg, Simon Josefsson, and libssh2 contributors. Distributed under the BSD 3-Clause License. The vcpkg pipeline installs the `libssh2` package for the SFTP plugin dependencies. |
| Dupl3xx | SFTP plugin | Plugin authored and maintained by Dupl3xx. Source repository: [salamander-sftp-plugin](https://github.com/Dupl3xx/salamander-sftp-plugin). |
| Martin Prikryl | WinSCP plugin | Portions of the WinSCP plugin are licensed from Martin Prikryl. Copyright (C) 2000-2026 Martin Prikryl. |
| Juraj Rojko | Windows Mobile plugin | Includes software written by Juraj Rojko. Copyright (C) 2003-2026 Juraj Rojko. |
| Microsoft .NET Framework 4.8 | Samandarin Update Notifier plugin | Provided by Microsoft Corporation under the Microsoft .NET Framework license terms. |

## Estensione Monitor hardware

| Component | Used in | Attribution and license notes |
| --- | --- | --- |
| HardView | Hardware Monitor extension | C++/CLI bridge library for hardware monitoring. Copyright (c) 2025 gafoo. Licensed under the MIT License. Source: [gafoo173/HardView](https://github.com/gafoo173/HardView). |
| LibreHardwareMonitorLib 0.9.6.0 | Hardware Monitor extension | .NET hardware monitoring library. LibreHardwareMonitorLib is licensed under the GNU General Public License v3.0. Source: [LibreHardwareMonitor/LibreHardwareMonitor](https://github.com/LibreHardwareMonitor/LibreHardwareMonitor). |
| HidSharp 2.6.4.0 | Hardware Monitor extension | HID device access library, transitive dependency of LibreHardwareMonitorLib. Copyright (C) 2010 James F. Bellinger. Licensed under the GNU Lesser General Public License v3.0. |

## Interfaccia utente, documentazione e rendering Markdown

| Componente o contributo | Utilizzato per | Note su attribuzione e licenza |
| --- | --- | --- |
| cmark-gfm | CommonMark and GitHub-Flavored Markdown parsing/rendering | GitHub's fork of `commonmark/cmark`, a CommonMark parsing and rendering library and program in C. Copyright (C) 2009 Public Software Group e. V., Berlin, Germany; Copyright (C) 2012 Vicent Marti; Copyright (C) 2012 GitHub, Inc.; Copyright (C) 2014-2015 John MacFarlane; Copyright (c) 2013 Karl Dubost. |
| github-markdown-css | Markdown document styling | Copyright (c) 2014 Dave Liepmann; Copyright (c) Sindre Sorhus; Copyright (c) 2016 Osmo Salomaa. |
| Base of Tree View panel | Tree View panel | Based on changes proposed by fgodoy. |
| Localization scripts | Localization tooling portions | Samandarin includes localization tooling adapted from, or substantially informed by, fork [Sally](https://github.com/0xeb/sally) by [Elias Bachaalany (0xeb)](https://github.com/0xeb). Licensed under the GNU Library General Public License. |
| Command shell template SVG icons | Windows Terminal profile menu icons | SVG artwork adapted from Microsoft product icon shapes for PowerShell, Windows PowerShell, Windows Terminal, Command Prompt, and Visual Studio, and from the SVG Repo Azure Cloud Shell icon. |
