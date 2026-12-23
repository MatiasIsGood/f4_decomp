// src/f4staging/f4blk_141080000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"

// @f4 0x141088010
namespace f4m_141088010 {
// src: PC_PDB_2019 0x141088010

class Actor;
struct BSHandleRefObject { void** m_vtable; volatile long m_refCount; };
class Actor {
public:
    uint8_t pad0[0x20];
    BSHandleRefObject m_refObject;
    uint8_t pad1[0x60];
    float m_f0x90;
    float m_f0x94;
};
template <class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    T* m_pSecond;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};
static inline void releaseActor(Actor* p) throw() {
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}
struct BSPointerHandle { unsigned int m_bits; };
extern "C" {
    bool FUN_140023740(BSPointerHandle& aHandle, NiPointer<Actor>& aOut);
    int  FUN_1410874c0(void const* aFunctor, Actor* aMember);
}
struct CombatMember {
    BSPointerHandle m_handle;
    uint8_t pad[0x14];
};
struct MemberArray {
    CombatMember* m_pData;
    uint8_t pad[8];
    uint32_t m_uiCount;
};
struct CombatGroup {
    uint8_t pad0[0x20];
    MemberArray m_Members;
};

struct ActorRef { Actor* p; };

// src: PC_PDB_2019 0x141088010
int FUN_141088010(CombatGroup const* aGroup, void const* arFunctor, Actor* apIgnoreMember)
{
    int result = 1;
    unsigned int i = 0;
    for (; i < aGroup->m_Members.m_uiCount; ++i)
    {
        if (result != 1)
            break;
        BSPointerHandle handle = aGroup->m_Members.m_pData[i].m_handle;
        {
            NiPointer<Actor> spmember;
            FUN_140023740(handle, spmember);
            spmember.m_pSecond = spmember.m_pObject;
            ActorRef ar = { spmember.m_pObject };
            if (ar.p)
            {
                if (ar.p != apIgnoreMember)
                    result = FUN_1410874c0(arFunctor, ar.p);
                releaseActor(ar.p);
            }
        }
    }
    return result;
}
}   // namespace f4m_141088010

