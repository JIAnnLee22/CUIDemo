#include <cui/cui.h>
#include <cui/cui_app.h>
#include <stdio.h>

#include "catppuccin_cui.h"
#include "cui/cui_icons.h"

enum { PERF_N = 120 };

static float ring[PERF_N];
static float shown[PERF_N];
static int i, filled;
static int page = 0;
static float fps_avg = 60.0f;
static char frarme_txt[16], detail_txt[80];

static void perf(cui_ctx *ui) {
  float dt = cui_delta_time(ui);
  ring[i] = dt * 1000.0f;
  if (++i == PERF_N)
    i = 0;
  if (filled < PERF_N)
    filled++;
  if (dt > 0)
    fps_avg += (1.0f / dt - fps_avg) * 0.05f;
  for (int k = 0; k < PERF_N; k++)
    shown[k] = ring[(i + k) % PERF_N];
}

static void scene_sidebar(cui_ctx *ui, int f) {
  if (f < 0)
    return;
  (void)page;
  cui_column(ui, .width = CUI_FIT, .height = CUI_FILL,
             .bg = CUI_COLOR_SURFACE_MUTED, .pad = 12, .gap = 2) {
    cui_nav_section(ui, "Android Manager");
    if (cui_nav_item(ui, "Apps", .icon = CUI_ICON_PACKAGE,
                     .selected = page == 0))
      page = 0;
    if (cui_nav_item(ui, "Files", .icon = CUI_ICON_FOLDER,
                     .selected = page == 1))
      page = 1;
    if (cui_nav_item(ui, "Commands", .icon = CUI_ICON_COMMAND,
                     .selected = page == 2))
      page = 2;
  }
}

static void content(cui_ctx *ui, void *user) {
  (void)user;
  perf(ui);
  cui_ctp_apply(ui);
  cui_box(ui, .width = CUI_FILL, .height = CUI_FILL) {
    cui_row(ui, .width = CUI_FILL, .height = CUI_FILL) {
      scene_sidebar(ui, 0);
      cui_box(ui, .radius = 12, .width = CUI_FILL, .height = CUI_FILL,
              .bg = CUI_COLOR_SURFACE){};
    }
    cui_status_bar(ui, "status") {
      cui_status_bar_spacer(ui);
      if (cui_status_bar_item(ui, "PERF", .icon = CUI_ICON_ACTIVITY))
        cui_popover_toggle(ui, "perf");
      snprintf(frarme_txt, sizeof frarme_txt, "%.1f",
               ring[(i + PERF_N - 1) % PERF_N]);
      snprintf(detail_txt, sizeof detail_txt, "%.0f fps %d cmds", fps_avg,
               cui_get_draw_data(ui)->command_count);
      cui_popover(ui, "perf", .width = 280, .placement = CUI_PLACE_TOP_END) {
        cui_readout(ui, "FRAME", frarme_txt, .unit = "ms",
                    .detail = detail_txt);
        cui_dot_series s[] = {{shown, "frame", .accent = true}};
        cui_dot_chart(ui, "frame_ms", s, 1, PERF_N, .min = 0, .max = 8,
                      .format = "%.1f", .unit = "ms", .height = 120, .pitch = 3,
                      .no_axis = 1);
      }
    }
  }
}

int main(void) {
  return cui_app_run(&(cui_app_desc){.title = "test_cui", .continuous = true},
                     content, NULL);
}
