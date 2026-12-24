#ifndef DEFAULT_CLASS_SETUP_H
#define DEFAULT_CLASS_SETUP_H

#include "character/character.h"
#include <optional>

namespace DefaultClassSetup
{
    namespace DefaultStats
    {
        inline constexpr Character::Stats wretch
        {
            .health  {.current{500}, .maximum{500}},
            .fp      {.current{200}, .maximum{200}},
            .stamina {.current{300}, .maximum{300}},
        };

        inline constexpr Character::Stats bandit
        {
            .health  {.current{450}, .maximum{450}},
            .fp      {.current{200}, .maximum{200}},
            .stamina {.current{350}, .maximum{350}},
        };

        inline constexpr Character::Stats prisoner
        {
            .health  {.current{500}, .maximum{500}},
            .fp      {.current{300}, .maximum{300}},
            .stamina {.current{200}, .maximum{200}},
        };

        inline constexpr Character::Stats vagabond
        {
            .health  {.current{600}, .maximum{600}},
            .fp      {.current{150}, .maximum{150}},
            .stamina {.current{250}, .maximum{250}},
        };
    }

    namespace DefaultAttributes
    {
        inline constexpr Character::CombatAttributes wretch
        {
            .effects{{0}, {0}, {std::nullopt}},
            .actionStatus{.baseActionAllowance{2}},
            .baseAttack{100},
            .baseArmor{20},
        };

        inline constexpr Character::CombatAttributes bandit
        {
            .effects{{0}, {0}, {std::nullopt}},
            .actionStatus{{2}},
            .baseAttack{125},
            .baseArmor{10},
        };

        inline constexpr Character::CombatAttributes prisoner
        {
            .effects{{0}, {0}, {std::nullopt}},
            .actionStatus{{2}},
            .baseAttack{95},
            .baseArmor{15},
        };

        inline constexpr Character::CombatAttributes vagabond
        {
            .effects{{0}, {0}, {std::nullopt}},
            .actionStatus{{2}},
            .baseAttack{80},
            .baseArmor{30},
        };
    }
}

#endif