#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>

namespace Character
{
    enum class CharacterClass
    {
        Wretch,
        Bandit,
        Prisoner,
        Vagabond,
    };

    enum class Rank
    {
        E,
        D,
        C,
        B,
        A,
        S,
    };

    struct Resource
    {
        int current{};
        int maximum{};
    };

    struct Stats
    {
        Resource health{};
        Resource fp{};
        Resource stamina{};
    };

    enum class StatusAilment
    {
        None,
        Poison,
        Frost,
        Bleed,
    };

    struct Effects
    {
        double buffValue{};
        double debuffValue{};
        StatusAilment ailment{StatusAilment::None};
    };

    struct CombatAttributes
    {
        Effects effects{};
        int baseAttack{};
        int baseArmor{};
    };

    struct Player
    {
        std::string name{};
        Stats stats{};
        CombatAttributes attributes{};
        CharacterClass characterClass{CharacterClass::Wretch};
        Rank rank{Rank::E};
    };
}

#endif
