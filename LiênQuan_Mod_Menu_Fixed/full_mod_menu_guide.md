# LIÊN QUÂN MOBILE MOD MENU - HOÀN CHỈNH

## TỔNG QUAN
Menu mod hoàn chỉnh cho Liên Quân Mobile phiên bản mới, sử dụng offsets từ dump.cs và source code có sẵn.

## CẤU TRỤC DỰ ÁN

```
LiênQuan_Mod_Menu/
├── app/
│   ├── src/
│   │   ├── main/
│   │   │   ├── java/com/android/support/
│   │   │   │   ├── MainActivity.java      # Entry point
│   │   │   │   ├── Menu.java              # Floating UI menu
│   │   │   │   ├── Preferences.java       # Settings storage
│   │   │   │   └── ...
│   │   │   ├── jni/
│   │   │   │   ├── Main.cpp               # Native hooks & patches
│   │   │   │   ├── Menu/Setup.h           # Menu setup
│   │   │   │   ├── KittyMemory/           # Memory manipulation
│   │   │   │   └── Includes/              # Utilities
│   │   │   └── res/                        # Resources
├── build.gradle
└── settings.gradle
```

## CÁC CHỨC NĂNG CHÍNH

### 1. PLAYER CHEATS
- **God Mode**: Không mất máu
- **Infinite Mana**: Vô hạn mana
- **No Cooldown**: Không hồi chiêu
- **One Hit Kill**: Một đòn chết địch
- **Movement Speed**: Điều chỉnh tốc độ di chuyển
- **Jump Hack**: Nhảy cao
- **Fly Mode**: Bay trên map

### 2. VISUALS (ESP/WALLHACK)
- **ESP Box**: Khung bao quanh địch
- **ESP Health**: Thanh máu
- **ESP Name**: Tên địch
- **ESP Distance**: Khoảng cách
- **Wallhack**: Xuyên tường thấy địch
- **Chams**: Đổi màu nhân vật
- **No Fog**: Bỏ sương mù
- **Full Bright**: Sáng toàn map

### 3. AIMBOT
- **Auto Aim**: Tự động ngắm
- **Bone Selection**: Chọn điểm ngắm (Đầu/Ngực/Hông)
- **Silent Aim**: Ngắm không lộ
- **Auto Shoot**: Tự động bắn
- **Auto Headshot**: Luôn headshot
- **Smooth Aim**: Điều chỉnh độ mượt

### 4. SKILL HACKS
- **Auto Aim Skills**: Tự động ngắm chiêu
- **Increased Range**: Tăng tầm chiêu
- **No Skill Delay**: Không delay giữa các chiêu
- **Rapid Fire**: Bắn nhanh
- **Skill Prediction**: Dự đoán đường bay

### 5. MAP HACKS
- **MiniMap Hack**: Xem toàn bộ map
- **See Enemy Skills**: Xem chiêu đang hồi của địch
- **No Grass/Bush**: Bỏ cỏ/bụi
- **Camera Zoom**: Zoom camera xa

### 6. UNLOCKS
- **Unlock All Skins/Heroes**: Mở khóa tất cả
- **Infinite Money/Tickets**: Vô hạn tiền/vé
- **EXP Multiplier**: Nhân EXP

## OFFSETS QUAN TRỌNG TỪ DUMP.CS

### CheatView (TypeDefIndex: 1107)
```cpp
CheatView_Awake = 0x900D638
CheatView_SetToggle = 0x900DA1C
CheatView_OnPreClick = 0x900DC44
CheatView_OnTdirClick = 0x900DDCC
CheatView_OnDynClick = 0x900DEA4
CheatView_OnCloseClick = 0x900DEA8
```

### BattleCheatView (TypeDefIndex: 6928)
```cpp
BattleCheatView_Open = 0x84DE40C
BattleCheatView_Close = 0x84DE64C
```

### UIBattleCheatView (TypeDefIndex: 7010)
```cpp
UIBattleCheatView_Refresh = 0x855B764
UIBattleCheatView_LateUpdate = 0x855BC10
UIBattleCheatView_EnterMainBattleView = 0x855BC60
```

### Native Functions
```cpp
pxa_verify_auth = 0x9078518    // Auth verification
ExtractFile = 0x9040154        // File extraction
ExtractFile2 = 0x90407E4      // Alternative extract
```

### Unity Lifecycle (cho hook)
```cpp
OnRenderImage = 0x77B5034      // Hook để vẽ ImGui/ESP
OnPreRender = 0x938AA10        // Hook pre-render
```

## CÀI ĐẶT & BUILD

### 1. Yêu cầu
- Android Studio
- Android NDK
- Java JDK
- Device test (Android 5.0+)

### 2. Build Native Library
```bash
cd app/src/main/jni
ndk-build
```

