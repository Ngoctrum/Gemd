#!/bin/bash
# install_mod.sh - Cài đặt Liên Quân Mod Menu
# Chạy sau khi build APK thành công

echo "=== LIÊN QUÂN MOD MENU INSTALLER ==="
echo ""

# Kiểm tra APK
APK_FILE="LiênQuan_Mod_Menu.apk"
if [ ! -f "$APK_FILE" ]; then
    echo "❌ APK file not found: $APK_FILE"
    echo ""
    echo "Cần build APK trước:"
    echo "1. Cài Android Studio + NDK"
    echo "2. Chạy build script"
    echo "3. Build sẽ tạo file $APK_FILE"
    exit 1
fi

echo "📦 APK: $APK_FILE"
APK_SIZE=$(du -h "$APK_FILE" | cut -f1)
echo "📏 Size: $APK_SIZE"
echo ""

# Kiểm tra device
echo "📱 Đang kiểm tra Android device..."
DEVICE_COUNT=$(adb devices | grep -v "List" | grep "device$" | wc -l)

if [ "$DEVICE_COUNT" -eq 0 ]; then
    echo "❌ Không tìm thấy Android device"
    echo ""
    echo "CẦN THIẾT LẬP TRÊN PHONE:"
    echo "1. Vào Settings → About Phone"
    echo "2. Tap 'Build Number' 7 lần để mở Developer Options"
    echo "3. Vào Settings → Developer Options"
    echo "4. Bật 'USB Debugging'"
    echo "5. Kết nối phone với máy tính qua USB"
    echo "6. Chấp nhận 'Allow USB debugging' trên phone"
    echo ""
    echo "Sau đó chạy lại: ./install_mod.sh"
    exit 1
fi

echo "✅ Đã kết nối Android device"
echo ""

# Cài đặt APK
echo "⚙️ Đang cài đặt mod menu..."
echo ""

adb install -r "$APK_FILE"

if [ $? -eq 0 ]; then
    echo ""
    echo "🎉 ✅ CÀI ĐẶT THÀNH CÔNG!"
    echo ""
    echo "=== HƯỚNG DẪN SỬ DỤNG ==="
    echo ""
    echo "1. 📱 MỞ GAME LIÊN QUÂN"
    echo "   - Vào game như bình thường"
    echo ""
    echo "2. 🎮 THẤY ICON MOD MENU"
    echo "   - Icon hình bánh răng/cờ sẽ nổi trên màn hình"
    echo "   - Có thể di chuyển icon bằng cách kéo"
    echo ""
    echo "3. ⚙️ MỞ MENU"
    echo "   - Chạm vào icon để mở menu mod"
    echo "   - Menu sẽ hiện các chức năng cheats"
    echo ""
    echo "4. 🎯 BẬT CHỨC NĂNG"
    echo "   - God Mode: Bất tử"
    echo "   - Infinite Mana: Vô hạn mana"
    echo "   - No Cooldown: Không hồi chiêu"
    echo "   - ESP: Xem địch qua tường"
    echo "   - Aimbot: Tự động ngắm"
    echo ""
    echo "5. ⚠️ LƯU Ý QUAN TRỌNG"
    echo "   - Cấp quyền OVERLAY nếu được hỏi"
    echo "   - TEST TRÊN SERVER PRIVATE TRƯỚC"
    echo "   - CÓ THỂ BỊ BAN trên server chính"
    echo "   - Chỉ dùng cho mục đích học tập"
    echo ""
    echo "6. 🔧 TROUBLESHOOTING"
    echo "   - Menu không hiện: Cấp quyền Overlay"
    echo "   - Cheats không hoạt động: Game đã update"
    echo "   - Game crash: Offsets cần update"
    echo ""
    echo "📞 HỖ TRỢ: @QMODZzZ (Telegram)"
else
    echo ""
    echo "❌ CÀI ĐẶT THẤT BẠI"
    echo ""
    echo "Thử cách khác:"
    echo "1. Copy APK vào phone và cài thủ công"
    echo "2. Enable 'Install from unknown sources'"
    echo "3. Tìm file $APK_FILE và cài đặt"
    echo ""
    echo "Hoặc debug với:"
    echo "adb logcat | grep -i 'mod\|error\|fail'"
fi

echo ""
echo "=== THÔNG TIN MENU ==="
echo "Phiên bản: 2.0 (Updated)"
echo "Game: Liên Quân Mobile"
echo "Offsets: Đã update từ dump.cs mới"
echo "Chức năng: 40+ features"
echo "Build date: $(date)"