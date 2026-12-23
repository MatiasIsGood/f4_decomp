// src/f4staging/f4blk_140db0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140dbd0e0
namespace f4m_140dbd0e0 {
void FUN_140e00510(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140dbd0e0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[254](arg0);
    if (result2 != 0) {
        FUN_140e00510(arg0);
    }
}
}   // namespace f4m_140dbd0e0

// @f4 0x140dbd110
namespace f4m_140dbd110 {
// src: RTTI (Actor). Virtual slot 295: marks the given target (flag 0x40000 at +0x300) unless the data from
// virtual slot 140 exists and has its bit 39 (+0x108) clear, in which case the mark is removed. Real names unknown.

struct SlotData140dbd110
{
    bool IsBit39Set() const { return (bits >> 39) & 1; }

    char unk000[0x108];
    uint64_t bits;   // 108
};

struct Target140dbd110
{
    void SetMarked(bool marked)
    {
        if (marked)
            flags |= 0x40000;
        else
            flags &= ~0x40000u;
    }

    char unk000[0x300];
    uint32_t flags;   // 300
};

// src: RTTI (Actor)
class Actor
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual SlotData140dbd110* GetSlotData();   // slot 140
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual void Unk192();
    virtual void Unk193();
    virtual void Unk194();
    virtual void Unk195();
    virtual void Unk196();
    virtual void Unk197();
    virtual void Unk198();
    virtual void Unk199();
    virtual void Unk200();
    virtual void Unk201();
    virtual void Unk202();
    virtual void Unk203();
    virtual void Unk204();
    virtual void Unk205();
    virtual void Unk206();
    virtual void Unk207();
    virtual void Unk208();
    virtual void Unk209();
    virtual void Unk210();
    virtual void Unk211();
    virtual void Unk212();
    virtual void Unk213();
    virtual void Unk214();
    virtual void Unk215();
    virtual void Unk216();
    virtual void Unk217();
    virtual void Unk218();
    virtual void Unk219();
    virtual void Unk220();
    virtual void Unk221();
    virtual void Unk222();
    virtual void Unk223();
    virtual void Unk224();
    virtual void Unk225();
    virtual void Unk226();
    virtual void Unk227();
    virtual void Unk228();
    virtual void Unk229();
    virtual void Unk230();
    virtual void Unk231();
    virtual void Unk232();
    virtual void Unk233();
    virtual void Unk234();
    virtual void Unk235();
    virtual void Unk236();
    virtual void Unk237();
    virtual void Unk238();
    virtual void Unk239();
    virtual void Unk240();
    virtual void Unk241();
    virtual void Unk242();
    virtual void Unk243();
    virtual void Unk244();
    virtual void Unk245();
    virtual void Unk246();
    virtual void Unk247();
    virtual void Unk248();
    virtual void Unk249();
    virtual void Unk250();
    virtual void Unk251();
    virtual void Unk252();
    virtual void Unk253();
    virtual void Unk254();
    virtual void Unk255();
    virtual void Unk256();
    virtual void Unk257();
    virtual void Unk258();
    virtual void Unk259();
    virtual void Unk260();
    virtual void Unk261();
    virtual void Unk262();
    virtual void Unk263();
    virtual void Unk264();
    virtual void Unk265();
    virtual void Unk266();
    virtual void Unk267();
    virtual void Unk268();
    virtual void Unk269();
    virtual void Unk270();
    virtual void Unk271();
    virtual void Unk272();
    virtual void Unk273();
    virtual void Unk274();
    virtual void Unk275();
    virtual void Unk276();
    virtual void Unk277();
    virtual void Unk278();
    virtual void Unk279();
    virtual void Unk280();
    virtual void Unk281();
    virtual void Unk282();
    virtual void Unk283();
    virtual void Unk284();
    virtual void Unk285();
    virtual void Unk286();
    virtual void Unk287();
    virtual void Unk288();
    virtual void Unk289();
    virtual void Unk290();
    virtual void Unk291();
    virtual void Unk292();
    virtual void Unk293();
    virtual void Unk294();
    virtual void UpdateTargetMark(Target140dbd110* target);   // slot 295
};

