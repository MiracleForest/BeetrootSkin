#include "game/RemoteSync.h"

#if BEETROOTSKIN_LL_VERSION >= 2660
#include "game/FoodPackets.h"
#include "game/Game.h"

#include "mc/client/player/LocalPlayer.h"
#include "mc/legacy/ActorRuntimeID.h"

namespace beetroot::game {
using namespace core::sync;
namespace {
RemoteFood    remote;
Session       generation{};
bool          joined{};
bool          subscribed{};
std::uint64_t runtimeId{};
} // namespace

class FoodHandler final : public ll::network::PacketHandlerBase<FoodHandler, FoodPacket> {
public:
    void handlePacket(
        NetworkIdentifier const&,
        NetEventCallback&,
        ll::network::PacketSide side,
        FoodPacket const&       packet
    ) const {
        if (side == ll::network::PacketSide::Client && subscribed) remote.receive(packet.state, Clock::now());
    }
};

void stopRemoteSync() {
    joined = subscribed = false;
    remote.begin(0);
}

void startRemoteSync() {
    stopRemoteSync();
    joined = true;
}

void tickRemoteSync() {
    if (!joined) return;
    auto* player = currentPlayer();
    // Never probe unknown servers. The versioned handler must have been advertised by LL.
    if (!player || integratedServerLevel() || !SubscribePacket::canSendToServer()) {
        if (subscribed) startRemoteSync();
        return;
    }
    if (!subscribed || runtimeId != player->getRuntimeID().rawID) {
        runtimeId = player->getRuntimeID().rawID;
        if (++generation == 0) ++generation;
        remote.begin(generation);
        subscribed = true;
    }
    if (remote.request(Clock::now())) {
        SubscribePacket packet;
        packet.session = generation;
        packet.sendToServer();
    }
}

void applyRemoteSync(core::FoodState& state) {
    if (!subscribed) return;
    auto* player = currentPlayer();
    if (player && runtimeId == player->getRuntimeID().rawID && !integratedServerLevel()) {
        remote.apply(state, Clock::now());
    }
}
} // namespace beetroot::game

#else
namespace beetroot::game {
void startRemoteSync() {}
void stopRemoteSync() {}
void tickRemoteSync() {}
void applyRemoteSync(core::FoodState&) {}
} // namespace beetroot::game
#endif
