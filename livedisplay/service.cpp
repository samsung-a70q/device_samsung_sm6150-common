/*
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#define LOG_TAG "vendor.lineage.livedisplay-service.samsung-sm6150"

#include <android-base/logging.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>

#include "AdaptiveBacklight.h"
#include "DisplayModes.h"
#include "SunlightEnhancement.h"

using ::aidl::vendor::lineage::livedisplay::AdaptiveBacklight;
using ::aidl::vendor::lineage::livedisplay::DisplayModes;
using ::aidl::vendor::lineage::livedisplay::SunlightEnhancement;

static void registerService(const std::shared_ptr<ndk::ICInterface>& service,
                            const std::string& descriptor) {
    const std::string instance = descriptor + "/default";
    binder_status_t status =
            AServiceManager_addService(service->asBinder().get(), instance.c_str());
    CHECK_EQ(status, STATUS_OK);
}

int main() {
    ABinderProcess_setThreadPoolMaxThreadCount(0);

    LOG(INFO) << "LiveDisplay HAL service is starting.";

    auto ab = ndk::SharedRefBase::make<AdaptiveBacklight>();
    if (ab->isSupported()) {
        registerService(ab, AdaptiveBacklight::descriptor);
    }

    auto dm = ndk::SharedRefBase::make<DisplayModes>();
    if (dm->isSupported()) {
        registerService(dm, DisplayModes::descriptor);
    }

    auto se = ndk::SharedRefBase::make<SunlightEnhancement>();
    if (se->isSupported()) {
        registerService(se, SunlightEnhancement::descriptor);
    }

    ABinderProcess_joinThreadPool();
    return EXIT_FAILURE;  // should not reach
}
