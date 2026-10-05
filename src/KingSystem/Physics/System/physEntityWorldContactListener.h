#pragma once

#include "KingSystem/Physics/System/physContactListener.h"

class hkpCdBody;

namespace ksys::phys {

class EntityWorldContactListener : public ContactListener {
    SEAD_RTTI_OVERRIDE(EntityWorldContactListener, ContactListener)
public:
    static EntityWorldContactListener* make(ContactMgr* mgr, sead::Heap* heap);

    ~EntityWorldContactListener() override;
    void collisionAddedCallback(const hkpCollisionEvent& event) override;
    void collisionRemovedCallback(const hkpCollisionEvent& event) override;

    static bool isObjectOrGroundObjectOrNPCOrTree(const RigidBody& body);
    static bool isObjectOrGroundObjectOrNPCOrTree(const hkpCdBody& cd_body);

protected:
    EntityWorldContactListener(ContactMgr* mgr, sead::Heap* heap);

    bool filterContactPoint(u32 enabled_layers_a, u32 enabled_layers_b, RigidBody* body_a,
                            RigidBody* body_b, ContactLayer layer_a, ContactLayer layer_b,
                            const hkpContactPointEvent& event) override;

    void applyContactMaterialProperties(const hkpContactPointEvent& event,
                                        const RigidBodyCollisionMasks& masks_a,
                                        const RigidBodyCollisionMasks& masks_b, RigidBody* body_a,
                                        RigidBody* body_b) override;

    bool regularContactPointCallback(const hkpContactPointEvent& event, RigidBody* body_a,
                                     RigidBody* body_b,
                                     sead::SafeArray<u32, 2>* out_material_masks) override;

    bool shouldRecordImpulseEntry(RigidBody* body_a, RigidBody* body_b) override;

private:
    void setMagneMassScalingForContactIfNeeded(const hkpCollisionEvent& event, RigidBody* body_a,
                                               RigidBody* body_b);

    void setImpulseScalingForTerrainContact(const hkpCollisionEvent& event, RigidBody* body_a,
                                            RigidBody* body_b);

    void removeMagneMassScalingForContact(const hkpCollisionEvent& event, RigidBody* body_a,
                                          RigidBody* body_b);

    void removeSoftContactModifier(const hkpCollisionEvent& event, RigidBody* body_a,
                                   RigidBody* body_b);

    void setMagneMassScalingForContact(const hkpCollisionEvent& event, RigidBody* body_a,
                                       RigidBody* body_b);
};

}  // namespace ksys::phys
