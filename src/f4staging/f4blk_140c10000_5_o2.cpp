// src/f4staging/f4blk_140c10000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"

// @f4 0x140c150a0
namespace f4m_140c150a0 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_140c150a0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140c150a0

// @f4 0x140c15260
namespace f4m_140c15260 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d2a688[];
void FUN_141b0f450(void*, void*);
void FUN_140c47ac0(Result1*, unsigned __int64);
void FUN_140c045c0(unsigned __int64, Result1*);

Result1* FUN_140c15260(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x20, 0, false));
	Result1* v0;
	if (r1)
	{
	FUN_140c47ac0(r1, auiArg0);
	r1->u18 = (unsigned int)auiArg1;
	r1->pVtable = DAT_142d2a688;
	v0 = r1;
	}
	else
	{
	v0 = 0;
	}
	FUN_140c045c0(auiArg0, v0);
	return v0;
}
}   // namespace f4m_140c15260

// @f4 0x140c152f0
namespace f4m_140c152f0 {
struct MemoryManager;
struct Menu;
struct MenuView;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int32_t*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, uint32_t, bool);
extern MenuView* FUN_140c312d0(void*, Menu*);
extern void FUN_140c045c0(Menu*, MenuView*);

static inline void* AllocateView()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, 0x98, 0, false);
}

MenuView* FUN_140c152f0(Menu* menu)
{
    void* storage = AllocateView();
    MenuView* view = storage ? FUN_140c312d0(storage, menu) : 0;
    FUN_140c045c0(menu, view);
    return view;
}
}   // namespace f4m_140c152f0

// @f4 0x140c15360
namespace f4m_140c15360 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned char u18;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d2a618[];
void FUN_141b0f450(void*, void*);
void FUN_140c47ac0(Result1*, unsigned __int64);
void FUN_140c045c0(unsigned __int64, Result1*);

Result1* FUN_140c15360(unsigned __int64 auiArg0, unsigned char auiArg1)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x20, 0, false));
	Result1* v0;
	if (r1)
	{
	FUN_140c47ac0(r1, auiArg0);
	r1->u18 = (unsigned char)((unsigned char)auiArg1);
	r1->pVtable = DAT_142d2a618;
	v0 = r1;
	}
	else
	{
	v0 = 0;
	}
	FUN_140c045c0(auiArg0, v0);
	return v0;
}
}   // namespace f4m_140c15360

