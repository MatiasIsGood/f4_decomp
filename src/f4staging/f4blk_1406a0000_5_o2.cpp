// src/f4staging/f4blk_1406a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <new>
#include "TESForm.h"

// @f4 0x1406a5010
namespace f4m_1406a5010 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406a5010(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1406a5010

// @f4 0x1406a5110
namespace f4m_1406a5110 {
// Each element is tested against two values carried by the caller's context.
int FUN_1406a5190(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_1406a5110(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_1406a5190(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1406a5110

// @f4 0x1406a5190
namespace f4m_1406a5190 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_1406a5190(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_1406a5190(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_1406a5190

// @f4 0x1406a5260
namespace f4m_1406a5260 {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct RefPtr_1406a5260
{
    NiRefObject* object;

    RefPtr_1406a5260& operator=(NiRefObject* rhs)
    {
        NiRefObject* old = object;
        if (old != rhs)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->refCount);
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

struct HashEntry
{
    unsigned __int64 key;
    NiRefObject* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned __int64 free;
    HashEntry* eol;

    bool Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr_1406a5260& out);
};

bool HashTable::Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr_1406a5260& out)
{
    HashEntry* found = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (capacity - 1)];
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
            } while (entry && entry != eol);
        }
    }
    bool result = found != 0;
    if (result)
        out = found->value;
    return result;
}
}   // namespace f4m_1406a5260

// @f4 0x1406a5300
namespace f4m_1406a5300 {
struct SaveReadBuffer;
void FUN_141b47f50(SaveReadBuffer* buffer);
void FUN_141b47fb0(SaveReadBuffer* buffer);

struct SaveReadBuffer
{
    uint8_t* data;
    uint32_t size;
    uint8_t* cursor;
    uint16_t version;

    void Allocate(uint32_t length)
    {
        size = length;
        FUN_141b47f50(this);
    }
};

struct SaveRecord
{
    bool FUN_1406a5300(void* destination);

    uint16_t Version() const
    {
        const size_t versionOffset = 0x2b0;
        return *reinterpret_cast<const uint16_t*>(reinterpret_cast<const uint8_t*>(this) + versionOffset);
    }

    uint32_t DataSize() const
    {
        const size_t sizeOffset = 0x2b8;
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + sizeOffset);
    }
};

bool FUN_1401317f0(SaveRecord* record, uint8_t* data, uint32_t size);
void FUN_1406a3750(void* destination, SaveReadBuffer* buffer);

bool SaveRecord::FUN_1406a5300(void* destination)
{
    SaveReadBuffer buffer;
    buffer.Allocate(DataSize());
    buffer.cursor = buffer.data;
    buffer.version = Version();
    const bool read = FUN_1401317f0(this, buffer.data, buffer.size);
    if (read)
    {
        FUN_1406a3750(destination, &buffer);
    }
    FUN_141b47fb0(&buffer);
    return read;
}
}   // namespace f4m_1406a5300

// @f4 0x1406a5390
namespace f4m_1406a5390 {
uint64_t FUN_140153690(uint64_t, uint32_t);
uint64_t FUN_1401549f0(uint64_t, uint64_t);
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_143713830[];
extern unsigned char DAT_1436cb140[];

bool FUN_1406a5390(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    bool result;
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg1);
    *reinterpret_cast<uint32_t*>(arg2) = value101;
    if (!(value101 == 0)) {
        if (!(arg3 == 0)) {
            const uint64_t callResult351 = FUN_140153690(arg3, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            FUN_1401549f0(arg2, callResult351);
            const uint32_t value511 = *reinterpret_cast<const uint32_t*>(arg2);
            const uint64_t callResult531 = FUN_140152c90(value511);
            const uint64_t callResult851 = FUN_142936c62(callResult531, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_143713830), 0);
            *reinterpret_cast<uint64_t*>(arg1) = callResult851;
            result = callResult851 != 0;
        } else {
            result = static_cast<bool>(1);
        }
    } else {
        result = static_cast<bool>(1);
    }
    return result;
}
}   // namespace f4m_1406a5390

