# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-02 | Encode a share link as a QR bitmap. | The sharing extension shows a photographable code without a third-party library. | https://github.com/KRtkovo-eu-AI/salamander/issues/878 | Grok 4.7 |

# Byte-mode QR, versions 1-10, error correction M. Windows PowerShell 5.1
# has no shift operators, so bit movement stays in unsigned arithmetic.

Set-StrictMode -Version 2.0

function New-IntList {
    return New-Object 'System.Collections.Generic.List[int]'
}

function Shift-LeftUInt([uint32]$Value, [int]$Count) {
    $result = $Value
    for ($index = 0; $index -lt $Count; $index++) {
        $result = [uint32](($result * [uint32]2) -band [uint32]0xFFFFFFFF)
    }
    return $result
}

function Shift-RightUInt([uint32]$Value, [int]$Count) {
    $result = $Value
    for ($index = 0; $index -lt $Count; $index++) {
        $result = [uint32][Math]::Floor($result / 2)
    }
    return $result
}

function Add-QrBits($List, [int]$Value, [int]$Count) {
    for ($shift = $Count - 1; $shift -ge 0; $shift--) {
        $bit = Shift-RightUInt ([uint32]$Value) $shift
        $List.Add([int]($bit -band [uint32]1))
    }
}

$script:QrExp = $null
$script:QrLog = $null

function Initialize-QrField {
    if ($null -ne $script:QrExp) { return }
    $exp = New-Object int[] 512
    $log = New-Object int[] 256
    $value = 1
    for ($index = 0; $index -lt 255; $index++) {
        $exp[$index] = $value
        $log[$value] = $index
        $value = $value * 2
        if ($value -ge 256) { $value = $value -bxor 0x11D }
    }
    for ($index = 255; $index -lt 512; $index++) {
        $exp[$index] = $exp[$index - 255]
    }
    $script:QrExp = $exp
    $script:QrLog = $log
}

function Multiply-Qr([int]$Left, [int]$Right) {
    if ($Left -eq 0 -or $Right -eq 0) { return 0 }
    return $script:QrExp[$script:QrLog[$Left] + $script:QrLog[$Right]]
}

function Multiply-QrPoly($Left, $Right) {
    $result = New-Object int[] ($Left.Length + $Right.Length - 1)
    for ($i = 0; $i -lt $Left.Length; $i++) {
        for ($j = 0; $j -lt $Right.Length; $j++) {
            $result[$i + $j] = $result[$i + $j] -bxor (Multiply-Qr $Left[$i] $Right[$j])
        }
    }
    return $result
}

function Get-QrGenerator([int]$Length) {
    $poly = New-Object int[] 1
    $poly[0] = 1
    for ($index = 0; $index -lt $Length; $index++) {
        $factor = New-Object int[] 2
        $factor[0] = 1
        $factor[1] = $script:QrExp[$index]
        $poly = Multiply-QrPoly $poly $factor
    }
    return $poly
}

function Get-QrRemainder($Data, $Generator) {
    $padded = New-Object int[] ($Data.Length + $Generator.Length - 1)
    for ($index = 0; $index -lt $Data.Length; $index++) { $padded[$index] = $Data[$index] }
    for ($index = 0; $index -lt $Data.Length; $index++) {
        $coefficient = $padded[$index]
        if ($coefficient -eq 0) { continue }
        for ($offset = 0; $offset -lt $Generator.Length; $offset++) {
            $padded[$index + $offset] = $padded[$index + $offset] -bxor (Multiply-Qr $Generator[$offset] $coefficient)
        }
    }
    $ecc = New-Object int[] ($Generator.Length - 1)
    $start = $padded.Length - $ecc.Length
    for ($index = 0; $index -lt $ecc.Length; $index++) { $ecc[$index] = $padded[$start + $index] }
    return $ecc
}

function Get-QrLevel([int]$Version) {
    $levels = @{
        1 = @(10, 1, 16, 0, 0); 2 = @(16, 1, 28, 0, 0); 3 = @(26, 1, 44, 0, 0)
        4 = @(18, 2, 32, 0, 0); 5 = @(24, 2, 43, 0, 0); 6 = @(16, 4, 27, 0, 0)
        7 = @(18, 4, 31, 0, 0); 8 = @(22, 2, 38, 2, 39); 9 = @(22, 3, 36, 2, 37)
        10 = @(26, 4, 43, 1, 44)
    }
    return $levels[$Version]
}

