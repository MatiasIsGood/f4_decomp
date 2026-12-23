// src/f4staging/f4blk_141330000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x14133e030
namespace f4m_14133e030 {
// Engine string handle, stored as one pointer-sized field.
struct BSFixedString {
    const char* handle;
};

struct CachedErrorMessageStandIn {
    void* field_00;
    void*** field_08;
    BSFixedString name;
};

struct FormattedMessageBuffer {
    char text[0x400];
    const char* formatted;
    int length;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern char DAT_142c4bb83[];
extern char DAT_142d90a50[];

void FUN_141b41d40(BSFixedString* message, const char* text);
void FUN_141b41e70(BSFixedString* message, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_142b57d10();
void* FUN_140550b00(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* FUN_141b41ed0(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* FUN_14133e030(CachedErrorMessageStandIn* self, void* name) {
    const char* text = DAT_142c4bb83;
    uint32_t guard = DAT_1458d4178;
    if ((guard & 1) == 0) {
        guard |= 1;
        DAT_1458d4178 = guard;
        FUN_141b41d40(&DAT_1458d4170, text);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (self->name.handle == DAT_1458d4170.handle) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        FUN_140550b00(&buffer, DAT_142d90a50, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        FUN_141b41e70(&self->name, text);
    }
    return FUN_141b41ed0(name, &self->name);
}
}   // namespace f4m_14133e030

// @f4 0x14133e100
namespace f4m_14133e100 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_141338850(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_14133e100(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_141338850(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_14133e100

// @f4 0x14133e180
namespace f4m_14133e180 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_1413393e0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_14133e180(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_1413393e0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_14133e180

// @f4 0x14133e200
namespace f4m_14133e200 {
extern "C" int atexit(void (*)());

class BSFixedString {
public:
    const char* pData;   // +0x00
    BSFixedString() throw();
    BSFixedString(char const* aText) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString const& arOther) throw();
    BSFixedString& operator=(char const* aText) throw();
};

class FixedLengthMemoryManagementPol {
public:
};

template <class T, int N, class Policy>
class BSStringT {
public:
    T m_buffer[N];
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() {}
    int SPrintF(const char*, ...);
};

typedef BSStringT<char, 1024, FixedLengthMemoryManagementPol> Buffer;

extern "C" BSFixedString DAT_1458d4170;
extern "C" unsigned int DAT_1458d4178;
extern "C" char DAT_142c4bb83[];
extern "C" char DAT_142d90ac8[];
extern "C" void DAT_142b57d10();

inline void* operator new(size_t, void* apWhere) throw() { return apWhere; }

struct Self {
    void* vtable;                // +0x00
    void* pLambda;               // +0x08
    BSFixedString sMessage;      // +0x10
};

// src: PC_PDB_2019 0x14133e200
void FUN_14133e200(Self* self, BSFixedString& arMessage)
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(&DAT_142b57d10);
    }
    if (self->sMessage.pData == DAT_1458d4170.pData)
    {
        const char* pName = *(const char**)self->pLambda;
        {
            Buffer buffer;
            buffer.SPrintF(DAT_142d90ac8, pName);
            self->sMessage = (buffer.pString ? buffer.pString : DAT_142c4bb83);
        }
    }
    arMessage = self->sMessage;
}
}   // namespace f4m_14133e200

// @f4 0x14133e2d0
namespace f4m_14133e2d0 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_14133e2d0

// @f4 0x14133e3c0
namespace f4m_14133e3c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_14133e3c0()
{
}
}   // namespace f4m_14133e3c0

// @f4 0x14133e470
namespace f4m_14133e470 {
class Counted_14133e470
{
public:
    virtual ~Counted_14133e470() {}
    volatile long refCount;     // 0x08
};

struct Result_14133e470
{
    Result_14133e470() {}
    Result_14133e470(const Result_14133e470& o) : raw(o.raw) {}

    union
    {
        struct
        {
            int code;
            int pad;
        };
        uint64_t raw;
    };
};

class Source_14133e470
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool Fetch(int id, Counted_14133e470** out);     // slot 9 (+0x48)
};

Result_14133e470* FUN_1426fcb40(Result_14133e470* result, Counted_14133e470** input, int flags);

Result_14133e470* FUN_14133e470(Result_14133e470* out, Source_14133e470* source)
{
    Counted_14133e470* held = 0;
    Result_14133e470 failed;
    Result_14133e470 fetched;
    Result_14133e470* result;
    if (source->Fetch(0x6c, &held))
        result = FUN_1426fcb40(&fetched, &held, 0);
    else
    {
        failed.raw = 0;
        failed.code = 1;
        result = &failed;
    }
    *out = *result;
    Counted_14133e470* p = held;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        delete p;
    return out;
}
}   // namespace f4m_14133e470

// @f4 0x14133e510
namespace f4m_14133e510 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_14133e510(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_14133e510

// @f4 0x14133e6c0
namespace f4m_14133e6c0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_14133e6c0(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_14133e6c0

// @f4 0x14133e870
namespace f4m_14133e870 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_14133ee40(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_14133e870(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_14133ee40(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_14133e870

// @f4 0x14133e980
namespace f4m_14133e980 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void FUN_1412f9a60(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void DAT_1413033a0(void* item);

// A BSIntrusiveRefCounted container.
struct Shared14133e980 {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void FUN_14133e980(Shared14133e980* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        FUN_1412f9a60(shared->contents, DAT_1413033a0, true);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_14133e980

// @f4 0x14133e9e0
namespace f4m_14133e9e0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412ea010();

class Shared_FUN_1426ebfa0
{
public:
    ~Shared_FUN_1426ebfa0() throw();
    int FUN_1426ed210() throw();

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }
};

class SharedArray_14133e9e0
{
public:
    Shared_FUN_1426ebfa0** data;    // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    BSTArrayBase base;              // 0x10

    void FUN_14133e9e0(uint32_t index, uint32_t count);
};

void SharedArray_14133e9e0::FUN_14133e9e0(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        if (data)
        {
            Shared_FUN_1426ebfa0** it = data;
            if (base.size)
            {
                uint64_t i = base.size;
                do
                {
                    Shared_FUN_1426ebfa0* shared = *it;
                    if (shared && shared->FUN_1426ed210() == 0)
                        delete shared;
                    ++it;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
        return;
    }
    FUN_1412ea010();
    base.MoveItems(data, index, index + count, base.size - index - count, 8);
    base.size -= count;
}
}   // namespace f4m_14133e9e0

// @f4 0x14133eac0
namespace f4m_14133eac0 {
struct UnkTable_14133eac0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14133eac0
{
    uint64_t unk00;
    UnkTable_14133eac0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_14133a600(UnkTable_14133eac0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_14133eac0(UnkOwner_14133eac0* owner, uint64_t* key)
{
    UnkTable_14133eac0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_14133a600(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14133eac0

// @f4 0x14133eb10
namespace f4m_14133eb10 {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool FUN_14133a600(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool FUN_14133eb10(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::FUN_14133eb10(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return FUN_14133a600(table, hash, key, removed);
}
}   // namespace f4m_14133eb10

// @f4 0x14133eb30
namespace f4m_14133eb30 {
struct TableEntry_141337ae0;
struct Table_141337ae0;

struct TableEntry_14133eb30;

// A hash table keyed by 64-bit values.
struct Table_14133eb30
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    TableEntry_14133eb30* entries;   // 0x20
};

// Owns the table at 0x10.
struct TableOwner_14133eb30
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    Table_14133eb30 table;           // 0x10
};

// Hashes a 64-bit key.
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
// Removes the entry for key; removed receives a one-byte result.
bool FUN_1412f4d80(Table_141337ae0*,TableEntry_141337ae0*,uint32_t,const uint64_t*,uint8_t*);

// Removes key from the owner's table.
bool FUN_14133eb30(TableOwner_14133eb30* owner, const uint64_t* key)
{
    Table_14133eb30* table = &owner->table;
    uint8_t removed;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    return FUN_1412f4d80((Table_141337ae0*)table, (TableEntry_141337ae0*)table->entries, hash, key, &removed);
}
}   // namespace f4m_14133eb30

// @f4 0x14133eb80
namespace f4m_14133eb80 {
// One 24-byte slot of the scatter table: key, value, chain link (null when the slot is free).
struct Entry14133eb80 {
    uint64_t key;
    uint64_t value;
    Entry14133eb80* next;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141b41ed0(Entry14133eb80* dest, Entry14133eb80* src);
void FUN_14133d640(uint64_t* dest, uint64_t* src);
void FUN_14133d3b0(Entry14133eb80* entry);

struct Iterator14133eb80 {
    Entry14133eb80* entry;
    Entry14133eb80* end;
};

// A BSTScatterTable: hashed slots with chained collisions.
class ScatterTable14133eb80 {
public:
    Iterator14133eb80 FUN_14133eb80(Iterator14133eb80 where);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk0C;
    Entry14133eb80* sentinel;
    uint64_t unk18;
    Entry14133eb80* entries;
};

// Erases the entry the iterator points at and returns an iterator to the next used slot.
Iterator14133eb80 ScatterTable14133eb80::FUN_14133eb80(Iterator14133eb80 where)
{
    Entry14133eb80* entry = where.entry;
    if (entry) {
        Entry14133eb80* removed = entry->next;
        if (removed) {
            if (removed == sentinel) {
                // Last link of its chain: unlink it from its predecessor and free the slot itself.
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                Entry14133eb80* prev = &entries[hash & (capacity - 1)];
                if (prev != entry) {
                    while (prev->next != entry)
                        prev = prev->next;
                    prev->next = sentinel;
                }
                removed = entry;
                ++entry;
            } else {
                // Pull the next link of the chain into this slot and free that one instead.
                FUN_141b41ed0(entry, removed);
                FUN_14133d640(&entry->value, &removed->value);
                entry->next = removed->next;
                if (removed < entry)
                    ++entry;
            }
            removed->next = 0;
            FUN_14133d3b0(removed);
            ++freeCount;
        }
        // Skip forward to the next used slot.
        bool found = false;
        while (!found && entry < where.end) {
            if (entry->next)
                found = true;
            else
                ++entry;
        }
    }
    Iterator14133eb80 result;
    result.entry = entry;
    result.end = where.end;
    return result;
}
}   // namespace f4m_14133eb80

// @f4 0x14133ec80
namespace f4m_14133ec80 {
struct HashMap_14133ec80
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_14133a600(HashMap_14133ec80* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_14133ec80(HashMap_14133ec80* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_14133a600(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14133ec80

// @f4 0x14133ece0
namespace f4m_14133ece0 {
struct ScatterEntry
{
    void* key;
    void* value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ScatterEntry* chainEnd;
    void* allocator;
    ScatterEntry* entries;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void FUN_14133ece0(ScatterTable* table, uint32_t requestedCapacity)
{
    if (!requestedCapacity)
        return;
    if (table->entries || table->capacity)
        return;

    uint32_t capacity = 1;
    uint32_t shiftsRemaining = 31;
    while (capacity < requestedCapacity && shiftsRemaining--)
        capacity *= 2;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    ScatterEntry* entry = static_cast<ScatterEntry*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(ScatterEntry) * static_cast<size_t>(capacity), 0, false));
    table->entries = entry;
    if (entry) {
        table->capacity = capacity;
        table->freeCount = capacity;
        table->freeHint = capacity;
        if (capacity) {
            do {
                entry->next = 0;
                ++entry;
            } while (--capacity);
        }
    }
}
}   // namespace f4m_14133ece0

// @f4 0x14133edd0
namespace f4m_14133edd0 {
void FUN_141b41ed0(void* apThis, void* apOther);
void FUN_14133d640(void* apThis, void* apOther);

void FUN_14133edd0(char* apThis, char* apOther)
{
	FUN_141b41ed0(apThis, apOther);
	FUN_14133d640(apThis + 8, apOther + 8);
}
}   // namespace f4m_14133edd0

// @f4 0x14133ee00
namespace f4m_14133ee00 {
void FUN_141b41ed0(void* apThis, void* apOther);
void FUN_14133d640(void* apThis, void* apOther);

void FUN_14133ee00(char* apThis, void* apA, void* apB)
{
	FUN_141b41ed0(apThis, apA);
	FUN_14133d640(apThis + 8, apB);
}
}   // namespace f4m_14133ee00

// @f4 0x14133ee40
namespace f4m_14133ee40 {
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

extern HashEntry* FUN_14133e2d0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14133ee40(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_14133e2d0(table, entries);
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
}   // namespace f4m_14133ee40

// @f4 0x14133ef90
namespace f4m_14133ef90 {
struct HashMap_14133ef90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14133c5b0(HashMap_14133ef90* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14133e870(HashMap_14133ef90* map);

void FUN_14133ef90(HashMap_14133ef90* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14133c5b0(map, map->entries, keyHash, key, value, &result))
        FUN_14133e870(map);
}
}   // namespace f4m_14133ef90