// @f4 0x1406a54f0
namespace f4m_1406a54f0 {
struct FixedStr_1406a54f0;
extern "C" void FUN_141b41d70(FixedStr_1406a54f0* dst, const FixedStr_1406a54f0* src);

struct FixedStr_1406a54f0 {
    void* pData;
    __forceinline FixedStr_1406a54f0(const FixedStr_1406a54f0& o) { FUN_141b41d70(this, &o); }
};

struct NiObj_1406a54f0 {
    virtual ~NiObj_1406a54f0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_1406a54f0 {
    NiObj_1406a54f0* ptr;

    __forceinline NiPtr_1406a54f0& operator=(const NiPtr_1406a54f0& other) {
        NiObj_1406a54f0* old = ptr;
        NiObj_1406a54f0* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    __forceinline NiPtr_1406a54f0(const NiPtr_1406a54f0& other) : ptr(other.ptr) {
        NiObj_1406a54f0* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_1406a54f0;
extern "C" void FUN_1406a5f70(ScatterEntry_1406a54f0* dst, ScatterEntry_1406a54f0* next, const FixedStr_1406a54f0* key, const NiPtr_1406a54f0* value);

struct ScatterEntry_1406a54f0 {
    FixedStr_1406a54f0 key;
    NiPtr_1406a54f0 value;
    ScatterEntry_1406a54f0* next;

    __forceinline ScatterEntry_1406a54f0(ScatterEntry_1406a54f0* nextEntry, const FixedStr_1406a54f0& newKey, const NiPtr_1406a54f0& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1406a54f0;
extern ScatterEntry_1406a54f0* FUN_1406a62b0(ScatterTable_1406a54f0* table, ScatterEntry_1406a54f0* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_1406a54f0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1406a54f0* sentinel;
    bool SetAt(ScatterEntry_1406a54f0* entries, uint32_t hash, const FixedStr_1406a54f0* key, const NiPtr_1406a54f0* value);
};

// src: PC_PDB_2019 0x1406a54f0
bool ScatterTable_1406a54f0::SetAt(ScatterEntry_1406a54f0* entries, uint32_t hash, const FixedStr_1406a54f0* key, const NiPtr_1406a54f0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1406a54f0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1406a54f0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1406a54f0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1406a54f0* freeEntry = FUN_1406a62b0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1406a54f0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1406a5f70(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1406a54f0), entry, sizeof(ScatterEntry_1406a54f0));
                        home->next = freeEntry;
                        FUN_1406a5f70(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1406a54f0

// @f4 0x1406a56a0
namespace f4m_1406a56a0 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool FUN_1406a54f0(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void FUN_1406a65f0(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    FUN_141b10830(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void FUN_1406a56a0(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!FUN_1406a54f0(table, table->entries, hash, key, arg1, arg2)) {
        FUN_1406a65f0(table);
    }
}
}   // namespace f4m_1406a56a0

// @f4 0x1406a57d0
namespace f4m_1406a57d0 {
extern "C" void FUN_141b41d70(void* self);

struct Cls_1406a57d0 {
    void* unk00;
    void* unk08;
};

struct RefCounted_1406a57d0 {
    uint64_t unk00;
    volatile long refCount;
};

extern "C" Cls_1406a57d0* FUN_1406a57d0(Cls_1406a57d0* self, void* a2, RefCounted_1406a57d0** src)
{
    FUN_141b41d70(self);
    RefCounted_1406a57d0* p = *src;
    self->unk08 = p;
    p = *src;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    self->unk08 = p;
    return self;
}
}   // namespace f4m_1406a57d0

// @f4 0x1406a5810
namespace f4m_1406a5810 {
// A pooled, case-insensitive game string.  src: modding community
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

struct SharedObject {
    uint64_t unk00;
    volatile long refCount;
};

struct SharedPtr {
    SharedPtr(const SharedPtr& other) : object(other.object) {
        SharedObject* held = other.object;
        if (held) {
            _InterlockedIncrement(&held->refCount);
        }
        object = held;
    }

    SharedObject* object;
};

struct NamedLink {
    NamedLink(void* newOwner, const BSFixedString& newName, const SharedPtr& newTarget)
        : name(newName), target(newTarget), owner(newOwner) {}

    BSFixedString name;
    SharedPtr target;
    void* owner;
};

// Makes a link.
NamedLink FUN_1406a5810(void* owner, const BSFixedString& name, const SharedPtr& target) {
    return NamedLink(owner, name, target);
}
}   // namespace f4m_1406a5810

// @f4 0x1406a59c0
namespace f4m_1406a59c0 {
extern "C" long _InterlockedDecrement(long* value);

struct BSFixedString
{
    ~BSFixedString();
};

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Object
{
    BSFixedString text;
    RefCounted* refCounted;
};

void FUN_1406a59c0(Object* object)
{
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->refCount) == 0)
        refCounted->unknown008();
    object->text.~BSFixedString();
}
}   // namespace f4m_1406a59c0

// @f4 0x1406a59f0
namespace f4m_1406a59f0 {
extern "C" void FUN_141b41e60(void* self);

struct FUN_140681400_Struct
{
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
};

extern "C" void FUN_1406a59f0(FUN_140681400_Struct* self)
{
    self->unk10 = 0;
    void* p = self->unk08;
    if (p != nullptr) {
        long* refcount = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(p) + 8);
        if (_InterlockedDecrement(refcount) == 0) {
            void** vtable = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vtable[1])(p);
        }
    }
    FUN_141b41e60(self);
}
}   // namespace f4m_1406a59f0

// @f4 0x1406a5a50
namespace f4m_1406a5a50 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void* DAT_142c4cc38;
extern "C" volatile long DAT_145c08e70;

extern "C" void FUN_1406a5a50(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_141b41e60(p + 0x10);
    *reinterpret_cast<void**>(p) = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
}
}   // namespace f4m_1406a5a50

// @f4 0x1406a5aa0
namespace f4m_1406a5aa0 {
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
// The base part (one pointer-sized field); FUN_141b41ed0 copies it from another.
struct CopiedBasea5aa0
{
	void* unk00;  // 00

	void FUN_141b41ed0(const CopiedBasea5aa0& a_source);
};

// A record over that base: a reference-counted pointer at +8 and a pointer-sized value at +0x10. FUN_1406a5aa0 is its
// copy assignment: the base part, the pointer as a counted assignment written out, then the value; returns *this.
struct PointerRecorda5aa0 : CopiedBasea5aa0
{
	NiPointer<NiRefObject> m_object;  // 08
	void*                  m_value;   // 10

	PointerRecorda5aa0& FUN_1406a5aa0(const PointerRecorda5aa0& a_source);
};

PointerRecorda5aa0& PointerRecorda5aa0::FUN_1406a5aa0(const PointerRecorda5aa0& a_source)
{
	CopiedBasea5aa0::FUN_141b41ed0(a_source);
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = a_source.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = a_source.m_value;
	return *this;
}
}   // namespace f4m_1406a5aa0

// @f4 0x1406a5b00
namespace f4m_1406a5b00 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_1406a5b00(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1406a5b00

// @f4 0x1406a5b40
namespace f4m_1406a5b40 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1406a5b40(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1406a5b40

// @f4 0x1406a5c10
namespace f4m_1406a5c10 {
// src: RTTI
class BGSEquipSlot : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSEquipSlot.
BGSEquipSlot* FUN_1406a5c10(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSEquipSlot*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1406a5c10

// @f4 0x1406a5c40
namespace f4m_1406a5c40 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);

void* FUN_1406a5c40(Object* apArg1, int apArg2)
{
    apArg1->m10 = 0;
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value->vf1(apArg2);
        }
    }
    FUN_141b41e60(apArg1);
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
}   // namespace f4m_1406a5c40

// @f4 0x1406a5cc0
namespace f4m_1406a5cc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};


extern int DAT_1438cce00;
extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*, int);

void* FUN_1406a5cc0(Object* apArg1, int apArg2)
{
    FUN_141b41e60(&apArg1->m10, apArg2);
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&DAT_145c08e70);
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
}   // namespace f4m_1406a5cc0

// @f4 0x1406a5d30
namespace f4m_1406a5d30 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};


extern int DAT_1438cce00;
extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142cedff8[];
extern unsigned char DAT_1438cc980[];
void* FUN_1406a3e60(Object*, int);
void* FUN_1406a58f0(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1406a5d30(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cedff8;
    FUN_1406a3e60(apArg1, apArg2);
    FUN_1406a58f0(&apArg1->m18);
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&DAT_145c08e70);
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
}   // namespace f4m_1406a5d30

// @f4 0x1406a5db0
namespace f4m_1406a5db0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1406a5db0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1406a5db0

// @f4 0x1406a5f70
namespace f4m_1406a5f70 {
extern "C" void FUN_141b41d70(void* dst, void* src);

struct Ref_1406817f0 {
    uint64_t unk00;
    volatile long refcount;
};

struct Obj_1406817f0 {
    uint64_t unk00;
    Ref_1406817f0* ref;
    void* unk10;
};

static __forceinline void SetRef_1406817f0(Ref_1406817f0** dst, Ref_1406817f0** src) {
    Ref_1406817f0* r = *src;
    *dst = r;
    r = *src;
    if (r) {
        _InterlockedIncrement(&r->refcount);
    }
    *dst = r;
}

void target_1406817f0(Obj_1406817f0* self, void* a1, void* a2, Ref_1406817f0** a3) {
    if (!self) {
        return;
    }
    FUN_141b41d70(self, a2);
    SetRef_1406817f0(&self->ref, a3);
    self->unk10 = a1;
}
}   // namespace f4m_1406a5f70

// @f4 0x1406a5fd0
namespace f4m_1406a5fd0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1406a5fd0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1406a5fd0
