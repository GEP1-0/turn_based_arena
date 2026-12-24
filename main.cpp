#include "input_validation/input_functions.h"
#include "character/character_display.h"
#include "character/character.h"
#include "character/character_creation.h"
#include "combat/combat.h"
#include <print>
#include <optional>

void playerVsPlayer() // Player against another player 
{
    Character::Player player1{};
    CharacterCreation::initializeCharacter(player1);
    CharacterDisplay::printPlayer(player1);

    Character::Player player2{};
    CharacterCreation::initializeCharacter(player2);
    CharacterDisplay::printPlayer(player2);

    //
}

void playerVsComputer() // Player against the computer
{

}


int main()
{
    playerVsPlayer();
    playerVsComputer();

	return 0;
}
