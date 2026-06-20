/*
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#include "AdaptiveBacklight.h"

#include <android-base/file.h>
#include <android-base/strings.h>

#include <fstream>

using ::android::base::ReadFileToString;
using ::android::base::Trim;
using ::android::base::WriteStringToFile;

namespace aidl {
namespace vendor {
namespace lineage {
namespace livedisplay {

static constexpr const char* kBacklightPath = "/sys/class/lcd/panel/alpm";

bool AdaptiveBacklight::isSupported() {
    std::fstream backlight(kBacklightPath, backlight.in | backlight.out);
    return backlight.good();
}

ndk::ScopedAStatus AdaptiveBacklight::getEnabled(bool* _aidl_return) {
    std::string tmp;
    int32_t contents = 0;

    if (ReadFileToString(kBacklightPath, &tmp)) {
        contents = std::stoi(Trim(tmp));
    }

    *_aidl_return = contents > 0;
    return ndk::ScopedAStatus::ok();
}

ndk::ScopedAStatus AdaptiveBacklight::setEnabled(bool enabled) {
    if (!WriteStringToFile(enabled ? "2" : "0", kBacklightPath, true)) {
        return ndk::ScopedAStatus::fromExceptionCode(EX_SERVICE_SPECIFIC);
    }

    return ndk::ScopedAStatus::ok();
}

}  // namespace livedisplay
}  // namespace lineage
}  // namespace vendor
}  // namespace aidl
