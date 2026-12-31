# HƯỚNG DẪN BUILD LIÊN QUÂN MOD MENU

## 📋 YÊU CẦU HỆ THỐNG

### 1. Phần mềm cần cài:
```bash
# Android Studio (latest)
# Android NDK r21+ (r25 recommended)
# Java JDK 11+
# Python 3.8+ (cho build script)
# Git (optional)
```

### 2. Disk space: ít nhất 10GB

## 🚀 BUILD TỰ ĐỘNG VỚI SCRIPT

### Script build tự động (build.sh):
```bash
#!/bin/bash
# build.sh - Auto build script for Liên Quân Mod Menu

echo "=== BUILD LIÊN QUÂN MOD MENU ==="

# 1. Clean project
echo "[1/6] Cleaning project..."
./gradlew clean

# 2. Build native library (C++)
echo "[2/6] Building native library..."
cd app/src/main/jni
ndk-build NDK_PROJECT_PATH=. NDK_APPLICATION_MK=Application.mk APP_BUILD_SCRIPT=Android.mk
cd ../../../..

# 3. Update offsets từ dump.cs (nếu có)
echo "[3/6] Updating offsets..."
if [ -f "dump.cs" ]; then
    python3 update_offsets.py
    cp GameOffsets.h app/src/main/jni/Includes/
fi

# 4. Build APK debug
echo "[4/6] Building debug APK..."
./gradlew assembleDebug

# 5. Sign APK (nếu có keystore)
echo "[5/6] Signing APK..."
if [ -f "keystore.jks" ]; then
    jarsigner -verbose -sigalg SHA1withRSA -digestalg SHA1 \
        -keystore keystore.jks \
        app/build/outputs/apk/debug/app-debug.apk \
        alias_name
fi

# 6. Output info
echo "[6/6] Build completed!"
APK_PATH="app/build/outputs/apk/debug/app-debug.apk"
if [ -f "$APK_PATH" ]; then
    echo "APK: $APK_PATH"
    echo "Size: $(du -h $APK_PATH | cut -f1)"
else
    echo "ERROR: APK not found!"
    exit 1
fi
```

## 🔧 BUILD THỦ CÔNG TỪNG BƯỚC

### Bước 1: Chuẩn bị source code
```bash
# Copy source từ extracted_menu
cp -r extracted_menu/QSG\ MEME\ LỎ/Android-Mod-Menu-master/ LiênQuan_Mod_Menu
cd LiênQuan_Mod_Menu
```

### Bước 2: Cấu hình Android NDK
```bash
# Kiểm tra NDK
ndk-build --version

# Cấu hình local.properties
echo "sdk.dir=/path/to/android-sdk" > local.properties
echo "ndk.dir=/path/to/android-ndk" >> local.properties
```

### Bước 3: Update code với offsets mới
```bash
# Copy offsets mới
cp ../GameOffsets.h app/src/main/jni/Includes/

# Update Main.cpp với offsets mới
# Sửa file app/src/main/jni/Main.cpp:
# 1. Thay offsets cũ bằng offsets mới từ GameOffsets.h
# 2. Update feature list trong GetFeatureList()
```

### Bước 4: Build native library (C++)
```bash
cd app/src/main/jni

# Tạo/kiểm tra Android.mk
cat > Android.mk << 'EOF'
LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)

LOCAL_MODULE    := native-lib
LOCAL_SRC_FILES := Main.cpp \
                   KittyMemory/KittyMemory.cpp \
                   KittyMemory/KittyUtils.cpp \
                   KittyMemory/MemoryBackup.cpp \
                   KittyMemory/MemoryPatch.cpp \
                   And64InlineHook/And64InlineHook.cpp \
                   Login.cpp

LOCAL_C_INCLUDES := $(LOCAL_PATH)/Includes \
                    $(LOCAL_PATH)/KittyMemory \
                    $(LOCAL_PATH)/And64InlineHook \
                    $(LOCAL_PATH)/Menu \
                    $(LOCAL_PATH)/Unity

LOCAL_CFLAGS    := -DANDROID -fexceptions -frtti
LOCAL_LDLIBS    := -llog -landroid -lEGL -lGLESv2

include $(BUILD_SHARED_LIBRARY)
EOF

# Tạo Application.mk
cat > Application.mk << 'EOF'
APP_ABI := arm64-v8a armeabi-v7a
APP_PLATFORM := android-21
APP_STL := c++_shared
APP_CPPFLAGS := -std=c++17 -fexceptions -frtti
EOF

# Build
ndk-build NDK_PROJECT_PATH=. NDK_APPLICATION_MK=Application.mk APP_BUILD_SCRIPT=Android.mk

cd ../../../..
```

### Bước 5: Build APK với Gradle
```bash
# Build debug APK
./gradlew assembleDebug

# Hoặc build release (cần keystore)
./gradlew assembleRelease
```

### Bước 6: Sign APK
```bash
# Tạo keystore nếu chưa có
keytool -genkey -v -keystore my-release-key.jks \
    -keyalg RSA -keysize 2048 -validity 10000 \
    -alias my-alias

# Sign APK
jarsigner -verbose -sigalg SHA1withRSA -digestalg SHA1 \
    -keystore my-release-key.jks \
    app/build/outputs/apk/debug/app-debug.apk \
    my-alias

# Optimize (zipalign)
zipalign -v 4 app/build/outputs/apk/debug/app-debug.apk app-debug-aligned.apk
```

