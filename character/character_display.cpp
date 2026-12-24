#include "character/character_display.h"
#include "character/character.h"
#include <print>
#include <string_view>

namespace CharacterDisplay
{
    namespace
    {
        constexpr std::string_view getClassName(
            Character::CharacterClass characterClass)
        {
            using enum Character::CharacterClass;

            switch (characterClass)
            {
            case Wretch:   return "Wretch";
            case Bandit:   return "Bandit";
            case Prisoner: return "Prisoner";
            case Vagabond: return "Vagabond";
            }

            return "Unknown";
        }

        constexpr std::string_view getRankName(Character::Ranks rank)
        {
            using enum Character::Ranks;

            switch (rank)
            {
            case E: return "E";
            case D: return "D";
            case C: return "C";
            case B: return "B";
            case A: return "A";
            case S: return "S";
            }

            return "Unknown";
        }

        constexpr std::string_view getAilmentName(
            std::optional<Character::StatusAilment> ailment)
        {
            if (!ailment)
                return "None";

            using enum Character::StatusAilment;

            switch (*ailment)
            {
            case Poison: return "Poison";
            case Frost:  return "Frost";
            case Bleed:  return "Bleed";
            }

            return "Unknown";
        }
    }

    void printPlayer(const Character::Player& player)
    {
        std::println("\n================================");
        std::println("        CHARACTER PROFILE");
        std::println("================================");

        std::println("Name:  {}", player.name);
        std::println("Class: {}", getClassName(player.characterClass));

        std::println("\n--- Rank Status ---");

        std::println("Rank:  {}", getRankName(player.rankStatus.rank));
        std::println("XP:  {}", player.rankStatus.xp);

        std::println("\n--- Resources ---");

        std::println("Health:  {}/{}",
            player.stats.health.current,
            player.stats.health.maximum);

        std::println("FP:      {}/{}",
            player.stats.fp.current,
            player.stats.fp.maximum);

        std::println("Stamina: {}/{}",
            player.stats.stamina.current,
            player.stats.stamina.maximum);

        std::println("\n--- Combat Attributes ---");

        std::println("Base Attack: {}", player.attributes.baseAttack);
        std::println("Base Armor:  {}", player.attributes.baseArmor);
        std::println("Base Actions per Round: {}",
            player.attributes.actionStatus.baseActionAllowance);

        std::println("\n--- Status ---");

        std::println("Can Act:  {}", player.attributes.actionStatus.canAct);
        std::println("Defeated: {}", player.isDefeated);

        std::println("\n--- Effects ---");

        std::println("Buff:    {:.1f}%",
            player.attributes.effects.buffValue * 100.0);

        std::println("Debuff:  {:.1f}%",
            player.attributes.effects.debuffValue * 100.0);

        std::println("Ailment: {}",
            getAilmentName(player.attributes.effects.ailment));

        std::println("================================");
    }
}
