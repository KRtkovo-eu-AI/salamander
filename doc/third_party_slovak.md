<!--
| Date | Summary | Reason | Ticket | Model |
| 2026-12-24 | Credit the vendored Sally plugin SDK. | The Salamatrix overlay compiles against Sally 1.0.54 SDK 109. | | Grok 4.7 |
| 2026-12-23 | Update Prism.js to 1.30.0. | Version 1.29.0 has a known vulnerability (CVE-2024-53382). | | Claude Opus 5.6 |
| 2026-12-11 | Uviesť zdroj SDK Tandem Commander. | Zdokumentovať zdroj rozhrania použitého na kompatibilitu pluginov. | | openrouter/openai/gpt-6-luna-pro |
| 2026-12-03 | Credit Phil Harvey’s Canon CRW documentation. | Identify the format and tag references used by PictView. | | GPT-6 |
| 2026-12-03 | Record the KillerScan window launch. | The viewer opens the official GPLv3 application on request and does not vendor it. | | Grok 4.7 |
| 2026-12-03 | Note the engine speed test and vendor refresh. | The scanner calls those MPL APIs on request and still omits the GPLv3 application. | | Grok 4.7 |
| 2026-12-02 | Attribute KillerScan.Engine 1.9.9. | Record the MPL-2.0 library used by Network Scanner. | | Grok 4.7 |
| 2026-11-07 | Obmedziť oznámenia tretích strán na externé komponenty a synchronizovať lokalizácie. | Odstrániť históriu implementácie a portovania z atribučného dokumentu. |  | GPT-5.6 |
| 2026-11-06 | Credit pd4d10/json-viewer for JSON Web Viewer. | Salamatrix WebView2 JSON rozšírenie dodáva tento renderer. |  | Composer |
| 2026-11-04 | Rename the product to Open Samandarin. | Distinguish this community fork from upstream Open Salamander. | https://github.com/KRtkovo-eu-AI/salamander/issues/776 | Grok 4.7 |
-->
# Oznámenia o softvéri tretích strán

