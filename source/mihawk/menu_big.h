/* Copyright (C) 2026 LPZ — SPDX-License-Identifier: GPL-3.0-or-later */
/* Big menu: the full-screen menu opened from the "Full menu" row of the small one.
 * Drawn on the GPU (menu_gpu.h / menu_v13.h / vg_ovm2.comp): the injector rebuilds the draw list on
 * every change. Atlas, list and background live inside the small menu's image (hidden while the big
 * one is open); the small one is uploaded again on return.
 * UI word 5: 0 closed, 1 open (list ready), 2 closing (~200 ms).
 * "Pause game": on open the pad hook injects Options for a few reads (mh_state.pause_inj), and again
 * on close only if we paused. Rows with no setting behind them are dimmed, without arrows.
 * tune.txt keys are also stored in the config (t_<key>) because tune.txt is reset on every game start.
 * Included from menu_logic.h (uses g_set, menu_change, settings_save, ui_push). */
#pragma once
#include "menu_v13.h"

enum { B_SEC, B_CRUMB, B_ENG, B_LAT, B_ADV, B_RES, B_DYN, B_SHARP, B_OUT, B_FOV, B_MBLUR,   /* (RC9) dead rows removed: B_MODE B_UPS B_SOLID B_CAMP B_STAT B_LANG B_FGON */
       B_SMOOTH, B_PACE, B_CUT, B_FLX, B_DET, B_FLX2, B_EDGE, B_SOFT, B_SOL, B_ALAG,
       B_FPS, B_OVPOS, B_PRESET, B_PAUSE, B_SHORT, B_REPORT, B_ID, B_SHARE, B_USE, B_VER,
       B_MAP60, B_VIG, B_GFX, B_WEATHER, B_HDR, B_T_PROTA, B_T_MIX, B_T_BORDA, B_T_B2, B_T_ICON, B_T_SOMBRA2, B_T_COMBO, B_T_VEIC, B_T_RAMPA, B_T_CHUD, B_LEVE, B_LONGE, B_CAMADA, B_T_LSGH, B_SYNC, B_SHORTM, B_LOADS, B_T_LIXO, B_CARGA, B_BVH, B_LOD, B_REFL, B_RTSH, B_NIDS };   /* 60 fps map + game options */
struct brow { char kind; const char *label; uint8_t id; };
#define BS(l) {V13_SEC, l, B_SEC}
#define BR(l, i) {V13_ROW, l, i}
/* (RC17) tabs as approved (preview C2): Frame gen (Engine / Resolution / Output), Advanced (every image option, by category),
 * Patches, Interface, Share. Latency reduction is the XRS Sync row on XRS now; Scene cut fix, Light mode, Sky & world fix and
 * Backlight fix are out of the menu (their keys keep the build defaults). */
static const struct brow BG_GRAF[] = {BS("引擎"), {V13_ENGINE, "帧生成", B_ENG}, BR("XRS Sync", B_SYNC), BR("预设", B_PRESET),
  BS("分辨率"), BR("渲染分辨率", B_RES), BR("动态分辨率", B_DYN), BR("锐度", B_SHARP),   /* (RC21c) Adaptive load out of the menu */
  BS("输出"), BR("输出分辨率", B_OUT), BR("HDR", B_HDR)};
static const struct brow BG_ADVN[] = {BS("运动"), BR("帧节奏", B_PACE), BR("运动平滑", B_SMOOTH), BR("XRS 平滑", B_MBLUR), BR("XRS 平滑强度", B_T_B2),
  BS("边缘与画面"), BR("柔和边缘", B_SOFT), BR("屏幕边缘模糊", B_T_BORDA), BR("融合不确定区域", B_T_MIX),
  BS("光照与阴影"), BR("静态光照修复", B_LONGE), BR("阴影层", B_CAMADA), BR("车辆阴影", B_T_SOMBRA2),
  BS("角色与 HUD"), BR("角色保护", B_T_PROTA), BR("地图与菜单 60", B_MAP60), BR("世界图标 60", B_T_ICON), BR("过场动画 60", B_T_LIXO)};
static const struct brow BG_ADV[] = {BS("游戏内"), BR("视野 (FOV)", B_FOV), BR("暗角", B_VIG), BR("天气修复", B_WEATHER)};   /* "Patches" tab */
/* (RC21c) "Game load" tab (preview rc21b approved): game-start patches that lighten the game (boot3, shared/gfx_extra.h) */
static const struct brow BG_LOAD[] = {BS("光线追踪 · 需重启游戏后生效"), BR("精简光线追踪", B_BVH), BR("精简反射", B_REFL), BR("精简 RT 阴影", B_RTSH),
  BS("画面"), BR("精简画面", B_GFX), BR("绘制距离", B_LOD)};
static const struct brow BG_INTF[] = {BS("性能覆盖层"), BR("覆盖层", B_FPS), BR("位置", B_OVPOS), BR("XRS 加载画面", B_LOADS), BS("菜单"),
  BR("暂停游戏", B_PAUSE), BR("菜单快捷键", B_SHORT), BR("小菜单", B_SHORTM)};
static const struct brow BG_SUP[] = {BS("设置码"), BR("你的设置码", B_SHARE), BR("使用设置码", B_USE), BS("关于"), BR("你的 ID", B_ID), BR("版本", B_VER)};
/* (RC9) TEST tab (test builds only, removed in the final): every image option that only existed in tune.txt, live, with the effective state */
static int g_short_menu;   /* (RC17) "Short menu" (config menu_curto): 0 = the shortcut opens this menu, 1 = the short menu as before */
#define NBTAB 6   /* (RC18) the Test tab is gone; (RC21c) + Game load */
#define BN(a) ((int)(sizeof a / sizeof a[0]))

/* tune.txt keys: allowed values, names and the default (same as the build's embedded tune) */
struct btk { uint8_t id; const char *key; int n; float v[6]; const char *nm[6]; float def; };   /* (RC9) up to 6 values */
static const struct btk BTK[] = {
  {B_SMOOTH, "desfoque", 3, {0, 2, 4}, {"Off", "轻度", "正常"}, 0},   /* (RC13) approved XRS: desfoque 0 */   /* (RC9) default 2 (92-BLUR2); row removed from the menu, presets still set it */
  {B_SOFT, "suave", 2, {0, 3}, {"Off", "On"}, 3},   /* (RC18) Recommended */
  {B_CUT, "corte", 2, {0, 1}, {"Off", "On"}, 0},
  {B_PACE, "adianta", 2, {0, 4}, {"Off", "稳定"}, 4},   /* (RC21b) default Steady (adianta_auto 1 in the tune) */
  {B_FOV, "fov", 4, {100, 103, 106, 110}, {"100%", "103%", "106%", "110%"}, 106},
  {B_LEVE, "leve", 2, {0, 1}, {"Off", "On"}, 0},
  {B_LONGE, "longe", 2, {0, 3}, {"Off", "On"}, 3},
  {B_CAMADA, "camada", 2, {0, 1}, {"Off", "On"}, 0},
  {B_FLX, "fluxo", 2, {0, 9}, {"Off", "Lossless + Guard"}, 0},   /* (RC13) Lossless = the Lossless + Guard engine (engine switch, no dialog); never written to tune.txt (combo only by hand: tune fluxo 9) */   /* (RC13) MihawkGen removed from the menu (artifacts in motion, 8-10 ms on console); the code stays, tune fluxo 11 only */   /* (RC12) 11 = combo with MihawkGen; FSR (10) dropped */   /* (RC9) 10 = FSR flow on the whole screen + XRS on the character (applies at loading) */   /* 9 = XRS combo: Lossless on screen, XRS where it is better (combo.h). No "FSR" (fluxo 5): it crashed when set live */
  {B_FLX2, "fluxo2", 2, {0, 1}, {"Off", "On"}, 0},
  {B_SOL, "contraluz", 2, {0, 1}, {"Off", "On"}, 0},
  {B_T_PROTA, "prota", 2, {0, 1}, {"Off", "On"}, 1},   /* (RC9) TEST tab */
  {B_T_MIX, "mistura", 5, {0, 0.25f, 0.5f, 0.75f, 1}, {"Off", "25%", "50%", "75%", "100%"}, 0.75f},   /* (RC18) */   /* (RC13) approved XRS */
  {B_T_BORDA, "borda", 5, {0, 0.25f, 0.5f, 0.75f, 1}, {"Off", "25%", "50%", "75%", "100%"}, 0.75f},   /* (RC18) */   /* (RC13) approved XRS */
  {B_T_B2, "blur2", 4, {2, 4, 6, 8}, {"2", "4", "6", "8"}, 2},   /* (RC18) Recommended 2 */   /* strength while XRS Smoothing is On (blur_apply) */
  {B_T_SOMBRA2, "sombra2", 2, {0, 3}, {"Off", "On"}, 3},   /* (RC18) On = 3 (only B: the light follows the NPC car); 1 (A + B) left "effective 0" with leve2 8. leve2 bits: s2_bits */
  {B_T_ICON, "icones", 2, {0, 1}, {"Off", "On"}, 1},
  {B_T_LIXO, "lixo_marca", 2, {0, 1}, {"Off", "On"}, 1},   /* (RC18) Cutscenes at 60: the -10000 marker is no vector only in its pixels (0 = the old rule, cutscenes at 30) */
  {B_T_LSGH, "lsg_hud", 3, {0, 1, 2}, {"Off", "驾驶时", "始终"}, 1},   /* (RC10) Lossless + Guard: HUD zones from the real N+1, Guard off the HUD (vg_guard bit 4096) */
};
#define NBTK BN(BTK)
static float g_tk[NBTK]; static uint8_t g_tk_set[NBTK];   /* player's choice (config t_<key>); no choice = default */
static int g_cbm_bad, g_cbm_crash; static char g_cbm_why[120];   /* combo (combo.h, cb_menu_sync): Lossless optical flow unavailable and why */
static float g_optc[B_NIDS];   /* cost of each option (ms when on) */
static int g_bpause = 1;   /* "Pause game" (config menu_pausa) */
static int g_carga = 0;   /* (RC18) "Adaptive load" (config carga_auto, default Off): main.c carga_tick */
static int g_carreg = 1;   /* (RC18) "XRS loading screen" (config carregamento): 0 = no loading indicator (the veil is the same) */
static int g_ovpos = 1;   /* counter corner: 0 top centre, 1 top left (default), 2 top right */
static int g_bconfirm, g_bmid_ok; static float g_bmid_ms = -1;   /* counter 0 Off 1 FPS 2 Summary 3 Debug; restore box; measured mid-frame cost */
static int g_btab, g_badv, g_bfocus = 1, g_bdirty, g_paused_us;
static int g_cfg13;   /* (RC13) config already saved by RC13+: else the approved XRS defaults replace the old saved ones once */
static const char *big_eng_row(int m) { return m == 8 ? "XRS (Beta)" : m == 0 ? "Off" : m == 7 ? "MihawkGen" : "Lossless"; }   /* (RC19) the Engine row only: brand X + "RS (Beta)" in the regular font (menu_v13 draws the rest after "XRS") */
static const char *big_eng_name(int m) { return m == 0 ? "Off" : m == 8 ? "XRS" : m == 7 ? "MihawkGen" : "Lossless"; }   /* (RC14) "XRS Sync" is the row below now */
static int g_eng_pend = -1;
/* (RC14) XRS Sync row: g_mgs_on = the player's choice for MihawkGen (saved, default Off until approved); g_eng_mgs = MihawkGen is
 * running in XRS Sync timing (internally the XRS engine, modo 8, with tune "fluxo 12": syncmg.h). XRS is always in sync. */
