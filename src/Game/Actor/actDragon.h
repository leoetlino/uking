#pragma once
#include <math/seadVector.h>

namespace uking::act {

// TODO: incomplete
class Dragon {
public:
    static bool getItemDropPosition(sead::Vector3f* target_pos, const sead::Vector3f& current_pos);
};

}  // namespace uking::act
