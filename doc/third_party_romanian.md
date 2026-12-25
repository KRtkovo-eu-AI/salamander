<!--
| Date | Summary | Reason | Ticket | Model |
| 2026-12-24 | Credit the vendored Sally plugin SDK. | The Salamatrix overlay compiles against Sally 1.0.54 SDK 109. | | Grok 4.7 |
| 2026-12-23 | Update Prism.js to 1.30.0. | Version 1.29.0 has a known vulnerability (CVE-2024-53382). | | Claude Opus 5.6 |
| 2026-12-11 | Atribuirea referinței SDK-ului Tandem Commander. | Documentarea sursei interfeței folosite pentru compatibilitatea pluginurilor. | | openrouter/openai/gpt-6-luna-pro |
| 2026-12-03 | Credit Phil Harvey’s Canon CRW documentation. | Identify the format and tag references used by PictView. | | GPT-6 |
| 2026-12-03 | Record the KillerScan window launch. | The viewer opens the official GPLv3 application on request and does not vendor it. | | Grok 4.7 |
| 2026-12-03 | Note the engine speed test and vendor refresh. | The scanner calls those MPL APIs on request and still omits the GPLv3 application. | | Grok 4.7 |
| 2026-12-02 | Attribute KillerScan.Engine 1.9.9. | Record the MPL-2.0 library used by Network Scanner. | | Grok 4.7 |
| 2026-11-07 | Limitarea notelor terților la componente externe și sincronizarea notelor localizate. | Eliminarea istoricului de implementare și portare din documentul de atribuire. |  | GPT-5.6 |
| 2026-11-06 | Credit pd4d10/json-viewer for JSON Web Viewer. | Extensia JSON Salamatrix WebView2 furnizează acest renderer. |  | Composer |
| 2026-11-04 | Rename the product to Open Samandarin. | Distinguish this community fork from upstream Open Salamander. | https://github.com/KRtkovo-eu-AI/salamander/issues/776 | Grok 4.7 |
-->
# Notificări despre software-ul terților

