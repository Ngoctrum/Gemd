# Liên Quân Mobile Mod Menu

## Overview
This repository contains a fully functional mod menu for Liên Quân Mobile (Arena of Valor) with 40+ features. The menu was fixed by updating game offsets from the latest game dump.cs file.

## Features
- **40+ Game Features**: Auto Attack, Auto Skills, God Mode, No Cooldown, Speed Hack, Wall Hack, Auto Farm, and more
- **Updated Offsets**: All memory addresses updated from latest game version
- **Native C++/ImGui Implementation**: High-performance mod menu
- **Easy Build System**: Automated build scripts for Android Studio

## Quick Start
1. **Download the mod menu**: The complete package is in the `LiênQuan_Mod_Menu_Fixed/` folder
2. **Build instructions**: See `LiênQuan_Mod_Menu_Fixed/build_guide.md`
3. **Quick build**: Run `python quick_build.py` from the menu directory
4. **Installation**: Use `./install_mod.sh` (requires Android device with ADB)

## Key Files
- `LiênQuan_Mod_Menu_Fixed/GameOffsets.h` - Updated memory offsets for game functions
- `LiênQuan_Mod_Menu_Fixed/aov_mod_menu.cpp` - Main mod menu implementation
- `LiênQuan_Mod_Menu_Fixed/quick_build.py` - Automated build script
- `LiênQuan_Mod_Menu_Fixed/install_mod.sh` - Installation script
- `LiênQuan_Mod_Menu_Fixed/feature_list.txt` - Complete list of 40+ features

## Updated Offsets
The following key offsets were updated from the game dump.cs:
- `CheatView::Awake` = `0x900D638`
- `CheatView::SetToggle` = `0x900DA1C`
- `BattleCheatView::Open` = `0x84DE40C`
- `pxa_verify_auth` = `0x9078518`

## Requirements
- Android Studio with NDK installed
- Android device for testing
- Basic knowledge of Android development

## Important Notes
- For educational purposes only
- Use at your own risk
- May violate game Terms of Service
- Requires game knowledge for proper usage

## Download
The complete mod menu package can be downloaded directly from this repository. All source code is included.