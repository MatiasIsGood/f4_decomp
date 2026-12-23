// src/f4staging/f4blk_1401c0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <cstring>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x1401cc0a0
namespace f4m_1401cc0a0 {
extern "C" void FUN_140173900(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_1401cc0a0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_1401cc0a0 {
    volatile long refCount;
    uint8_t unk04[4];
    uint8_t unk08[0x18];
    uint8_t unk20[0x18];
    void* unk38;
};

extern "C" void FUN_1401cc0a0(Cls_1401cc0a0* self)
{
    if (self == nullptr) {
        return;
    }
    long old = _InterlockedDecrement(&self->refCount);
    if (old != 0) {
        return;
    }
    void* p = self->unk38;
    if (p != nullptr) {
        RefCounted_1401cc0a0* rc = static_cast<RefCounted_1401cc0a0*>(p);
        long o2 = _InterlockedDecrement(&rc->refCount);
        if (o2 == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    FUN_140173900(&self->unk20);
    FUN_140173900(&self->unk08);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, self, false);
}
}   // namespace f4m_1401cc0a0

// @f4 0x1401cc110
namespace f4m_1401cc110 {
struct UnkTable_1401cc110
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1401cc110
{
    uint64_t unk00;
    UnkTable_1401cc110 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1401cacd0(UnkTable_1401cc110* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1401cc110(UnkOwner_1401cc110* owner, uint64_t* key)
{
    UnkTable_1401cc110* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1401cacd0(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1401cc110

// @f4 0x1401cc160
namespace f4m_1401cc160 {
uintptr_t FUN_1401cacd0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1401cc160(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1401cacd0(self, a, b, c, scratch);
}
}   // namespace f4m_1401cc160

// @f4 0x1401cc180
namespace f4m_1401cc180 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray_1401cc180 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void FUN_1401cc180(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_1401cc180::FUN_1401cc180(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace f4m_1401cc180

// @f4 0x1401cc220
namespace f4m_1401cc220 {
struct HashEntry;
struct HashRemovalContext {};

struct HashTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* endOfChain;
    void* allocator;
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
bool FUN_1401cacd0(HashTable* table, HashEntry* entries, uint32_t hash,
                   const uint64_t* key, HashRemovalContext* context);

bool FUN_1401cc220(HashTable* table, const uint64_t* key)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashRemovalContext context;
    return FUN_1401cacd0(table, table->entries, hash, key, &context);
}
}   // namespace f4m_1401cc220

// @f4 0x1401cc270
namespace f4m_1401cc270 {
struct Element
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Container
{
    Element** elements;
    uint8_t unknown008[8];
    uint32_t count;
};

void FUN_1401cc270(Container* container)
{
    uint32_t index = container->count - 1;
    Element* element = container->elements[index];
    if (element != NULL)
    {
        if (_InterlockedDecrement(&element->refCount) == 0)
            element->unknown008();
    }
    --container->count;
}
}   // namespace f4m_1401cc270

// @f4 0x1401cc2e0
namespace f4m_1401cc2e0 {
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

extern HashEntry* FUN_1401cbd90(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1401cc2e0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1401cbd90(table, entries);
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
}   // namespace f4m_1401cc2e0

// @f4 0x1401cc430
namespace f4m_1401cc430 {
struct HashMap_1401cc430
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1401cb110(HashMap_1401cc430* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1401cbf90(HashMap_1401cc430* map);

void FUN_1401cc430(HashMap_1401cc430* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1401cb110(map, map->entries, keyHash, key, value, &result))
        FUN_1401cbf90(map);
}
}   // namespace f4m_1401cc430

// @f4 0x1401cc590
namespace f4m_1401cc590 {
struct BlockLinks {
    void* previous;
    void* next;
    uint32_t flags;
    uint32_t pad;
    void* tail;
};
BlockLinks* FUN_1401cc590(BlockLinks* self) {
    memset(&self->previous, 0, 8);
    self->next = 0;
    self->tail = 0;
    self->flags = 0x1000000;
    return self;
}
}   // namespace f4m_1401cc590

// @f4 0x1401cc650
namespace f4m_1401cc650 {
namespace BSModelDB {
struct DBTraits
{
    struct ArgsType
    {
        ArgsType() : pLODFade(), bPostProcess(1), bOnlyIfLoaded(0), bFaceGen(1), bLoadTextures(1), bBlockUntilLoaded(0), bKeepUV(1) {}
        struct LODFade { void* p; } pLODFade;
        uint8_t bPostProcess : 1;
        uint8_t bOnlyIfLoaded : 1;
        uint8_t bFaceGen : 1;
        uint8_t bLoadTextures : 1;
        uint8_t bBlockUntilLoaded : 1;
        uint8_t bKeepUV : 1;
        uint8_t uiRest : 2;
    };
};
}

struct ModelHandle { void* pEntry; };

int FUN_141c8de20(const char* apName, ModelHandle& arHandle, const BSModelDB::DBTraits::ArgsType& arArgs, uint32_t auiPriority);
int FUN_141c8df60(const char* apName, ModelHandle& arHandle, const BSModelDB::DBTraits::ArgsType& arArgs);

class BSMagicShaderParticles
{
public:
    void Load(const char* apSourceNIF, bool abForce);

    ModelHandle kModel;
    char pad8[8];
    bool bFailed;
};

// src: PC_PDB_2019 0x1401cc650
void BSMagicShaderParticles::Load(const char* apSourceNIF, bool abForce)
{
    BSModelDB::DBTraits::ArgsType kArgs;
    if (!abForce)
        bFailed = FUN_141c8de20(apSourceNIF, kModel, kArgs, 1) != 1;
    else
        bFailed = FUN_141c8df60(apSourceNIF, kModel, kArgs) != 1;
}
}   // namespace f4m_1401cc650

// @f4 0x1401cc6c0
namespace f4m_1401cc6c0 {
// Nothing names this function: it reads no data and no string, it has no symbol
// of its own, and the two places that call it name it no better, so it keeps its
// address.
//
// It answers a yes-or-no question about the object it is given.  The gate at
// +0x10 says whether that object holds anything to check.  With the gate unset
// there is nothing there to fail the check, so the answer is yes without looking
// any further.  With the gate set the question belongs to the object held at +0,
// and one that is missing answers no, because only something actually present can
// satisfy the check.
//
// What gets checked is three flags - bits 28, 29 and 30 of a word at +0xc of the
// held object - and two of their eight combinations answer yes: the lower two set
// with the top one clear, or the top one set with the lower two clear.  What those
// three flags mean is not visible from here, so they are left unnamed and only the
// two combinations that answer yes are listed; every other combination, and every
// other part of that word, answers no.
//
// Only the widths the code uses are claimed here: the gate is one byte, the flags
// sit inside a whole word, the held object is reached through a whole pointer, and
// the answer is a byte.  Nothing else about either object is known, so the fields
// before the ones used are left as filler rather than guessed at.
struct Flagged
{
    char         unused[0x0c];   // nothing before the flags is used here
    unsigned int flags;
};

struct Owner
{
    Flagged* flagged;
    char     unused[0x08];       // nothing between the two used here is modelled
    bool     gate;
};

bool FUN_1401cc6c0(Owner* owner)
{
    if (owner->gate)
    {
        Flagged* flagged = owner->flagged;
        if (flagged != 0)
        {
            switch (flagged->flags & 0x70000000)
            {
                case 0x30000000:
                case 0x40000000:
                    return true;
                default:
                    break;
            }
        }

        return false;
    }

    return true;
}
}   // namespace f4m_1401cc6c0

// @f4 0x1401cc6f0
namespace f4m_1401cc6f0 {
struct Object_1401cc6f0 {
    virtual void unk00() = 0;
    virtual void Release() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void* unk30() = 0;

    long refCount;              
    uint8_t unk0c[0xfc];        
    uint64_t flags;             
};

struct Provider_1401cc6f0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;
    virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;
    virtual void unk1f8() = 0;
    virtual void unk200() = 0;
    virtual void unk208() = 0;
    virtual void unk210() = 0;
    virtual void unk218() = 0;
    virtual void unk220() = 0;
    virtual void unk228() = 0;
    virtual void unk230() = 0;
    virtual void unk238() = 0;
    virtual void unk240() = 0;
    virtual void unk248() = 0;
    virtual void unk250() = 0;
    virtual void unk258() = 0;
    virtual void unk260() = 0;
    virtual void unk268() = 0;
    virtual void unk270() = 0;
    virtual void unk278() = 0;
    virtual void unk280() = 0;
    virtual void unk288() = 0;
    virtual void unk290() = 0;
    virtual void unk298() = 0;
    virtual void unk2a0() = 0;
    virtual void unk2a8() = 0;
    virtual void unk2b0() = 0;
    virtual void unk2b8() = 0;
    virtual void unk2c0() = 0;
    virtual void unk2c8() = 0;
    virtual void unk2d0() = 0;
    virtual void unk2d8() = 0;
    virtual void unk2e0() = 0;
    virtual void unk2e8() = 0;
    virtual void unk2f0() = 0;
    virtual void unk2f8() = 0;
    virtual void unk300() = 0;
    virtual void unk308() = 0;
    virtual void unk310() = 0;
    virtual void unk318() = 0;
    virtual void unk320() = 0;
    virtual void unk328() = 0;
    virtual void unk330() = 0;
    virtual void unk338() = 0;
    virtual void unk340() = 0;
    virtual void unk348() = 0;
    virtual void unk350() = 0;
    virtual void unk358() = 0;
    virtual void unk360() = 0;
    virtual void unk368() = 0;
    virtual void unk370() = 0;
    virtual void unk378() = 0;
    virtual void unk380() = 0;
    virtual void unk388() = 0;
    virtual void unk390() = 0;
    virtual void unk398() = 0;
    virtual void unk3a0() = 0;
    virtual void unk3a8() = 0;
    virtual void unk3b0() = 0;
    virtual void unk3b8() = 0;
    virtual void unk3c0() = 0;
    virtual void unk3c8() = 0;
    virtual void unk3d0() = 0;
    virtual void unk3d8() = 0;
    virtual void unk3e0() = 0;
    virtual void unk3e8() = 0;
    virtual void unk3f0() = 0;
    virtual void unk3f8() = 0;
    virtual void unk400() = 0;
    virtual void unk408() = 0;
    virtual void unk410() = 0;
    virtual void unk418() = 0;
    virtual void unk420() = 0;
    virtual void unk428() = 0;
    virtual void unk430() = 0;
    virtual void unk438() = 0;
    virtual void unk440() = 0;
    virtual void unk448() = 0;
    virtual void unk450() = 0;
    virtual void unk458() = 0;
    virtual Object_1401cc6f0* unk460() = 0;
};

void FUN_1401cc790(void* self, void* value, uint32_t arg3);

void FUN_1401cc6f0(void* self, Provider_1401cc6f0* provider, uint32_t arg3)
{
    Object_1401cc6f0* object = provider->unk460();
    if (object != 0) {
        _InterlockedIncrement(&object->refCount);
        Object_1401cc6f0* current = provider->unk460();
        void* value;
        if (((uint8_t)(current->flags >> 14) & 1) != 0)
            value = current->unk30();
        else
            value = 0;
        FUN_1401cc790(self, value, arg3);
        long count0 = _InterlockedDecrement(&object->refCount);
        if (count0 == 0)
            object->Release();
    }
}
}   // namespace f4m_1401cc6f0

// @f4 0x1401cc8c0
namespace f4m_1401cc8c0 {
class BSTPointerArray2 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct Owner {
    void* first;
    void* second;
    void* third;
    void* fourth;
};

struct Context {
    Owner* owner;
    BSTPointerArray2* arr;
    void* target;
};

void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);
void FUN_1401cd900(void*, Context*);
void FUN_1401ccbb0(void*, BSTPointerArray2*, void*);
void FUN_141b10fc0(BSTArrayBase*);
void FUN_141b11250(BSTArrayHeapAllocator*);

void FUN_1401cc8c0(Owner* self, void* target)
{
    BSTPointerArray2 arr;
    FUN_141b10fd0(&arr);
    FUN_141b10d00(&arr);
    Context ctx;
    ctx.owner = self;
    ctx.arr = &arr;
    ctx.target = target;
    FUN_1401cd900(self->second, &ctx);
    FUN_1401ccbb0(target, &arr, self->fourth);
    if (arr.data != 0)
    {
        arr.Deallocate();
        arr.size = 0;
    }
    FUN_141b10fc0(&arr);
    FUN_141b11250(&arr);
}
}   // namespace f4m_1401cc8c0

// @f4 0x1401cc960
namespace f4m_1401cc960 {
struct BSMagicShaderParticles;
struct NodeBase;

struct BSMagicShaderParticles
{
    uint8_t pad0[0x8];
    NodeBase* m8;
    uint8_t pad10[0x1];
    unsigned char m11;
    unsigned char m12;
};

struct FadeNode;

struct NodeBase
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
    uint8_t padc[0x1c];
    FadeNode* m28;
};

struct FlagsObj
{
    uint8_t pad0[0x18];
    int m18;
};

struct RefObj
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
    uint8_t padc[0xfc];
    __int64 m108;
};

struct FadeNode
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
    virtual void* vf61(NodeBase*);
};

struct StopFlag
{
    bool stopped;
};

extern "C" void FUN_1401cd760(void*, const bool&);
extern "C" FlagsObj* FUN_141cadef0(void*);
extern "C" RefObj* FUN_1427d2570(void*);
extern "C" void* FUN_1427d25f0(RefObj*, int);

void FUN_1401cc960(BSMagicShaderParticles* apThis)
{
    if (apThis->m11 != 0)
    {
        void* value = apThis->m8;
        StopFlag flag = {};
        FUN_1401cd760(value, flag.stopped);
        NodeBase* value9 = (NodeBase *)(apThis->m8->m28);
        if (apThis->m8->m28 != 0)
        {
            FadeNode* value3 = apThis->m8->m28;
            FlagsObj* result2 = FUN_141cadef0(apThis->m8->m28);
            result2->m18 &= -0x401;
            RefObj* result3 = FUN_1427d2570(apThis->m8);
            if (result3 != 0)
            {
                _InterlockedIncrement((long*)&result3->m8);
            }
            value3->vf61(apThis->m8);
            if (result3 != 0)
            {
                result3->m108 &= -0x40000001;
                FUN_1427d25f0(result3, 0);
                long count0 = _InterlockedDecrement((long*)&result3->m8);
                if (count0 == 0)
                {
                    result3->vf1();
                }
            }
            value9 = (NodeBase *)(value3);
        }
    }
    if (apThis->m8 != 0)
    {
        NodeBase* value10 = apThis->m8;
        apThis->m8 = 0;
        long count1 = _InterlockedDecrement((long*)&value10->m8);
        if (count1 == 0)
        {
            value10->vf1();
        }
    }
    apThis->m11 = 0;
    apThis->m12 = 0;
}
}   // namespace f4m_1401cc960

// @f4 0x1401cca40
namespace f4m_1401cca40 {
struct Owner;
struct Tag {}; void FUN_1401cd830(Owner* owner, const Tag* tag);

// src: reasoned name
struct Object {
    void* unknown000;
    Owner* owner;
    char unknown010[2];
    bool started;

    void FUN_1401cca40();
};

// Starts once.
void Object::FUN_1401cca40()
{
    if (!started) {
        started = true;
        FUN_1401cd830(owner, &Tag());
    }
}
}   // namespace f4m_1401cca40

// @f4 0x1401cca70
namespace f4m_1401cca70 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1401cca70(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1401cca70

// @f4 0x1401cca80
namespace f4m_1401cca80 {
// src: reasoned — recognizes the object's three supported category values.
bool IsSupportedObjectCategory(const void *object) {
  switch (*(static_cast<const uint8_t *>(object) + 0x158)) {
  case 3:
  case 5:
  case 8:
    return true;
  default:
    return false;
  }
}
}   // namespace f4m_1401cca80

// @f4 0x1401ccab0
namespace f4m_1401ccab0 {
struct BuiltGeometry;
struct LockRegistry;

// Vertex size and byte offsets of the vertex attributes, unpacked from the packed vertex description.
struct VertexOffsets
{
    uint32_t vertexSize;
    uint32_t position;
    uint32_t normal;
    uint32_t skinning;
};

// Mapped view of the geometry's buffers.
struct GeometryLock
{
    void* mapping;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint32_t indexOffset;
    char* vertices;
    char* indices;
};

extern LockRegistry DAT_1461e0900;

BuiltGeometry* FUN_141baa6c0(char* vertices, char* indices, uint32_t vertexCount, uint32_t indexCount,
                             VertexOffsets* offsets, bool skinned);
void FUN_141d0dec0(LockRegistry* registry, GeometryLock* lock);

struct TriShape
{
    uint64_t reserved000;
    uint8_t reserved008[0x138];
    void* skinInstance;
    void* rendererData;
    uint64_t vertexDesc;
    uint64_t reserved158;
    uint32_t triangleCount;
    uint16_t vertexCount;

    GeometryLock* FUN_141d2c2a0(bool forRead);
    BuiltGeometry* FUN_1401ccab0();
};

// Builds a geometry object from the shape's mapped vertex and index data, or returns null without renderer data.
BuiltGeometry* TriShape::FUN_1401ccab0()
{
    uint32_t vertices = vertexCount;
    uint32_t indexCount = triangleCount * 3;
    if (rendererData)
    {
        GeometryLock* lock = FUN_141d2c2a0(true);
        char* vertexData = lock->vertices;
        char* indexData = lock->mapping ? vertexData + lock->indexOffset : lock->indices;
        VertexOffsets offsets;
        offsets.vertexSize = (uint32_t)((vertexDesc << 2) & 0x3C);
        offsets.position = (uint32_t)((vertexDesc >> 2) & 0x3C);
        offsets.normal = (uint32_t)((vertexDesc >> 14) & 0x3C);
        bool skinned = skinInstance != 0;
        if (skinned)
        {
            offsets.skinning = (uint32_t)((vertexDesc >> 26) & 0x3C);
        }
        BuiltGeometry* geometry = FUN_141baa6c0(vertexData, indexData, vertices, indexCount, &offsets, skinned);
        FUN_141d0dec0(&DAT_1461e0900, lock);
        return geometry;
    }
    return 0;
}
}   // namespace f4m_1401ccab0

// @f4 0x1401ccbb0
namespace f4m_1401ccbb0 {
class NiAVObject;
class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;

struct NiMatrix3 { float m_entry[3][4]; }; // Three rows of four floats.
struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
struct NiBound { NiPoint3 m_kCenter; float m_fRadius; };

struct NiRTTI;
class BSGeometry;
class NiSwitchNode;
class BSFadeNode;

// The cast queries through IsTriShape follow NiObject vtable order.
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual class BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual class NiTriBasedGeom* IsTriBasedGeom();
    virtual class BSTriShape* IsTriShape();
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};

namespace BSStringPool { class Entry; }
class NiExtraData : public NiObject { public: BSFixedString m_kName; };

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString&) const;
    bool AddExtraData(NiExtraData*);
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

template <class T, class Owner>
struct NiTFlags
{
    T flags;
    bool GetBit(unsigned int bit) const { return ((flags >> bit) & 1) != 0; }
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template <class T>
struct NiTObjectArray
{
    virtual ~NiTObjectArray();
    T* m_pBase;
    uint16_t m_usMaxSize, m_usSize;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class BSGeometry : public NiAVObject
{
public:
    NiBound modelBound;
    NiPointer<class NiProperty> properties[2]; // Alpha and shader properties.
    NiPointer<class NiSkinInstance> skinInstance;
    void* rendererData;
    uint64_t vertexDesc;
    unsigned char geometryType;
};

class BSTriShape : public BSGeometry {};

class BSPositionData : public NiExtraData
{
public:
    uint16_t* uiUnknown18; // meaning unknown
    uint16_t* uiUnknown20; // meaning unknown
    unsigned int uiUnknown28; // meaning unknown
    unsigned int uiUnknown2C; // meaning unknown
    unsigned int uiUnknown30; // meaning unknown
};

class NiPSysMeshEmitter
{
public:
    void AddGeometryEmitter(BSTriShape*);
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

extern BSFixedString DAT_1458d4c00; // MSParticleRootName
extern BSFixedString DAT_145c0a080; // BSPositionData extra-data name
BSPositionData* FUN_1401ccab0(BSTriShape*); // CreatePositionData

namespace
{
// src: PC_PDB_2019 0x1401ccbb0
void SetupMSTarget(NiAVObject* apObject, BSTArray<NiPSysMeshEmitter*, BSTArrayHeapAllocator>& apEmitters,
                   bool (*apFilter)(NiAVObject*))
{
    if (apObject->m_uFlags.GetBit(10) || (apFilter && !apFilter(apObject)))
        return;

    if (apObject->IsTriShape())
    {
        switch (apObject->IsTriShape()->geometryType)
        {
        case 3:
        case 5:
        case 8:
            break;
        default:
            return;
        }

        BSPositionData* positionData = static_cast<BSPositionData*>(apObject->IsTriShape()->GetExtraData(DAT_145c0a080));
        if (positionData)
            ++positionData->uiUnknown30;
        else
        {
            positionData = FUN_1401ccab0(apObject->IsTriShape());
            if (!positionData)
                return;
            apObject->AddExtraData(positionData);
        }

        for (auto it = apEmitters.begin(), end = apEmitters.end(); it != end; ++it)
        {
            NiPSysMeshEmitter* emitter = *it;
            emitter->AddGeometryEmitter(apObject->IsTriShape());
        }
    }
    else if (apObject->IsNode() && apObject->m_kName.pData != DAT_1458d4c00.pData)
    {
        NiNode* node = static_cast<NiNode*>(apObject);
        for (unsigned int i = 0; i < node->m_kChildren.m_usSize; ++i)
        {
            NiAVObject* child = node->m_kChildren.m_pBase[i].m_pObject;
            if (child)
                SetupMSTarget(child, apEmitters, apFilter);
        }
    }
}
}
}   // namespace f4m_1401ccbb0

// @f4 0x1401ccd50
namespace f4m_1401ccd50 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1401ccd50Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The run-time type of a scene graph object: its name and its parent type.  src: PC_PDB_2019 NiRTTI
struct NiRTTI {
    const char* name;
    const NiRTTI* parent;
};

// NiPSysMeshEmitter::ms_RTTI and BSPSysInheritVelocityModifier::ms_RTTI (by the casts that follow them).
extern const NiRTTI DAT_145c0bd68;
extern const NiRTTI DAT_145c0bda0;

// A reference-counted scene graph object.  src: PC_PDB_2019 NiObject
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    bool IsKindOf(const NiRTTI& rtti) const
    {
        const NiRTTI* type = GetRTTI();
        while (type) {
            if (type == &rtti) {
                return true;
            }
            type = type->parent;
        }
        return false;
    }

    uint32_t m_uiRefCount;
};

// A counted reference to a scene graph object.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            if (object) {
                object->IncRefCount();
            }
            T* old = m_pObject;
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSTriShape : public NiObject {
};

// An array of counted references.  src: PC_PDB_2019 NiTObjectArray
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    void RemoveAll()
    {
        for (uint16_t i = 0; i < m_usSize; ++i) {
            m_pBase[i] = nullptr;
        }
        m_usSize = 0;
        m_usESize = 0;
    }

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

class NiAVObject;
class NiParticleSystem;

// A particle system modifier.  src: PC_PDB_2019 NiPSysModifier
class NiPSysModifier : public NiObject {
public:
};

// The emitter that emits from meshes.  src: PC_PDB_2019 NiPSysMeshEmitter
class NiPSysMeshEmitter : public NiPSysModifier {
public:
    char unk10[0xa0 - 0x10];
    bool bGeomListChanged;
    float fSurfaceArea;
    bool bUseEmitterSizeAdjustments;
    NiTObjectArray<NiPointer<BSTriShape> > m_kGeomEmitterArray;
    char unkc8[0xe0 - 0xc8];
    uint32_t m_eInitVelocityType;
    uint32_t m_eEmissionType;
};

// The modifier that hands the emitter's velocity on.  src: f4decomp_symbols.json (SetEmitter)
class BSPSysInheritVelocityModifier : public NiPSysModifier {
public:
    void SetEmitter(NiAVObject* emitter);
};

// A node of a pointer list.  src: PC_PDB_2019 NiTListItem
template <class T>
struct NiTListItem {
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

// A list of counted references.  src: PC_PDB_2019 NiTPointerList
template <class T>
class NiTPointerList {
public:
    const T& GetNext(NiTListItem<T>*& pos) const
    {
        const T& element = pos->m_element;
        pos = pos->m_pkNext;
        return element;
    }

    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    uint32_t m_uiCount;
};

// A particle system.  src: PC_PDB_2019 NiParticleSystem
class NiParticleSystem {
public:
    char unk00[0x170];
    NiTPointerList<NiPointer<NiPSysModifier> > m_kModifierList;
};

// A scene graph object.  src: PC_PDB_2019 NiAVObject
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual NiParticleSystem* Unk90();
};

// The settings the visitor reads.
struct Unknown1401ccd50Settings {
    char unk00[0x13];
    bool unk13;
};

// A BSTArray of mesh emitters on the heap allocator.
class Unknown1401ccd50Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(NiPSysMeshEmitter* item)
    {
        Unknown1401ccd50Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(NiPSysMeshEmitter*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            NiPSysMeshEmitter** slot = static_cast<NiPSysMeshEmitter**>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// The visitor of BSMagicShaderParticles that points the particle systems of a model at an emitter: mesh emitters
// emit from the given meshes and are collected, velocity modifiers inherit the emitter's velocity.
// src: PC_PDB_2019 0x1401ccd50
class Unknown1401ccd50Visitor {
public:
    uint32_t FUN_1401ccd50(NiAVObject* apObj);

    Unknown1401ccd50Settings* settings;
    Unknown1401ccd50Array* emitters;
    NiAVObject* emitter;
};

uint32_t Unknown1401ccd50Visitor::FUN_1401ccd50(NiAVObject* apObj)
{
    NiParticleSystem* system = apObj->Unk90();
    if (system) {
        NiTListItem<NiPointer<NiPSysModifier> >* pos = system->m_kModifierList.m_pkHead;
        while (pos) {
            NiPSysModifier* modifier = system->m_kModifierList.GetNext(pos);
            if (modifier) {
                if (modifier->IsKindOf(DAT_145c0bd68)) {
                    NiPSysMeshEmitter* meshEmitter = static_cast<NiPSysMeshEmitter*>(modifier);
                    meshEmitter->m_kGeomEmitterArray.RemoveAll();
                    meshEmitter->bGeomListChanged = true;
                    meshEmitter->m_eEmissionType = 3;
                    meshEmitter->bUseEmitterSizeAdjustments = settings->unk13;
                    emitters->Add(meshEmitter);
                } else if (modifier->IsKindOf(DAT_145c0bda0)) {
                    static_cast<BSPSysInheritVelocityModifier*>(modifier)->SetEmitter(emitter);
                }
            }
        }
    }
    return 0;
}
}   // namespace f4m_1401ccd50

// @f4 0x1401ccf30
namespace f4m_1401ccf30 {
// src: modding community (engine RTTI and particle emitter types)
struct NiRTTI {
    const char* name;
    const NiRTTI* baseType;

    static bool IsKindOf(const NiRTTI* type, const NiRTTI* expected)
    {
        for (; type; type = type->baseType) {
            if (type == expected)
                return true;
        }
        return false;
    }
};

struct NiParticleSystem;
struct NiPSysModifier;
struct NiAVObject;
struct NiObjectNET;

// src: reasoned name (a named attachment shared by mesh users)
struct MeshAttachment {
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint32_t useCount;
};

struct BSFixedString;
extern const BSFixedString DAT_145c0a080;
extern const NiRTTI DAT_145c0bd68;
MeshAttachment* FUN_141b97a10(NiObjectNET* object, const BSFixedString& name);
void FUN_141b97a60(NiAVObject* object, const BSFixedString& name);

// src: modding community (vtable slots)
struct NiObject {
    virtual void Reserved00();
    virtual void Reserved01();
    virtual const NiRTTI* GetRTTI() const;
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual NiObjectNET* AsObjectNET();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
    virtual NiParticleSystem* AsParticleSystem();
};

struct NiAVObject : NiObject {
};

struct NiPSysModifier : NiObject {
};

// src: reasoned name (linked list of particle system modifiers)
struct ParticleModifierEntry {
    ParticleModifierEntry* next;
    ParticleModifierEntry* previous;
    NiPSysModifier* modifier;

    static NiPSysModifier* const& Next(ParticleModifierEntry*& position)
    {
        NiPSysModifier* const& modifier = position->modifier;
        position = position->next;
        return modifier;
    }
};

struct NiParticleSystem : NiObject {
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    ParticleModifierEntry* modifiers;
};

// src: reasoned name (bounded array of emitter meshes)
struct EmitterMeshes {
    void* allocatorVtable;
    NiAVObject** data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;

    NiAVObject* At(uint32_t index) const
    {
        return index < size ? data[index] : nullptr;
    }
};

struct NiPSysMeshEmitter : NiPSysModifier {
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    EmitterMeshes meshes;
};

// src: reasoned name (release mesh attachments used by particle emitters)
int ReleaseParticleMeshAttachments(void*, NiObject* object)
{
    NiParticleSystem* system = object->AsParticleSystem();
    if (system) {
        ParticleModifierEntry* position = system->modifiers;
        while (position) {
            NiPSysModifier* modifier = ParticleModifierEntry::Next(position);
            if (!modifier)
                continue;

            const NiRTTI* type = modifier->GetRTTI();
            if (NiRTTI::IsKindOf(type, &DAT_145c0bd68)) {
                NiPSysMeshEmitter* emitter = static_cast<NiPSysMeshEmitter*>(modifier);
                const uint32_t count = emitter->meshes.size;
                for (uint32_t index = 0; index < count; ++index) {
                    NiAVObject* mesh = emitter->meshes.At(index);
                    MeshAttachment* attachment = FUN_141b97a10(mesh->AsObjectNET(), DAT_145c0a080);
                    if (attachment) {
                        if (attachment->useCount == 1)
                            FUN_141b97a60(mesh, DAT_145c0a080);
                        else
                            --attachment->useCount;
                    }
                }
            }
        }
        return 1;
    }
    return 0;
}
}   // namespace f4m_1401ccf30
