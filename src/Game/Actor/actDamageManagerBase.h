#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <heap/seadExpHeap.h>
#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/DamageInfoMgr.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Framework/frmBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}  // namespace ksys

namespace ksys::act {
class Actor;
class ActorParam;
}  // namespace ksys::act

namespace uking::act {

/// Damage that game code inflicts directly, as opposed to damage from an attack, impact or fall.
class ForcedDamage : public ksys::act::IForcedDamage {
    SEAD_RTTI_OVERRIDE(ForcedDamage, ksys::act::IForcedDamage)

public:
    ~ForcedDamage() override { ; }

    void reset() override;

    void combine(ksys::act::IForcedDamage* other) override;

    u32 mDamage = 0;
    u32 mField_C = 0;
    s32 mMinShieldDmg = 0;
    s32 mDamageKind = -1;
    s32 mDamageReaction = -1;
};
KSYS_CHECK_SIZE_NX150(ForcedDamage, 0x20);

inline void ForcedDamage::reset() {
    mDamage = 0;
    mField_C = 0;
    mMinShieldDmg = 0;
    mDamageKind = -1;
    mDamageReaction = -1;
}

// FIXME: Unknown base 2. Helper functions maybe? Might also contain some of the fields from
// DamageManagerBase.
class DamageManagerBase_UnknownBase2 {
public:
    virtual ~DamageManagerBase_UnknownBase2() = default;
};

class DamageManagerBase : public ksys::act::IDamageManager, public DamageManagerBase_UnknownBase2 {
public:
    explicit DamageManagerBase(ksys::act::Actor* actor);
    ~DamageManagerBase() override = default;

    SEAD_RTTI_OVERRIDE(DamageManagerBase, ksys::act::IDamageManager)

    u32 getDamage() override;
    s32 getField48() override { return mField_48; }
    s32 getMinShieldDmg() override { return mMinShieldDmg; }
    s32 getDamageKind() override { return mDamageKind; }
    s32 getDamageReaction() override { return mDamageReaction; }
    bool checkDamageFlags() override { return false; }
    s32 getDamageCause() override { return mDamageCause; }
    virtual f32 getStasisBlowPowerRatio() { return 0.0f; }
    virtual bool getStasisImpulse(sead::Vector3f* impulse) { return false; }
    virtual bool applyDamage(s32& life);
    virtual bool handleMessage(const ksys::Message&) { return false; }
    virtual void accumulateStasisImpulse() {}
    virtual s32 getNumCallbacks();
    virtual bool initCallbacks(sead::Heap* heap);

    // m20 (FIXME: incomplete)
    virtual void resetDamage();

    virtual void preDelete2() {}
    virtual void calcDamage() {}
    virtual bool allocForcedDamage(sead::Heap* heap);
    virtual void preDelete1();
    virtual s64 m25() { return 0; }
    virtual s64 m26() { return 0; }
    virtual s32 getPosition() { return 0; }
    virtual bool getDamageDir(sead::Vector3f* dir) { return false; }

    //(FIXME: incomplete)
    virtual bool getDirFromAttacker(sead::Vector3f* dir);

    // (FIXME: incomplete)
    virtual bool getKnockbackDir(sead::Vector3f* dir);

    virtual bool getHitDirection(sead::Vector3f* dir) { return false; }
    virtual s32 getDamageImpulse() { return 0; }
    virtual s64 getAttackOtherMaterialMask() { return 0; }
    virtual s64 getAttackSelfMaterialMask() { return 0; }
    virtual bool getAttackerMtx(sead::Matrix34f* mtx) { return false; }

    // FIXME: incomplete. Return dummy Base Proc Link
    virtual ksys::frm::BaseProcLink* getAttacker();

    // FIXME: incomplete. Same as getAttacker, but return different Actor ProcLink I assume.
    virtual s64 getDamageSourceProcLink();

    virtual s32 isDamageRigidBody() { return 0; }

    // FIXME: Incomplete. Call isSlowTimeOrPlayerSlowStartInterval
    virtual bool isSlowTime();

    virtual s32 getAttackDirType() { return 0; }
    virtual s32 getAttackInfoFlagFC() { return 0; }
    virtual s32 isReactionEffectDisabled() { return 0; }
    virtual void applyAttackGuardedReaction() {}
    virtual bool canTakeDamage();
    virtual void applyRequestedDamage() {}
    virtual void getForcedDamage(u32* a2, u32* a3, u32* a4, u32* a5, u32* a6);
    virtual bool addDamage(s64 a2, s32 damage, s32 df48, s32 minShieldDmg, s32 f50, s32 f54,
                           s32 f40);
    virtual void onApplyDamage() {}

    virtual s32 getDamageReactionColumn(s32 damageKind);

    void clearCallbacksAndResetDamage();
    void resetDamageInfo();
    void callDamageCallbacks(u32 a2, u32* a3, s32* a4, u32* a5, u32* a6, u32* a7, u64 a8);
    s64 calcMaybe();

    inline void tryBuffDamage(s32& damage);
    inline void tryApplyDamageRecovery(s32& damage);

private:
    s32 mImpactSize = 0;
    s32 mDamage = 0;
    s32 mField_48 = 0;
    s32 mMinShieldDmg = 0;
    s32 mDamageKind = -1;
    s32 mDamageReaction = -1;
    s32 mDamageCause = 0;
    s32 mDamageType = 0;
    s32 mDamageReactionTableIndex = -1;
    u8 mReactionOverrideFlags = 0;
    bool mIsOwnedByPlayer;
};
KSYS_CHECK_SIZE_NX150(DamageManagerBase, 0x68);

}  // namespace uking::act
