#define LOG_TAG "camera.msm8953.wrapper"

#include <dlfcn.h>
#include <errno.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include <hardware/camera_common.h>
#include <hardware/hardware.h>
#include <log/log.h>

/*
 * Samsung/Huaqin's prebuilt 32-bit camera.msm8953.so inserts an extra
 * `get_cam_pos` function pointer right after `get_number_of_cameras`, shifting
 * all subsequent camera_module_t function pointers by +4 bytes so that
 * `set_torch_mode` lands at offset +152 where AOSP expects `init`.
 *
 * This thin wrapper loads the real proprietary library (`camera.msm8953.real.so`)
 * and re-exports its methods using the standard AOSP camera_module_t layout.
 */
typedef struct samsung_camera_module {
    hw_module_t common;
    int (*get_number_of_cameras)(void);
    int (*get_cam_pos)(void);
    int (*get_camera_info)(int camera_id, struct camera_info* info);
    int (*set_callbacks)(const camera_module_callbacks_t* callbacks);
    void (*get_vendor_tag_ops)(vendor_tag_ops_t* ops);
    int (*open_legacy)(const struct hw_module_t* module, const char* id,
                       uint32_t halVersion, struct hw_device_t** device);
    int (*set_torch_mode)(const char* camera_id, bool enabled);
    int (*init)(void);
} samsung_camera_module_t;

_Static_assert(offsetof(samsung_camera_module_t, get_number_of_cameras) == 128,
               "Unexpected hw_module_t size");
_Static_assert(offsetof(samsung_camera_module_t, get_camera_info) == 136,
               "Unexpected Samsung get_camera_info offset");
_Static_assert(offsetof(samsung_camera_module_t, open_legacy) == 148,
               "Unexpected Samsung open_legacy offset");
_Static_assert(offsetof(samsung_camera_module_t, set_torch_mode) == 152,
               "Unexpected Samsung set_torch_mode offset");

static void* g_real_handle = NULL;
static samsung_camera_module_t* g_real_hmi = NULL;

static int wrapper_open(const struct hw_module_t* module,
                        const char* id,
                        struct hw_device_t** device) {
    (void)module;
    if (!g_real_hmi || !g_real_hmi->common.methods || !g_real_hmi->common.methods->open) {
        ALOGE("Real camera HAL not loaded");
        return -ENODEV;
    }
    return g_real_hmi->common.methods->open(&g_real_hmi->common, id, device);
}

static int wrapper_open_legacy(const struct hw_module_t* module,
                               const char* id,
                               uint32_t halVersion,
                               struct hw_device_t** device) {
    (void)module;
    if (!g_real_hmi || !g_real_hmi->open_legacy) {
        return -ENOSYS;
    }
    return g_real_hmi->open_legacy(&g_real_hmi->common, id, halVersion, device);
}

static struct hw_module_methods_t g_wrapper_methods = {
    .open = wrapper_open,
};

camera_module_t HAL_MODULE_INFO_SYM = {
    .common = {
        .tag = HARDWARE_MODULE_TAG,
        .module_api_version = CAMERA_MODULE_API_VERSION_2_4,
        .hal_api_version = HARDWARE_HAL_API_VERSION,
        .id = CAMERA_HARDWARE_MODULE_ID,
        .name = "Samsung A11 Camera HAL Wrapper",
        .author = "a11q",
        .methods = &g_wrapper_methods,
        .dso = NULL,
        .reserved = {0},
    },
    .get_number_of_cameras = NULL,
    .get_camera_info = NULL,
    .set_callbacks = NULL,
    .get_vendor_tag_ops = NULL,
    .open_legacy = NULL,
    .set_torch_mode = NULL,
    .init = NULL,
    .reserved = {0},
};

__attribute__((constructor)) static void camera_wrapper_init(void) {
    g_real_handle = dlopen("camera.msm8953.real.so", RTLD_NOW);
    if (!g_real_handle) {
        g_real_handle = dlopen("/vendor/lib/camera.msm8953.real.so", RTLD_NOW);
    }
    if (!g_real_handle) {
        ALOGE("Failed to dlopen camera.msm8953.real.so: %s", dlerror());
        return;
    }

    g_real_hmi = (samsung_camera_module_t*)dlsym(g_real_handle, HAL_MODULE_INFO_SYM_AS_STR);
    if (!g_real_hmi) {
        ALOGE("Failed to find %s in camera.msm8953.real.so: %s",
              HAL_MODULE_INFO_SYM_AS_STR, dlerror());
        return;
    }

    HAL_MODULE_INFO_SYM.common = g_real_hmi->common;
    HAL_MODULE_INFO_SYM.common.methods = &g_wrapper_methods;
    HAL_MODULE_INFO_SYM.common.dso = NULL;

    HAL_MODULE_INFO_SYM.get_number_of_cameras = g_real_hmi->get_number_of_cameras;
    HAL_MODULE_INFO_SYM.get_camera_info = g_real_hmi->get_camera_info;
    HAL_MODULE_INFO_SYM.set_callbacks = g_real_hmi->set_callbacks;
    HAL_MODULE_INFO_SYM.get_vendor_tag_ops = g_real_hmi->get_vendor_tag_ops;
    HAL_MODULE_INFO_SYM.open_legacy = g_real_hmi->open_legacy ? wrapper_open_legacy : NULL;
    HAL_MODULE_INFO_SYM.set_torch_mode = g_real_hmi->set_torch_mode;
    HAL_MODULE_INFO_SYM.init = NULL;

    ALOGI("Loaded camera.msm8953.real.so (api=0x%x, open_legacy=%s, set_torch_mode=%s)",
          HAL_MODULE_INFO_SYM.common.module_api_version,
          g_real_hmi->open_legacy ? "yes" : "no",
          g_real_hmi->set_torch_mode ? "yes" : "no");
}
