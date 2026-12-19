
#include "KingSystem/Quest/qstManager.h"
#include "KingSystem/Quest/qstCameraTargetInfo.h"
#include "KingSystem/Utils/HeapUtil.h"
#include "KingSystem/Utils/SafeDelete.h"

namespace ksys::qst {

SEAD_SINGLETON_DISPOSER_IMPL(Manager)

Manager::~Manager() {
    cleanUp();
    util::safeDeleteHeap(mHeap);
}

void Manager::init(sead::Heap* heap) {
    if (sDisable)
        return;

    mHeap = util::DualHeap::tryCreate(0x99999, "QuestHeap", heap, util::getDebugHeap(), 8,
                                      sead::Heap::cHeapDirection_Forward, true);
    cleanUp();

    _e4 = -0x51;
    mFlags = 0;
    _28 = _2c;
    _2c = 0;
    _30 = 0;
}

void Manager::cleanUp() {
    _44 = 0;
    _48.freeBuffer();
    mQuests.freeBuffer();
    mHandle.unloadAndResetUnitFlag20000();
}

bool Manager::isExemptFromAttentionOff(act::Actor* actor) const {
    for (int i = 0; i < mQuests.size(); ++i) {
        const auto* quest = mQuests[i];
        if (quest->isExemptFromAttentionOff(actor))
            return true;
    }
    return false;
}

// NON_MATCHING: leftovers from a stripped debug function
void Manager::acquireCurrentStepIndicatorActorLinks(act::Actor* actor) {
    if (actor == nullptr)
        return;

    for (int i = 0; i < mQuests.size(); ++i) {
        Quest* quest = mQuests[i];
        if (quest->_c != 2 && quest->isUnlocked())
            quest->acquireCurrentStepIndicatorActorLink(actor);
    }
}

bool Manager::acquireCurrentStepActorLinks(act::Actor* actor) const {
    auto end = mQuests.end();
    for (auto it = mQuests.begin(); it != end; ++it) {
        if (it->_c != 2 && it->isUnlocked() && !it->acquireCurrentStepActorLink(actor))
            return false;
    }
    return true;
}

// NON_MATCHING: loops are nonmatching
bool Manager::collectCameraTargets() {
    s32 size = mQuests.size();
    u32 data_count = 0;

    for (int i = 0; i < size; ++i) {
        data_count += mQuests[i]->_148;
    }

    if (data_count == 0)
        return true;
    if (!_48.tryAllocBuffer(data_count, mHeap, 8))
        return false;

    for (int i = 0; i < size; ++i) {
        s32 num2 = mQuests[i]->_148;
        for (int j = 0; j < num2; ++j) {
            const CameraTarget* target = mQuests[i]->getTarget(j);
            if (target != nullptr) {
                _48.pushBack(target);
            }
        }
    }
    return true;
}

bool Manager::rollbackQuest(const sead::SafeString& quest_name, const sead::SafeString& step_name,
                            bool setAocVersionFlag1) {
    return setQuestStep(quest_name, step_name, false, false, setAocVersionFlag1);
}

bool Manager::setQuestStepFromEvent(const sead::SafeString& quest_name,
                                    const sead::SafeString& step_name, bool force_run_telop,
                                    bool setAocVersionFlag1) {
    return setQuestStep(quest_name, step_name, true, force_run_telop, setAocVersionFlag1);
}

bool Manager::setQuestStep(const sead::SafeString& quest_name, const sead::SafeString& step_name,
                           bool copy_name, bool force_run_telop, bool setAocVersionFlag1) {
    u32 hash = sead::HashCRC32::calcStringHash(quest_name);
    for (auto it = mQuests.begin(), end = mQuests.end(); it != end; ++it) {
        if ((it->_c != 1 && it->_c != 2) || it->mNameHash != hash)
            continue;

        it->setStepRequestPending();

        it->_e8.copy(step_name);

        it->_e0 = false;
        it->mForceRunTelop = false;

        if (copy_name) {
            it->_e0 = true;
            if (step_name.isEmpty())
                it->_e8.copy(it->getNextStepName());
        }
        if (force_run_telop)
            it->mForceRunTelop = true;
        if (setAocVersionFlag1)
            it->mAocVersionFlags |= 1;

        return true;
    }

    return false;
}

}  // namespace ksys::qst
