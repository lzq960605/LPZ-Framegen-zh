#!/bin/sh
# LPZ Framegen v2.0 简体中文版 —— 重新构建
# 用法：PS5_PAYLOAD_SDK=/path/to/ps5-payload-sdk sh build-zh.sh
# 说明：中文字形已生成在 menu_font_zh.h / menu_atlas.h 中，无需重新生成；
#       如改了中文文案，先运行 source/mihawk/mkfont_zh.ps1 和 source/mihawk/mkatlas_zh.py。
set -e
S="${PS5_PAYLOAD_SDK:?set PS5_PAYLOAD_SDK to your ps5-payload-sdk folder}"
export PATH="$S/win:$PATH"
ROOT="$(cd "$(dirname "$0")" && pwd)"
cd "$ROOT/source"

# ---- 1) mihawk（帧生成注入器：中文小菜单 + 中文 GPU 大菜单图集）----
cd mihawk
python -I mkpipe.py
python -I -c "b=open('../menu/font.bin','rb').read();open('font_bin.h','w',newline='').write('#define FONT_LEN %d\nstatic const unsigned char FONT[%d] = {%s};\n'%(len(b),len(b),','.join(str(x) for x in b)))"
clang -target x86_64-unknown-none -ffreestanding -fPIE -mno-red-zone -fno-stack-protector -fno-builtin -mgeneral-regs-only -fno-jump-tables -O2 -Wall -c blob.c -o blob.o
ld.lld -T blob.ld -o blob.elf blob.o 2>/dev/null
llvm-objcopy -O binary blob.elf blob.bin
llvm-nm blob.elf | awk '$3=="mh_pad"{print "#define BLOB_PAD_OFF (0x" $1 ")"} $3=="mh_rate"{print "#define BLOB_RATE_OFF (0x" $1 ")"}' > blob_off.h
grep -q BLOB_PAD_OFF blob_off.h
grep -q BLOB_RATE_OFF blob_off.h
python -I -c "b=open('blob.bin','rb').read();assert len(b)<=0x1900,len(b);open('blob_bin.h','w',newline='\n').write('static const unsigned char BLOB[%d] = {%s};\n'%(len(b),','.join(str(x) for x in b)))"
# 关键：-DFOUR_BUF（v2.0 的 XRS 4 缓冲 / XRS Sync 需要；缺了它会在分配 94MB 时失败 0x80020023）
clang --sysroot="$S" -target x86_64-sie-ps5 -isysroot "$S" -isystem "$S/target/include" -L "$S/target/lib" -L "$S/target/user/homebrew/lib" -fno-stack-protector -fno-plt -femulated-tls -Wall -O2 -DFOUR_BUF -DMODE=2 -DAUTO -DNO_LSFG -DLPZ_VERSION=\"v2.0\" -o menoli_mihawk_m2.elf main.c weights.c -lc -lkernel_web -lSceLibcInternal -lSceNet -lSceNotification
cd ..

# ---- 2) boot3（启动钩子：4 个屏幕缓冲 + 160MB 内存池）----
cd boot3
clang --sysroot="$S" -target x86_64-sie-ps5 -isysroot "$S" -isystem "$S/target/include" -L "$S/target/lib" -L "$S/target/user/homebrew/lib" -fno-stack-protector -fno-plt -femulated-tls -Wall -O2 -DFOUR_BUF -o menoli_boot3.elf main.c -lc -lkernel_web -lSceLibcInternal -lSceNet -lSceNotification -lSceRegMgr
cd ..

# ---- 3) auto（常驻启动器，内嵌 boot3 + mihawk）----
cd auto
clang --sysroot="$S" -target x86_64-sie-ps5 -isysroot "$S" -isystem "$S/target/include" -L "$S/target/lib" -L "$S/target/user/homebrew/lib" -fno-stack-protector -fno-plt -femulated-tls -Wall -O2 -DLPZ_VERSION=\"v2.0-zh\" -DBOOT3_ELF=../boot3/menoli_boot3.elf -DMIHAWK_ELF=../mihawk/menoli_mihawk_m2.elf -o lpz_framegen_v2.0_zh.elf main.c -lc -lkernel_web -lSceLibcInternal -lSceNet -lSceNotification -lSceRegMgr
cd "$ROOT"
ls -la source/auto/lpz_framegen_v2.0_zh.elf
