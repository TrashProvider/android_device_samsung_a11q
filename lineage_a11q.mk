# Copyright (C) 2025-2026 The LineageOS Project
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
# http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

# Inherit from those products, Most specific first.
$(call inherit-product, $(SRC_TARGET_DIR)/product/full_base_telephony.mk)
$(call inherit-product, $(SRC_TARGET_DIR)/product/non_ab_device.mk)
$(call inherit-product, $(SRC_TARGET_DIR)/product/core_64_bit.mk)

# Inherit from a11q device
$(call inherit-product, device/samsung/a11q/device.mk)

# Inherit some common Lineage / Lunaris stuff.
$(call inherit-product, vendor/lineage/config/common_full_phone.mk)

PRODUCT_CHARACTERISTICS := default

PRODUCT_DEVICE := a11q
PRODUCT_NAME := lineage_a11q
PRODUCT_BRAND := samsung
PRODUCT_MODEL := SM-A115F
PRODUCT_MANUFACTURER := samsung

PRODUCT_GMS_CLIENTID_BASE := android-samsung-ss

# Kernel 4.19 on Android 16 (FCM 5) skips strict VINTF kernel matrix checks
PRODUCT_OTA_ENFORCE_VINTF_KERNEL_REQUIREMENTS := false

# Lunaris AOSP configuration (SM-A115F: 3 GB RAM, 4.02 GiB super, keep blur enabled)
TARGET_ENABLE_BLUR := true
WITH_GMS := false
WITH_PIXEL_LAUNCHER := false
TARGET_CUSTOM_UDFPS := false
TARGET_SUPPORTS_QUICK_TAP := false
TARGET_SUPPORTED_REFRESH_RATES := 60
TARGET_BOOT_ANIMATION_RES := 720

PRODUCT_PRODUCT_PROPERTIES += \
    ro.lunaris.maintainer=nleloc

PRODUCT_BUILD_PROP_OVERRIDES += \
    BuildDesc="a11qnsxx-user 12 SP1A.210812.016 A115FXXS6CWK2 release-keys" \
    BuildFingerprint=samsung/a11qnsxx/a11q:12/SP1A.210812.016/A115FXXS6CWK2:user/release-keys \
    SystemDevice=a11q \
    SystemName=a11qnsxx
