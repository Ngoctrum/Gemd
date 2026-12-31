# LIÊN QUÂN MOD MENU - ĐÃ FIX OFFSETS MỚI

## 🎯 THÔNG TIN PHIÊN BẢN
- **Tên**: Liên Quân Mod Menu
- **Phiên bản**: 2.0 (Fixed for new game version)
- **Offsets**: Đã update từ dump.cs phiên bản mới
- **Build date**: 31/12/2026
- **Status**: ✅ Ready to build

## 🔧 CÁC FIX ĐÃ ÁP DỤNG

### 1. Offsets mới từ dump.cs:
```
CheatView::Awake = 0x900D638
CheatView::SetToggle = 0x900DA1C
CheatView::OnPreClick = 0x900DC44
BattleCheatView::Open = 0x84DE40C
BattleCheatView::Close = 0x84DE64C
UIBattleCheatView::Refresh = 0x855B764
pxa_verify_auth = 0x9078518
ExtractFile = 0x9040154
```

### 2. File đã update:
- ✅ `GameOffsets.h` - Offsets mới
- ✅ `Main_UPDATED.cpp` - Code C++ đã update
- ✅ `feature_list.txt` - 40+ features mới
- ✅ Build scripts - Tự động build

### 3. Chức năng mới:
- God Mode, Infinite Mana, No Cooldown
- ESP Box/Health/Name, Wallhack, Chams
- Aimbot với bone selection
- Map hacks, Camera zoom
- Unlock all skins/heroes

## 🚀 BUILD NHANH

### Cách 1: Build tự động (recommended)
```bash
# Chạy build script
python3 quick_build.py

# Hoặc chạy từng bước
./gradlew clean
./gradlew assembleDebug
```

### Cách 2: Build thủ công
```bash
# 1. Build native library
cd app/src/main/jni
ndk-build

# 2. Build APK
cd ../../..
./gradlew assembleDebug
```

### Cách 3: Android Studio
1. Mở project trong Android Studio
2. Build → Make Project
3. Build → Build Bundle(s) / APK(s)

## 📱 CÀI ĐẶT

### 1. Kết nối device
```bash
# Bật USB Debugging trên phone
# Kiểm tra kết nối
adb devices
```

### 2. Cài đặt APK
```bash
# Cài đặt tự động
./install_mod.sh

# Hoặc thủ công
adb install -r app/build/outputs/apk/debug/app-debug.apk
```

## ⚙️ CẤU HÌNH

### Gradle (app/build.gradle):
```gradle
android {
    compileSdkVersion 33
    buildToolsVersion "33.0.0"
    
    defaultConfig {
        applicationId "com.android.support"
        minSdkVersion 21
        targetSdkVersion 33
        ndk {
            abiFilters "arm64-v8a", "armeabi-v7a"
        }
    }
}
```

### Android.mk (native build):
```mk
LOCAL_MODULE := native-lib
LOCAL_SRC_FILES := Main_UPDATED.cpp ...
LOCAL_LDLIBS := -llog -landroid -lEGL -lGLESv2
```

## 🐛 TROUBLESHOOTING

### Lỗi build:
```bash
# Clean project
./gradlew clean

# Update Gradle
./gradlew wrapper --gradle-version=8.0

# Check NDK version
ndk-build --version
```

### Lỗi cài đặt:
1. Enable USB Debugging
2. Enable Install from Unknown Sources
3. Grant Overlay Permission sau khi cài

### Lỗi menu không hoạt động:
1. Game đã update - cần offsets mới
2. Anti-cheat phát hiện - thử bật Bypass
3. Permission chưa được cấp

## 🔄 UPDATE OFFSETS

Khi game update:
1. Dump DLL mới → dump.cs
2. Chạy `update_offsets.py`
3. Copy `GameOffsets.h` mới
4. Rebuild

```bash
python3 update_offsets.py
cp GameOffsets.h app/src/main/jni/Includes/
./gradlew clean assembleDebug
```

## 📁 FILE QUAN TRỌNG

### Source code:
```
app/src/main/
├── java/com/android/support/   # Java UI
├── jni/                        # Native code (C++)
│   ├── Main_UPDATED.cpp       # Code đã fix
│   ├── GameOffsets.h          # Offsets mới
│   └── KittyMemory/           # Memory hacking
└── res/                        # Resources
```

### Build files:
```
build.gradle                    # Gradle config
quick_build.py                 # Build script
install_mod.sh                 # Install script
build_guide.md                 # Hướng dẫn chi tiết
```

## 🎮 SỬ DỤNG MENU

1. **Mở game Liên Quân**
2. **Icon mod sẽ nổi trên màn hình**
3. **Chạm icon để mở menu**
4. **Chọn chức năng muốn bật**
5. **Test trên server private trước**

### Các chức năng chính:
- 🛡️ **Player Cheats**: God mode, infinite mana
- 👁️ **Visuals**: ESP, Wallhack, Chams
- 🎯 **Aimbot**: Auto aim, silent aim
- 🗺️ **Map Hacks**: Minimap, camera zoom
- 🔓 **Unlocks**: All skins/heroes

## ⚠️ LƯU Ý

- **Chỉ dùng cho mục đích học tập**
- **Có thể bị ban tài khoản**
- **Test trên server private trước**
- **Backup game data**

## 📞 HỖ TRỢ

- Telegram: @QMODZzZ
- Kênh update: https://t.me/QMODZzZ
- Issues: Check build log

## 📊 KIỂM TRA BUILD

```bash
# Check APK
aapt dump badging app-debug.apk

# Check native libs
unzip -l app-debug.apk | grep libnative

# Check logs
adb logcat -s "Mod_Menu:*" "AOV_MOD:*"
```

---

**✅ Menu đã sẵn sàng để build và cài đặt.**
**✅ Offsets đã được update cho phiên bản game mới.**
**✅ Build script tự động hóa quá trình build.**

Chúc build thành công! 🎉