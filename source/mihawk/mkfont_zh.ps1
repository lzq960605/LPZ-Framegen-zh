# LPZ Framegen - gera a fonte CJK do menu (menu_font_zh.h) a partir da Microsoft YaHei.
# Percorre os arquivos com texto do menu, coleta os caracteres CJK usados e gera um atlas por tamanho de fonte.
Add-Type -AssemblyName System.Drawing
$ErrorActionPreference = "Stop"
$root = $PSScriptRoot
$srcFiles = @("$root\menu_logic.h", "$root\menu_draw.h", "$root\menu_tabs.h")

# ---- coleta dos caracteres ----
$chars = New-Object System.Collections.Generic.HashSet[int]
foreach ($f in $srcFiles) {
  $txt = [System.IO.File]::ReadAllText($f, [System.Text.Encoding]::UTF8)
  foreach ($ch in $txt.ToCharArray()) {
    $c = [int][char]$ch
    if (($c -ge 0x4E00 -and $c -le 0x9FFF) -or ($c -ge 0x3000 -and $c -le 0x303F) -or ($c -ge 0xFF00 -and $c -le 0xFFEF)) {
      [void]$chars.Add($c)
    }
  }
}
$codes = ($chars | Sort-Object)
Write-Output ("caracteres CJK: " + $codes.Count)

# ---- fontes do menu: nome, ascent, descent, tamanho em px ----
$fonts = @(
  @{ n = "F_TITLE_S"; asc = 64; desc = 16; px = 66 },
  @{ n = "F_LABEL";   asc = 41; desc = 11; px = 42 },
  @{ n = "F_VALUE";   asc = 37; desc = 10; px = 38 },
  @{ n = "F_BIG";     asc = 45; desc = 12; px = 46 },
  @{ n = "F_DESC";    asc = 32; desc = 8;  px = 33 },
  @{ n = "F_KEYS";    asc = 31; desc = 8;  px = 31 },
  @{ n = "F_SMALL";   asc = 28; desc = 7;  px = 28 },
  @{ n = "F_VER";     asc = 30; desc = 8;  px = 30 }
)

$fam = New-Object System.Drawing.FontFamily("Microsoft YaHei")
$style = [System.Drawing.FontStyle]::Regular
$em = $fam.GetEmHeight($style)
$cellAsc = $fam.GetCellAscent($style)
$fmt = [System.Drawing.StringFormat]::GenericTypographic
$sb = New-Object System.Text.StringBuilder
[void]$sb.AppendLine("/* gerado por tools/mkfont_zh.ps1 - fonte Microsoft YaHei (CJK) */")
[void]$sb.AppendLine("#pragma once")

foreach ($fo in $fonts) {
  $px = $fo.px
  $font = New-Object System.Drawing.Font($fam, $px, $style, [System.Drawing.GraphicsUnit]::Pixel)
  $ascPx = [Math]::Round($cellAsc * $px / $em)
  $adv = [int][Math]::Round($px * 1.0)
  $data = New-Object System.Collections.Generic.List[byte]
  $rows = New-Object System.Collections.Generic.List[string]
  $n = 0
  foreach ($c in $codes) {
    $ch = [string][char]$c
    $path = New-Object System.Drawing.Drawing2D.GraphicsPath
    $path.AddString($ch, $fam, $style, $px, (New-Object System.Drawing.PointF(0,0)), $fmt)
    $b = $path.GetBounds()
    $path.Dispose()
    if ($b.Width -le 0 -or $b.Height -le 0) {
      $rows.Add("{0,0,0,0,0,$adv}")
      $n++
      continue
    }
    $x0 = [int][Math]::Floor($b.X)
    $y0 = [int][Math]::Floor($b.Y)
    $w = [int][Math]::Ceiling($b.X + $b.Width) - $x0 + 2
    $h = [int][Math]::Ceiling($b.Y + $b.Height) - $y0 + 2
    if ($w -gt 255) { $w = 255 }
    if ($h -gt 255) { $h = 255 }
    $bmp = New-Object System.Drawing.Bitmap $w, $h
    $g = [System.Drawing.Graphics]::FromImage($bmp)
    $g.TextRenderingHint = [System.Drawing.Text.TextRenderingHint]::AntiAliasGridFit
    $g.Clear([System.Drawing.Color]::Black)
    $g.DrawString($ch, $font, [System.Drawing.Brushes]::White, (1 - $x0), (1 - $y0), $fmt)
    $g.Dispose()
    $off = $data.Count
    for ($yy = 0; $yy -lt $h; $yy++) {
      for ($xx = 0; $xx -lt $w; $xx++) { $data.Add($bmp.GetPixel($xx, $yy).G) }
    }
    $bmp.Dispose()
    $bx = $x0 - 1
    $by = ($y0 - 1) - $ascPx
    if ($by -lt -128) { $by = -128 }
    if ($by -gt 127) { $by = 127 }
    if ($bx -lt -128) { $bx = -128 }
    if ($bx -gt 127) { $bx = 127 }
    $rows.Add("{$off,$w,$h,$bx,$by,$adv}")
    $n++
  }
  $name = $fo.n
  [void]$sb.AppendLine("static const unsigned char ${name}_ZD[] = {" + ($data -join ",") + "};")
  [void]$sb.AppendLine("static const struct mf_glyph ${name}_ZG[] = {" + ($rows -join ",") + "};")
  [void]$sb.AppendLine("static const uint16_t ${name}_ZC[] = {" + ($codes -join ",") + "};")
  Write-Output ("${name}: px=$px chars=$n bytes=" + $data.Count)
}

[void]$sb.AppendLine("static const struct mf_zh_font ZH_TITLE_S = {F_TITLE_S_ZG, F_TITLE_S_ZC, F_TITLE_S_ZD, " + $codes.Count + "};")
[void]$sb.AppendLine("static const struct mf_zh_font ZH_LABEL = {F_LABEL_ZG, F_LABEL_ZC, F_LABEL_ZD, " + $codes.Count + "};")
[void]$sb.AppendLine("static const struct mf_zh_font ZH_VALUE = {F_VALUE_ZG, F_VALUE_ZC, F_VALUE_ZD, " + $codes.Count + "};")
[void]$sb.AppendLine("static const struct mf_zh_font ZH_BIG = {F_BIG_ZG, F_BIG_ZC, F_BIG_ZD, " + $codes.Count + "};")
[void]$sb.AppendLine("static const struct mf_zh_font ZH_DESC = {F_DESC_ZG, F_DESC_ZC, F_DESC_ZD, " + $codes.Count + "};")
[void]$sb.AppendLine("static const struct mf_zh_font ZH_KEYS = {F_KEYS_ZG, F_KEYS_ZC, F_KEYS_ZD, " + $codes.Count + "};")
[void]$sb.AppendLine("static const struct mf_zh_font ZH_SMALL = {F_SMALL_ZG, F_SMALL_ZC, F_SMALL_ZD, " + $codes.Count + "};")
[void]$sb.AppendLine("static const struct mf_zh_font ZH_VER = {F_VER_ZG, F_VER_ZC, F_VER_ZD, " + $codes.Count + "};")

[System.IO.File]::WriteAllText("$root\menu_font_zh.h", $sb.ToString(), (New-Object System.Text.UTF8Encoding($false)))
Write-Output "menu_font_zh.h gerado"
