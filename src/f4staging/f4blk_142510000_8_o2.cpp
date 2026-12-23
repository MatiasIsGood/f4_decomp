// src/f4staging/f4blk_142510000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x142518090
namespace f4m_142518090 {
struct HashMap_142518090
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_142516930(HashMap_142518090* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_142517da0(HashMap_142518090* map);

void FUN_142518090(HashMap_142518090* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_142516930(map, map->entries, keyHash, key, value, &result))
        FUN_142517da0(map);
}
}   // namespace f4m_142518090

// @f4 0x142518120
namespace f4m_142518120 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_142518120 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_142518120(PointerArray_142518120* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_142518120

// @f4 0x1425181b0
namespace f4m_1425181b0 {
struct PointerArray
{
    void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t size;
};

bool FUN_141b10ff0(PointerArray* array, uint32_t capacity, uint32_t entrySize);
bool FUN_141b11070(PointerArray* array, uint32_t capacity, uint32_t size,
                  uint32_t start, uint32_t offset, uint32_t entrySize);

bool FUN_1425181b0(PointerArray* array, uint32_t requestedSize)
{
    const uint32_t entrySize = sizeof(*array->entries);
    bool success = true;
    if (!requestedSize)
    {
        if (array->entries)
            array->size = requestedSize;
    }
    else
    {
        const uint32_t size = array->size;
        if (requestedSize == size)
        {
            success = requestedSize == size;
        }
        else if (requestedSize > array->capacity)
        {
            if (!array->capacity)
                success = FUN_141b10ff0(array, requestedSize, entrySize);
            else
                success = FUN_141b11070(array, requestedSize, size, 0, 0, entrySize);
        }
    }
    if (success)
        array->size = requestedSize;
    return success;
}
}   // namespace f4m_1425181b0

// @f4 0x142518270
namespace f4m_142518270 {
struct Array_142518270 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

void FUN_141b10fd0(void* allocator) throw();
void FUN_141b10d00(void* base) throw();
void FUN_141b10fc0(void* base) throw();
void FUN_141b11250(void* allocator) throw();

struct Item_142518270
{
    uint32_t id;
};

class Target_142518270
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Reserve(uint32_t count);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void Add(uint32_t id);
};

void FUN_142516b90(Target_142518270* self, void* source) throw();

bool FUN_142518270(Target_142518270* self, void** source)
{
    void* src = *source;
    bool result = src != 0;
    if (result) {
        FUN_142516b90(self, src);
        return result;
    }
    result = src != 0;
    Array_142518270 items;
    FUN_141b10fd0(&items);
    FUN_141b10d00(&items.base);
    uint32_t count = items.base.size;
    self->Reserve(count);
    for (uint32_t i = 0; i < count; ++i) {
        Item_142518270* item = ((Item_142518270**)items.data)[i];
        uint32_t id = 0;
        if (item)
            id = item->id;
        self->Add(id);
    }
    if (items.data) {
        items.Deallocate();
        items.base.size = 0;
    }
    FUN_141b10fc0(&items.base);
    FUN_141b11250(&items);
    return result;
}
}   // namespace f4m_142518270

// @f4 0x142518350
namespace f4m_142518350 {
struct Object
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020(uint32_t count) = 0;
};

struct ItemList
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void FUN_142518270(Object* object, void* entry);

bool FUN_142518350(Object* object, ItemList* list)
{
    uint32_t count = list->count;
    object->unknown020(count);
    for (uint32_t i = 0; i < count; ++i)
        FUN_142518270(object, &list->entries[i]);
    return true;
}
}   // namespace f4m_142518350

// @f4 0x1425183b0
namespace f4m_1425183b0 {
// An object identified by the number in its first field.
struct IdentifiedItem {
    uint32_t id;
};

// An array of item pointers, laid out as the engine's dynamic array.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    IdentifiedItem* operator[](uint32_t index) const { return static_cast<IdentifiedItem**>(data)[index]; }
};

class Writer {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void WriteCount(uint32_t count);
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void WriteId(uint32_t id);

    bool FUN_1425183b0(const ItemArray& items);
};