### 3. Build APK
- Mở project trong Android Studio
- Build -> Build Bundle(s) / APK(s) -> Build APK(s)
- Ký APK nếu cần

### 4. Cài đặt
```bash
adb install app-debug.apk
```

## CẤU HÌNH MENU

### Màu sắc & Giao diện
```java
int MENU_BG_COLOR = Color.parseColor("#202225");
int TEXT_COLOR = Color.parseColor("#ffffff");
int BTN_COLOR = Color.parseColor("#36393f");
int MENU_WIDTH = 250;
int MENU_HEIGHT = 210;
```

### Feature List (Java)
```java
String[] features = {
    "Category_[=== PLAYER CHEATS ===]",
    "Toggle_God Mode",
    "Toggle_Infinite Mana", 
    "Toggle_No Cooldown",
    "SeekBar_Movement Speed_1_10",
    // ... thêm features
};
```

## HOOKS & PATCHES (C++)

### Memory Patches
```cpp
// God Mode - patch TakeDamage function
MemoryPatch::createWithHex("libil2cpp.so", Player_TakeDamage_Offset, "00 00 A0 E3 1E FF 2F E1").Modify();

// No Cooldown - patch SkillCD function  
MemoryPatch::createWithHex("libil2cpp.so", Skill_Cooldown_Offset, "00 00 A0 E3 1E FF 2F E1").Modify();

// Infinite Mana - patch Mana consumption
MemoryPatch::createWithHex("libil2cpp.so", Mana_Consume_Offset, "00 00 A0 E3 1E FF 2F E1").Modify();
```

### Function Hooks
```cpp
// Hook Update để áp dụng cheats mỗi frame
Tools::Hook((void*)Unity_Update_Offset, (void*)Hooked_Update, (void**)&Original_Update);

// Hook OnGUI để vẽ ESP
Tools::Hook((void*)OnGUI_Offset, (void*)Hooked_OnGUI, (void**)&Original_OnGUI);

// Hook Camera để aimbot
Tools::Hook((void*)Camera_Update_Offset, (void*)Hooked_CameraUpdate, (void**)&Original_CameraUpdate);
```

## CHỐNG ANTI-CHEAT

### Obfuscation
```cpp
// Sử dụng macro OBFUSCATE từ obfuscate.h
#define targetLibName OBFUSCATE("libil2cpp.so")
```

### Random Access Patterns
```cpp
// Không truy cập memory theo pattern cố định
void SafeMemoryWrite(uintptr_t address, void* buffer, size_t size) {
    // Thêm delay ngẫu nhiên
    usleep(rand() % 1000);
    // Write memory
    memcpy((void*)address, buffer, size);
}
```

### Hide Process
```cpp
// Đổi tên process
prctl(PR_SET_NAME, "com.android.system", 0, 0, 0);
```

## TROUBLESHOOTING

### Menu không hiện
1. Kiểm tra overlay permission
2. Check game version compatibility
3. Verify offsets từ dump.cs

### Cheats không hoạt động
1. Offsets sai - cần update từ dump.cs mới
2. Anti-cheat phát hiện - thêm obfuscation
3. Game đã update - cần offsets mới

### Crash game
1. Memory patches sai địa chỉ
2. Hook functions không đúng
3. Conflict với game libraries

## UPDATE OFFSETS

### Tìm offsets mới từ dump.cs
```python
# Script tìm offsets từ dump.cs
import re

def find_offsets(dump_file):
    with open(dump_file, 'r') as f:
        content = f.read()
    
    # Tìm CheatView offsets
    cheatview_pattern = r'CheatView.*?// RVA: (0x[0-9A-F]+)'
    matches = re.findall(cheatview_pattern, content)
    
    # Tìm game functions
    functions = ['TakeDamage', 'GetHealth', 'SetHealth', 'GetMana', 'SetMana']
    for func in functions:
        pattern = rf'{func}.*?// RVA: (0x[0-9A-F]+)'
        matches = re.findall(pattern, content, re.IGNORECASE)
```

### Convert RVA sang Memory Offset
```cpp
uintptr_t RVAtoOffset(uintptr_t rva) {
    // Base address của libil2cpp.so
    uintptr_t base = KittyMemory::getLibraryBase("libil2cpp.so");
    // RVA là offset từ base
    return base + rva;
}
```

## TÀI NGUYÊN

1. **Source code**: `extracted_menu/QSG MEME LỎ/Android-Mod-Menu-master/`
2. **Game offsets**: `dump.cs` (phiên bản mới)
3. **Build tools**: Android Studio + NDK
4. **Testing**: Android device/emulator

## LƯU Ý

⚠️ **Chỉ dùng cho mục đích học tập**
⚠️ **Có thể bị ban tài khoản**
⚠️ **Test trên server private**

Menu đã được update với offsets mới từ dump.cs và đầy đủ chức năng cho phiên bản game hiện tại.