static int g_mgs_on, g_eng_mgs;
static int g_lss_on, g_eng_lss;   /* (RC15) the same for Lossless + Guard: tune "fluxo 13" (syncmg.h, sy_build_lsl) */
static int sy_out4k(void);   /* main.c: the sync pipes are built for the 4K output only; elsewhere the engine runs standalone */
static float tune_num(const char *key, float def);
static int eng_cur(void) { return !g_set.fg ? 0 : g_set.modo == 8 && g_eng_mgs ? 7 : g_set.modo == 8 && g_eng_lss ? 6 : g_set.modo; }   /* the engine the player picked */
static int eng_shown(void) { return g_eng_pend >= 0 ? g_eng_pend : eng_cur(); }   /* (RC12) Frame gen row: engine chosen with left/right but not applied yet (8 XRS, 7 MihawkGen, 6 Lossless, 0 Off) */
static int g_pk_out;   /* preview-only value (1440p/1080p with XRS): shown grey, never applied or saved; reset on open and when the cursor leaves the row */   /* g_big, g_big_ok, g_big_ui live in menu_logic.h */
static uint64_t g_bclose_ms;

static const char *opt_eff_why(int id);   /* (RC9, main.c) NULL = the option works as saved; else the reason it does not (shown in the row) */
static int btk_find(int id) { for (int i = 0; i < NBTK; i++) if (BTK[i].id == id) return i; return -1; }
static void cfg13_migrate(void) {
  for (int t = 0; t < NBTK; t++) if (BTK[t].id != B_FOV) { g_tk[t] = BTK[t].def; g_tk_set[t] = 0; }   /* (RC18) every option back to Recommended (FOV kept) */
  g_map60 = 1;   /* (RC18) every "at 60" option On */
}
static float btk_val(int i) { if (BTK[i].id == B_FLX) return g_set.fg && g_set.modo == 6 ? 9.0f : 0.0f;   /* (RC13) shows the engine */
  return g_tk_set[i] ? g_tk[i] : BTK[i].def; }
static int btk_idx(int i) { float x = btk_val(i); int b = 0; for (int k = 0; k < BTK[i].n; k++) if (fabsf(BTK[i].v[k] - x) < fabsf(BTK[i].v[b] - x)) b = k; return b; }
/* Writes "key value" to /data/lpz/tune.txt: the first line of the key becomes the new value and every other line of the same key
 * is dropped (RC13: a duplicated "fluxo" left the combo on with the menu at Off); appended only if the key is missing. */
static int g_tune_wr;   /* (RC24) file changed here: the injector's cached copy is read again */
static void tune_put(const char *key, float x) {
  g_tune_wr++;
  static char buf[8192], out[8400]; FILE *t = fopen("/data/lpz/tune.txt", "r"); size_t n = 0;
  if (t) { n = fread(buf, 1, sizeof buf - 1, t); fclose(t); } buf[n] = 0;
  size_t o = 0, kl = strlen(key); int done = 0; char *l = buf;
  while (*l) { char *e = strchr(l, '\n'); size_t ll = e ? (size_t)(e - l) + 1 : strlen(l);
    if (!strncmp(l, key, kl) && (l[kl] == ' ' || l[kl] == '\t')) { if (!done) o += snprintf(out + o, sizeof out - o, "%s %g\n", key, x); done = 1; }   /* later copies: dropped */
    else if (o + ll < sizeof out) { memcpy(out + o, l, ll); o += ll; }
    l += ll; }
  if (!done) o += snprintf(out + o, sizeof out - o, "%s %g\n", key, x);
  t = fopen("/data/lpz/tune.txt", "w"); if (t) { fwrite(out, 1, o, t); fclose(t); }
}
static void s2_bits(void);
static void btk_apply_all(void) { for (int i = 0; i < NBTK; i++) if (BTK[i].id != B_FLX) tune_put(BTK[i].key, btk_val(i)); blur_apply(); s2_bits(); }   /* (RC13) fluxo: only by hand */   /* written after the embedded tune at start, defaults included, so menu and engine always agree */
/* (RC21b) game-start patch keys (boot3, shared/gfx_extra.h): the menu does not edit them yet, but settings_save rewrites the
 * whole config, so they are kept as they were (before RC21b a menu save erased them). */
static const char *const GFX_KEEP[] = {"gfx_softshadow", "no_dark_edges", "pro"};   /* (RC21c) gfx_bvh and lod_scale, (RC21f) gfx_refl and gfx_rtsh: menu rows */
#define NGFXK ((int)(sizeof GFX_KEEP / sizeof GFX_KEEP[0]))
static int g_gfxk[NGFXK], g_gfxk_set[NGFXK];
static void big_cfg_line(const char *l) {
  for (int i = 0; i < NGFXK; i++) { int x; if (cfg_int(l, GFX_KEEP[i], &x)) { g_gfxk[i] = x; g_gfxk_set[i] = 1; } }
  { int v; if (cfg_int(l, "gfx_bvh", &v)) { g_bvh = v != 0; g_bvh_seen = 1; } if (cfg_int(l, "cfg_rc21f", &v)) g_cfg21 = v; if (cfg_int(l, "gfx_refl", &v)) { g_refl = v != 0; g_refl_seen = 1; } if (cfg_int(l, "gfx_rtsh", &v)) { g_rtsh = v != 0; g_rtsh_seen = 1; }   /* (RC21c) no key = On (boot3 default 1) */
  if (cfg_int(l, "lod_scale", &v)) { g_lod = v >= 100 || v <= 0 ? 100 : v >= 85 ? 90 : v >= 75 ? 80 : 70; g_lod_seen = 1; } }
  int v; if (cfg_int(l, "menu_pausa", &v)) g_bpause = v != 0;
  if (cfg_int(l, "cfg_rc13", &v)) g_cfg13 = v;
  if (cfg_int(l, "cfg_rc18", &v)) g_cfg18 = v;   /* (RC18) */
  if (cfg_int(l, "mg_sync", &v)) g_mgs_on = v != 0;   /* (RC14) */
  if (cfg_int(l, "eng_mgs", &v)) g_eng_mgs = v != 0;
  if (cfg_int(l, "lg_sync", &v)) g_lss_on = v != 0;   /* (RC15) */
  if (cfg_int(l, "eng_lss", &v)) g_eng_lss = v != 0;
  if (cfg_int(l, "mapa60", &v)) g_map60 = v != 0;
  if (cfg_int(l, "menu_curto", &v)) g_short_menu = v != 0;   /* (RC17) */
  if (cfg_int(l, "carregamento", &v)) g_carreg = v != 0;   /* (RC18) */
  /* (RC21c) carga_auto is ignored: Adaptive load is out of the menu, always 0 (main.c carga_tick never runs) */
  if (cfg_int(l, "contador_modo", &v)) { g_ovmode = v < 0 ? 0 : v > 3 ? 3 : v; g_ovmode_seen = 1; }
  if (cfg_int(l, "contador_canto", &v)) g_ovpos = v < 0 || v > 2 ? 1 : v;   /* 0 top centre, 1 left (default), 2 right */
  for (int i = 0; i < NBTK; i++) { char k[32]; snprintf(k, sizeof k, "custo_%s", BTK[i].key); if (cfg_int(l, k, &v) && v > 0 && v < 8000) g_optc[BTK[i].id] = v / 1000.0f; }
  if (!strncmp(l, "t_", 2)) for (int i = 0; i < NBTK; i++) { size_t kl = strlen(BTK[i].key);
    if (!strncmp(l + 2, BTK[i].key, kl) && l[2 + kl] == '=') { g_tk[i] = (float)atof(l + 3 + kl); if (BTK[i].id == B_LONGE && g_tk[i] > 0) g_tk[i] = 3;
      if (BTK[i].id == B_FLX || BTK[i].id == B_CUT || BTK[i].id == B_LEVE || BTK[i].id == B_FLX2 || BTK[i].id == B_SOL) g_tk[i] = BTK[i].def;   /* (RC17) rows out of the menu: back to the default, no hidden state */   /* (RC13) not a saved choice any more (the engine is) */   /* (RC13) a saved MihawkGen (11) comes back as Off */   /* (RC12) a saved FSR (10) comes back as Off */   /* an old saved "FSR" (fluxo 5) comes back as Off */
      g_tk_set[i] = g_tk[i] != BTK[i].def; } }
}
static void big_cfg_save(FILE *c) {
  fprintf(c, "cfg_rc13=1\ncfg_rc18=1\nmg_sync=%d\neng_mgs=%d\nlg_sync=%d\neng_lss=%d\n", g_mgs_on, g_eng_mgs && g_set.modo == 8, g_lss_on, g_eng_lss && g_set.modo == 8);   /* (RC14) */
  fprintf(c, "gfx_bvh=%d\ngfx_refl=%d\ngfx_rtsh=%d\nlod_scale=%d\ncfg_rc21f=1\n", g_bvh, g_refl, g_rtsh, g_lod);   /* (RC21c) */
  fprintf(c, "menu_pausa=%d\ncontador_modo=%d\ncontador_canto=%d\nmapa60=%d\nmenu_curto=%d\ncarregamento=%d\ncarga_auto=%d\n", g_bpause, g_ovmode, g_ovpos, g_map60, g_short_menu, g_carreg, g_carga);
  for (int i = 0; i < NBTK; i++) if (g_optc[BTK[i].id] > 0) fprintf(c, "custo_%s=%d\n", BTK[i].key, (int)(g_optc[BTK[i].id] * 1000 + .5f));   /* learned cost (us) */
  for (int i = 0; i < NBTK; i++) if (g_tk_set[i]) fprintf(c, "t_%s=%g\n", BTK[i].key, g_tk[i]);
  { FILE *o = fopen(CFG_PATH, "r"); char l2[128]; if (o) { while (fgets(l2, sizeof l2, o)) for (int i = 0; i < NGFXK; i++) { int x; if (cfg_int(l2, GFX_KEEP[i], &x)) { g_gfxk[i] = x; g_gfxk_set[i] = 1; } } fclose(o); } }   /* edited by hand while the game runs: keep the newest */
  for (int i = 0; i < NGFXK; i++) if (g_gfxk_set[i]) fprintf(c, "%s=%d\n", GFX_KEEP[i], g_gfxk[i]);   /* (RC21b) */
}

