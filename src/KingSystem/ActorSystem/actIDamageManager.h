#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace ksys::act {

class Actor;
class IDamageManager;

class DamageCallback {
public:
    virtual ~DamageCallback() {}
    virtual void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6);

    DamageCallback* mPrev;
    DamageCallback* mNext;
    IDamageManager* mDamageManager;
    u32 mEventId;
};

class IForcedDamage {
    SEAD_RTTI_BASE(IForcedDamage)

public:
    virtual ~IForcedDamage() = default;

    virtual void reset();
    virtual void combine(IForcedDamage* other);
};

class IDamageManager {
public:
    explicit IDamageManager(Actor* actor) : mActor(actor) {}

    SEAD_RTTI_BASE(IDamageManager)

    virtual ~IDamageManager() = default;

    virtual u32 getDamage() = 0;
    virtual s32 getField48() = 0;
    virtual s32 getMinShieldDmg() = 0;
    virtual s32 getDamageKind() = 0;
    virtual s32 getDamageReaction() = 0;
    virtual bool checkDamageFlags() = 0;
    virtual s32 getDamageCause() = 0;
    virtual void addDamageCallback(s32 eventId, DamageCallback* callback);
    virtual void removeDamageCallback(DamageCallback* callback);

    IForcedDamage* mPendingForcedDamage = nullptr;
    IForcedDamage* mCurrentForcedDamage = nullptr;

    Actor* mActor = nullptr;

    sead::Buffer<DamageCallback*> mCallbacks{};

    // Callback status flags?
    s32 mForcedDamageLock = 0;
    s8 mIsDamageDisabled = 0;
};

}  // namespace ksys::act
