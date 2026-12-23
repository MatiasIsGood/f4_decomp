// src/f4staging/f4blk_140ec0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140ec4310
namespace f4m_140ec4310 {
namespace PerkUtilities {
void ClearHighlightedObjects();
}

struct VatsEffectTarget {
    volatile long refCount;
    ~VatsEffectTarget();
};

struct HighlightEntry {
    uint32_t key;
    uint32_t pad;
    VatsEffectTarget* value;
    void* next;
};

struct VatsEffectControl {
    static void Disable(bool clear);
};

struct MemoryManager {
public:
    void Deallocate(void* memory, bool align);

protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
    friend void PerkUtilities::ClearHighlightedObjects();
};

extern "C" uint32_t DAT_143796274;
extern "C" uint32_t DAT_143796278;
extern "C" uint32_t DAT_14379627c;
extern "C" uint32_t DAT_1438cce00;
extern "C" float DAT_142c48d60;
extern "C" float DAT_1467230d0;
extern "C" float DAT_1438c8334;
extern "C" HighlightEntry* DAT_143796290;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void FUN_140ee46d0(const uint32_t* key, VatsEffectTarget* const* value);

namespace PerkUtilities {

// src: PC_PDB_2019 0x140ec4310
void ClearHighlightedObjects()
{
    // Only do work when the table holds targets that have not been processed yet.
    if (DAT_143796274 - DAT_143796278 != 0) {
        DAT_1467230d0 = 0.0f;
        DAT_1438c8334 = DAT_142c48d60;
        VatsEffectControl::Disable(true);

        HighlightEntry* entry = DAT_143796290;
        if (entry != 0) {
            uint32_t count = DAT_143796274;
            if (count != 0) {
                do {
                    --count;
                    if (entry->next != 0) {
                        uint32_t key = entry->key;
                        FUN_140ee46d0(&key, &entry->value);
                        VatsEffectTarget* target = entry->value;
                        entry->next = 0;
                        // Release the target and free it when the last reference goes away.
                        if (target != 0 && _InterlockedDecrement(&target->refCount) == 0) {
                            target->~VatsEffectTarget();
                            if (DAT_1438cce00 != 2)
                                MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
                            DAT_1438cc980.Deallocate(target, false);
                        }
                    }
                    ++entry;
                } while (count != 0);
            }
        } else {
            DAT_143796274 = 0;
        }

        DAT_143796278 = DAT_143796274;
        DAT_14379627c = DAT_143796274;
    }
}

} // namespace PerkUtilities
}   // namespace f4m_140ec4310

// @f4 0x140ec4930
namespace f4m_140ec4930 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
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
    virtual void* vf136(int, unsigned char);
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern Object3* DAT_145ac7c40;
extern int DAT_1436e000c;
extern int DAT_1438cce04;
extern int DAT_145ac7c1c;
extern int DAT_145ac7c38;
extern void* DAT_145ac7bb8;
void* FUN_14000ab60(void*, void*);
void* FUN_1403b6420(void*, void*);
void* FUN_140d241c0(void*);

void FUN_140ec4930()
{
    Object* tmp;
    tmp = 0;
    FUN_14000ab60(&DAT_145ac7c1c, &tmp);
    void* value7 = tmp;
    if (tmp != 0)
    {
        Object2* value4 = (Object2*)tmp;
        if (tmp->mb8 != 0)
        {
            void* value2 = tmp;
            FUN_1403b6420(tmp->mb8, tmp);
            value4 = (Object2*)value2;
        }
        value4->vf136(0, 1);
        FUN_140d241c0(&DAT_145ac7c1c);
        value7 = value4;
    }
    DAT_145ac7c1c = DAT_1438cce04;
    DAT_145ac7bb8 = 0;
    DAT_145ac7c38 = DAT_1436e000c;
    Object4* value10 = (Object4*)value7;
    if (DAT_145ac7c40 != 0)
    {
        Object3* value8 = DAT_145ac7c40;
        DAT_145ac7c40 = 0;
        long count0 = _InterlockedDecrement((long*)&value8->m8);
        if (count0 == 0)
        {
            value8->vf1();
        }
        value10 = (Object4*)tmp;
    }
    int value14 = -1;
    if (value10 != 0)
    {
        Object5* sub = (Object5*)&value10->m20;
        long result6 = _InterlockedDecrement((long*)&sub->m8);
        if (((result6) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value14 = result6;
    }
}
}   // namespace f4m_140ec4930

// @f4 0x140ec4d50
namespace f4m_140ec4d50 {
// BSTArrayBase constructor, InitialReserve and destructor (not declared by the shared header yet).
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pData(0), uiCapacity(0) {}
    void* GetBuffer() const { return pData; }
    void Deallocate() throw();

    void* pScrapHeap;           // 00
    void* pData;                // 08
    unsigned int uiCapacity;    // 10
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { FUN_141b10d00(this); }
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }

    void Reserve(uint32_t auiCount)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        FUN_141b10d50(this, functor, auiCount, sizeof(T));
    }

    T* begin() { T* p = (T*)this->pData; if (!this->size) p = 0; return p; }
    T* end() { return !this->size ? 0 : (T*)this->pData + this->size; }
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

