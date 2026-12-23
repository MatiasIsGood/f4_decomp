// src/f4staging/f4blk_140e90000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e99470
namespace f4m_140e99470 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t align, bool a);
extern "C" void* FUN_1403eb590(void* self);
extern "C" void FUN_140153f00(void* self);
extern "C" void FUN_1403fc990(void* self);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" void* DAT_1458d3068;

struct Cls_140e99470 {
    uint8_t unk00[0xd80];
    void* unk_d80;
};

extern "C" void FUN_140e99470(Cls_140e99470* self)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x110, 0x10, true);
    void* obj;
    if (mem != nullptr) {
        obj = FUN_1403eb590(mem);
    } else {
        obj = nullptr;
    }
    self->unk_d80 = obj;
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, uint32_t, bool)>(vtbl[0x41])(obj, 0x295, true);
    void* p = self->unk_d80;
    void** vtbl2 = *reinterpret_cast<void***>(p);
    reinterpret_cast<void(*)(void*, void*)>(vtbl2[0xaa])(p, DAT_1458d3068);
    FUN_140153f00(self->unk_d80);
    FUN_1403fc990(self->unk_d80);
}
}   // namespace f4m_140e99470

// @f4 0x140e99520
namespace f4m_140e99520 {
struct Object_140e99520
{
    bool FUN_140e99520() const;

    uint8_t unk00[0xB6C];
    uint32_t value; // 0xB6C
};

// Whether the field is set.
bool Object_140e99520::FUN_140e99520() const
{
    return value ? true : false;
}
}   // namespace f4m_140e99520

// @f4 0x140e99650
namespace f4m_140e99650 {
// The target's name is unknown; no RTTI or string in the executable identifies it.
// FUN_140e99650 (standards Q9).

namespace {

struct GlobalOwner {
    uint8_t pad0[0x28];
    void* node;
};

struct Target {
    uint8_t pad0[0xb6c];
    uint32_t seconds;
    uint8_t pad1[0xdfd - 0xb6c - 4];
    uint8_t flags;
};

} // namespace

extern "C" {
extern void* DAT_1458d0ac0;
extern float DAT_142c67c3c;
extern uint8_t DAT_145ac7bab;
extern uint8_t DAT_1437959f8;
float FUN_140d1db20(void* p);
void FUN_140437fc0(float a, float b);
}

extern "C" void FUN_140e99650(Target* owner, int value)
{
    float f = FUN_140d1db20(DAT_1458d0ac0);
    FUN_140437fc0(f, (float)value * DAT_142c67c3c + f);

    int t = value * 3600;
    DAT_145ac7bab = 0;
    DAT_1437959f8 = 0;
    if (t < 0)
        t = 0;
    owner->flags &= ~4;
    owner->seconds = t;
    owner->flags |= (uint8_t)(((t != 0) & 1) << 2);
}
}   // namespace f4m_140e99650

// @f4 0x140e996d0
namespace f4m_140e996d0 {
extern unsigned char DAT_145ac7bab;
void FUN_140e996f0();

void FUN_140e996d0()
{
    DAT_145ac7bab = 1;
    FUN_140e996f0();
}
}   // namespace f4m_140e996d0

// @f4 0x140e99870
namespace f4m_140e99870 {
struct Sky140e99870 {
    uint8_t pad000[0x394];
    uint32_t flags;
};

class PlayerCharacter {
public:
    void PassTime(int aiHours, bool abAllowAutoSave);
    uint8_t pad000[0xb6c];
    uint32_t sleepState;
    bool IsSleeping() const { if (sleepState) return true; return false; }
};

extern uint8_t DAT_1437825e0;
extern uint8_t DAT_1437825c8;
extern uint8_t DAT_1437825d8;
extern uint8_t DAT_1437825c0;
extern PlayerCharacter* DAT_145aa4388;

extern "C" void FUN_141c91e10(void* setting);
extern "C" void FUN_140e99650(PlayerCharacter* player, int hours);
extern "C" Sky140e99870* FUN_140128cb0();
extern "C" void FUN_140ea1240(PlayerCharacter* player);

// src: PC_PDB_2019 0x140e99870
void PlayerCharacter::PassTime(int hours, bool allowAutoSave)
{
    PlayerCharacter* player = this;
    uint8_t savedWait = DAT_1437825e0;
    uint8_t savedRest = DAT_1437825c8;

    if (!allowAutoSave) {
        DAT_1437825e0 = 0;
        FUN_141c91e10(&DAT_1437825d8);
        DAT_1437825c8 = 0;
        FUN_141c91e10(&DAT_1437825c0);
    }

    FUN_140e99650(player, hours);

    DAT_1437825e0 = savedWait;
    FUN_141c91e10(&DAT_1437825d8);
    DAT_1437825c8 = savedRest;
    FUN_141c91e10(&DAT_1437825c0);

    Sky140e99870* sky = FUN_140128cb0();
    sky->flags &= ~0x20u;

    while (player->IsSleeping()) {
        FUN_140ea1240(DAT_145aa4388);
    }
    sky = FUN_140128cb0();
    sky->flags |= 0x20u;
}
}   // namespace f4m_140e99870

