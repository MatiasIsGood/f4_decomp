#include "f4_common.h"

struct CombatRatings
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60;
    uint32_t unk68;
    uint8_t unk6c, unk6d;
    uint8_t currentRating;      // 0x6e
    uint8_t baseRating;         // 0x6f
};
class CombatController
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    CombatRatings* ratings;     // 0x48
};

#include "Actor.h"

class ActorValueInfo;

// Actor value callback: stores the new value in the combat data of an actor that is in combat.
void FUN_140df8220(Actor* actor, const ActorValueInfo&, float oldValue, float change)
{
    if (actor && change != 0.0f && actor->pCombatController)
    {
        CombatRatings* ratings = actor->pCombatController->ratings;
        ratings->currentRating = ratings->baseRating = static_cast<uint8_t>(oldValue + change);
    }
}