// src: PC_PDB_2019 (Actor, reduced)
class Actor {
public:
    void ClearWaterEffects() throw();
    bool CollectFollowers(BSScrapArray<Actor*>& arFollowers) throw();
};

// The player character singleton.
extern Actor* DAT_145aa4388;

namespace {

// src: PC_PDB_2019 0x140ec4d50
void ClearAllWaterEffects()
{
    Actor* pPlayer = DAT_145aa4388;
    if (pPlayer) {
        pPlayer->ClearWaterEffects();
        BSScrapArray<Actor*> followersA;
        followersA.Reserve(5);
        DAT_145aa4388->CollectFollowers(followersA);
        for (Actor** ppIter = followersA.begin(), **ppEnd = followersA.end(); ppIter != ppEnd; ++ppIter) {
            if (*ppIter)
                (*ppIter)->ClearWaterEffects();
        }
    }
}

}
}   // namespace f4m_140ec4d50

// @f4 0x140ec4e50
namespace f4m_140ec4e50 {
class BGSEncounterZone;
class Calendar;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
void FUN_140ec4e50(uint8_t *a1);
class BGSEncounterZone {
public:
    void SetDetachTime(unsigned int);
    void SetAttachTime(unsigned int);
};
class Calendar {
public:
    unsigned int GetHoursPassed() const;
};
class TESObjectCELL {
public:
    BGSEncounterZone * GetEncounterZone();
};
class TESObjectREFR {
public:
    TESWorldSpace * GetWorldSpace() const;
};
class TESWorldSpace {
public:
    BGSEncounterZone * GetEncounterZone() const;
};

extern uint8_t * DAT_1458d0ac0;
extern uint8_t * DAT_145aa4388;

inline uint8_t * acc_0xb8_0(uint8_t *r) { return *(uint8_t * *)(r + 0xb8); }

void FUN_140ec4e50(uint8_t *a1)
{
    uint32_t v1;
    uint8_t *self;
    uint8_t *v2;

    self = (uint8_t *)0x0;
    if (*(uint8_t **)(DAT_145aa4388 + 0xb8) != (uint8_t *)0x0) {
        self = ((uint8_t *)(((TESObjectCELL *)(acc_0xb8_0((uint8_t *)(DAT_145aa4388))))->GetEncounterZone()));
    }
    else {
        v2 = ((uint8_t *)(((TESObjectREFR *)(DAT_145aa4388))->GetWorldSpace()));
        if (v2 != (uint8_t *)0x0) {
            v2 = ((uint8_t *)(((TESObjectREFR *)(DAT_145aa4388))->GetWorldSpace()));
            self = ((uint8_t *)(((TESWorldSpace *)(v2))->GetEncounterZone()));
        }
    }
    if (self != a1) {
        v1 = ((Calendar *)(DAT_1458d0ac0))->GetHoursPassed();
        if (self != (uint8_t *)0x0) {
            ((BGSEncounterZone *)(self))->SetDetachTime(v1);
        }
        if (a1 != (uint8_t *)0x0) {
            ((BGSEncounterZone *)(a1))->SetAttachTime(v1);
        }
    }
    return;
}
}   // namespace f4m_140ec4e50

// @f4 0x140ec4f10
namespace f4m_140ec4f10 {
// src: PC_PDB_2019 0x140ec4f10 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_145aa4388;
uint8_t* FUN_14008a430(uint8_t*);
uint8_t* FUN_140c4eb80(uint8_t*);
void FUN_140c6b6f0(uint8_t*, uint8_t*, uint8_t*);

struct Acc48_uint64_t_140ec4f10 {
    uint8_t pad[0x48];
    uint64_t f;
    uint64_t Get() const { return f; }
};

uint32_t FUN_140ec4f10(uint8_t* a0, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t t0;
    uint64_t t1;
    uint8_t* r2;
    uint64_t t3;
    uint64_t t4;
    uint64_t t5;
    uint64_t r6;
    uint64_t t7;
    uint64_t t8;
    uint8_t* r9;
        v0 = (*(uint64_t*)(a1) != (uint64_t)0) ? ((const Acc48_uint64_t_140ec4f10*)(*(uint64_t*)(a1)))->Get() : (uint64_t)0;
    if ((v0 != (uint64_t)0)) {
        t0 = *(uint64_t*)(a0 + 0x8);
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x100);
        r2 = FUN_14008a430((uint8_t*)t1);
        t3 = *(uint64_t*)(a0);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)(v0 + (uint64_t)0x80));
        t5 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        r6 = ((uint64_t (*)(uint64_t, uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0x8))((v0 + (uint64_t)0x80), t5, r2);
        if (((uint8_t)r6 != (uint8_t)0x0)) {
            t7 = *(uint64_t*)(a1);
            t8 = DAT_145aa4388;
            r9 = FUN_140c4eb80((uint8_t*)t7);
            FUN_140c6b6f0((uint8_t*)(t8 + (uint64_t)0x110), r9, 0);
            v1 = t8;
        } else {
            v1 = v0;
        }
        v2 = v1;
    } else {
        v2 = (uint64_t)0;
    }
    return 1;
}
}   // namespace f4m_140ec4f10
