#include "character_creation.h"
#include "input_validation/input_functions.h"
#include "default_class_setup.h"
#include "character/character.h"
#include <print>
#include <string>
#include <cassert>
#include <cstdlib>

namespace CharacterCreation
{
    namespace 
    {
        Character::CharacterClass chooseCharacterClass()
        {
            std::println("A. Wretch");
            std::println("B. Bandit");
            std::println("C. Prisoner");
            std::println("D. Vagabond");
            std::print("\nEnter a letter (A-D) to choose your character: ");

            using enum Character::CharacterClass;

            while (true)
            {
                switch (InputType::getS<char>())
                {
                case 'a':
                case 'A':       return Wretch;
                case 'b':
                case 'B':       return Bandit;
                case 'c':
                case 'C':       return Prisoner;
                case 'd':
                case 'D':       return Vagabond; 
                default:        std::print("Choose an available character: ");
                }
            }
        }

        constexpr void initializeClassSetup(
            Character::Stats& stats,
            Character::CombatAttributes& attributes,
            Character::CharacterClass characterClass)
        {
            using namespace DefaultClassSetup;
            using enum Character::CharacterClass;

            switch (characterClass)
            {
            case Wretch:   stats = DefaultStats::wretch;   attributes = DefaultAttributes::wretch;   return;
            case Bandit:   stats = DefaultStats::bandit;   attributes = DefaultAttributes::bandit;   return;
            case Prisoner: stats = DefaultStats::prisoner; attributes = DefaultAttributes::prisoner; return;
            case Vagabond: stats = DefaultStats::vagabond; attributes = DefaultAttributes::vagabond; return;
            }

            assert(false && "Undefined character class");
            std::abort();
        }                                                           
    }

    void initializeCharacter(Character::Player& player)
    {
        std::print("Name your character: ");
        player.name = InputType::getString();

        player.characterClass = chooseCharacterClass();

        initializeClassSetup(player.stats, player.attributes, player.characterClass);
    }
}

            /*
            attributes = wretch;       
            attributes = bandit;       
            attributes = prisoner;     
            attributes = vagabond;
            */    