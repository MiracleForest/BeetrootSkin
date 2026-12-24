#pragma once

#include "core/food/FoodSync.h"

#include "ll/api/network/packet/Packet.h"
#include "mc/deps/core/utility/BinaryStream.h"
#include "mc/deps/core/utility/ReadOnlyBinaryStream.h"

namespace beetroot::game {

// LL advertises handled runtime IDs at login. Optional on BOTH ends: missing or differently
// versioned handlers must never turn into a login requirement. Side is the receiving side.
class SubscribePacket final : public ll::network::PacketBase<SubscribePacket> {
public:
    static constexpr std::string_view CustomPacketId = "beetrootskin:subscribe";
    static constexpr unsigned         PacketVersion  = core::sync::VERSION;
    static constexpr auto             Side           = ll::network::PacketSide::Server;
    static constexpr bool             Optional       = true;

    core::sync::Session session{};

    void write(BinaryStream& stream) const override { stream.writeUnsignedInt(session, "session", ""); }
    Bedrock::Result<void> read(ReadOnlyBinaryStream& stream) override {
        auto id = stream.getUnsignedInt();
        if (!id) return nonstd::make_unexpected(id.error());
        session = *id;
        return {};
    }
};

class FoodPacket final : public ll::network::PacketBase<FoodPacket> {
public:
    static constexpr std::string_view CustomPacketId = "beetrootskin:food";
    static constexpr unsigned         PacketVersion  = core::sync::VERSION;
    static constexpr auto             Side           = ll::network::PacketSide::Client;
    static constexpr bool             Optional       = true;

    core::sync::Snapshot state{};

    void                  write(BinaryStream& stream) const override { stream.writeString(state.encode(), "food", ""); }
    Bedrock::Result<void> read(ReadOnlyBinaryStream& stream) override {
        auto bytes = stream.getString(13);
        if (!bytes) return nonstd::make_unexpected(bytes.error());
        state = core::sync::Snapshot::decode(*bytes).value_or(core::sync::Snapshot{});
        return {};
    }
};

} // namespace beetroot::game