// @f4 0x140c153f0
namespace f4m_140c153f0 {
struct PipboyArray;
struct PipboyUnsignedValue
{
    const void* dispatch;
    PipboyArray* parent;
    uint64_t valueState;
    uint32_t value;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const char DAT_142d2a688[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_140c47ac0(PipboyUnsignedValue* value, PipboyArray* parent);
void FUN_140c04950(PipboyArray* array, uint32_t index, PipboyUnsignedValue* value);
void FUN_140c04780(PipboyArray* array, PipboyUnsignedValue* value, uint32_t index);

inline void* AllocateValue(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

PipboyUnsignedValue* FUN_140c153f0(PipboyArray* array, uint32_t index, uint32_t value, bool replace)
{
    PipboyUnsignedValue* entry = static_cast<PipboyUnsignedValue*>(AllocateValue(sizeof(PipboyUnsignedValue)));
    if (entry)
    {
        FUN_140c47ac0(entry, array);
        entry->value = value;
        entry->dispatch = DAT_142d2a688;
    }
    else
    {
        entry = 0;
    }
    if (replace)
    {
        FUN_140c04950(array, index, entry);
    }
    else
    {
        FUN_140c04780(array, entry, index);
    }
    return entry;
}
}   // namespace f4m_140c153f0

// @f4 0x140c154b0
namespace f4m_140c154b0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void FUN_140c47ac0(void* self, void* src);
extern "C" void FUN_140c31a60(void* self, void* a, void* b);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* DAT_142d2a650;

struct PipboyPrimitiveValue_140c154b0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    int32_t value18;
};

extern "C" void* FUN_140c154b0(void* self, void* a, int32_t* b)
{
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
    PipboyPrimitiveValue_140c154b0* obj;
    if (mem != nullptr) {
        int32_t v = *b;
        FUN_140c47ac0(mem, self);
        obj = static_cast<PipboyPrimitiveValue_140c154b0*>(mem);
        obj->value18 = v;
        obj->vtable = &DAT_142d2a650;
    } else {
        obj = nullptr;
    }
    FUN_140c31a60(self, a, obj);
    return obj;
}
}   // namespace f4m_140c154b0

// @f4 0x140c15550
namespace f4m_140c15550 {
struct Arg2;
struct Result1;

struct Arg2
{
	unsigned int u0;
};

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d2a688[];
void FUN_141b0f450(void*, void*);
void FUN_140c47ac0(Result1*, unsigned __int64);
void FUN_140c31a60(unsigned __int64, unsigned __int64, Result1*);

Result1* FUN_140c15550(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x20, 0, false));
	Result1* v1;
	if (r1)
	{
	unsigned int v0 = apArg2->u0;
	FUN_140c47ac0(r1, auiArg0);
	r1->u18 = v0;
	r1->pVtable = DAT_142d2a688;
	v1 = r1;
	}
	else
	{
	v1 = 0;
	}
	FUN_140c31a60(auiArg0, auiArg1, v1);
	return v1;
}
}   // namespace f4m_140c15550

// @f4 0x140c155f0
namespace f4m_140c155f0 {
// A value the pipboy reads out.  The constructor this function calls (FUN_140c47ac0) writes the
// vtable, an id taken from a process-wide counter, a type word and the object the value belongs
// to; this function writes the number itself and the finished object's own vtable, so the object
// only answers as its complete class once both have run.
class PipboyDataGroup;      // holds the values; this function only ever passes the pointer on
class BSFixedString;        // an interned name; the registering call reads its text pointer

struct PipboyValue
{
    const void* vftbl;              // 0x00: the base's vtable until the value is complete
    unsigned int id;                // 0x08
    unsigned short type;            // 0x0c
    char pad000E[2];                // 0x0e
    PipboyDataGroup* owner;         // 0x10
    float value;                    // 0x18
};

// The vtable a complete float value answers to - the shared symbol map's RTTI name for it is the
// vtable of PipboyPrimitiveValue<float>.  Only its address is used here, so no slot is declared.
struct ValueVftbl
{
    const void* objectLocator;      // 0x00
};

extern "C" {

extern const ValueVftbl DAT_142d2a6c0;

// Builds the value's base: vtable, id from a counter, type word and the object it belongs to.
PipboyValue* FUN_140c47ac0(PipboyValue* self, PipboyDataGroup* owner);
// Registers a finished value under an interned name; reads the name's text pointer.
void FUN_140c31a60(PipboyDataGroup* group, const BSFixedString* name, PipboyValue* value);
}

extern "C" {

extern MemoryManager DAT_1438cc980;      // the allocator object
extern unsigned int DAT_1438cce00;       // its one-time-init state: 2 means done
void FUN_141b0f450(MemoryManager* self, unsigned int* state);
}

PipboyValue* FUN_140c155f0(PipboyDataGroup* group, const BSFixedString* name, const float* number)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* block = DAT_1438cc980.Allocate(sizeof(PipboyValue), 0, false);
    PipboyValue* value;
    if (block != 0)
    {
        value = static_cast<PipboyValue*>(block);
        float amount = *number;         // read before the value's base is built, used after
        FUN_140c47ac0(value, group);
        value->value = amount;
        value->vftbl = &DAT_142d2a6c0;
    }
    else
    {
        value = 0;
    }

    FUN_140c31a60(group, name, value);
    return value;
}
}   // namespace f4m_140c155f0

