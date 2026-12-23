// src/f4staging/f4blk_141610000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <utility>
#include "BSScrapArray.h"

// @f4 0x141617050
namespace f4m_141617050 {
// Intrusive ref-counted smart pointer assignment (refcount at offset 0); frees the old object when its count reaches zero.

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

struct RefCountedObject
{
    volatile long refCount;
};

void FUN_141610550(RefCountedObject* a_object);

struct RefCountedPtr_141617050
{
    RefCountedObject* ptr;
};

RefCountedPtr_141617050* FUN_141617050(RefCountedPtr_141617050* a_this, RefCountedObject* a_rhs)
{
    RefCountedObject* old = a_this->ptr;
    if (a_rhs != old) {
        if (a_rhs) {
            _InterlockedIncrement(&a_rhs->refCount);
        }
        a_this->ptr = a_rhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            FUN_141610550(old);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(old, false);
        }
    }
    return a_this;
}
}   // namespace f4m_141617050

// @f4 0x1416171a0
namespace f4m_1416171a0 {
class NiObject {
public:
    bool FUN_1416171a0(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1416171a0(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1416171a0

// @f4 0x1416171b0
namespace f4m_1416171b0 {
class NiObject {
public:
    bool FUN_1416171b0(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1416171b0(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1416171b0

// @f4 0x1416171c0
namespace f4m_1416171c0 {
bool FUN_1416171c0(const unsigned __int64* value, unsigned __int64 expected)
{
    return *value != expected;
}
}   // namespace f4m_1416171c0

// @f4 0x1416171d0
namespace f4m_1416171d0 {
class NiObject {
public:
    bool FUN_1416171d0(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1416171d0(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1416171d0

// @f4 0x1416171e0
namespace f4m_1416171e0 {
struct Elem_1416171e0 { char pad[16]; };

struct Array_1416171e0
{
    char pad00[8];
    Elem_1416171e0* data;   // 0x08

    Elem_1416171e0* FUN_1416171e0(uint32_t index);
};

Elem_1416171e0* Array_1416171e0::FUN_1416171e0(uint32_t index)
{
    return &data[index];
}
}   // namespace f4m_1416171e0

// @f4 0x1416171f0
namespace f4m_1416171f0 {
struct Item
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    Item* items;
};

Item* FUN_1416171f0(Object* object, uint32_t index)
{
    return &object->items[index];
}
}   // namespace f4m_1416171f0

// @f4 0x141617200
namespace f4m_141617200 {
struct Item
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    Item* items;
};

Item* FUN_141617200(Object* object, uint32_t index)
{
    return &object->items[index];
}
}   // namespace f4m_141617200

// @f4 0x141617210
namespace f4m_141617210 {
struct Entry
{
    uint8_t unknown000[0x14];
};

struct Container
{
    uint8_t unknown000[0x8];
    Entry* entries;
};

Entry* FUN_141617210(Container* object, uint32_t index)
{
    return &object->entries[index];
}
}   // namespace f4m_141617210

// @f4 0x141617220
namespace f4m_141617220 {
struct Entry
{
    uint8_t unknown000[0x14];
};

struct Container
{
    uint8_t unknown000[0x8];
    Entry* entries;
};

Entry* FUN_141617220(Container* object, uint32_t index)
{
    return &object->entries[index];
}
}   // namespace f4m_141617220

// @f4 0x141617230
namespace f4m_141617230 {
// FUN_141617230: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_141617230 {
    uint64_t* data;  // 00

    uint64_t* FUN_141617230(uint32_t a_index);
};

uint64_t* Object_141617230::FUN_141617230(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_141617230

// @f4 0x141617240
namespace f4m_141617240 {
__int64 FUN_141617240(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141617240

// @f4 0x141617250
namespace f4m_141617250 {
__int64 FUN_141617250(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141617250

// @f4 0x141617260
namespace f4m_141617260 {
__int64 FUN_141617260(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141617260

// @f4 0x141617270
namespace f4m_141617270 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* FUN_141617270(Obj* self) { self->m_value += 0x10; return self; }
}   // namespace f4m_141617270

// @f4 0x141617280
namespace f4m_141617280 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* FUN_141617280(Obj* self) { self->m_value += 0x70; return self; }
}   // namespace f4m_141617280

// @f4 0x141617290
namespace f4m_141617290 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Iterator
{
    uint8_t* current;
    uint8_t* end;
};

Iterator* FUN_141617290(Iterator* object)
{
    uint8_t* end = object->end;
    do
    {
        object->current += 0x18;
    } while (object->current < end && ((Entry*)object->current)->unknown010 == 0);
    return object;
}
}   // namespace f4m_141617290

// @f4 0x1416172b0
namespace f4m_1416172b0 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
    NiPoint3& operator+=(const NiPoint3& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    float x;  // 0
    float y;  // 4
    float z;  // 8
};

template <class T>
class DefaultPlusAndMultiplyCalculationPolicy {
public:
    void operator()(const T& arFirstVal, const T& arSecondVal, float afPercent, T& arOutData) const;
};

// src: PC_PDB_2019 0x1416172b0
template <>
void DefaultPlusAndMultiplyCalculationPolicy<NiPoint3>::operator()(const NiPoint3& arFirstVal, const NiPoint3& arSecondVal, float afPercent, NiPoint3& arOutData) const
{
    arOutData = arFirstVal;
    arOutData *= 1.0f - afPercent;
    arOutData += arSecondVal * afPercent;
}
}   // namespace f4m_1416172b0

// @f4 0x141617330
namespace f4m_141617330 {
int FUN_141617330(void* object, const float& left, const float& right)
{
    int result = 0;
    if (left > right)
        return 1;
    if (right > left)
        result = -1;
    return result;
}
}   // namespace f4m_141617330

// @f4 0x141617350
namespace f4m_141617350 {
struct MemoryManager;
struct FixedString { const char* value; };
struct ResourceList { void* entries; uint32_t capacity; uint32_t allocator; };
struct ListState { uint32_t size; };
struct Registration
{
    void* registry;
    void* callback;
    void* context;
    void* token;
    void* owner;
};

struct RegisteredResources
{
    FixedString name;
    void* owner;
    Registration registration;
    ResourceList resources;
    ListState resourceState;

    void Release();
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141618190(ResourceList* resources, bool releaseStorage);
void FUN_141b10fc0(ListState* state);
void FUN_141b11250(ResourceList* resources);
void FUN_140cfacb0();
void FUN_140cf5b80(Registration* registration, void (*callback)(), bool remove);
void FUN_141b41e60(FixedString* name);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void RegisteredResources::Release()
{
    FUN_141618190(&resources, true);
    FUN_141b10fc0(&resourceState);
    FUN_141b11250(&resources);
    FUN_140cf5b80(&registration, FUN_140cfacb0, true);
    FUN_141b41e60(&name);
}

uint32_t FUN_141617350(void* context, void* key, RegisteredResources* entry)
{
    if (entry)
    {
        entry->Release();
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, entry, false);
    }
    return 1;
}
}   // namespace f4m_141617350

// @f4 0x1416173e0
namespace f4m_1416173e0 {
struct MemoryManager;
struct ResourceCollection;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141616dd0(ResourceCollection* collection);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

int32_t FUN_1416173e0(void* owner, void* key, ResourceCollection* collection)
{
    if (collection)
    {
        FUN_141616dd0(collection);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, collection, false);
    }
    return 1;
}
}   // namespace f4m_1416173e0

// @f4 0x141617430
namespace f4m_141617430 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, void*, void*);

int FUN_141617430(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        FUN_141b41e60(apArg3, apArg2, apArg3);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg3, 0);
    }
    return 1;
}
}   // namespace f4m_141617430

// @f4 0x1416174b0
namespace f4m_1416174b0 {
class BSAnimationDBData;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<SubgraphAndOffsetDBData, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSAnimationDBData>* AutoRegisterCreator_SubgraphAndOffsetDBData_ScalarDeletingDestructor(IBSTCreator<BSAnimationDBData>* object, uint32_t flags)
{
    object->IBSTCreator<BSAnimationDBData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1416174b0

// @f4 0x141617500
namespace f4m_141617500 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class BSAnimationDBData;

// src: RTTI (IBSTCreator<BSAnimationDBData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_141617500(unsigned int flags);
};

template <>
void* IBSTCreator<BSAnimationDBData>::FUN_141617500(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141617500

// @f4 0x141617550
namespace f4m_141617550 {
class BSAnimationDBData;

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

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<SubgraphAndOffsetDBData, BSAnimationDBData>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSAnimationDBData>* BSTDerivedCreator_SubgraphAndOffsetDBData_ScalarDeletingDestructor(IBSTCreator<BSAnimationDBData>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSAnimationDBData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_141617550

// @f4 0x1416175a0
namespace f4m_1416175a0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

struct Object1416175a0 {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object1416175a0* FUN_1416175a0(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object1416175a0* Object1416175a0::FUN_1416175a0(uint32_t flags)
{
    link = NULL;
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
}   // namespace f4m_1416175a0

// @f4 0x1416175f0
namespace f4m_1416175f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1416175f0(void* apArg1, int apArg2)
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
}   // namespace f4m_1416175f0

// @f4 0x141617650
namespace f4m_141617650 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_141617650(void* apArg1, int apArg2)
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
}   // namespace f4m_141617650

// @f4 0x1416176b0
namespace f4m_1416176b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1416176b0(void* apArg1, int apArg2)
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
}   // namespace f4m_1416176b0

// @f4 0x141617710
namespace f4m_141617710 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_141617710(void* apArg1, int apArg2)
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
}   // namespace f4m_141617710

// @f4 0x141617770
namespace f4m_141617770 {
// Releases the object held by a smart pointer and reports the release to the
// allocation tracker.  The tracker is bypassed while its state is 2.

extern "C" {
void FUN_141610550(void* ptr);
void FUN_141b0f450(void* tracker, void* state);
void FUN_141b0f2e0(void* tracker, void* ptr, void* tag);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
}

extern "C" long _InterlockedDecrement(volatile long* value);

struct RefCounted {
    long refCount;
};

struct ManagedPointer {
    RefCounted* object;

    ManagedPointer* FUN_141617770(unsigned int flags);
};

ManagedPointer* ManagedPointer::FUN_141617770(unsigned int flags) {
    RefCounted* object = this->object;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            FUN_141610550(object);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, object, 0);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_141617770

// @f4 0x141617810
namespace f4m_141617810 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Interned engine string.
struct BSFixedString
{
    const char* data;

    ~BSFixedString() { FUN_141b41e60(this); }
    static void FUN_141b41e60(BSFixedString* string) throw();
};

// Object holding a name after its first field.
struct NamedEntry
{
    void* owner;         // 0x00
    BSFixedString name;  // 0x08

    NamedEntry* FUN_141617810(uint32_t flags);
};

// Deleting destructor: releases the name and frees the object when asked to.
NamedEntry* NamedEntry::FUN_141617810(uint32_t flags)
{
    this->NamedEntry::~NamedEntry();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_141617810

// @f4 0x141617870
namespace f4m_141617870 {
// Scalar deleting destructor: destroys the object and, when bit 0 of a_flags is set, returns its memory to the
// pooled heap.

struct HeapPool
{
	void FUN_141b0f450(int32_t* a_initState);
	void FUN_141b0f2e0(void* a_memory, int32_t a_flags);
};

extern HeapPool DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct PooledObject
{
	void FUN_141616cf0();
	PooledObject* FUN_141617870(uint32_t a_flags);

	uint64_t unk00;  // 00
};

PooledObject* PooledObject::FUN_141617870(uint32_t a_flags)
{
	FUN_141616cf0();
	if (a_flags & 1) {
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
		DAT_1438cc980.FUN_141b0f2e0(this, 0);
	}
	return this;
}
}   // namespace f4m_141617870

// @f4 0x1416178d0
namespace f4m_1416178d0 {
struct MemoryManager;
struct AnimationClipDataSingleton
{
    AnimationClipDataSingleton* FUN_1416178d0(uint32_t deleteFlags);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_14160e390(AnimationClipDataSingleton* clipData);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

inline void FreeClipData(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}

AnimationClipDataSingleton* AnimationClipDataSingleton::FUN_1416178d0(uint32_t deleteFlags)
{
    FUN_14160e390(this);
    if (deleteFlags & 1)
        FreeClipData(this);
    return this;
}
}   // namespace f4m_1416178d0

// @f4 0x141617930
namespace f4m_141617930 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141610550(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141617930(void* apArg1, int apArg2)
{
    FUN_141610550(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
        }
    }
    return apArg1;
}
}   // namespace f4m_141617930

// @f4 0x141617990
namespace f4m_141617990 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_141617990(void* apArg1, int apArg2)
{
    FUN_141b41e60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
        }
    }
    return apArg1;
}
}   // namespace f4m_141617990

// @f4 0x1416179f0
namespace f4m_1416179f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141616dd0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1416179f0(void* apArg1, int apArg2)
{
    FUN_141616dd0(apArg1, apArg2);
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
}   // namespace f4m_1416179f0

// @f4 0x141617a50
namespace f4m_141617a50 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_142dbea98[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_1458d0770;
void* FUN_1414a5c20(void*);
void* FUN_14160eef0(void*, void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_141617a50(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142dbea98;
    if (DAT_1458d0770 != 0 && apArg1->m8 != 0)
    {
        FUN_14160eef0(DAT_1458d0770, &apArg1->m8);
    }
    FUN_1414a5c20(apArg1);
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
}   // namespace f4m_141617a50

// @f4 0x141617ad0
namespace f4m_141617ad0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* manager, int* state);
void FUN_140cfacb0(void* p);
void FUN_140cf5b80(void* p, void (*dtor)(void*), bool flag);
void FUN_141618190(void* p, bool flag);
void FUN_141b11250(void* p);
void FUN_141b10fc0(void* p);

class BSFixedString
{
public:
    ~BSFixedString();
    const char* data;
};

struct Holder_141617ad0
{
    BSFixedString name;        // 0x00
    char pad08[8];
    char list[0x28];           // 0x10
    char alloc[0x10];          // 0x38
    char base[0x10];           // 0x48

    void* FUN_141617ad0(uint32_t flags);
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
    }
};

void* Holder_141617ad0::FUN_141617ad0(uint32_t flags)
{
    FUN_141618190(alloc, true);
    FUN_141b10fc0(base);
    FUN_141b11250(alloc);
    FUN_140cf5b80(list, FUN_140cfacb0, true);
    name.~BSFixedString();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141617ad0

// @f4 0x141617b80
namespace f4m_141617b80 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 First;
    T2 Second;
};

class ScrapHeap;

// The scrap heap block of a BSTArray.
class BSScrapArrayAllocator
{
public:
    ScrapHeap* pHeap;
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(T&& amValue);
};

// src: PC_PDB_2019 0x141617b80
template <>
uint32_t BSTArray<BSTTuple<float, NiPoint3>, BSScrapArrayAllocator>::Add(BSTTuple<float, NiPoint3>&& amValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
    uint32_t uiIndex = AddUninitialized(kFunctor, capacity, sizeof(BSTTuple<float, NiPoint3>));
    new (static_cast<BSTTuple<float, NiPoint3>*>(data) + uiIndex) BSTTuple<float, NiPoint3>(std::move(amValue));
    return uiIndex;
}
}   // namespace f4m_141617b80

// @f4 0x141617bf0
namespace f4m_141617bf0 {
// The allocator of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* data;
    uint32_t capacity;
};

// One 0x14-byte element.
// src: reasoned name
struct ArrayElement
{
    int m_iField00;  // +0x00
    int m_iField04;  // +0x04
    int m_iField08;  // +0x08
    int m_iField0C;  // +0x0C
    int m_iField10;  // +0x10
};

// The array instance.
// src: reasoned name
struct ScrapArray
{
    char pad0[0x08];
    void* m_pData;              // +0x08
    unsigned int m_uiCapacity;  // +0x10
    char pad14[0x04];
    BSTArrayBase m_base;        // +0x18
};

// Appends a copy of the element and returns its index.
// src: reasoned name
uint32_t FUN_141617bf0(ScrapArray* self, const ArrayElement* src)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)self);
    uint32_t index = self->m_base.AddUninitialized(functor, self->m_uiCapacity, sizeof(ArrayElement));

    ArrayElement* element = (ArrayElement*)((char*)self->m_pData + index * sizeof(ArrayElement));
    if (element)
        *element = *src;
    return index;
}
}   // namespace f4m_141617bf0

// @f4 0x141617c70
namespace f4m_141617c70 {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class BoundAnimationData : public BSIntrusiveRefCounted {
};

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount> BoundAnimationDataPtr;

// BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BoundAnimationDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BoundAnimationDataPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BoundAnimationDataPtrArray::Add(const BoundAnimationDataPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BoundAnimationDataPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<BoundAnimationDataPtr*>(data)[index]) BoundAnimationDataPtr(item);
    }
    return index;
}
}   // namespace f4m_141617c70

// @f4 0x141617ce0
namespace f4m_141617ce0 {
struct BSTTupleFloatBSFixedString;  // BSTTuple<float,BSFixedString>
class ScrapHeap;

// BSTArray<BSTTuple<float,BSFixedString>, BSScrapArrayAllocator>
struct BSTTupleFloatBSFixedStringArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleFloatBSFixedStringArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<float,BSFixedString>) */);
}
}   // namespace f4m_141617ce0

