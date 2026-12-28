#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

namespace ksys {

/// A time-scaled floating-point value.
struct VFRValue {
    VFRValue();
    explicit VFRValue(const f32& value);

    void reset(f32 new_value) {
        value = new_value;
        prev_value = new_value;
    }

    void updateStats();
    void operator+=(const f32& rhs);
    void operator*=(f32 scalar);
    void lerp(const f32& b, f32 t);
    void lerp(const f32& b, f32 t, f32 max_delta);
    bool lerp(const f32& b, f32 t, f32 max_delta, f32 min_delta);
    bool chase(const f32& target, f32 step);
    void clampMin(const f32& min);
    void clampMax(const f32& max);
    void clamp(const f32& min, const f32& max);

    f32 value{};
    f32 prev_value{};
    f32 mean{};
};

/// A time-scaled Vector3f.
struct VFRVec3f {
    VFRVec3f();
    explicit VFRVec3f(const sead::Vector3f& value);

    void updateStats();
    void operator*=(f32 scalar);
    void lerp(const sead::Vector3f& b, f32 t);
    bool chase(const sead::Vector3f& target, f32 t);
    /// Shorten the `value` vector to `max_length` if it is longer than that.
    void clampLength(f32 max_length);

    sead::Vector3f value;
    sead::Vector3f prev_value;
    sead::Vector3f mean;
};

}  // namespace ksys