// @f4 0x140c156a0
namespace f4m_140c156a0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state) throw();

class BSFixedStringCS
{
public:
    const char* data;
};

class StrBase_FUN_141b427e0
{
public:
    ~StrBase_FUN_141b427e0() throw();
    const char* data;
};

// By-value copy of a BSFixedStringCS (copy ctor FUN_141b42770, dtor FUN_141b427e0).
class StrArg_FUN_141b42770 : public StrBase_FUN_141b427e0
{
public:
    StrArg_FUN_141b42770(const StrArg_FUN_141b42770& other) throw();
};

void FUN_141b42770(void* self, const void* source) throw();

class PipboyValue
{
public:
    PipboyValue(uint64_t id) throw();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue(uint64_t id, StrArg_FUN_141b42770 source) throw() : PipboyValue(id)
    {
        FUN_141b42770(&value, &source);
    }
    virtual void v3();

    char pad[0x10];
    T value;        // 0x18
};

struct Registry_140c156a0;
void FUN_140c31a60(uint64_t id, Registry_140c156a0* registry, PipboyValue* value);

PipboyValue* FUN_140c156a0(uint64_t id, Registry_140c156a0* registry, const StrArg_FUN_141b42770* text)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
    PipboyValue* value = memory ? new (memory) PipboyPrimitiveValue<BSFixedStringCS>(id, *text) : 0;
    FUN_140c31a60(id, registry, value);
    return value;
}
}   // namespace f4m_140c156a0

// @f4 0x140c15760
namespace f4m_140c15760 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void FUN_140c47ac0(void* self, void* src);
extern "C" void FUN_140c31a60(void* self, void* a, void* b);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* DAT_142d2a618;

struct PipboyPrimitiveValue_bool_140c15760 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t value18;
};

extern "C" void* FUN_140c15760(void* self, void* a, uint8_t* b)
{
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
    PipboyPrimitiveValue_bool_140c15760* obj = static_cast<PipboyPrimitiveValue_bool_140c15760*>(mem);
    if (obj != nullptr) {
        uint8_t val = *b;
        FUN_140c47ac0(obj, self);
        obj->value18 = val;
        obj->vtable = &DAT_142d2a618;
    } else {
        obj = nullptr;
    }
    FUN_140c31a60(self, a, obj);
    return obj;
}
}   // namespace f4m_140c15760

// @f4 0x140c15800
namespace f4m_140c15800 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140c15800(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c15800

// @f4 0x140c15850
namespace f4m_140c15850 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140c15850(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c15850

// @f4 0x140c158a0
namespace f4m_140c158a0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140c158a0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c158a0

// @f4 0x140c158f0
namespace f4m_140c158f0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140c158f0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c158f0

// @f4 0x140c15940
namespace f4m_140c15940 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140c15940(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c15940

// @f4 0x140c15990
namespace f4m_140c15990 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140c15990(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c15990

// @f4 0x140c159e0
namespace f4m_140c159e0 {
class PipboyObject;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

namespace
{
// src: PC_PDB_2019 (`anonymous namespace'::ItemEntrySorter); its operator() is out of line
struct ItemEntrySorter
{
    int operator()(PipboyObject* apLeft, PipboyObject* apRight) const { return FUN_140c18df0(apLeft, apRight); }
    // The sorter's operator() (0x140c18df0); its anonymous-namespace name cannot be bound from here.
    int FUN_140c18df0(PipboyObject* apLeft, PipboyObject* apRight) const;
};
}

// src: PC_PDB_2019 0x140c159e0
// Binary search of a sorted array with a three-way comparison (value against element): the index of an equal
// element, else the index where the value would be inserted.
unsigned int FUN_140c159e0(const BSTArray<PipboyObject*, BSTArrayHeapAllocator>& arArray, PipboyObject* const& arValue, const ItemEntrySorter& arFunctor)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.size == 0) {
        iFound = iLow;
    } else {
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && iFound == -1) {
            const int iMid = ((iHigh - iLow) >> 1) + iLow;
            const int iResult = arFunctor(arValue, arArray[iMid]);
            if (iResult > 0) {
                iLow = iMid + 1;
            } else if (iResult < 0) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
            }
        }
        if (iFound == -1) {
            iFound = iLow;
        }
    }
    return iFound;
}
}   // namespace f4m_140c159e0

