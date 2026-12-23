// src/f4staging/f4blk_140280000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "NiPoint3.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x140282020
namespace f4m_140282020 {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<MovementHandlerAgentAnimationDriven, MovementAgent> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentAnimationDriven_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140282020

// @f4 0x140282070
namespace f4m_140282070 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_140282070(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140282070

// @f4 0x1402820d0
namespace f4m_1402820d0 {
class MovementAgent;

// Interface of a factory that creates products of one type.
template <class Product>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Deleting destructor of the movement-agent creator interface.
IBSTCreator<MovementAgent>* FUN_1402820d0(IBSTCreator<MovementAgent>* creator, unsigned int flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_1402820d0

// @f4 0x140282120
namespace f4m_140282120 {
extern "C" void FUN_1424e84c0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" char DAT_142c68fa8[];
extern "C" char DAT_142c69020[];
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980[];

struct MovementHandlerAgentAnimationDriven_140282120 {
    void* vtable0;
    uint64_t unk08;
    uint64_t unk10;
    void* vtable18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

extern "C" MovementHandlerAgentAnimationDriven_140282120* FUN_140282120(MovementHandlerAgentAnimationDriven_140282120* self, uint32_t flags)
{
    void* vt0 = DAT_142c68fa8;
    uint32_t f = flags;
    void* vt18 = DAT_142c69020;
    MovementHandlerAgentAnimationDriven_140282120* obj = self;
    self->vtable0 = vt0;
    self->vtable18 = vt18;
    if (self->unk58 != nullptr) {
        self->unk58 = nullptr;
    }
    FUN_1424e84c0(self);
    if (f & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00 ? (void*)&DAT_1438cce00 : (void*)&DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, false);
    }
    return obj;
}
}   // namespace f4m_140282120

// @f4 0x1402821c0
namespace f4m_1402821c0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_1402821c0(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_1402821c0

// @f4 0x1402822b0
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_1402822b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void FUN_1402822b0(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_1402822b0
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x1402822d0
namespace f4m_1402822d0 {
void FUN_141b41e60(void*);

class TESObjectREFR {
public:
    void FUN_1402822d0();
};

void TESObjectREFR::FUN_1402822d0()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    FUN_141b41e60(this);
}
}   // namespace f4m_1402822d0

// @f4 0x1402822e0
namespace f4m_1402822e0 {
void FUN_1424e9b50();

void FUN_1402822e0(void)
{
    FUN_1424e9b50();
    return;
}
}   // namespace f4m_1402822e0

// @f4 0x1402822f0
namespace f4m_1402822f0 {
// BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementAgent>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorMovementAgentEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorMovementAgentEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<MovementAgent>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorMovementAgentEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorMovementAgentEntry* FUN_1402822f0(BSFixedStringIBSTCreatorMovementAgentEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorMovementAgentEntry* BSFixedStringIBSTCreatorMovementAgentEntryKernel::FUN_1402822f0(BSFixedStringIBSTCreatorMovementAgentEntry* entries)
{
    BSFixedStringIBSTCreatorMovementAgentEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1402822f0

// @f4 0x1402823b0
namespace f4m_1402823b0 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void FUN_1424e9b50();

struct Vector3_1402823b0 {
    float x;
    float y;
    float z;
};

struct Scaler_1402823b0 {
    char unk00[0x10];
    float scale;
};

void FUN_1402823b0(Scaler_1402823b0* scaler, Vector3_1402823b0* vector)
{
    if (!(0.0f >= scaler->scale))
    {
        FUN_1424e9b50();
        float s = scaler->scale;
        vector->x *= s;
        vector->y *= s;
        vector->z *= s;
    }
    else
    {
        vector->x = DAT_145c08da0;
        vector->y = DAT_145c08da4;
        vector->z = DAT_145c08da8;
    }
}
}   // namespace f4m_1402823b0

// @f4 0x140282440
namespace f4m_140282440 {
// Does nothing (an empty override or callback).
void FUN_140282440()
{
}
}   // namespace f4m_140282440

// @f4 0x140282450
namespace f4m_140282450 {
// src: reasoned name

extern unsigned char DAT_1465946b8[];

void* FUN_140282450()
{
    return DAT_1465946b8;
}
}   // namespace f4m_140282450

// @f4 0x140282460
namespace f4m_140282460 {
// Returns the object itself.
void* FUN_140282460(void* self) { return self; }
}   // namespace f4m_140282460

// @f4 0x140282470
namespace f4m_140282470 {
// src: PC_PDB_2019 0x140282470
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<MovementAgent>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class MovementAgent;
class BSFixedString { const char* m_data; };

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_1436de5ec;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_1436de5ec), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<MovementAgent>, 64, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_1458e148c;
extern uint32_t DAT_1458e1ab8;
extern FactoryInstance DAT_1458e1490;
void FUN_142b617f0();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_1458e148c;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_1458e148c, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_1458e148c;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_1458e1ab8 & 1))
    {
        DAT_1458e1ab8 |= 1;
        new (&DAT_1458e1490) FactoryInstance;
        atexit(FUN_142b617f0);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_1458e148c = 2;
    }
    return DAT_1458e1490;
}
}   // namespace f4m_140282470

// @f4 0x1402825d0
namespace f4m_1402825d0 {
struct VTable_140281680 {
    void* unk00;
    void (*func08)(void* self, void* out);
};

struct Object_140281680 {
    VTable_140281680* vtable;
};

extern "C" bool FUN_1402825d0(Object_140281680* self, uint8_t* out)
{
    self->vtable->func08(self, out);
    self->vtable->func08(self, out + 4);
    self->vtable->func08(self, out + 8);
    return true;
}
}   // namespace f4m_1402825d0

// @f4 0x140282610
namespace f4m_140282610 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool FUN_140282610(Arg* first, Arg* second);
};

void FUN_140282840(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::FUN_140282610(Arg* first, Arg* second)
{
    FUN_140282840(&member, first, &second);
    return true;
}
}   // namespace f4m_140282610

// @f4 0x140282630
namespace f4m_140282630 {
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void FUN_1402826f0(void* table, void* entries, uint32_t hash, void* entry);

void FUN_140282630(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x618);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x40;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x618) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                FUN_1402826f0(self, *reinterpret_cast<void**>(base + 0x618), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_140282630

// @f4 0x1402826f0
namespace f4m_1402826f0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1402822f0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1402826f0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1402822f0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1402826f0

// @f4 0x140282840
namespace f4m_140282840 {
struct MovementAgent;
struct BSFixedString;
struct IBSTCreator;
struct NoOpPreviousValueFunctor
{
    uint8_t unused;
};

struct BSTScatterTableBase_282840
{
    uint8_t pad0[0x618];
    void* entries;
};

extern "C" void FUN_141b10830(unsigned int* hash, const void* key, unsigned int seed);
extern "C" bool FUN_1402816e0(void* table, void* entries, unsigned int hash, const void* key,
                              const void* value, NoOpPreviousValueFunctor* functor);
extern "C" void FUN_140282630(void* table);

// src: PC_PDB_2019 0x140282840
void BSTScatterTableBase_282840_SetAtImpl(BSTScatterTableBase_282840* table, const BSFixedString* key,
                                          IBSTCreator const* const* value)
{
    unsigned int hashOut;
    FUN_141b10830(&hashOut, *(const void**)key, 0);
    unsigned int hash = hashOut;
    NoOpPreviousValueFunctor functor;
    if (!FUN_1402816e0(table, table->entries, hash, key, value, &functor)) {
        do {
            FUN_140282630(table);
        } while (!FUN_1402816e0(table, table->entries, hash, key, value, &functor));
    }
}
}   // namespace f4m_140282840

// @f4 0x1402828d0
namespace f4m_1402828d0 {
// src: PC_PDB_2019 layout of MovementVector
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

// src: PC_PDB_2019 0x1402828d0
class MovementVector
{
public:
    void SetDirection(const NiPoint3& arDirection);

private:
    NiPoint3A EulerAngles;
    float fSpeed;
};

// src: PC_PDB_2019 0x1402828d0
void MovementVector::SetDirection(const NiPoint3& arDirection)
{
    // Q14: Save the horizontal components in this order before computing the angles.
    const __m128 y = _mm_load_ss(&arDirection.y);
    const __m128 x = _mm_load_ss(&arDirection.x);
    const __m128 xSquared = _mm_mul_ss(x, x);
    const __m128 ySquared = _mm_mul_ss(y, y);
    const float horizontalLength = _mm_cvtss_f32(_mm_sqrt_ps(_mm_add_ss(xSquared, ySquared)));
    const float pitch = -atan2f(arDirection.z, horizontalLength);
    EulerAngles.y = 0.0f;
    EulerAngles.x = pitch;
    EulerAngles.z = atan2f(_mm_cvtss_f32(x), _mm_cvtss_f32(y));
}
}   // namespace f4m_1402828d0

// @f4 0x140282940
namespace f4m_140282940 {
extern "C" float atan2f(float, float);

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

class MovementVector {
public:
    void SetDirectionAndSpeed(const NiPoint3& arDirectionAndSpeed);
    NiPoint3A EulerAngles;
    float fSpeed;
};

// src: PC_PDB_2019 0x140282940
void MovementVector::SetDirectionAndSpeed(const NiPoint3& arDirectionAndSpeed) {
    const __m128 vx = _mm_load_ss(&arDirectionAndSpeed.x);
    const __m128 vy = _mm_load_ss(&arDirectionAndSpeed.y);
    const __m128 vz = _mm_load_ss(&arDirectionAndSpeed.z);
    const __m128 planarSquared = _mm_add_ss(_mm_mul_ss(vx, vx), _mm_mul_ss(vy, vy));
    fSpeed = _mm_cvtss_f32(_mm_sqrt_ps(_mm_add_ss(planarSquared, _mm_mul_ss(vz, vz))));

    // Q14: Read y before x and keep the horizontal length in a scalar temporary.
    const __m128 y = _mm_load_ss(&arDirectionAndSpeed.y);
    const __m128 x = _mm_load_ss(&arDirectionAndSpeed.x);
    const float z = arDirectionAndSpeed.z;
    const __m128 horizontalSquared = _mm_add_ss(_mm_mul_ss(x, x), _mm_mul_ss(y, y));
    const float horizontal = _mm_cvtss_f32(_mm_sqrt_ps(horizontalSquared));
    EulerAngles.x = -atan2f(z, horizontal);
    EulerAngles.y = 0.0f;
    EulerAngles.z = atan2f(_mm_cvtss_f32(x), _mm_cvtss_f32(y));
}
}   // namespace f4m_140282940

// @f4 0x140282a50
namespace f4m_140282a50 {
struct Vector3
{
    float x;
    float y;
    float z;
};

class FloatWriter
{
public:
    virtual ~FloatWriter();
    virtual void WriteFloat(float value);
};

bool FUN_140282a50(FloatWriter* writer, const Vector3& vector)
{
    writer->WriteFloat(vector.x);
    writer->WriteFloat(vector.y);
    writer->WriteFloat(vector.z);
    return true;
}
}   // namespace f4m_140282a50

// @f4 0x140282b10
namespace f4m_140282b10 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	unsigned int u20;
	char pad24[0x4];
	unsigned __int64 u28;
	unsigned int u30;
};
extern void* DAT_142c69118[];
void FUN_1424e8480(Object* apThis);
extern void* DAT_142c69190[];

Object* FUN_140282b10(Object* apThis)
{
	FUN_1424e8480(apThis);
	apThis->pVtable = DAT_142c69118;
	apThis->pVtable18 = DAT_142c69190;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_140282b10

// @f4 0x140282b80
namespace f4m_140282b80 {
template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : handle(o.handle) {}
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& o) : Handle(o) {}
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetHandle();
};

class TESForm {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50();
    virtual TESObjectREFR* AsReference();