function Get-QrAlignment([int]$Version) {
    $positions = @{
        1 = @(); 2 = @(6, 18); 3 = @(6, 22); 4 = @(6, 26); 5 = @(6, 30)
        6 = @(6, 34); 7 = @(6, 22, 38); 8 = @(6, 24, 42); 9 = @(6, 26, 46); 10 = @(6, 28, 50)
    }
    return $positions[$Version]
}

function Get-QrCapacity($Spec) {
    return ($Spec[1] * $Spec[2]) + ($Spec[3] * $Spec[4])
}

function Get-QrDataCodewords([byte[]]$Payload, [int]$Version, [int]$Capacity) {
    $countBits = 8
    if ($Version -ge 10) { $countBits = 16 }
    $bits = New-IntList
    Add-QrBits $bits 4 4
    Add-QrBits $bits $Payload.Length $countBits
    foreach ($byte in $Payload) { Add-QrBits $bits ([int]$byte) 8 }
    $capacityBits = $Capacity * 8
    $terminator = $capacityBits - $bits.Count
    if ($terminator -gt 4) { $terminator = 4 }
    if ($terminator -lt 0) { $terminator = 0 }
    for ($index = 0; $index -lt $terminator; $index++) { $bits.Add(0) }
    while (($bits.Count % 8) -ne 0) { $bits.Add(0) }
    $pad = 0xEC
    while ($bits.Count -lt $capacityBits) {
        Add-QrBits $bits $pad 8
        if ($pad -eq 0xEC) { $pad = 0x11 } else { $pad = 0xEC }
    }
    $codewords = New-Object int[] $Capacity
    for ($index = 0; $index -lt $Capacity; $index++) {
        $value = 0
        for ($bit = 0; $bit -lt 8; $bit++) {
            $value = ($value * 2) + $bits[($index * 8) + $bit]
        }
        $codewords[$index] = $value
    }
    return $codewords
}

function Get-QrBlocks($Codewords, $Spec) {
    $generator = Get-QrGenerator $Spec[0]
    $blocks = New-Object System.Collections.Generic.List[object]
    $offset = 0
    $groups = New-Object System.Collections.Generic.List[object]
    $groups.Add(@{ Count = [int]$Spec[1]; Data = [int]$Spec[2] })
    $groups.Add(@{ Count = [int]$Spec[3]; Data = [int]$Spec[4] })
    foreach ($group in $groups) {
        for ($count = 0; $count -lt $group.Count; $count++) {
            $data = New-Object int[] $group.Data
            for ($index = 0; $index -lt $group.Data; $index++) { $data[$index] = $Codewords[$offset + $index] }
            $offset += $group.Data
            $blocks.Add(@{ Data = $data; Ecc = (Get-QrRemainder $data $generator) })
        }
    }
    # A one-block symbol must stay a list. PowerShell otherwise unwraps it.
    return ,$blocks
}

function Get-QrInterleaved($Blocks) {
    $result = New-IntList
    $longest = 0
    foreach ($block in $Blocks) {
        if ($block.Data.Length -gt $longest) { $longest = $block.Data.Length }
    }
    for ($index = 0; $index -lt $longest; $index++) {
        foreach ($block in $Blocks) {
            if ($index -lt $block.Data.Length) { $result.Add($block.Data[$index]) }
        }
    }
    $eccLength = $Blocks[0].Ecc.Length
    for ($index = 0; $index -lt $eccLength; $index++) {
        foreach ($block in $Blocks) { $result.Add($block.Ecc[$index]) }
    }
    return $result.ToArray()
}

function Get-QrSize($Module) {
    # PowerShell enumerates .Length across jagged rows, so the outer count
    # has to come from the collection itself.
    return ([System.Collections.ICollection]$Module).Count
}

function New-QrMatrix([int]$Size) {
    $rows = New-Object object[] $Size
    for ($row = 0; $row -lt $Size; $row++) {
        $rows[$row] = New-Object object[] $Size
    }
    return $rows
}