// @f4 0x140c15a80
namespace f4m_140c15a80 {
class PipboyObject;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }

    const T& operator[](uint32_t index) const {
        return static_cast<const T*>(data)[index];
    }
};

struct ItemEntrySorter;
int32_t FUN_140c18df0(const ItemEntrySorter* sorter, PipboyObject* left, PipboyObject* right);

struct ItemEntrySorter {
    int32_t operator()(PipboyObject* left, PipboyObject* right) const {
        return FUN_140c18df0(this, left, right);
    }
};

// src: PC_PDB_2019 0x140c15a80
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
                                         const Value& arValue,
                                         const Functor& arFunctor,
                                         bool& arbFoundExact);

template <>
unsigned int FindFirstGreaterEqualSorted<PipboyObject*, ItemEntrySorter, BSTArrayHeapAllocator, PipboyObject*>(
    const BSTArray<PipboyObject*, BSTArrayHeapAllocator>& arArray,
    PipboyObject* const& arValue,
    const ItemEntrySorter& arFunctor,
    bool& arbFoundExact) {
    arbFoundExact = false;
    uint32_t uiFound = 0xFFFFFFFFu;
    int32_t iLow = 0;
    uint32_t uiSize = arArray.QSize();
    if (uiSize == 0) {
        uiFound = 0;
    } else {
        int32_t iHigh = static_cast<int32_t>(uiSize) - 1;
        while (iLow <= iHigh && uiFound == 0xFFFFFFFFu) {
            int32_t iMid = iLow + ((iHigh - iLow) >> 1);
            int32_t iCmp = arFunctor(arValue, arArray[static_cast<uint32_t>(iMid)]);
            if (iCmp > 0) {
                iLow = iMid + 1;
            } else if (iCmp < 0) {
                iHigh = iMid - 1;
            } else {
                uiFound = static_cast<uint32_t>(iMid);
                arbFoundExact = true;
            }
        }
        if (uiFound == 0xFFFFFFFFu) {
            uiFound = static_cast<uint32_t>(iLow);
        }
    }
    return uiFound;
}
}   // namespace f4m_140c15a80

// @f4 0x140c15b30
namespace f4m_140c15b30 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

class EffectItem;


// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140c15b30Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The result of one visit.  src: PC_PDB_2019 BSContainer::ForEachResult
enum Unknown140c15b30Result {
    kStop = 0,
    kContinue = 1,
};

// A BSTArray<EffectItem*> on the heap allocator.
class Unknown140c15b30Entries : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(EffectItem* const& item)
    {
        Unknown140c15b30Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(EffectItem*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            EffectItem** slot = static_cast<EffectItem**>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// Adds every visited effect to another array.
struct Unknown140c15b30Lambda {
    Unknown140c15b30Result operator()(EffectItem* entry) const
    {
        copies.Add(entry);
        return kContinue;
    }

    Unknown140c15b30Entries& copies;
};

// A position in the array.
class Unknown140c15b30Iterator {
public:
    explicit Unknown140c15b30Iterator(EffectItem** item) : item(item) {}
    EffectItem**& Get() { return item; }
    EffectItem*& operator*() const { return *item; }
    Unknown140c15b30Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140c15b30Iterator& other) const { return item != other.item; }

    EffectItem** item;
};

// A BSTArray<BGSCharacterEffectItem*> on the heap allocator.
class Unknown140c15b30Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140c15b30Iterator begin()
    {
        EffectItem** first = nullptr;
        if (size) {
            first = static_cast<EffectItem**>(data);
        }
        return Unknown140c15b30Iterator(first);
    }
    Unknown140c15b30Iterator end()
    {
        EffectItem** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<EffectItem**>(data) + size;
        }
        return Unknown140c15b30Iterator(last);
    }

    // Visits every effect until the functor stops.  src: PC_PDB_2019 0x140c15b30 (BSTArray::ForEach)
    Unknown140c15b30Result FUN_140c15b30(Unknown140c15b30Lambda& functor);
};

