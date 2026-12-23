// src/f4staging/f4blk_140db0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140db47e0
namespace f4m_140db47e0 {
class TESObjectWEAP;      // src: PC_PDB_2019 0x140db47e0
class BipedAnim;          // src: reasoned
struct BSTSmartPointerIntrusiveRefCount;  // src: reasoned

// src: reasoned
template <class T, class R>
class BSTSmartPointer {
public:
    T* pObject;
};

// src: PC_PDB_2019 0x140db47e0
class BGSEquipIndex {
public:
    uint32_t uiIndex;
};

// src: PC_PDB_2019 0x140db47e0
class Actor {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot40();
    virtual void VSlot41();
    virtual void VSlot42();
    virtual void VSlot43();
    virtual void VSlot44();
    virtual void VSlot45();
    virtual void VSlot46();
    virtual void VSlot47();
    virtual void VSlot48();
    virtual void VSlot49();
    virtual void VSlot50();
    virtual void VSlot51();
    virtual void VSlot52();
    virtual void VSlot53();
    virtual void VSlot54();
    virtual void VSlot55();
    virtual void VSlot56();
    virtual void VSlot57();
    virtual void VSlot58();
    virtual void VSlot59();
    virtual void VSlot60();
    virtual void VSlot61();
    virtual void VSlot62();
    virtual void VSlot63();
    virtual void VSlot64();
    virtual void VSlot65();
    virtual void VSlot66();
    virtual void VSlot67();
    virtual void VSlot68();
    virtual void VSlot69();
    virtual void VSlot70();
    virtual void VSlot71();
    virtual void VSlot72();
    virtual void VSlot73();
    virtual void VSlot74();
    virtual void VSlot75();
    virtual void VSlot76();
    virtual void VSlot77();
    virtual void VSlot78();
    virtual void VSlot79();
    virtual void VSlot80();
    virtual void VSlot81();
    virtual void VSlot82();
    virtual void VSlot83();
    virtual void VSlot84();
    virtual void VSlot85();
    virtual void VSlot86();
    virtual void VSlot87();
    virtual void VSlot88();
    virtual void VSlot89();
    virtual void VSlot90();
    virtual void VSlot91();
    virtual void VSlot92();
    virtual void VSlot93();
    virtual void VSlot94();
    virtual void VSlot95();
    virtual void VSlot96();
    virtual void VSlot97();
    virtual void VSlot98();
    virtual void VSlot99();
    virtual void VSlot100();
    virtual void VSlot101();
    virtual void VSlot102();
    virtual void VSlot103();
    virtual void VSlot104();
    virtual void VSlot105();
    virtual void VSlot106();
    virtual void VSlot107();
    virtual void VSlot108();
    virtual void VSlot109();
    virtual void VSlot110();
    virtual void VSlot111();
    virtual void VSlot112();
    virtual void VSlot113();
    virtual void VSlot114();
    virtual void VSlot115();
    virtual void VSlot116();
    virtual void VSlot117();
    virtual void VSlot118();
    virtual void VSlot119();
    virtual void VSlot120();
    virtual void VSlot121();
    virtual void VSlot122();
    virtual void VSlot123();
    virtual void VSlot124();
    virtual void VSlot125();
    virtual void VSlot126();
    virtual void VSlot127();
    virtual void VSlot128();
    virtual void VSlot129();
    virtual void VSlot130();
    virtual void VSlot131();
    virtual void VSlot132();
    virtual void VSlot133();
    virtual void VSlot134();
    virtual void VSlot135();
    virtual void VSlot136();
    virtual void VSlot137();
    virtual void VSlot138();
    virtual void VSlot139();
    virtual void VSlot140();
    virtual void VSlot141();
    virtual void VSlot142();
    virtual void VSlot143();
    virtual void VSlot144();
    virtual void VSlot145();
    virtual void VSlot146();
    virtual void VSlot147();
    virtual void VSlot148();
    virtual void VSlot149();
    virtual void VSlot150();
    virtual void VSlot151();
    virtual void VSlot152();
    virtual void VSlot153();
    virtual void VSlot154();
    virtual void VSlot155();
    virtual void VSlot156();
    virtual void VSlot157();
    virtual void VSlot158();
    virtual void VSlot159();
    virtual void VSlot160();
    virtual BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& VSlot161(int32_t aIndex);
protected:
    virtual void DoReparentWeapon(const TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn);
    void ReparentWeaponHelper(const TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn,
                              const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped);
};

// src: PC_PDB_2019 0x140db47e0
void Actor::DoReparentWeapon(const TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn) {
    ReparentWeaponHelper(apWeapon, aEquipIndex, abWeaponDrawn, VSlot161(0));
}
}   // namespace f4m_140db47e0

