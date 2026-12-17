# -*- coding: utf-8 -*-
"""LPZ Framegen v2.0 汉化：给 GPU 菜单图集（menu_atlas.h）追加中文字形。
读取上游 v2.0 的 menu_atlas.h（2048x915），把新字形画在新增的行（915..1600）里，
并给需要的字体追加中文 cp/glyph 条目（共享同一批像素）。
注意：需要先把 menu_atlas.h 恢复成上游 v2.0 原版再运行（见下方 OLD_AH 注释）。
依赖：Python 3 + Pillow，字体默认 C:\Windows\Fonts\msyh.ttc（可用 LPZ_CJK_FONT 指定）。"""
import io, os, re, math
from PIL import Image, ImageDraw, ImageFont

ROOT = __import__("os").path.dirname(__import__("os").path.abspath(__file__))
AW = 2048
OLD_AH = 915              # v2.0 原版图集行数（先恢复上游 menu_atlas.h：git show upstream/v2.0:source/mihawk/menu_atlas.h > menu_atlas.h）
NEW_AH = 1600             # 扩展后的行数（对应 zy 版 .lsfg 管线里 image[75] 的 0x320000 字节）
FONT_FILE = __import__("os").environ.get("LPZ_CJK_FONT", r"C:\Windows\Fonts\msyh.ttc")

# ---------------- 读取旧 atlas ----------------
txt = io.open(os.path.join(ROOT, "menu_atlas.h"), encoding="utf-8").read()
m = re.search(r"static const uint8_t MG_ATLAS\[(\d+)\] = \{([^}]*)\};", txt, re.S)
old_bytes = bytes(int(x) for x in m.group(2).split(","))
if len(old_bytes) != 2048 * OLD_AH:
    raise SystemExit("menu_atlas.h 不是 v2.0 原版（%d 字节 != %d）：先执行 git show upstream/v2.0:source/mihawk/menu_atlas.h > menu_atlas.h" % (len(old_bytes), 2048 * OLD_AH))
img = np = None

# 字体表
font_block = re.search(r"static const struct mg_font MG_FONTS\[MG_NFONT\] = \{(.*?)\};", txt, re.S).group(1)
fonts = []
for m2 in re.finditer(r"\{MG_G_(\w+),0,MG_CP_\w+,(\d+),([^,]+),([^}]+)\}", font_block):
    fonts.append({"name": m2.group(1), "ncp": int(m2.group(2)), "asc": float(m2.group(3)), "desc": float(m2.group(4))})
print("fonts:", [f["name"] for f in fonts])

cps = {}
gl = {}
# 现有 glyph 结构按字段解析
glyph_pat = re.compile(r"\{(-?\d+),(-?\d+),(\d+),(\d+),(-?\d+),(-?\d+),(-?[\d.]+)f?\}")
for f in fonts:
    nm = f["name"]
    cm = re.search(r"static const uint16_t MG_CP_%s\[(\d+)\] = \{([^}]*)\};" % nm, txt)
    cps[nm] = [int(x) for x in cm.group(2).split(",")]
    gm = re.search(r"static const struct mg_glyph MG_G_%s\[(\d+)\] = \{(.*?)\};" % nm, txt, re.S)
    gl[nm] = [tuple(x) for x in glyph_pat.findall(gm.group(2))]  # strings
    assert len(cps[nm]) == f["ncp"] and len(gl[nm]) == f["ncp"], (nm, len(cps[nm]), len(gl[nm]), f["ncp"])

# ---------------- 收集分组字符 ----------------
big = io.open(os.path.join(ROOT, "menu_big.h"), encoding="utf-8").read()
v13 = io.open(os.path.join(ROOT, "menu_v13.h"), encoding="utf-8").read()

def cjk(s):
    return set(ch for ch in s if (('\u4e00' <= ch <= '\u9fff') or ch in '·（）？：，。、！→○✕—'))

all_big = cjk(big) | cjk(v13)
# 分段标题（BS）
sec = set()
for mm in re.finditer(r'BS\("([^"]*)"\)', big):
    sec |= cjk(mm.group(1))
labels = set()
for mm in re.finditer(r'BR\("([^"]*)"', big):
    labels |= cjk(mm.group(1))
# TABS
tabs = set("帧生成高级补丁游戏加载界面分享")
# 小集合（小字号字体用）
small = set("待切换默认帧生成已关不增加输入延迟")
small |= set("游戏矢量最清晰光流免费屏幕显示灰色增加淡色减少选中项复杂场景可能卡顿")
small |= set("仅更宽无包平滑已开输出随引擎切换需重启运动车辆角色偏高顶部居中左上右上轻度正常稳定驾驶时始终关闭开高级图形→○✕")
# 大字号标题（B32）= 所有行标签 + 确认框
b32 = labels | set("切换帧生成引擎？恢复全部设置？引擎从")

buckets = {
    "b21": (21, sec | set("关开")),
    "b23": (24, small),
    "b28": (29, all_big),
    "b36": (37, tabs),
    "b42": (43, b32),
}
need_buckets = ["b21", "b23", "b28", "b36", "b42"]

