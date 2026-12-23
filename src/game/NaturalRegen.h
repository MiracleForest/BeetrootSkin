#pragma once

#include "mc/world/level/Level.h"
#include "mc/world/level/storage/GameRule.h"
#include "mc/world/level/storage/GameRuleId.h"
#include "mc/world/level/storage/GameRules.h"

#include <algorithm>
#include <cctype>
#include <variant>

namespace beetroot::game {

inline bool naturalRegen(Level const& level) {
    // By name first: the rule's position in GameRules::mGameRules is not guaranteed to match
    // the SDK's GameRulesIndex for this game version.
    auto const& rules = level.getGameRules();
    for (auto const& rule : rules.mGameRules.get()) {
        auto const& name = rule.mName.get();
        if (name.size() != 19 || !std::equal(name.begin(), name.end(), "naturalregeneration", [](char a, char b) {
                return std::tolower(static_cast<unsigned char>(a)) == b;
            }))
            continue;
        if (auto const* v = std::get_if<bool>(&rule.mValue.get())) return *v;
        break;
    }
    GameRuleId id;
    id.mValue = 20; // GameRules::GameRulesIndex::DoNaturalRegeneration
    return rules.getBool(id, true);
}

} // namespace beetroot::game