    static TESForm* GetFormByNumericID(uint32_t id);
};

class SubObj {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void Reset(uint32_t arg);
};

class Container {
public:
    virtual void V0(); virtual void V1(); virtual void V2();
    virtual SubObj* Find(void* key);
};

class IdProvider {
public:
    virtual void V0();
    virtual uint32_t GetFormID();
};

extern "C" char DAT_1465946b8[];
extern "C" BSUntypedPointerHandle<21, 5> DAT_1438cce04;

struct Target {
    uint8_t pad00[0x10];
    IdProvider* provider;
    uint8_t pad18[8];
    uint32_t state20;
    uint32_t pad24;
    Container* container28;
    BSUntypedPointerHandle<21, 5> handle30;
};

void FUN_140282b80(Target* self) {
    self->state20 = 0;
    if (self->container28) {
        SubObj* sub = self->container28->Find(DAT_1465946b8);
        if (sub) {
            sub->Reset(0);
            self->state20 = 1;
        }
    }
    uint32_t formId = self->provider->GetFormID();
    TESForm* form = TESForm::GetFormByNumericID(formId);
    TESObjectREFR* refr = nullptr;
    self->handle30 = (form && (refr = form->AsReference()) != nullptr)
                         ? static_cast<BSUntypedPointerHandle<21, 5>>(refr->GetHandle())
                         : DAT_1438cce04;
}
}   // namespace f4m_140282b80

