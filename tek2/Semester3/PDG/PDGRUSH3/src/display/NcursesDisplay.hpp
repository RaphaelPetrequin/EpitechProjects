/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** NcursesDisplay.hpp
*/

#pragma once
#include "IDisplay.hpp"
#include <sys/ioctl.h>
#include <ncurses.h>
#include <unistd.h>
#include <signal.h>
#include <string>
#include <array>
#include <csignal>
#include <ncurses.h>
#include <unistd.h>
#include "helper/NcursesHelper.hpp"
#include "helper/NcursesPrinter.hpp"
#include <algorithm>


class NcursesDisplay : public IDisplay {
public:
    NcursesDisplay(std::array<IModule *, 7> _modules);
    ~NcursesDisplay() override;

    void run() override;
    void handleResize(int signum);
    void getTerminalSize();


private:
    int rows, cols;
    int moduleRequiredRow;

    static NcursesDisplay* instance;
    int DisplayModule(int i, int pos);
    void runLoop();
    static void staticHandleResize(int signum) {
        if (instance != nullptr) {
            instance->handleResize(signum);
        }
    }
};