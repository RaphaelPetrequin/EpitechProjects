/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD12-raphael.petrequin
** File description:
** Toy.hpp
*/

#pragma once

#include "Picture.hpp"
#include <iostream>

class Toy
{
    public:
        enum ToyType
        {
            BASIC_TOY,
            ALIEN,
            BUZZ,
            WOODY
        };

        class Error
        {
        public:
            enum ErrorType
            {
                UNKNOWN,
                PICTURE,
                SPEAK
            };

            ErrorType type;
            std::string _where;

            Error() : type(UNKNOWN), _where("") {}

            Error(ErrorType type, const std::string &where) : type(type), _where(where) {}

            std::string what() const;

            std::string where() const;
        };

    protected:
        ToyType _toyType;
        std::string _name;
        Picture _picture;
        Error _lastError;

    public:
        Toy();
        Toy(ToyType toyType, const std::string &toyName, const std::string &filename = "");
        Toy(const Toy &other);
        Toy &operator=(const Toy &other);
        virtual ~Toy();

        ToyType getType() const;
        virtual std::string getName() const;
        void setName(const std::string &newName);
        bool setAscii(const std::string &filename);
        void setAsciiFromOperator(const std::string &filename);
        virtual std::string getAscii() const;

        virtual bool speak(const std::string &statement);
        virtual bool speak_es(const std::string &statement);

        Error getLastError() const { return _lastError; }
};

std::ostream &operator<<(std::ostream &os, const Toy &toy);

Toy &operator<<(Toy &toy, const std::string &newPicture);
