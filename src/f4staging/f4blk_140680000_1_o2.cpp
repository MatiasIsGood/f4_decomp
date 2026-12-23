// src/f4staging/f4blk_140680000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <atomic>

// @f4 0x140681070
namespace f4m_140681070 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool FUN_140680ec0(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void FUN_140681bc0(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    FUN_141b10830(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void FUN_140681070(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!FUN_140680ec0(table, table->entries, hash, key, arg1, arg2)) {
        FUN_140681bc0(table);
    }
}
}   // namespace f4m_140681070

// @f4 0x1406811a0
namespace f4m_1406811a0 {
struct FixedString;

void FUN_141b41d70(FixedString* string, const char* text);

// Interned engine string (BSFixedString).
struct FixedString
{
    const char* data;

    FixedString(const char* text) { FUN_141b41d70(this, text); }
};

// Reference-counted object (NiRefObject layout).
struct RefObject
{
    virtual ~RefObject();

    long refCount;  // 0x08
};

// Counted pointer: copying takes a reference.
struct RefPointer
{
    RefObject* object;

    RefPointer(const RefPointer& other) : object(other.object) { Attach(other.object); }

    // Takes a reference on the new object and points at it.
    void Attach(RefObject* newObject)
    {
        if (newObject)
            _InterlockedIncrement(&newObject->refCount);
        object = newObject;
    }
};

// A name paired with a counted object.
struct NamedReference
{
    FixedString name;
    RefPointer object;  // 0x08

    NamedReference(const char* text, const RefPointer& source) : name(text), object(source) {}

    NamedReference* FUN_1406811a0(const char* text, const RefPointer& source);
};

// Constructor: interns the name and takes a reference on the object.
NamedReference* NamedReference::FUN_1406811a0(const char* text, const RefPointer& source)
{
    this->NamedReference::NamedReference(text, source);
    return this;
}
}   // namespace f4m_1406811a0

// @f4 0x1406811e0
namespace f4m_1406811e0 {
void FUN_141b41d70(uint64_t, uint64_t);

int64_t FUN_1406811e0(int64_t argument1,uint64_t argument2,uint64_t argument3,int64_t *argument4)

{
  int64_t value1;
  
  FUN_141b41d70((uint64_t)(argument1),(uint64_t)(argument3));
  *(int64_t *)(argument1 + 8) = *argument4;
  value1 = *argument4;
  if (value1 != 0) {
        _InterlockedIncrement((long *)((int *)(value1 + 8)));
  }
  *(int64_t *)(argument1 + 8) = value1;
  *(uint64_t *)(argument1 + 0x10) = argument2;
  return argument1;
}
}   // namespace f4m_1406811e0

// @f4 0x140681300
namespace f4m_140681300 {
struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8;
    void* m10;
};

struct Object
{
    uint8_t pad0[0x4];
    int m4;
    uint8_t pad8[0x4];
    int mc;
    uint8_t pad10[0x10];
    void* m20;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140681ba0(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*);

void FUN_140681300(Object* apArg1)
{
    Object2* pTable = (Object2*)apArg1->m20;
    void* zero = nullptr;
    if (pTable != nullptr)
    {
        uint32_t count = (uint32_t)apArg1->m4;
        if (count != 0)
        {
            do
            {
                --count;
                if (pTable->m10 != zero)
                {
                    FUN_140681ba0(pTable, (uint8_t*)pTable + 8);
                    Object3* value = pTable->m8;
                    pTable->m10 = zero;
                    if (value != nullptr)
                    {
                        long refCount = _InterlockedDecrement((long*)&value->m8);
                        if (refCount == 0)
                        {
                            value->vf1();
                        }
                    }
                    FUN_141b41e60(pTable);
                }
                pTable = (Object2*)((uint8_t*)pTable + 0x18);
            } while (count != 0);
        }
        Object2* block = (Object2*)apArg1->m20;
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, block, 0);
        *(void**)((uint8_t*)apArg1 + 4) = zero;
        apArg1->m20 = zero;
        apArg1->mc = 0;
        return;
    }
    *(void**)((uint8_t*)apArg1 + 4) = zero;
    apArg1->mc = 0;
}
}   // namespace f4m_140681300

