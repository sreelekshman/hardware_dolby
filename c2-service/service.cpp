/*
 * SPDX-FileCopyrightText: The Android Open Source Project
 * SPDX-License-Identifier: Apache-2.0
 */

#define LOG_TAG SERVICE_NAME

#include <signal.h>

#include <binder/ProcessState.h>
#include <codec2/hidl/1.0/ComponentStore.h>
#include <hidl/HidlTransportSupport.h>
#include <log/log.h>

namespace android {
// Exported by the Dolby store library the service is linked against.
std::shared_ptr<C2ComponentStore> GetCodec2DolbyComponentStore();
}  // namespace android

using android::sp;
using android::hardware::media::c2::V1_0::IComponentStore;
using android::hardware::media::c2::V1_0::utils::ComponentStore;

int main() {
    ALOGD(SERVICE_NAME " starting...");

    signal(SIGPIPE, SIG_IGN);

    android::ProcessState::initWithDriver(BINDER_DRIVER);
    android::ProcessState::self()->startThreadPool();
    android::hardware::configureRpcThreadpool(8, true /* callerWillJoin */);

    // The Dolby services used to be prebuilts sized for an older
    // ComponentStore, which wrote past their allocation. Build it here.
    ALOGD("Instantiating Dolby Codec2's IComponentStore service...");
    sp<IComponentStore> store = new ComponentStore(android::GetCodec2DolbyComponentStore());
    if (store == nullptr) {
        ALOGE("Cannot create Dolby Codec2's IComponentStore service.");
    } else if (store->registerAsService(STORE_INSTANCE) != android::OK) {
        ALOGE("Cannot register Dolby Codec2's IComponentStore service.");
    } else {
        ALOGI("Dolby Codec2's IComponentStore service created.");
    }

    android::hardware::joinRpcThreadpool();
    return 0;
}
