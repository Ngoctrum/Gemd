LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)

LOCAL_MODULE := aov_mod
LOCAL_SRC_FILES := aov_mod_combined.cpp

# Unity headers từ auto aim file
LOCAL_C_INCLUDES := $(LOCAL_PATH)/app/src/main/jni/Unity

# Flags
LOCAL_CFLAGS := -O2 -std=c++17 -DIMGUI_IMPL_OPENGL_ES3
LOCAL_LDLIBS := -llog -landroid -lEGL -lGLESv3

include $(BUILD_SHARED_LIBRARY)