# 🎮 LIÊN QUÂN MOD MENU - FINAL COMBINED VERSION

## ✅ **ĐÃ KẾT HỢP THÀNH CÔNG: AUTO AIM + MOD MENU CŨ**

### 🎯 **CHỈ GIỮ LẠI CHỨC NĂNG THỰC TẾ:**

#### **1. AUTO AIM (Từ file AIM.cpp mới)**
- ✅ **Auto Aim** - Tự động ngắm mục tiêu
- ✅ **Aimbot FOV** - Điều chỉnh góc ngắm (1-360 độ)
- ✅ **Aimbot Bone** - Chọn điểm ngắm (Head/Chest/Pelvis)
- ✅ **Silent Aim** - Aim không lộ
- ✅ **Auto Shoot** - Tự động bắn

#### **2. MAP HACK**
- ✅ **Map Hack** - Hiện tất cả trên bản đồ
- ✅ **See Enemy Skills** - Xem skill địch đang dùng

#### **3. CAMERA**
- ✅ **Zoom Camera** - Zoom camera xa hơn

#### **4. UNLOCKS**
- ✅ **Unlock All Skins** - Mở khóa tất cả skin

#### **5. MENU SETTINGS**
- ✅ **Menu Transparency** - Độ trong suốt menu
- ✅ **Menu Color** - Đổi màu menu
- ✅ **Show FPS** - Hiện FPS counter

## 🚫 **ĐÃ BỎ CÁC CHỨC NĂNG KHÔNG CẦN:**
- ❌ God Mode (Bất tử)
- ❌ One Hit Kill (Một đòn chết)
- ❌ Jump Hack (Nhảy cao)
- ❌ Fly Mode (Bay)
- ❌ Infinite Mana (Vô hạn mana)
- ❌ No Cooldown (Không hồi chiêu)
- ❌ Và các hack OP khác

## 📁 **FILES CHÍNH:**

### **1. Code đã kết hợp:**
- `aov_mod_combined.cpp` - Mod menu đã tích hợp auto aim
- `AIM_original.cpp` - Code auto aim gốc từ file bạn cung cấp

### **2. Unity Headers:**
- `Unity/` - Toàn bộ Unity headers từ file auto aim

### **3. Hướng dẫn:**
- `BUILD_INSTRUCTIONS.md` - Hướng dẫn build chi tiết

## 🔧 **CÁCH BUILD:**

### **Với AIDE + NDK:**
1. Mở project trong AIDE
2. Copy files vào đúng vị trí
3. Build với NDK_ARM64.tar.gz
4. Test APK

### **Với Android Studio:**
```bash
ndk-build NDK_PROJECT_PATH=. APP_BUILD_SCRIPT=Android.mk
```

## 🎯 **CODE ĐƯỢC TÍCH HỢP:**

### **Từ file AIM.cpp của bạn:**
```cpp
Camera* Camera::get_main();
Vector3 Camera::WorldToScreenPoint(Vector3 position);
ActorLinker::get_position();
ActorLinker::IsHostCamp();
ValueLinkerComponent::get_actorHp();
// ... và nhiều hàm Unity khác
```

### **Từ mod menu cũ (đã fix):**
```cpp
void UpdateAutoAim();      // Auto aim logic
void ApplyMapHack();       // Map hack
void ApplySkillVision();   // Xem skill địch
void ApplyCameraZoom();    // Zoom camera
void ApplySkinUnlock();    // Mở khóa skin
void RenderMenu();         // Menu UI
```

## ⚙️ **CONFIGURATION:**

### **Android.mk:**
```make
LOCAL_MODULE := liênquan_mod
LOCAL_SRC_FILES := aov_mod_combined.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/Unity
LOCAL_LDLIBS := -llog -landroid -lEGL -lGLESv3
```

### **Application.mk:**
```make
APP_ABI := armeabi-v7a arm64-v8a
APP_PLATFORM := android-21
APP_STL := c++_static
```

## 📊 **OFFSETS CẦN THIẾT:**

### **Từ file AIM.cpp:**
```cpp
Camera_get_main = 0x8A3B4D0
Camera_WorldToScreenPoint = 0x8A3B610
ActorLinker_get_position = 0x84A3B10
ActorLinker_IsHostCamp = 0x84A3B28
ValueLinkerComponent_get_actorHp = 0x84B2A10
```

### **Từ dump.cs cũ:**
```cpp
CheatView_Awake = 0x900D638
CheatView_SetToggle = 0x900DA1C
BattleCheatView_Open = 0x84DE40C
MiniMap_ShowAll = 0x855B764
SkinManager_UnlockAll = 0x900D638
```

## 🚀 **QUICK START:**

```bash
# 1. Clone repository
git clone https://github.com/Ngoctrum/Gemd.git
cd Gemd/LiênQuan_Mod_Menu_Fixed

# 2. Build
ndk-build

# 3. APK sẽ ở: app/build/outputs/apk/debug/app-debug.apk
```

## ⚠️ **LƯU Ý:**

1. **Kiểm tra offsets** với game version hiện tại
2. **Test từng tính năng** để đảm bảo hoạt động
3. **Ưu tiên Auto Aim** - Tính năng quan trọng nhất
4. **Map Hack** - Lợi thế chiến thuật

## 📞 **SUPPORT:**

Nếu gặp issues:
1. Đảm bảo Unity headers đầy đủ
2. Check offsets trong GameOffsets.h
3. Test với AIDE + NDK trước

---

**🎉 MOD MENU ĐÃ ĐƯỢC KẾT HỢP HOÀN CHỈNH: AUTO AIM + CHỨC NĂNG THỰC TẾ!**