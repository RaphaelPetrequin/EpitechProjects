/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** Flatbuffers wrapper for messages + framing
*/

#pragma once

#include "flatbuffersHelper.hpp"

#include <asio.hpp>
#include <cstring>
#include <flatbuffers/flatbuffers.h>
#include <memory>
#include <stdexcept>
#include <vector>

/**
 * @brief Wrapper for FlatBuffers messages and network sending
 *
 * Adds message framing (4-byte size header) to avoid collisions
 * when multiple messages arrive in the same buffer.
 */
class FlatbuffersWrapper
{
  public:
    /**
     * @brief Create a FlatBuffer message with a 4-byte size prefix.
     *
     * @tparam Table FlatBuffer table type (e.g., Client_fbs::WAITING_CONNECTION)
     * @tparam Args Variadic types forwarded to Table creation function
     * @param id Message ID
     * @param args Arguments forwarded to Table creation
     * @return std::vector<uint8_t> Serialized FlatBuffer message with framing
     */
    template <typename Table, typename... Args>
    static std::vector<uint8_t> makeMessage(uint32_t id, Args&&... args)
    {
        flatbuffers::FlatBufferBuilder builder(1024);

        auto payload     = CreateTableHelper<Table>::create(builder, std::forward<Args>(args)...);
        auto payloadType = getPayloadType<Table>();
        auto message     = getMessageCreator<Table>()(builder, id, payloadType, payload.Union());

        builder.Finish(message);

        uint32_t payloadSize = builder.GetSize();
        uint32_t framedSize  = htonl(payloadSize); // network order

        std::vector<uint8_t> framedMsg(sizeof(uint32_t) + payloadSize);
        std::memcpy(framedMsg.data(), &framedSize, sizeof(uint32_t));
        std::memcpy(framedMsg.data() + sizeof(uint32_t),
                    builder.GetBufferPointer(),
                    payloadSize);

        return framedMsg;
    }

    /**
     * @brief Send a FlatBuffer message over UDP (no framing needed).
     *
     * @tparam Table FlatBuffer table type
     * @tparam Args Argument types forwarded to Table creation
     * @param socket UDP socket to send the message through
     * @param endpoint Destination endpoint
     * @param id Message ID
     * @param args Arguments forwarded to Table creation
     */
    template <typename Table, typename... Args>
    static void sendMessage(asio::ip::udp::socket&         socket,
                            const asio::ip::udp::endpoint& endpoint,
                            unsigned                       id,
                            Args&&... args)
    {
        auto buffer = makeMessage<Table>(id, std::forward<Args>(args)...);
        socket.send_to(asio::buffer(buffer), endpoint);
    }

    /**
     * @brief Send a FlatBuffer message over TCP with framing.
     *
     * @tparam Table FlatBuffer table type
     * @tparam Args Arguments forwarded to Table creation
     * @param socket TCP socket
     * @param id Message ID
     * @param args Arguments forwarded to Table creation
     */
    template <typename Table, typename... Args>
    static void sendMessage(asio::ip::tcp::socket& socket,
                            unsigned               id,
                            Args&&... args)
    {
        auto buffer = makeMessage<Table>(id, std::forward<Args>(args)...);
        asio::write(socket, asio::buffer(buffer));
    }

    /**
     * @brief Read a single framed FlatBuffer message from a TCP socket.
     *
     * Reads 4 bytes (message length), then that many bytes of payload.
     *
     * @param socket TCP socket to read from
     * @return std::vector<uint8_t> containing exactly one FlatBuffer message
     */
    static std::vector<uint8_t> readFramedMessage(asio::ip::tcp::socket& socket)
    {
        uint32_t netSize = 0;
        asio::read(socket, asio::buffer(&netSize, sizeof(uint32_t)));

        uint32_t             size = ntohl(netSize);
        std::vector<uint8_t> buffer(size);

        asio::read(socket, asio::buffer(buffer.data(), size));

        return buffer;
    }

    /**
     * @brief Decode a FlatBuffer message from a raw buffer
     *
     * @tparam ProtocolMessage Type of the FlatBuffer root table
     * @param data Pointer to buffer
     * @param size Buffer size
     * @return std::shared_ptr<const ProtocolMessage> Shared pointer to decoded message
     * @throws std::runtime_error If buffer is null, empty, or invalid
     */
    template <typename ProtocolMessage>
    static std::shared_ptr<const ProtocolMessage>
    decodeMessage(const uint8_t* data, size_t size)
    {
        if (!data || size == 0)
            throw std::runtime_error("decodeMessage: null/empty buffer");

        flatbuffers::Verifier verifier(data, size);
        if (!verifier.VerifyBuffer<ProtocolMessage>(nullptr))
            throw std::runtime_error("Invalid FlatBuffer");

        return std::shared_ptr<const ProtocolMessage>(
            flatbuffers::GetRoot<ProtocolMessage>(data),
            [](const ProtocolMessage*) { } // no-op deleter
        );
    }