function Set-QrModule($Module, [int]$Row, [int]$Column, $Value) {
    $Module[$Row][$Column] = $Value
}

function Add-QrFinder($Module, [int]$Row, [int]$Column, [int]$Size) {
    for ($y = -1; $y -le 7; $y++) {
        for ($x = -1; $x -le 7; $x++) {
            $yy = $Row + $y
            $xx = $Column + $x
            if ($yy -lt 0 -or $yy -ge $Size -or $xx -lt 0 -or $xx -ge $Size) { continue }
            $dark = $false
            if ($y -ge 0 -and $y -le 6 -and $x -ge 0 -and $x -le 6) {
                if ($y -eq 0 -or $y -eq 6 -or $x -eq 0 -or $x -eq 6 -or ($y -ge 2 -and $y -le 4 -and $x -ge 2 -and $x -le 4)) {
                    $dark = $true
                }
            }
            Set-QrModule $Module $yy $xx $dark
        }
    }
}

function Place-QrCode([int]$Version, $Codewords) {
    $size = 21 + (($Version - 1) * 4)
    $module = New-QrMatrix $size
    Add-QrFinder $module 0 0 $size
    Add-QrFinder $module 0 ($size - 7) $size
    Add-QrFinder $module ($size - 7) 0 $size
    $positions = @(Get-QrAlignment $Version)
    foreach ($row in $positions) {
        foreach ($column in $positions) {
            if ($null -ne $module[$row][$column]) { continue }
            for ($y = -2; $y -le 2; $y++) {
                for ($x = -2; $x -le 2; $x++) {
                    $distance = [Math]::Max([Math]::Abs($x), [Math]::Abs($y))
                    Set-QrModule $module ($row + $y) ($column + $x) ($distance -ne 1)
                }
            }
        }
    }
    for ($index = 8; $index -lt ($size - 8); $index++) {
        if ($null -eq $module[6][$index]) { Set-QrModule $module 6 $index (($index % 2) -eq 0) }
        if ($null -eq $module[$index][6]) { Set-QrModule $module $index 6 (($index % 2) -eq 0) }
    }
    Set-QrModule $module ($size - 8) 8 $true
    for ($index = 0; $index -lt 9; $index++) {
        if ($null -eq $module[8][$index]) { Set-QrModule $module 8 $index $false }
        if ($null -eq $module[$index][8]) { Set-QrModule $module $index 8 $false }
    }
    for ($index = 0; $index -lt 8; $index++) {
        if ($null -eq $module[8][$size - 1 - $index]) { Set-QrModule $module 8 ($size - 1 - $index) $false }
        if ($null -eq $module[$size - 1 - $index][8]) { Set-QrModule $module ($size - 1 - $index) 8 $false }
    }
    if ($Version -ge 7) {
        $versionBits = @{ 7 = 0x07C94; 8 = 0x085BC; 9 = 0x09A99; 10 = 0x0A4D3 }[$Version]
        for ($index = 0; $index -lt 18; $index++) {
            $bit = (Shift-RightUInt ([uint32]$versionBits) $index) -band [uint32]1
            $row = [int][Math]::Floor($index / 3)
            $column = $index % 3
            Set-QrModule $module $row ($size - 11 + $column) ($bit -eq 1)
            Set-QrModule $module ($size - 11 + $column) $row ($bit -eq 1)
        }
    }
    $bitIndex = 0
    $upward = $true
    $column = $size - 1
    while ($column -gt 0) {
        if ($column -eq 6) { $column-- }
        $rows = @()
        if ($upward) {
            for ($row = $size - 1; $row -ge 0; $row--) { $rows += $row }
        } else {
            for ($row = 0; $row -lt $size; $row++) { $rows += $row }
        }
        foreach ($row in $rows) {
            foreach ($offset in @(0, -1)) {
                $xx = $column + $offset
                if ($null -eq $module[$row][$xx]) {
                    $dark = $false
                    if ($bitIndex -lt ($Codewords.Length * 8)) {
                        $word = $Codewords[[int][Math]::Floor($bitIndex / 8)]
                        $shift = 7 - ($bitIndex % 8)
                        $dark = ((Shift-RightUInt ([uint32]$word) $shift) -band [uint32]1) -eq 1
                    }
                    Set-QrModule $module $row $xx $dark
                    $bitIndex++
                }
            }
        }
        $upward = -not $upward
        $column -= 2
    }
    return $module
}

