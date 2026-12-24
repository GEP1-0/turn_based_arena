#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>
#include <optional>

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
        Poison,
        Frost,
        Bleed,
    };

    struct Effects
    {
        double buffValue{};
        double debuffValue{};
        std::optional<StatusAilment> ailment{};
    };

    struct ActionStatus
    {
        int baseActionAllowance{};
        bool canAct{true};
    };

    struct CombatAttributes
    {
        Effects effects{};
        ActionStatus actionStatus{};
        int baseAttack{};
        int baseArmor{};
    };

    struct Player
    {
        std::string name{};
        CombatAttributes attributes{};
        Stats stats{};
        CharacterClass characterClass{CharacterClass::Wretch};
        Rank rank{Rank::E};
        bool isDefeated{false};
    };
}

#endif