    /**
     * @brief Decode a FlatBuffer message from a std::vector buffer
     *
     * @tparam ProtocolMessage Type of the FlatBuffer root table
     * @param data Vector containing message bytes
     * @return std::shared_ptr<const ProtocolMessage> Shared pointer to decoded message
     */
    template <typename ProtocolMessage>
    static std::shared_ptr<const ProtocolMessage>
    decodeMessage(const std::vector<uint8_t>& data)
    {
        return decodeMessage<ProtocolMessage>(data.data(), data.size());
    }

    /**
     * @brief Receive and decode a FlatBuffer message over a UDP socket
     *
     * @tparam ProtocolMessage Type of the FlatBuffer root table
     * @tparam N Size of the receive buffer
     * @param socket UDP socket to receive from
     * @param sender Endpoint where message came from
     * @param buffer Buffer used for receiving data
     * @return std::shared_ptr<const ProtocolMessage> Decoded message
     */
    template <typename ProtocolMessage, size_t N>
    static std::shared_ptr<const ProtocolMessage>
    receiveMessage(asio::ip::udp::socket&   socket,
                   asio::ip::udp::endpoint& sender,
                   std::array<uint8_t, N>&  buffer)
    {
        size_t len = socket.receive_from(asio::buffer(buffer), sender);
        return decodeMessage<ProtocolMessage>(buffer.data(), len);
    }

    /**
     * @brief Receive and decode a FlatBuffer message over a TCP socket
     *
     * @tparam ProtocolMessage Type of the FlatBuffer root table
     * @tparam N Size of the receive buffer
     * @param socket TCP socket to receive from
     * @param buffer Buffer used for receiving data
     * @return std::shared_ptr<const ProtocolMessage> Decoded message
     */
    template <typename ProtocolMessage, size_t N>
    static std::shared_ptr<const ProtocolMessage>
    receiveMessage(asio::ip::tcp::socket&  socket,
                   std::array<uint8_t, N>& buffer)
    {
        size_t len = socket.read_some(asio::buffer(buffer));
        return decodeMessage<ProtocolMessage>(buffer.data(), len);
    }

    /**
     * @brief Get FlatBuffers payload type for a given Table
     *
     * @tparam Table FlatBuffer table type
     * @return auto Payload type enum value
     */
    template <typename Table>
    static auto getPayloadType();

    /**
     * @brief Get message creator function for a given Table
     *
     * @tparam Table FlatBuffer table type
     * @return auto FlatBuffers table creator function
     */
    template <typename Table>
    static auto getMessageCreator();
};

// ---------------- CLIENT TABLES ----------------
template <>
inline auto FlatbuffersWrapper::getPayloadType<Client_fbs::WAITING_CONNECTION>()
{
    return Client_fbs::CLIENT_PAYLOAD::CLIENT_PAYLOAD_Client_fbs_WAITING_CONNECTION;
}

template <>
inline auto FlatbuffersWrapper::getMessageCreator<Client_fbs::WAITING_CONNECTION>()
{
    return Client_fbs::CreateMessage;
}

template <>
inline auto FlatbuffersWrapper::getPayloadType<Client_fbs::DISCONNECTION>()
{
    return Client_fbs::CLIENT_PAYLOAD::CLIENT_PAYLOAD_Client_fbs_DISCONNECTION;
}

template <>
inline auto FlatbuffersWrapper::getMessageCreator<Client_fbs::DISCONNECTION>()
{
    return Client_fbs::CreateMessage;
}

// ---------------- SHARED TABLES ----------------
template <>
inline auto FlatbuffersWrapper::getPayloadType<Shared_fbs::CALLBACK>()
{
    return Client_fbs::CLIENT_PAYLOAD::CLIENT_PAYLOAD_Shared_fbs_CALLBACK;
}

template <>
inline auto FlatbuffersWrapper::getMessageCreator<Shared_fbs::CALLBACK>()
{
    return Client_fbs::CreateMessage;
}

template <>
inline auto FlatbuffersWrapper::getPayloadType<Shared_fbs::ENEMY_STATE>()
{
    return Client_fbs::CLIENT_PAYLOAD::CLIENT_PAYLOAD_Shared_fbs_ENEMY_STATE;
}

template <>
inline auto FlatbuffersWrapper::getMessageCreator<Shared_fbs::ENEMY_STATE>()
{
    return Client_fbs::CreateMessage;
}

template <>
inline auto FlatbuffersWrapper::getPayloadType<Shared_fbs::TRI_POINT_ENEMY>()
{
    return Client_fbs::CLIENT_PAYLOAD::CLIENT_PAYLOAD_Shared_fbs_TRI_POINT_ENEMY;
}

template <>
inline auto FlatbuffersWrapper::getMessageCreator<Shared_fbs::TRI_POINT_ENEMY>()
{
    return Client_fbs::CreateMessage;
}

template <>
inline auto FlatbuffersWrapper::getPayloadType<Shared_fbs::PLAYER_ALL_STATE>()
{
    return Client_fbs::CLIENT_PAYLOAD::CLIENT_PAYLOAD_Shared_fbs_PLAYER_ALL_STATE;
}

