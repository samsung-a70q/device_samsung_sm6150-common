/*
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#include "SunlightEnhancement.h"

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

static constexpr const char* kBrightnessPath = "/sys/class/backlight/panel0-backlight/brightness";

bool SunlightEnhancement::isSupported() {
    std::fstream brightness(kBrightnessPath, brightness.in | brightness.out);
    return brightness.good();
}

ndk::ScopedAStatus SunlightEnhancement::getEnabled(bool* _aidl_return) {
    std::string brightness;
    ReadFileToString(kBrightnessPath, &brightness);
    *_aidl_return = Trim(brightness) == "365";
    return ndk::ScopedAStatus::ok();
}

ndk::ScopedAStatus SunlightEnhancement::setEnabled(bool enabled) {
    bool ok = true;
    if (enabled) {
        ReadFileToString(kBrightnessPath, &previous_brightness);
        ok = WriteStringToFile("365", kBrightnessPath, true);
    } else if (!previous_brightness.empty()) {
        ok = WriteStringToFile(previous_brightness, kBrightnessPath, true);
    }

    if (!ok) {
        return ndk::ScopedAStatus::fromExceptionCode(EX_SERVICE_SPECIFIC);
    }

    return ndk::ScopedAStatus::ok();
}

}  // namespace livedisplay
}  // namespace lineage
}  // namespace vendor
}  // namespace aidl
