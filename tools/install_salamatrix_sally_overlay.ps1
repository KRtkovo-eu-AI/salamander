# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-24 | Tell the overlay installer to add .dll plugins and skip extension.json. | Sally Plugin Manager loads a selected .json file as a language catalog and reports error 2. | | Grok 4.7 |
# | 2026-12-24 | Skip build Intermediate folders when installing the Sally overlay. | Overlay payload directories also contain compiler intermediates. | | Grok 4.7 |
# | 2026-12-24 | Install the Salamatrix overlay into a stock Sally tree. | Sally can load the overlay plugins without host source changes. | | Grok 4.7 |

[CmdletBinding()]
param(
    [Parameter(Mandatory = $true)]
    [string]$SallyDir,

    [string]$PayloadDir,

    [ValidateSet('x64', 'x86', 'arm64')]
    [string]$Platform = 'x64',

    [ValidateSet('Release', 'Debug')]
    [string]$Configuration = 'Release'
)

$ErrorActionPreference = 'Stop'

$strings = @{
    en = @{
        MissingSally = 'The selected directory is not a Sally installation. Expected sally.exe and a plugins folder.'
        MissingPayload = 'The Salamatrix Sally overlay payload was not found.'
        Copied = 'Salamatrix overlay files were copied into the Sally installation.'
        Restart = 'Restart Sally, then open Plugins / Plugins Manager and add the overlay .dll plugins. Do not add extension.json files; enable packages from Plugins / Salamatrix Framework / Configuration. Sally keeps its installed plugins.ver file.'
    }
    cs = @{
        MissingSally = 'Vybraný adresář není instalace Sally. Očekává se sally.exe a složka plugins.'
        MissingPayload = 'Balíček překryvu Salamatrix pro Sally nebyl nalezen.'
        Copied = 'Soubory překryvu Salamatrix byly zkopírovány do instalace Sally.'
        Restart = 'Restartujte Sally, otevřete Pluginy / Správce pluginů a přidejte pluginy .dll z překryvu. Soubory extension.json nepřidávejte; balíčky zapněte v Pluginy / Salamatrix Framework / Konfigurace. Soubor plugins.ver zůstává v nainstalovaném stavu.'
    }
    sk = @{
        MissingSally = 'Vybraný adresár nie je inštalácia Sally. Očakáva sa sally.exe a priečinok plugins.'
        MissingPayload = 'Balík prekryvu Salamatrix pre Sally sa nenašiel.'
        Copied = 'Súbory prekryvu Salamatrix boli skopírované do inštalácie Sally.'
        Restart = 'Reštartujte Sally, otvorte Doplnky / Správca doplnkov a pridajte doplnky .dll z prekryvu. Súbory extension.json nepridávajte; balíky zapnite v Doplnky / Salamatrix Framework / Konfigurácia. Súbor plugins.ver ostáva v nainštalovanom stave.'
    }
    de = @{
        MissingSally = 'Das gewählte Verzeichnis ist keine Sally-Installation. Erwartet werden sally.exe und ein plugins-Ordner.'
        MissingPayload = 'Die Salamatrix-Sally-Overlay-Nutzlast wurde nicht gefunden.'
        Copied = 'Die Salamatrix-Overlay-Dateien wurden in die Sally-Installation kopiert.'
        Restart = 'Starten Sie Sally neu, öffnen Sie Plugins / Plugin-Manager und fügen Sie die Overlay-.dll-Plugins hinzu. Fügen Sie keine extension.json-Dateien hinzu; aktivieren Sie Pakete unter Plugins / Salamatrix Framework / Konfiguration. Sally behält die installierte Datei plugins.ver.'
    }
    fr = @{
        MissingSally = 'Le dossier sélectionné n''est pas une installation de Sally. sally.exe et un dossier plugins sont attendus.'
        MissingPayload = 'La charge utile de superposition Salamatrix pour Sally est introuvable.'
        Copied = 'Les fichiers de superposition Salamatrix ont été copiés dans l''installation de Sally.'
        Restart = 'Redémarrez Sally, ouvrez Plugins / Gestionnaire de plugins et ajoutez les plugins .dll de la superposition. N''ajoutez pas les fichiers extension.json ; activez les paquets depuis Plugins / Salamatrix Framework / Configuration. Sally conserve le fichier plugins.ver installé.'
    }
    es = @{
        MissingSally = 'El directorio seleccionado no es una instalación de Sally. Se esperan sally.exe y una carpeta plugins.'
        MissingPayload = 'No se encontró la carga de superposición de Salamatrix para Sally.'
        Copied = 'Los archivos de superposición de Salamatrix se copiaron en la instalación de Sally.'
        Restart = 'Reinicie Sally, abra Plugins / Administrador de plugins y agregue los plugins .dll de la superposición. No agregue archivos extension.json; active los paquetes desde Plugins / Salamatrix Framework / Configuración. Sally conserva el archivo plugins.ver instalado.'
    }
    it = @{
        MissingSally = 'La directory selezionata non è un''installazione di Sally. Sono previsti sally.exe e una cartella plugins.'
        MissingPayload = 'Il payload overlay di Salamatrix per Sally non è stato trovato.'
        Copied = 'I file overlay di Salamatrix sono stati copiati nell''installazione di Sally.'
        Restart = 'Riavviare Sally, aprire Plugin / Gestione plugin e aggiungere i plugin .dll dell''overlay. Non aggiungere file extension.json; abilitare i pacchetti da Plugin / Salamatrix Framework / Configurazione. Sally conserva il file plugins.ver installato.'
    }
    nl = @{
        MissingSally = 'De geselecteerde map is geen Sally-installatie. Verwacht worden sally.exe en een plugins-map.'
        MissingPayload = 'De Salamatrix Sally-overlaypayload is niet gevonden.'
        Copied = 'De Salamatrix-overlaybestanden zijn naar de Sally-installatie gekopieerd.'
        Restart = 'Start Sally opnieuw, open Plugins / Pluginbeheer en voeg de overlay-.dll-plugins toe. Voeg geen extension.json-bestanden toe; schakel pakketten in via Plugins / Salamatrix Framework / Configuratie. Sally behoudt het geïnstalleerde bestand plugins.ver.'
    }
    hu = @{
        MissingSally = 'A kiválasztott könyvtár nem Sally-telepítés. A sally.exe fájl és a plugins mappa szükséges.'
        MissingPayload = 'A Salamatrix Sally átfedési csomag nem található.'
        Copied = 'A Salamatrix átfedési fájlok a Sally telepítésbe lettek másolva.'
        Restart = 'Indítsa újra a Sallyt, nyissa meg a Pluginok / Pluginkezelő menüt, és adja hozzá az átfedés .dll pluginjait. Ne adjon hozzá extension.json fájlokat; a csomagokat a Pluginok / Salamatrix Framework / Konfiguráció alatt kapcsolja be. A Sally megtartja a telepített plugins.ver fájlt.'
    }
    ro = @{
        MissingSally = 'Directorul selectat nu este o instalare Sally. Sunt așteptate sally.exe și un folder plugins.'
        MissingPayload = 'Pachetul overlay Salamatrix pentru Sally nu a fost găsit.'
        Copied = 'Fișierele overlay Salamatrix au fost copiate în instalarea Sally.'
        Restart = 'Reporniți Sally, deschideți Pluginuri / Manager pluginuri și adăugați pluginurile .dll din overlay. Nu adăugați fișiere extension.json; activați pachetele din Pluginuri / Salamatrix Framework / Configurare. Sally păstrează fișierul plugins.ver instalat.'
    }
    ru = @{
        MissingSally = 'Выбранный каталог не является установкой Sally. Ожидаются sally.exe и папка plugins.'
        MissingPayload = 'Пакет наложения Salamatrix для Sally не найден.'
        Copied = 'Файлы наложения Salamatrix скопированы в установку Sally.'
        Restart = 'Перезапустите Sally, откройте Плагины / Диспетчер плагинов и добавьте плагины .dll из наложения. Не добавляйте файлы extension.json; включайте пакеты в Плагины / Salamatrix Framework / Конфигурация. Sally сохраняет установленный файл plugins.ver.'
    }
    zh = @{
        MissingSally = '所选目录不是 Sally 安装。需要 sally.exe 和 plugins 文件夹。'
        MissingPayload = '未找到 Salamatrix Sally 叠加层负载。'
        Copied = 'Salamatrix 叠加层文件已复制到 Sally 安装中。'
        Restart = '请重新启动 Sally，打开 插件 / 插件管理器 并添加叠加层中的 .dll 插件。不要添加 extension.json 文件；请在 插件 / Salamatrix Framework / 配置 中启用扩展包。Sally 保留已安装的 plugins.ver 文件。'
    }
}

