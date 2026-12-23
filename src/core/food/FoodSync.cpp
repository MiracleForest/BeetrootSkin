#include "core/food/FoodSync.h"

#include <bit>
#include <cmath>
#include <cstring>

namespace beetroot::core::sync {
using namespace std::chrono_literals;

bool Snapshot::valid() const {
    // Exhaustion can temporarily exceed 4 (e.g. regeneration costs 6). Do not clamp it to the HUD width.
    return session != 0 && saturation >= 0 && saturation <= MAX_SATURATION && exhaustion >= 0 && exhaustion <= 40;
}

// Windows x64: u32 session, two IEEE-754 floats, one boolean. No struct padding on the wire.
static_assert(std::endian::native == std::endian::little && sizeof(float) == 4);

std::string Snapshot::encode() const {
    std::string bytes(13, '\0');
    std::memcpy(bytes.data(), &session, 4);
    std::memcpy(bytes.data() + 4, &saturation, 4);
    std::memcpy(bytes.data() + 8, &exhaustion, 4);
    bytes[12] = naturalRegen ? 1 : 0;
    return bytes;
}

std::optional<Snapshot> Snapshot::decode(std::string_view bytes) {
    if (bytes.size() != 13 || (bytes[12] != 0 && bytes[12] != 1)) return std::nullopt;
    Snapshot s;
    std::memcpy(&s.session, bytes.data(), 4);
    std::memcpy(&s.saturation, bytes.data() + 4, 4);
    std::memcpy(&s.exhaustion, bytes.data() + 8, 4);
    s.naturalRegen = bytes[12] != 0;
    if (!s.valid()) return std::nullopt;
    return s;
}

bool Subscription::due(Snapshot const& state, Clock::time_point now) const {
    if (state.session != session || !state.valid()) return false;
    // Compare with the last transmission, not the previous tick, so tiny changes accumulate.
    return !last || state.saturation != last->saturation || state.naturalRegen != last->naturalRegen
        || std::abs(state.exhaustion - last->exhaustion) >= 0.01f || now - sentAt >= 5s;
}

void Subscription::sent(Snapshot const& state, Clock::time_point now) {
    last   = state;
    sentAt = now;
}

void RemoteFood::begin(Session session) {
    *this    = {};
    mSession = session;
}

bool RemoteFood::request(Clock::time_point now) {
    if (!mSession || fresh(now) || mAttempts >= 3 || now < mNextRequest) return false;
    ++mAttempts;
    mNextRequest = now + 2s;
    return true;
}

void RemoteFood::receive(Snapshot const& state, Clock::time_point now) {
    if (state.session != mSession || !state.valid()) return;
    mLast     = state;
    mAttempts = 0;
    mExpires  = now + 15s;
}

bool RemoteFood::fresh(Clock::time_point now) const { return mLast && now < mExpires; }

void RemoteFood::apply(FoodState& food, Clock::time_point now) const {
    if (food.exact || !fresh(now)) return;
    food.saturation   = mLast->saturation;
    food.exhaustion   = mLast->exhaustion;
    food.naturalRegen = mLast->naturalRegen;
    food.fromBds      = true;
}

} // namespace beetroot::core::sync