# ---------------- 渲染字形 ----------------
new = bytearray(old_bytes) + bytearray(AW * (NEW_AH - OLD_AH))
cur_x, cur_y, shelf_h = 0, OLD_AH, 0
# 为每个 bucket 准备字形：char -> (x,y,w,h,bx,by,adv)
bucket_glyphs = {}
for bn in need_buckets:
    px, chars = buckets[bn]
    font = ImageFont.truetype(FONT_FILE, px)
    items = []
    for ch in sorted(chars):
        try:
            bb = font.getbbox(ch, anchor="ls")
        except Exception:
            continue
        l, t, r, b = bb
        w = int(r - l) + 2
        h = int(b - t) + 2
        if w <= 1 or h <= 1:
            continue
        adv = float(font.getlength(ch))
        items.append([ch, w, h, l - 1, t - 1, adv, None])
    # shelf packing by height desc
    items.sort(key=lambda it: (-it[2], -it[1]))
    for it in items:
        ch, w, h = it[0], it[1], it[2]
        if cur_x + w > AW:
            cur_x = 0; cur_y += shelf_h; shelf_h = 0
        if cur_y + h > NEW_AH:
            raise SystemExit("atlas full at %s / %s" % (bn, ch))
        it[6] = (cur_x, cur_y)
        # 画像素
        tmp = Image.new("L", (w, h), 0)
        d = ImageDraw.Draw(tmp)
        d.text((1 - (it[3] + 1), 1 - (it[4] + 1)), ch, font=font, fill=255, anchor="ls")
        pix = tmp.tobytes()
        for yy in range(h):
            off = (cur_y + yy) * AW + cur_x
            new[off:off + w] = pix[yy * w:(yy + 1) * w]
        cur_x += w
        if h > shelf_h:
            shelf_h = h
    # 按字符排序输出
    gmap = {}
    for it in items:
        gmap[it[0]] = (it[6][0], it[6][1], it[1], it[2], it[3], it[4], it[5])
    bucket_glyphs[bn] = gmap
    print("%s: %d chars px=%d  atlas cursor y=%d" % (bn, len(gmap), px, cur_y))

# ---------------- 字体 -> bucket ----------------
mapping = {
    "S16": "b21", "S17": "b23", "S20": "b23", "S21": "b28", "S22": "b28",
    "S24": "b28", "S26": "b28", "S28": "b36", "S42": None,
    "R17": "b23", "R18": "b23", "R19": "b23", "R20": "b23", "R21": "b28",
    "R22": "b28", "R28": None, "B21": "b28", "B28": None, "B32": "b42",
    "B76": None, "SYM": None,
}

# ---------------- 重新生成数组 ----------------
def fmt_glyph(t):
    ax, ay, w, h, bx, by, adv = t
    adv = float(str(adv).rstrip("f"))
    return "{%d,%d,%d,%d,%d,%d,%.3ff}" % (int(ax), int(ay), int(w), int(h), int(bx), int(by), adv)

out_parts = []
# 头部
out_parts.append("/* gerado por bench/menu_gpu/mkatlas.py - letras Inter (c) The Inter Project Authors, SIL Open Font License 1.1 */\n")
out_parts.append("/* (zh) CJK glyphs appended for the Simplified Chinese build */\n")
out_parts.append("#pragma once\n#include <stdint.h>\n")
out_parts.append("#define MG_AW %d\n#define MG_AH %d\n#define MG_K 0.940\n" % (AW, NEW_AH))
out_parts.append("struct mg_glyph { uint16_t ax, ay; uint8_t w, h; int8_t bx, by; float adv; };\n")
out_parts.append("struct mg_font { const struct mg_glyph *g; int n0; const uint16_t *cp; int ncp; float asc, desc; };\n")
# 原 enum 行
enum_line = re.search(r"enum \{[^\n]*MG_NFONT \};", txt).group(0)
out_parts.append(enum_line + "\n")

for f in fonts:
    nm = f["name"]
    bn = mapping.get(nm)
    if bn:
        gm = bucket_glyphs[bn]
        chars = sorted(gm.keys())
        newcps = cps[nm] + [ord(c) for c in chars]
        newgl = list(gl[nm]) + [(str(gm[c][0]), str(gm[c][1]), str(gm[c][2]), str(gm[c][3]), str(gm[c][4]), str(gm[c][5]), "%.3ff" % gm[c][6]) for c in chars]
        ncp = len(newcps)
    else:
        newcps = cps[nm]
        newgl = list(gl[nm])
        ncp = len(newcps)
    out_parts.append("static const uint16_t MG_CP_%s[%d] = {%s};\n" % (nm, len(newcps), ",".join(str(x) for x in newcps)))
    out_parts.append("static const struct mg_glyph MG_G_%s[%d] = {%s};\n" % (nm, len(newgl), ",".join(fmt_glyph(t) for t in newgl)))
    f["ncp_new"] = ncp

fonts_def = ",".join("{MG_G_%s,0,MG_CP_%s,%d,%g,%g}" % (f["name"], f["name"], f["ncp_new"], f["asc"], f["desc"]) for f in fonts)
out_parts.append("static const struct mg_font MG_FONTS[MG_NFONT] = {%s};\n" % fonts_def)
out_parts.append("static const uint8_t MG_ATLAS[%d] = {%s};\n" % (len(new), ",".join(str(x) for x in new)))

io.open(os.path.join(ROOT, "menu_atlas.h"), "w", encoding="utf-8", newline="\n").write("".join(out_parts))
print("menu_atlas.h 写出: %d 字节, 图集 %d 行 (%d 字节)" % (len(new), NEW_AH, len(new)))
