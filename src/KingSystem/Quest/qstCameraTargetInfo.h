#pragma once

#include <container/seadPtrArray.h>
#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace al {
class ByamlIter;
}

namespace ksys::qst {

struct CameraTarget {
    virtual ~CameraTarget();
    bool enabled;
    sead::SafeString name;
};
KSYS_CHECK_SIZE_NX150(CameraTarget, 0x20);

struct CameraTargetInfo {
    CameraTargetInfo(sead::Heap* heap);
    virtual ~CameraTargetInfo();

    bool init(al::ByamlIter* iter, sead::BufferedSafeString* out_message);
    const CameraTarget* getTarget(int idx) const;
    void disableAllTargets();
    void enableAllTargets();

    sead::PtrArray<CameraTarget> targets;
    sead::Heap* heap;
};
KSYS_CHECK_SIZE_NX150(CameraTargetInfo, 0x20);

}  // namespace ksys::qst
