/*
** EPITECH PROJECT, 2025
** R-Type Client main
** File description:
** main client entry
*/

#ifdef _WIN32
    #ifndef _WIN32_WINNT
        #define _WIN32_WINNT 0x0601 // Windows 7 target
    #endif

    #define ASIO_STANDALONE
    #include <conio.h>
    // #define RAYLIB_NO_WINDOWS_H

    #include <winsock2.h> // must be before windows.h
    #include <windows.h>
    #include <ws2tcpip.h>
#else
    #include <signal.h>
    #include <termios.h>
    #include <unistd.h>
#endif

#include "client/client.hpp"
#include "exception/ClientException.hpp"

#include <atomic>
#include <iostream>
#include <thread>

namespace
{
    std::atomic<bool> g_running{true}; ///< Flag used for graceful shutdown

#ifndef _WIN32
    struct termios origTerm; ///< Original terminal attributes

    void restoreTerminal()
    {
        tcsetattr(STDIN_FILENO, TCSANOW, &origTerm);
    }

    void disableCtrlCEcho()
    {
        tcgetattr(STDIN_FILENO, &origTerm);
        atexit(restoreTerminal);

        struct termios newTerm = origTerm;
        newTerm.c_lflag &= ~ECHOCTL;
        tcsetattr(STDIN_FILENO, TCSANOW, &newTerm);
    }

    void signalHandler(int signum)
    {
        g_running = false;
        std::cout << "\nSignal received, shutting down...\n";
        restoreTerminal();
    }
#else
    void disableCtrlCEcho()
    {
        // No action needed on Windows
    }

    BOOL WINAPI ConsoleHandler(DWORD signal)
    {
        if (signal == CTRL_C_EVENT || signal == CTRL_CLOSE_EVENT)
        {
            g_running = false;
            std::cout << "\nSignal received, shutting down...\n";
        }
        return TRUE;
    }
#endif

} // namespace

client::Client GetClient()
{
#ifdef _WIN32
    return client::Client("./r-type_game.dll");
#elif defined(__APPLE__)
    return client::Client("./libr-type_game.dylib");
#else
    return client::Client("./libr-type_game.so");
#endif
}

int main()
{
#ifdef DEBUG
    std::cout << "Running in Debug mode" << std::endl;
#else
    std::cout << "Running in Release mode" << std::endl;
#endif
    try
    {
        client::Client c = GetClient();

        disableCtrlCEcho();

#ifndef _WIN32
        struct sigaction sa{};
        sa.sa_handler = signalHandler;
        sa.sa_flags   = SA_RESTART;
        sigemptyset(&sa.sa_mask);
        sigaction(SIGINT, &sa, nullptr);
        sigaction(SIGTERM, &sa, nullptr);
#else
        SetConsoleCtrlHandler(ConsoleHandler, TRUE);
#endif

        LOG_INFO_TO_FILE("Starting main game loop");
        c.gameLoop(g_running);

        // Tell network thread to stop and join it
        c.stopNetwork();
    }
    catch (const ClientException& e)
    {
        std::cerr << "ClientException: " << e.what() << std::endl;
        return 1;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Exception: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
