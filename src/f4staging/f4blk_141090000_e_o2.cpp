// src/f4staging/f4blk_141090000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14109e270
namespace f4m_14109e270 {
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void __fastcall FUN_141b0f450(void* mgr, uint32_t* flag);
extern "C" void* __fastcall FUN_141b0efd0(void* mgr, size_t sz, uint32_t align, bool b);

struct _14109e270_Ref {
    virtual void* ScalarDtor(uint32_t flags) = 0;
    int32_t refCount;
};

extern "C" _14109e270_Ref* __fastcall FUN_141099fb0(void* mem, void* a, void* b);

struct _14109e270_Ptr {
    _14109e270_Ref* p;
    void operator=(_14109e270_Ref* rhs) {
        _14109e270_Ref* old = p;
        if (rhs != old) {
            if (rhs) {
                _InterlockedIncrement((long*)&rhs->refCount);
            }
            p = rhs;
            if (old && _InterlockedDecrement((long*)&old->refCount) == 0) {
                old->ScalarDtor(1);
            }
        }
    }
};

struct _14109e270_Obj {
    _14109e270_Ptr ptr;
    uint8_t pad8[0x30];
    uint8_t end40[8];

    // src: reasoned name
    _14109e270_Ref* __fastcall InitPtr();
};

_14109e270_Ref* __fastcall _14109e270_Obj::InitPtr() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x1b0, 0, false);
    _14109e270_Ref* res = mem ? FUN_141099fb0(mem, pad8, end40) : 0;
    ptr = res;
    return ptr.p;
}
}   // namespace f4m_14109e270

// @f4 0x14109e300
namespace f4m_14109e300 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void FUN_14109e270(void*);

void FUN_14109e300(Object* apArg1)
{
    FUN_14109e270(&apArg1->m110);
}
}   // namespace f4m_14109e300

// @f4 0x14109e310
namespace f4m_14109e310 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void FUN_14109e270(void*);

void FUN_14109e310(Object* apArg1)
{
    FUN_14109e270(&apArg1->md8);
}
}   // namespace f4m_14109e310

// @f4 0x14109e320
namespace f4m_14109e320 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void FUN_14109e270(void*);

void FUN_14109e320(Object* apArg1)
{
    FUN_14109e270(&apArg1->mb8);
}
}   // namespace f4m_14109e320

// @f4 0x14109e330
namespace f4m_14109e330 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void FUN_14109e270(void*);

void FUN_14109e330(Object* apArg1)
{
    FUN_14109e270(&apArg1->m80);
}
}   // namespace f4m_14109e330

