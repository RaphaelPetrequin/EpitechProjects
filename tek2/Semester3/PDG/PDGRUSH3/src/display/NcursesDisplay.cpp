/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** NcursesDisplay.cpp
*/


#include <sys/ioctl.h>
#include "NcursesDisplay.hpp"
#include "Krell.hpp"

NcursesDisplay* NcursesDisplay::instance = nullptr;

NcursesDisplay::NcursesDisplay(std::array<IModule *, 7> modules) : IDisplay(NCURSES, modules) {
    instance = this;
    moduleRequiredRow = -1;
    selectedModule = 0;
    signal(SIGWINCH, staticHandleResize);

    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    NcursesHelper::startColor();
    NcursesHelper::setColor(1);
    getTerminalSize();
}

NcursesDisplay::~NcursesDisplay() {
    endwin();
    instance = nullptr;
}


int NcursesDisplay::DisplayModule(int i, int pos)
{
    std::string title = " " + _modules[i]->getTitle() + " ";
    NcursesPrinter::printTitle(title, i == selectedModule, cols, pos, !_modules[i]->isEnabled());

    if (!_modules[i]->isEnabled()) return  2;

    std::string info = _modules[i]->getInformations(cols);
    if (info.empty()) return 0;


    mvprintw(pos + 1, 0, "%s", info.c_str());
    _modules[i]->update();
    return std::count(info.begin(), info.end(), '\n') + 1;
}

void NcursesDisplay::runLoop()
{
    int pos = 0;

    clear();
    if (_displayDetails) {
        _modules[selectedModule]->update();
        std::string details = _modules[selectedModule]->getDetails(cols);
        NcursesPrinter::printDetailsTitle(_modules[selectedModule]->getTitle(), cols);
        NcursesPrinter::printDetailsExit(cols, 2 + std::count(details.begin(), details.end(), '\n'));
        mvprintw(2, 0, "%s", details.c_str());
        refresh();
        return;
    }

    if (rows < moduleRequiredRow || cols < 40) {
        mvprintw(rows / 2, (cols - 4) / 2, "%s", "Invalid size to display selected modules");
        refresh();
        return;
    }

    for (int i = 0; i < 7; i++) {
        pos += DisplayModule(i, pos);
    }
    
    std::string separator(cols, '=');
    mvprintw(pos, 0, "%s", separator.c_str());
    moduleRequiredRow = pos;
    refresh();
}


void NcursesDisplay::run()
{
    int ch;
    nodelay(stdscr, TRUE);
    int sleepTime = 1000000;

    while (1) {
        ch = getch();
        sleepTime = 1000000;
        switch (ch) {
            case KEY_RIGHT:
                displayHandleEvent(RIGHT);
                sleepTime = 0;
                break;
            case KEY_LEFT:
                displayHandleEvent(LEFT);
                sleepTime = 0;
                break;
            case KEY_UP:
                displayHandleEvent(UP);
                sleepTime = 0;
                break;
            case KEY_DOWN:
                displayHandleEvent(DOWN);
                sleepTime = 0;
                break;
            case '\n':
                displayHandleEvent(CLOSE);
                sleepTime = 0;
                break;
            case 'd':
                displayHandleEvent(DETAILS);
                sleepTime = 0;
                break;
            case 'q':
                return;
            case 'm':
                Krell::switchDisplayMode();
                sleepTime = 0;
                return;
        }
        usleep(sleepTime);
        runLoop();
    }
}


void NcursesDisplay::getTerminalSize() {
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0) {
        rows = ws.ws_row;
        cols = ws.ws_col;
    }
}

void NcursesDisplay::handleResize(int) {
    clear();
    getTerminalSize();
    resize_term(rows, cols);
}