function Test-QrMask([int]$Pattern, [int]$Row, [int]$Column) {
    if ($Pattern -eq 0) { return (($Row + $Column) % 2) -eq 0 }
    if ($Pattern -eq 1) { return ($Row % 2) -eq 0 }
    if ($Pattern -eq 2) { return ($Column % 3) -eq 0 }
    if ($Pattern -eq 3) { return (($Row + $Column) % 3) -eq 0 }
    if ($Pattern -eq 4) { return (([int][Math]::Floor($Row / 2) + [int][Math]::Floor($Column / 3)) % 2) -eq 0 }
    if ($Pattern -eq 5) { return ((($Row * $Column) % 2) + (($Row * $Column) % 3)) -eq 0 }
    if ($Pattern -eq 6) { return (((($Row * $Column) % 2) + (($Row * $Column) % 3)) % 2) -eq 0 }
    return (((($Row + $Column) % 2) + (($Row * $Column) % 3)) % 2) -eq 0
}

function Get-QrReserved([int]$Version) {
    $size = 21 + (($Version - 1) * 4)
    $reserved = New-QrMatrix $size
    function Mark-Finder($OriginRow, $OriginColumn) {
        for ($y = -1; $y -le 7; $y++) {
            for ($x = -1; $x -le 7; $x++) {
                $yy = $OriginRow + $y
                $xx = $OriginColumn + $x
                if ($yy -ge 0 -and $yy -lt $size -and $xx -ge 0 -and $xx -lt $size) {
                    $reserved[$yy][$xx] = $true
                }
            }
        }
    }
    Mark-Finder 0 0
    Mark-Finder 0 ($size - 7)
    Mark-Finder ($size - 7) 0
    $positions = @(Get-QrAlignment $Version)
    foreach ($row in $positions) {
        foreach ($column in $positions) {
            if ($reserved[$row][$column] -eq $true) { continue }
            for ($y = -2; $y -le 2; $y++) {
                for ($x = -2; $x -le 2; $x++) { $reserved[$row + $y][$column + $x] = $true }
            }
        }
    }
    for ($index = 8; $index -lt ($size - 8); $index++) {
        $reserved[6][$index] = $true
        $reserved[$index][6] = $true
    }
    $reserved[$size - 8][8] = $true
    for ($index = 0; $index -lt 9; $index++) {
        $reserved[8][$index] = $true
        $reserved[$index][8] = $true
    }
    for ($index = 0; $index -lt 8; $index++) {
        $reserved[8][$size - 1 - $index] = $true
        $reserved[$size - 1 - $index][8] = $true
    }
    if ($Version -ge 7) {
        for ($index = 0; $index -lt 18; $index++) {
            $row = [int][Math]::Floor($index / 3)
            $column = $index % 3
            $reserved[$row][$size - 11 + $column] = $true
            $reserved[$size - 11 + $column][$row] = $true
        }
    }
    return $reserved
}

function Copy-QrMatrix($Module) {
    $size = Get-QrSize $Module
    $copy = New-QrMatrix $size
    for ($row = 0; $row -lt $size; $row++) {
        for ($column = 0; $column -lt $size; $column++) {
            $copy[$row][$column] = [bool]$Module[$row][$column]
        }
    }
    return $copy
}

