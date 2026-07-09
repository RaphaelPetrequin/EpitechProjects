/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** ServerProtocol - header-only, type-safe, with error handling
*/

#pragma once

#include "asioWrapper/asioWrapper.hpp"
#include "flatbuffersWrapper/flatbuffersWrapper.hpp"

#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <vector>

using asio::ip::udp;

/**
 * @brief Server-side FlatBuffers protocol handler for UDP.
 *
 * Handles incoming messages from clients and provides type-safe registration
 * of FlatBuffers message handlers. Supports raw and automatically decoded
 * message handlers with strong exception safety.
 */
class ServerProtocol
{
  public:
    using Handler = std::function<void(const std::vector<uint8_t>&, unsigned clientId, const udp::endpoint& sender)>;

    explicit ServerProtocol(asioWrapper& net)
        : _net(net)
    { }

    /**
     * @brief Register a raw handler for a payload type.
     */
    template <typename Table>
    inline void registerHandler(Handler h)
    {
        try
        {
            int type        = FlatbuffersWrapper::getPayloadType<Table>();
            _handlers[type] = std::move(h);
        }
        catch (const std::exception& e)
        {
            std::cerr << "[ServerProtocol] Failed to register handler: " << e.what() << std::endl;
        }
    }

    /**
     * @brief Register a decoded handler for a specific payload type with automatic decode.
     *
     * @tparam MessageType Root message type (e.g., Client_fbs::Message)
     * @tparam PayloadType Specific payload type to decode (e.g., Shared_fbs::UP)
     * @tparam PayloadGetter Pointer to payload getter in MessageType
     * @tparam HandlerFn Typed handler function/lambda
     */
    template <typename MessageType, typename PayloadType, typename PayloadGetter, typename HandlerFn>
    inline void registerDecodedHandler(HandlerFn handler, PayloadGetter getter)
    {
        registerHandler<PayloadType>(
            [handler, getter](const std::vector<uint8_t>& buffer, unsigned clientId, const udp::endpoint& sender) {
                try
                {
                    auto msgWrapper = FlatbuffersWrapper::decodeMessage<MessageType>(buffer);
                    if (!msgWrapper)
                        return;

                    const auto* payload = (msgWrapper.get()->*getter)();
                    if (!payload)
                        return;

                    handler(payload, clientId, sender);
                }
                catch (const std::exception& e)
                {
                    std::cerr << "[ServerProtocol] Error decoding payload: " << e.what() << std::endl;
                }
            });
    }

    /**
     * @brief Send a FlatBuffer message to a client.
     */
    template <typename Table, typename... Args>
    inline void send(const udp::endpoint& dest, unsigned id, Args&&... args)
    {
        try
        {
            FlatbuffersWrapper::sendMessage<Table>(
                _net.getSocket(),
                dest,
                id,
                std::forward<Args>(args)...);
        }
        catch (const std::exception& e)
        {
            std::cerr << "[ServerProtocol] Error sending message: " << e.what() << std::endl;
        }
    }

    /**
     * @brief Handle a received message and dispatch to registered handler.
     */
    inline void handleReceive(const std::vector<uint8_t>& data, const udp::endpoint& sender)
    {
        try
        {
            auto wrapper = FlatbuffersWrapper::decodeMessage<Client_fbs::Message>(data);
            if (!wrapper)
            {
                std::cerr << "[ServerProtocol] Failed to decode message" << std::endl;
                return;
            }

            int      type     = wrapper->payload_type();
            unsigned clientId = wrapper->id();

            auto it = _handlers.find(type);
            if (it != _handlers.end())
                it->second(data, clientId, sender);
            else
                std::cerr << "[ServerProtocol] No handler for type " << type << std::endl;
        }
        catch (const std::bad_alloc&)
        {
            std::cerr << "[ServerProtocol] Memory allocation failed while decoding message!" << std::endl;
        }
        catch (const std::exception& e)
        {
            std::cerr << "[ServerProtocol] Error decoding message: " << e.what() << std::endl;
        }
        catch (...)
        {
            std::cerr << "[ServerProtocol] Unknown error while handling message!" << std::endl;
        }
    }

  private:
    asioWrapper&           _net;      ///< Reference to ASIO network wrapper
    std::map<int, Handler> _handlers; ///< Map of message type → handler
};
