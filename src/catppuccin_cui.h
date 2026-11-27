#ifndef CATPPUCCIN_CUI_H
#define CATPPUCCIN_CUI_H

#include <cui/cui.h>
#include <stdint.h>

/* 颜色打包与分量提取宏 */
#define CUI_CTP_RGB(r, g, b)                                                   \
  ((((uint32_t)(r) & 0xFFU) << 16) | (((uint32_t)(g) & 0xFFU) << 8) |          \
   ((uint32_t)(b) & 0xFFU))

#define CUI_CTP_ARGB(a, rgb)                                                   \
  ((((uint32_t)(a) & 0xFFU) << 24) | ((uint32_t)(rgb) & 0x00FFFFFFU))

#define CUI_CTP_R(rgb) (((uint32_t)(rgb) >> 16) & 0xFFU)
#define CUI_CTP_G(rgb) (((uint32_t)(rgb) >> 8) & 0xFFU)
#define CUI_CTP_B(rgb) (((uint32_t)(rgb) >> 0) & 0xFFU)

/* ============================================================================
 * Catppuccin Latte (亮色主题 - 对应 CUI 亮色模式)
 * ============================================================================
 */
#define CUI_CTP_LATTE_ROSEWATER 0xDC8A78U
#define CUI_CTP_LATTE_FLAMINGO 0xDD7878U
#define CUI_CTP_LATTE_PINK 0xEA76CBU
#define CUI_CTP_LATTE_MAUVE 0x8839EFU
#define CUI_CTP_LATTE_RED 0xD20F39U
#define CUI_CTP_LATTE_MAROON 0xE64553U
#define CUI_CTP_LATTE_PEACH 0xFE640BU
#define CUI_CTP_LATTE_YELLOW 0xDF8E1DU
#define CUI_CTP_LATTE_GREEN 0x40A02BU
#define CUI_CTP_LATTE_TEAL 0x179299U
#define CUI_CTP_LATTE_SKY 0x04A5E5U
#define CUI_CTP_LATTE_SAPPHIRE 0x209FB5U
#define CUI_CTP_LATTE_BLUE 0x1E66F5U
#define CUI_CTP_LATTE_LAVENDER 0x7287FDU

#define CUI_CTP_LATTE_TEXT 0x4C4F69U
#define CUI_CTP_LATTE_SUBTEXT1 0x5C5F77U
#define CUI_CTP_LATTE_SUBTEXT0 0x6C6F85U
#define CUI_CTP_LATTE_OVERLAY2 0x7C7F93U
#define CUI_CTP_LATTE_OVERLAY1 0x8C8FA1U
#define CUI_CTP_LATTE_OVERLAY0 0x9CA0B0U
#define CUI_CTP_LATTE_SURFACE2 0xACB0BEU
#define CUI_CTP_LATTE_SURFACE1 0xBCC0CCU
#define CUI_CTP_LATTE_SURFACE0 0xCCD0DAU
#define CUI_CTP_LATTE_BASE 0xEFF1F5U
#define CUI_CTP_LATTE_MANTLE 0xE6E9EFU
#define CUI_CTP_LATTE_CRUST 0xDCE0E8U

/* ============================================================================
 * Catppuccin Mocha (暗色主题 - 对应 CUI 暗色模式)
 * ============================================================================
 */
#define CUI_CTP_MOCHA_ROSEWATER 0xF5E0DCU
#define CUI_CTP_MOCHA_FLAMINGO 0xF2CDCDU
#define CUI_CTP_MOCHA_PINK 0xF5C2E7U
#define CUI_CTP_MOCHA_MAUVE 0xCBA6F7U
#define CUI_CTP_MOCHA_RED 0xF38BA8U
#define CUI_CTP_MOCHA_MAROON 0xEBA0ACU
#define CUI_CTP_MOCHA_PEACH 0xFAB387U
#define CUI_CTP_MOCHA_YELLOW 0xF9E2AFU
#define CUI_CTP_MOCHA_GREEN 0xA6E3A1U
#define CUI_CTP_MOCHA_TEAL 0x94E2D5U
#define CUI_CTP_MOCHA_SKY 0x89DCEBU
#define CUI_CTP_MOCHA_SAPPHIRE 0x74C7ECU
#define CUI_CTP_MOCHA_BLUE 0x89B4FAU
#define CUI_CTP_MOCHA_LAVENDER 0xB4BEFEU