$lang = 'en'
$ui = [System.Globalization.CultureInfo]::CurrentUICulture.TwoLetterISOLanguageName
if ($strings.ContainsKey($ui)) { $lang = $ui }
$t = $strings[$lang]

$SallyDir = [System.IO.Path]::GetFullPath($SallyDir)
$sallyExe = Join-Path $SallyDir 'sally.exe'
$pluginsDir = Join-Path $SallyDir 'plugins'
if (-not (Test-Path -LiteralPath $sallyExe) -or -not (Test-Path -LiteralPath $pluginsDir)) {
    throw $t.MissingSally
}

if (-not $PayloadDir) {
    $buildRoot = $env:OPENSAL_BUILD_DIR
    if (-not $buildRoot) {
        $buildRoot = Join-Path (Split-Path -Parent $PSScriptRoot) 'build\'
    }
    $PayloadDir = Join-Path $buildRoot ("salamander\{0}_{1}_sally" -f $Configuration, $Platform)
}
$PayloadDir = [System.IO.Path]::GetFullPath($PayloadDir)
if (-not (Test-Path -LiteralPath (Join-Path $PayloadDir 'plugins\salamatrix\salamatrix.dll'))) {
    throw $t.MissingPayload
}

function Copy-OverlayTree([string]$Source, [string]$Destination) {
    if (-not (Test-Path -LiteralPath $Source)) { return }
    New-Item -ItemType Directory -Force -Path $Destination | Out-Null
    Get-ChildItem -LiteralPath $Source -Force | ForEach-Object {
        if ($_.PSIsContainer -and $_.Name -eq 'Intermediate') { return }
        $target = Join-Path $Destination $_.Name
        if ($_.PSIsContainer) {
            Copy-OverlayTree $_.FullName $target
        }
        else {
            Copy-Item -LiteralPath $_.FullName -Destination $target -Force
        }
    }
}

Copy-OverlayTree (Join-Path $PayloadDir 'plugins') $pluginsDir
Copy-OverlayTree (Join-Path $PayloadDir 'extensions') (Join-Path $SallyDir 'extensions')
Copy-OverlayTree (Join-Path $PayloadDir 'utils') (Join-Path $SallyDir 'utils')

Write-Output $t.Copied
Write-Output $t.Restart
