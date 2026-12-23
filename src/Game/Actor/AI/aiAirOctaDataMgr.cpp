#include "Game/Actor/AI/aiAirOctaDataMgr.h"
namespace uking {

void AirOctaDataMgr::updateTargetHeight() {
    float result = vec_EC.y + unk_110 + unk_114 + unk_118 + unk_11c;
    vec_F8.y = result;
}
}  // namespace uking