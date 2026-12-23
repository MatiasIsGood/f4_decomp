// src/f4staging/f4blk_141c10000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <cstdint>
#include <float.h>

// @f4 0x141c11060
namespace f4m_141c11060 {
void FUN_141b41ed0(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void FUN_141c11060(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        FUN_141b41ed0(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_141c11060

// @f4 0x141c110b0
namespace f4m_141c110b0 {
void FUN_141b41ed0(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void FUN_141c110b0(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        FUN_141b41ed0(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_141c110b0

// @f4 0x141c11100
namespace f4m_141c11100 {
// BSTScatterTableEntry<BSFixedString, NiControllerSequence*>: one slot of the hash table.
struct BSFixedStringNiControllerSequenceEntry {
    void* key;
    void* value;
    BSFixedStringNiControllerSequenceEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values NiControllerSequence*: the counts of a hash table.
struct BSFixedStringNiControllerSequenceEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringNiControllerSequenceEntry* GetNewEntry(BSFixedStringNiControllerSequenceEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringNiControllerSequenceEntry* BSFixedStringNiControllerSequenceEntryKernel::GetNewEntry(BSFixedStringNiControllerSequenceEntry* entries)
{
    BSFixedStringNiControllerSequenceEntry* entry = nullptr;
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
}   // namespace f4m_141c11100

// @f4 0x141c11180
namespace f4m_141c11180 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a7c8;

class NiControllerManager {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiControllerManager::GetRTTI() const
{
    return &DAT_145c0a7c8;
}
}   // namespace f4m_141c11180

// @f4 0x141c11190
namespace f4m_141c11190 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
};
int FUN_141c11190(const UnknownRecord* record)
{
    return record->unk0c;
}
}   // namespace f4m_141c11190

// @f4 0x141c111a0
namespace f4m_141c111a0 {
// Object whose pointer field at 0x38 is read below; earlier fields are unknown.
class Unk141c111a0 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;

    void* FUN_141c111a0();
};

static_assert(offsetof(Unk141c111a0, unk38) == 0x38, "field offset");

// Returns the pointer stored at offset 0x38.
void* Unk141c111a0::FUN_141c111a0()
{
    return unk38;
}
}   // namespace f4m_141c111a0

// @f4 0x141c111b0
namespace f4m_141c111b0 {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void FUN_141c111b0(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace f4m_141c111b0

// @f4 0x141c111d0
namespace f4m_141c111d0 {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void FUN_141c111d0(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace f4m_141c111d0

// @f4 0x141c111f0
namespace f4m_141c111f0 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* FUN_141c111f0(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace f4m_141c111f0

// @f4 0x141c11210
namespace f4m_141c11210 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void FUN_141c11210(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_141c11210

// @f4 0x141c11230
namespace f4m_141c11230 {
void* FUN_141c11230(void* value)
{
    return value;
}
}   // namespace f4m_141c11230

// @f4 0x141c11240
namespace f4m_141c11240 {
// Does nothing (an empty override or callback).
void FUN_141c11240()
{
}
}   // namespace f4m_141c11240

// @f4 0x141c11250
namespace f4m_141c11250 {
extern char DAT_14384a2f8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141c11250() const;
};

const void* BGSProcedureRangeExecState::FUN_141c11250() const
{
    return &DAT_14384a2f8;
}
}   // namespace f4m_141c11250

// @f4 0x141c11260
namespace f4m_141c11260 {
template <class T>
class NiPointer {
public:
    NiPointer& operator=(const NiPointer& ptr) {
        if (m_pObject != ptr.m_pObject) {
            T* pOld = m_pObject;
            T* pNew = ptr.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class NiControllerSequence : public NiRefObject {
};

template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int uiNumElements);
    static void Deallocate(T* pArray);
};

template <class T, class TAlloc>
class NiTSet {
protected:
    void Realloc(unsigned int uiNewSize);
public:
    T* m_pBase;
    unsigned int m_uiAlloced;
    unsigned int m_uiUsed;
};

// src: PC_PDB_2019 0x141c11260
template <>
void NiTSet<NiPointer<NiControllerSequence>, NiTNewInterface<NiPointer<NiControllerSequence> > >::Realloc(unsigned int uiNewSize) {
    if (uiNewSize != m_uiAlloced) {
        NiPointer<NiControllerSequence>* pNewBase;
        if (uiNewSize) {
            pNewBase = NiTNewInterface<NiPointer<NiControllerSequence> >::Allocate(uiNewSize);
            for (unsigned int i = 0; i < m_uiUsed; i++)
                pNewBase[i] = m_pBase[i];
        } else {
            pNewBase = 0;
        }
        NiTNewInterface<NiPointer<NiControllerSequence> >::Deallocate(m_pBase);
        m_pBase = pNewBase;
        m_uiAlloced = uiNewSize;
    }
}
}   // namespace f4m_141c11260

// @f4 0x141c11300
namespace f4m_141c11300 {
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
void FUN_141c11790(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_141c11300(ScatterTable* table)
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
			FUN_141c11790(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141c11300

// @f4 0x141c11430
namespace f4m_141c11430 {
// Reference-counted base object; slot 1 of its vtable is the self-delete entry.
struct UnkRefObject {
    virtual void Unk00();
    virtual void DeleteThis();
    long refCount;      // 0x08

    bool DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        return count == 0;
    }
};

// Pointer array with a 16-bit element count.
struct UnkPointerArray {
    uint64_t unk00;         // 0x00
    UnkRefObject** data;    // 0x08
    uint16_t capacity;      // 0x10
    uint16_t size;          // 0x12
    uint16_t growBy;        // 0x14
};

// FUN_141c11430: releases every element, then marks the array empty.
void FUN_141c11430(UnkPointerArray* self) {
    for (uint16_t i = 0; i < self->size; ++i) {
        UnkRefObject* item = self->data[i];
        if (item) {
            self->data[i] = 0;
            if (item->DecRefCount())
                item->DeleteThis();
        }
    }
    self->size = 0;
    self->growBy = 0;
}
}   // namespace f4m_141c11430

// @f4 0x141c114a0
namespace f4m_141c114a0 {
void FUN_141c115b0(void*, void*);

void* FUN_141c114a0(void* apArg1, void* apArg2)
{
    FUN_141c115b0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_141c114a0

// @f4 0x141c114c0
namespace f4m_141c114c0 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        unsigned int newRefCount = (unsigned int)_InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

    long refCount; // 0x08
};

class NiAVObject : public NiRefObject
{
};

class NiPointer
{
public:
    NiPointer() throw() : object(0) {}

    NiPointer(NiAVObject* p) throw() : object(p)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
    }

    NiPointer(const NiPointer& other) throw()
    {
        object = other.object;
        NiAVObject* p = other.object;
        if (p)
            _InterlockedIncrement(&p->refCount);
        object = p;
    }

    ~NiPointer() throw()
    {
        if (object)
            object->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& other) throw()
    {
        object = other.object;
        if (object)
            _InterlockedIncrement(&object->refCount);
        return *this;
    }

    void Reset() throw()
    {
        NiAVObject* p = object;
        if (p)
        {
            object = 0;
            p->DecRefCount();
        }
    }

    NiAVObject* object;
};

class NiTArrayAV
{
public:
    NiPointer FUN_141c114c0(uint32_t index) throw();

    void* vtable;        // 0x00
    NiPointer* base;     // 0x08
    uint16_t maxSize;    // 0x10
    uint16_t size;       // 0x12
    uint16_t usedSize;   // 0x14
    uint16_t growBy;     // 0x16
};

NiPointer NiTArrayAV::FUN_141c114c0(uint32_t index) throw()
{
    if (index >= size)
        return NiPointer();

    NiPointer element = base[index];
    base[index].Reset();
    if (element.object)
        --usedSize;

    uint32_t last = (uint16_t)(size - 1);
    if (index == last)
        size = (uint16_t)last;

    return element;
}
}   // namespace f4m_141c114c0

// @f4 0x141c115b0
namespace f4m_141c115b0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& hash, uint64_t value, unsigned int seed);
}

class BSFixedString {
public:
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& rhs);
    const char* data;
};

class NiControllerSequence;
struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <> struct BSTScatterTableDefaultHashPolicy<BSFixedString> {
    static size_t Hash(const BSFixedString& key) {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.data), 0);
        return hash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Entry> struct BSTScatterTableHeapAllocator;
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
    typedef HashPolicy Hash;
};

template <class Traits> class BSTScatterTableBase {
    typedef typename Traits::Entry Entry;
public:
    struct Iterator {
        Entry* current;
        Entry* end;

        // Q14: keep the bounded empty-slot test as a single iterator predicate.
        static bool IsEmptySlot(const Entry* slot, const Entry* end) {
            return slot < end && !slot->next;
        }
    };

protected:
    Iterator RemoveAtImpl(const Iterator& aWhere);
    unsigned int pad;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    Entry* sentinel;
    void* allocatorState;
    Entry* entries;
};

typedef BSTScatterTableEntry<BSFixedString, NiControllerSequence*, BSTScatterTableDefaultKVStorage> SequenceEntry;
typedef BSTScatterTableTraits<BSFixedString, NiControllerSequence*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<SequenceEntry>, 8> SequenceTraits;

// src: PC_PDB_2019 0x141c115b0
template <>
BSTScatterTableBase<SequenceTraits>::Iterator BSTScatterTableBase<SequenceTraits>::RemoveAtImpl(const Iterator& aWhere)
{
    Entry* current = aWhere.current;
    if (current) {
        Entry* removed = current->next;
        if (removed) {
            if (removed == sentinel) {
                Entry* bucket = &entries[(capacity - 1) & SequenceTraits::Hash::Hash(current->key)];
                if (bucket != current) {
                    while (bucket->next != current)
                        bucket = bucket->next;
                    bucket->next = sentinel;
                }
                removed = current++;
            } else {
                *current = *removed;
                if (removed < current)
                    ++current;
            }
            removed->next = 0;
            removed->key.~BSFixedString();
            ++freeCount;
        }
        while (Iterator::IsEmptySlot(current, aWhere.end))
            ++current;
    }
    Iterator result = { current, aWhere.end };
    return result;
}
}   // namespace f4m_141c115b0

// @f4 0x141c116b0
namespace f4m_141c116b0 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

void FUN_141b41ed0();

void FUN_141c116b0(Object* apThis, Arg1* apArg1)
{
	FUN_141b41ed0();
	unsigned __int64 v0 = apArg1->u8;
	apThis->u8 = v0;
}
}   // namespace f4m_141c116b0

// @f4 0x141c116e0
namespace f4m_141c116e0 {
struct Arg2;
struct Object;

struct Arg2
{
	unsigned __int64 u0;
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

void FUN_141b41ed0();

void FUN_141c116e0(Object* apThis, void*, Arg2* apArg2)
{
	FUN_141b41ed0();
	unsigned __int64 v0 = apArg2->u0;
	apThis->u8 = v0;
}
}   // namespace f4m_141c116e0

// @f4 0x141c11780
namespace f4m_141c11780 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141c11a00(void*);

void FUN_141c11780(Object* apArg1)
{
    FUN_141c11a00(&apArg1->m8);
}
}   // namespace f4m_141c11780

// @f4 0x141c11790
namespace f4m_141c11790 {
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

extern HashEntry* FUN_141c11100(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_141c11790(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_141c11100(table, entries);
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
}   // namespace f4m_141c11790

// @f4 0x141c118e0
namespace f4m_141c118e0 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long DecRefCount() { long c = _InterlockedDecrement(&m_uiRefCount); if (c == 0) DeleteThis(); return c; }
    volatile long m_uiRefCount;  // 08
};

class NiControllerSequence : public NiRefObject
{
};

template <class T> class NiPointer
{
public:
    T* m_pObject;

    bool operator==(const NiPointer& p) const { return m_pObject == p.m_pObject; }
    bool operator!=(const NiPointer& p) const { return m_pObject != p.m_pObject; }
    NiPointer& operator=(const NiPointer& p)
    {
        T* old = m_pObject;
        T* next = p.m_pObject;
        if (old != next) {
            if (next)
                _InterlockedIncrement(&next->m_uiRefCount);
            m_pObject = next;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

extern "C" {
    extern unsigned int DAT_145c0a7e0;
    extern NiPointer<NiControllerSequence> DAT_145c0a7d8;
    void FUN_142bfe1c0();
    int FUN_142936bcc(void (*)());
}

template <class Element> class NiTNewInterface;
template <class Element, class Allocator> class NiTArray;

template <>
class NiTArray<NiPointer<NiControllerSequence>, NiTNewInterface<NiPointer<NiControllerSequence> > >
{
public:
    virtual ~NiTArray();
    NiPointer<NiControllerSequence>* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    void SetAt(unsigned int uiIndex, const NiPointer<NiControllerSequence>& element);
};

// src: PC_PDB_2019 0x141c118e0
void NiTArray<NiPointer<NiControllerSequence>, NiTNewInterface<NiPointer<NiControllerSequence> > >::SetAt(unsigned int uiIndex, const NiPointer<NiControllerSequence>& element)
{
    if (!(DAT_145c0a7e0 & 1)) {
        DAT_145c0a7e0 |= 1;
        DAT_145c0a7d8.m_pObject = 0;
        FUN_142936bcc(FUN_142bfe1c0);
    }
    if (uiIndex >= m_usSize) {
        m_usSize = (unsigned short)(uiIndex + 1);
        if (element != DAT_145c0a7d8)
            ++m_usESize;
    } else if (element != DAT_145c0a7d8) {
        if (m_pBase[uiIndex] == DAT_145c0a7d8)
            ++m_usESize;
    } else if (m_pBase[uiIndex] != DAT_145c0a7d8) {
        --m_usESize;
    }
    m_pBase[uiIndex] = element;
}
}   // namespace f4m_141c118e0

// @f4 0x141c119b0
namespace f4m_141c119b0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void FUN_141c11b10(Object* object, uint32_t index);
void FUN_141c118e0(Object* object, uint32_t index, void* context);

uint32_t FUN_141c119b0(Object* object, uint32_t index, void* context)
{
    if (index >= object->count)
    {
        FUN_141c11b10(object, object->offset + index);
    }
    FUN_141c118e0(object, index, context);
    return index;
}
}   // namespace f4m_141c119b0

// @f4 0x141c11a00
namespace f4m_141c11a00 {
struct HashMap_141c11a00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141c0fcc0(HashMap_141c11a00* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141c11300(HashMap_141c11a00* map);

void FUN_141c11a00(HashMap_141c11a00* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141c0fcc0(map, map->entries, keyHash, key, value, &result))
        FUN_141c11300(map);
}
}   // namespace f4m_141c11a00

// @f4 0x141c11c70
namespace f4m_141c11c70 {
// Does nothing (an empty override or callback).
void FUN_141c11c70()
{
}
}   // namespace f4m_141c11c70

// @f4 0x141c11c80
namespace f4m_141c11c80 {
struct Value
{
    uint32_t elements[3];
};

void FUN_141c11c80(Value* destination, const Value* source)
{
    *destination = *source;
}
}   // namespace f4m_141c11c80

// @f4 0x141c11ca0
namespace f4m_141c11ca0 {
// src: reasoned - initializes the float to its lowest finite value unless preservation is requested.
void InitializeLowestFloat(float* value, bool preserve)
{
    if (!preserve)
        *value = -FLT_MAX;
}
}   // namespace f4m_141c11ca0

// @f4 0x141c11cb0
namespace f4m_141c11cb0 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void FUN_141c11cb0(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_141c11cb0

// @f4 0x141c11cc0
namespace f4m_141c11cc0 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void FUN_141c11cc0(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_141c11cc0

// @f4 0x141c11cd0
namespace f4m_141c11cd0 {
// Does nothing (an empty override or callback).
void FUN_141c11cd0()
{
}
}   // namespace f4m_141c11cd0

// @f4 0x141c11ce0
namespace f4m_141c11ce0 {
// Does nothing (an empty override or callback).
void FUN_141c11ce0()
{
}
}   // namespace f4m_141c11ce0

// @f4 0x141c11cf0
namespace f4m_141c11cf0 {
// Does nothing (an empty override or callback).
void FUN_141c11cf0()
{
}
}   // namespace f4m_141c11cf0
