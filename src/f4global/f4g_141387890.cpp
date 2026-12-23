#include "f4_common.h"
#include "Actor.h"

namespace BSScript {
class IVirtualMachine;
}

class ExtraDataList
{
public:
    void FUN_140095ea0(bool abAllow);   // stores the choice in an extra data entry
};

namespace GameScript {

// src: STRING "AllowPCDialogue" (native function of the script class Actor)
void AllowPCDialogue(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, bool abAllow)
{
    apActor->spExtraList.pPtr->FUN_140095ea0(abAllow);
}

}
