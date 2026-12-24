#ifndef INPUT_FUNCTIONS_H
#define INPUT_FUNCTIONS_H

#include "input_validation.h"
#include <iostream>
#include <string>
#include <print>
#include <cstdio>

namespace InputType
{
    // General-purpose input: int, double, char, etc.
    template <typename T>
    T getS()
    {
        T input{};

        while (true)
        {
            std::cin >> input;

            if (!InputValidation::consumeRemainingLine())
            {
                std::print(stderr, "Invalid input. Please try again: ");
                continue;
            }

            if (!InputValidation::validateRemainingInput())
            {
                std::print(stderr, "Invalid input. Please try again: ");
                continue;
            }

            InputValidation::validateExtraction();

            return input;
        }
    }

    // Unsigned numeric integer input.
    template <typename T>
    T getU()
    {
        T input{};

        while (true)
        {
            std::cin >> std::ws;

            if (std::cin.peek() == '-')
            {
                InputValidation::discardLine();

                std::print(stderr,
                    "Negative values are not allowed. Please try again: ");

                continue;
            }

            std::cin >> input;

            if (!InputValidation::consumeRemainingLine())
            {
                std::print(stderr, "Invalid input. Please try again: ");
                continue;
            }

            if (!InputValidation::validateRemainingInput())
            {
                std::print(stderr, "Invalid input. Please try again: ");
                continue;
            }

            InputValidation::validateExtraction();

            return input;
        }
    }


    inline std::string getString()
    {
        std::string input{};

        while (true)
        {
            std::getline(std::cin >> std::ws, input);

            if (!InputValidation::consumeRemainingLine())
            {
                std::print(stderr, "Invalid input. Please try again: ");
                continue;
            }

            return input;
        }
    }
}

#endif