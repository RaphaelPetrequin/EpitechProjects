/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** asioWrapper wrapper around ASIO
*/

#pragma once

#include <array>
#include <asio.hpp>
#include <functional>
#include <iostream>
#include <string>
#include <system_error>
#include <vector>

using asio::ip::udp;

/**
 * @brief Simple wrapper for ASIO networking.
 *
 * This class centralizes socket creation, sending, and receiving
 * operations for UDP networking. It abstracts ASIO usage so higher-level
 * code (Server, Protocol, Client) does not depend directly on ASIO.
 */
class asioWrapper
{
  private:
    asio::io_context&         _io;          /**< Reference to ASIO IO context */
    udp::socket               _socket;      /**< UDP socket */
    std::array<uint8_t, 1024> _recv_buffer; /**< Buffer used for async receive */

  public:
    /**
     * @brief Construct a new asioWrapper object
     *
     * @param io Reference to ASIO IO context
     * @param port If non-zero, binds socket to this port (server mode), otherwise opens unbound socket (client mode)
     */
    asioWrapper(asio::io_context& io, unsigned short port = 0);

    ~asioWrapper();

    /**
     * @brief Get the underlying ASIO IO context
     * @return Reference to asio::io_context
     */
    asio::io_context& getContext();

    /**
     * @brief Get the underlying UDP socket
     * @return Reference to udp::socket
     */
    udp::socket& getSocket();

    /**
     * @brief Send raw data to a UDP endpoint
     *
     * @param data Pointer to data to send
     * @param size Size of the data in bytes
     * @param endpoint Destination UDP endpoint
     */
    void send(const void* data, size_t size, const udp::endpoint& endpoint);

    /**
     * @brief Receive raw data from a UDP endpoint
     *
     * @param buffer Pointer to buffer where data will be stored
     * @param max_size Maximum number of bytes to receive
     * @param sender Endpoint of the sender
     * @param ec Error code set if receive fails
     * @return Number of bytes received
     */
    size_t receive(void* buffer, size_t max_size, udp::endpoint& sender, std::error_code& ec);

    /**
     * @brief High-level async receive
     *
     * Continuously waits for incoming UDP packets and calls the handler
     * with the received data and sender endpoint.
     *
     * @param handler Function called on data reception
     */
    void async_receive(std::function<void(const std::vector<uint8_t>&, const udp::endpoint&)> handler);
};
