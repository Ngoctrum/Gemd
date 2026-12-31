#!/usr/bin/env python3
"""
Quick build script for Liên Quân Mod Menu
Chạy script này để build APK tự động
"""

import os
import sys
import shutil
import subprocess
import time

class ModMenuBuilder:
    def __init__(self):
        self.project_dir = "LiênQuan_Mod_Menu"
        self.source_dir = "extracted_menu/QSG MEME LỎ/Android-Mod-Menu-master"
        
    def check_requirements(self):
        """Kiểm tra requirements"""
        print("=== Kiểm tra yêu cầu hệ thống ===")
        
        # Check Java
        try:
            result = subprocess.run(["java", "-version"], capture_output=True, text=True)
            if "version" in result.stderr or "version" in result.stdout:
                print("✅ Java OK")
            else:
                print("❌ Java not found")
                return False
        except:
            print("❌ Java not installed")
            return False
        
        # Check Android SDK (thông qua adb)
        try:
            result = subprocess.run(["adb", "--version"], capture_output=True, text=True)
            if "Android Debug Bridge" in result.stdout:
                print("✅ Android SDK OK")
            else:
                print("⚠️  Android SDK not found (adb missing)")
        except:
            print("⚠️  Android SDK not found (adb missing)")
        
        # Check NDK
        try:
            result = subprocess.run(["ndk-build", "--version"], capture_output=True, text=True)
            if "GNU Make" in result.stdout:
                print("✅ Android NDK OK")
                return True
            else:
                print("❌ Android NDK not found")
                return False
        except:
            print("❌ Android NDK not found")
            return False
        
        return True
    
    def setup_project(self):
        """Setup project structure"""
        print("\n=== Setup project ===")
        
        if not os.path.exists(self.source_dir):
            print(f"❌ Source directory not found: {self.source_dir}")
            print("Hãy giải nén file .zip trước")
            return False
        
        # Copy source to project directory
        if os.path.exists(self.project_dir):
            print(f"⚠️  Project directory exists, removing...")
            shutil.rmtree(self.project_dir)
        
        print(f"📁 Copying source from {self.source_dir} to {self.project_dir}")
        shutil.copytree(self.source_dir, self.project_dir)
        
        # Copy updated files
        updated_files = [
            ("GameOffsets.h", f"{self.project_dir}/app/src/main/jni/Includes/"),
            ("feature_list.txt", f"{self.project_dir}/"),
            ("aov_mod_menu.cpp", f"{self.project_dir}/app/src/main/jni/"),
        ]
        
        for src, dst in updated_files:
            if os.path.exists(src):
                shutil.copy(src, dst)
                print(f"📄 Copied {src} to {dst}")
        
        return True
    
    def update_main_cpp(self):
        """Update Main.cpp với offsets mới"""
        print("\n=== Updating Main.cpp ===")
        
        main_cpp_path = f"{self.project_dir}/app/src/main/jni/Main.cpp"
        if not os.path.exists(main_cpp_path):
            print(f"❌ Main.cpp not found: {main_cpp_path}")
            return False
        
        # Đọc Main.cpp
        with open(main_cpp_path, 'r', encoding='utf-8') as f:
            content = f.read()
        
        # Thêm include GameOffsets.h
        if "#include \"GameOffsets.h\"" not in content:
            # Tìm vị trí includes
            include_pos = content.find('#include "Includes/Macros.h"')
            if include_pos != -1:
                new_content = content[:include_pos] + '#include "GameOffsets.h"\n' + content[include_pos:]
                content = new_content
                print("✅ Added GameOffsets.h include")
        
        # Update feature list (đơn giản - cần manual update đầy đủ)
        print("⚠️  Need to manually update feature list in Main.cpp")
        print("   Xem file feature_list.txt để copy vào hàm GetFeatureList()")
        
        # Lưu backup và file mới
        shutil.copy(main_cpp_path, main_cpp_path + ".backup")
        
        with open(main_cpp_path + ".updated", 'w', encoding='utf-8') as f:
            f.write(content)
        
        print(f"✅ Created updated Main.cpp: {main_cpp_path}.updated")
        print(f"   Backup: {main_cpp_path}.backup")
        
        return True
    
    def build_native_lib(self):
        """Build native library với NDK"""
        print("\n=== Building native library ===")
        
        jni_dir = f"{self.project_dir}/app/src/main/jni"
        os.chdir(jni_dir)
        
        # Tạo Android.mk nếu chưa có
        android_mk = """LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)

LOCAL_MODULE    := native-lib
LOCAL_SRC_FILES := Main.cpp \\
                   KittyMemory/KittyMemory.cpp \\
                   KittyMemory/KittyUtils.cpp \\
                   KittyMemory/MemoryBackup.cpp \\
                   KittyMemory/MemoryPatch.cpp \\
                   And64InlineHook/And64InlineHook.cpp \\
                   Login.cpp

LOCAL_C_INCLUDES := $(LOCAL_PATH)/Includes \\
                    $(LOCAL_PATH)/KittyMemory \\
                    $(LOCAL_PATH)/And64InlineHook \\
                    $(LOCAL_PATH)/Menu \\
                    $(LOCAL_PATH)/Unity

LOCAL_CFLAGS    := -DANDROID -fexceptions -frtti
LOCAL_LDLIBS    := -llog -landroid -lEGL -lGLESv2

include $(BUILD_SHARED_LIBRARY)
"""
        
        with open("Android.mk", 'w') as f:
            f.write(android_mk)
        
        # Tạo Application.mk
        app_mk = """APP_ABI := arm64-v8a armeabi-v7a
APP_PLATFORM := android-21
APP_STL := c++_shared
APP_CPPFLAGS := -std=c++17 -fexceptions -frtti
"""
        
        with open("Application.mk", 'w') as f:
            f.write(app_mk)
        
        # Build với NDK
        print("🏗️  Running ndk-build...")
        try:
            result = subprocess.run(
                ["ndk-build", "NDK_PROJECT_PATH=.", "NDK_APPLICATION_MK=Application.mk", "APP_BUILD_SCRIPT=Android.mk"],
                capture_output=True,
                text=True
            )
            
            if result.returncode == 0:
                print("✅ Native library built successfully")
                print(result.stdout[-500:])  # Print last 500 chars
            else:
                print("❌ Native build failed")
                print("STDOUT:", result.stdout)
                print("STDERR:", result.stderr)
                return False
                
        except Exception as e:
            print(f"❌ Error running ndk-build: {e}")
            return False
        
        os.chdir("../../../../")
        return True
    
    def build_apk(self):
        """Build APK với Gradle"""
        print("\n=== Building APK ===")
        
        os.chdir(self.project_dir)
        
        # Chạy gradlew
        print("🏗️  Running ./gradlew assembleDebug...")
        
        try:
            # Clean trước
            subprocess.run(["./gradlew", "clean"], capture_output=True, text=True)
            
            # Build debug APK
            result = subprocess.run(
                ["./gradlew", "assembleDebug"],
                capture_output=True,
                text=True
            )
            
            if result.returncode == 0:
                print("✅ APK built successfully!")
                
                # Tìm APK file
                apk_path = "app/build/outputs/apk/debug/app-debug.apk"
                if os.path.exists(apk_path):
                    size = os.path.getsize(apk_path) / (1024 * 1024)
                    print(f"📦 APK: {apk_path}")
                    print(f"📏 Size: {size:.2f} MB")
                    
                    # Copy APK ra ngoài
                    shutil.copy(apk_path, "../LiênQuan_Mod_Menu.apk")
                    print(f"📋 Copied to: ../LiênQuan_Mod_Menu.apk")
                    
                    return True
                else:
                    print("❌ APK file not found")
                    return False
            else:
                print("❌ Gradle build failed")
                print("STDOUT:", result.stdout[-1000:])
                print("STDERR:", result.stderr[-1000:])
                return False
                
        except Exception as e:
            print(f"❌ Error running Gradle: {e}")
            return False
        
        finally:
            os.chdir("..")
    
    def create_install_script(self):
        """Tạo script cài đặt"""
        print("\n=== Creating install script ===")
        
        script = """#!/bin/bash
# install_mod.sh - Cài đặt Liên Quân Mod Menu

echo "=== LIÊN QUÂN MOD MENU INSTALLER ==="

APK_FILE="LiênQuan_Mod_Menu.apk"

# 1. Kiểm tra APK
if [ ! -f "$APK_FILE" ]; then
    echo "❌ APK file not found: $APK_FILE"
    exit 1
fi

echo "📦 APK: $APK_FILE"
echo "📏 Size: $(du -h $APK_FILE | cut -f1)"

# 2. Kiểm tra device
echo "📱 Checking device..."
DEVICES=$(adb devices | grep -v "List" | grep "device$" | wc -l)

if [ "$DEVICES" -eq 0 ]; then
    echo "❌ No Android device found"
    echo "   Hãy bật USB Debugging trên phone"
    echo "   Settings → Developer Options → USB Debugging"
    exit 1
fi

echo "✅ Device connected"

# 3. Cài đặt APK
echo "⚙️ Installing mod menu..."
adb install -r "$APK_FILE"

if [ $? -eq 0 ]; then
    echo "✅ Installation successful!"
    echo ""
    echo "=== HƯỚNG DẪN SỬ DỤNG ==="
    echo "1. Mở game Liên Quân"
    echo "2. Icon mod menu sẽ xuất hiện"
    echo "3. Chạm vào icon để mở menu"
    echo "4. Chọn chức năng muốn bật"
    echo ""
    echo "⚠️  Lưu ý:"
    echo "   - Cấp quyền Overlay nếu được hỏi"
    echo "   - Test trên server private trước"
    echo "   - Có thể bị ban nếu dùng trên server chính"
else
    echo "❌ Installation failed"
    echo "   Thử: adb install -r $APK_FILE"
fi
"""
        
        with open("install_mod.sh", 'w') as f:
            f.write(script)
        
        # Make executable
        os.chmod("install_mod.sh", 0o755)
        
        print("✅ Created install script: install_mod.sh")
        print("   Run: ./install_mod.sh")
        
        return True
    
    def run(self):
        """Main build process"""
        print("=" * 50)
        print("LIÊN QUÂN MOD MENU BUILDER")
        print("=" * 50)
        
        # Check requirements
        if not self.check_requirements():
            print("\n❌ System requirements not met")
            print("Cần cài đặt:")
            print("  - Java JDK 11+")
            print("  - Android SDK")
            print("  - Android NDK r21+")
            return False
        
        # Setup project
        if not self.setup_project():
            return False
        
        # Update Main.cpp
        if not self.update_main_cpp():
            print("⚠️  Continuing with original Main.cpp")
        
        # Build native lib
        if not self.build_native_lib():
            print("⚠️  Native build may have issues, continuing...")
        
        # Build APK
        if not self.build_apk():
            return False
        
        # Create install script
        self.create_install_script()
        
        print("\n" + "=" * 50)
        print("✅ BUILD HOÀN THÀNH!")
        print("=" * 50)
        print("\nĐể cài đặt:")
        print("1. Kết nối Android device qua USB")
        print("2. Bật USB Debugging trên phone")
        print("3. Chạy: ./install_mod.sh")
        print("\nFile đã tạo:")
        print("  📦 LiênQuan_Mod_Menu.apk - APK file")
        print("  📜 install_mod.sh - Install script")
        print("  📁 LiênQuan_Mod_Menu/ - Project source")
        
        return True

if __name__ == "__main__":
    builder = ModMenuBuilder()
    
    if len(sys.argv) > 1 and sys.argv[1] == "--quick":
        print("Quick build mode...")
        # Minimal build process
    else:
        success = builder.run()
        sys.exit(0 if success else 1)