// @f4 0x140282c30
namespace f4m_140282c30 {
struct AnimationEventName;
extern AnimationEventName DAT_1465946b8;

class MovementAnimationControl {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void SetActive(bool active);
};

class MovementAnimationGraph {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual MovementAnimationControl* FindControl(const AnimationEventName* name);
};

struct AnimationMovementHandler {
    char base[0x20];
    unsigned int mode;
    MovementAnimationGraph* graph;
};

void FUN_140282c30(AnimationMovementHandler* handler)
{
    if (handler->mode == 1) {
        if (handler->graph) {
            MovementAnimationControl* control = handler->graph->FindControl(&DAT_1465946b8);
            if (control)
                control->SetActive(true);
        }
    }
    handler->mode = 0;
}
}   // namespace f4m_140282c30

// @f4 0x140282c90
namespace f4m_140282c90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_140282c90(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_140282c90

// @f4 0x140282ca0
namespace f4m_140282ca0 {
struct Obj {
    char m_pad_0x0[0x28];
    void* m_value;
};

void FUN_140282ca0(Obj* self) { self->m_value = 0; }
}   // namespace f4m_140282ca0

// @f4 0x140282cb0
namespace f4m_140282cb0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_1458e1af0;
extern FixedString DAT_1458e1ae8;

void FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*function)());
void DAT_142b618a0();

