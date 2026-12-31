# File Structure

## Root Files
- `README.md` - Main project overview
- `OFFSETS_SUMMARY.md` - Game offset analysis
- `FILE_STRUCTURE.md` - This file

## Mod Menu Package (`LiênQuan_Mod_Menu_Fixed/`)
### Core Files
- `GameOffsets.h` - Updated memory addresses ⭐
- `aov_mod_menu.cpp` - Main mod menu implementation ⭐
- `update_menu.cpp` - Additional menu features
- `quick_build.py` - Automated build script ⭐
- `install_mod.sh` - Installation script ⭐
- `feature_list.txt` - List of 40+ features ⭐

### Documentation
- `build_guide.md` - Complete build instructions
- `full_mod_menu_guide.md` - Detailed feature guide
- `README_FIXED.md` - Package-specific README
- `README.md` - Original README

### Build System
- `build.gradle` - Gradle build configuration
- `settings.gradle` - Project settings
- `gradle.properties` - Gradle properties
- `gradlew` / `gradlew.bat` - Gradle wrapper scripts
- `.gitignore` - Git ignore rules

### Android Project Structure
- `app/src/main/jni/` - Native C++ code
  - `And64InlineHook/` - Function hooking library
  - `Substrate/` - Substrate hooking framework
  - `Includes/` - Header files
  - `Unity/` - Unity engine headers
- `app/src/main/java/` - Java wrapper code
- `app/build.gradle` - App build configuration

## Analysis Scripts (from original work)
- `analyze.py` - Initial dump.cs analysis
- `deep_analyze.py` - Deep offset analysis
- `find_offsets.py` - Offset extraction
- `find_hook_targets.py` - Hook target finding
- `update_offsets.py` - Offset updating

## Quick Start
1. Go to `LiênQuan_Mod_Menu_Fixed/` directory
2. Read `build_guide.md` for requirements
3. Run `python quick_build.py` to build
4. Use `./install_mod.sh` to install on device

## Key Files for Modification
- `GameOffsets.h` - Update when game updates
- `aov_mod_menu.cpp` - Add new features here
- `feature_list.txt` - Update feature documentation