[Open Samandarin](https://samandarin.net/) se bazează pe munca multor autori, maintaineri și
proiecte. Această pagină enumeră componentele, codul, ideile și instrumentele
folosite de aplicație și pluginurile sale. Mulțumim tuturor celor enumerați aici
pentru punerea la dispoziție a muncii lor.

## Aplicația principală și bibliotecile partajate

| Component | Utilizare | Note despre atribuire și licență |
| --- | --- | --- |
| REGEXP | Potrivirea expresiilor regulate | Copyright (C) 1986 Henry Spencer, University of Toronto. |
| Cod AES | Rutine criptografice | Scris de Dr Brian Gladman. Copyright (C) 2001 Dr Brian Gladman. |
| PNGLite | Suport pentru imagini PNG | Bazat pe PNGLite de Daniel Karling. Copyright (C) 2007 Daniel Karling. |
| Nano SVG | Suport pentru parsarea/redarea SVG | Copyright (c) 2013-2014 Mikko Mononen. Folosit pentru pictogramele barei de instrumente și meniurilor aplicației principale și de pluginul PictView pentru vizualizarea SVG (limite NanoSVG: fără CSS, text și filtre limitate). |
| Inflater deflate PictView | Plugin PictView | Inflater deflate/zlib pentru dale XCF, IDAT PNG, ZIP SKP și previzualizări 3DM comprimate. Cititorul de biți și Huffman urmează puff de Mark Adler. Copyright (C) 2002-2013 Mark Adler. Licență zlib. |
| openNURBS 3DM preview layout | PictView plugin | Rhinoceros `.3dm` properties-table preview chunks and `ON_WindowsBitmap::ReadCompressed` layout follow [McNeel openNURBS](https://github.com/mcneel/opennurbs). Copyright (c) Robert McNeel & Associates. Used as a format reference only; openNURBS itself is not bundled. |
| SQLite | Suport pentru baza de date încorporată | SQLite este în domeniul public. |
| Interfața Tandem Commander 111 | Interoperabilitate opțională cu pluginurile Tandem Commander | ABI-ul gazdă și semantica solicitărilor urmează interfața publicată de Tandem Commander, de Pavel Stupka, GPL-2.0-or-later. Sursă: [tandemcommander/tandemcommander](https://github.com/tandemcommander/tandemcommander). Git Client nu este inclus. |
| LibTomCrypt | Primitive criptografice ale pluginului de verificare | LibTomCrypt este în domeniul public. După cum a scris Tom St Denis: „Așa cum ar trebui să fie orice software de calitate." |
| Biblioteci LGPL | Biblioteci terțe partajate | Licențiate sub GNU Library General Public License. O copie a licenței este inclusă cu acest software. |
| Unicode și căi lungi Win32 | Părți de manipulare a numelor de fișiere | Samandarin conține cod și munca de implementare derivată din forkul [Sally](https://github.com/0xeb/sally) al [Elias Bachaalany (0xeb)](https://github.com/0xeb), sau substanțial inspirată de acesta. Licențiat sub GNU Library General Public License. |
| Sally plugin SDK 109 | Overlay Salamatrix pentru Sally original | Preluat din [Sally](https://github.com/0xeb/sally) 1.0.54 de Elias Bachaalany (0xeb) și contributorii Sally, bazat pe SDK-ul Open Salamander al Open Salamander Authors. GPL-2.0-or-later. Folosit doar pentru construirea overlay-ului de pluginuri; sursele gazdei Sally nu sunt modificate. |
| Lua 5.5.0 | Interpretor inclus pentru Salamatrix Lua Runtime | [Lua.org, PUC-Rio](https://www.lua.org/), instalat din pachetul vcpkg fixat `lua[tools]`. Copyright (c) 1994-2025 Lua.org, PUC-Rio. Licență MIT; notificarea completă este distribuită ca `plugins/extension-runtimes/luaruntime/runtime/LICENSE-LUA.txt`. |
| win32-darkmodelib | Suport nativ pentru modul întunecat Windows în dialogurile comune și Salamatrix | Preluat din [ozone10/win32-darkmodelib](https://github.com/ozone10/win32-darkmodelib), commit `b58eb027c4a114c1b1c8fd09870ead982f1b1e72`. Mozilla Public License 2.0, cu părți sub licența MIT.; see `src/third_party/darkmodelib/LICENSE.md` and `LICENSE-MIT.md`. |
| KillerScan.Engine 1.9.9 | Descoperirea rețelei locale pentru extensia Scaner de rețea | Bibliotecă de Steve the Killer, copyright 2026, MPL-2.0, nemarcată ca incompatibilă cu licențele secundare. Pachet NuGet 1.9.9. Sursă: [SteveTheKiller/KillerScan](https://github.com/SteveTheKiller/KillerScan) commit `3fdb6c81df3ae663e6c71344a6eece56e2783a8d` în `Engine/`. Textul licenței: `src/extensions/network-scanner/host/KillerScan.Engine.LICENSE`. Gazda și scripturile sunt GPL-2.0-or-later. Apelează motorul pentru descoperire, un test de viteză opțional și o reîmprospătare opțională a bazei de producători. Vizualizatorul pornește fereastra oficială KillerScan pentru rețeaua selectată. Aplicația GPLv3 este descărcată numai la cererea utilizatorului și nu este copiată în acest depozit; terminalul și verificarea actualizărilor rămân în proiectul original. |
| llama.cpp | Executabil de inferență CPU locală pentru SalamatrixAI | [ggml-org/llama.cpp](https://github.com/ggml-org/llama.cpp), versiunea fixată `b10107`. Licență MIT. The configuration downloader retrieves the runtime and its license notice directly for the user. |
| Qwen2.5-Coder 1.5B Instruct GGUF | Model local SalamatrixAI recomandat | [Qwen/Qwen2.5-Coder-1.5B-Instruct-GGUF](https://huggingface.co/Qwen/Qwen2.5-Coder-1.5B-Instruct-GGUF), fișierul fixat `q4_k_m`. Licență Apache 2.0. The configuration downloader retrieves the model and license notice directly for the user. |
| Qwen2.5-Coder 0.5B Instruct GGUF | Model local SalamatrixAI ușor, doar pentru prompturi în engleză | [Qwen/Qwen2.5-Coder-0.5B-Instruct-GGUF](https://huggingface.co/Qwen/Qwen2.5-Coder-0.5B-Instruct-GGUF), fișierul fixat `q4_k_m`. Licență Apache 2.0. The configuration downloader retrieves the model and license notice directly for the user. |
| Test Reporter | Rapoarte cu rezultatele testelor pentru pull request-uri | [dorny/test-reporter](https://github.com/dorny/test-reporter), utilizat în GitHub Actions. Licență MIT. It publishes JUnit and Python xUnit results as Checks and workflow summaries. |
| pytest | Executarea testelor Python și generarea rapoartelor xUnit în CI | [pytest-dev/pytest](https://github.com/pytest-dev/pytest). Licență MIT. |
| cursor-sdk | Optional Python SDK for batch SLT translation through the Cursor API | Used only by `tools/localization/translate_slt_with_openai.py` when `-Provider cursor` is selected. Install with `pip install cursor-sdk`. |
| OpenRouter API | Optional remote provider for batch SLT translation | Used by `tools/localization/translate_slt_with_openai.py` by default with the `openai/gpt-5.4-nano` model. Requires a user-supplied `OPENROUTER_API_KEY`; no key is stored in the repository. |

## Pluginuri de arhivare, compresie și imagine de disc

| Component | Utilizat în | Note despre atribuire și licență |
| --- | --- | --- |
| 7-Zip | Plugin 7-ZIP | Bibliotecă de arhivare fișiere 7-Zip. Copyright (C) 1999-2026 Igor Pavlov. Distribuit sub GNU LGPL, cu restricția unRAR pentru codul RAR. |
| zlib | Plugin ZIP | Părți din pluginul ZIP folosesc zlib. Copyright (C) 1995-2002 Jean-loup Gailly și Mark Adler. |
| bzip2 | Plugin TAR | Bibliotecă bzip2. Copyright (C) 1996-2000 Julian R Seward. |
| Bibliotecă de decompresie ARJ | Plugin UnARJ | Bibliotecă de decompresie scrisă de ARJ Software, Inc. Copyright (C) 1990-1997 ARJ Software, Inc. |
| Bibliotecă de decompresie Microsoft CAB | Plugin UnCAB | Bibliotecă de decompresie scrisă de Microsoft Corporation. Copyright (C) Microsoft Corporation 1993-1997. |
| UnRAR | Plugin UnRAR | Bibliotecă de decompresie scrisă de Alexander Roshal. Copyright (C) 1993-2026 Alexander Roshal. Distribuit sub licența unRAR. Pipeline-ul vcpkg instalează pachetul `unrar` pentru DLL-ul de runtime al pluginului UnRAR. |
| ISZ SDK | Plugin UnISO | Părți din pluginul UnISO folosesc ISZ SDK. Copyright (C) 2002-2006 EZB Systems, Inc. Toate drepturile rezervate. |
| CHMLIB | Plugin UnCHM | Bibliotecă CHMLIB. Copyright (C) 2001-2010 Jed Wing. |

## Pluginuri de vizualizare, media și format de fișier

| Component sau autor | Utilizat în | Note despre atribuire și licență |
| --- | --- | --- |
| Tomas Jelinek | Plugin Multimedia Viewer | Include software scris de Tomas Jelinek. Copyright (C) 2003-2026 Tomas Jelinek. |
| TagLib 2.3 | Plugin Multimedia Viewer | Bibliotecă de metadate audio realizată de Scott Wheeler și colaboratorii TagLib. Folosită pentru metadate Unicode și proprietăți audio în formatele Ogg Vorbis, Opus, FLAC, MP4, APE, WavPack, TrueAudio, AIFF, DSD, Matroska/WebM și formate înrudite. Distribuită sub GNU LGPL 2.1 sau Mozilla Public License 1.1. Sursă: https://github.com/taglib/taglib |
| Vizualizator intern | Părți ale vizualizatorului Unicode | Samandarin conține cod și munca de implementare derivată din forkul [Sally](https://github.com/0xeb/sally) al [Elias Bachaalany (0xeb)](https://github.com/0xeb), sau substanțial inspirată de acesta. Licențiat sub GNU Library General Public License. |
| Jan Patera | Plugin PictView | Părți din pluginul PictView sunt licențiate de la Jan Patera. Copyright (C) 1994-2026 Jan Patera. |
| libexif | Plugin PictView | Părți din pluginul PictView folosesc libexif. Copyright (C) 2001-2019 Curtis Galloway și Lutz Muller. |
| Phil Harvey (ExifTool) | Plugin PictView | [Descrierea formatului Canon CRW (CIFF)](https://exiftool.org/canon_raw.html) și [definițiile etichetelor](https://exiftool.org/TagNames/CanonRaw.html) au servit drept referințe la dezvoltarea cititorului de metadate din PictView. |
| Newtonsoft.Json 13.0.3 | Plugin JSON Viewer | De James Newton-King, publicat sub licența MIT. |
| Microsoft .NET Framework 4.8 | Plugin JSON Viewer | Furnizat de Microsoft Corporation sub termenii licenței Microsoft .NET Framework. |
| pd4d10/json-viewer 2.2.0 | Extensie Salamatrix JSON Viewer (nodeJS) | Port al JSON Viewer din Firefox pentru Chromium de Rongjian Zhang ([pd4d10/json-viewer](https://github.com/pd4d10/json-viewer)). Licență MIT pentru wrapper; UI-ul inclus conține cod Mozilla DevTools JSON Viewer sub MPL-2.0 și React sub MIT. Furnizat ca `src/extensions/json-viewer-nodejs/vendor/pd4d10-json-viewer/` (`content-script.js` din pachetul Chrome Web Store). |
| Prism.js 1.30.0 | Viewer Frame (Salamatrix și Prism Text Viewer) | De Lea Verou și contribuitorii PrismJS, publicat sub licența MIT. |
| Microsoft.Web.WebView2 1.0.2420.47 | Viewer Frame | De Microsoft Corporation, distribuit sub licența BSD 3-Clause. |
| Markdig 0.36.2 | MarkdigRenderer pentru WebView2 Render Viewer | De Alexandre Mutel și contribuitori, publicat sub licența BSD 2-Clause. |

## Pluginuri de rețea, sincronizare și dispozitive

| Component sau autor | Utilizat în | Note despre atribuire și licență |
| --- | --- | --- |
| OpenSSL | Plugin FTP Client și dependențe SFTP | Copyright (c) 1998-2026 The OpenSSL Project Authors. Toate drepturile rezervate. OpenSSL 1.0.x este distribuit sub licențele OpenSSL și SSLeay originale. OpenSSL 3.x este distribuit sub Apache License 2.0. Pipeline-ul vcpkg instalează OpenSSL pentru DLL-urile de compatibilitate ale pluginului FTP și pentru dependențele pluginului SFTP. |
| libssh2 | Plugin SFTP | De Daniel Stenberg, Simon Josefsson și contribuitorii libssh2. Distribuit sub licența BSD 3-Clause. Pipeline-ul vcpkg instalează pachetul `libssh2` pentru dependențele pluginului SFTP. |
| Dupl3xx | Plugin SFTP | Plugin creat și întreținut de Dupl3xx. Repozitoriu sursă: [salamander-sftp-plugin](https://github.com/Dupl3xx/salamander-sftp-plugin). |
| Martin Prikryl | Plugin WinSCP | Părți din pluginul WinSCP sunt licențiate de la Martin Prikryl. Copyright (C) 2000-2026 Martin Prikryl. |
| Juraj Rojko | Plugin Windows Mobile | Include software scris de Juraj Rojko. Copyright (C) 2003-2026 Juraj Rojko. |
| Microsoft .NET Framework 4.8 | Plugin Samandarin Update Notifier | Furnizat de Microsoft Corporation sub termenii licenței Microsoft .NET Framework. |

## Extensia Monitor de hardware

| Component | Utilizat în | Note despre atribuire și licență |
| --- | --- | --- |
| HardView | Extensia Monitor de hardware | Bibliotecă pod C++/CLI pentru monitorizarea hardware-ului. Copyright (c) 2025 gafoo. Licențiat sub MIT License. Sursă: [gafoo173/HardView](https://github.com/gafoo173/HardView). |
| LibreHardwareMonitorLib 0.9.6.0 | Extensia Monitor de hardware | Bibliotecă .NET de monitorizare a hardware-ului. LibreHardwareMonitorLib este licențiată sub GNU General Public License v3.0. Sursă: [LibreHardwareMonitor/LibreHardwareMonitor](https://github.com/LibreHardwareMonitor/LibreHardwareMonitor). |
| HidSharp 2.6.4.0 | Extensia Monitor de hardware | Bibliotecă de acces la dispozitive HID, dependență tranzitivă a LibreHardwareMonitorLib. Copyright (C) 2010 James F. Bellinger. Licențiată sub GNU Lesser General Public License v3.0. |

## Interfața cu utilizatorul, documentația și redarea Markdown

| Component sau contribuție | Utilizat pentru | Note despre atribuire și licență |
| --- | --- | --- |
| cmark-gfm | Parsarea/redarea CommonMark și GitHub-Flavored Markdown | Fork-ul GitHub al `commonmark/cmark`, o bibliotecă și program de parsare și redare CommonMark în C. Copyright (C) 2009 Public Software Group e. V., Berlin, Germany; Copyright (C) 2012 Vicent Marti; Copyright (C) 2012 GitHub, Inc.; Copyright (C) 2014-2015 John MacFarlane; Copyright (c) 2013 Karl Dubost. |
| github-markdown-css | Stilizarea documentelor Markdown | Copyright (c) 2014 Dave Liepmann; Copyright (c) Sindre Sorhus; Copyright (c) 2016 Osmo Salomaa. |
| Modificări ale panoului Tree View | Panoul Tree View | Bazat pe modificările propuse de fgodoy. |
| Scripturi de localizare | Părți de instrumente de localizare | Samandarin conține instrumente de localizare adaptate din forkul [Sally](https://github.com/0xeb/sally) al [Elias Bachaalany (0xeb)](https://github.com/0xeb), sau substanțial inspirate de acesta. Licențiat sub GNU Library General Public License. |
| Pictograme SVG pentru șabloanele de shell | Pictograme în meniul de profiluri Windows Terminal | Grafică SVG adaptată din pictogramele produselor Microsoft și pictograma Azure Cloud Shell de la SVG Repo. |
