/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** asioWrapper wrapper implementation
*/

#ifdef _WIN32
    #ifndef _WIN32_WINNT
        #define _WIN32_WINNT 0x0601 // Windows 7 target
    #endif

    #define ASIO_STANDALONE // when using Asio in standalone mode
    
    #include <winsock2.h> // MUST be included before windows.h
    #include <windows.h>
    #include <ws2tcpip.h>
#endif

#include "asioWrapper/asioWrapper.hpp"

#include <iostream>

asioWrapper::asioWrapper(asio::io_context& io, unsigned short port)
    : _io(io), _socket(io)
{
    try
    {
        _socket.open(udp::v4());

        if (port > 0)
        {
            // SERVER MODE
            udp::endpoint endpoint(udp::v4(), port);
            _socket.bind(endpoint);
            std::cout << "[ASIO] Server listening on 0.0.0.0:" << port << std::endl;
        }
        else
        {
            std::cout << "[ASIO] Client socket opened (no bind)" << std::endl;
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "[ASIO ERROR] Socket init failed: " << e.what() << std::endl;
        throw;
    }
}

asioWrapper::~asioWrapper()
{
}

asio::io_context& asioWrapper::getContext()
{
    return _io;
}

udp::socket& asioWrapper::getSocket()
{
    return _socket;
}

void asioWrapper::send(const void* data, size_t size, const udp::endpoint& endpoint)
{
    asio::error_code ec;
    _socket.send_to(asio::buffer(data, size), endpoint, 0, ec);
    if (ec)
    {
        std::cerr << "Send failed: " << ec.message() << std::endl;
    }
}

size_t asioWrapper::receive(void* buffer, size_t max_size, udp::endpoint& sender, std::error_code& ec)
{
    return _socket.receive_from(asio::buffer(buffer, max_size), sender, 0, ec);
}

void asioWrapper::async_receive(std::function<void(const std::vector<uint8_t>&, const udp::endpoint&)> handler)
{
    if (!_socket.is_open())
    {
        return; // stop recursion if socket closed
    }

    auto sender = std::make_shared<udp::endpoint>();
    _socket.async_receive_from(
        asio::buffer(_recv_buffer),
        *sender,
        [this, handler, sender](std::error_code ec, std::size_t bytes_recvd) {
            if (!ec && bytes_recvd > 0)
            {
                std::vector<uint8_t> data(_recv_buffer.begin(), _recv_buffer.begin() + bytes_recvd);
                handler(data, *sender);
            }
            // only schedule the next receive if socket is still open
            if (_socket.is_open())
            {
                async_receive(handler);
            }
        });
}
