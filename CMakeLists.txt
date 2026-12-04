cmake_minimum_required(VERSION 3.20)
project(MegaManZeroRecomp VERSION 0.0.14 LANGUAGES C CXX)
set(GBARECOMP_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/gbarecomp" CACHE PATH "Shared engine")
include("${GBARECOMP_ROOT}/cmake/GbaGame.cmake")
gbarecomp_add_game(MegaManZeroRecomp
    CONFIG game.toml DEBUG_PORT 19862 WINDOW_TITLE "MegaManZeroRecomp"
    BOXART recomp/launcher/boxart.tga
    SOURCES src/main.cpp src/mmz_extended_view.cpp src/mods/mmz_adaptive_view_plugin.cpp
    DEFINITIONS MMZ_VERSION="${PROJECT_VERSION}")