function Add-QrFormat($Module, [int]$Mask) {
    $formats = @(0x5412, 0x5125, 0x5E7C, 0x5B4B, 0x45F9, 0x40CE, 0x4F97, 0x4AA0)
    $size = Get-QrSize $Module
    $bits = New-IntList
    Add-QrBits $bits $formats[$Mask] 15
    $first = @(
        @(8, 0), @(8, 1), @(8, 2), @(8, 3), @(8, 4), @(8, 5), @(8, 7), @(8, 8),
        @(7, 8), @(5, 8), @(4, 8), @(3, 8), @(2, 8), @(1, 8), @(0, 8))
    $second = @(
        @(($size - 1), 8), @(($size - 2), 8), @(($size - 3), 8), @(($size - 4), 8),
        @(($size - 5), 8), @(($size - 6), 8), @(($size - 7), 8), @(8, ($size - 8)),
        @(8, ($size - 7)), @(8, ($size - 6)), @(8, ($size - 5)), @(8, ($size - 4)),
        @(8, ($size - 3)), @(8, ($size - 2)), @(8, ($size - 1)))
    for ($index = 0; $index -lt 15; $index++) {
        $dark = $bits[$index] -eq 1
        Set-QrModule $Module $first[$index][0] $first[$index][1] $dark
        Set-QrModule $Module $second[$index][0] $second[$index][1] $dark
    }
}

function Get-QrPenalty($Module) {
    $size = Get-QrSize $Module
    $score = 0
    for ($row = 0; $row -lt $size; $row++) {
        $run = 1
        for ($column = 1; $column -lt $size; $column++) {
            if ($Module[$row][$column] -eq $Module[$row][$column - 1]) {
                $run++
                if ($run -eq 5) { $score += 3 } elseif ($run -gt 5) { $score += 1 }
            } else { $run = 1 }
        }
    }
    for ($column = 0; $column -lt $size; $column++) {
        $run = 1
        for ($row = 1; $row -lt $size; $row++) {
            if ($Module[$row][$column] -eq $Module[$row - 1][$column]) {
                $run++
                if ($run -eq 5) { $score += 3 } elseif ($run -gt 5) { $score += 1 }
            } else { $run = 1 }
        }
    }
    for ($row = 0; $row -lt ($size - 1); $row++) {
        for ($column = 0; $column -lt ($size - 1); $column++) {
            $value = $Module[$row][$column]
            if ($value -eq $Module[$row][$column + 1] -and $value -eq $Module[$row + 1][$column] -and $value -eq $Module[$row + 1][$column + 1]) {
                $score += 3
            }
        }
    }
    $finder = @($true, $false, $true, $true, $true, $false, $true)
    for ($row = 0; $row -lt $size; $row++) {
        for ($column = 0; $column -le ($size - 7); $column++) {
            $matched = $true
            for ($index = 0; $index -lt 7; $index++) {
                if ($Module[$row][$column + $index] -ne $finder[$index]) { $matched = $false; break }
            }
            if (-not $matched) { continue }
            $before = $column -ge 4
            if ($before) {
                for ($index = 0; $index -lt 4; $index++) {
                    if ($Module[$row][$column - 4 + $index]) { $before = $false }
                }
            }
            $after = ($column + 11) -le $size
            if ($after) {
                for ($index = 0; $index -lt 4; $index++) {
                    if ($Module[$row][$column + 7 + $index]) { $after = $false }
                }
            }
            if ($before -or $after) { $score += 40 }
        }
    }
    for ($column = 0; $column -lt $size; $column++) {
        for ($row = 0; $row -le ($size - 7); $row++) {
            $matched = $true
            for ($index = 0; $index -lt 7; $index++) {
                if ($Module[$row + $index][$column] -ne $finder[$index]) { $matched = $false; break }
            }
            if (-not $matched) { continue }
            $before = $row -ge 4
            if ($before) {
                for ($index = 0; $index -lt 4; $index++) {
                    if ($Module[$row - 4 + $index][$column]) { $before = $false }
                }
            }
            $after = ($row + 11) -le $size
            if ($after) {
                for ($index = 0; $index -lt 4; $index++) {
                    if ($Module[$row + 7 + $index][$column]) { $after = $false }
                }
            }
            if ($before -or $after) { $score += 40 }
        }
    }
    $dark = 0
    for ($row = 0; $row -lt $size; $row++) {
        for ($column = 0; $column -lt $size; $column++) {
            if ($Module[$row][$column]) { $dark++ }
        }
    }
    $percent = [int][Math]::Floor(($dark * 100) / ($size * $size))
    $distance = [Math]::Abs($percent - 50)
    $score += [int][Math]::Floor($distance / 5) * 10
    return $score
}

