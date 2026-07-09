/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Audio implementation with conditional compilation for client/server
*/

#include "game/audio/Audio.hpp"

#ifdef SERVER_MODE
    // Server implementation - no-op functions
    namespace game::audio
    {
        void playShot() { /* no-op on server */ }
        void playExplosion() { /* no-op on server */ }
        void playButton() { /* no-op on server */ }
        void playButtonHover() { /* no-op on server */ }
        void playBossAlert() { /* no-op on server */ }
    }
#else
    // Client implementation using raylib
    #include "config/ConfigLoader.hpp"

    #define RAYLIB_NO_WINDOWS_H
    #include "raylib.h"

    namespace game::audio
    {
        void playShot()
        {
            if (!IsAudioDeviceReady())
                return;

            static bool  shotLoaded = false;
            static Sound shotSound;
            if (!shotLoaded)
            {
                shotSound  = LoadSound("assets/sounds/shots/shot2.wav");
                shotLoaded = (shotSound.frameCount > 0);
            }
            if (!shotLoaded)
                return;

            // Reload config each time to get updated volume settings
            game::config::ConfigLoader cfg("config/game.cfg");
            cfg.load();
            float sfxVol = cfg.getFloat("sfxVolume", 0.0f) / 200.0f;
            SetSoundVolume(shotSound, sfxVol);
            PlaySound(shotSound);
        }

        void playExplosion()
        {
            if (!IsAudioDeviceReady())
                return;

            static bool  explosionLoaded = false;
            static Sound explosionSound;
            if (!explosionLoaded)
            {
                explosionSound  = LoadSound("assets/sounds/explosion.wav");
                explosionLoaded = (explosionSound.frameCount > 0);
            }
            if (!explosionLoaded)
                return;

            // Reload config each time to get updated volume settings
            game::config::ConfigLoader cfg("config/game.cfg");
            cfg.load();
            float sfxVol = cfg.getFloat("sfxVolume", 50.0f) / 50.0f;
            SetSoundVolume(explosionSound, sfxVol);
            PlaySound(explosionSound);
        }

        void playButton()
        {
            if (!IsAudioDeviceReady())
                return;

            static bool  buttonLoaded = false;
            static Sound buttonSound;
            if (!buttonLoaded)
            {
                buttonSound  = LoadSound("assets/sounds/button.wav");
                buttonLoaded = (buttonSound.frameCount > 0);
            }
            if (!buttonLoaded)
                return;

            // Reload config each time to get updated volume settings
            game::config::ConfigLoader cfg("config/game.cfg");
            cfg.load();
            float sfxVol = cfg.getFloat("sfxVolume", 0.0f) / 200.0f;
            SetSoundVolume(buttonSound, sfxVol);
            PlaySound(buttonSound);
        }

        void playScreenReaderSound(const std::string& name)
        {
            if (!IsAudioDeviceReady())
                return;

            static std::map<std::string, Sound> sounds;
            static std::map<std::string, bool> loaded;

            if (!loaded[name])
            {
                std::string path = "assets/sounds/accessibility/" + name + ".wav";
                Sound s = LoadSound(path.c_str());
                if (s.frameCount > 0) {
                    sounds[name] = s;
                    loaded[name] = true;
                } else {
                    return;
                }
            }
            game::config::ConfigLoader cfg("config/game.cfg");
            cfg.load();
            float sfxVol = cfg.getFloat("sfxVolume", 100.0f) / 100.0f;

            SetSoundVolume(sounds[name], sfxVol);
            PlaySound(sounds[name]);
        }

        void playBossAlert()
        {
            if (!IsAudioDeviceReady())
                return;

            static bool  bossAlertLoaded = false;
            static Sound bossAlertSound;
            if (!bossAlertLoaded)
            {
                bossAlertSound  = LoadSound("assets/sounds/boss_alerte.mp3");
                bossAlertLoaded = (bossAlertSound.frameCount > 0);
            }
            if (!bossAlertLoaded)
                return;

            // Reload config each time to get updated volume settings
            game::config::ConfigLoader cfg("config/game.cfg");
            cfg.load();
            float sfxVol = cfg.getFloat("sfxVolume", 50.0f) / 100.0f;
            SetSoundVolume(bossAlertSound, sfxVol);
            PlaySound(bossAlertSound);
        }

    }
#endif
