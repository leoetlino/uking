#pragma once

#include <prim/seadSafeString.h>

namespace ksys::game {

int getRealArrowCount(const sead::SafeString& name);
int getInventoryItemCount(const sead::SafeString& name);
void requestRupeeCount();
bool isAddingRupee();

}  // namespace ksys::game

namespace ksys::ui {

void applyScreenFade(float progress);

}  // namespace ksys::ui
