// src/f4staging/f4blk_140c40000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c41300
namespace f4m_140c41300 {
class ActorValueInfo;
struct Owner_140c2a760;

class BSFixedString {
public:
    const char* data;
};

class ActorValueOwner_140c41300 {
public:
    virtual void v0();
    virtual float GetValue(const ActorValueInfo& akInfo);
};

struct Player_140c41300 {
    char pad[0x58];
    ActorValueOwner_140c41300 avOwner;
};

class PipboyValue_140c41300 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void OnChanged();
    char pad08[0x10];
    float value;
};

extern const char* DAT_145a69c40;
extern Player_140c41300* DAT_145aa4388;

void* ScatterTableFindValue_140c2a760(Owner_140c2a760* owner, const uint64_t& key);

class PipboyStatsData {
public:
    char pad[0xc8];
    Owner_140c2a760* rPlayerStatsObject;

private:
    void UpdateEntry(const ActorValueInfo& arActorValue);
    const BSFixedString& GetKeyByActorValue(const ActorValueInfo& arActorValue);
};

// src: PC_PDB_2019 0x140c41300
void PipboyStatsData::UpdateEntry(const ActorValueInfo& arActorValue)
{
    const BSFixedString& key = GetKeyByActorValue(arActorValue);
    if (key.data != DAT_145a69c40) {
        float fValue = DAT_145aa4388->avOwner.GetValue(arActorValue);
        PipboyValue_140c41300* member = (PipboyValue_140c41300*)ScatterTableFindValue_140c2a760(rPlayerStatsObject, *(const uint64_t*)&key);
        if (member->value != fValue) {
            member->value = fValue;
            member->OnChanged();
        }
    }
}
}   // namespace f4m_140c41300