// @f4 0x140db4840
namespace f4m_140db4840 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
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
    virtual Object6* vf162();
    uint8_t pad8[0x2f8];
    Object8* m300;
};

struct Object2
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
    virtual Object3* vf161(unsigned char);
};

struct Object3
{
    Object4* m0;
};

struct Object4
{
    int m0;
};

struct Object5
{
    int m0;
};

struct Object6
{
    Object7* m0;
};

struct Object7
{
    int m0;
};

struct Object8
{
    uint8_t pad0[0xdf];
    unsigned char mdf;
};

extern Object2* DAT_145aa4388;
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_1459d6fd0;
void FUN_1400acad0(void*, void*);
void FUN_1401bdc10(void*);
void FUN_1401bdd80(void*);
void* FUN_140405e50(Object*, unsigned char, int, int);
void FUN_140e3c9c0(void*, Object*, int);
void FUN_140e48380(void*, float);
void FUN_140e74920(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140db4840(Object* apArg1, unsigned char apArg2, int apArg3, int apArg4)
{
    Object3* result2;
    Object3* result4;
    Object6* result7;
    Object5* value7;
    Object7* value10;
    void* value13;
    if (apArg1->m300 != 0)
    {
        if (FUN_140405e50(apArg1, apArg2, apArg3, apArg4) != 0)
        {
            if (apArg2 != 0)
            {
                if ((void*)apArg1 == DAT_1459d6fd0)
                {
                    result2 = DAT_145aa4388->vf161(0);
                    Object4* tmp = result2->m0;
                    if (tmp != 0)
                    {
                        _InterlockedIncrement((long*)&tmp->m0);
                        if (tmp != 0)
                        {
                            FUN_1401bdd80(tmp);
                        }
                    }
                    result4 = DAT_145aa4388->vf161(1);
                    FUN_1400acad0(&tmp, result4);
                    if (tmp == 0)
                    {
                        goto L_11a;
                    }
                    value7 = (Object5*)tmp;
                    FUN_1401bdd80(tmp);
                    if (_InterlockedDecrement((long*)&value7->m0) != 0)
                    {
                        goto L_11a;
                    }
                    value13 = tmp;
                }
                else
                {
                    result7 = apArg1->vf162();
                    if (result7->m0 == 0)
                    {
                        goto L_11a;
                    }
                    value10 = result7->m0;
                    _InterlockedIncrement((long*)&value10->m0);
                    if (value10 == 0)
                    {
                        goto L_11a;
                    }
                    FUN_1401bdd80(value10);
                    if (_InterlockedDecrement((long*)&value10->m0) != 0)
                    {
                        goto L_11a;
                    }
                    value13 = value10;
                }
                FUN_1401bdc10(value13);
                if (DAT_1438cce00 != 2)
                {
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(DAT_1438cc980, value13, 0);
            }
            L_11a: ;
            FUN_140e74920(apArg1->m300, (apArg3 | 0x17) & ~apArg4);
            FUN_140e3c9c0(apArg1->m300, apArg1, 0);
            if (apArg1->m300->mdf == 0)
            {
                FUN_140e48380(apArg1->m300, 0.0f);
            }
        }
    }
}
}   // namespace f4m_140db4840

// @f4 0x140db4e50
namespace f4m_140db4e50 {
extern const float DAT_142c4b7a8;

struct Data_140db4e50
{
    uint8_t unk000[0x108];
    void*   key; // 0x108
};

// An embedded evaluator: slot 1 returns a value for a key.
struct Evaluator_140db4e50
{
    virtual void  unk00();
    virtual float Evaluate(void* key); // slot 1
};

struct Object_140db4e50;
Data_140db4e50* FUN_14006b1f0(Object_140db4e50* object);

struct Object_140db4e50
{
    bool FUN_140db4e50();

    uint8_t             unk000[0x58];
    Evaluator_140db4e50 evaluator; // 0x58
    uint8_t             unk060[0xc0];
    uint8_t             flags;     // 0x120
};

bool Object_140db4e50::FUN_140db4e50()
{
    if (flags & 2)
    {
        Data_140db4e50* data = FUN_14006b1f0(this);
        if (evaluator.Evaluate(data->key) >= DAT_142c4b7a8)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140db4e50

// @f4 0x140db4ea0
namespace f4m_140db4ea0 {
// Which hand or slot an item is equipped in.  src: modding community (Buffout 4 PDB)
struct BGSEquipIndex {
    uint32_t index;
};

class TESAmmo;
class BGSAimModel;

// An actor's AI state.  src: modding community (Buffout 4 PDB)
class AIProcess {
public:
    // AIProcess::SetCurrentAmmoCount  // src: modding community (Buffout 4 PDB)
    void FUN_140e70850(BGSEquipIndex equipIndex, uint32_t count);
    // AIProcess::GetCurrentAmmoCount  // src: modding community (Buffout 4 PDB)
    uint32_t FUN_140e70580(BGSEquipIndex equipIndex);
    // AIProcess::GetAimModel  // src: modding community (Buffout 4 PDB)
    BGSAimModel* FUN_140e78370(BGSEquipIndex equipIndex);
    // AIProcess::GetCurrentAmmo  // src: modding community (Buffout 4 PDB)
    TESAmmo* FUN_140e70530(BGSEquipIndex equipIndex);
};

// src: modding community (Buffout 4 PDB)
class Actor {
public:
    TESAmmo* GetCurrentAmmo(BGSEquipIndex equipIndex);

    uint8_t pad000[0x300];
    AIProcess* currentProcess;  // src: modding community
};

// The ammo for one equip slot (none without AI).  src: modding community (Buffout 4 PDB)
TESAmmo* Actor::GetCurrentAmmo(BGSEquipIndex equipIndex)
{
    if (currentProcess) {
        return currentProcess->FUN_140e70530(equipIndex);
    }
    return 0;
}
}   // namespace f4m_140db4ea0

// @f4 0x140db4ed0
namespace f4m_140db4ed0 {
// The sub-object's vtable: slot 1 takes the payload and a flag.  src: reasoned name
struct SubVtbl {
    void* m_pad00;                                        // +0x00
    void (*slot1)(void* self, void* pPayload, uint32_t uFlags);  // +0x08
};

// The sub-object at +0x50.  src: reasoned name
struct SubObject {
    SubVtbl* m_pVtable;   // +0x00
};

// The object that owns the sub-object.  src: reasoned name
struct Self {
    uint8_t m_pad00[0x50];
    SubObject m_kSub50;   // +0x50
};

// The world object returned by the lookup.  src: reasoned name
struct Target {
    uint8_t m_pad000[0x660];
    void* m_pField660;    // +0x660
};

// Looks the world object up.  src: traced callee
extern "C" Target* FUN_14006b2a0(void* self);

// Forwards the payload to the sub-object's slot.  src: reasoned name
void FUN_140db4ed0(Self* self)
{
    Target* pTarget = FUN_14006b2a0(self);

    SubObject* pSub = &self->m_kSub50;
    pSub->m_pVtable->slot1(pSub, pTarget->m_pField660, 0);
}
}   // namespace f4m_140db4ed0

// @f4 0x140db4f00
namespace f4m_140db4f00 {
struct FlagData140db4f00 {
    char pad[0x1d8];
    uint32_t flags;
};

struct FlagOwner140db4f00 {
    char pad[0x418];
    FlagData140db4f00* data;
};

// src: reasoned name (tests flag bit 3 of the owner's data)
bool FUN_140db4f00(FlagOwner140db4f00* owner)
{
    bool result = false;
    FlagData140db4f00* data = owner->data;
    if (data) {
        result = ((data->flags >> 3) & 1) != 0;
    }
    return result;
}
}   // namespace f4m_140db4f00

// @f4 0x140db4f20
namespace f4m_140db4f20 {
// src: PDB 1.10.155
struct BGSKeyword;

// src: PDB 1.10.155
struct TESRace {
    uint8_t pad[0x1D8];
    uint32_t uiFlags2; // src: PDB 1.10.155
};

// src: PDB 1.10.155
struct IKeywordFormBase {
    virtual void Unk00();
    virtual bool HasKeyword(BGSKeyword* keyword, void* unk); // vfunc at +8
};

// src: PDB 1.10.155
struct Actor {
    uint8_t pad0[0x50];
    IKeywordFormBase keywordFormBase; // 0x50
    uint8_t pad58[0x418 - 0x58];
    TESRace* pRace; // 0x418
};

// src: PDB 1.10.155
extern "C" BGSKeyword* FUN_14019bee0();

// Actor::QMountCanEnterCombat  // src: PDB 1.10.155
bool FUN_140db4f20(Actor* actor) {
    BGSKeyword* passengerMountKeyword = FUN_14019bee0();
    if (actor->keywordFormBase.HasKeyword(passengerMountKeyword, 0)) {
        return true;
    }

    TESRace* race = actor->pRace;
    if (race != 0) {
        uint8_t flag = (uint8_t)((race->uiFlags2 >> 4) & 1);
        return flag ? true : false;
    }

    return false;
}
}   // namespace f4m_140db4f20

// @f4 0x140db4f80
namespace f4m_140db4f80 {
struct RefCountSub {
    virtual void Slot0();
    virtual void Destroy();
    volatile long refCount;
};

bool FUN_140e0f2c0(void* object, void** out);

bool FUN_140db4f80(void* object)
{
    void* found = 0;
    bool ok = FUN_140e0f2c0(object, &found);

    bool result;
    if (ok) {
        uint32_t value = (*(uint32_t*)((char*)found + 0x130) >> 14) & 7;
        if (value == 0 || value == 5) {
            result = false;
        } else {
            result = true;
        }
    } else {
        result = false;
    }

    if (found) {
        RefCountSub* rc = (RefCountSub*)((char*)found + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1) - 1;
        if ((old & 0x3FF) == 0) {
            rc->Destroy();
        }
    }

    return result;
}
}   // namespace f4m_140db4f80

// @f4 0x140db4ff0
namespace f4m_140db4ff0 {
class Actor;
class ExtraInteraction;

template <class T, class Handle>
class BSPointerHandle;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() {}

	Handle handle;
};

class HandleManager;

extern BSPointerHandle<Actor> DAT_1438cce04;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static BSPointerHandle<T> CreateHandle(T* apObject);
};

struct IsRiddenByFunctor
{
	BSPointerHandle<Actor>* phactor;
	bool* pbreturn;
};

struct InteractionArray
{
	void* data;
	uint32_t capacity;
	uint32_t size;
};

void FUN_140dd33e0(InteractionArray* apArray, IsRiddenByFunctor& aFunctor);

class ExtraInteraction
{
public:
	const void* const* vtable;
	void* pNext;
	uint64_t unk10;
	InteractionArray Interactions;
};

extern BSSpinLock DAT_1458d0658;

class TESObjectREFR
{
public:
	ExtraInteraction* GetInteractionExtra() const;

	template <class F>
	void ForEachInteraction(F aFunctor) const
	{
		ExtraInteraction* pextra = GetInteractionExtra();
		if (pextra)
		{
			DAT_1458d0658.Lock();
			FUN_140dd33e0(&pextra->Interactions, aFunctor);
			DAT_1458d0658.Unlock();
		}
	}

	const void* const* vtable;
	void* pSourceFiles;
	uint32_t iFormFlags;
	uint32_t iFormID;
	uint16_t sInGameFormFlags;
	uint8_t cFormType;
	uint8_t pad1B;
	uint32_t pad1C;
	const void* const* handleVtable;
	uint32_t uiRefCount;
};

class Actor : public TESObjectREFR
{
public:
	bool IsBeingRidden() const;
	bool IsBeingRiddenBy(Actor* apActor) const;

	uint32_t GetActorStateFlags() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(this) + 0x134); }
	BSPointerHandle<Actor> GetHandle()
	{
		if ((uiRefCount & 0x3FF) == 0)
			return DAT_1438cce04;
		return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(this);
	}

	bool IsMounted() const { return (GetActorStateFlags() & 0xC0000) == 0x80000; }
};

// src: PC_PDB_2019 0x140db4ff0
bool Actor::IsBeingRiddenBy(Actor* apActor) const
{
	bool breturn = false;
	if (IsBeingRidden() && apActor && apActor->IsMounted())
	{
		BSPointerHandle<Actor> hactor = apActor->GetHandle();
		IsRiddenByFunctor functor = { &hactor, &breturn };
		ForEachInteraction(functor);
	}
	return breturn;
}
}   // namespace f4m_140db4ff0