// @f4 0x141617d20
namespace f4m_141617d20 {
struct BSTTupleFloatNiPoint3;  // BSTTuple<float,NiPoint3>
class ScrapHeap;

// BSTArray<BSTTuple<float,NiPoint3>, BSScrapArrayAllocator>
struct BSTTupleFloatNiPoint3ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleFloatNiPoint3ArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<float,NiPoint3>) */);
}
}   // namespace f4m_141617d20

// @f4 0x141617d60
namespace f4m_141617d60 {
struct BSTTupleFloatNiQuaternion;  // BSTTuple<float,NiQuaternion>
class ScrapHeap;

// BSTArray<BSTTuple<float,NiQuaternion>, BSScrapArrayAllocator>
struct BSTTupleFloatNiQuaternionArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleFloatNiQuaternionArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 20  /* sizeof(BSTTuple<float,NiQuaternion>) */);
}
}   // namespace f4m_141617d60

// @f4 0x141617da0
namespace f4m_141617da0 {
struct Anonymous_namespace_AnimBoundDataTemp;  // `anonymous_namespace'::AnimBoundDataTemp
class ScrapHeap;

// BSTArray<`anonymous_namespace'::AnimBoundDataTemp, BSScrapArrayAllocator>
struct Anonymous_namespace_AnimBoundDataTempArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_AnimBoundDataTempArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 112  /* sizeof(`anonymous_namespace'::AnimBoundDataTemp) */);
}
}   // namespace f4m_141617da0

// @f4 0x141617de0
namespace f4m_141617de0 {
struct BSTSmartPointerBoundAnimationDataBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBoundAnimationDataBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBoundAnimationDataBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_141617de0

// @f4 0x141617e20
namespace f4m_141617e20 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141617e20(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141617e20

// @f4 0x141617e70
namespace f4m_141617e70 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct TableEntry
{
    const void* key;
    void* value;
    TableEntry* next;
};

void* FUN_141617e70(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, sizeof(TableEntry) * count, 0, false);
}
}   // namespace f4m_141617e70

// @f4 0x141617ec0
namespace f4m_141617ec0 {
struct MemoryManager;
struct ContainerAllocator;
struct TableEntry
{
    uint64_t key;
    void* value;
    TableEntry* next;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

TableEntry* FUN_141617ec0(ContainerAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<TableEntry*>(FUN_141b0efd0(&DAT_1438cc980, count * sizeof(TableEntry), 0, false));
}
}   // namespace f4m_141617ec0

// @f4 0x141617f10
namespace f4m_141617f10 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141617f10(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141617f10

// @f4 0x141617f60
namespace f4m_141617f60 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141617f60(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141617f60