/* XRS presets over the tune keys (FOV excluded) and the motion blur.
 * Recommended (default, the build's tune): (RC21c) XRS Smoothing (motion blur) Off in every preset, no motion smoothing.
 * Smooth: the earlier look, motion smoothing 4 + soft edges 3, motion blur off (blur2 replaces the smoothing).
 * Custom: picked from the list (opens Advanced) or any other mix. */
#define NPRE 3   /* (RC18) Recommended (the build defaults, approved on the console 14/12), Performance, Quality */
static const char *PRESET_NM[NPRE] = {"推荐", "性能", "画质"};
static int g_bcust;   /* Custom picked in the preset row: stays Custom until a preset is picked or Reset */
static const int PRE_BLUR[NPRE] = {0, 0, 0},   /* (RC21c) XRS Smoothing Off in every preset */ PRE_RES[NPRE] = {1, 0, 2}, PRE_DYN[NPRE] = {0, 0, 0}, PRE_LOD[NPRE] = {70, 70, 100};   /* (RC21f) Draw distance */   /* (RC21e) dynamic Off in every preset */   /* XRS Smoothing; res index: 55/50/60% ((RC21e) Performance 50%); dynamic */
static int preset_blur(int pr) { return PRE_BLUR[pr]; }
static float preset_val(int pr, int i) {
  int id = BTK[i].id;
  if (pr == 1) switch (id) { case B_T_SOMBRA2: return 0; case B_SOFT: return 0; case B_T_MIX: return 0.5f; case B_T_BORDA: return 0.5f; case B_CAMADA: return 0; }
  if (pr == 2) switch (id) { case B_T_SOMBRA2: return 3; case B_T_B2: return 4; case B_SOFT: return 3; case B_T_MIX: return 1; case B_T_BORDA: return 1; case B_CAMADA: return 0; }   /* (RC18) camada 0: Car shadows (B) stays on */
  return BTK[i].def;
}
static int preset_cur(void) {   /* 0..2 = exact preset; -1 = Custom */
  if (g_bcust || g_set.sharp != 4) return -1;
  for (int pr = 0; pr < NPRE; pr++) { int ok = g_bvh == (pr != 2) && g_refl == (pr != 2) && g_rtsh == (pr != 2) && g_set.blur == preset_blur(pr) && g_set.res == PRE_RES[pr] && g_res_dyn == PRE_DYN[pr] && g_lod == PRE_LOD[pr] && g_map60 && !g_carga;   /* (RC18) Maps & menus at 60 Off = Custom */
    for (int i = 0; i < NBTK && ok; i++) { if (BTK[i].id == B_FOV || BTK[i].id == B_FLX) continue; if (btk_val(i) != preset_val(pr, i)) ok = 0; }
    if (ok) return pr; }
  return -1;
}
/* (RC18) Car shadows On (sombra2 > 0) needs the kernels "2" of B in the mid list: leve2 bits 4 (lap2 + lwa2 + lwb2) and 16 (cam2),
 * plus 8 (vg_ext, the approved 32x32 dispatch). leve2 1 (= everything) already has them. Live: the mid list is rebuilt by the host. */
static float tune_file_num(const char *key, float def) {   /* the value in /data/lpz/tune.txt (the launcher has no tune_num) */
  FILE *t = fopen("/data/lpz/tune.txt", "r"); char l[96]; size_t kl = strlen(key); float v = def; if (!t) return def;
  while (fgets(l, sizeof l, t)) if (!strncmp(l, key, kl) && (l[kl] == ' ' || l[kl] == '\t')) { v = (float)atof(l + kl + 1); break; }
  fclose(t); return v; }
static void s2_bits(void) { int t = btk_find(B_T_SOMBRA2); if (t < 0 || btk_val(t) < 0.5f) return;
  float lv = tune_file_num("leve2", 1.0f); if (lv > 0.5f && lv < 1.5f) return; int m = lv < 0.5f ? 0 : (int)lv; if ((m & 28) != 28) tune_put("leve2", (float)(m | 28)); }
static void blur_apply(void) { int t = btk_find(B_T_B2); tune_put("blur2", g_set.blur ? (t >= 0 ? btk_val(t) : 4) : 0);   /* (RC9) strength from the TEST row */ tune_put("blur2m", 7); }   /* live: the injector writes EXT 96/97 only */
static void big_preset_set(int pr) {
  for (int i = 0; i < NBTK; i++) { if (BTK[i].id == B_FOV || BTK[i].id == B_FLX) continue; float x = preset_val(pr, i);   /* (RC9) a preset never changes the optical flow choice */
    g_tk[i] = x; g_tk_set[i] = x != BTK[i].def; tune_put(BTK[i].key, x); }
  g_lod = PRE_LOD[pr]; g_bvh = g_refl = g_rtsh = pr != 2;   /* (RC21c) Lighter ray tracing: On in Recommended/Performance, Off in Quality */
  g_set.sharp = 4; g_map60 = 1; g_carga = 0; g_set.blur = preset_blur(pr); g_set.res = PRE_RES[pr]; g_res_dyn = PRE_DYN[pr]; blur_apply(); s2_bits(); g_bcust = 0;   /* (RC18) resolution: after loading */
}
/* (RC21f) once, with a config from before: on one of the old presets (same options; Performance was 60%, Recommended/Performance had
 * Dynamic resolution On until RC21d, Draw distance was not part of a preset) -> the new values of that preset. Anything else = Custom:
 * nothing changes (a missing key = what the game had: reflections and RT shadows Off, 100%). gfx_refl/gfx_rtsh already written are kept. */
static void cfg21_migrate(void) {
  static const int R0[NPRE] = {1, 2, 2}, D0[NPRE] = {1, 1, 0}; int hit = -1;
  for (int pr = 0; pr < NPRE && hit < 0; pr++) { int ok = !g_bcust && g_set.sharp == 4 && (g_bvh == (pr != 2) || !g_bvh_seen) && g_set.blur == preset_blur(pr) && (g_set.res == R0[pr] || g_set.res == PRE_RES[pr]) && (g_res_dyn == D0[pr] || g_res_dyn == PRE_DYN[pr]) && g_map60 && !g_carga;
    for (int i = 0; i < NBTK && ok; i++) { if (BTK[i].id == B_FOV || BTK[i].id == B_FLX) continue; if (btk_val(i) != preset_val(pr, i)) ok = 0; }
    if (ok) hit = pr; }
  int rf = g_refl, rs = g_rtsh;
  if (hit >= 0) big_preset_set(hit); else { if (!g_lod_seen) g_lod = 100; g_refl = g_rtsh = 0; }
  if (g_refl_seen) g_refl = rf; if (g_rtsh_seen) g_rtsh = rs;
  g_cfg21 = 1; g_mig21 = 1; }
static int preset_step(int d) {   /* (RC18) list order Recommended, Performance, Quality, Custom; returns 0..2 or -1 (Custom) */
  static const int ORD[4] = {0, 1, 2, -1}; int c = preset_cur(), at = 0;
  for (int i = 0; i < 4; i++) if (ORD[i] == c) at = i;
  return ORD[(at + 4 + (d < 0 ? -1 : 1)) % 4];
}
static int preset_next(void) { return preset_step(1); }
static const char *big_preset_name(void) { int c = preset_cur(); return c < 0 ? "自定义" : PRESET_NM[c]; }
/* Cost of each option in the generated frame (ms when on, 4K). Seeded with console measurements; the
 * injector re-learns it live when an option is changed with the menu open (game paused, static scene). */