// @f4 0x140e99940
namespace f4m_140e99940 {
struct NiAVObject
{
    void* vtable;
};

struct TESForm
{
    char pad0[0x1a];
    unsigned char cFormType;
};

struct BGSObjectInstance
{
    TESForm* pObject;            // +0  // src: PDB 1.10.155
};

struct NiPointerAV
{
    NiAVObject* pObject;         // +0  // src: PDB 1.10.155
};

struct BIPOBJECT
{
    BGSObjectInstance Parent;    // +0
    char pad0[0x28];             // +8
    NiPointerAV spPartClone;     // +0x30
    char pad1[0x20];             // +0x38
};

struct BipedAnim
{
    volatile long refCount;      // BSIntrusiveRefCounted, +0  // src: PDB 1.10.155
    char pad0[4];
    void* pRoot;                 // +8  // src: PDB 1.10.155
    BIPOBJECT object[44];        // +0x10  // src: PDB 1.10.155
};

struct BipedSmartPtr
{
    BipedAnim* pPtr;
};

struct PlayerCharacter
{
    char pad0[0x134];
    unsigned int nWeaponState; // +0x134  // src: PDB 1.10.155
    void HideShield();
};

typedef BipedSmartPtr* (__fastcall *GetBipedFn)(void* self, bool firstPerson);
typedef void (__fastcall *SetAppCulledFn)(NiAVObject* self, bool culled);

struct PlayerCharacterVtbl
{
    void* pad0[0x508 / 8];
    GetBipedFn GetBiped;         // +0x508  // src: PDB 1.10.155
};

struct NiAVObjectVtbl
{
    void* pad0[0x168 / 8];
    SetAppCulledFn SetAppCulled; // +0x168  // src: PDB 1.10.155
};

extern "C" int FUN_1403f5f00(PlayerCharacter* self);
extern "C" void FUN_1401bdc10(BipedAnim* self);
extern "C" void FUN_141b0f450(void* buffer, unsigned* fence);
extern "C" void FUN_141b0f2e0(void* buffer, void* ptr, bool freeMem);

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

static __forceinline bool AddRef(BipedAnim* biped)
{
    _InterlockedIncrement(&biped->refCount);
    return biped != nullptr;
}

static __forceinline void CullPart(TESForm* parent, NiAVObject* part)
{
    if (parent != nullptr)
    {
        unsigned char formType = parent->cFormType;
        if (formType == 29 || formType == 34)
            (*(NiAVObjectVtbl**)part)->SetAppCulled(part, true);
    }
}

static __forceinline BipedSmartPtr* GetBipedSmart(PlayerCharacter* self, bool firstPerson)
{
    return ((PlayerCharacterVtbl*)*(void**)self)->GetBiped(self, firstPerson);
}

static __forceinline BipedAnim* GetBipedPtr(PlayerCharacter* self, bool firstPerson)
{
    return GetBipedSmart(self, firstPerson)->pPtr;
}

static __forceinline void ReleaseBiped(BipedAnim* biped)
{
    FUN_1401bdc10(biped);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, biped, false);
}