template <>
inline auto FlatbuffersWrapper::getMessageCreator<Shared_fbs::PLAYER_ALL_STATE>()
{
    return Client_fbs::CreateMessage;
}

template <>
inline auto FlatbuffersWrapper::getPayloadType<Shared_fbs::PLAYER_POSITIONS>()
{
    return Client_fbs::CLIENT_PAYLOAD::CLIENT_PAYLOAD_Shared_fbs_PLAYER_POSITIONS;
}

template <>
inline auto FlatbuffersWrapper::getMessageCreator<Shared_fbs::PLAYER_POSITIONS>()
{
    return Client_fbs::CreateMessage;
}

template <>
inline auto FlatbuffersWrapper::getPayloadType<Shared_fbs::UP>()
{
    return Client_fbs::CLIENT_PAYLOAD::CLIENT_PAYLOAD_Shared_fbs_UP;
}

template <>
inline auto FlatbuffersWrapper::getMessageCreator<Shared_fbs::UP>()
{
    return Client_fbs::CreateMessage;
}

template <>
inline auto FlatbuffersWrapper::getPayloadType<Shared_fbs::DOWN>()
{
    return Client_fbs::CLIENT_PAYLOAD::CLIENT_PAYLOAD_Shared_fbs_DOWN;
}

template <>
inline auto FlatbuffersWrapper::getMessageCreator<Shared_fbs::DOWN>()
{
    return Client_fbs::CreateMessage;
}

template <>
inline auto FlatbuffersWrapper::getPayloadType<Shared_fbs::LEFT>()
{
    return Client_fbs::CLIENT_PAYLOAD::CLIENT_PAYLOAD_Shared_fbs_LEFT;
}

template <>
inline auto FlatbuffersWrapper::getMessageCreator<Shared_fbs::LEFT>()
{
    return Client_fbs::CreateMessage;
}

template <>
inline auto FlatbuffersWrapper::getPayloadType<Shared_fbs::RIGHT>()
{
    return Client_fbs::CLIENT_PAYLOAD::CLIENT_PAYLOAD_Shared_fbs_RIGHT;
}

template <>
inline auto FlatbuffersWrapper::getMessageCreator<Shared_fbs::RIGHT>()
{
    return Client_fbs::CreateMessage;
}

template <>
inline auto FlatbuffersWrapper::getPayloadType<Shared_fbs::SHOOT>()
{
    return Client_fbs::CLIENT_PAYLOAD::CLIENT_PAYLOAD_Shared_fbs_SHOOT;
}

template <>
inline auto FlatbuffersWrapper::getMessageCreator<Shared_fbs::SHOOT>()
{
    return Client_fbs::CreateMessage;
}

template <>
inline auto FlatbuffersWrapper::getPayloadType<Shared_fbs::SCENE>()
{
    return Client_fbs::CLIENT_PAYLOAD::CLIENT_PAYLOAD_Shared_fbs_SCENE;
}

template <>
inline auto FlatbuffersWrapper::getMessageCreator<Shared_fbs::SCENE>()
{
    return Client_fbs::CreateMessage;
}

template <>
inline auto FlatbuffersWrapper::getPayloadType<Shared_fbs::GAME_SCORE>()
{
    return Client_fbs::CLIENT_PAYLOAD::CLIENT_PAYLOAD_Shared_fbs_GAME_SCORE;
}

template <>
inline auto FlatbuffersWrapper::getMessageCreator<Shared_fbs::GAME_SCORE>()
{
    return Client_fbs::CreateMessage;
}

template <>
inline auto FlatbuffersWrapper::getPayloadType<Shared_fbs::POWER_UP>()
{
    return Client_fbs::CLIENT_PAYLOAD::CLIENT_PAYLOAD_Shared_fbs_POWER_UP;
}

template <>
inline auto FlatbuffersWrapper::getMessageCreator<Shared_fbs::POWER_UP>()
{
    return Client_fbs::CreateMessage;
}

// ---------------- SERVER TABLES ----------------
template <>
inline auto FlatbuffersWrapper::getPayloadType<Server_fbs::CAN_CONNECT>()
{
    return Server_fbs::SERVER_PAYLOAD::SERVER_PAYLOAD_Server_fbs_CAN_CONNECT;
}

template <>
inline auto FlatbuffersWrapper::getMessageCreator<Server_fbs::CAN_CONNECT>()
{
    return Server_fbs::CreateMessage;
}

template <>
inline auto FlatbuffersWrapper::getPayloadType<Server_fbs::CANNOT_CONNECT>()
{
    return Server_fbs::SERVER_PAYLOAD::SERVER_PAYLOAD_Server_fbs_CANNOT_CONNECT;
}

template <>
inline auto FlatbuffersWrapper::getMessageCreator<Server_fbs::CANNOT_CONNECT>()
{
    return Server_fbs::CreateMessage;
}