Unknown140c15b30Result Unknown140c15b30Array::FUN_140c15b30(Unknown140c15b30Lambda& functor)
{
    Unknown140c15b30Result result = kContinue;
    for (auto& item : *this) {
        result = functor(item);
        if (result != kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140c15b30

// @f4 0x140c15bf0
namespace f4m_140c15bf0 {
struct Item;
struct Context;

uint32_t FUN_140c140a0(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_140c15bf0(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_140c140a0(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140c15bf0

// @f4 0x140c15c60
namespace f4m_140c15c60 {
struct Item;
struct Context;

uint32_t FUN_140c13b70(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_140c15c60(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_140c13b70(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140c15c60

// @f4 0x140c15cd0
namespace f4m_140c15cd0 {
// src: PC_PDB_2019 0x140c15cd0

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        char pad00[0x10];
        Stack* pNextStack;          // +0x10 (smart pointer)
        void* pExtra;               // +0x18
        unsigned int uiCount;       // +0x20
        bool IsHidden() const { return static_cast<bool>((ucFlags >> 5) & 1); }
        unsigned short ucFlags;     // +0x24
    };

    void* pObject;          // +0x00
    Stack* pStackData;      // +0x08 (smart pointer)
};

namespace InventoryUserUIUtils
{
    bool IsValidItem(const BGSInventoryItem& arItem, unsigned int auiStackIndex);
}

struct InventoryItemClosure;

class PipboyInventoryData
{
    friend struct InventoryItemClosure;

private:
    void AddItemToData(const BGSInventoryItem* apItem, const BGSInventoryItem::Stack* apStack, unsigned int auiStackIndex);
};

// The item lambda of the inventory rebuild: adds every valid stack of an item.
struct InventoryItemClosure
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arInventoryItem) const
    {
        unsigned int uiIndex = 0;
        const BGSInventoryItem::Stack* pStack = arInventoryItem.pStackData;
        bool bDone = false;
        do {
            if (pStack) {
                if (!pStack->IsHidden() && InventoryUserUIUtils::IsValidItem(arInventoryItem, uiIndex) && pStack->uiCount > 0)
                    pThis->AddItemToData(&arInventoryItem, pStack, uiIndex);
                pStack = pStack->pNextStack;
                ++uiIndex;
            } else {
                bDone = true;
            }
        } while (!bDone);
        return BSContainer::kContinue;
    }

    PipboyInventoryData* pThis;
};

template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }
    const T& operator*() const { return *pCurrent; }
    const T* pCurrent;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    const_iterator begin() const { return const_iterator(!size ? 0 : static_cast<const T*>(A::data)); }
    const_iterator end() const { return const_iterator(!size ? 0 : static_cast<const T*>(A::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

template <class T, class A>
template <class F>
BSContainer::ForEachResult BSTArray<T, A>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const_iterator kIter = begin(), kEnd = end(); kIter != kEnd && eResult == BSContainer::kContinue; ++kIter)
        eResult = functor(*kIter);
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<InventoryItemClosure>(const InventoryItemClosure&) const;
}   // namespace f4m_140c15cd0

// @f4 0x140c15d80
namespace f4m_140c15d80 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140c15d80 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140c15d80* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140c15d80* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140c15d80 {
    explicit ReadLockGuard140c15d80(ReadWriteLock140c15d80* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140c15d80() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140c15d80* lock;
};

struct Collection140c15d80 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140c15d80 lock;  // 78

    void FUN_140c15d80(void* argument);
};
// Work on the items with `argument`.
void FUN_140c15cd0(void* items, void* argument) throw();

// Run FUN_140c15cd0 on the items under the read lock.
void Collection140c15d80::FUN_140c15d80(void* argument)
{
    ReadLockGuard140c15d80 guard(&lock);
    FUN_140c15cd0(items, argument);
}
}   // namespace f4m_140c15d80

// @f4 0x140c15dd0
namespace f4m_140c15dd0 {
// One slot of the entry table: the key, the payload and a link.  src: reasoned name
struct Entry {
    uint32_t m_uiKey;           // 0x00
    uint32_t m_uiPad4;          // 0x04
    void* m_pValue;             // 0x08
};

// The entry table.  src: reasoned name
struct EntryTable {
    uint8_t pad000[0x0c];
    uint32_t m_uiCount;         // 0x0c
    uint8_t pad010[0x18];
    Entry* m_pData;             // 0x28
};

// The argument passed to each callback.  src: reasoned name
struct DispatchArg {
    void* m_pTarget;            // 0x00
};

extern "C" void FUN_140c105b0(void* target, uint32_t key);

// Calls the callback for every used entry of the table.  src: reasoned name
void FUN_140c15dd0(EntryTable* self, DispatchArg* arg)
{
    Entry* p = NULL;
    Entry* end = NULL;
    if (self->m_pData != NULL) {
        p = self->m_pData;
        end = p + self->m_uiCount;
        for (;;) {
            bool stop = p >= end || p->m_pValue != NULL;
            if (stop)
                break;
            ++p;
        }
    }

    Entry* limit = self->m_pData != NULL ? self->m_pData + self->m_uiCount : NULL;

    while (p != limit) {
        FUN_140c105b0(arg->m_pTarget, p->m_uiKey);
        do {
            ++p;
        } while (p < end && p->m_pValue == NULL);
    }
}
}   // namespace f4m_140c15dd0

// @f4 0x140c15f60
namespace f4m_140c15f60 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

class EffectItem;
class lambda_9f7090dd335f61535d6a9f8f8742851e;

// src: PC_PDB_2019 (EnchantmentItem, a MagicItem: its effects at 0x98)
class EnchantmentItem
{
public:
    char cMagicItem[0x98];
    BSTArray<EffectItem*> listOfEffects;
};

// The per-effect lambda of PipboyInventoryData.cpp (its operator() is out of line).
class lambda_2be16369557feea04d819a563e5dfc49
{
public:
    BSContainer::ForEachResult operator()(EffectItem* apEffect) const { return FUN_140c140a0(apEffect); }
    BSContainer::ForEachResult FUN_140c140a0(EffectItem* apEffect) const;   // <lambda_2be1...>::operator()

    void* const& rData;
    const lambda_9f7090dd335f61535d6a9f8f8742851e* pOuter;
};

// The per-enchantment lambda of PipboyInventoryData.cpp: hands every effect of the enchantment to the effect lambda.
class lambda_9f7090dd335f61535d6a9f8f8742851e
{
public:
    BSContainer::ForEachResult operator()(EnchantmentItem* apEnchantment) const
    {
        if (apEnchantment)
        {
            const lambda_2be16369557feea04d819a563e5dfc49 kEffectFunctor = { rData, this };
            apEnchantment->listOfEffects.ForEach(kEffectFunctor);
        }
        return BSContainer::Continue;
    }

    void* const& rOwner;
    void* const& rData;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x140c15f60
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<EnchantmentItem*>::ForEach<lambda_9f7090dd335f61535d6a9f8f8742851e>(
    const lambda_9f7090dd335f61535d6a9f8f8742851e& functor) const;
}   // namespace f4m_140c15f60
