#pragma once

#include "core/food/FoodMath.h"

#include <chrono>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace beetroot::core::sync {

// Both optional LL packet runtime IDs include this version. Never reinterpret an older layout.
inline constexpr unsigned VERSION = 1;
using Clock                       = std::chrono::steady_clock;
using Session                     = std::uint32_t;

struct Snapshot {
    Session session{};
    float   saturation{};
    float   exhaustion{};
    bool    naturalRegen{};

    [[nodiscard]] bool             valid() const;
    [[nodiscard]] std::string      encode() const;
    static std::optional<Snapshot> decode(std::string_view bytes);
};

// A subscription is already bound to a player by the server's network handler. No player ID,
// attribute values or game rules are ever accepted from a client.
struct Subscription {
    Session                 session{};
    std::optional<Snapshot> last{};
    Clock::time_point       sentAt{};

    [[nodiscard]] bool due(Snapshot const& state, Clock::time_point now) const;
    void               sent(Snapshot const& state, Clock::time_point now);
};

class RemoteFood {
public:
    void               begin(Session session);
    [[nodiscard]] bool request(Clock::time_point now);
    void               receive(Snapshot const& state, Clock::time_point now);
    [[nodiscard]] bool fresh(Clock::time_point now) const;
    void               apply(FoodState& food, Clock::time_point now) const;

private:
    Session                 mSession{};
    int                     mAttempts{};
    Clock::time_point       mNextRequest{};
    std::optional<Snapshot> mLast;
    Clock::time_point       mExpires{};
};

} // namespace beetroot::core::sync
