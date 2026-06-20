/*
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#define LOG_TAG "vendor.lineage.touch-service.sm6150"

#include <android-base/logging.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>

#include "TouchscreenGesture.h"

using ::aidl::vendor::lineage::touch::TouchscreenGesture;

int main() {
    ABinderProcess_setThreadPoolMaxThreadCount(0);

    LOG(INFO) << "Touch HAL service is starting.";

    auto touchscreenGesture = ndk::SharedRefBase::make<TouchscreenGesture>();

    if (touchscreenGesture->isSupported()) {
        const std::string instance = std::string() + TouchscreenGesture::descriptor + "/default";
        binder_status_t status =
                AServiceManager_addService(touchscreenGesture->asBinder().get(), instance.c_str());
        CHECK_EQ(status, STATUS_OK);
    }

    ABinderProcess_joinThreadPool();
    return EXIT_FAILURE;  // should not reach
}
