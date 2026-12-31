# 🛠️ Hướng Dẫn Build APK Đơn Giản

## 📋 Yêu Cầu Trước Khi Build
1. **Android Studio** (bản mới nhất) - [Download](https://developer.android.com/studio)
2. **Android NDK** (cài qua Android Studio SDK Manager)
3. **Java JDK 8+**

## 🚀 Các Bước Build APK

### Bước 1: Mở Project trong Android Studio
1. Mở Android Studio
2. Chọn **Open Existing Project**
3. Chọn thư mục `LiênQuan_Mod_Menu_Fixed`

### Bước 2: Cấu hình NDK
1. Vào **File → Project Structure**
2. Chọn **SDK Location**
3. Ở **Android NDK location**, chọn đường dẫn NDK (thường: `C:\Users\[user]\AppData\Local\Android\Sdk\ndk\[version]`)

### Bước 3: Đồng bộ Gradle
1. Android Studio sẽ tự động đồng bộ Gradle
2. Nếu có lỗi, chọn **File → Sync Project with Gradle Files**

### Bước 4: Build APK
**Cách 1: Build qua menu**
1. **Build → Build Bundle(s) / APK(s) → Build APK(s)**
2. Chờ build hoàn tất (3-5 phút)
3. APK sẽ ở: `app/build/outputs/apk/debug/app-debug.apk`

**Cách 2: Build bằng terminal**
```bash
cd LiênQuan_Mod_Menu_Fixed
./gradlew assembleDebug
```

### Bước 5: Ký APK (nếu cần)
```bash
# Tạo keystore (chỉ cần làm 1 lần)
keytool -genkey -v -keystore my-release-key.jks -keyalg RSA -keysize 2048 -validity 10000 -alias my-alias

# Ký APK
jarsigner -verbose -sigalg SHA1withRSA -digestalg SHA1 -keystore my-release-key.jks app-debug.apk my-alias

# Tối ưu APK (zipalign)
zipalign -v 4 app-debug.apk app-signed.apk
```

## 🔧 Fix Lỗi Thường Gặp

### Lỗi 1: "NDK not configured"
- Vào **File → Project Structure → SDK Location**
- Chọn đường dẫn NDK chính xác
- Hoặc cài NDK qua SDK Manager

### Lỗi 2: "Gradle sync failed"
- Mở file `build.gradle` (Module: app)
- Kiểm tra `compileSdkVersion` và `buildToolsVersion`
- Cập nhật phiên bản phù hợp

### Lỗi 3: "Native library not found"
- Đảm bảo NDK đã cài đầy đủ
- Check file `CMakeLists.txt` hoặc `Android.mk`

## 📱 Cài Đặt APK
```bash
# Kết nối điện thoại qua USB
adb devices  # Kiểm tra kết nối
adb install app-debug.apk  # Cài đặt
```

## ⚡ Build Nhanh (Dành cho Developer)
1. Sử dụng script `quick_build.py` (cần cấu hình môi trường)
2. Hoặc dùng `install_mod.sh` để build và cài đặt tự động

## 📞 Hỗ Trợ
Nếu gặp vấn đề:
1. Kiểm tra log trong **Build Output**
2. Xem file `build_guide.md` chi tiết hơn
3. Đảm bảo đã cài đủ Android SDK + NDK

## ✅ File APK Đã Build Sẵn
Project này chưa có APK build sẵn do cần môi trường Android cụ thể. Bạn cần tự build theo hướng dẫn trên.