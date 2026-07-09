/*
** EPITECH PROJECT, 2025
** server main
** File description:
** main server entry
*/

#include "server/server.hpp"

#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>
#include "config/RuntimeConfig.hpp"

#ifndef _WIN32
#include <csignal>
#include <termios.h>
#include <unistd.h>
#endif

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
        // Not needed on Windows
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

static Server getServer(asio::io_context& io_context, short port, int stage = 1)
{
    std::string gameLibPath;

#ifdef _WIN32
    gameLibPath = "./r-type_game_server.dll";
#elif defined(__APPLE__)
    gameLibPath = "./libr-type_game_server.dylib";
#else
    gameLibPath = "./libr-type_game_server.so";
#endif

    return Server(io_context, port, gameLibPath, stage);
}

static void parseArgs(int argc, char** argv, int& outPort, int& outDifficulty, int &outStage)
{
    for (int i = 1; i < argc; ++i)
    {
        std::string a(argv[i]);
        if ((a == "-p" || a == "--port") && i + 1 < argc)
        {
            outPort = std::atoi(argv[++i]);
        }
        else if ((a == "-d" || a == "--difficulty") && i + 1 < argc)
        {
            outDifficulty = std::atoi(argv[++i]);
        }
        else if ((a == "-s" || a == "--stage") && i + 1 < argc)
        {
            outStage = std::atoi(argv[++i]);
        }
        else if ((a == "-h" || a == "--help"))
        {
            std::cout << "Usage: " << argv[0] << " [options]\n"
                      << "Options:\n"
                      << "  -p, --port <port>           Specify the server port (default: 12345)\n"
                      << "  -d, --difficulty <level>    Set game difficulty (1: easy, 2: normal, 3: hardcore; default: 2)\n"
                      << "  -s, --stage <stage>         Set game stage (default: 1)\n"
                      << "  -h, --help                  Show this help message\n";
            exit(0);
        }
    }
}

int main(int argc, char** argv)
{
    try
    {
        int port       = 12345;
        int difficulty = 2; // 1 easy, 2 normal, 3 hardcore
        int stage      = 0; // 0 classic, 1 endless, 2 boss
        parseArgs(argc, argv, port, difficulty, stage);

        // Set runtime difficulty before game creation
        game::config::RuntimeConfig::setDifficulty(difficulty);

        asio::io_context io_context;
        Server           server = getServer(io_context, static_cast<short>(port), stage);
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

        std::cout << "Server started on port " << port << ", waiting for clients... (difficulty=" << difficulty << ")" << std::endl;

        // Networking thread (handles ASIO async operations)
        std::thread networkThread([&]() {
            while (g_running)
                io_context.poll();
        });

        // Game loop runs on the main thread — safe for Raylib
        server.gameLoop(g_running);

        // Clean shutdown
        g_running = false;
        io_context.stop();

        if (networkThread.joinable())
            networkThread.join();

        std::cout << "Server shutting down..." << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Exception: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