// Writes the array: its count, then the id of every item (0 for a missing one). Always returns true.
bool Writer::FUN_1425183b0(const ItemArray& items)
{
    uint32_t count = items.size;
    WriteCount(count);
    for (uint32_t i = 0; i < count; ++i) {
        IdentifiedItem* item = items[i];
        uint32_t id = 0;
        if (item) {
            id = item->id;
        }
        WriteId(id);
    }
    return true;
}
}   // namespace f4m_1425183b0

// @f4 0x142518420
namespace f4m_142518420 {
struct BSNavmeshInfo
{
    unsigned int NavMeshID; // +0
};

struct BSTDefaultScatterTable
{
};

struct BSTScatterTableEntry
{
    const BSNavmeshInfo* Key;
    unsigned int Value;
    BSTScatterTableEntry* pNext;
};

template <typename Key, typename Value, typename Scatter>
struct BSTHashMap
{
    char pad0[0xc];                  // +0
    unsigned int uiSize;             // +0xc
    unsigned int uiFree;             // +0x10
    char pad14[0x14];                // +0x14
    BSTScatterTableEntry* pTable;    // +0x28
};

struct BSPathingStreamWrite
{
    virtual void f0() = 0;
    virtual void f1() = 0;
    virtual void f2() = 0;
    virtual void f3() = 0;
    virtual void DoWrite_5(unsigned int a) = 0; // slot 4, +0x20
    virtual void f5() = 0;
    virtual void f6() = 0;
    virtual void f7() = 0;
    virtual void f8() = 0;
    virtual void f9() = 0;
    virtual void f10() = 0;
    virtual void DoWriteNumericID(unsigned int a) = 0; // slot 11, +0x58
};

struct BSPathingStream
{
    template <typename T>
    struct Trait
    {
        static bool Write(BSPathingStreamWrite& arStream, const T& arVal);
    };
};

static inline bool IsEmpty(const BSTScatterTableEntry* cur, const BSTScatterTableEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

// src: PC_PDB_2019 0x142518420
bool BSPathingStream::Trait<BSTHashMap<BSNavmeshInfo const*, unsigned int, BSTDefaultScatterTable> >::Write(
    BSPathingStreamWrite& arStream,
    const BSTHashMap<BSNavmeshInfo const*, unsigned int, BSTDefaultScatterTable>& arVal)
{
    arStream.DoWrite_5(arVal.uiSize - arVal.uiFree);

    BSTScatterTableEntry* v5 = nullptr;
    BSTScatterTableEntry* v6 = nullptr;
    if (arVal.pTable != nullptr)
    {
        v5 = arVal.pTable;
        v6 = &arVal.pTable[arVal.uiSize];
        while (IsEmpty(v5, v6))
            ++v5;
    }

    while (v5 != (arVal.pTable != nullptr ? &arVal.pTable[arVal.uiSize] : nullptr))
    {
        const BSNavmeshInfo* Key = nullptr;
        unsigned int Value = 0;
        if (v5 != nullptr)
        {
            Key = v5->Key;
            Value = v5->Value;
        }
        unsigned int NavMeshID = 0;
        if (Key != nullptr)
            NavMeshID = Key->NavMeshID;
        arStream.DoWriteNumericID(NavMeshID);
        arStream.DoWrite_5(Value);
        do
            ++v5;
        while (v5 < v6 && v5->pNext == nullptr);
    }
    return true;
}
}   // namespace f4m_142518420

// @f4 0x142518550
namespace f4m_142518550 {
struct EngineHeap;
extern EngineHeap DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(EngineHeap*,unsigned*);
extern void* FUN_141b0efd0(EngineHeap*,size_t,unsigned,bool);
inline void* movementStorage(size_t size) {
    if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980,size,0,false);
}

struct MovementArbitrator {
    virtual ~MovementArbitrator();
    long references;
    MovementArbitrator() : references(0) {}
};
struct MovementArbitrationAverageFloat : MovementArbitrator { virtual ~MovementArbitrationAverageFloat(); };
struct MovementArbitrationMaxWeightPoint : MovementArbitrator { virtual ~MovementArbitrationMaxWeightPoint(); };
struct MovementArbitrationMaxWeightParameters : MovementArbitrator { virtual ~MovementArbitrationMaxWeightParameters(); };
struct IdleResult {
    virtual ~IdleResult();
    virtual void release() = 0;
    virtual void retain() = 0;
};
struct NullMovementSelectIdleResult : IdleResult {
    virtual ~NullMovementSelectIdleResult();
    virtual void release();
    virtual void retain();
};
struct MovementState { long references; };
struct MovementDefaults {
    MovementArbitrator* primary;
    MovementArbitrator* average;
    MovementArbitrator* point;
    MovementArbitrator* parameters;
    MovementArbitrator* secondary;
    IdleResult* idle;
    MovementState* state;
};
extern MovementDefaults* DAT_146593dc0;
extern MovementArbitrator* FUN_14256a2e0(void*);
extern MovementArbitrator* FUN_142536860(void*);
extern MovementState* FUN_14249c410(void*);
inline void retainArbitrator(MovementArbitrator*& slot,MovementArbitrator* value) {
    slot=value;
    if(value) _InterlockedIncrement(&value->references);
}

MovementDefaults* FUN_142518550(MovementDefaults* defaults) {
    DAT_146593dc0=defaults;
    void* block=movementStorage(16);
    retainArbitrator(defaults->primary,block ? FUN_14256a2e0(block) : 0);
    retainArbitrator(defaults->average,new(movementStorage(sizeof(MovementArbitrationAverageFloat))) MovementArbitrationAverageFloat);
    retainArbitrator(defaults->point,new(movementStorage(sizeof(MovementArbitrationMaxWeightPoint))) MovementArbitrationMaxWeightPoint);
    retainArbitrator(defaults->parameters,new(movementStorage(sizeof(MovementArbitrationMaxWeightParameters))) MovementArbitrationMaxWeightParameters);
    block=movementStorage(16);
    retainArbitrator(defaults->secondary,block ? FUN_142536860(block) : 0);
    IdleResult* result=new(movementStorage(sizeof(NullMovementSelectIdleResult))) NullMovementSelectIdleResult;
    defaults->idle=result;
    if(result) result->retain();
    block=movementStorage(176);
    MovementState* state=block ? FUN_14249c410(block) : 0;
    defaults->state=state;
    if(state) _InterlockedIncrement(&state->references);
    return defaults;
}
}   // namespace f4m_142518550

