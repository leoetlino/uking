#include "KingSystem/PlayReport/ProductReportMgr.h"
#include "KingSystem/PlayReport/ProductReporter.h"

namespace ksys {

SEAD_SINGLETON_DISPOSER_IMPL(ProductReportMgr)

ProductReportMgr::~ProductReportMgr() {
    if (mReporter)
        delete mReporter;
}

void ProductReportMgr::calc() {
    if (!_30 && mReporter)
        mReporter->calc();
}

void ProductReportMgr::reportDebug(const sead::SafeString& message, const sead::SafeString& data) {
    // Stubbed in release builds
}

bool ProductReportMgr::auto0() const {
    return true;
}

PlayerTrackReporter* ProductReportMgr::getPlayerTrackReporter() const {
    if (!mReporter)
        return nullptr;
    return mReporter->getPlayerTrackReporter();
}

void ProductReportMgr::setPlayerTrackWarpPending() {
    if (auto* reporter = getPlayerTrackReporter())
        reporter->mWarpPending = true;
}

void ProductReportMgr::setPlayerTrackSaveLoadPending() {
    if (auto* reporter = getPlayerTrackReporter())
        reporter->mSaveLoadPending = true;
}

void ProductReportMgr::setPlayerTrackGameOverPending() {
    if (auto* reporter = getPlayerTrackReporter())
        reporter->mGameOverPending = true;
}

}  // namespace ksys