// @f4 0x1410880e0
namespace f4m_1410880e0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_1410880e0(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_1410880e0

// @f4 0x141088150
namespace f4m_141088150 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void FUN_141088150(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_141088150

// @f4 0x141088210
namespace f4m_141088210 {
struct ScatterEntry_1403e64e0 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_1403e64e0* next;

    ScatterEntry_1403e64e0(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry_1403e64e0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1403e64e0;
extern ScatterEntry_1403e64e0* FUN_141089760(ScatterTable_1403e64e0* table, ScatterEntry_1403e64e0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1403e64e0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1403e64e0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool FUN_141088210(ScatterEntry_1403e64e0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable_1403e64e0::FUN_141088210(ScatterEntry_1403e64e0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1403e64e0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1403e64e0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1403e64e0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1403e64e0* freeEntry = FUN_141089760(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_1403e64e0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1403e64e0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1403e64e0), entry, sizeof(ScatterEntry_1403e64e0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1403e64e0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141088210

// @f4 0x141088380
namespace f4m_141088380 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_141088210(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_141089ef0(Object* object);

// Retries an operation until it succeeds.
void FUN_141088380(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_141088210(object, object->field_20, value, id, arg, extra))
        FUN_141089ef0(object);
}
}   // namespace f4m_141088380

// @f4 0x141088420
namespace f4m_141088420 {
void FUN_141b10d00(void*);

void* FUN_141088420(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x408);
    return apArg1;
}
}   // namespace f4m_141088420

// @f4 0x1410885b0
namespace f4m_1410885b0 {
void FUN_141b10d00(void*);

void* FUN_1410885b0(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x408);
    return apArg1;
}
}   // namespace f4m_1410885b0

// @f4 0x1410885e0
namespace f4m_1410885e0 {
// NiTArray<CombatGroup*, NiTMallocInterface<CombatGroup*>> (Gamebryo array of 8-byte CombatGroup* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_CombatGroup {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<CombatGroup*, NiTMallocInterface<CombatGroup*>> (src: RTTI)
extern const void* const DAT_142d63e10[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTArray<CombatGroup*, NiTMallocInterface<CombatGroup*>>(maxSize, growBy)
NiTArray_CombatGroup* ConstructNiTArray_CombatGroup(NiTArray_CombatGroup* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142d63e10;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_1410885e0

// @f4 0x141088630
namespace f4m_141088630 {
class CombatGroup;

void* FUN_141b3d6c0(size_t size);

template <class T>
class NiTMallocInterface {};

template <class T, class Allocator>
class NiTArray {
public:
    virtual void Destroy();

    NiTArray(uint16_t initialCapacity, uint16_t growth)
        : capacity(initialCapacity), firstFree(0), size(0), growBy(growth)
    {
        if (initialCapacity)
            entries = static_cast<T*>(FUN_141b3d6c0(size_t(initialCapacity) * sizeof(T)));
        else
            entries = 0;
    }

    T* entries;
    uint16_t capacity;
    uint16_t firstFree;
    uint16_t size;
    uint16_t growBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
public:
    virtual void Destroy();

    NiTPrimitiveArray(uint16_t capacity, uint16_t growBy)
        : NiTArray<T, NiTMallocInterface<T> >(capacity, growBy) {}

    NiTPrimitiveArray* FUN_141088630(uint16_t capacity, uint16_t growBy);
};

template <>
NiTPrimitiveArray<CombatGroup*>*
NiTPrimitiveArray<CombatGroup*>::FUN_141088630(uint16_t capacity, uint16_t growth)
{
    this->NiTPrimitiveArray::NiTPrimitiveArray(capacity, growth);
    return this;
}
}   // namespace f4m_141088630

// @f4 0x141088690
namespace f4m_141088690 {
// src: PC_PDB_2019 0x141088690
class BSReadWriteLock {
public:
	BSReadWriteLock();

	unsigned int uiWriterThread;
	volatile unsigned int uiLock;
};

class CombatDialogueManager;

// Singleton instance pointer (pack: pinstanceS).
extern CombatDialogueManager* g_145a5c978;

// Singleton base stores the instance before member ctors run.  src: PC_PDB_2019 0x141088690
template <class T>
class BSTSingletonSDM {
public:
	BSTSingletonSDM();

	unsigned int pad00;
};

template <>
inline BSTSingletonSDM<CombatDialogueManager>::BSTSingletonSDM()
{
	g_145a5c978 = reinterpret_cast<CombatDialogueManager*>(this);
}

// src: PC_PDB_2019 0x141088690
class CombatDialogueManager : public BSTSingletonSDM<CombatDialogueManager> {
public:
	CombatDialogueManager();

	BSReadWriteLock Lock;
};

CombatDialogueManager::CombatDialogueManager()
{
}
}   // namespace f4m_141088690

// @f4 0x1410886f0
namespace f4m_1410886f0 {
// src: PC_PDB_2019 0x1410886f0
// BSTArray<NiPointer<Actor>, BSTSmallArrayHeapAllocator<1024> >::~BSTArray() (Game/AI/Combat/CombatManager.cpp):
// releases the actors, frees the storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);

class Actor : public TESObjectREFR
{
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }
};

template class BSTArray<NiPointer<Actor>, BSTSmallArrayHeapAllocator<1024> >;
}   // namespace f4m_1410886f0

// @f4 0x1410887d0
namespace f4m_1410887d0 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141089dc0(uint32_t* key, uint64_t* value);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b0f450(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void FUN_1410887d0(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                FUN_141089dc0(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace f4m_1410887d0

// @f4 0x1410889b0
namespace f4m_1410889b0 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

extern unsigned __int64 DAT_145ad8330;
unsigned __int64 FUN_14106b680(void*);

void FUN_1410889b0(Object* apThis)
{
	unsigned __int64 r0 = FUN_14106b680(&apThis->k10);
	unsigned __int64 v0 = r0;
	DAT_145ad8330 = 0;
}
}   // namespace f4m_1410889b0

// @f4 0x141088a80
namespace f4m_141088a80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1410887d0(void*, int);

void* FUN_141088a80(void* apArg1, int apArg2)
{
    FUN_1410887d0((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_141088a80

// @f4 0x141088ae0
namespace f4m_141088ae0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, __int64>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215Int64Entry {
    uint32_t key;
    uint64_t value;
    BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* FUN_141088ae0(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleActorBSUntypedPointerHandle215Int64Entry* BSPointerHandleActorBSUntypedPointerHandle215Int64Entry::FUN_141088ae0(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_141088ae0

// @f4 0x141088b30
namespace f4m_141088b30 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d63e10;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_141b3d920(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_141088b30(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142d63e10;
    FUN_141b3d920(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141088b30

// @f4 0x141088ba0
namespace f4m_141088ba0 {
// src: RTTI (the vftable ??_7?$NiTArray@PEAVCombatGroup@@V?$NiTMallocInterface@PEAVCombatGroup@@@@@@6B@).
// NiTArray<CombatGroup*, NiTMallocInterface<CombatGroup*>> teardown entry point (virtual slot 0).
class CombatGroup;

template <class T> class NiTMallocInterface {};

template <class T, class Allocator>
class NiTArray {
public:
    NiTArray(unsigned int destroy);
    virtual ~NiTArray() {}

    void* m_pBase;
};

// The array's block is released with the engine's global allocator.
void NiFree(void* p);

// A lazily initialized, shared bookkeeping object and its initialization guard.
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980[];

extern "C" void FUN_141b0f450(void* object, void* guard);
extern "C" void FUN_141b0f2e0(void* object, void* array, int count);

// src: RTTI — NiTArray<CombatGroup*, NiTMallocInterface<CombatGroup*>>.
template <class T, class Allocator>
NiTArray<T, Allocator>::NiTArray(unsigned int destroy) {
    // Release the element block first; the low bit of the flag selects the
    // additional bookkeeping pass over the array.
    NiFree(m_pBase);
    if (destroy & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
}

template class NiTArray<CombatGroup*, NiTMallocInterface<CombatGroup*> >;
}   // namespace f4m_141088ba0

// @f4 0x141088c10
namespace f4m_141088c10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141004eb0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141088c10(void* apArg1, int apArg2)
{
    FUN_141004eb0(apArg1, apArg2);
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
}   // namespace f4m_141088c10

// @f4 0x141088c70
namespace f4m_141088c70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_1459da200;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141088c70(void* apArg1, unsigned char apArg2)
{
    DAT_1459da200 = 0;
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
}   // namespace f4m_141088c70

// @f4 0x141088cc0
namespace f4m_141088cc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a5c978;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141088cc0(void* apArg1, unsigned char apArg2)
{
    DAT_145a5c978 = 0;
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
}   // namespace f4m_141088cc0

// @f4 0x141088d10
namespace f4m_141088d10 {
struct CombatObject;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141025910(CombatObject* object);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

CombatObject* FUN_141088d10(CombatObject* object, unsigned flags)
{
    FUN_141025910(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141088d10

// @f4 0x141088d70
namespace f4m_141088d70 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The singleton pointer.
extern void* DAT_145ad8330;

struct Singleton141088d70 {
    void* vftable;       // 00
    char pad08[8];
    char source[0x50];   // 10

    Singleton141088d70* FUN_141088d70(uint32_t flags);
};
// Destructor of the member at +0x10.
void FUN_14106b680(void* source);

// Scalar deleting destructor of a singleton: destroy the member, clear the singleton pointer, free when asked.
Singleton141088d70* Singleton141088d70::FUN_141088d70(uint32_t flags)
{
    FUN_14106b680(source);
    DAT_145ad8330 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141088d70

// @f4 0x141088de0
namespace f4m_141088de0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411de8d0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141088de0(void* apArg1, int apArg2)
{
    FUN_1411de8d0(apArg1, apArg2);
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
}   // namespace f4m_141088de0

// @f4 0x141088e40
namespace f4m_141088e40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1408bf9f0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141088e40(void* apArg1, int apArg2)
{
    FUN_1408bf9f0(apArg1, apArg2);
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
}   // namespace f4m_141088e40

// @f4 0x141088ea0
namespace f4m_141088ea0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141095320(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141088ea0(void* apArg1, int apArg2)
{
    FUN_141095320(apArg1, apArg2);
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
}   // namespace f4m_141088ea0

// @f4 0x141088f00
namespace f4m_141088f00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410a7ab0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141088f00(void* apArg1, int apArg2)
{
    FUN_1410a7ab0(apArg1, apArg2);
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
}   // namespace f4m_141088f00

// @f4 0x141088f60
namespace f4m_141088f60 {
// A sparse table of pointer slots: dense storage, a used extent, a live count
// and a growth step.  src: reasoned name
struct SlotTable
{
    void* m_pUnknown;       // +0x00
    void** m_pSlots;        // +0x08
    uint16_t m_uiCapacity;  // +0x10
    uint16_t m_uiSize;      // +0x12
    uint16_t m_uiCount;     // +0x14
    uint16_t m_uiGrow;      // +0x16
};

extern "C" void FUN_14108a3f0(SlotTable* self, uint32_t aCount);

// Inserts the pointer into the first free slot, or appends it; returns the
// slot index, or -1 for a null pointer.  src: reasoned name
int SlotTable_Insert(SlotTable* self, void* const& value)
{
    if (!value)
        return -1;

    for (uint16_t i = 0; i < self->m_uiSize; ++i)
    {
        if (!self->m_pSlots[i])
        {
            self->m_pSlots[i] = value;
            ++self->m_uiCount;
            return i;
        }
    }

    uint32_t index = self->m_uiSize;
    if (index >= self->m_uiCapacity)
        FUN_14108a3f0(self, index + self->m_uiGrow);

    if (index >= self->m_uiSize)
    {
        self->m_uiSize = index + 1;
        if (value)
            ++self->m_uiCount;
    }
    else
    {
        if (value)
        {
            if (!self->m_pSlots[index])
                ++self->m_uiCount;
        }
        else
        {
            if (self->m_pSlots[index])
                --self->m_uiCount;
        }
    }

    self->m_pSlots[index] = value;
    return index;
}
}   // namespace f4m_141088f60
