#include "KingSystem/PlayReport/ProductReporterMgr.h"
#include "KingSystem/PlayReport/ProductReporter.h"

namespace ksys {

SEAD_SINGLETON_DISPOSER_IMPL(ProductReporterMgr)

ProductReporterMgr::~ProductReporterMgr() {
    if (mReporter)
        delete mReporter;
}

void ProductReporterMgr::calc() {
    if (!_30 && mReporter)
        mReporter->calc();
}

void ProductReporterMgr::reportDebug(const sead::SafeString& message,
                                     const sead::SafeString& data) {
    // Stubbed in release builds
}

bool ProductReporterMgr::auto0() const {
    return true;
}

PlayerTrackReporter* ProductReporterMgr::getPlayerTrackReporter() const {
    if (!mReporter)
        return nullptr;
    return mReporter->getPlayerTrackReporter();
}

void ProductReporterMgr::setPlayerTrackWarpPending() {
    if (auto* reporter = getPlayerTrackReporter())
        reporter->mWarpPending = true;
}

void ProductReporterMgr::setPlayerTrackSaveLoadPending() {
    if (auto* reporter = getPlayerTrackReporter())
        reporter->mSaveLoadPending = true;
}

void ProductReporterMgr::setPlayerTrackGameOverPending() {
    if (auto* reporter = getPlayerTrackReporter())
        reporter->mGameOverPending = true;
}

}  // namespace ksys
