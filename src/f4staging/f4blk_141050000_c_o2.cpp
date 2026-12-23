// src/f4staging/f4blk_141050000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x14105c160
namespace f4m_14105c160 {
struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d615a8;
extern char DAT_142d61668;
extern char DAT_142d61728;
extern char DAT_142d617e8;

void* FUN_141b0efd0(void* heap, size_t size, size_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_14104ffe0(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* FUN_14105c160(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d615a8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d61668;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d61728;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d617e8;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace f4m_14105c160

// @f4 0x14105c310
namespace f4m_14105c310 {
struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d630a8;
extern char DAT_142d63168;
extern char DAT_142d63228;
extern char DAT_142d632e8;

void* FUN_141b0efd0(void* heap, size_t size, size_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_14104ffe0(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* FUN_14105c310(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d630a8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d63168;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d63228;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d632e8;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace f4m_14105c310

// @f4 0x14105c4c0
namespace f4m_14105c4c0 {
struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d60fa8;
extern char DAT_142d61068;
extern char DAT_142d61128;
extern char DAT_142d611e8;

void* FUN_141b0efd0(void* heap, size_t size, size_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_14104ffe0(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* FUN_14105c4c0(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d60fa8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d61068;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d61128;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d611e8;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace f4m_14105c4c0

// @f4 0x14105cae0
namespace f4m_14105cae0 {
// addr: 0x14105cae0
// src: public symbol name, PC_PDB_2019 0x14105cae0
// MagicTarget::ForEachActiveEffect with the functor that looks for an effect cast by a given spell

struct ActiveEffect_14105cae0
{
    char pad00[0x48];
    void* pSpell;                                               // 0x48
};

struct ActiveEffectList_14105cae0
{
    ActiveEffect_14105cae0** data;                              // 0x00
    char pad08[8];
    unsigned int size;                                          // 0x10
    char pad14[4];
    char cLock;                                                 // 0x18

    struct iterator_14105cae0
    {
        ActiveEffect_14105cae0** p;
        iterator_14105cae0(ActiveEffect_14105cae0** a) : p(a) {}
        bool operator!=(const iterator_14105cae0& o) const { return p != o.p; }
        void operator++() { ++p; }
        ActiveEffect_14105cae0*& operator*() const { return *p; }
    };

    iterator_14105cae0 begin() { return iterator_14105cae0(size == 0 ? 0 : data); }
    iterator_14105cae0 end() { return iterator_14105cae0(size == 0 ? 0 : data + size); }
};

struct MagicCastOnTarget_14105cae0
{
    void* pSpell;                                               // 0x00
    bool bFound;                                                // 0x08

    bool operator()(ActiveEffect_14105cae0* apEffect)
    {
        bFound = apEffect && apEffect->pSpell == pSpell;
        return bFound;
    }
};

class MagicTarget_14105cae0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual ActiveEffectList_14105cae0* GetActiveEffectList();  // 0x38

    void FUN_14105cae0(MagicCastOnTarget_14105cae0& arFunc);
};

void MagicTarget_14105cae0::FUN_14105cae0(MagicCastOnTarget_14105cae0& arFunc)
{
    ActiveEffectList_14105cae0* pList = GetActiveEffectList();
    if (pList)
    {
        ++pList->cLock;
        for (ActiveEffectList_14105cae0::iterator_14105cae0 it = pList->begin(), e = pList->end(); it != e; ++it)
        {
            if (arFunc(*it))
            {
                break;
            }
        }
        --pList->cLock;
    }
}
}   // namespace f4m_14105cae0

// @f4 0x14105cb60
namespace f4m_14105cb60 {
// src: PC_PDB_2019 0x14105cb60

class TESForm;
class BGSLocation;
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;
};

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

enum ATTACK_STATE_ENUM {
    ATTACK_STATE_NONE = 0,
};

// An object together with its (reference-counted) instance data.
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance() {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0) {
            delete pData;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

// Passed as the functor's third argument for the empty instance (uninitialized data, set at run time).
extern unsigned int DAT_1458e2998;

// The caller's functor: stops on the melee attack states 8-11 and 15-16, continues on any other.
struct MeleeAttackStateFunctor {
    BSContainer::ForEachResult operator()(ATTACK_STATE_ENUM aeState, const BGSObjectInstance& arInstance, unsigned int auiValue) const {
        if (static_cast<unsigned int>(aeState - 15) <= 1 || static_cast<unsigned int>(aeState - 8) <= 3) {
            return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};

// Per equipped item: refers to the found flag and the caller's functor.
struct AttackStateItemVisitor {
    bool& rbfoundMeleeAttackState;
    const MeleeAttackStateFunctor& rFunctor;
};

// Passed to the process's equipped-item walk; refers to the per-item visitor.
struct EquippedItemVisitor {
    AttackStateItemVisitor& rVisitor;
};

class AIProcess;

// AIProcess::ForEachEquippedItem for EquippedItemVisitor.
BSContainer::ForEachResult FUN_14105cc10(AIProcess* apProcess, unsigned char aucUnknown, const EquippedItemVisitor& arVisitor);

class MagicTarget {
public:
    virtual ~MagicTarget();

    void* pUnknown08;
    void* pUnknown10;
};

class ActorState {
public:
    virtual ~ActorState();

    unsigned int moveMode : 14;
    unsigned int flyState : 3;
    unsigned int lifeState : 4;
    unsigned int knockState : 4;
    unsigned int meleeAttackState : 3;
    unsigned int uiUnknownFlags1 : 4;
    unsigned int uiFlags2;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    BSContainer::ForEachResult FUN_14105cb60(const MeleeAttackStateFunctor& arFunctor) const;

    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
    void* pUnknown1B0;
    void* pUnknown1B8;
    void* pUnknown1C0;
    void* pUnknown1C8;
    void* pUnknown1D0;
    void* pUnknown1D8;
    void* pUnknown1E0;
    void* pUnknown1E8;
    void* pUnknown1F0;
    void* pUnknown1F8;
    void* pUnknown200;
    void* pUnknown208;
    void* pUnknown210;
    void* pUnknown218;
    void* pUnknown220;
    void* pUnknown228;
    void* pUnknown230;
    void* pUnknown238;
    void* pUnknown240;
    void* pUnknown248;
    void* pUnknown250;
    void* pUnknown258;
    void* pUnknown260;
    void* pUnknown268;
    void* pUnknown270;
    void* pUnknown278;
    void* pUnknown280;
    void* pUnknown288;
    void* pUnknown290;
    void* pUnknown298;
    void* pUnknown2A0;
    void* pUnknown2A8;
    void* pUnknown2B0;
    void* pUnknown2B8;
    void* pUnknown2C0;
    void* pUnknown2C8;
    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
};

// Actor::ForEachAttackState<lambda>: walks the current process's equipped items with a visitor that refers to the
// functor; if the walk continued to the end, found no melee attack state and the actor has a melee attack state,
// calls the functor once more with that state and an empty object instance.
BSContainer::ForEachResult Actor::FUN_14105cb60(const MeleeAttackStateFunctor& arFunctor) const {
    bool bfoundMeleeAttackState = false;
    AttackStateItemVisitor kItemVisitor = {bfoundMeleeAttackState, arFunctor};
    EquippedItemVisitor kVisitor = {kItemVisitor};
    BSContainer::ForEachResult eResult = FUN_14105cc10(pCurrentProcess, 0x2B, kVisitor);
    if (eResult == BSContainer::kContinue && !bfoundMeleeAttackState && meleeAttackState != ATTACK_STATE_NONE) {
        BGSObjectInstance kUnarmed(nullptr, nullptr);
        eResult = arFunctor(static_cast<ATTACK_STATE_ENUM>(meleeAttackState), kUnarmed, DAT_1458e2998);
    }
    return eResult;
}
}   // namespace f4m_14105cb60

// @f4 0x14105cd10
namespace f4m_14105cd10 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_14105cc10(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_14105cd10(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_14105cc10(process, 0x2b, &slot);
}
}   // namespace f4m_14105cd10

// @f4 0x14105cd30
namespace f4m_14105cd30 {
uint64_t FUN_14105a800(uint64_t, uint64_t);
uint64_t FUN_14105c8b0(uint64_t, uint64_t);

extern uint64_t DAT_145aa4388;

uint64_t FUN_14105cd30(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = DAT_145aa4388;
    const uint64_t callResult1 = FUN_14105a800(arg2, value1);
    if (static_cast<uint32_t>(callResult1) != 1) {
        return callResult1;
    }
    outputValue1 = arg2;
    const uint64_t callResult2 = FUN_14105c8b0(arg1 + 0x40, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace f4m_14105cd30

// @f4 0x14105cd80
namespace f4m_14105cd80 {
uint64_t FUN_141059f10(uint64_t, uint64_t);
uint64_t FUN_14105ca10(uint64_t, uint64_t);

extern uint64_t DAT_145aa4388;

uint64_t FUN_14105cd80(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = DAT_145aa4388;
    const uint64_t callResult1 = FUN_141059f10(arg2, value1);
    if (static_cast<uint32_t>(callResult1) != 1) {
        return callResult1;
    }
    outputValue1 = arg2;
    const uint64_t callResult2 = FUN_14105ca10(arg1 + 0x40, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace f4m_14105cd80

// @f4 0x14105cdd0
namespace f4m_14105cdd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x3c8];
    unsigned char m3c8; // +0x3c8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x28];
    Object5* m28; // +0x28
    int m30; // +0x30
};

struct Object4
{
    float m0; // +0x0
    unsigned char m4; // +0x4
    unsigned char m5; // +0x5
};

struct Object5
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
    virtual int vf107();
    uint8_t pad8[0xa8];
    int mb0; // +0xb0
};

struct Object6
{
    uint8_t pad0[0xe0];
    void* me0; // +0xe0
};

Object6* FUN_140078040(void*);
float FUN_1410afde0(void*, float);

void FUN_14105cdd0(Object* apArg1, Object4* apArg2)
{
    unsigned char cur;
    int cur2;
    Object2* cur3;
    void* value9;
    void* value8;
    void* value4;
    int result;
    Object6* result2;
    float result3;
    cur = 1;
    cur2 = 0;
    cur3 = (Object2*)&apArg1->m3c8;
    do
    {
        if (cur == 0)
        {
            return;
        }
        value9 = cur3->m0;
        if (cur3->m0 != 0)
        {
            if (((unsigned int)(cur3->m0->m30 - 3)) > 1)
            {
                if (!(apArg2->m4 != 0 && cur3->m0->m30 == 2))
                {
                    goto L_99;
                }
            }
            value8 = cur3->m0->m28;
            if (cur3->m0->m28 != 0 && cur3->m0->m28->mb0 > 0)
            {
                value4 = cur3->m0->m28;
                result = cur3->m0->m28->vf107();
                if (result == 2)
                {
                    result2 = (Object6*)FUN_140078040(value4);
                    if (result2 != 0 && result2->me0 != 0)
                    {
                        result3 = FUN_1410afde0(result2->me0, 0.0f);
                        if ((result3 * result3) > apArg2->m0)
                        {
                            apArg2->m5 = 1;
                        }
                    }
                }
                value8 = value4;
            }
            value9 = value8;
        }
        L_99: ;
        cur = (apArg2->m5 == 0);
        cur2 = cur2 + 1;
        cur3 = (Object2*)((uint8_t*)cur3 + 0x8);
    } while (((unsigned int)(cur2)) < 4);
}
}   // namespace f4m_14105cdd0

// @f4 0x14105cea0
namespace f4m_14105cea0 {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool FUN_14105cea0(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_14105cea0

// @f4 0x14105cf10
namespace f4m_14105cf10 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_14105cf10(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_14105cf10

// @f4 0x14105cfd0
namespace f4m_14105cfd0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

RefCounted* FUN_14108b010(void* apThis);

void FUN_14105cfd0(void* apThis, RefCounted** apOut)
{
	RefCounted* pNew = FUN_14108b010(apThis);
	RefCounted* pOld = *apOut;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apOut = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace f4m_14105cfd0
