#pragma once

#include "core/food/FoodMath.h"

namespace beetroot::game {
// Called by the sync module and readFoodState on the client thread.
void startRemoteSync();
void stopRemoteSync();
void tickRemoteSync();
void applyRemoteSync(core::FoodState& state);
} // namespace beetroot::game
