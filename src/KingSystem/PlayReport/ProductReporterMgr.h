#pragma once

#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>
#include "KingSystem/PlayReport/ProductReporter.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {

namespace act {
class PlayerLink;
}

class ProductReporter;

class ProductReporterMgr {
    SEAD_SINGLETON_DISPOSER(ProductReporterMgr)
    ProductReporterMgr() = default;
    virtual ~ProductReporterMgr();

public:
    void init(sead::Heap* heap);

    void calc();

    void reportDebug(const sead::SafeString& message, const sead::SafeString& data);

    bool auto0() const;
    PlayerTrackReporter* getPlayerTrackReporter() const;

    void setPlayerTrackWarpPending();
    void setPlayerTrackSaveLoadPending();
    void setPlayerTrackGameOverPending();

    ProductReporter* getReporter() const { return mReporter; }

    bool get30() const { return _30; }
    void set30(bool arg_30) { _30 = arg_30; }

private:
    ProductReporter* mReporter = nullptr;
    bool _30 = false;
    act::PlayerLink* mPlayerLink = nullptr;
};
KSYS_CHECK_SIZE_NX150(ProductReporterMgr, 0x40);

}  // namespace ksys