static float big_cost(int id, float x) {   /* cost of the option at value x */
  int t = btk_find(id); if (t < 0 || x == 0) return 0;
  float mx = BTK[t].v[BTK[t].n - 1]; return mx > 0 && id == B_SMOOTH ? g_optc[id] * x / mx : g_optc[id];
}
static float big_proj(int id) {   /* total cost if the focused option moves to its next value (<0 = cost does not change) */
  if (g_bmid_ok == 0) return -1;
  if (id == B_PRESET) { int pn = preset_next(); float d = 0; if (pn < 0) return -1;
    for (int i = 0; i < NBTK; i++) { if (BTK[i].id == B_FOV) continue; float now = btk_val(i), nx = preset_val(pn, i);
      d += big_cost(BTK[i].id, nx) - big_cost(BTK[i].id, now); }
    return d != 0 ? fmaxf(g_bmid_ms + d, 0.1f) : -1; }
  int t = btk_find(id); if (t < 0) return -1;
  float now = btk_val(t); int k = 0; for (int j = 0; j < BTK[t].n; j++) if (BTK[t].v[j] == now) k = j;
  float d = big_cost(id, BTK[t].v[(k + 1) % BTK[t].n]) - big_cost(id, now);
  return d != 0 ? fmaxf(g_bmid_ms + d, 0.1f) : -1;
}
/* Immediate bar: on a change the number moves by the estimated cost; the injector waits 1.5 s for the
 * measurement to settle, measures for 2 s, updates that option's cost and shows the measured value again. */
static float g_bmid_raw = -1, g_bl_base, g_bl_frac, g_bl_sum; static int g_bl_id = -1, g_bl_n, g_bl_new; static uint64_t g_bl_t;
static float big_frac(int id, float x) { int t = btk_find(id); if (t < 0 || x == 0) return 0; float mx = BTK[t].v[BTK[t].n - 1]; return id == B_SMOOTH && mx > 0 ? x / mx : 1; }
static void big_learn_sample(float mm, uint64_t now) {   /* one sample per second of the mid-frame cost (ms) */
  if (mm <= 0 || mm >= 30) return;
  g_bmid_raw = g_bmid_raw < 0 ? mm : g_bmid_raw * 0.6f + mm * 0.4f;
  if (g_bl_new) { g_bl_new = 0; g_bl_t = now; g_bl_sum = 0; g_bl_n = 0; }
  if (g_bl_id >= 0) {
    uint64_t dt = now - g_bl_t;
    if (dt >= 1500 && dt < 3600) { g_bl_sum += mm; g_bl_n++; }
    if (dt < 3600) return;   /* still showing the estimate */
    if (g_bl_n >= 2 && g_bl_frac != 0 && g_big) { float est = (g_bl_sum / g_bl_n - g_bl_base) / g_bl_frac;
      if (est > 0.03f && est < 8) g_optc[g_bl_id] = g_optc[g_bl_id] > 0 ? g_optc[g_bl_id] * 0.5f + est * 0.5f : est; }
    g_bl_id = -1; g_bmid_raw = g_bl_n ? g_bl_sum / g_bl_n : mm;
  }
  g_bmid_ms = g_bmid_raw; g_bmid_ok = 1;
}
static int big_chg(int id) {   /* cyan dot: changed from the default */
  int t = btk_find(id); if (t >= 0) return btk_val(t) != BTK[t].def;
  if (id == B_SHARP) return g_set.sharp != 4;
  if (id == B_BVH) return !g_bvh;
  if (id == B_REFL) return !g_refl;
  if (id == B_RTSH) return !g_rtsh;
  if (id == B_LOD) return g_lod != 70;
  if (id == B_MBLUR) return g_set.modo == 8 && g_set.blur;   /* (RC21c) default Off */
  return 0;
}
static void big_eng_apply(int m);
/* (RC18) Settings code "LPZ-XXXX-XXXXX" ((RC21c) 9 letters: 8 data + check; + Lighter ray tracing and Draw distance): every option (Interface left out) as a mixed-radix number in base-32
 * letters (40 bits; 25 fields = 44 040 192 000 values, room 25x) + 1 check letter. Alphabet without 0/O/1/I. The same code gives the same
 * options on any console. Applying goes the presets' way (tune_put, blur_apply, s2_bits); the engine only through the switch box.
 * Fields: engine (XRS, Lossless, MihawkGen, Off), XRS Sync, resolution, dynamic, sharpness | Frame pacing, Motion smoothing,
 * XRS Smoothing + strength, Soft edges, Screen-edge blur, Blend unsure areas, Static-light fix, Shadow layer, Car shadows, Player
 * protection, Maps & menus at 60, World icons at 60, Cutscenes at 60 | FOV, vignette, graphics, weather | (RC21c) Lighter ray tracing, Draw distance (Adaptive load removed). The 5-letter codes (before 2.0) are refused. */
static const char CODE_AB[33] = "23456789ABCDEFGHJKLMNPQRSTUVWXYZ";
#define CODE_NL 9    /* (RC21c) 8 data letters (40 bits) + 1 check: 25 fields = 44 040 192 000 values, room 25x */
#define CODE_NF 25
/* (RC21f) Lighter reflections and Lighter RT shadows travel above the 25 fields (2 bits: room 6x), so the codes made before
 * stay valid and mean what they meant: both Off. */
static uint64_t code_span(void);
static int g_ced, g_cpos, g_cmask; static uint8_t g_cbuf[CODE_NL];   /* g_cmask: letters changed while typing */   /* editing "Use a code": letters (alphabet indices) and the letter under the cursor */
static const int CODE_RX[CODE_NF] = {4, 2, NRES, 2, NSHARP, 2, 3, 2, 4, 2, 5, 5, 2, 2, 2, 2, 2, 2, 4, 2, 2, 2, 2, 2, 4};
static const uint8_t CODE_ID[CODE_NF] = {B_ENG, B_SYNC, B_RES, B_DYN, B_SHARP, B_PACE, B_SMOOTH, B_MBLUR, B_T_B2, B_SOFT, B_T_BORDA, B_T_MIX,
  B_LONGE, B_CAMADA, B_T_SOMBRA2, B_T_PROTA, B_MAP60, B_T_ICON, B_FOV, B_VIG, B_GFX, B_WEATHER, B_T_LIXO, B_BVH, B_LOD};   /* (RC21c) + Game load: Lighter ray tracing, Draw distance; Adaptive load out */
static uint64_t code_span(void) { uint64_t n = 1; for (int i = 0; i < CODE_NF; i++) n *= (uint64_t)CODE_RX[i]; return n; }
static const int CODE_ENG[4] = {8, 6, 7, 0};   /* XRS, Lossless, MihawkGen, Off */
static uint32_t code_chk(uint64_t v) { v ^= v >> 17; v *= 0x9E3779B97F4A7C15ULL; v ^= v >> 29; return (uint32_t)((v ^ (v >> 40) ^ 0x15u) % 32u); }
static uint32_t code_chk_old(uint32_t v) { return ((v ^ (v >> 5) ^ (v >> 10) ^ (v >> 15) ^ 0x15u) * 11u + (v % 29u)) % 32u; }   /* the 5-letter code */
static int code_sync_of(int e) { return e == 7 ? g_mgs_on : e == 6 ? g_lss_on : g_set.fila != 3; }   /* XRS (and Off): latency reduction (fila 2) */
static void code_fields(int *f) {
  int e = eng_shown(); f[0] = 0; for (int i = 0; i < 4; i++) if (CODE_ENG[i] == e) f[0] = i;
  f[1] = code_sync_of(e) != 0; f[2] = g_set.res % NRES; f[3] = g_res_dyn != 0; f[4] = g_set.sharp % NSHARP; f[7] = g_set.blur != 0;
  f[16] = g_map60 != 0; f[19] = g_no_vig != 0; f[20] = g_set.gfx != 0; f[21] = g_weather != 0; f[23] = g_bvh != 0; f[24] = g_lod >= 100 ? 0 : g_lod >= 90 ? 1 : g_lod >= 80 ? 2 : 3;
  for (int i = 0; i < CODE_NF; i++) { int t = btk_find(CODE_ID[i]); if (t >= 0) f[i] = btk_idx(t); }
}
static void code_now(uint8_t *o) {   /* current options -> 8 letters */
  int f[CODE_NF]; code_fields(f);
  uint64_t v = 0; for (int i = 0; i < CODE_NF; i++) v = v * (uint64_t)CODE_RX[i] + (uint64_t)f[i];
  v += code_span() * (uint64_t)((g_refl != 0) | (g_rtsh != 0) << 1);
  for (int i = CODE_NL - 2; i >= 0; i--) { o[i] = (uint8_t)(v & 31u); v >>= 5; }
  uint64_t w = 0; for (int i = 0; i < CODE_NL - 1; i++) w = w << 5 | o[i]; o[CODE_NL - 1] = (uint8_t)code_chk(w);
}
static const char *code_str(const uint8_t *c, int cur) {   /* "LPZ-7KQ2-M4XA"; cur >= 0: letter under the cursor in [] */
  static char b[2][32]; static int k; char *o = b[k ^= 1]; int n = snprintf(o, 32, "LPZ-");
  for (int i = 0; i < CODE_NL; i++) { if (i == 4) o[n++] = '-'; if (i == cur) o[n++] = '['; o[n++] = CODE_AB[c[i] & 31]; if (i == cur) o[n++] = ']'; }
  o[n] = 0; return o;
}
static int code_old(const uint8_t *c) {   /* the first 5 letters are a valid code from before 2.0 */
  static const int RX[13] = {3, 2, 2, 2, 4, NSHARP, 2, 2, 2, 2, 2, 5, 4};
  uint32_t v = 0; for (int i = 0; i < 4; i++) v = v << 5 | (c[i] & 31u);
  if ((c[4] & 31u) != code_chk_old(v)) return 0;
  for (int i = 12; i >= 0; i--) v /= (uint32_t)RX[i];
  return v == 0;
}
static int code_apply(const uint8_t *c);
static int code_try(const uint8_t *c, int mask) {   /* "Use a code": an old 5-letter code typed over the first 5 letters (the last 3 untouched) is refused even
   * when the 8 letters happen to pass the new check */
  if ((mask & 0x1f) && !(mask & 0x1e0) && code_old(c)) { snprintf(g_msg, sizeof g_msg, "  旧版代码（2.0 之前）。请生成新的。"); return 0; }
  return code_apply(c); }
