/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** flatbuffersHelper
*/

#pragma once

#define FLATBUFFERS_TRACK_VERIFIER_BUFFER_SIZE 1
#define FLATBUFFERS_CPP98_STL                  1

#ifdef _WIN32
    #include <windows.h>
    #ifdef CALLBACK
        #undef CALLBACK
    #endif
#endif

#include "flatbuffersGenerated/client_generated.h"
#include "flatbuffersGenerated/server_generated.h"
#include "flatbuffersGenerated/shared_generated.h"

#include <type_traits>

/**
 * @brief Generic template for creating FlatBuffer tables
 *
 * This base template is unused directly. It exists to allow
 * SFINAE-based specialization for tables that can be created.
 *
 * @tparam Table FlatBuffer table type
 * @tparam void Unused, for SFINAE
 */
template <typename Table, typename = void>
struct CreateTableHelper
{ };

/**
 * @brief Specialization of CreateTableHelper for tables with a `state` parameter
 *
 * Provides a static `create` method that constructs FlatBuffer tables
 * depending on the Table type. Uses compile-time `if constexpr` to
 * select the correct FlatBuffers `CreateX` function.
 *
 * This allows a single uniform interface to create messages without
 * manually calling each `CreateX` function.
 *
 * @tparam Table FlatBuffer table type
 */
template <typename Table>
struct CreateTableHelper<Table, std::void_t<>>
{
    /**
     * @brief Create a FlatBuffer table instance
     *
     * Uses `if constexpr` at compile-time to determine which FlatBuffer
     * table creation function to call, based on the Table type.
     *
     * Supported types include:
     * - Server_fbs: CAN_CONNECT, CANNOT_CONNECT
     * - Client_fbs: WAITING_CONNECTION, DISCONNECTION
     * - Shared_fbs: CALLBACK, PLAYER_ALL_STATE, UP, DOWN, LEFT, RIGHT, SHOOT
     *
     * If the Table type is unsupported, a compile-time static_assert triggers.
     *
     * @tparam Args Variadic types forwarded to FlatBuffer table creation
     * @param builder Reference to FlatBufferBuilder
     * @param args Arguments forwarded to the table creation function
     * @return auto FlatBuffers offset object for the table
     *
     * @note `if constexpr` ensures only the matching branch is compiled,
     *       so unsupported branches are never instantiated at runtime.
     */
    template <typename... Args>
    static auto create(flatbuffers::FlatBufferBuilder& builder, Args&&... args)
    {
        /* Server FBS Table */
        if constexpr (std::is_same_v<Table, Shared_fbs::CALLBACK>)
            return Shared_fbs::CreateCALLBACK(builder, std::forward<Args>(args)...);
        else if constexpr (std::is_same_v<Table, Server_fbs::CAN_CONNECT>)
            return Server_fbs::CreateCAN_CONNECT(builder, std::forward<Args>(args)...);
        else if constexpr (std::is_same_v<Table, Server_fbs::CANNOT_CONNECT>)
            return Server_fbs::CreateCANNOT_CONNECT(builder, std::forward<Args>(args)...);

        /* Client FBS Table */
        else if constexpr (std::is_same_v<Table, Client_fbs::WAITING_CONNECTION>)
            return Client_fbs::CreateWAITING_CONNECTION(builder, std::forward<Args>(args)...);
        else if constexpr (std::is_same_v<Table, Client_fbs::DISCONNECTION>)
            return Client_fbs::CreateDISCONNECTION(builder, std::forward<Args>(args)...);

        /* Shared FBS Table */
        else if constexpr (std::is_same_v<Table, Shared_fbs::ENEMY_STATE>)
            return Shared_fbs::CreateENEMY_STATE(builder, std::forward<Args>(args)...);
        else if constexpr (std::is_same_v<Table, Shared_fbs::TRI_POINT_ENEMY>)
            return Shared_fbs::CreateTRI_POINT_ENEMY(builder, std::forward<Args>(args)...);

        else if constexpr (std::is_same_v<Table, Shared_fbs::PLAYER_ALL_STATE>)
            return Shared_fbs::CreatePLAYER_ALL_STATE(builder, std::forward<Args>(args)...);
        else if constexpr (std::is_same_v<Table, Shared_fbs::PLAYER_POSITIONS>)
            return Shared_fbs::CreatePLAYER_POSITIONS(builder, std::forward<Args>(args)...);

        else if constexpr (std::is_same_v<Table, Shared_fbs::UP>)
            return Shared_fbs::CreateUP(builder, std::forward<Args>(args)...);
        else if constexpr (std::is_same_v<Table, Shared_fbs::DOWN>)
            return Shared_fbs::CreateDOWN(builder, std::forward<Args>(args)...);
        else if constexpr (std::is_same_v<Table, Shared_fbs::LEFT>)
            return Shared_fbs::CreateLEFT(builder, std::forward<Args>(args)...);
        else if constexpr (std::is_same_v<Table, Shared_fbs::RIGHT>)
            return Shared_fbs::CreateRIGHT(builder, std::forward<Args>(args)...);
        else if constexpr (std::is_same_v<Table, Shared_fbs::SHOOT>)
            return Shared_fbs::CreateSHOOT(builder, std::forward<Args>(args)...);
        else if constexpr (std::is_same_v<Table, Shared_fbs::SCENE>)
            return Shared_fbs::CreateSCENE(builder, std::forward<Args>(args)...);
        else if constexpr (std::is_same_v<Table, Shared_fbs::GAME_SCORE>)
            return Shared_fbs::CreateGAME_SCORE(builder, std::forward<Args>(args)...);
        else if constexpr (std::is_same_v<Table, Shared_fbs::POWER_UP>)
            return Shared_fbs::CreatePOWER_UP(builder, std::forward<Args>(args)...);
        else
            static_assert(!std::is_same_v<Table, Table>,
                          "CreateTableHelper: unsupported Table for generic creation");
    }
};
