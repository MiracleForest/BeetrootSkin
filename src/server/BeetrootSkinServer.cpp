#include "game/FoodPackets.h"
#include "game/NaturalRegen.h"

#include "ll/api/event/EventBus.h"
#include "ll/api/event/player/PlayerDisconnectEvent.h"
#include "ll/api/event/player/PlayerRespawnEvent.h"
#include "ll/api/event/server/ServerStoppingEvent.h"
#include "ll/api/event/world/ServerLevelTickEvent.h"
#include "ll/api/mod/RegisterHelper.h"
#include "ll/api/service/Bedrock.h"
#include "mc/legacy/ActorUniqueID.h"
#include "mc/network/NetEventCallback.h"
#include "mc/network/NetworkIdentifier.h"
#include "mc/network/ServerNetworkHandler.h"
#include "mc/server/ServerPlayer.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/attribute/AttributeInstance.h"
#include "mc/world/attribute/AttributeInstanceConstRef.h"

#include <unordered_map>
#include <vector>

namespace beetroot::server {
using namespace core::sync;

// Server-thread only. Never retain a player or connection pointer across ticks.
static std::unordered_map<std::int64_t, Subscription> subscriptions;
static bool                                           enabled = false;

class SubscribeHandler final : public ll::network::PacketHandlerBase<SubscribeHandler, game::SubscribePacket> {
public:
    void handlePacket(
        NetworkIdentifier const&     source,
        NetEventCallback&            callback,
        ll::network::PacketSide      side,
        game::SubscribePacket const& packet
    ) const {
        if (!enabled || side != ll::network::PacketSide::Server || !packet.session) return;
        auto handler = ll::service::getServerNetworkHandler();
        if (!handler || static_cast<NetEventCallback*>(handler.as_ptr()) != &callback) return;
        auto* player = handler->$_getServerPlayer(source, packet.mSenderSubId);
        if (!player || !game::FoodPacket::canSendTo(*player)) return;

        auto& sub = subscriptions[player->getOrCreateUniqueID().rawID];
        if (sub.session != packet.session) sub = Subscription{packet.session};
    }
};

static void tick(Level& level) {
    if (subscriptions.empty()) return;
    auto const now   = Clock::now();
    bool const regen = game::naturalRegen(level);
    for (auto it = subscriptions.begin(); it != subscriptions.end();) {
        auto* player = level.getPlayer(ActorUniqueID{it->first});
        if (!player || !game::FoodPacket::canSendTo(*player)) {
            it = subscriptions.erase(it);
            continue;
        }
        auto& sub = (it++)->second;
        if (!player->isAlive()) continue;
        auto sat = player->getAttribute(Player::SATURATION());
        auto ex  = player->getAttribute(Player::EXHAUSTION());
        if (!sat.mPtr || !ex.mPtr) continue;
        Snapshot state{sub.session, sat.mPtr->mCurrentValue, ex.mPtr->mCurrentValue, regen};
        if (!sub.due(state, now)) continue;
        game::FoodPacket packet;
        packet.state = state;
        packet.sendTo(*player);
        sub.sent(state, now);
    }
}

class BeetrootSkinServer {
public:
    static BeetrootSkinServer& getInstance() {
        static BeetrootSkinServer instance;
        return instance;
    }

    ll::mod::NativeMod& getSelf() const { return mSelf; }
    bool                load() { return true; }

    bool enable() {
        auto& bus = ll::event::EventBus::getInstance();
        mListeners.push_back(bus.emplaceListener<ll::event::ServerLevelTickEvent>([](auto& ev) { tick(ev.level()); }));
        mListeners.push_back(bus.emplaceListener<ll::event::PlayerRespawnEvent>([](auto& ev) {
            auto it = subscriptions.find(ev.self().getOrCreateUniqueID().rawID);
            if (it != subscriptions.end()) it->second.last.reset();
        }));
        mListeners.push_back(bus.emplaceListener<ll::event::PlayerDisconnectEvent>([](auto& ev) {
            subscriptions.erase(ev.self().getOrCreateUniqueID().rawID);
        }));
        mListeners.push_back(bus.emplaceListener<ll::event::ServerStoppingEvent>([](auto&) { subscriptions.clear(); }));
        enabled = true;
        return true;
    }

    bool disable() {
        enabled = false;
        for (auto& l : mListeners) ll::event::EventBus::getInstance().removeListener(l);
        mListeners.clear();
        subscriptions.clear();
        return true;
    }

private:
    ll::mod::NativeMod&                 mSelf = *ll::mod::NativeMod::current();
    std::vector<ll::event::ListenerPtr> mListeners;
};
} // namespace beetroot::server

LL_REGISTER_MOD(beetroot::server::BeetrootSkinServer, beetroot::server::BeetrootSkinServer::getInstance());