static int code_apply(const uint8_t *c) {   /* 8 letters -> options; 0 = invalid (g_msg says why) */
  uint64_t v = 0; for (int i = 0; i < CODE_NL - 1; i++) v = v << 5 | (c[i] & 31u);
  int f[CODE_NF], ok = (c[CODE_NL - 1] & 31u) == code_chk(v);
  if (ok) { for (int i = CODE_NF - 1; i >= 0; i--) { f[i] = (int)(v % (uint64_t)CODE_RX[i]); v /= (uint64_t)CODE_RX[i]; } ok = v < 4; }   /* what is left = reflections, RT shadows */
  if (!ok) { snprintf(g_msg, sizeof g_msg, code_old(c) ? "  旧版代码（2.0 之前）。请生成新的。" : "  代码无效，请检查字母。"); return 0; }
  /* the presets' way: every key from the build default (hidden ones included), then the code's fields */
  for (int t = 0; t < NBTK; t++) if (BTK[t].id != B_FLX) { g_tk[t] = BTK[t].def; g_tk_set[t] = 0; }
  for (int i = 0; i < CODE_NF; i++) { int t = btk_find(CODE_ID[i]); if (t < 0) continue;
    g_tk[t] = BTK[t].v[f[i] < BTK[t].n ? f[i] : 0]; g_tk_set[t] = g_tk[t] != BTK[t].def; }
  for (int t = 0; t < NBTK; t++) if (BTK[t].id != B_FLX) tune_put(BTK[t].key, btk_val(t));
  g_set.res = f[2]; g_res_dyn = f[3]; g_set.sharp = f[4]; g_set.blur = f[7]; g_map60 = f[16]; g_no_vig = f[19]; g_set.gfx = f[20]; g_weather = f[21]; g_carga = 0; g_bvh = f[23]; g_refl = (int)(v & 1); g_rtsh = (int)(v >> 1 & 1); { static const int LV[4] = {100, 90, 80, 70}; g_lod = LV[f[24] & 3]; }
  blur_apply(); s2_bits(); g_bcust = 0;
  /* engine and XRS Sync: the engine only through the switch box (pending, asked when the menu closes), as on the Frame gen row */
  int e = CODE_ENG[f[0]], cur = eng_cur(), sy = f[1], note = 0;
  if (e == 6 && !lossless_ready()) { e = cur; note = 1; }
  if (e == 7) g_mgs_on = sy; else if (e == 6) g_lss_on = sy; else g_set.fila = sy ? 2 : 3;
  if (e != cur) g_eng_pend = e;
  else { g_eng_pend = -1; if ((e == 7 || e == 6) && sy_out4k() && ((e == 7 ? g_eng_mgs : g_eng_lss) != sy)) big_eng_apply(e); }   /* same engine, its XRS Sync changed: as the row does */
  int rs = g_set.res != g_res_boot || g_no_vig != g_vig_boot || g_set.gfx != g_gfx_boot || g_weather != g_weather_boot || g_bvh != g_bvh_boot || g_refl != g_refl_boot || g_rtsh != g_rtsh_boot || g_lod != g_lod_boot;
  snprintf(g_msg, sizeof g_msg, note ? "  代码已应用。无 Lossless 包：引擎保持不变。" : e != cur ? "  代码已应用。关闭菜单时会切换引擎。"
           : rs ? "  代码已应用。部分选项需重启游戏。" : "  代码已应用。");
  return 1;
}
static const struct brow *big_rows(int *n) {
  if (g_btab == 0) { *n = BN(BG_GRAF); return BG_GRAF; }
  if (g_btab == 1) { *n = BN(BG_ADVN); return BG_ADVN; }
  if (g_btab == 2) { *n = BN(BG_ADV); return BG_ADV; }
  if (g_btab == 3) { *n = BN(BG_LOAD); return BG_LOAD; }
  if (g_btab == 4) { *n = BN(BG_INTF); return BG_INTF; }
  *n = BN(BG_SUP); return BG_SUP;
}
/* (RC6) options that only work at 4K output: at native 1080p/1440p grey and skipped (the host also ignores their tune keys) */
static int xrs_4k_only(void) { return g_set.modo == 8; }   /* (RC9) XRS picked: output fixed at 4K */
static int nat4k(int id) { return g_native && (id == B_CUT || id == B_FLX || id == B_FLX2 || id == B_SOL || id == B_MAP60); }
static int big_selectable(const struct brow *r) { return r->kind != V13_SEC && r->kind != V13_CRUMB && !nat4k(r->id) && !(r->id == B_OUT && xrs_4k_only()); }
/* Value of each row (static storage: valid until the next build of the list); dim = no setting or cannot change now. */
static void big_value(int id, const char **val, const char **extra, int *dim) {
  static char b[8][32]; static int k; char *s = b[k++ & 7]; *extra = 0; *dim = 0; int t = btk_find(id);
  if (nat4k(id)) { *val = "Off"; *extra = "仅 4K"; *dim = 1; return; }
  if (t >= 0) { *val = BTK[t].nm[btk_idx(t)]; if (id == B_FOV) *extra = btk_val(t) > 100 ? "更宽" : 0;
    if (id == B_FLX && !lossless_ready()) *extra = "无 Lossless 包";   /* (RC13) */
    if (id == B_SMOOTH && g_set.modo == 8 && g_set.blur) { *dim = 1; *extra = "XRS 平滑已开"; }   /* blur2 replaces it (mbl2: no double blur) */
    { const char *ew = opt_eff_why(id); if (ew) { if (id != B_T_PROTA && strncmp(ew, "applies", 7)) *val = "Off"; *extra = ew; } }   /* (RC9) effective state, never a silent reset */
    return; }
  switch (id) {
  case B_HDR: *val = g_hdr_now ? "On" : "Off"; *dim = 1; break;
  case B_SYNC: { int e = eng_shown();   /* (RC14) */
    if (e == 8) *val = g_set.fila == 3 ? "Off" : "On";   /* (RC17) on XRS it is the old Latency reduction (fila 2 / 3) */
    else if (e == 7 || e == 6) { *val = (e == 7 ? g_mgs_on : g_lss_on) ? "On" : "Off"; *extra = !sy_out4k() ? "仅 4K 输出" : g_eng_pend >= 0 ? "随引擎切换" : "需重启"; if (!sy_out4k()) *dim = 1; }
    else { *val = "Off"; *dim = 1; } } break;
  case B_LAT: *val = g_set.fila == 3 ? "Off" : "On"; break;
  case B_ADV: *val = 0; *extra = "运动 · 车辆 · 角色"; break;
  case B_RES: snprintf(s, 32, "%dp", 2160 * RES_VAL[g_set.res] / 100); *val = s;
    { char *e = b[k++ & 7]; snprintf(e, 32, "%d%%%s%s", RES_VAL[g_set.res], RES_VAL[g_set.res] >= 67 ? " 偏高" : "", g_set.res != g_res_boot ? "（需重启）" : ""); *extra = e; } break;
  case B_DYN: *val = g_res_dyn ? "On" : "Off"; if (g_res_dyn && RES_VAL[g_res_boot] > 50) { int n = snprintf(s, 32, "%d%%", RES_VAL[g_res_boot]); for (int q = 60; q >= 50; q -= 5) if (q < RES_VAL[g_res_boot] && n < 26) n += snprintf(s + n, 32 - n, "/%d%%", q); *extra = s; } break;   /* (RC9) real: your resolution <-> 50% when the game is late */
  case B_SHARP: if (g_set.sharp) { snprintf(s, 32, "%d", g_set.sharp); *val = s; } else *val = "Off"; break;
  case B_OUT:   /* (RC9) XRS runs only with a 4K output (the PS5 scales it down for a 1080p/1440p TV): 1080p/1440p greyed */
    if (xrs_4k_only()) { *val = "4K"; *extra = "仅 4K（XRS）"; *dim = 1; break; }
    *val = g_saida == -1 ? "Auto" : g_saida == 1080 ? "1080p" : g_saida == 1440 ? "1440p" : "4K"; *extra = g_saida != g_saida_boot ? "需重启" : 0; break;
  case B_MBLUR: { const char *w = blur_off_why(); if (w) { *val = "Off"; *extra = w; *dim = 1; } else { *val = g_set.blur ? "On" : "Off"; const char *ew = opt_eff_why(B_MBLUR); if (ew) { *val = "Off"; *extra = ew; } } } break;
  case B_FPS: { static const char *OM[4] = {"Off", "FPS", "摘要", "调试"}; *val = OM[g_ovmode & 3]; *extra = g_ovmode == 1 ? "FPS · CPU · GPU" : 0; } break;
  case B_OVPOS: { static const char *PN[3] = {"顶部居中", "左上", "右上"}; *val = PN[g_ovpos % 3]; if (g_ovmode == 0) *dim = 1; } break;
  case B_MAP60: *val = g_map60 ? "On" : "Off"; break;
  case B_VIG: *val = g_no_vig ? "Off" : "On"; *extra = g_no_vig != g_vig_boot ? "需重启" : 0; break;
  case B_GFX: *val = g_set.gfx ? "Off" : "On"; *extra = g_set.gfx != g_gfx_boot ? "需重启" : 0; break;
  case B_BVH: *val = g_bvh ? "On" : "Off"; *extra = g_bvh != g_bvh_boot ? "需重启" : 0; break;
  case B_REFL: *val = g_refl ? "On" : "Off"; *extra = g_refl != g_refl_boot ? "需重启" : 0; break;
  case B_RTSH: *val = g_rtsh ? "On" : "Off"; *extra = g_rtsh != g_rtsh_boot ? "需重启" : 0; break;
  case B_LOD: snprintf(s, 32, "%d%%", g_lod); *val = s; *extra = g_lod != g_lod_boot ? "需重启" : 0; break;
  case B_WEATHER: *val = g_weather ? "On" : "Off"; *extra = g_weather != g_weather_boot ? "需重启" : 0; break;
  case B_PRESET: *val = g_set.modo == 8 ? big_preset_name() : HDR_LIM ? "推荐 (HDR)" : PRESETS[g_set.preset].name; break;
  case B_PAUSE: *val = g_bpause ? "On" : "Off"; break;
  case B_SHORTM: *val = g_short_menu ? "On" : "Off"; break;
  case B_LOADS: *val = g_carreg ? "On" : "Off"; break;
  case B_CARGA: *val = g_carga ? "On" : "Off"; break;
  case B_SHORT: *val = combo_pretty(g_set.c_menu); break;
  case B_REPORT: *val = ">"; break;
  case B_ID: *val = "i"; *extra = g_player_id; break;
  case B_SHARE: { uint8_t c[CODE_NL]; code_now(c); *val = "i"; *extra = code_str(c, -1); } break;
  case B_USE: if (g_ced) *val = code_str(g_cbuf, g_cpos); else *val = ">"; break;
  case B_VER: *val = "i";
#ifdef LPZ_TEST_CODE
    *extra = "TEST " LPZ_TEST_CODE;
#else
    *extra = LPZ_VERSION;
#endif
    break;
  default: *val = 0; break;
  }
}
/* Right panel: title + up to 4 lines. */
static void big_help(int id, const char **t, const char **l) {
  for (int i = 0; i < 4; i++) l[i] = 0;
  switch (id) {
  case B_ENG: *t = "帧生成";
    if (!g_set.fg) { l[0] = "关闭：游戏以 30 FPS 运行。"; l[1] = "选一个引擎即可开启。"; break; }
    if (eng_cur() == 8) { l[0] = "XRS：自研引擎（测试版）。"; l[1] = "最佳画质，不增加延迟。"; l[2] = "部分场景仍可能"; l[3] = "出现小瑕疵。"; break; }   /* (RC19) approved text (XRS (Beta)) */
    else if (eng_cur() == 7) { l[0] = "MihawkGen：内置，"; l[1] = "所有主机可用。"; l[2] = g_eng_mgs ? "正以 XRS Sync 时序运行。" : 0; }
    else { l[0] = "Lossless：使用你的"; l[1] = "Lossless 文件，更省 GPU。"; l[2] = g_eng_lss ? "正以 XRS Sync 时序运行。" : 0; }
    l[3] = "最后一项是关闭。"; break;
  case B_SYNC: *t = "XRS Sync"; l[0] = "消除帧生成带来的"; l[1] = "额外输入延迟，支持："; l[2] = "XRS、Lossless、MihawkGen。"; l[3] = "关闭：约多 1 帧延迟。"; break;   /* (RC18) approved text */
  case B_HDR: *t = "HDR"; l[0] = "跟随主机和电视设置。"; l[1] = "自动检测。"; break;
  case B_LEVE: *t = "轻量模式"; l[0] = "跳过车辆与阴影修复，"; l[1] = "开销最低。"; l[2] = "驾驶时阴影可能闪烁。"; break;
  case B_LONGE: *t = "静态光照修复"; l[0] = "让屏幕上静止的阴影"; l[1] = "不被路面拖走：你的车、"; l[2] = "屏幕边缘和车流。"; l[3] = 0; break;
  case B_CAMADA: *t = "阴影层"; l[0] = "车底阴影跟随"; l[1] = "该车自身的运动。"; break;
  case B_LAT: *t = "降低延迟"; l[0] = "开：输入延迟更低。"; l[1] = "关：画面更平滑。"; break;
  case B_ADV: *t = "高级"; l[0] = "微调运动、车辆"; l[1] = "和角色。"; break;
  case B_RES: *t = "渲染分辨率"; l[0] = "游戏绘制分辨率，"; l[1] = "之后再拉伸到 4K。"; l[2] = "越低越轻量、越柔和。"; l[3] = RES_VAL[g_set.res] >= 67 ? "~偏高：可能卡顿或出错。" : "~加载后生效。"; break;
  case B_PRESET: *t = "预设"; l[0] = "推荐：已验证的配置。"; l[1] = "性能：更轻量，重载场景"; l[2] = "也能保持 60。"; l[3] = "画质：画面更干净，开销更高。"; break;   /* (RC18) approved text */
  case B_OVPOS: *t = "位置"; l[0] = "顶部居中 · 左上 · 右上。"; l[1] = "都在屏幕顶部。"; break;
  case B_MAP60: *t = "地图与菜单 60"; l[0] = "大地图、暂停菜单和手机"; l[1] = "以 60 而不是 30 刷新。"; l[2] = "拖动时地图看起来"; l[3] = "晃动的话就关掉。"; break;
  case B_VIG: *t = "暗角"; l[0] = "驾驶或瞄准时"; l[1] = "屏幕四周会变暗。"; l[2] = "~重启游戏后生效。"; break;
  case B_BVH: *t = "精简光线追踪"; l[0] = "光线追踪使用更简单的"; l[1] = "城市拷贝：远处或小的物体"; l[2] = "在反射中可能更简单。"; l[3] = "~重启游戏后生效。"; break;
  case B_REFL: *t = "精简反射"; l[0] = "反射贴图尺寸减半："; l[1] = "车身和玻璃上的反射"; l[2] = "会略柔和一些。"; l[3] = "~重启游戏后生效。"; break;
  case B_RTSH: *t = "精简 RT 阴影"; l[0] = "关闭移动物体和远处光源"; l[1] = "的光线追踪阴影："; l[2] = "夜间细节阴影会变少。"; l[3] = "~重启游戏后生效。"; break;
  case B_LOD: *t = "绘制距离"; l[0] = "100% 为游戏原始设置。"; l[1] = "90%/80%/70%：远处细节更少，"; l[2] = "主机负载更低。"; l[3] = "~重启游戏后生效。"; break;
  case B_GFX: *t = "精简画面"; l[0] = "精简阴影与雾："; l[1] = "60 FPS 更稳。"; l[2] = "~重启游戏后生效。"; break;
  case B_WEATHER: *t = "天气修复"; l[0] = "雨、风暴、雾与季节。"; l[1] = "~重启游戏后生效。"; break;
  case B_SHARP: *t = "锐度"; l[0] = "关闭到 6，默认 4。"; break;
  case B_OUT: *t = "输出分辨率"; l[0] = "输出到电视的分辨率。"; if (xrs_4k_only()) { l[1] = "XRS 始终以 4K 运行。"; l[2] = "PS5 会缩放到"; l[3] = "1080p/1440p 电视。"; } break;   /* (RC9) */
  case B_FOV: *t = "视野 (FOV)"; l[0] = "你能看到的世界范围。"; l[1] = "106% 会稍宽一些。"; break;
  case B_MBLUR: *t = "XRS 平滑"; l[0] = "让快速移动的车辆及其"; l[1] = "阴影在每一帧都更平滑。"; l[2] = "角色保持清晰。"; l[3] = blur_off_why() ? "~仅 XRS。" : "默认关闭。"; break;
  case B_SMOOTH: *t = "运动平滑"; l[0] = "对运动物体加轻微模糊，"; l[1] = "掩盖细小瑕疵。"; if (g_set.modo == 8 && g_set.blur) l[2] = "~XRS 平滑开启时关闭。"; break;
  case B_PACE: *t = "帧节奏"; l[0] = "稳定：让帧间隔更均匀。"; l[1] = "感觉变慢就关掉。"; break;
  case B_CUT: *t = "镜头切换修复"; l[0] = "镜头切换时直接显示新帧，"; l[1] = "而不是两帧混合。"; break;
  case B_FLX: *t = "光流"; l[0] = "关闭 · Lossless。";
    if (g_cbm_bad) { static char wb[140]; snprintf(wb, sizeof wb, "!Lossless：%s", g_cbm_why); l[1] = wb; }
    else { l[1] = "Lossless：主画面用你的"; l[2] = "Lossless，HUD 用 XRS。开销更高。"; } break;
  case B_DET: *t = "车流阴影"; l[0] = "让其他车辆下方的阴影"; l[1] = "随车移动。"; l[2] = "如果车轮后出现拖影"; l[3] = "就关掉。"; break;
  case B_FLX2: *t = "天空与世界修复"; l[0] = "让树梢和明亮天空下的"; l[1] = "边缘更稳定。"; break;
  case B_EDGE: *t = "边缘清理"; l[0] = "让角色轮廓"; l[1] = "更干净。"; break;
  case B_SOFT: *t = "柔和边缘"; l[0] = "柔化角色轮廓。"; break;
  case B_SOL: *t = "逆光修复"; l[0] = "避免头部和头发在阳光下"; l[1] = "闪烁。"; break;
  case B_FPS: *t = "覆盖层"; l[0] = "关闭 · FPS · 摘要 · 调试。"; l[1] = "摘要：帧率、温度和"; l[2] = "帧生成开销。"; l[3] = "调试：所有测量数据。"; break;
  case B_DYN: *t = "动态分辨率"; l[0] = "游戏吃紧时降到 55%、再降到"; l[1] = "50%，之后恢复。"; l[2] = "默认关闭。"; break;
  case B_SHARE: *t = "你的设置码"; l[0] = "你的设置浓缩成短码。"; l[1] = "可发到 Discord，或在下面"; l[2] = "使用别人的码。"; break;
  case B_USE: *t = "使用设置码"; if (g_ced) { l[0] = "上/下：改字母。"; l[1] = "左/右：下一个字母。"; l[2] = "✕ 应用，○ 取消。"; }
    else { l[0] = "输入别人分享的码，"; l[1] = "复制其设置。"; l[2] = "✕ 开始输入。"; } break;
  case B_PAUSE: *t = "暂停游戏"; l[0] = "打开此菜单时暂停游戏，"; l[1] = "游戏允许时生效。"; break;
  case B_SHORT: *t = "菜单快捷键"; l[0] = "打开 LPZ 菜单的按键。"; break;
  case B_SHORTM: *t = "小菜单"; l[0] = "关：快捷键打开"; l[1] = "此菜单。"; l[2] = "开：快捷键打开"; l[3] = "小菜单。"; break;
  case B_T_LIXO: *t = "过场动画 60"; l[0] = "开：过场动画也以"; l[1] = "60 FPS 运行。"; l[2] = "关：过场动画保持 30，"; l[3] = "和以前一样。"; break;
  case B_LOADS: *t = "XRS 加载画面"; l[0] = "关：XRS 启动或切换时"; l[1] = "不显示加载提示。"; l[2] = "XRS 就绪后（几秒内）"; l[3] = "仍会开启 60 FPS。"; break;
  case B_T_PROTA: *t = "角色保护"; l[0] = "保持角色移动时"; l[1] = "画面干净。"; break;
  case B_T_MIX: *t = "融合不确定区域"; l[0] = "中间帧不确定的地方，"; l[1] = "混合真实帧。"; break;
  case B_T_BORDA: *t = "屏幕边缘模糊"; l[0] = "柔化从屏幕边缘"; l[1] = "进入的画面。"; break;
  case B_T_B2: *t = "XRS 平滑强度"; l[0] = "XRS 平滑的强度。"; l[1] = "默认 2。"; break;
  case B_T_SOMBRA2: *t = "车辆阴影"; l[0] = "车底阴影"; l[1] = "随车移动。"; l[2] = "关：游戏原生阴影停在"; l[3] = "真实帧的位置。"; break;
  case B_T_ICON: *t = "世界图标 60"; l[0] = "地图标记和世界中的图标"; l[1] = "以 60 刷新。"; break;
  case B_REPORT: *t = "反馈问题"; l[0] = "发送一份简短报告（你的 ID"; l[1] = "和当前设置），方便我们"; l[2] = "排查问题。"; l[3] = "不含个人数据。"; break;
  case B_ID: *t = "你的 ID"; l[0] = "反馈问题时"; l[1] = "请告诉我们。"; break;
  default: *t = 0; break;
  }
}
static int big_bool(int id) {   /* (RC17) on/off rows: drawn as the OFF|ON switch, X toggles; the rest keep the arrows */
  int t = btk_find(id); if (t >= 0) return BTK[t].n == 2 && !strcmp(BTK[t].nm[0], "Off") && !strcmp(BTK[t].nm[1], "On");
  return id == B_HDR || id == B_SYNC || id == B_DYN || id == B_MBLUR || id == B_MAP60 || id == B_VIG || id == B_GFX || id == B_BVH || id == B_REFL || id == B_RTSH || id == B_WEATHER || id == B_PAUSE || id == B_SHORTM || id == B_LOADS || id == B_CARGA;
}
static void big_build(void) {
  int n; const struct brow *R = big_rows(&n);
  static struct v13_row rows[24]; static struct v13_view v;
  for (int i = 0; i < n && i < 24; i++) {
    const char *val, *ex; int dim; big_value(R[i].id, &val, &ex, &dim);
    rows[i] = (struct v13_row){R[i].kind, R[i].label, R[i].kind == V13_ROW ? val : 0, ex, dim, big_chg(R[i].id),
      0, !big_bool(R[i].id), 0, 0 };   /* vdim: grey value, row still selectable; multi: arrows */
    if (R[i].kind == V13_ADV) rows[i].extra = ex;
  }
  memset(&v, 0, sizeof v);
  v.tab = g_btab; v.rows = rows; v.n = n; v.focus = g_bfocus; v.style = 2;
  v.engine = !g_set.fg ? "Off" : g_set.modo == 8 ? big_eng_row(eng_cur()) : gen_name();   /* (RC14) MihawkGen in XRS Sync timing shows as MihawkGen */
  if (g_eng_pend >= 0) v.engine = big_eng_row(g_eng_pend);   /* (RC12) preview until X */   /* Off = frame_gen 0 (same switch as the short menu and the shortcut) */
  v.eng_tag = g_eng_pend >= 0 ? "待切换" : eng_cur() == 8 ? "默认" : 0;   /* (RC13) */
  v.eng_sub = !g_set.fg ? "帧生成已关  ·  30 FPS" : g_set.modo == 8 ? "30 → 60 FPS  ·  不增加输入延迟" : "30 → 60 FPS";
  const char *t, *l[4]; big_help(R[g_bfocus].id, &t, l);
  if (*g_msg) { const char *m = g_msg; while (*m == ' ') m++; t = R[g_bfocus].label; l[0] = m; l[1] = l[2] = l[3] = 0; }
  if (!t) { t = R[g_bfocus].label; l[0] = (rows[g_bfocus].dim) ? "~即将推出" : 0; }
  v.ptit = t; v.nptxt = 0; for (int i = 0; i < 4; i++) if (l[i]) v.ptxt[v.nptxt++] = l[i];
  v.fps_panel = g_btab == 0 && R[g_bfocus].id == B_ENG && g_set.fg;   /* no 30 -> 60 card while frame generation is off */
  v.load_ms = g_bmid_ok && g_set.modo == 8 && !(g_btab == 0 && R[g_bfocus].id == B_ENG) ? g_bmid_ms : -1;   /* budget bar: measured mid-frame cost */
  v.confirm = g_bconfirm;
  if (g_bconfirm == 2) { static char l1[80]; int c = eng_cur();   /* (RC13) engine switch box */
    snprintf(l1, sizeof l1, "引擎从 %s 切换到 %s。", big_eng_name(c), big_eng_name(g_eng_pend)); v.cf_l1 = l1; }
  v.proj_ms = v.load_ms >= 0 ? big_proj(R[g_bfocus].id) : -1;
  v13_draw(&v);
}
static void big_eng_raw(int m) {   /* (RC13) the engine switch the row used to do on X: Off = frame_gen 0; an engine turns it back on */
  if (m < 0) return; g_msg[0] = 0; g_eng_pend = -1;
  if (m == 0) { g_set.fg = 0; return; }
  g_set.fg = 1;
  for (int k = 0; k < 4 && g_set.modo != m; k++) menu_change(0, IT_GEN, BT_RIGHT);   /* same engine switch as the short menu */
}
static void big_eng_apply(int m) {   /* (RC14) the engine the player picked: MihawkGen with XRS Sync on = the XRS engine + tune fluxo 12;
   * (RC15) Lossless with XRS Sync on = the XRS engine + tune fluxo 13. Not at 4K output: the engine runs standalone */
  if (m < 0) return;
  int sy = ((m == 7 && g_mgs_on) || (m == 6 && g_lss_on)) && sy_out4k(); float fl = tune_num("fluxo", 0.0f);
  g_eng_mgs = sy && m == 7; g_eng_lss = sy && m == 6;
  if (sy) tune_put("fluxo", m == 7 ? 12 : 13); else if (fl > 11.5f && fl < 13.5f) tune_put("fluxo", 0);
  big_eng_raw(sy ? 8 : m);
}
static void big_focus_first(void) { int n; const struct brow *R = big_rows(&n); g_bfocus = 0;
  while (g_bfocus < n - 1 && (!big_selectable(&R[g_bfocus]) || R[g_bfocus].id == B_ENG)) g_bfocus++;   /* (RC12) never opens on Frame gen: a d-pad press meant for navigation changed the engine */
  g_eng_pend = -1; }
