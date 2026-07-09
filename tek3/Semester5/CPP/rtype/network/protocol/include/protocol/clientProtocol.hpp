/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** ClientProtocol - header-only, type-safe, with error handling
*/

#pragma once

#include "asioWrapper/asioWrapper.hpp"
#include "flatbuffersWrapper/flatbuffersWrapper.hpp"

#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>

/**
 * @brief Client-side FlatBuffers protocol handler for UDP.
 *
 * Handles sending and receiving of FlatBuffers messages between the client
 * and the server, providing type-safe registration of message handlers.
 */
class ClientProtocol
{
  public:
    using Handler = std::function<void(const std::vector<uint8_t>&, const udp::endpoint&)>;

    /**
     * @brief Construct a new ClientProtocol.
     * @param net ASIO wrapper providing the UDP socket
     * @param server Server endpoint to communicate with
     */
    inline ClientProtocol(asioWrapper& net, udp::endpoint server)
        : _net(net), _server(std::move(server)), _initialized(true)
    { }

    inline ClientProtocol(asioWrapper& net)
        : _net(net), _server(), _initialized(false)
    { }

    /**
     * @brief Register a handler for a given FlatBuffers message type.
     *
     * @tparam Table FlatBuffers table type
     * @param h Handler lambda taking the raw buffer of the received message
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
            std::cerr << "[ClientProtocol] Failed to register handler: " << e.what() << std::endl;
        }
    }

    /**
     * @brief Change the server endpoint
     * @param server New server UDP endpoint
     */
    void changeAddress(udp::endpoint server)
    {
        _server      = server;
        _initialized = true;
    }

    /**
     * @brief Check if the protocol has been initialized with a server address.
     * @return true if initialized, false otherwise
     */
    bool isInitialized() const
    {
        return _initialized;
    }

    /**
     * @brief Register a typed handler for a given FlatBuffers message, with automatic decode.
     *
     * @tparam MessageType  The root FlatBuffer message (e.g. Server_fbs::Message)
     * @tparam PayloadType  The specific payload type to handle (e.g. Shared_fbs::UP)
     * @tparam PayloadGetter Pointer to the payload getter in the message
     * @tparam HandlerFn     The function/lambda to call with the decoded payload
     */
    template <typename MessageType, typename PayloadType, typename PayloadGetter, typename HandlerFn>
    inline void registerDecodedHandler(HandlerFn handler, PayloadGetter getter)
    {
        registerHandler<PayloadType>([this, handler, getter](const std::vector<uint8_t>& buffer, const udp::endpoint& sender) {
            try
            {
                auto msgWrapper = FlatbuffersWrapper::decodeMessage<MessageType>(buffer);
                if (!msgWrapper)
                    return;

                const auto* payload = (msgWrapper.get()->*getter)();
                if (!payload)
                    return;

                unsigned clientId = msgWrapper->id();
                handler(payload, clientId, sender);
            }
            catch (const std::exception& e)
            {
                std::cerr << "[ClientProtocol] Error decoding payload: " << e.what() << std::endl;
            }
        });
    }

    /**
     * @brief Send a FlatBuffers message to the server.
     *
     * Uses the FlatbuffersWrapper to serialize the message and send it over UDP.
     *
     * @tparam Table FlatBuffers table type
     * @tparam Args Arguments for table construction
     * @param id Message ID
     * @param args Arguments forwarded to FlatbuffersWrapper::makeMessage
     */
    template <typename Table, typename... Args>
    inline void send(unsigned id, Args&&... args)
    {
        try
        {
            if (!_initialized)
            {
                std::cerr << "[ClientProtocol] Error: Protocol not initialized with server address." << std::endl;
                return;
            }
            FlatbuffersWrapper::sendMessage<Table>(
                _net.getSocket(),
                _server,
                id,
                std::forward<Args>(args)...);
        }
        catch (const std::exception& e)
        {
            std::cerr << "[ClientProtocol] Error sending message: " << e.what() << std::endl;
        }
    }

    /**
     * @brief Start the asynchronous receive loop.
     */
    inline void start()
    {
        try
        {
            if (!_initialized)
            {
                std::cerr << "[ClientProtocol] Error: Protocol not initialized with server address." << std::endl;
                return;
            }
            _net.async_receive([this](const std::vector<uint8_t>& data, const udp::endpoint& sender) {
                if (data.size() <= 4)
                {
                    return;
                }

                try
                {
                    const uint8_t* payloadData = data.data() + 4;
                    size_t         payloadSize = data.size() - 4;

                    std::vector<uint8_t> payload(payloadData, payloadData + payloadSize);
                    handleReceive(payload, sender);
                }
                catch (const std::exception& e)
                {
                    std::cerr << "[ClientProtocol] Error processing received packet: " << e.what() << std::endl;
                }
            });
        }
        catch (const std::exception& e)
        {
            std::cerr << "[ClientProtocol] Failed to start async receive: " << e.what() << std::endl;
        }
    }

  private:
    asioWrapper& _net; ///< Reference to ASIO network wrapper

    udp::endpoint          _server;      ///< Server UDP endpoint
    std::map<int, Handler> _handlers;    ///< Map of message type → handler
    bool                   _initialized; ///< Whether the protocol has been initialized

    /**
     * @brief Internal message dispatch after receiving a datagram.
     */
    inline void handleReceive(const std::vector<uint8_t>& data, const udp::endpoint& sender)
    {
        try
        {
            auto msg = FlatbuffersWrapper::decodeMessage<Server_fbs::Message>(data);
            if (!msg)
            {
                std::cerr << "[ClientProtocol] Failed to decode message" << std::endl;
                return;
            }

            int  type = msg->payload_type();
            auto it   = _handlers.find(type);
            if (it != _handlers.end())
                it->second(data, sender);
            else
                std::cerr << "[ClientProtocol] No handler for payload type " << type << std::endl;
        }
        catch (const std::bad_alloc&)
        {
            std::cerr << "[ClientProtocol] Memory allocation failed while decoding message!" << std::endl;
        }
        catch (const std::exception& e)
        {
            std::cerr << "[ClientProtocol] Error decoding message: " << e.what() << std::endl;
        }
        catch (...)
        {
            std::cerr << "[ClientProtocol] Unknown error while handling message!" << std::endl;
        }
    }
};