// @f4 0x1425187d0
namespace f4m_1425187d0 {
struct Object;
struct Type1_30;
class Type2_28;
class Type3_20;
class Type4_18;
class Type5_10;
class Type6_8;
class Type7_0;

struct Object
{
	Type7_0* p0;
	Type6_8* p8;
	Type5_10* p10;
	Type4_18* p18;
	Type3_20* p20;
	Type2_28* p28;
	Type1_30* p30;
};

struct Type1_30
{
	volatile long u0;
};

class Type2_28
{

public:
	virtual void V0(unsigned int);
	virtual void V1();
	virtual void V2();
	virtual unsigned int V3();
};

class Type3_20
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type4_18
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type5_10
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type6_8
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type7_0
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 DAT_146593dc0;
void FUN_14249c4f0(Type1_30*);
void FUN_141b0f450(void*, void*);

void FUN_1425187d0(Object* apThis)
{
	Type1_30* v0 = apThis->p30;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u0))
	{
	FUN_14249c4f0(v0);
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v0, false);
	}
	}
	Type2_28* v1 = apThis->p28;
	if (v1)
	{
	unsigned int r3 = v1->V3();
	if (!(unsigned int)r3)
	{
	v1->V0(1);
	}
	}
	Type3_20* v2 = apThis->p20;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u8))
	{
	v2->V0(1);
	}
	}
	Type4_18* v3 = apThis->p18;
	if (v3)
	{
	if (!_InterlockedDecrement(&v3->u8))
	{
	v3->V0(1);
	}
	}
	Type5_10* v4 = apThis->p10;
	if (v4)
	{
	if (!_InterlockedDecrement(&v4->u8))
	{
	v4->V0(1);
	}
	}
	Type6_8* v5 = apThis->p8;
	if (v5)
	{
	if (!_InterlockedDecrement(&v5->u8))
	{
	v5->V0(1);
	}
	}
	Type7_0* v6 = apThis->p0;
	if (v6)
	{
	if (!_InterlockedDecrement(&v6->u8))
	{
	v6->V0(1);
	}
	}
	DAT_146593dc0 = 0;
}
}   // namespace f4m_1425187d0

