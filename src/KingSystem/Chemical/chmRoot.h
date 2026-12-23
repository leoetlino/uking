#pragma once

#include <container/seadBuffer.h>
#include <hostio/seadHostIONode.h>
#include <utility/aglParameter.h>
#include <utility/aglParameterIO.h>
#include <utility/aglParameterList.h>
#include <utility/aglParameterObj.h>
#include "KingSystem/Chemical/chmShape.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::chm {

class Rigid : public agl::utl::IParameterObj {
public:
    Rigid();

    u32 getAttribute() const { return attribute.ref(); }
    const sead::SafeString& getRigidSetName() const { return rigid_set_name.ref(); }
    const sead::SafeString& getRigidName() const { return rigid_name.ref(); }
    float getVolume() const { return volume.ref(); }
    float getMass() const { return mass.ref(); }
    float getBurnOutTime() const { return burn_out_time.ref(); }

private:
    agl::utl::Parameter<u32> attribute;
    agl::utl::Parameter<sead::FixedSafeString<64>> rigid_set_name;
    agl::utl::Parameter<sead::FixedSafeString<64>> rigid_name;
    agl::utl::Parameter<float> volume;
    agl::utl::Parameter<float> mass;
    agl::utl::Parameter<float> burn_out_time;
};
KSYS_CHECK_SIZE_NX150(Rigid, 0x190);

class IRoot {
public:
    virtual int getNumShapes() const = 0;
    virtual const IShape& getShape(int idx) const = 0;

    virtual bool isRigidDefault(int idx) const = 0;
    virtual bool isRigidSetSpecified(int idx) const = 0;
    virtual const sead::SafeString& getRigidSetName(int idx) const = 0;
    virtual bool isRigidSpecified(int idx) const = 0;
    virtual const sead::SafeString& getRigidName(int idx) const = 0;
    virtual bool rigidHasBurnOutTime(int idx) const = 0;
    virtual float getRigidBurnOutTime(int idx) const = 0;
    virtual bool isUseRigidVolume(int idx) const = 0;
    virtual bool isUseMainRigidVolume(int idx) const = 0;
    virtual float getRigidVolume(int idx) const = 0;
    virtual bool isUseMainRigidMass(int idx) const = 0;
    virtual bool isUseMainRigidMassByVolume(int idx) const = 0;
    virtual float getRigidMass(int idx) const = 0;
    virtual bool isInitialBurn(int idx) const = 0;
    virtual bool isRequestDeathIfExploded(int idx) const = 0;
    virtual bool isRequestDeathIfBurned(int idx) const = 0;
    virtual bool isInitiallyFrozen(int idx) const = 0;
    virtual bool isInitialElectrify(int idx) const = 0;
    virtual bool isInnerAffect(int idx) const = 0;
    virtual bool hasInitialBlueFire(int idx) const = 0;
    virtual bool isRigidAttribute16Set(int idx) const = 0;
};

class Root : public agl::utl::ParameterList, public sead::hostio::Node, public IRoot {
public:
    Root();
    ~Root() override;
    Root(const Root&) = delete;
    auto operator=(const Root&) = delete;

    void parse(const agl::utl::ResParameterList& res_list, sead::Heap* heap);

    int getNumShapes() const override { return shapes.size(); }
    const IShape& getShape(int idx) const override { return shapes[idx]; }
    bool isRigidDefault(int idx) const override { return rigids[idx].getAttribute() & (1 << 0); }
    bool isRigidSetSpecified(int idx) const override {
        return rigids[idx].getAttribute() & (1 << 1);
    }
    const sead::SafeString& getRigidSetName(int idx) const override {
        return rigids[idx].getRigidSetName();
    }
    bool isRigidSpecified(int idx) const override { return rigids[idx].getAttribute() & (1 << 2); }
    const sead::SafeString& getRigidName(int idx) const override {
        return rigids[idx].getRigidName();
    }
    bool rigidHasBurnOutTime(int idx) const override { return rigids[idx].getBurnOutTime() > 0.0; }
    float getRigidBurnOutTime(int idx) const override { return rigids[idx].getBurnOutTime(); }
    bool isUseRigidVolume(int idx) const override { return rigids[idx].getAttribute() & (1 << 3); }
    bool isUseMainRigidVolume(int idx) const override {
        return rigids[idx].getAttribute() & (1 << 15);
    }
    float getRigidVolume(int idx) const override { return rigids[idx].getVolume(); }
    bool isUseMainRigidMass(int idx) const override {
        return rigids[idx].getAttribute() & (1 << 9);
    }
    bool isUseMainRigidMassByVolume(int idx) const override {
        return rigids[idx].getAttribute() & (1 << 10);
    }
    float getRigidMass(int idx) const override { return rigids[idx].getMass(); }
    bool isInitialBurn(int idx) const override {
        return rigids[idx].getAttribute() & (1 << 6) || hasInitialBlueFire(idx);
    }
    bool isRequestDeathIfExploded(int idx) const override {
        return rigids[idx].getAttribute() & (1 << 5);
    }
    bool isRequestDeathIfBurned(int idx) const override {
        return rigids[idx].getAttribute() & (1 << 4);
    }
    bool isInitiallyFrozen(int idx) const override {
        return rigids[idx].getAttribute() & (1 << 11);
    }
    bool isInitialElectrify(int idx) const override {
        return rigids[idx].getAttribute() & (1 << 12);
    }
    bool isInnerAffect(int idx) const override { return rigids[idx].getAttribute() & (1 << 13); }
    bool hasInitialBlueFire(int idx) const override {
        return rigids[idx].getAttribute() & (1 << 14);
    }
    bool isRigidAttribute16Set(int idx) const override {
        return rigids[idx].getAttribute() & (1 << 16);
    }

private:
    agl::utl::ParameterObj chemical_header;
    agl::utl::Parameter<u32> res_shape_num;
    agl::utl::ParameterList chemical_body;
    sead::Buffer<Shape> shapes;
    sead::Buffer<Rigid> rigids;
};

}  // namespace ksys::chm