#define CUI_CTP_MOCHA_TEXT 0xCDD6F4U
#define CUI_CTP_MOCHA_SUBTEXT1 0xBAC2DEU
#define CUI_CTP_MOCHA_SUBTEXT0 0xA6ADC8U
#define CUI_CTP_MOCHA_OVERLAY2 0x9399B2U
#define CUI_CTP_MOCHA_OVERLAY1 0x7F849CU
#define CUI_CTP_MOCHA_OVERLAY0 0x6C7086U
#define CUI_CTP_MOCHA_SURFACE2 0x585B70U
#define CUI_CTP_MOCHA_SURFACE1 0x45475AU
#define CUI_CTP_MOCHA_SURFACE0 0x313244U
#define CUI_CTP_MOCHA_BASE 0x1E1E2EU
#define CUI_CTP_MOCHA_MANTLE 0x181825U
#define CUI_CTP_MOCHA_CRUST 0x11111BU

/* ============================================================================
 * 语义别名宏：通过定义 CUI_CTP_LIGHT 切换亮/暗，默认暗色 (Mocha)
 * ============================================================================
 */
#if defined(CUI_CTP_LIGHT)
#define CUI_CTP_THEME_MODE CUI_THEME_LIGHT
#define CUI_CTP_PALETTE(name) CUI_CTP_LATTE_##name
#else
#define CUI_CTP_THEME_MODE CUI_THEME_DARK
#define CUI_CTP_PALETTE(name) CUI_CTP_MOCHA_##name
#endif

#define CUI_CTP_BG CUI_CTP_PALETTE(BASE)
#define CUI_CTP_SURFACE CUI_CTP_PALETTE(SURFACE0)
#define CUI_CTP_SURFACE_ALT CUI_CTP_PALETTE(SURFACE1)
#define CUI_CTP_MANTLE CUI_CTP_PALETTE(MANTLE)
#define CUI_CTP_CRUST CUI_CTP_PALETTE(CRUST)
#define CUI_CTP_BORDER CUI_CTP_PALETTE(OVERLAY0)
#define CUI_CTP_FG CUI_CTP_PALETTE(TEXT)
#define CUI_CTP_FG_MUTED CUI_CTP_PALETTE(SUBTEXT0)

#define CUI_CTP_ACCENT_BLUE CUI_CTP_PALETTE(BLUE)
#define CUI_CTP_ACCENT_GREEN CUI_CTP_PALETTE(GREEN)
#define CUI_CTP_ACCENT_RED CUI_CTP_PALETTE(RED)
#define CUI_CTP_ACCENT_AMBER CUI_CTP_PALETTE(PEACH)
#define CUI_CTP_ACCENT_VIOLET CUI_CTP_PALETTE(MAUVE)
#define CUI_CTP_ACCENT_ROSE CUI_CTP_PALETTE(PINK)