// The handler agent name, built on first use and released at exit.
const FixedString* FUN_140282cb0()
{
    if (!(DAT_1458e1af0 & 1))
    {
        DAT_1458e1af0 |= 1;
        FUN_141b41d40(&DAT_1458e1ae8, "Graph Driven Animation Driven Handler Agent");
        FUN_142936bcc(DAT_142b618a0);
    }
    return &DAT_1458e1ae8;
}
}   // namespace f4m_140282cb0

// @f4 0x140282d10
namespace f4m_140282d10 {
struct StringEntry;
struct FixedString
{
    StringEntry* entry;
};

extern FixedString DAT_1458e1ae8;
extern uint32_t DAT_1458e1af0;

void FUN_141b41d40(FixedString* name, const char* text);
int FUN_142936bcc(void (*cleanup)());
void DAT_142b618a0();

FixedString* FUN_140282d10()
{
    if (!(DAT_1458e1af0 & 1))
    {
        DAT_1458e1af0 |= 1;
        FUN_141b41d40(&DAT_1458e1ae8, "Graph Driven Animation Driven Handler Agent");
        FUN_142936bcc(DAT_142b618a0);
    }
    return &DAT_1458e1ae8;
}
}   // namespace f4m_140282d10

// @f4 0x140282d70
namespace f4m_140282d70 {
// Graph-driven, animation-driven movement agent handler (RTTI).
class MovementHandlerAgentGraphDrivenAnimationDriven
{
public:
    virtual unsigned char FUN_140282d70();
};

// Movement agent type code reported by this handler.
unsigned char MovementHandlerAgentGraphDrivenAnimationDriven::FUN_140282d70()
{
    return 0x83;
}
}   // namespace f4m_140282d70

