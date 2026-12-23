// src/f4staging/f4blk_141440000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x1414440f0
namespace f4m_1414440f0 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1414440f0(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 106, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1414440f0

// @f4 0x141444170
namespace f4m_141444170 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_141444170(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 104, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_141444170

// @f4 0x1414441f0
namespace f4m_1414441f0 {
union ScriptType
{
    uint32_t kind;
    uint64_t encoded;
};

struct TypeInfo
{
    virtual ~TypeInfo();
    long references;
};

struct TypeRegistry;
struct TypeRegistryDispatch
{
    void* reserved[9];
    bool (*findType)(TypeRegistry* registry, uint32_t formType, TypeInfo** result);
};

struct TypeRegistry
{
    TypeRegistryDispatch* dispatch;
};

ScriptType* FUN_1426fcb40(ScriptType* result, TypeInfo* const* info, bool isArray);

ScriptType* FUN_1414441f0(ScriptType* result, TypeRegistry* registry)
{
    TypeInfo* info = 0;
    ScriptType resolvedType;
    ScriptType fallbackType;
    const ScriptType* selection;
    if (registry->dispatch->findType(registry, 0x6c, &info))
    {
        selection = FUN_1426fcb40(&resolvedType, &info, false);
    }
    else
    {
        fallbackType.encoded = 0;
        selection = &fallbackType;
        fallbackType.kind = 1;
    }
    *result = *selection;

    TypeInfo* retainedInfo = info;
    if (retainedInfo && !_InterlockedDecrement(&retainedInfo->references))
        delete retainedInfo;
    return result;
}
}   // namespace f4m_1414441f0

// @f4 0x141444270
namespace f4m_141444270 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_141444270(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 126, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_141444270

// @f4 0x1414442f0
namespace f4m_1414442f0 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1414442f0(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 135, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1414442f0

// @f4 0x141444370
namespace f4m_141444370 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_141444370(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 144, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_141444370

// @f4 0x1414443f0
namespace f4m_1414443f0 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1414443f0(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 47, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1414443f0

// @f4 0x141444470
namespace f4m_141444470 {
class Counted_141444470
{
public:
    virtual ~Counted_141444470();

    volatile long refCount;     // 0x08
};

struct Value_141444470
{
    union
    {
        uint64_t raw;
        uint32_t type;
    };

    explicit Value_141444470(uint32_t valueType) : raw(0) { type = valueType; }
    Value_141444470(const Value_141444470& other) : raw(other.raw) {}
};

class Source_141444470
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual bool GetObject(uint32_t id, Counted_141444470** object);   // 0x48
};

Value_141444470 FUN_1426fcb40(Counted_141444470** object, uint32_t flags);

// Fetches object 0x3F from the source as a value (type 1 when it has none).
Value_141444470 FUN_141444470(Source_141444470* source)
{
    Counted_141444470* object = 0;
    Value_141444470 result = source->GetObject(0x3f, &object) ? FUN_1426fcb40(&object, 0) : Value_141444470(1);
    Counted_141444470* held = object;
    if (held && _InterlockedDecrement(&held->refCount) == 0)
        delete held;
    return result;
}
}   // namespace f4m_141444470

// @f4 0x1414444f0
namespace f4m_1414444f0 {
// Counted object; the last release deletes it.
class CountedObject
{
public:
    virtual ~CountedObject();

    long refCount;  // 0x08
};

// Status value returned by the lookup.
struct LookupStatus
{
    uint64_t value;

    explicit LookupStatus(uint32_t code) : value(0) { *reinterpret_cast<uint32_t*>(&value) = code; }
};

// Source of typed extra data (slot 9 finds the entry of one type and adds a reference to it).
class ExtraDataSource
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool Find(uint32_t type, CountedObject** entry);
};

LookupStatus FUN_1426fcb40(CountedObject** entry, uint32_t flags);

// Looks up the type 0x4e entry and returns its status, or status 1 when there is none.
LookupStatus FUN_1414444f0(ExtraDataSource* source)
{
    CountedObject* entry = 0;
    LookupStatus status = source->Find(0x4e, &entry) ? FUN_1426fcb40(&entry, 0) : LookupStatus(1);
    CountedObject* object = entry;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;
    return status;
}
}   // namespace f4m_1414444f0

// @f4 0x141444570
namespace f4m_141444570 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_141444570(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 74, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_141444570

// @f4 0x1414445f0
namespace f4m_1414445f0 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1414445f0(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 106, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1414445f0

// @f4 0x141444670
namespace f4m_141444670 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_141444670(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 5, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_141444670

// @f4 0x1414446f0
namespace f4m_1414446f0 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1414446f0(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 126, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1414446f0

// @f4 0x141444770
namespace f4m_141444770 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_141444770(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 101, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_141444770

// @f4 0x1414447f0
namespace f4m_1414447f0 {
struct RefCountedEntry {
	virtual void DeleteThis(uint32_t flags);
	long refCount;
};

struct EntrySource {
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual bool GetEntry(uint32_t id, RefCountedEntry** out);
};

struct EntryResult {
	union {
		uint64_t raw;
		uint32_t code;
	};
	EntryResult(uint32_t c)
	{
		raw = 0;
		code = c;
	}
};

extern EntryResult FUN_1426fcb40(RefCountedEntry** entry, uint32_t flags);

EntryResult FUN_1414447f0(EntrySource* source)
{
	RefCountedEntry* entry = 0;
	EntryResult result = source->GetEntry(0x2f, &entry) ? FUN_1426fcb40(&entry, 0) : EntryResult(1);
	RefCountedEntry* held = entry;
	if (held && _InterlockedDecrement(&held->refCount) == 0)
		held->DeleteThis(1);
	return result;
}
}   // namespace f4m_1414447f0

// @f4 0x141444870
namespace f4m_141444870 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_141444870(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 63, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_141444870

// @f4 0x1414448f0
namespace f4m_1414448f0 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1414448f0(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 74, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1414448f0

// @f4 0x1414449c0
namespace f4m_1414449c0 {
void FUN_141443f70(void* apThis);

void* FUN_1414449c0(void* apThis)
{
	FUN_141443f70(apThis);
	return apThis;
}
}   // namespace f4m_1414449c0

// @f4 0x1414449e0
namespace f4m_1414449e0 {
void FUN_141444030(void* apThis);

void* FUN_1414449e0(void* apThis)
{
	FUN_141444030(apThis);
	return apThis;
}
}   // namespace f4m_1414449e0

// @f4 0x141444a00
namespace f4m_141444a00 {
void FUN_1426f0fb0(void* a, void* b);

struct Entry
{
    uint64_t unk00;   
    uint64_t unk08;   
};

Entry* FUN_141444a00(void* self, Entry* entry)
{
    entry->unk00 = 0;
    *(uint32_t*)&entry->unk00 = 0;
    entry->unk08 = 0;
    FUN_1426f0fb0(entry, self);
    return entry;
}
}   // namespace f4m_141444a00

// @f4 0x141444a30
namespace f4m_141444a30 {
// src: modding community (BSScript::Variable: a 64-bit type word, then the value)
struct Variable_141444a30 {
    union {
        unsigned long long type;
        unsigned int typeLow;
    };
    void* value;  // 08
};

void FUN_1426f0fb0(void* target, const void* source);

// src: reasoned; builds an empty variable in *result, assigns the source into it and returns result. Name unknown.
Variable_141444a30* FUN_141444a30(const void* source, Variable_141444a30* result)
{
    result->type = 0;
    result->typeLow = 0;
    result->value = 0;
    FUN_1426f0fb0(result, source);
    return result;
}
}   // namespace f4m_141444a30

// @f4 0x141444a60
namespace f4m_141444a60 {
// src: modding community (BSScript::Variable: a 64-bit type word, then the value)
struct Variable_141444a60 {
    union {
        unsigned long long type;
        unsigned int typeLow;
    };
    void* value;  // 08
};

void FUN_1426f0fb0(void* target, const void* source);

// src: reasoned; builds an empty variable in *result, assigns the source into it and returns result (a second copy). Name unknown.
Variable_141444a60* FUN_141444a60(const void* source, Variable_141444a60* result)
{
    result->type = 0;
    result->typeLow = 0;
    result->value = 0;
    FUN_1426f0fb0(result, source);
    return result;
}
}   // namespace f4m_141444a60

// @f4 0x141444ad0
namespace f4m_141444ad0 {
void FUN_141444ad0(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x8);
        base->size -= count;
    }
}
}   // namespace f4m_141444ad0

// @f4 0x141444b40
namespace f4m_141444b40 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t size;
};

void FUN_141b10d10(uint32_t* size, void* entries, uint32_t destination,
                   uint32_t source, uint32_t count, uint32_t entrySize);

void FUN_141444b40(ArrayStorage* array, uint32_t first, uint32_t count)
{
    if (count == array->size)
    {
        if (array->entries)
            array->size = 0;
    }
    else
    {
        FUN_141b10d10(&array->size, array->entries, first, first + count,
                      array->size - first - count, sizeof(void*));
        array->size -= count;
    }
}
}   // namespace f4m_141444b40

// @f4 0x141444ba0
namespace f4m_141444ba0 {
class TESForm;

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x141444ba0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<TESForm*> BSTArray<TESForm*, BSScrapArrayAllocator>::RemoveAt(BSTArrayIterator<TESForm*>);
}   // namespace f4m_141444ba0

// @f4 0x141444c40
namespace f4m_141444c40 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_141444c40(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_141444c40(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_141444c40

// @f4 0x141444ce0
namespace f4m_141444ce0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_141444ce0(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_141444ce0(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_141444ce0

// @f4 0x141444d70
namespace f4m_141444d70 {
void FUN_141444d70(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141444d70

// @f4 0x141444dd0
namespace f4m_141444dd0 {
void FUN_1413fede0();

void FUN_141444dd0(void)
{
    FUN_1413fede0();
    return;
}
}   // namespace f4m_141444dd0

// @f4 0x141444de0
namespace f4m_141444de0 {
void* FUN_1401547a0(void* object, unsigned int kind, bool flag);

// src: reasoned; forwards to FUN_1401547a0 with kind 0x10. Name unknown.
void* FUN_141444de0(void* object, bool flag)
{
    return FUN_1401547a0(object, 0x10, flag);
}
}   // namespace f4m_141444de0

// @f4 0x141444df0
namespace f4m_141444df0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt1CMask4(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[28] |= 0x4;
    } else {
        fields[28] &= ~0x4;
    }
}
}   // namespace f4m_141444df0

// @f4 0x141444e00
namespace f4m_141444e00 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _141444e00_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _141444e00_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_141444e00(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x68, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141444e00

// @f4 0x141444e60
namespace f4m_141444e60 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _141444e60_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _141444e60_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_141444e60(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x87, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141444e60

// @f4 0x141444ec0
namespace f4m_141444ec0 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _141444ec0_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _141444ec0_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_141444ec0(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x90, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141444ec0

// @f4 0x141444f20
namespace f4m_141444f20 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _141444f20_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _141444f20_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_141444f20(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x4e, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141444f20

// @f4 0x141444f80
namespace f4m_141444f80 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _141444f80_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _141444f80_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_141444f80(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x62, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141444f80

// @f4 0x141444fe0
namespace f4m_141444fe0 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _141444fe0_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _141444fe0_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_141444fe0(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x4, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141444fe0
