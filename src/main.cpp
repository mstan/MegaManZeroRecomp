#include "game_entry.h"
#include "mmz_extended_view.h"

namespace {
void configure(gbarecomp::RunOptions& opts, bool mobile) {
    opts.builtin_game_name = "Mega Man Zero";
    opts.builtin_rom_sha1 = "193b14120119162518a73c70876f0b8bffdbd96e";
    // CRC32 of the pinned USA ROM (same dump the SHA-1 gates on); the
    // launcher's GAME card uses it for its "ROM verified" check.
    opts.builtin_rom_crc32 = 0x9707D2A1u;
    // Opt into the data-only .gbamod package catalog. Packages target this
    // stable ID plus builtin_rom_sha1 and may activate only the trusted
    // callbacks registered in src/mods/.
    opts.mod_game_id = "mega-man-zero-us";
    // The adaptive-view implementation stays game-owned, but its activation is
    // authoritative in Mods rather than the generic Display settings.
    opts.mod_owns_adaptive_view = true;
    opts.max_view_width = 480;
    // Keep the validated fixed-width modes while also exposing an elective
    // adaptive policy. In adaptive mode the logical height remains 160 and
    // the live drawable aspect selects a width from 240 through 480.
    opts.max_resize_view_width = 480;
    opts.resize_driven_view = true;
    // Adaptive activation now lives on the Mods page (mod_owns_adaptive_view),
    // so the generic Display toggle would be a second, non-authoritative
    // control for the same capability. The fixed-width aspect vocabulary below
    // remains a separate axis and stays on Display.
    opts.launcher_expose_adaptive_view = false;
    opts.extended_view_init = mmz::install_extended_view;
    opts.launcher_region = "USA";
    opts.launcher_game_config = "game.toml";   // prefill ROM/BIOS from [rom]/[bios]
    opts.launcher_save_path = "saves/megaman_zero_usa.sav";  // game.toml [save].path
    // Extended-view aspect cycle (EXPERIMENTAL-tagged in the launcher, the
    // snesrecomp/psxrecomp widescreen convention): every width the runtime's
    // extended view supports, native first. The committed index maps to
    // --view-width; Fit retains the adaptive mod's existing live aspect.
    static const char* const kAspectLabels[] = {
        "3:2 (Native)", "9:5 (288 px)", "12:5 (384 px)", "6:2 (480 px)", "Fit to screen"
    };
    static const std::uint16_t kAspectWidths[] = { 240, 288, 384, 480, 0 };
    opts.launcher_aspect_labels      = kAspectLabels;
    opts.launcher_aspect_view_widths = kAspectWidths;
    opts.launcher_num_aspects        = 5;
    opts.launcher_default_aspect_index = 4;
}

} // namespace

namespace gbarecomp {
GameEntry game_entry() { return {configure, nullptr}; }
}
