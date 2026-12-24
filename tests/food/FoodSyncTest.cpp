#include "core/food/FoodSync.h"

#include <gtest/gtest.h>
#include <limits>

namespace beetroot::core::sync {
namespace {
using namespace std::chrono_literals;
constexpr Clock::time_point start{};
constexpr Snapshot          sample{42, 12.8f, 6.f, false};

TEST(FoodSync, WireRoundTripAndValidation) {
    auto bytes = sample.encode();
    ASSERT_EQ(bytes.size(), 13u);
    EXPECT_EQ(bytes[0], 42);
    auto parsed = Snapshot::decode(bytes);
    ASSERT_TRUE(parsed);
    EXPECT_EQ(parsed->session, sample.session);
    EXPECT_EQ(parsed->saturation, sample.saturation);
    EXPECT_EQ(parsed->exhaustion, sample.exhaustion);
    EXPECT_FALSE(parsed->naturalRegen);
    EXPECT_FALSE(Snapshot::decode(bytes.substr(1)));
    EXPECT_FALSE(Snapshot::decode(bytes + '0'));
    bytes.back() = 2;
    EXPECT_FALSE(Snapshot::decode(bytes));
    for (auto bad : {
             Snapshot{},
             Snapshot{42, -1, 0},
             Snapshot{42, 21, 0},
             Snapshot{42, 0, 41},
             Snapshot{42, std::numeric_limits<float>::quiet_NaN(), 0},
             Snapshot{42, 0, std::numeric_limits<float>::infinity()}
    }) {
        EXPECT_FALSE(Snapshot::decode(bad.encode()));
    }
}

TEST(FoodSync, FirstRespawnChangesAndIdleRefreshArePerPlayer) {
    Subscription a{42}, b{42};
    ASSERT_TRUE(a.due(sample, start));
    a.sent(sample, start);
    EXPECT_FALSE(a.due(sample, start + 1s));
    EXPECT_TRUE(b.due(sample, start + 1s));
    EXPECT_FALSE(a.due({43, 1, 1}, start + 10s));
    EXPECT_TRUE(a.due({42, 12.8f, 6, true}, start));
    EXPECT_TRUE(a.due({42, 12.79f, 6}, start));
    EXPECT_FALSE(a.due({42, 12.8f, 6.006f}, start));
    EXPECT_TRUE(a.due({42, 12.8f, 6.012f}, start));
    EXPECT_TRUE(a.due(sample, start + 5s));
    a.last.reset(); // Respawn with identical values.
    EXPECT_TRUE(a.due(sample, start + 1s));
}

TEST(FoodSync, RequestsAreBoundedAndOldSessionsCannotReplaceValues) {
    RemoteFood remote;
    EXPECT_FALSE(remote.request(start));
    remote.begin(42);
    ASSERT_TRUE(remote.request(start));
    EXPECT_FALSE(remote.request(start + 1s));
    EXPECT_TRUE(remote.request(start + 2s));
    EXPECT_TRUE(remote.request(start + 4s));
    EXPECT_FALSE(remote.request(start + 6s));
    remote.receive(sample, start + 7s);
    EXPECT_FALSE(remote.request(start + 9s));
    EXPECT_TRUE(remote.request(start + 22s));
    remote.begin(0);
    remote.receive(sample, start + 23s);
    EXPECT_FALSE(remote.fresh(start + 23s));
    remote.begin(43);
    remote.receive(sample, start + 24s);
    EXPECT_FALSE(remote.fresh(start + 24s));
}

TEST(FoodSync, OnlyOverrideThreeRemoteFieldsWhileFresh) {
    RemoteFood remote;
    remote.begin(42);
    FoodState vanilla;
    vanilla.hunger = 14;
    vanilla.health = 7;
    FoodState food = vanilla;
    remote.apply(food, start);
    EXPECT_EQ(food, vanilla);
    remote.receive(sample, start);
    remote.receive({42, -1, 1}, start + 1s);
    remote.apply(food, start + 1s);
    EXPECT_STREQ(food.source(), "bds");
    EXPECT_FALSE(food.exact);
    EXPECT_EQ(food.hunger, 14);
    EXPECT_EQ(food.health, 7);
    EXPECT_EQ(food.saturation, 12.8f);
    EXPECT_EQ(food.exhaustion, 6.f);
    EXPECT_FALSE(food.naturalRegen);
    food       = vanilla;
    food.exact = true;
    remote.apply(food, start + 1s);
    EXPECT_STREQ(food.source(), "integrated-server");
    EXPECT_EQ(food.saturation, vanilla.saturation);
    food = vanilla;
    remote.apply(food, start + 15s);
    EXPECT_EQ(food, vanilla);
    EXPECT_STREQ(food.source(), "client");
}
} // namespace
} // namespace beetroot::core::sync