// @f4 0x140282d80
namespace f4m_140282d80 {
// Returns a fixed byte value.
unsigned char FUN_140282d80() { return 0x83; }
}   // namespace f4m_140282d80

// @f4 0x140282ea0
namespace f4m_140282ea0 {
// Does nothing (an empty override or callback).
void FUN_140282ea0()
{
}
}   // namespace f4m_140282ea0

// @f4 0x140282eb0
namespace f4m_140282eb0 {
struct SourceObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct TargetObject
{
    void** vtable;
};

void FUN_140282eb0(SourceObject* source, TargetObject* target)
{
    ((void (*)(TargetObject*, uint32_t))target->vtable[4])(target, source->unk20);
}
}   // namespace f4m_140282eb0

// @f4 0x140282ed0
namespace f4m_140282ed0 {
// A stream a pathing object is read from.  src: RTTI (BSPathingStreamRead), f4decomp_symbols.json (BSPathingStream::Trait<float>::Read)
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& arValue);
    virtual bool Unknown10();
    virtual bool Unknown18();
    virtual bool ReadUInt32(uint32_t& arValue);
};

// The key of the movement interface the handler switches.
class Unknown140282ed0InterfaceID;
extern const Unknown140282ed0InterfaceID DAT_1465946b8;

// A movement interface that can be turned on and off.
class Unknown140282ed0Interface {
public:
    virtual ~Unknown140282ed0Interface();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void SetEnabled(bool abEnabled);
};

// Where a movement agent registers with its controller.  src: RTTI (IMovementControllerRegisterInterface)
class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual Unknown140282ed0Interface* QueryInterface(const Unknown140282ed0InterfaceID& arID);
};

// A reference count kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

class IMovementState;
class TESObjectREFR;

// A part of a movement controller.  src: PC_PDB_2019 MovementAgent
class MovementAgent : public BSIntrusiveRefCounted {
public:
    virtual ~MovementAgent();

    const IMovementState* pMovementState;
};

// The interface of a movement handler.  src: RTTI (IMovementHandlerAgent)
class IMovementHandlerAgent {
public:
    virtual ~IMovementHandlerAgent();
};

// A movement agent that handles movement.  src: PC_PDB_2019 MovementHandlerAgent
class MovementHandlerAgent : public MovementAgent, public IMovementHandlerAgent {
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T>
class BSPointerHandle {
public:
    uint32_t uiHandle;
};

// A movement handler driven by the animation graph.  src: PC_PDB_2019 MovementHandlerAgentGraphDrivenAnimationDriven
class MovementHandlerAgentGraphDrivenAnimationDriven : public MovementHandlerAgent {
public:
    // src: PC_PDB_2019 MovementHandlerAgentGraphDrivenAnimationDriven::StateData
    struct StateData {
        enum TRANSITION_STATE {
        };

        void Read(BSPathingStreamRead& arStream)
        {
            uint32_t uiState;
            arStream.ReadUInt32(uiState);
            eTransitionState = static_cast<TRANSITION_STATE>(uiState);
        }

        TRANSITION_STATE eTransitionState;
    };

    virtual void LoadGame(BSPathingStreamRead& arStream);

    StateData State;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSPointerHandle<TESObjectREFR> hRefr;
};

// Reads the transition state; outside state 1 the switched interface is turned on again.  src: PC_PDB_2019 0x140282ed0
void MovementHandlerAgentGraphDrivenAnimationDriven::LoadGame(BSPathingStreamRead& arStream)
{
    State.Read(arStream);
    if (State.eTransitionState != 1 && pRegisterInterface) {
        Unknown140282ed0Interface* pInterface = pRegisterInterface->QueryInterface(DAT_1465946b8);
        if (pInterface) {
            pInterface->SetEnabled(true);
        }
    }
}
}   // namespace f4m_140282ed0

// @f4 0x140282f40
namespace f4m_140282f40 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140282f40(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140282f40

// @f4 0x140282fc0
namespace f4m_140282fc0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140282fc0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140282fc0