## 📱 CÀI ĐẶT & TEST

### Cài đặt trên device:
```bash
# Enable USB debugging trên phone
# Kiểm tra device
adb devices

# Cài đặt APK
adb install app-debug-aligned.apk

# Hoặc nếu đã cài, reinstall
adb install -r app-debug-aligned.apk
```

### Check logcat cho debug:
```bash
adb logcat -s "Mod_Menu:*" "AOV_MOD:*" *:E
```

## ⚙️ CẤU HÌNH GRADLE

### build.gradle (app level):
```gradle
android {
    compileSdkVersion 33
    buildToolsVersion "33.0.0"
    
    defaultConfig {
        applicationId "com.android.support"
        minSdkVersion 21
        targetSdkVersion 33
        versionCode 1
        versionName "2.0"
        
        ndk {
            abiFilters "arm64-v8a", "armeabi-v7a"
        }
        
        externalNativeBuild {
            cmake {
                cppFlags "-std=c++17 -fexceptions -frtti"
                arguments "-DANDROID_STL=c++_shared"
            }
        }
    }
    
    buildTypes {
        debug {
            debuggable true
            minifyEnabled false
            proguardFiles getDefaultProguardFile('proguard-android.txt'), 'proguard-rules.pro'
        }
        release {
            minifyEnabled false
            proguardFiles getDefaultProguardFile('proguard-android.txt'), 'proguard-rules.pro'
            signingConfig signingConfigs.release
        }
    }
    
    externalNativeBuild {
        cmake {
            path "src/main/jni/CMakeLists.txt"
            version "3.22.1"
        }
    }
    
    ndkVersion "25.1.8937393"
}

dependencies {
    implementation fileTree(dir: 'libs', include: ['*.jar'])
    implementation 'androidx.appcompat:appcompat:1.6.1'
    implementation 'com.google.android.material:material:1.9.0'
}
```

## 🐛 TROUBLESHOOTING BUILD

### Lỗi NDK không tìm thấy:
```bash
export ANDROID_NDK_HOME=/path/to/android-ndk
export PATH=$ANDROID_NDK_HOME:$PATH
```

### Lỗi missing abi:
```bash
# Thêm vào app/build.gradle
android {
    splits {
        abi {
            enable true
            reset()
            include 'arm64-v8a', 'armeabi-v7a'
            universalApk true
        }
    }
}
```

### Lỗi native library không load:
1. Check .so file có trong APK:
```bash
unzip -l app-debug.apk | grep .so
```

2. Check architecture compatibility
3. Check JNI function names match

### Lỗi compile C++:
```bash
# Tăng memory limit cho Gradle
org.gradle.jvmargs=-Xmx4096m -XX:MaxPermSize=1024m -XX:+HeapDumpOnOutOfMemoryError -Dfile.encoding=UTF-8
```

## 🎯 BUILD DOCKER (nếu không có Android Studio)

### Dockerfile:
```dockerfile
FROM ubuntu:22.04

# Install dependencies
RUN apt-get update && apt-get install -y \
    openjdk-11-jdk \
    android-sdk \
    android-ndk \
    git \
    wget \
    unzip \
    python3 \
    && rm -rf /var/lib/apt/lists/*

# Setup environment
ENV ANDROID_SDK_ROOT /usr/lib/android-sdk
ENV ANDROID_NDK_HOME /usr/lib/android-ndk
ENV JAVA_HOME /usr/lib/jvm/java-11-openjdk-amd64
ENV PATH $PATH:$ANDROID_SDK_ROOT/tools:$ANDROID_SDK_ROOT/platform-tools:$ANDROID_NDK_HOME

# Copy source
COPY . /app
WORKDIR /app

# Build command
CMD ["./gradlew", "assembleDebug"]
```

### Build với Docker:
```bash
docker build -t lienquan-mod-builder .
docker run -v $(pwd)/output:/app/build/outputs lienquan-mod-builder
```

## 📊 KIỂM TRA APK

### Kiểm tra APK sau build:
```bash
# Check APK info
aapt dump badging app-debug.apk

# Check permissions
aapt dump permissions app-debug.apk

# Check native libs
unzip -l app-debug.apk | grep lib

# Decompile (optional)
apktool d app-debug.apk -o decompiled
```

## 🔄 UPDATE & MAINTENANCE

### Khi game update:
1. Dump DLL mới → dump.cs
2. Chạy update_offsets.py
3. Update GameOffsets.h
4. Rebuild

### Auto-update script:
```python
#!/usr/bin/env python3
# auto_update.py
import os
import shutil

def update_project():
    # 1. Backup old offsets
    shutil.copy("app/src/main/jni/Includes/GameOffsets.h", "GameOffsets.h.backup")
    
    # 2. Generate new offsets from dump.cs
    os.system("python3 update_offsets.py")
    
    # 3. Update source files
    shutil.copy("GameOffsets.h", "app/src/main/jni/Includes/")
    
    # 4. Rebuild
    os.system("./gradlew clean assembleDebug")
    
    print("Update completed!")
```

## 📞 SUPPORT

Khi gặp lỗi build:
1. Check Android Studio version
2. Check NDK version compatibility
3. Check Gradle console output
4. Check device architecture

Contact: @QMODZzZ (Telegram)

---

**Với hướng dẫn này, bạn có thể build menu từ source code đã có. Cần cài đặt Android Studio và NDK trước khi build.**

**Output sẽ là file APK có thể cài đặt trên Android device.**
