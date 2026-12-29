#define LOG_TAG "android.hardware.sensors@1.0-service"

#include <android/hardware/sensors/1.0/ISensors.h>
#include <hidl/LegacySupport.h>

using android::hardware::defaultPassthroughServiceImplementation;
using android::hardware::sensors::V1_0::ISensors;

int main() {
    // Sensors 1.0 HIDL needs >1 binder thread because poll() blocks one thread
    // indefinitely while activate()/batch()/flush() run concurrently.
    return defaultPassthroughServiceImplementation<ISensors>(10);
}
