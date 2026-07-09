/*
** EPITECH PROJECT, 2024
** gui
** File description:
** Interpreter.hpp
*/

#pragma once

#include <string>
#include <unordered_map>
#include <functional>
#include <sstream>

#include "GameState.hpp"

/**
 * @brief A class for parsing and dispatching protocol messages from the Zappy server.
 */
class Interpreter
{
    public:
        using HandlerFunc = std::function<void(std::istringstream&)>;
        Interpreter(GameState* gameState);

        void handle(const std::string& message);

    private:
        GameState* gameState;
        std::unordered_map<std::string, HandlerFunc> handlers;

        void handle_msz(std::istringstream& iss);
        void handle_bct(std::istringstream& iss);
        void handle_tna(std::istringstream& iss);
        void handle_pnw(std::istringstream& iss);
        void handle_ppo(std::istringstream& iss);
        void handle_plv(std::istringstream& iss);
        void handle_pin(std::istringstream& iss);
        void handle_pex(std::istringstream& iss);
        void handle_pbc(std::istringstream& iss);
        void handle_pic(std::istringstream& iss);
        void handle_pie(std::istringstream& iss);
        void handle_pfk(std::istringstream& iss);
        void handle_pdr(std::istringstream& iss);
        void handle_pgt(std::istringstream& iss);
        void handle_pdi(std::istringstream& iss);
        void handle_enw(std::istringstream& iss);
        void handle_ebo(std::istringstream& iss);
        void handle_edi(std::istringstream& iss);
        void handle_sgt(std::istringstream& iss);
        void handle_sst(std::istringstream& iss);
        void handle_seg(std::istringstream& iss);
        void handle_smg(std::istringstream& iss);
        void handle_deg(std::istringstream& iss);
        void handle_suc(std::istringstream& iss);
        void handle_sbp(std::istringstream& iss);
};

