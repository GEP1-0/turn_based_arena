#include "combat/combat.h"
#include "character/character.h"
#include "random/random.h"
#include <print>
#include <optional>

namespace Combat
{
    namespace
    {
        bool rollForPlayerStart()
        {
            return static_cast<bool>(Random::get(0, 1));
        }

        bool whichPlayerRound(int round, bool canActFirstPlayer,
                                         bool canActPlayerSecondPlayer)
        {
            
        }

        void startRound(Character::Player& player)
        {

        }
    }

    void initializeCombat(Character::Player& play1,
                          Character::Player& play2)
    {
        const bool playerOneStarts{ rollForPlayerStart() };
        Character::Player& firstPlayer{playerOneStarts ? play1 : play2};
        std::println("{} goes first", firstPlayer.name);

        Character::Player& secondPlayer{ playerOneStarts ? play2 : play1 };
        std::println("{} goes second", secondPlayer.name);

        bool whichPlayerGoes{true};

        for (int round{1}; !(firstPlayer.isDefeated) && 
                           !(secondPlayer.isDefeated); round++)
        {
            switch (whichPlayerGoes)
            {
            case true:
                startRound(firstPlayer);
                break;

            case false:
                startRound(secondPlayer);
                break;
            }

            whichPlayerGoes = whichPlayerRound(round,
                              firstPlayer.attributes.actionStatus.canAct, 
                              secondPlayer.attributes.actionStatus.canAct);
        }
    }
}


        //while(play1.stats.health.current > 0 && play1.stats.health.current > 0)