// @f4 0x1406813d0
namespace f4m_1406813d0 {
struct RefCounted
{
    virtual ~RefCounted();
    virtual void DeleteThis();
    volatile long referenceCount;
};

struct Object
{
    void* dispatch;
    RefCounted* retained;
};

void FUN_141b41e60(Object* object);

void FUN_1406813d0(Object* object)
{
    RefCounted* retained = object->retained;
    if (retained && !_InterlockedDecrement(&retained->referenceCount))
        retained->DeleteThis();
    FUN_141b41e60(object);
}
}   // namespace f4m_1406813d0

// @f4 0x140681400
namespace f4m_140681400 {
uint64_t FUN_141b41e60(uint64_t);
class DispatchInterface140681400_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_140681400(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = 0;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value2 == 0) {
        return FUN_141b41e60(arg1);
    }
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        return FUN_141b41e60(arg1);
    }
    reinterpret_cast<DispatchInterface140681400_23*>(value2)->Invoke();
    return FUN_141b41e60(arg1);
}
}   // namespace f4m_140681400

// @f4 0x140681480
namespace f4m_140681480 {
// The live-object counter every reference-counted engine object updates.
// src: reasoned name (incremented by the constructors, dropped by this
// destructor and by the other NiRefObject-derived destructors)
extern long DAT_145c08e70;

// The engine's base class for reference-counted objects: the vtable at 0, the
// count at 8, and a virtual delete that frees the object.  src: RTTI
// (??_7NiRefObject@@6B@, slots: deleting destructor, DeleteThis)
struct NiRefObject {
    long refCount;  // 0x08

    virtual ~NiRefObject() throw()
    {
        _InterlockedDecrement(&DAT_145c08e70);
    }
    virtual void DeleteThis();
};

// A pointer that drops its reference when it goes away.  src: Fallout 3 /
// New Vegas twin (Gamebryo NiPointer)
struct NiPointer {
    NiRefObject* object;  // 0x00

    ~NiPointer() throw()
    {
        NiRefObject* old = object;
        if (old != 0 && _InterlockedDecrement(&old->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(old);
            reinterpret_cast<void(__fastcall*)(NiRefObject*)>(vtbl[1])(old);
        }
    }
};

namespace BSFaceGenModelMap {

// One map entry of the face-gen model map.  src: RTTI
// (??_7Entry@BSFaceGenModelMap@@6B@)
struct Entry : NiRefObject {
    NiPointer model;  // 0x10
};

// The entry's destructor is implicitly declared; this reference keeps the
// unit's out-of-line copy of it (a stack object makes the compiler emit the
// constructor and the destructor rather than delete them with the code).
inline void TouchEntry()
{
    Entry entry;
    (void)entry;
}

}  // namespace BSFaceGenModelMap

void (*g_touchEntry)() = &BSFaceGenModelMap::TouchEntry;
}   // namespace f4m_140681480

// @f4 0x1406814d0
namespace f4m_1406814d0 {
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
struct CopiedBase814d0
{
	void* unk00;  // 00

	void FUN_141b41ed0(const CopiedBase814d0& a_source);
};

// A record over that base: a reference-counted pointer at +8 and a pointer-sized value at +0x10. FUN_1406814d0 is its
// copy assignment: the base part, the pointer as a counted assignment written out, then the value; returns *this.
struct PointerRecord814d0 : CopiedBase814d0
{
	NiPointer<NiRefObject> m_object;  // 08
	void*                  m_value;   // 10