function Get-QrMatrix([string]$Text, $Mask = $null) {
    Initialize-QrField
    $payload = [System.Text.Encoding]::UTF8.GetBytes($Text)
    $version = 0
    for ($candidate = 1; $candidate -le 10; $candidate++) {
        $countBits = 8
        if ($candidate -ge 10) { $countBits = 16 }
        $spec = Get-QrLevel $candidate
        $capacity = Get-QrCapacity $spec
        if ((4 + $countBits + ($payload.Length * 8)) -le ($capacity * 8)) {
            $version = $candidate
            break
        }
    }
    if ($version -eq 0) { throw 'The text is too long for a version 10-M QR symbol' }
    $spec = Get-QrLevel $version
    $codewords = Get-QrInterleaved (Get-QrBlocks (Get-QrDataCodewords $payload $version (Get-QrCapacity $spec)) $spec)
    $placed = Place-QrCode $version $codewords
    $reserved = Get-QrReserved $version
    $patterns = @(0, 1, 2, 3, 4, 5, 6, 7)
    if ($null -ne $Mask) { $patterns = @([int]$Mask) }
    $best = $null
    $bestScore = $null
    $bestMask = 0
    foreach ($pattern in $patterns) {
        $masked = Copy-QrMatrix $placed
        $size = Get-QrSize $masked
        for ($row = 0; $row -lt $size; $row++) {
            for ($column = 0; $column -lt $size; $column++) {
                if ($reserved[$row][$column] -ne $true -and (Test-QrMask $pattern $row $column)) {
                    $masked[$row][$column] = -not $masked[$row][$column]
                }
            }
        }
        Add-QrFormat $masked $pattern
        $score = Get-QrPenalty $masked
        if ($null -eq $bestScore -or $score -lt $bestScore) {
            $best = $masked
            $bestScore = $score
            $bestMask = $pattern
        }
    }
    return @{ Matrix = $best; Version = $version; Mask = $bestMask }
}

function Get-QrBitmap($Matrix, [int]$Scale = 8, [int]$Quiet = 4) {
    $modules = Get-QrSize $Matrix
    $width = ($modules + ($Quiet * 2)) * $Scale
    $rowStride = ($width * 3 + 3) -band -bnot 3
    $pixels = New-Object System.IO.MemoryStream
    for ($y = $width - 1; $y -ge 0; $y--) {
        $moduleY = [int][Math]::Floor($y / $Scale) - $Quiet
        for ($x = 0; $x -lt $width; $x++) {
            $moduleX = [int][Math]::Floor($x / $Scale) - $Quiet
            $dark = $moduleY -ge 0 -and $moduleY -lt $modules -and $moduleX -ge 0 -and $moduleX -lt $modules -and $Matrix[$moduleY][$moduleX]
            if ($dark) { $pixels.WriteByte(0); $pixels.WriteByte(0); $pixels.WriteByte(0) }
            else { $pixels.WriteByte(255); $pixels.WriteByte(255); $pixels.WriteByte(255) }
        }
        $padding = $rowStride - ($width * 3)
        for ($index = 0; $index -lt $padding; $index++) { $pixels.WriteByte(0) }
    }
    $header = New-Object byte[] 54
    $header[0] = 66; $header[1] = 77
    $size = 54 + [int]$pixels.Length
    [Array]::Copy([BitConverter]::GetBytes([int]$size), 0, $header, 2, 4)
    [Array]::Copy([BitConverter]::GetBytes([int]54), 0, $header, 10, 4)
    [Array]::Copy([BitConverter]::GetBytes([int]40), 0, $header, 14, 4)
    [Array]::Copy([BitConverter]::GetBytes([int]$width), 0, $header, 18, 4)
    [Array]::Copy([BitConverter]::GetBytes([int]$width), 0, $header, 22, 4)
    $header[26] = 1
    $header[28] = 24
    [Array]::Copy([BitConverter]::GetBytes([int]$pixels.Length), 0, $header, 34, 4)
    $output = New-Object System.IO.MemoryStream
    $output.Write($header, 0, $header.Length)
    $output.Write($pixels.ToArray(), 0, [int]$pixels.Length)
    return $output.ToArray()
}