static void big_open(void) {   /* returns to the previous tab and row */
  g_big = 1; g_badv = 0; g_bconfirm = 0; g_ced = 0; g_pk_out = 0; int n; const struct brow *R = big_rows(&n);
  if (g_btab < 0 || g_btab >= NBTAB || g_bfocus < 0 || g_bfocus >= n || !big_selectable(&R[g_bfocus])) { g_btab = 0; big_focus_first(); }
  else if (R[g_bfocus].id == B_ENG) big_focus_first();   /* (RC12) never on the Frame gen row when opening */
  g_eng_pend = -1; g_bdirty = 1; g_msg[0] = 0; }
static void big_close(void) { if (g_big) { g_big = 0; g_bdirty = 1; } g_pk_out = 0; g_eng_pend = -1; }
/* Changes the value of row id (d = +1/-1). Returns 1 if something in the game changed (apply_live). */
static int big_change(int id, int d, uint32_t pressed) {
  int t = btk_find(id); g_msg[0] = 0;
  if (nat4k(id)) return 0;
  if (id == B_FLX) {   /* (RC13) Optical flow = engine: Lossless switches to the Lossless + Guard engine, Off back to XRS Sync; applied at once */
    if (g_set.fg && g_set.modo == 6) { big_eng_apply(8); return 1; }
    if (!lossless_ready()) { snprintf(g_msg, sizeof g_msg, "  Lossless：此输出方式没有 lossless.pack"); return 0; }
    big_eng_apply(6); return 1; }
  if (t >= 0) { int k = (btk_idx(t) + BTK[t].n + d) % BTK[t].n; float old = btk_val(t);
    if (id == B_FLX && BTK[t].v[k] > 8 && BTK[t].v[k] < 9.5f && g_cbm_bad) {   /* (RC9) only Lossless needs the pack/guard; FSR (10) does not */ k = (k + BTK[t].n + d) % BTK[t].n; snprintf(g_msg, sizeof g_msg, "  Lossless：%s", g_cbm_why); }   /* greyed out: skipped */
    g_tk[t] = BTK[t].v[k]; g_tk_set[t] = 1; tune_put(BTK[t].key, g_tk[t]); if (id == B_T_B2) blur_apply(); if (id == B_T_SOMBRA2) s2_bits();   /* (RC9) strength only counts with XRS Smoothing On */
    if (g_bmid_ok && id != B_FOV) {   /* the bar moves at once; the injector checks by measuring */
      if (g_bl_id < 0) g_bl_base = g_bmid_raw >= 0 ? g_bmid_raw : g_bmid_ms;
      else if (g_bl_id != id) g_bl_base = g_bmid_ms;   /* another option in the middle of a measurement: the estimate becomes the base */
      g_bmid_ms = fmaxf(g_bmid_ms + big_cost(id, g_tk[t]) - big_cost(id, old), 0.1f);
      g_bl_frac = (g_bl_id == id ? g_bl_frac : 0) + big_frac(id, g_tk[t]) - big_frac(id, old); g_bl_id = id; g_bl_new = 1; }
    if (id == B_FOV) snprintf(g_msg, sizeof g_msg, "  视野：可能需要重启游戏"); return 0; }
  switch (id) {
  case B_SYNC: {   /* (RC14) X toggles it for MihawkGen and (RC15) Lossless; XRS is always in sync (greyed) */
    { int e = eng_shown(); if (e == 8) { g_set.fila = g_set.fila == 3 ? 2 : 3; return 1; }   /* (RC17) XRS: latency reduction */
      if (e != 7 && e != 6) return 0;
      if (!sy_out4k()) { snprintf(g_msg, sizeof g_msg, "  XRS Sync：仅 4K 输出"); return 0; }
      int on; if (e == 7) on = g_mgs_on = !g_mgs_on; else on = g_lss_on = !g_lss_on;   /* (RC15) Lossless too */
      if (g_eng_pend < 0 && eng_cur() == e) { big_eng_apply(e); snprintf(g_msg, sizeof g_msg, "  XRS Sync 已%s。游戏会显示 30 FPS 约 1-2 秒。", on ? "开启" : "关闭"); return 1; } }
    snprintf(g_msg, sizeof g_msg, "  关闭菜单时随引擎生效"); return 1; }
  case B_ENG: {   /* Frame gen row: XRS, Lossless, MihawkGen, Off. Off = frame_gen 0; picking an engine turns it back on */
    int ord[4], ne = 0; ord[ne++] = 8; if (lossless_ready()) ord[ne++] = 6; ord[ne++] = 7;   /* (RC14) order XRS / Lossless / MihawkGen */
    /* (RC13) left/right (or X) only move the pending choice (g_eng_pend, row tagged "Pending"); nothing is applied. Closing the
     * menu with a pending engine different from the running one asks once (big_tick, g_bconfirm 2): Switch applies, Cancel drops it */
    (void)pressed;
    int cur = eng_shown();
    int at = ne; for (int i = 0; i < ne; i++) if (ord[i] == cur) at = i;
    { int to = (at + ne + 1 + d) % (ne + 1); g_eng_pend = to == ne ? 0 : ord[to];
      if (g_eng_pend == eng_cur()) g_eng_pend = -1; else snprintf(g_msg, sizeof g_msg, "  关闭菜单后生效"); }
    return 0; }
  case B_DYN: g_res_dyn = !g_res_dyn; return 1;   /* (RC9) live (main.c res_auto_tick), saved in the config */
  case B_LAT: g_set.fila = g_set.fila == 3 ? 2 : 3; return 1;
  case B_RES: menu_change(1, AV_RES, pressed); return 1;
  case B_SHARP: menu_change(1, AV_SHARP, d > 0 ? BT_RIGHT : BT_LEFT); return 1;
  case B_OUT: if (xrs_4k_only()) return 0; menu_change(1, AV_NAT, d > 0 ? BT_RIGHT : BT_LEFT); return 1;
  case B_MBLUR: menu_change(1, AV_BLUR, d > 0 ? BT_RIGHT : BT_LEFT); return 1;
  case B_FPS: g_ovmode = (g_ovmode + 4 + d) % 4; g_set.fps = g_ovmode == 1; return 1;
  case B_OVPOS: g_ovpos = (g_ovpos + 3 + d) % 3; return 1;
  case B_MAP60: g_map60 = !g_map60; return 1;
  case B_VIG: menu_change(1, AV_VIG, d > 0 ? BT_RIGHT : BT_LEFT); return 1;
  case B_GFX: menu_change(1, AV_GFX, d > 0 ? BT_RIGHT : BT_LEFT); return 1;
  case B_BVH: g_bvh = !g_bvh; if (g_bvh != g_bvh_boot) snprintf(g_msg, sizeof g_msg, "  重启游戏后生效"); return 0;
  case B_REFL: g_refl = !g_refl; if (g_refl != g_refl_boot) snprintf(g_msg, sizeof g_msg, "  重启游戏后生效"); return 0;
  case B_RTSH: g_rtsh = !g_rtsh; if (g_rtsh != g_rtsh_boot) snprintf(g_msg, sizeof g_msg, "  重启游戏后生效"); return 0;
  case B_LOD: { static const int LV[4] = {100, 90, 80, 70}; int k = 0; for (int i = 0; i < 4; i++) if (LV[i] == g_lod) k = i;
    g_lod = LV[(k + 4 + (d > 0 ? 1 : -1)) % 4]; if (g_lod != g_lod_boot) snprintf(g_msg, sizeof g_msg, "  重启游戏后生效"); return 0; }
  case B_WEATHER: menu_change(1, AV_WEATHER, d > 0 ? BT_RIGHT : BT_LEFT); return 1;
  case B_USE: if (pressed & BT_CROSS) { code_now(g_cbuf); g_ced = 1; g_cpos = 0; g_cmask = 0; } return 0;
  case B_PRESET: if (g_set.modo != 8) { menu_change(0, IT_PRESET, d > 0 ? BT_RIGHT : BT_LEFT); return 1; }
    { int pn = preset_step(d);
      if (pn < 0) { g_bcust = 1; g_btab = 1; big_focus_first(); snprintf(g_msg, sizeof g_msg, "  自定义：在此逐项设置"); return 0; }   /* Custom opens Advanced, values kept */
      float p0 = g_bmid_ok && pn == preset_next() ? big_proj(B_PRESET) : -1; big_preset_set(pn); if (p0 > 0) g_bmid_ms = p0; } return 1;
  case B_PAUSE: g_bpause = !g_bpause; return 0;
  case B_SHORTM: g_short_menu = !g_short_menu; return 0;
  case B_LOADS: g_carreg = !g_carreg; return 0;
  case B_SHORT: menu_change(1, AV_CMENU, d > 0 ? BT_RIGHT : BT_LEFT); return 1;
  }
  return 0;
}
static void big_defaults(void) {   /* triangle (after confirmation): tune keys back to the build defaults; sharpness 4 */
  for (int i = 0; i < NBTK; i++) { g_tk_set[i] = 0; tune_put(BTK[i].key, BTK[i].def); }
  g_bvh = 1; g_lod = PRE_LOD[0]; g_refl = g_rtsh = 1; g_set.sharp = 4; g_map60 = 1; g_carga = 0; g_set.blur = PRE_BLUR[0]; g_set.res = PRE_RES[0]; g_res_dyn = PRE_DYN[0]; blur_apply(); s2_bits(); g_bcust = 0;   /* (RC18) = Recommended */ snprintf(g_msg, sizeof g_msg, "  已恢复推荐设置");
}
/* Pad handling while the big menu is open. Returns: bit 0 = redraw, bit 1 = apply to the game. */
static int big_tick(uint32_t b, uint32_t pressed, uint32_t nav) {
  int n; const struct brow *R = big_rows(&n); int r = 0;
  if (b & (BT_L1 | BT_R1) && (b & (BT_L1 | BT_R1)) == (BT_L1 | BT_R1)) return 0;   /* L1+R1 together is a shortcut, not a tab change */
  if (g_bconfirm == 2) {   /* (RC13) "Switch frame generation?" on closing with a pending engine: cross switches, circle drops it; both close */
    if (pressed & BT_CROSS) { int e = g_eng_pend; g_bconfirm = 0; big_eng_apply(e); big_close(); return 3; }
    if (pressed & (BT_CIRCLE | BT_TRI)) { g_bconfirm = 0; big_close(); return 1; }
    return 0; }
  if (g_bconfirm) {   /* "Restore all settings?" box: cross restores, circle cancels */
    if (pressed & BT_CROSS) { g_bconfirm = 0; big_defaults(); return 3; }
    if (pressed & (BT_CIRCLE | BT_TRI)) { g_bconfirm = 0; return 1; }
    return 0; }
  if (g_ced) {   /* typing the code: up/down changes the letter, left/right moves, cross applies, circle cancels */
    if (nav & (BT_UP | BT_DOWN)) g_cmask |= 1 << g_cpos;
    if (nav & BT_UP) g_cbuf[g_cpos] = (uint8_t)((g_cbuf[g_cpos] + 1) & 31);
    if (nav & BT_DOWN) g_cbuf[g_cpos] = (uint8_t)((g_cbuf[g_cpos] + 31) & 31);
    if (nav & BT_RIGHT) g_cpos = (g_cpos + 1) % CODE_NL;
    if (nav & BT_LEFT) g_cpos = (g_cpos + CODE_NL - 1) % CODE_NL;
    if (pressed & BT_CIRCLE) { g_ced = 0; g_msg[0] = 0; return 1; }
    if (pressed & BT_CROSS) { g_ced = 0; if (code_try(g_cbuf, g_cmask)) return 3; return 1; }   /* (RC18) code_apply wrote why */
    return (nav & (BT_UP | BT_DOWN | BT_LEFT | BT_RIGHT)) ? 1 : 0; }
  if (pressed & (BT_L1 | BT_R1)) { g_btab = (g_btab + ((pressed & BT_R1) ? 1 : NBTAB - 1)) % NBTAB; g_badv = 0; big_focus_first(); g_msg[0] = 0; g_pk_out = 0; return 1; }
  if (nav & BT_UP) { int f = g_bfocus; do f = (f + n - 1) % n; while (!big_selectable(&R[f])); g_bfocus = f; g_msg[0] = 0; r |= 1; }
  if (nav & BT_DOWN) { int f = g_bfocus; do f = (f + 1) % n; while (!big_selectable(&R[f])); g_bfocus = f; g_msg[0] = 0; r |= 1; }
  if (r & 1) g_pk_out = 0;   /* cursor left the row: previews go back to the active value (a pending engine stays until the menu closes) */
  int id = R[g_bfocus].id;
  const char *val, *ex; int dim; big_value(id, &val, &ex, &dim);
  int d = (nav & BT_RIGHT) ? 1 : (nav & BT_LEFT) ? -1 : (pressed & BT_CROSS) ? 1 : 0;   /* left/right repeat while held (nav) */
  if (d && !dim && id != B_ID && id != B_VER) { r |= 1; if (big_change(id, d, pressed)) r |= 2; }
  if (pressed & BT_TRI) { g_bconfirm = 1; r |= 1; }
  if (pressed & BT_CIRCLE) { if (g_eng_pend >= 0 && g_eng_pend != eng_cur()) g_bconfirm = 2; else big_close(); r |= 1; }   /* (RC13) */
  return r;
}