// @f4 0x1425188e0
namespace f4m_1425188e0 {
extern "C" {
    void FUN_14250b390_Callee(void* param);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* FUN_1425188e0(TargetObject* self, void* value) {
    self->unk_field_0 = value;
    if (value != nullptr) {
        
        
        
        
        
        void** vtable = *(void***)value;
        void (*func)(void*) = (void (*)(void*))vtable[2]; 
        func(value);
    }
    return self;
}
}   // namespace f4m_1425188e0

// @f4 0x142518c70
namespace f4m_142518c70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143030e38[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142518c70(void** self, uint32_t flags) {
    *self = DAT_143030e38;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142518c70

// @f4 0x142518cc0
namespace f4m_142518cc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143030e80[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142518cc0(void** self, uint32_t flags) {
    *self = DAT_143030e80;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142518cc0

// @f4 0x142518d10
namespace f4m_142518d10 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class NiPoint3;

// src: RTTI (MovementArbitrationScheme<NiPoint3>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class MovementArbitrationScheme
{
public:
	virtual ~MovementArbitrationScheme() {}

	void* FUN_142518d10(unsigned int flags);
};

template <>
void* MovementArbitrationScheme<NiPoint3>::FUN_142518d10(unsigned int flags)
{
	this->MovementArbitrationScheme::~MovementArbitrationScheme();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142518d10

// @f4 0x142518d60
namespace f4m_142518d60 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_143030e38[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink142518d60 {
    const void* const* vftable;

    EventSink142518d60* FUN_142518d60(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink142518d60* EventSink142518d60::FUN_142518d60(uint32_t flags)
{
    vftable = DAT_143030e38;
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
}   // namespace f4m_142518d60

// @f4 0x142518db0
namespace f4m_142518db0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143030e80[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142518db0(void** self, uint32_t flags) {
    *self = DAT_143030e80;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142518db0

// @f4 0x142518e00
namespace f4m_142518e00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class NiPoint3;

// src: RTTI (MovementArbitrationScheme<NiPoint3>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class MovementArbitrationScheme
{
public:
	virtual ~MovementArbitrationScheme() {}

	void* FUN_142518e00(unsigned int flags);
};

template <>
void* MovementArbitrationScheme<NiPoint3>::FUN_142518e00(unsigned int flags)
{
	this->MovementArbitrationScheme::~MovementArbitrationScheme();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142518e00

// @f4 0x142518e50
namespace f4m_142518e50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143030e38[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142518e50(void** self, uint32_t flags) {
    *self = DAT_143030e38;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142518e50

// @f4 0x142518ea0
namespace f4m_142518ea0 {
struct FUN_142518ea0_Object {
    void** vtable;
};

void FUN_141b0f450(void* pool, void* flag);
void FUN_141b0f2e0(void* pool, void* block, int alignment);

extern void* DAT_143030e80[];
extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Scalar deleting destructor: resets the vtable to the base scheme and releases the object on request.
FUN_142518ea0_Object* FUN_142518ea0(FUN_142518ea0_Object* object, uint32_t flags)
{
    object->vtable = DAT_143030e80;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142518ea0

// @f4 0x142518ef0
namespace f4m_142518ef0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class NiPoint3;

// src: RTTI (MovementArbitrationScheme<NiPoint3>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class MovementArbitrationScheme
{
public:
	virtual ~MovementArbitrationScheme() {}

	void* FUN_142518ef0(unsigned int flags);
};

template <>
void* MovementArbitrationScheme<NiPoint3>::FUN_142518ef0(unsigned int flags)
{
	this->MovementArbitrationScheme::~MovementArbitrationScheme();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142518ef0

// @f4 0x142518f40
namespace f4m_142518f40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424f3b40(void*, int);

void* FUN_142518f40(void* apArg1, int apArg2)
{
    FUN_1424f3b40(apArg1, apArg2);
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
}   // namespace f4m_142518f40

// @f4 0x142518ff0
namespace f4m_142518ff0 {
struct Self_142518ff0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Notify();
};

// Calls the object's third virtual function when the object is not null; returns the object.
Self_142518ff0* FUN_142518ff0(Self_142518ff0* object)
{
    if (object) {
        object->Notify();
    }
    return object;
}
}   // namespace f4m_142518ff0