void Actor::UpdateTargetMark(Target140dbd110* target)
{
    if (target) {
        SlotData140dbd110* data = GetSlotData();
        bool marked = true;
        if (data)
            marked = data->IsBit39Set();
        target->SetMarked(marked);
    }
}
}   // namespace f4m_140dbd110

// @f4 0x140dbd1f0
namespace f4m_140dbd1f0 {
class BGSMovementType;

namespace Movement {
struct TypeData;
}

class TESRace {
public:
    bool GetMovementTypeDataForMovementType(const BGSMovementType* apMovementType, Movement::TypeData& arMovementTypeData) const;
};

class Actor {
protected:
    bool ComputeMovementType(const BGSMovementType* apBaseType, Movement::TypeData& arRetMovementTypeData) const;
    void ModifyMovementTypeBasedOnCurrentState(Movement::TypeData& arMovementTypeData) const;

public:
    uint8_t pad000[0x418];
    TESRace* pRace;   // +0x418
};

// Fills the movement type data the race gives for the base type, adjusted for the actor's current state.
// src: PC_PDB_2019 0x140dbd1f0
bool Actor::ComputeMovementType(const BGSMovementType* apBaseType, Movement::TypeData& arRetMovementTypeData) const {
    bool bResult = false;
    if (pRace && apBaseType) {
        bResult = pRace->GetMovementTypeDataForMovementType(apBaseType, arRetMovementTypeData);
        if (bResult) {
            ModifyMovementTypeBasedOnCurrentState(arRetMovementTypeData);
        }
    }
    return bResult;
}
}   // namespace f4m_140dbd1f0

// @f4 0x140dbd260
namespace f4m_140dbd260 {
extern bool DAT_143792a60;

extern bool FUN_140e47570(void* object);

struct Object
{
    uint8_t unknown000[0x300];
    void* unknown300;
};

bool FUN_140dbd260(Object* object)
{
    void* field = object->unknown300;
    if (field == nullptr)
        return false;
    if (DAT_143792a60)
        return FUN_140e47570(field);
    return false;
}
}   // namespace f4m_140dbd260

// @f4 0x140dbd290
namespace f4m_140dbd290 {
void FUN_140e73990(char*, float);
void FUN_140e73a30(char*, float);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dbd290(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    bool value2 = value1 != 0;
    if (value2 != 0) {
        float value3 = *reinterpret_cast<float*>(arg1);
        FUN_140e73990(value1, value3);
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x300));
        float value6 = *reinterpret_cast<float*>((arg1 + 0x4));
        FUN_140e73a30(value5, value6);
    }
    return value2;
}
}   // namespace f4m_140dbd290

// @f4 0x140dbd490
namespace f4m_140dbd490 {
class Actor;

int FUN_140dbd490(const Actor*)
{
    return 0;
}
}   // namespace f4m_140dbd490

// @f4 0x140dbd6c0
namespace f4m_140dbd6c0 {
uint64_t FUN_140e47940(uint64_t, uint8_t);

uint32_t FUN_140dbd6c0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1c8);
    if (value1 == 0) {
        return 0;
    }
    FUN_140e47940(value1, 1);
    return 0;
}
}   // namespace f4m_140dbd6c0

// @f4 0x140dbd6f0
namespace f4m_140dbd6f0 {
void FUN_140408d20();

void FUN_140dbd6f0(void)
{
    FUN_140408d20();
    return;
}
}   // namespace f4m_140dbd6f0

// @f4 0x140dbd700
namespace f4m_140dbd700 {
void FUN_140e71580(char*, char*, char*);
void FUN_140e71490(char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dbd700(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x1B8));
    if (value1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((arg1 + 0x8));
        if (value2 != 0) {
            FUN_140e71490(value1, (arg0 - 0x148), arg1);
            return 0;
        }
        FUN_140e71580(value1, (arg0 - 0x148), arg1);
        return 0;
    }
    return 0;
}
}   // namespace f4m_140dbd700