void PlayerCharacter::HideShield() // src: PC_PDB_2019 0x140e99940
{
    int weaponState = (int)((nWeaponState >> 1) & 7);
    if (weaponState < 3)
        return;

    int shieldObject = FUN_1403f5f00(this);
    BipedSmartPtr* smart = GetBipedSmart(this, false);
    BipedAnim* pPtr = smart->pPtr;
    if (smart->pPtr != nullptr)
        _InterlockedIncrement(&pPtr->refCount);
    if (pPtr != nullptr)
    {
        TESForm* parent;
        unsigned char formType;
        __int64 objectOffset = (__int64)shieldObject * sizeof(BIPOBJECT);
        NiAVObject* part = pPtr->object[shieldObject].spPartClone.pObject;
        if (part != nullptr)
        {
            parent = pPtr->object[shieldObject].Parent.pObject;
            if (parent != nullptr)
            {
                formType = parent->cFormType;
                if (formType == 29 || formType == 34)
                    (*(NiAVObjectVtbl**)part)->SetAppCulled(part, true);
            }
        }
    }

    BipedAnim* newBiped = GetBipedPtr(this, true);
    if (newBiped != pPtr)
    {
        BipedAnim* oldBiped = pPtr;
        pPtr = newBiped;
        if (pPtr != nullptr)
            _InterlockedIncrement(&pPtr->refCount);
        if (oldBiped != nullptr && _InterlockedDecrement(&oldBiped->refCount) == 0)
            ReleaseBiped(oldBiped);
    }

    if (pPtr != nullptr)
    {
        NiAVObject* part = pPtr->object[shieldObject].spPartClone.pObject;
        if (part != nullptr)
        {
            CullPart(pPtr->object[shieldObject].Parent.pObject, part);
        }
        if (_InterlockedDecrement(&pPtr->refCount) == 0)
            ReleaseBiped(pPtr);
    }
}
}   // namespace f4m_140e99940

// @f4 0x140e99c40
namespace f4m_140e99c40 {
extern "C" void FUN_140e99c40(void* rcx, uint32_t edx)
{
    uint8_t* target = (uint8_t*)rcx + 0xdff;

    uint8_t dl = static_cast<uint8_t>(edx & 1);
    uint8_t shifted = dl << 5;

    *target = (*target & 0xdf) | shifted;
}
}   // namespace f4m_140e99c40

// @f4 0x140e99c60
namespace f4m_140e99c60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    void* m10;
    uint8_t pad18[0x2];
    unsigned short m1a;
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    uint8_t pad0[0xdfe];
    unsigned char : 3;
    unsigned char mdfe_b3 : 1;
};

extern Object* __restrict DAT_1459d9dc8;
extern Object3* DAT_145aa4388;
int FUN_140ede090(Object2*, void*);
unsigned char FUN_141025f90(void*, void*);

void FUN_140e99c60(void* apArg1)
{
    Object* value10 = DAT_1459d9dc8;
    int value11 = 1;
    Object2 ftor;
    ftor.m0 = 0;
    int cur = 0;
    if (cur < (&value10->m1a)[0])
    {
        do
        {
            if (value11 != 1)
            {
                break;
            }
            void* value7 = *(void**)((uint8_t*)value10->m10 + ((unsigned __int64)(unsigned int)cur) * 8);
            if (value7 != 0)
            {
                unsigned char result2 = FUN_141025f90(value7, apArg1);
                if (result2 != 0)
                {
                    value11 = FUN_140ede090(&ftor, value7);
                }
                else
                {
                    value11 = 1;
                }
            }
            else
            {
                value11 = 1;
            }
            cur = cur + 1;
        } while (((unsigned int)cur) < (&value10->m1a)[0]);
    }
    unsigned char value12 = ftor.m0;
    DAT_145aa4388->mdfe_b3 = value12;
}
}   // namespace f4m_140e99c60