	PointerRecord814d0& FUN_1406814d0(const PointerRecord814d0& a_source);
};

PointerRecord814d0& PointerRecord814d0::FUN_1406814d0(const PointerRecord814d0& a_source)
{
	CopiedBase814d0::FUN_141b41ed0(a_source);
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
}   // namespace f4m_1406814d0

// @f4 0x140681530
namespace f4m_140681530 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_140681530(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_140681530

// @f4 0x140681570
namespace f4m_140681570 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_140681570(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_140681570

// @f4 0x140681610
namespace f4m_140681610 {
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

void* FUN_140681610(Object* apArg1, int apArg2)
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
}   // namespace f4m_140681610

// @f4 0x140681690
namespace f4m_140681690 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140681690(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value->vf1(apArg2);
        }
    }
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
}   // namespace f4m_140681690

// @f4 0x140681720
namespace f4m_140681720 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140681720(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140681720

// @f4 0x1406817f0
namespace f4m_1406817f0 {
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

void FUN_1406817f0(Obj_1406817f0* self, void* a1, void* a2, Ref_1406817f0** a3) {
    if (!self) {
        return;
    }
    FUN_141b41d70(self, a2);
    SetRef_1406817f0(&self->ref, a3);
    self->unk10 = a1;
}
}   // namespace f4m_1406817f0

// @f4 0x140681850
namespace f4m_140681850 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140681850(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140681850

// @f4 0x140681890
namespace f4m_140681890 {
extern "C" void FUN_141b41e60(void* self);

struct FUN_140681400_Struct
{
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
};

extern "C" void FUN_140681890(FUN_140681400_Struct* self)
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
}   // namespace f4m_140681890

// @f4 0x140681930
namespace f4m_140681930 {
struct FaceGenKey;
struct FaceGenResource;

struct FaceGenCacheEntry
{
    const FaceGenKey* key;
    FaceGenResource* resource;
    FaceGenCacheEntry* next;
};

struct FaceGenCacheTable
{
    uint32_t minimumCapacity;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    FaceGenCacheEntry* endOfChain;
    void* allocator;
    FaceGenCacheEntry* entries;
};

struct FaceGenCache
{
    const void* vtable;
    FaceGenCacheTable table;
};

void FUN_141b10830(uint32_t* hash, const FaceGenKey* key, uint32_t seed);
bool FUN_140680d40(FaceGenCacheTable* table, FaceGenCacheEntry* entries, uint32_t hash,
                   const FaceGenKey* const& key, FaceGenResource** resource);

inline uint32_t HashFaceGenKey(const FaceGenKey* key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

bool FUN_140681930(FaceGenCache* cache, const FaceGenKey* const& key, FaceGenResource** resource)
{
    FaceGenCacheTable& table = cache->table;
    const uint32_t hash = HashFaceGenKey(key);
    return FUN_140680d40(&table, table.entries, hash, key, resource);
}
}   // namespace f4m_140681930

// @f4 0x140681990
namespace f4m_140681990 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* FUN_140681990(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140681990

// @f4 0x1406819f0
namespace f4m_1406819f0 {
// FUN_1406819f0: hash a 64-bit key, then look its owner up in a table.
// Callees: FUN_141b10830 (hash), FUN_140680d40 (table lookup).
struct TargetObj {
    char pad[0x20];
    void* table;
};

extern "C" {
uint32_t FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
bool FUN_140680d40(TargetObj* obj, void* table, uint32_t hash, void* key, void** value);
}

void FUN_1406819f0(TargetObj* self, void* key, void** value) {
    uint32_t hash;
    FUN_141b10830(&hash, *(uint64_t*)key, 0);
    FUN_140680d40(self, self->table, hash, key, value);
}
}   // namespace f4m_1406819f0

// @f4 0x140681a50
namespace f4m_140681a50 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_140681a50(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140681a50

// @f4 0x140681ba0
namespace f4m_140681ba0 {
// Does nothing (an empty override or callback).
void FUN_140681ba0()
{
}
}   // namespace f4m_140681ba0

// @f4 0x140681bb0
namespace f4m_140681bb0 {
extern void* DAT_1437340b0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437340b0.
void* FUN_140681bb0()
{
    return &DAT_1437340b0;
}
}   // namespace f4m_140681bb0

// @f4 0x140681bc0
namespace f4m_140681bc0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_140681f80(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140681bc0();
};

void BSTScatterTable::FUN_140681bc0() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_140681f80(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140681bc0

// @f4 0x140681cf0
namespace f4m_140681cf0 {
struct UnkTable_140681cf0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_140681cf0
{
    uint64_t unk00;
    UnkTable_140681cf0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_140680c10(UnkTable_140681cf0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_140681cf0(UnkOwner_140681cf0* owner, uint64_t* key)
{
    UnkTable_140681cf0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_140680c10(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_140681cf0

// @f4 0x140681d40
namespace f4m_140681d40 {
uintptr_t FUN_140680c10(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_140681d40(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_140680c10(self, a, b, c, scratch);
}
}   // namespace f4m_140681d40

// @f4 0x140681d60
namespace f4m_140681d60 {
void FUN_140681d80(void*, void*);

void* FUN_140681d60(void* apArg1, void* apArg2)
{
    FUN_140681d80(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_140681d60

// @f4 0x140681d80
namespace f4m_140681d80 {
// Reference-counted object: vtable, then the count; slot 1 deletes it.
struct RefCountedObject {
    virtual ~RefCountedObject();
    virtual void DeleteThis();
    long refCount;
};

struct StringKey {
    const char* data;
};

// One slot of the scatter table: key, value, chain link (null = slot free).
struct ScatterEntry {
    StringKey key;
    RefCountedObject* value;
    ScatterEntry* next;
};

struct ScatterTable {
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    ScatterEntry* sentinel;
    void* allocator;
    ScatterEntry* entries;
};

struct ScatterIterator {
    ScatterEntry* current;
    ScatterEntry* end;
};

// First used slot at or after entry, or the iterator's end when there is none.
inline ScatterEntry* ScatterTable_SkipFree(ScatterEntry* entry, ScatterIterator* where)
{
    while (entry < where->end && entry->next == 0 && (++entry, entry >= (ScatterEntry*)0)) {
    }
    return entry;
}

void FUN_141b10830(unsigned int* hash, const char* data, unsigned int seed);
void FUN_1406814d0(ScatterEntry* dest, ScatterEntry* source);
void FUN_141b41e60(StringKey* key);

// Removes the entry an iterator points at and returns an iterator to the next used slot.
// src: reasoned name (scatter-table erase by iterator: unlinks the entry, releases its value and key)
ScatterIterator* ScatterTable_Erase(ScatterTable* table, ScatterIterator* result, ScatterIterator* where)
{
    ScatterEntry* entry = where->current;
    if (entry) {
        ScatterEntry* next = entry->next;
        if (next) {
            if (next == table->sentinel) {
                unsigned int hash;
                FUN_141b10830(&hash, entry->key.data, 0);
                ScatterEntry* bucket = &table->entries[hash & (table->capacity - 1)];
                if (bucket != entry) {
                    while (bucket->next != entry) {
                        bucket = bucket->next;
                    }
                    bucket->next = table->sentinel;
                }
                next = entry;
                ++entry;
            } else {
                FUN_1406814d0(entry, next);
                if (next < entry) {
                    ++entry;
                }
            }
            RefCountedObject* value = next->value;
            next->next = 0;
            if (value && _InterlockedDecrement(&value->refCount) == 0) {
                value->DeleteThis();
            }
            FUN_141b41e60(&next->key);
            ++table->freeCount;
        }
        entry = ScatterTable_SkipFree(entry, where);
    }
    result->end = where->end;
    result->current = entry;
    return result;
}
}   // namespace f4m_140681d80

// @f4 0x140681e80
namespace f4m_140681e80 {
struct HashMap_140681e80
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_140680c10(HashMap_140681e80* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_140681e80(HashMap_140681e80* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_140680c10(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_140681e80

// @f4 0x140681ed0
namespace f4m_140681ed0 {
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
struct CopiedBase81ed0
{
	void* unk00;  // 00

	void FUN_141b41ed0(const CopiedBase81ed0& a_source);
};

// A record over that base with a reference-counted pointer at +8. FUN_140681ed0 copies the base part, then the pointer
// as a counted assignment written out.
struct PointerRecord81ed0 : CopiedBase81ed0
{
	NiPointer<NiRefObject> m_object;  // 08

	void FUN_140681ed0(const PointerRecord81ed0& a_source);
};

void PointerRecord81ed0::FUN_140681ed0(const PointerRecord81ed0& a_source)
{
	CopiedBase81ed0::FUN_141b41ed0(a_source);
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
}
}   // namespace f4m_140681ed0

// @f4 0x140681f20
namespace f4m_140681f20 {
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
struct CopiedBase81f20
{
	void* unk00;  // 00

	void FUN_141b41ed0(const CopiedBase81f20& a_source);
};

// A record over that base with a reference-counted pointer at +8. FUN_140681f20 copies the base part from one source
// and takes the pointer from another (a counted assignment written out).
struct PointerRecord81f20 : CopiedBase81f20
{
	NiPointer<NiRefObject> m_object;  // 08

	void FUN_140681f20(const CopiedBase81f20& a_base, const NiPointer<NiRefObject>& a_object);
};

void PointerRecord81f20::FUN_140681f20(const CopiedBase81f20& a_base, const NiPointer<NiRefObject>& a_object)
{
	CopiedBase81f20::FUN_141b41ed0(a_base);
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = a_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace f4m_140681f20

// @f4 0x140681f80
namespace f4m_140681f80 {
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

extern HashEntry* FUN_140681a50(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_140681f80(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140681a50(table, entries);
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
}   // namespace f4m_140681f80
