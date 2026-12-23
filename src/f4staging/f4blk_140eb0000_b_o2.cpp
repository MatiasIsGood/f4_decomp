// src/f4staging/f4blk_140eb0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140ebb050
namespace f4m_140ebb050 {
// src: RTTI (PlayerCharacter, virtual slot 280). Runs FUN_140dbe9a0 for each hand: once with the slot-161 lookup for
// the right hand (false), once for the left (true), passing the caller's arguments through. Real name unknown.

struct HandData;

// A 4-byte value type passed by value (MSVC homes it and reloads it for each call).
struct HandSlotValue
{
    uint32_t index;
};

class PlayerCharacter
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
    virtual void Unk140();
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
    virtual HandData* GetHandData(bool leftHand);   // slot 161 (+0x508)

    void FUN_140ebb050(void* target, HandSlotValue value, bool flag);
    void FUN_140dbe9a0(void* target, HandSlotValue value, bool flag, HandData* hand);
};

void PlayerCharacter::FUN_140ebb050(void* target, HandSlotValue value, bool flag)
{
    FUN_140dbe9a0(target, value, flag, GetHandData(false));
    FUN_140dbe9a0(target, value, flag, GetHandData(true));
}
}   // namespace f4m_140ebb050

// @f4 0x140ebb7a0
namespace f4m_140ebb7a0 {
extern "C" void FUN_140dadc00(void* self);
extern "C" void* FUN_140dadbf0(void* self);
extern "C" void FUN_140f28710(void* state);
extern "C" void FUN_140f28ce0(void* state);
extern "C" void* DAT_1458e1b18;

extern "C" void FUN_140ebb7a0(void* self)
{
    FUN_140dadc00(self);
    if (*reinterpret_cast<void**>(FUN_140dadbf0(self)) != nullptr) {
        FUN_140f28710(*reinterpret_cast<void**>(FUN_140dadbf0(self)));
        void* state = *reinterpret_cast<void**>(FUN_140dadbf0(self));
        FUN_140f28ce0(state);
        void* rdi;
        if (self != nullptr) {
            rdi = reinterpret_cast<uint8_t*>(self) + 0x4c0;
        } else {
            rdi = nullptr;
        }
        void* obj = *reinterpret_cast<void**>(FUN_140dadbf0(self));
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*, void*)>(vtbl[1])(obj, &DAT_1458e1b18, rdi);
    }
}
}   // namespace f4m_140ebb7a0

// @f4 0x140ebb820
namespace f4m_140ebb820 {
struct Object_140ebb820;

struct Owner_140ebb820 {
    uint8_t unk00[0xdf4];
    uint8_t state;
};

struct Holder_140ebb820 {
    void* unk00;
};

Holder_140ebb820* FUN_140dadbf0(Object_140ebb820* actor);
void FUN_140f28ce0(void* object);
void FUN_140f28c40(void* object);
void FUN_140dafed0(Object_140ebb820* actor);
void FUN_140d7cc70(Object_140ebb820* actor);

void FUN_140ebb820(Object_140ebb820* actor)
{
    Owner_140ebb820* owner = reinterpret_cast<Owner_140ebb820*>(actor);
    uint8_t state = owner->state;

    if (state != 0)
    {
        switch (state)
        {
        case 1:
            FUN_140f28c40(FUN_140dadbf0(actor)->unk00);
            FUN_140dafed0(actor);
            break;
        case 2:
            FUN_140f28ce0(FUN_140dadbf0(actor)->unk00);
            break;
        }
        owner->state = 0;
    }

    FUN_140d7cc70(actor);
}
}   // namespace f4m_140ebb820