// @f4 0x14109e340
namespace f4m_14109e340 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14109e340(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14109e340

// @f4 0x14109e380
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14109e380 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14109e380(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14109e380
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14109e3a0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14109e3a0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14109e3a0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14109e3a0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14109e3c0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14109e3c0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14109e3c0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14109e3c0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14109e3e0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14109e3e0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14109e3e0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14109e3e0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14109e400
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_14109e400 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_14109e400(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_14109e400
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x14109e420
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14109e420 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14109e420(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14109e420
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14109e440
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14109e440 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14109e440(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14109e440
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14109e460
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14109e460 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14109e460(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14109e460
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14109e480
namespace f4m_14109e480 {
struct Self14109e480 {
    void* f0;
    void* f1;
    void* value;
};

void FUN_14109e480(Self14109e480* self)
{
    self->value = nullptr;
}
}   // namespace f4m_14109e480

// @f4 0x14109e490
namespace f4m_14109e490 {
// Does nothing (an empty override or callback).
void FUN_14109e490()
{
}
}   // namespace f4m_14109e490

// @f4 0x14109e4a0
namespace f4m_14109e4a0 {
// Does nothing (an empty override or callback).
void FUN_14109e4a0()
{
}
}   // namespace f4m_14109e4a0

// @f4 0x14109e4b0
namespace f4m_14109e4b0 {
// Does nothing (an empty override or callback).
void FUN_14109e4b0()
{
}
}   // namespace f4m_14109e4b0

// @f4 0x14109e4c0
namespace f4m_14109e4c0 {
// Does nothing (an empty override or callback).
void FUN_14109e4c0()
{
}
}   // namespace f4m_14109e4c0

// @f4 0x14109e4d0
namespace f4m_14109e4d0 {
// Does nothing (an empty override or callback).
void FUN_14109e4d0()
{
}
}   // namespace f4m_14109e4d0

// @f4 0x14109e4e0
namespace f4m_14109e4e0 {
struct Handler
{
    virtual bool unk00();
    virtual bool unk08();
    virtual bool unk10();
    virtual bool unk18();
    virtual bool unk20();
    virtual bool unk28();
    virtual bool unk30();
    virtual bool unk38();
    virtual bool unk40();
    virtual bool unk48();
    virtual bool Check(void* owner);
};

struct State
{
    char unk00[0x170];
    Handler* handler;
    char unk178[0x50];
    int status;
};

void FUN_14109e4e0(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace f4m_14109e4e0

// @f4 0x14109e510
namespace f4m_14109e510 {
struct Virtual11
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual bool F10(void* apArg);
};

void FUN_14109e510(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->F10(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace f4m_14109e510

// @f4 0x14109e540
namespace f4m_14109e540 {
void FUN_1411edae0();

void FUN_14109e540(void)
{
    FUN_1411edae0();
    return;
}
}   // namespace f4m_14109e540

// @f4 0x14109e550
namespace f4m_14109e550 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14109e5c0(void*);

void FUN_14109e550(Object* apArg1)
{
    FUN_14109e5c0(&apArg1->m8);
}
}   // namespace f4m_14109e550

// @f4 0x14109e560
namespace f4m_14109e560 {
// One entry of the hash map: key, value, chain link.
struct Entry14109e560 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry14109e560* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable14109e560 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry14109e560* sentinel;   // 10 (end of chain)

    Entry14109e560* FUN_14109e560(Entry14109e560* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry14109e560* ScatterTable14109e560::FUN_14109e560(Entry14109e560* entries, uint32_t hash, const uint32_t& key)
{
    Entry14109e560* result = NULL;
    if (entries != NULL)
    {
        Entry14109e560* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14109e560

// @f4 0x14109e5c0
namespace f4m_14109e5c0 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool FUN_14109e5c0(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_14109e5c0

// @f4 0x14109e650
namespace f4m_14109e650 {
// CombatPathingRequestStandard_14109e650::GetBuilderType - class type of the path builder
// this request builds.
// src: PC_PDB_2019 0x14109e650

// BSCRC32::GenerateCRC - CRC of a class name, written through the result pointer.
void FUN_141b10470(unsigned int* result, const char* name, int caseMode, int startValue);

extern const char DAT_142d090b8[];  // "CombatPathBuilderStandard"
extern unsigned int DAT_145a59514;  // CombatPathBuilderStandard::GetClassType's class type
extern unsigned int DAT_145a59518;  // and the guard of its one-time initialisation

template <class T>
struct CombatFlagsT  // src: PDB 1.10.155
{
    T Flags;
};

struct CombatPathingRequestStandard_14109e650  // src: PDB 1.10.155
{
    virtual unsigned int GetBuilderType() const;

    char pad008[0x13c];
    CombatFlagsT<int> Flags;
};

// Every builder variant of the standard request is a CombatPathBuilderStandard,
// so each arm hands back its class type, initialised on first use.
unsigned int CombatPathingRequestStandard_14109e650::GetBuilderType() const
{
    unsigned int uiNoneClassType;
    unsigned int uiLastClassType;
    unsigned int uiFirstClassType;

    if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) != 0)
    {
        if ((DAT_145a59518 & 1) == 0)
        {
            DAT_145a59518 |= 1;
            FUN_141b10470(&uiFirstClassType, DAT_142d090b8, 0, 0);
            DAT_145a59514 = uiFirstClassType;
            return uiFirstClassType;
        }
    }
    else if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) == 0)
    {
        if ((DAT_145a59518 & 1) == 0)
        {
            DAT_145a59518 |= 1;
            FUN_141b10470(&uiLastClassType, DAT_142d090b8, 0, 0);
            DAT_145a59514 = uiLastClassType;
            return uiLastClassType;
        }
    }
    else
    {
        if ((DAT_145a59518 & 1) == 0)
        {
            DAT_145a59518 |= 1;
            FUN_141b10470(&uiNoneClassType, DAT_142d090b8, 0, 0);
            DAT_145a59514 = uiNoneClassType;
            return uiNoneClassType;
        }
    }
    return DAT_145a59514;
}
}   // namespace f4m_14109e650

// @f4 0x14109e730
namespace f4m_14109e730 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t FUN_14108a550(const char* name);
extern uint32_t DAT_145ad8684;
extern uint32_t DAT_145ad8680;
extern uint32_t DAT_145ad866c;
extern uint32_t DAT_145ad8668;
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;

// src: STRING "CombatPathRequestGeneric" (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes: CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard)
uint32_t GetCombatPathRequestGenericTypeId_14109e730()
{
    if (!(DAT_145ad8684 & 1)) {
        DAT_145ad8684 |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(DAT_145ad866c & 1)) {
            DAT_145ad866c |= 1;
            goalHash = 0;
            FUN_141b10470(&goalHash, "CombatPathingGoalPolicyFindTargetLocation", 0, 0);
            DAT_145ad8668 = goalHash;
        }
        uint32_t goalPolicy = DAT_145ad8668;
        if (!(DAT_145a5ce5c & 1)) {
            DAT_145a5ce5c |= 1;
            searchHash = 0;
            FUN_141b10470(&searchHash, "CombatPathingSearchPolicyStandard", 0, 0);
            DAT_145a5ce58 = searchHash;
        }
        uint32_t searchPolicy = DAT_145a5ce58;
        DAT_145ad8680 = FUN_14108a550("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return DAT_145ad8680;
}
}   // namespace f4m_14109e730

// @f4 0x14109e810
namespace f4m_14109e810 {
extern uint32_t DAT_145ad869c;
extern uint32_t DAT_145ad8698;
extern uint32_t DAT_145a59504;
extern uint32_t DAT_145a59500;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_14109e730();
uint32_t FUN_140872020();

// Lazily computes and caches a combined identifier.
uint32_t FUN_14109e810()
{
    if ((DAT_145ad869c & 1) == 0) {
        DAT_145ad869c |= 1;
        if ((DAT_145a59504 & 1) == 0) {
            DAT_145a59504 |= 1;
            DAT_145a59500 = FUN_14108a550("CombatPathDestinationActor");
        }
        uint32_t base = DAT_145a59500;
        uint32_t id = FUN_14109e730() ^ FUN_140872020() ^ base;
        DAT_145ad8698 = id;
        return id;
    }
    return DAT_145ad8698;
}
}   // namespace f4m_14109e810

// @f4 0x14109e8a0
namespace f4m_14109e8a0 {
extern uint32_t DAT_145ad8694;
extern uint32_t DAT_145ad8690;
extern uint32_t DAT_145a59504;
extern uint32_t DAT_145a59500;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_14109e730();
uint32_t FUN_1408720a0();

// Lazily computes and caches a combined identifier.
uint32_t FUN_14109e8a0()
{
    if ((DAT_145ad8694 & 1) == 0) {
        DAT_145ad8694 |= 1;
        if ((DAT_145a59504 & 1) == 0) {
            DAT_145a59504 |= 1;
            DAT_145a59500 = FUN_14108a550("CombatPathDestinationActor");
        }
        uint32_t base = DAT_145a59500;
        uint32_t id = FUN_14109e730() ^ FUN_1408720a0() ^ base;
        DAT_145ad8690 = id;
        return id;
    }
    return DAT_145ad8690;
}
}   // namespace f4m_14109e8a0

// @f4 0x14109e930
namespace f4m_14109e930 {
extern uint32_t DAT_145a59500;
extern uint32_t DAT_145a59504;
extern uint32_t DAT_145a59524;
extern uint32_t DAT_145a59528;
extern uint32_t DAT_145ad8688;
extern uint32_t DAT_145ad868c;

uint32_t FUN_14109e730();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_14109e930()
{
    if ((DAT_145ad868c & 1) == 0) {
        DAT_145ad868c |= 1;
        if ((DAT_145a59528 & 1) == 0) {
            DAT_145a59528 |= 1;
            DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
        }
        uint32_t value = DAT_145a59524;
        if ((DAT_145a59504 & 1) == 0) {
            DAT_145a59504 |= 1;
            DAT_145a59500 = FUN_14108a550("CombatPathDestinationActor");
        }
        uint32_t value2 = DAT_145a59500;
        DAT_145ad8688 = FUN_14109e730() ^ value2 ^ value;
    }
    return DAT_145ad8688;
}
}   // namespace f4m_14109e930

// @f4 0x14109e9e0
namespace f4m_14109e9e0 {
extern uint32_t DAT_145a59500;
extern uint32_t DAT_145a59504;
extern uint32_t DAT_145a594f0;
extern uint32_t DAT_145a594f4;
extern uint32_t DAT_145ad8678;
extern uint32_t DAT_145ad867c;

uint32_t FUN_14109e730();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_14109e9e0()
{
    if ((DAT_145ad867c & 1) == 0) {
        DAT_145ad867c |= 1;
        if ((DAT_145a594f4 & 1) == 0) {
            DAT_145a594f4 |= 1;
            DAT_145a594f0 = FUN_14108a550("CombatPath");
        }
        uint32_t value = DAT_145a594f0;
        if ((DAT_145a59504 & 1) == 0) {
            DAT_145a59504 |= 1;
            DAT_145a59500 = FUN_14108a550("CombatPathDestinationActor");
        }
        uint32_t value2 = DAT_145a59500;
        DAT_145ad8678 = FUN_14109e730() ^ value2 ^ value;
    }
    return DAT_145ad8678;
}
}   // namespace f4m_14109e9e0

// @f4 0x14109ea90
namespace f4m_14109ea90 {
extern "C" {
    extern uint32_t DAT_145ad8674;
    extern uint32_t DAT_145ad8670;
    extern uint32_t DAT_145ad866c;
    extern uint32_t DAT_145ad8668;
    extern uint32_t DAT_145a5ce5c;
    extern uint32_t DAT_145a5ce58;
    void FUN_141b10470(uint32_t* outCrc, const char* str, uint32_t seed, uint32_t len);
    void FUN_141b10830(uint32_t* outHash, uint64_t val, uint32_t seed);
}

static __forceinline uint32_t GetPolicy1_14109ea90() {
    if (!(DAT_145ad866c & 1)) {
        DAT_145ad866c |= 1;
        uint32_t v = 0;
        FUN_141b10470(&v, "CombatPathingGoalPolicyFindTargetLocation", 0, 0);
        DAT_145ad8668 = v;
    }
    return DAT_145ad8668;
}

static __forceinline uint32_t GetPolicy2_14109ea90() {
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t v = 0;
        FUN_141b10470(&v, "CombatPathingSearchPolicyStandard", 0, 0);
        DAT_145a5ce58 = v;
    }
    return DAT_145a5ce58;
}

static __forceinline uint32_t CalcStrCrc_14109ea90(const char* s) {
    uint32_t h = 0;
    FUN_141b10470(&h, s, 0, 0);
    return h;
}

static __forceinline uint32_t CalcPairHash_14109ea90(uint64_t x) {
    uint32_t h;
    FUN_141b10830(&h, x, 0);
    return h;
}

// Computes and caches the combined policy hash for CombatPathingGoalPolicyFindTargetLocation + CombatPathingSearchPolicyStandard.
// src: reasoned name
uint32_t GetPolicyHash_14109ea90() {
    if (!(DAT_145ad8674 & 1)) {
        DAT_145ad8674 |= 1;
        uint64_t comb = ((uint64_t)GetPolicy1_14109ea90() << 32) | GetPolicy2_14109ea90();
        DAT_145ad8670 = CalcStrCrc_14109ea90("CombatPathingRequestGeneric") ^ CalcPairHash_14109ea90(comb);
    }
    return DAT_145ad8670;
}
}   // namespace f4m_14109ea90

// @f4 0x14109eba0
namespace f4m_14109eba0 {
extern unsigned int DAT_145ad866c;
extern unsigned int DAT_145ad8668;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyFindTargetLocation", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyFindTargetLocation()
{
    if (!(DAT_145ad866c & 1))
    {
        DAT_145ad866c |= 1;
        unsigned int crc = 0;
        FUN_141b10470(&crc, "CombatPathingGoalPolicyFindTargetLocation", 0, 0);
        DAT_145ad8668 = crc;
    }
    return DAT_145ad8668;
}
}   // namespace f4m_14109eba0

// @f4 0x14109ebf0
namespace f4m_14109ebf0 {
extern uint32_t DAT_145ad8654, DAT_145ad8650;
extern const char DAT_142d64148[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatTargetLocation; caches the registered type ID.
uint32_t FUN_14109ebf0() {
    if (!(DAT_145ad8654 & 1)) {
        DAT_145ad8654 |= 1;
        return DAT_145ad8650 = FUN_14108a550(DAT_142d64148);
    }
    return DAT_145ad8650;
}
}   // namespace f4m_14109ebf0

// @f4 0x14109ec30
namespace f4m_14109ec30 {
extern uint32_t DAT_145ad865c, DAT_145ad8658;
extern const char DAT_142d64190[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatTargetLocationSearch; caches the registered type ID.
uint32_t FUN_14109ec30() {
    if (!(DAT_145ad865c & 1)) {
        DAT_145ad865c |= 1;
        return DAT_145ad8658 = FUN_14108a550(DAT_142d64190);
    }
    return DAT_145ad8658;
}
}   // namespace f4m_14109ec30

// @f4 0x14109ec70
namespace f4m_14109ec70 {
extern uint32_t DAT_145ad8664, DAT_145ad8660;
extern const char DAT_142d641e0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatTargetLocationSearchResult; caches the registered type ID.
uint32_t FUN_14109ec70() {
    if (!(DAT_145ad8664 & 1)) {
        DAT_145ad8664 |= 1;
        return DAT_145ad8660 = FUN_14108a550(DAT_142d641e0);
    }
    return DAT_145ad8660;
}
}   // namespace f4m_14109ec70

// @f4 0x14109ecb0
namespace f4m_14109ecb0 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t DAT_145ad866c;
extern uint32_t DAT_145ad8668;

// the path request's data ahead of its goal policy base.  src: reasoned
struct CombatPathRequestData_14109ecb0 {
    char data[0x1d0];
};

// the goal policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingGoalPolicy_14109ecb0 {
    uint32_t unk00;
};

struct CombatPathRequest_14109ecb0 : CombatPathRequestData_14109ecb0, CombatPathingGoalPolicy_14109ecb0 {
};

// src: reasoned name (returns the "CombatPathingGoalPolicyFindTargetLocation" base when asked for that type id)
CombatPathingGoalPolicy_14109ecb0* GetGoalPolicy_14109ecb0(CombatPathRequest_14109ecb0* request, uint32_t typeID)
{
    if (!(DAT_145ad866c & 1)) {
        DAT_145ad866c |= 1;
        uint32_t hash = 0;
        FUN_141b10470(&hash, "CombatPathingGoalPolicyFindTargetLocation", 0, 0);
        DAT_145ad8668 = hash;
    }
    CombatPathingGoalPolicy_14109ecb0* policy = 0;
    if (DAT_145ad8668 == typeID) policy = request;
    return policy;
}
}   // namespace f4m_14109ecb0

// @f4 0x14109ed30
namespace f4m_14109ed30 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t DAT_145ad866c;
extern uint32_t DAT_145ad8668;

// the path request's data ahead of its goal policy base.  src: reasoned
struct CombatPathRequestData_14109ed30 {
    char data[0x1d0];
};

// the goal policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingGoalPolicy_14109ed30 {
    uint32_t unk00;
};

struct CombatPathRequest_14109ed30 : CombatPathRequestData_14109ed30, CombatPathingGoalPolicy_14109ed30 {
};

// src: reasoned name (returns the "CombatPathingGoalPolicyFindTargetLocation" base when asked for that type id)
CombatPathingGoalPolicy_14109ed30* GetGoalPolicy_14109ed30(CombatPathRequest_14109ed30* request, uint32_t typeID)
{
    if (!(DAT_145ad866c & 1)) {
        DAT_145ad866c |= 1;
        uint32_t hash = 0;
        FUN_141b10470(&hash, "CombatPathingGoalPolicyFindTargetLocation", 0, 0);
        DAT_145ad8668 = hash;
    }
    CombatPathingGoalPolicy_14109ed30* policy = 0;
    if (DAT_145ad8668 == typeID) policy = request;
    return policy;
}
}   // namespace f4m_14109ed30

// @f4 0x14109edb0
namespace f4m_14109edb0 {
// Slot of an open hash table; a null next pointer marks the slot as free.
struct HashSlot
{
    uint64_t key;
    uint64_t value;
    HashSlot* next;  // 0x10
};

// Bookkeeping for handing out free slots, walking down from the last one handed out.
struct FreeSlotCursor
{
    uint32_t pad00;
    uint32_t capacity;  // 0x04
    uint32_t freeCount; // 0x08
    uint32_t lastFree;  // 0x0C

    HashSlot* FUN_14109edb0(HashSlot* slots);
};

// Returns the next free slot below the last one handed out, or null when none are left.
HashSlot* FreeSlotCursor::FUN_14109edb0(HashSlot* slots)
{
    HashSlot* slot = 0;
    if (freeCount)
    {
        uint32_t mask = capacity - 1;
        do
        {
            lastFree = (lastFree - 1) & mask;
            if (!slots[lastFree].next)
                slot = &slots[lastFree];
        } while (!slot);
        --freeCount;
    }
    return slot;
}
}   // namespace f4m_14109edb0