/* 初始化后、首帧前应用。CUI 切换模式或强调色时会重建其调色板。 */
static inline void cui_ctp_apply(cui_ctx *ui) {
  cui_theme *theme = cui_theme_get(ui);
  cui_color *c = theme->colors;
  const bool dark = CUI_CTP_THEME_MODE == CUI_THEME_DARK;
  /* Latte 的蓝底上用白色保证文字对比度。 */
  const cui_color on_accent = CUI_RGB(dark ? CUI_CTP_CRUST : 0xFFFFFFU);

  c[CUI_TOKEN_BACKGROUND] = CUI_RGB(CUI_CTP_BG);
  c[CUI_TOKEN_SURFACE] = CUI_RGB(CUI_CTP_SURFACE);
  c[CUI_TOKEN_SURFACE_RAISED] = CUI_RGB(CUI_CTP_SURFACE_ALT);
  c[CUI_TOKEN_SURFACE_MUTED] = CUI_RGB(CUI_CTP_MANTLE);
  c[CUI_TOKEN_FOREGROUND] = CUI_RGB(CUI_CTP_FG);
  c[CUI_TOKEN_TEXT_SECONDARY] = CUI_RGB(CUI_CTP_PALETTE(SUBTEXT1));
  c[CUI_TOKEN_TEXT_MUTED] = CUI_RGB(CUI_CTP_FG_MUTED);
  c[CUI_TOKEN_BORDER] = CUI_RGB(CUI_CTP_BORDER);
  c[CUI_TOKEN_BORDER_SUBTLE] = CUI_RGB(CUI_CTP_PALETTE(SURFACE2));
  c[CUI_TOKEN_BORDER_STRONG] = CUI_RGB(CUI_CTP_PALETTE(OVERLAY2));

  c[CUI_TOKEN_ACCENT] = CUI_RGB(CUI_CTP_ACCENT_BLUE);
  c[CUI_TOKEN_ACCENT_STRONG] = cui_mix(c[CUI_TOKEN_ACCENT], c[CUI_TOKEN_FOREGROUND], 0.15f);
  c[CUI_TOKEN_ACCENT_SUBTLE] = cui_alpha(c[CUI_TOKEN_ACCENT], dark ? 0.20f : 0.13f);
  c[CUI_TOKEN_ACCENT_FOREGROUND] = on_accent;
  c[CUI_TOKEN_HOVER] = cui_alpha(c[CUI_TOKEN_FOREGROUND], 0.05f);
  c[CUI_TOKEN_ACTIVE] = cui_alpha(c[CUI_TOKEN_FOREGROUND], 0.075f);
  c[CUI_TOKEN_FOCUS_RING] = c[CUI_TOKEN_ACCENT];
  c[CUI_TOKEN_SCRIM] = cui_alpha(CUI_RGB(dark ? CUI_CTP_CRUST : CUI_CTP_FG),
                                  dark ? 0.55f : 0.32f);

  c[CUI_TOKEN_CONTROL_ON] = c[CUI_TOKEN_ACCENT];
  c[CUI_TOKEN_CONTROL_GLYPH] = on_accent;
  c[CUI_TOKEN_CONTROL_TRACK] = CUI_RGB(CUI_CTP_SURFACE_ALT);
  c[CUI_TOKEN_CONTROL_TRACK_HOVER] = CUI_RGB(CUI_CTP_PALETTE(SURFACE2));
  c[CUI_TOKEN_CONTROL_THUMB] = CUI_RGB(dark ? CUI_CTP_FG : CUI_CTP_BG);
  c[CUI_TOKEN_CONTROL_THUMB_ON] = on_accent;

  theme->tone_sky = CUI_RGB(CUI_CTP_PALETTE(SKY));
  theme->tone_teal = CUI_RGB(CUI_CTP_PALETTE(TEAL));
  theme->tone_green = CUI_RGB(CUI_CTP_ACCENT_GREEN);
  theme->tone_amber = CUI_RGB(CUI_CTP_ACCENT_AMBER);
  theme->tone_rose = CUI_RGB(CUI_CTP_PALETTE(FLAMINGO));
  theme->tone_orchid = CUI_RGB(CUI_CTP_ACCENT_ROSE);
  theme->tone_violet = CUI_RGB(CUI_CTP_ACCENT_VIOLET);
  c[CUI_TOKEN_SUCCESS] = theme->tone_green;
  c[CUI_TOKEN_WARNING] = theme->tone_amber;
  c[CUI_TOKEN_DANGER] = CUI_RGB(CUI_CTP_ACCENT_RED);
  c[CUI_TOKEN_INFO] = theme->tone_sky;

  c[CUI_TOKEN_SERIES_1] = c[CUI_TOKEN_ACCENT];
  c[CUI_TOKEN_SERIES_2] = theme->tone_amber;
  c[CUI_TOKEN_SERIES_3] = theme->tone_teal;
  c[CUI_TOKEN_SERIES_4] = theme->tone_violet;
  c[CUI_TOKEN_SERIES_5] = CUI_RGB(CUI_CTP_PALETTE(YELLOW));
  c[CUI_TOKEN_SERIES_6] = theme->tone_orchid;
}

#endif /* CATPPUCCIN_CUI_H */
