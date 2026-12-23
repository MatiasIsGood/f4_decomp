// src/f4staging/f4blk_140d80000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d80290
namespace f4m_140d80290 {
struct Actor;
struct Entry;
struct Node;

struct Actor
{
    void InitiateSummonCreatureDefendPackage(void*);

    virtual void unknown000();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual int64_t unknown2d8();
    virtual int64_t unknown2e0();

    uint8_t unknown008[0x2f8];
    void* unknown300;
};

struct Entry
{
    uint8_t unknown000[0x28];
    uint16_t unknown028;
};

struct Node
{
    uint8_t unknown000[0x68];
    uint64_t unknown068;
};

extern float DAT_14371c278;
extern float DAT_14371c290;
void FUN_140717db0(Node*, bool);  // TESPackage::SetScriptPackage (src: PDB 1.10.155)
Node* FUN_140d7f780(void*);  // Actor::GetCurrentEditorPackage (src: PDB 1.10.155)
Node* FUN_140d81ad0(Actor*, void*, void*, Node*, float, float, bool, bool);  // Actor::InitiateEscortFollowerPackage (src: PDB 1.10.155)
Entry* FUN_140e72d30(void*);  // AIProcess::GetActorPackageThatIsRunning (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, class names)
void Actor::InitiateSummonCreatureDefendPackage(void* object)
{
    int64_t value;
    Node* node;
    Entry* entry;

    if (object != NULL && (value = this->unknown2e0()) == 0 && (value = this->unknown2d8()) == 0)
    {
        node = FUN_140d7f780(object);
        node = FUN_140d81ad0(this, object, NULL, node, DAT_14371c278, DAT_14371c290, false, true);
        entry = FUN_140e72d30(this->unknown300);
        if (entry != NULL && node != NULL)
        {
            FUN_140717db0(node, true);
            entry->unknown028 = entry->unknown028 & 0xfc80;
            node->unknown068 = 0;
        }
    }
}
}   // namespace f4m_140d80290