// @f4 0x140e99d10
namespace f4m_140e99d10 {
struct FUN_140e99d10_Struct {
    uint8_t unk000[0x300];
    void* unk300;
    uint8_t unk308[0xaf5];
    uint8_t unkdfd;
    uint8_t unkdfe;
};

extern "C" bool FUN_140e99d10(FUN_140e99d10_Struct* self)
{
    uint8_t flags = self->unkdfe;
    if ((flags & 1) != 0 || (self->unkdfd & 0x80) != 0 || (flags & 2) != 0) {
        void* p = self->unk300;
        void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x20);
        if (q != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(q) + 0x24) == 0x26) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140e99d10

// @f4 0x140e99d50
namespace f4m_140e99d50 {
struct Cls_140e99d50 {
    uint8_t unk00[0x300];
    void* ptr300;
    uint8_t unk308[0xaf5];
    uint8_t b0dfd;
    uint8_t b0dfe;
};

extern "C" bool FUN_140e99d50(Cls_140e99d50* self)
{
    uint8_t al = self->b0dfe;
    if ((al & 1) != 0 || (self->b0dfd & 0x80) != 0 || (al & 2) != 0) {
        void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->ptr300) + 0x20);
        if (p != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(p) + 0x24) == 0x25) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140e99d50

// @f4 0x140e99d90
namespace f4m_140e99d90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x88];
    unsigned char m88; // +0x88
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual void vf199();
    virtual void vf200();
    virtual void vf201();
    virtual void vf202();
    virtual void vf203();
    virtual void vf204();
    virtual void vf205();
    virtual void vf206();
    virtual void vf207();
    virtual void vf208();
    virtual void vf209();
    virtual void vf210();
    virtual void vf211();
    virtual void vf212();
    virtual void vf213();
    virtual void vf214();
    virtual void vf215();
    virtual void vf216();
    virtual void vf217();
    virtual void vf218();
    virtual void vf219();
    virtual void vf220();
    virtual void vf221();
    virtual void vf222();
    virtual void vf223();
    virtual void vf224();
    virtual void vf225();
    virtual void vf226();
    virtual void vf227();
    virtual void vf228();
    virtual void vf229();
    virtual void vf230();
    virtual void vf231();
    virtual void vf232();
    virtual void vf233();
    virtual void vf234();
    virtual void vf235();
    virtual void vf236();
    virtual void vf237();
    virtual void vf238();
    virtual void vf239();
    virtual void vf240();
    virtual void vf241();
    virtual void vf242();
    virtual void vf243();
    virtual void vf244();
    virtual void vf245();
    virtual void vf246();
    virtual void vf247();
    virtual void vf248();
    virtual void vf249();
    virtual void* vf250(Object4*, int, unsigned char, unsigned char);
    uint8_t pad8[0x2f8];
    void* m300; // +0x300
    uint8_t pad308[0xa28];
    void* md30; // +0xd30
    uint8_t padd38[0xc6];
    unsigned char mdfe; // +0xdfe
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

extern Object2* DAT_1459da218;
void* FUN_140143720(void*, unsigned char, int);
void* FUN_1403edee0(void*, unsigned char);
Object4* FUN_140717660(int);
void* FUN_1407186e0(Object4*, void*);
void* FUN_140718a60(Object4*, void*);
void* FUN_1407264f0(void*);
void* FUN_1407265f0(void*);
void* FUN_140726620(void*, int);
void* FUN_140726850(void*, void*);
void* FUN_140729200(void*);
void* FUN_1407293e0(void*);
void* FUN_140d72540(void*);
Object* FUN_140dadbf0(void*);
void* FUN_140e29120(void*);
void* FUN_140e454a0(void*, void*, int);
void* FUN_140e72bd0(void*, int, void*);
void* FUN_140f28c40(void*);

void FUN_140e99d90(Object3* apArg1, void* apArg2)
{
    unsigned char tmp[32];
    unsigned char tmp2[24];
    if (apArg2 != 0)
    {
        Object* result = (Object*)FUN_140dadbf0(apArg1);
        FUN_140f28c40(result->m0);
        FUN_140d72540(apArg1);
        DAT_1459da218->m88 = 0;
        apArg1->mdfe |= 2;
        apArg1->md30 = apArg2;
        FUN_1403edee0(apArg1, 1);
        FUN_140143720(apArg1->md30, 1, 0);
        FUN_140e72bd0(apArg1->m300, 0, apArg1);
        FUN_140e454a0(apArg1->m300, apArg1, 0);
        Object4* result8 = (Object4*)FUN_140717660(6);
        result8->m20 |= 6;
        FUN_1407264f0(tmp);
        FUN_140726620(tmp, 0);
        FUN_140726850(tmp, apArg2);
        FUN_1407186e0(result8, tmp);
        FUN_140729200(tmp2);
        FUN_140718a60(result8, tmp2);
        FUN_140e29120(apArg1->m300);
        apArg1->vf250(result8, 0, 1, 0);
        FUN_1407293e0(tmp2);
        FUN_1407265f0(tmp);
    }
}
}   // namespace f4m_140e99d90