[Open Samandarin](https://samandarin.net/) je postavený na práci mnohých autorov, správcov a
projektov. Táto stránka uvádza komponenty, kód, nápady a nástroje, ktoré
aplikácia a jej pluginy využívajú. Ďakujeme všetkým tu uvedeným za
sprístupnenie ich práce.

## Jadro aplikácie a zdieľané knižnice

| Komponent | Použitie | Informácie o autorstve a licencii |
| --- | --- | --- |
| REGEXP | Regulárne výrazy | Copyright (C) 1986 Henry Spencer, University of Toronto. |
| AES kód | Kryptografické rutiny | Napísal Dr Brian Gladman. Copyright (C) 2001 Dr Brian Gladman. |
| PNGLite | Podpora obrázkov PNG | Založené na PNGLite od Daniel Karling. Copyright (C) 2007 Daniel Karling. |
| Nano SVG | Podpora parsovania/vykresľovania SVG | Copyright (c) 2013-2014 Mikko Mononen. Používa sa pre ikony panelov nástrojov a ponúk hlavnej aplikácie a v plugine PictView na prezeranie SVG (platia limity NanoSVG: bez CSS, obmedzený text a filtre). |
| PictView deflate inflater | Plugin PictView | Inflater deflate/zlib pre dlaždice XCF, PNG IDAT, ZIP SKP a komprimované náhľady 3DM. Čítanie bitov a Huffmanove tabuľky podľa puff od Marka Adlera. Copyright (C) 2002-2013 Mark Adler. Licencia zlib. |
| openNURBS 3DM preview layout | PictView plugin | Rhinoceros `.3dm` properties-table preview chunks and `ON_WindowsBitmap::ReadCompressed` layout follow [McNeel openNURBS](https://github.com/mcneel/opennurbs). Copyright (c) Robert McNeel & Associates. Used as a format reference only; openNURBS itself is not bundled. |
| SQLite | Podpora vloženej databázy | SQLite je vo verejnej doméne. |
| Rozhranie Tandem Commander 111 | Voliteľná interoperabilita s pluginmi Tandem Commander | Hostiteľské ABI a sémantika požiadaviek vychádzajú zo zverejneného rozhrania Tandem Commander od Pavla Stupku, GPL-2.0-or-later. Zdroj: [tandemcommander/tandemcommander](https://github.com/tandemcommander/tandemcommander). Samotný Git Client sa nedodáva. |
| LibTomCrypt | Kryptografické prvky pluginu kontrolných súčtov | LibTomCrypt je vo verejnej doméne. Ako napísal Tom St Denis: „Ako by mal byť každý kvalitný softvér." |
| LGPL knižnice | Zdieľané knižnice tretích strán | Licencované pod GNU Library General Public License. Kópia licencie je súčasťou tohto softvéru. |
| Unicode a Win32 dlhé cesty | Časti spracovania názvov súborov | Samandarin obsahuje kód a implementačné práce odvodené z fork [Sally](https://github.com/0xeb/sally) od [Elias Bachaalany (0xeb)](https://github.com/0xeb), alebo podstatne inšpirované ním. Licencované pod GNU Library General Public License. |
| Sally plugin SDK 109 | Prekryv Salamatrix pre štandardnú Sally | Prevzaté zo [Sally](https://github.com/0xeb/sally) 1.0.54 od Eliasa Bachaalanyho (0xeb) a prispievateľov Sally, založené na SDK Open Salamander od Open Salamander Authors. GPL-2.0-or-later. Používa sa len na stavbu pluginového prekryvu; zdrojové kódy hostiteľa Sally sa nemenia. |
| Lua 5.5.0 | Pribalený interpreter pre Salamatrix Lua Runtime | [Lua.org, PUC-Rio](https://www.lua.org/), nainštalovaný z pripnutého vcpkg balíka `lua[tools]`. Copyright (c) 1994-2025 Lua.org, PUC-Rio. Licencia MIT; úplné oznámenie je distribuované ako `plugins/extension-runtimes/luaruntime/runtime/LICENSE-LUA.txt`. |
| win32-darkmodelib | Natívna podpora tmavého režimu Windows pre zdieľané dialógy a dialógy Salamatrix | Prevzaté z [ozone10/win32-darkmodelib](https://github.com/ozone10/win32-darkmodelib), commit `b58eb027c4a114c1b1c8fd09870ead982f1b1e72`. Licencia Mozilla Public License 2.0, časti pod licenciou MIT.; see `src/third_party/darkmodelib/LICENSE.md` and `LICENSE-MIT.md`. |
| KillerScan.Engine 1.9.9 | Zisťovanie miestnej siete pre rozšírenie Sieťový skener | Knižnica autora Steve the Killer, copyright 2026, MPL-2.0, bez označenia nezlúčiteľnosti so sekundárnymi licenciami. Balík NuGet 1.9.9. Zdroj: [SteveTheKiller/KillerScan](https://github.com/SteveTheKiller/KillerScan) commit `3fdb6c81df3ae663e6c71344a6eece56e2783a8d` v adresári `Engine/`. Text licencie: `src/extensions/network-scanner/host/KillerScan.Engine.LICENSE`. Hostiteľ a skripty sú GPL-2.0-or-later. Na požiadanie volajú engine na zisťovanie, voliteľný test rýchlosti a voliteľnú aktualizáciu databázy výrobcov. Prehliadač spúšťa oficiálne okno KillerScan pre vybranú sieť. Táto aplikácia GPLv3 sa stiahne len na žiadosť používateľa a do tohto repozitára sa nekopíruje; jej terminál a kontrola aktualizácií zostávajú v pôvodnom projekte. |
| llama.cpp | Spustiteľný súbor pre lokálnu CPU inferenciu SalamatrixAI na požiadanie | [ggml-org/llama.cpp](https://github.com/ggml-org/llama.cpp), pripnuté vydanie `b10107`. Licencia MIT. The configuration downloader retrieves the runtime and its license notice directly for the user. |
| Qwen2.5-Coder 1.5B Instruct GGUF | Odporúčaný lokálny model SalamatrixAI | [Qwen/Qwen2.5-Coder-1.5B-Instruct-GGUF](https://huggingface.co/Qwen/Qwen2.5-Coder-1.5B-Instruct-GGUF), pripnutý súbor `q4_k_m`. Licencia Apache 2.0. The configuration downloader retrieves the model and license notice directly for the user. |
| Qwen2.5-Coder 0.5B Instruct GGUF | Ľahký lokálny model SalamatrixAI iba pre anglické prompty | [Qwen/Qwen2.5-Coder-0.5B-Instruct-GGUF](https://huggingface.co/Qwen/Qwen2.5-Coder-0.5B-Instruct-GGUF), pripnutý súbor `q4_k_m`. Licencia Apache 2.0. The configuration downloader retrieves the model and license notice directly for the user. |
| Test Reporter | Správy s výsledkami testov pull requestov | [dorny/test-reporter](https://github.com/dorny/test-reporter), používané v GitHub Actions. Licencia MIT. It publishes JUnit and Python xUnit results as Checks and workflow summaries. |
| pytest | Spúšťanie Python testov a generovanie xUnit reportov v CI | [pytest-dev/pytest](https://github.com/pytest-dev/pytest). Licencia MIT. |
| cursor-sdk | Optional Python SDK for batch SLT translation through the Cursor API | Used only by `tools/localization/translate_slt_with_openai.py` when `-Provider cursor` is selected. Install with `pip install cursor-sdk`. |
| OpenRouter API | Optional remote provider for batch SLT translation | Used by `tools/localization/translate_slt_with_openai.py` by default with the `openai/gpt-5.4-nano` model. Requires a user-supplied `OPENROUTER_API_KEY`; no key is stored in the repository. |

## Pluginy pre archiváciu, kompresiu a diskové obrazy

| Komponent | Použitie v | Informácie o autorstve a licencii |
| --- | --- | --- |
| 7-Zip | Plugin 7-ZIP | Knižnica pre archiváciu súborov 7-Zip. Copyright (C) 1999-2026 Igor Pavlov. Distribuované pod GNU LGPL, s obmedzením unRAR pre kód RAR. |
| zlib | Plugin ZIP | Časti pluginu ZIP používajú zlib. Copyright (C) 1995-2002 Jean-loup Gailly a Mark Adler. |
| bzip2 | Plugin TAR | Knižnica bzip2. Copyright (C) 1996-2000 Julian R Seward. |
| ARJ dekomprimačná knižnica | Plugin UnARJ | Dekomprimačná knižnica od ARJ Software, Inc. Copyright (C) 1990-1997 ARJ Software, Inc. |
| Microsoft CAB dekomprimačná knižnica | Plugin UnCAB | Dekomprimačná knižnica od Microsoft Corporation. Copyright (C) Microsoft Corporation 1993-1997. |
| UnRAR | Plugin UnRAR | Dekomprimačná knižnica od Alexander Roshal. Copyright (C) 1993-2026 Alexander Roshal. Distribuované pod licenciou unRAR. Vcpkg pipeline inštaluje balík `unrar` pre runtime DLL pluginu UnRAR. |
| ISZ SDK | Plugin UnISO | Časti pluginu UnISO používajú ISZ SDK. Copyright (C) 2002-2006 EZB Systems, Inc. Všetky práva vyhradené. |
| CHMLIB | Plugin UnCHM | Knižnica CHMLIB. Copyright (C) 2001-2010 Jed Wing. |

## Pluginy pre prehliadač, multimédiá a formáty súborov

| Komponent alebo autor | Použitie v | Informácie o autorstve a licencii |
| --- | --- | --- |
| Tomas Jelinek | Plugin Multimedia Viewer | Obsahuje softvér napísaný Tomášom Jelínkom. Copyright (C) 2003-2026 Tomas Jelinek. |
| TagLib 2.3 | Plugin Multimedia Viewer | Knižnica zvukových metadát od Scotta Wheelera a prispievateľov projektu TagLib. Používa sa pre Unicode metadáta a zvukové vlastnosti formátov Ogg Vorbis, Opus, FLAC, MP4, APE, WavPack, TrueAudio, AIFF, DSD, Matroska/WebM a súvisiacich formátov. Distribuované pod licenciou GNU LGPL 2.1 alebo Mozilla Public License 1.1. Zdroj: https://github.com/taglib/taglib |
| Interný prehliadač | Časti prehliadača Unicode | Samandarin obsahuje kód a implementačné práce odvodené z fork [Sally](https://github.com/0xeb/sally) od [Elias Bachaalany (0xeb)](https://github.com/0xeb), alebo podstatne inšpirované ním. Licencované pod GNU Library General Public License. |
| Jan Patera | Plugin PictView | Časti pluginu PictView sú licencované od Jana Patery. Copyright (C) 1994-2026 Jan Patera. |
| libexif | Plugin PictView | Časti pluginu PictView používajú libexif. Copyright (C) 2001-2019 Curtis Galloway a Lutz Muller. |
| Phil Harvey (ExifTool) | Plugin PictView | Pri vývoji vlastnej čítačky metadát pre PictView poslúžili ako podklady [opis formátu Canon CRW (CIFF)](https://exiftool.org/canon_raw.html) a [prehľad značiek](https://exiftool.org/TagNames/CanonRaw.html). |
| Newtonsoft.Json 13.0.3 | Plugin JSON Viewer | Od Jamese Newton-Kinga, vydané pod MIT License. |
| Microsoft .NET Framework 4.8 | Plugin JSON Viewer | Poskytnuté Microsoft Corporation pod licenčnými podmienkami Microsoft .NET Framework. |
| pd4d10/json-viewer 2.2.0 | Salamatrix rozšírenie JSON Viewer (nodeJS) | Port Firefox JSON Vieweru pre Chromium od Rongjiana Zhanga ([pd4d10/json-viewer](https://github.com/pd4d10/json-viewer)). Obálka pod MIT; pribalené UI obsahuje kód Mozilla DevTools JSON Viewer pod MPL-2.0 a React pod MIT. Dodávané ako `src/extensions/json-viewer-nodejs/vendor/pd4d10-json-viewer/` (`content-script.js` z balíka Chrome Web Store). |
| Prism.js 1.30.0 | Viewer Frame (Salamatrix a Prism Text Viewer) | Od Ley Verou a prispievateľov PrismJS, vydané pod MIT License. |
| Microsoft.Web.WebView2 1.0.2420.47 | Viewer Frame | Od Microsoft Corporation, distribuované pod BSD 3-Clause License. |
| Markdig 0.36.2 | MarkdigRenderer pre WebView2 Render Viewer | Od Alexendra Mutela a prispievateľov, vydané pod BSD 2-Clause License. |

## Pluginy pre sieť, synchronizáciu a zariadenia

| Komponent alebo autor | Použitie v | Informácie o autorstve a licencii |
| --- | --- | --- |
| OpenSSL | Plugin FTP Client a závislosti SFTP | Copyright (c) 1998-2026 The OpenSSL Project Authors. Všetky práva vyhradené. OpenSSL 1.0.x je distribuované pod OpenSSL a pôvodnými SSLeay licenciami. OpenSSL 3.x je distribuované pod Apache License 2.0. Vcpkg pipeline inštaluje OpenSSL pre kompatibilitu DLL pluginu FTP a pre závislosti pluginu SFTP. |
| libssh2 | Plugin SFTP | Od Daniela Stenberga, Simona Josefa a prispievateľov libssh2. Distribuované pod BSD 3-Clause License. Vcpkg pipeline inštaluje balík `libssh2` pre závislosti pluginu SFTP. |
| Dupl3xx | Plugin SFTP | Plugin vytvoril a udržiava Dupl3xx. Zdrojový repozitár: [salamander-sftp-plugin](https://github.com/Dupl3xx/salamander-sftp-plugin). |
| Martin Prikryl | Plugin WinSCP | Časti pluginu WinSCP sú licencované od Martina Prikryla. Copyright (C) 2000-2026 Martin Prikryl. |
| Juraj Rojko | Plugin Windows Mobile | Obsahuje softvér napísaný Jurajom Rojkom. Copyright (C) 2003-2026 Juraj Rojko. |
| Microsoft .NET Framework 4.8 | Plugin Samandarin Update Notifier | Poskytnuté Microsoft Corporation pod licenčnými podmienkami Microsoft .NET Framework. |

## Rozšírenie Monitor hardvéru

| Komponent | Použitie v | Informácie o autorstve a licencii |
| --- | --- | --- |
| HardView | Rozšírenie Monitor hardvéru | C++/CLI mostová knižnica pre monitorovanie hardvéru. Copyright (c) 2025 gafoo. Licencované pod MIT License. Zdroj: [gafoo173/HardView](https://github.com/gafoo173/HardView). |
| LibreHardwareMonitorLib 0.9.6.0 | Rozšírenie Monitor hardvéru | .NET knižnica pre monitorovanie hardvéru. LibreHardwareMonitorLib je licencovaná pod GNU General Public License v3.0. Zdroj: [LibreHardwareMonitor/LibreHardwareMonitor](https://github.com/LibreHardwareMonitor/LibreHardwareMonitor). |
| HidSharp 2.6.4.0 | Rozšírenie Monitor hardvéru | Knižnica pre prístup k HID zariadeniam, prechodná závislosť LibreHardwareMonitorLib. Copyright (C) 2010 James F. Bellinger. Licencovaná pod GNU Lesser General Public License v3.0. |

## Používateľské rozhranie, dokumentácia a vykresľovanie Markdownu

| Komponent alebo príspevok | Použitie pre | Informácie o autorstve a licencii |
| --- | --- | --- |
| cmark-gfm | Parsovanie/vykresľovanie CommonMark a GitHub-Flavored Markdown | GitHubov fork `commonmark/cmark`, knižnica a program pre parsovanie a vykresľovanie CommonMark v C. Copyright (C) 2009 Public Software Group e. V., Berlin, Germany; Copyright (C) 2012 Vicent Marti; Copyright (C) 2012 GitHub, Inc.; Copyright (C) 2014-2015 John MacFarlane; Copyright (c) 2013 Karl Dubost. |
| github-markdown-css | Štýlovanie dokumentov Markdown | Copyright (c) 2014 Dave Liepmann; Copyright (c) Sindre Sorhus; Copyright (c) 2016 Osmo Salomaa. |
| Základ panelu Tree View | Panel Tree View | Založené na zmenách navrhnutých fgodoy. |
| Lokalizačné skripty | Časti nástrojov pre lokalizáciu | Samandarin obsahuje nástroje pre lokalizáciu upravené z fork [Sally](https://github.com/0xeb/sally) od [Elias Bachaalany (0xeb)](https://github.com/0xeb), alebo podstatne inšpirované ním. Licencované pod GNU Library General Public License. |
| SVG ikony šablón príkazových prostredí | Ikony ponuky profilov Windows Terminal | SVG grafika upravená podľa ikon produktov Microsoft a ikony Azure Cloud Shell zo SVG Repo. |
