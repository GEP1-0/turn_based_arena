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

    enum class Ranks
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

    struct RankStatus
    {
        Ranks rank{Ranks::E};
        int xp{};
    };

    struct Player
    {
        std::string name{};
        CombatAttributes attributes{};
        Stats stats{};
        CharacterClass characterClass{CharacterClass::Wretch};
        RankStatus rankStatus{}; 
        bool isDefeated{false};
    };

    class AccessPlayer
    {
    public:

    private:

        Player player{};
    };
}

#endif
