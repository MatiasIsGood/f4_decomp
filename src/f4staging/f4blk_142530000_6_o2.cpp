// src/f4staging/f4blk_142530000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x142536020
namespace f4m_142536020 {
// src: PDB 1.10.155  BSPathingStreamWrite_vtbl (first five slots)
struct BSPathingStreamWrite {
    virtual void DoWrite(const void* value) = 0;
    virtual void DoWrite_2(float value) = 0;
    virtual void DoWrite_3(uint64_t value) = 0;
    virtual void DoWrite_4(int64_t value) = 0;
    virtual void DoWrite_5(uint32_t count) = 0;
};

// src: PDB 1.10.155  MovementMessageWarpToLocation_vtbl (first four slots)
struct MovementMessageWarpToLocation {
    virtual void Destroy() = 0;
    virtual uint32_t GetMessageType() = 0;
    virtual uint32_t GetType() = 0;
    virtual void Write(BSPathingStreamWrite* stream) = 0;
};

struct MovementMessageWarpToLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// BSPathingStreamWrite::Write<BSTArray<MovementMessageWarpToLocation,BSTArrayHeapAllocator> >
// src: PDB 1.10.155
char FUN_142536020(BSPathingStreamWrite* self, const MovementMessageWarpToLocationArray* arVal) {
    uint64_t iSize = arVal->size;
    self->DoWrite_5((uint32_t)iSize);
    if ((uint32_t)iSize != 0) {
        uint64_t offset = 0;
        do {
            MovementMessageWarpToLocation* elem =
                (MovementMessageWarpToLocation*)((char*)arVal->data + offset);
            elem->Write(self);
            offset += 80;
            --iSize;
        } while (iSize != 0);
    }
    return 1;
}
}   // namespace f4m_142536020

// @f4 0x142536080
namespace f4m_142536080 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_143032e98[];
extern const void* const DAT_143032eb8[];

struct FixedString142536080 {
    const char* data;
};

struct FactoryManager142536080 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager142536080* FUN_140f2f870();
// Register a creator under a name.
void FUN_140f3bc90(void* factories, const FixedString142536080& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator142536080 {
    const void* const* vftable;

    AutoRegisterCreator142536080* FUN_142536080(const FixedString142536080& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator142536080* AutoRegisterCreator142536080::FUN_142536080(const FixedString142536080& name)
{
    vftable = DAT_143032e98;
    void* self = this;
    FUN_140f3bc90(FUN_140f2f870()->factories, name, self);
    vftable = DAT_143032eb8;
    return this;
}
}   // namespace f4m_142536080

// @f4 0x1425360d0
namespace f4m_1425360d0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToMultiple, MovementMessage>,
// BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>
extern const void* const DAT_143032e98;

class BSFixedString;

void* FUN_140f2f870();
void FUN_140f3bc90(void* creators, const BSFixedString* name, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToMultiple, MovementMessage>, ...> (constructor):
// registers the creator under its name with the pathing factory manager.
const void** AutoRegisterFactory_MovementMessageWarpToMultiple(const void** creator, const BSFixedString* name)
{
    *creator = &DAT_143032e98;
    const void* self = creator;
    FUN_140f3bc90(static_cast<char*>(FUN_140f2f870()) + 8, name, &self);
    return creator;
}
}   // namespace f4m_1425360d0

// @f4 0x142536120
namespace f4m_142536120 {
extern const uint8_t DAT_143032e98;
extern const uint8_t DAT_143032ed8;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* FUN_140f2f870();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140f3b270(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_140f3ba80(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_142536120(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_143032e98;
    FactoryManager* manager = &FUN_140f2f870()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140f3b270(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_140f3ba80(manager);
    }
    factory->vtable = &DAT_143032ed8;
    return factory;
}
}   // namespace f4m_142536120

// @f4 0x1425361e0
namespace f4m_1425361e0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1425361e0: construct the array allocator and base, then return it.
void* FUN_1425361e0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1425361e0

// @f4 0x142536240
namespace f4m_142536240 {
class Element_142536240
{
public:
    virtual ~Element_142536240();

    char data[0x48];
};

struct Array_142536240
{
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10
};

void FUN_141b10fc0(BSTArrayBase* base);                 // BSTArrayBase destructor (see BSTArray.h)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator destructor (see BSTArray.h)

void FUN_142536240(Array_142536240* array)
{
    Element_142536240* data = (Element_142536240*)array->allocator.data;
    if (data)
    {
        uint32_t count = array->base.size;
        if (count)
        {
            Element_142536240* p = data;
            for (uint64_t n = count; n; --n)
            {
                p->~Element_142536240();
                ++p;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}
}   // namespace f4m_142536240

// @f4 0x1425362d0
namespace f4m_1425362d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1425362d0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_1425362d0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425362d0

// @f4 0x142536320
namespace f4m_142536320 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142536320(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_142536320(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142536320

// @f4 0x142536370
namespace f4m_142536370 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142536370(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_142536370(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142536370

// @f4 0x1425363c0
namespace f4m_1425363c0 {
class MovementMessage;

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
//   BSTDerivedCreator<MovementMessageWarpToMultiple, MovementMessage>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* BSTDerivedCreator_MovementMessageWarpToMultiple_MovementMessage_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* object, uint32_t flags)
{
    object->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1425363c0

// @f4 0x142536410
namespace f4m_142536410 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143032e38[];
void FUN_142536240(void* ptr);
void FUN_1425540c0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142536410(void** self, uint32_t flags) {
    self[0] = DAT_143032e38;
    FUN_142536240(reinterpret_cast<uint8_t*>(self) + 16);
    FUN_1425540c0(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142536410

// @f4 0x142536480
namespace f4m_142536480 {
struct MovementMessageWarpToLocation;  // MovementMessageWarpToLocation

// BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator>
struct MovementMessageWarpToLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t MovementMessageWarpToLocationArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 80  /* sizeof(MovementMessageWarpToLocation) */);
}
}   // namespace f4m_142536480

// @f4 0x1425364c0
namespace f4m_1425364c0 {
// Clears an array of 0x50-byte polymorphic elements: destroys each element in place and, when asked to, frees the
// array's block.

class ArrayElement50
{
public:
	virtual ~ArrayElement50();

	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
};

struct ElementArray50
{
	void FUN_1425364c0(bool a_freeMemory);

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

void ElementArray50::FUN_1425364c0(bool a_freeMemory)
{
	ArrayElement50* element = static_cast<ArrayElement50*>(allocator.data);
	if (!element)
		return;
	uint32_t count = base.size;
	for (uint32_t i = 0; i < count; ++i) {
		element->~ArrayElement50();
		++element;
	}
	if (a_freeMemory)
		allocator.Deallocate();
	base.size = 0;
}
}   // namespace f4m_1425364c0

// @f4 0x142536530
namespace f4m_142536530 {
// MovementMessageWarpToLocation (80 bytes)
struct MovementMessageWarpToLocation {
    // MovementMessageWarpToLocation::MovementMessageWarpToLocation  // src: modding community (Buffout 4 PDB)
    void FUN_142535720();

    uint8_t bytes[80];
};

// BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator>
struct MovementMessageWarpToLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void MovementMessageWarpToLocationArray::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    MovementMessageWarpToLocation* item = &static_cast<MovementMessageWarpToLocation*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->FUN_142535720();
        }
        ++item;
    }
}
}   // namespace f4m_142536530

// @f4 0x142536600
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
namespace f4m_142536600 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
class MovementMessage {
public:
    virtual ~MovementMessage();
};
#endif

void FUN_142536600(void*, MovementMessage* product)
{
    delete product;
}
}   // namespace f4m_142536600
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x142536620
namespace f4m_142536620 {
struct Element_142536620
{
    virtual void unk00(int flags);

    uint8_t unk08[0x48];
};

struct ElementArray_142536620
{
    Element_142536620* elements;
};

void FUN_142536620(ElementArray_142536620* array, uint32_t start, uint32_t count)
{
    Element_142536620* element = &array->elements[start];
    for (uint32_t i = 0; i < count; ++i)
    {
        element->unk00(0);
        ++element;
    }
}
}   // namespace f4m_142536620

// @f4 0x142536660
namespace f4m_142536660 {
extern "C" void FUN_1425366f0(void* self, uint32_t count);

struct Cls_142536660 {
    void* vtable;
};

struct Elem_142536660 {
    void* vtable;
};

struct Arr_142536660 {
    Elem_142536660* data;
};

extern "C" bool FUN_142536660(Cls_142536660* self, Arr_142536660* arr)
{
    uint32_t count;
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(Cls_142536660*, uint32_t*)>(vtbl[4])(self, &count);
    FUN_1425366f0(arr, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            Elem_142536660* elem = reinterpret_cast<Elem_142536660*>(
                reinterpret_cast<uint8_t*>(arr->data) + static_cast<uint64_t>(i) * 0x50);
            void** evtbl = *reinterpret_cast<void***>(elem);
            reinterpret_cast<void(*)(Elem_142536660*, Cls_142536660*)>(evtbl[4])(elem, self);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_142536660

// @f4 0x1425366d0
namespace f4m_1425366d0 {
struct Visitor_1425366d0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Visit(void* object);
};

// Lets the visitor it is given visit the object (the visitor's virtual function 4) and answers true.
bool FUN_1425366d0(void* object, Visitor_1425366d0* visitor)
{
    visitor->Visit(object);
    return true;
}
}   // namespace f4m_1425366d0

// @f4 0x1425366f0
namespace f4m_1425366f0 {
extern "C" {
bool __fastcall FUN_141b10ff0(void*, uint32_t, uint32_t);
bool __fastcall FUN_141b11070(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall FUN_142536530(void*, uint32_t, uint32_t);
void __fastcall FUN_142536620(void*, uint32_t, uint32_t);
}

typedef void (*ElemDtorFn)(void*, uint32_t);
struct ArrElem {
    void** vtbl;
    uint8_t rest[0x48];
    __forceinline ~ArrElem() {
        ((ElemDtorFn)vtbl[0])(this, 0);
    }
};

struct ArrAlloc {
    ArrElem* data;
    uint32_t capacity;
    uint32_t pad;
};

struct DynArray : public ArrAlloc {
    uint32_t size;

    __forceinline void Clear() {
        if (data) {
            ArrElem* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~ArrElem();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // Resizes the array, allocating/reallocating and constructing or destructing elements.
    // src: PC_PDB_2019 0x1425366f0
    bool FUN_1425366f0(uint32_t newSize);
};

bool DynArray::FUN_1425366f0(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b10ff0(this, newSize, sizeof(ArrElem));
        } else {
            ok = FUN_141b11070(this, newSize, size, 0, 0, sizeof(ArrElem));
        }
        if (ok) {
            FUN_142536530(this, size, newSize - size);
        }
    } else if (newSize < size) {
        FUN_142536620(this, newSize, size - newSize);
    } else {
        FUN_142536530(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_1425366f0

// @f4 0x1425367e0
namespace f4m_1425367e0 {
// One element of the array.  src: reasoned name
struct Element;

struct ElementVtbl {
    void* pad000[3];                                // +0x00 .. +0x17
    void (*apply)(Element* self, void* owner);      // +0x18
};

struct Element {
    ElementVtbl* vtable;
};

// Owner of the elements.  src: reasoned name
struct Owner;

struct OwnerVtbl {
    void* pad000[4];                                    // +0x00 .. +0x1f
    void (*reserve)(Owner* self, uint32_t count);       // +0x20
};

struct Owner {
    OwnerVtbl* vtable;
};

// 0x50-byte element array.  src: reasoned name
struct ElementArray {
    void* data;         // +0
    char pad008[8];
    uint32_t count;     // +0x10
    uint32_t pad014;
};

// Applies every element of the array.  src: reasoned name
bool FUN_1425367e0(Owner* self, ElementArray* array)
{
    uint32_t count = array->count;
    self->vtable->reserve(self, count);

    if (count) {
        uint64_t offset = 0;
        uint64_t remaining = count;
        do {
            Element* element = (Element*)((char*)array->data + offset);
            element->vtable->apply(element, self);
            offset += 0x50;
        } while (--remaining);
    }
    return true;
}
}   // namespace f4m_1425367e0

// @f4 0x142536840
namespace f4m_142536840 {
struct Visitor_142536840 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Visit(void* object);
};

// Lets the visitor it is given visit the object (the visitor's virtual function 3) and answers true.
bool FUN_142536840(void* object, Visitor_142536840* visitor)
{
    visitor->Visit(object);
    return true;
}
}   // namespace f4m_142536840

// @f4 0x142536860
namespace f4m_142536860 {
extern void* DAT_143032f18[];

void** FUN_142536860(void** apThis)
{
	*reinterpret_cast<unsigned int*>(apThis + 1) = 0;
	*apThis = DAT_143032f18;
	return apThis;
}
}   // namespace f4m_142536860

// @f4 0x142536880
namespace f4m_142536880 {
extern char DAT_143032f18;
void FUN_1425540c0(void *object);

void FUN_142536880(void *object) {
  *reinterpret_cast<char **>(object) = &DAT_143032f18;
  FUN_1425540c0(object);
}
}   // namespace f4m_142536880

// @f4 0x1425368a0
namespace f4m_1425368a0 {
extern int DAT_146594a98;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1425368a0()
{
    if (DAT_146594a98 == 0)
    {
        FUN_141b10470(&DAT_146594a98, "MovementMessageBlocked", 0, 0);
    }
    return DAT_146594a98;
}
}   // namespace f4m_1425368a0

// @f4 0x1425368e0
namespace f4m_1425368e0 {
extern int DAT_146594a98;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1425368e0()
{
    if (DAT_146594a98 == 0)
    {
        FUN_141b10470(&DAT_146594a98, "MovementMessageBlocked", 0, 0);
    }
    return DAT_146594a98;
}
}   // namespace f4m_1425368e0

// @f4 0x142536920
namespace f4m_142536920 {
class MovementMessageBlocked;

void FUN_142536920(MovementMessageBlocked*)
{
}
}   // namespace f4m_142536920

// @f4 0x142536930
namespace f4m_142536930 {
class MovementMessageBlocked;

void FUN_142536930(MovementMessageBlocked*)
{
}
}   // namespace f4m_142536930

// @f4 0x142536940
namespace f4m_142536940 {
class MovementMessageBlocked;

void FUN_142536940(MovementMessageBlocked*)
{
}
}   // namespace f4m_142536940

// @f4 0x142536950
namespace f4m_142536950 {
struct FUN_142536950_Registrar {
    void** vtable;
};

struct FUN_142536950_Manager {
    uint8_t base[8];
    uint8_t factories[1];
};

FUN_142536950_Manager* FUN_140f2f870();
void FUN_140f3bc90(void* factories, uint64_t id, FUN_142536950_Registrar** creator);

extern void* DAT_143032f78[];
extern void* DAT_143032f98[];

// Constructor: registers this creator with the factory manager under the given id, then installs the final vtable.
FUN_142536950_Registrar* FUN_142536950(FUN_142536950_Registrar* self, uint64_t id)
{
    FUN_142536950_Registrar* creator = self;
    self->vtable = DAT_143032f78;
    FUN_140f3bc90(FUN_140f2f870()->factories, id, &creator);
    self->vtable = DAT_143032f98;
    return self;
}
}   // namespace f4m_142536950

// @f4 0x1425369a0
namespace f4m_1425369a0 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageBlocked;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140f3bc90(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f2f870();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementMessageBlocked, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    FUN_140f2f870()->creators.FUN_140f3bc90(key, creator);
}
}   // namespace f4m_1425369a0

// @f4 0x1425369f0
namespace f4m_1425369f0 {
extern const uint8_t DAT_143032f78;
extern const uint8_t DAT_143032fb8;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* FUN_140f2f870();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140f3b270(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_140f3ba80(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_1425369f0(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_143032f78;
    FactoryManager* manager = &FUN_140f2f870()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140f3b270(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_140f3ba80(manager);
    }
    factory->vtable = &DAT_143032fb8;
    return factory;
}
}   // namespace f4m_1425369f0

// @f4 0x142536b00
namespace f4m_142536b00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142536b00(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_142536b00(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142536b00

// @f4 0x142536b50
namespace f4m_142536b50 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142536b50(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_142536b50(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142536b50

// @f4 0x142536ba0
namespace f4m_142536ba0 {
extern "C" void FUN_141b0f450(void *pool, int *state);
extern "C" void FUN_141b0f2e0(void *pool, void *item, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];
extern "C" char DAT_142d484d8;

struct CreatorStub
{
    // src: RTTI vtable ??_7?$IBSTCreator@VMovementMessage@@@@6B@ - restores the creator vtable, then frees the
    // block through the shared pool when the low bit of the flag asks for it.
    void *Destroy(unsigned char flag);
};

void *CreatorStub::Destroy(unsigned char flag)
{
    *(void **)this = &DAT_142d484d8;

    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }

    return this;
}
}   // namespace f4m_142536ba0

// @f4 0x142536bf0
namespace f4m_142536bf0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142536bf0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_142536bf0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142536bf0

// @f4 0x142536c40
namespace f4m_142536c40 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1425540c0(void* object);

// src: RTTI (MovementMessageBlocked, vtable slot 0 is its scalar deleting destructor)
class MovementMessageBlocked
{
public:
	virtual ~MovementMessageBlocked() { FUN_1425540c0(this); }

	void* FUN_142536c40(unsigned int flags);
};

void* MovementMessageBlocked::FUN_142536c40(unsigned int flags)
{
	this->MovementMessageBlocked::~MovementMessageBlocked();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142536c40

// @f4 0x142536ca0
namespace f4m_142536ca0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143032f18[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

void* FUN_142536ca0(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_143032f18;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_142536ca0

// @f4 0x142536d00
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
namespace f4m_142536d00 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
class MovementMessage {
public:
    virtual ~MovementMessage();
};
#endif

void FUN_142536d00(void*, MovementMessage* product)
{
    delete product;
}
}   // namespace f4m_142536d00
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x142536d20
namespace f4m_142536d20 {
// Clears the first 32-bit field and the 20 bytes at +0x7C (two 64-bit values and a 32-bit value); returns the object.
char* FUN_142536d20(char* object)
{
    *reinterpret_cast<uint32_t*>(object) = 0;
    *reinterpret_cast<uint64_t*>(object + 0x7C) = 0;
    *reinterpret_cast<uint64_t*>(object + 0x84) = 0;
    *reinterpret_cast<uint32_t*>(object + 0x8C) = 0;
    return object;
}
}   // namespace f4m_142536d20

// @f4 0x142536d40
namespace f4m_142536d40 {
// Does nothing (an empty override or callback).
void FUN_142536d40()
{
}
}   // namespace f4m_142536d40

// @f4 0x142536d50
namespace f4m_142536d50 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct Cls_142536d50 {
    uint32_t f00;
    uint8_t unk04[0x78];
    uint32_t f7c;
    uint32_t f80;
    uint32_t f84;
    uint32_t f88;
    uint32_t f8c;
};

extern "C" Cls_142536d50* FUN_142536d50(Cls_142536d50* dst, Cls_142536d50* src)
{
    dst->f00 = src->f00;
    dst->f7c = src->f7c;
    dst->f80 = src->f80;
    dst->f84 = src->f84;
    dst->f88 = src->f88;
    dst->f8c = src->f8c;
    memcpy_s(&dst->f00 + 1, 0x78, &src->f00 + 1, 0x78);
    return dst;
}
}   // namespace f4m_142536d50

// @f4 0x142536dc0
namespace f4m_142536dc0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct Cls_142536d50 {
    uint32_t f00;
    uint8_t unk04[0x78];
    uint32_t f7c;
    uint32_t f80;
    uint32_t f84;
    uint32_t f88;
    uint32_t f8c;
};

extern "C" Cls_142536d50* FUN_142536dc0(Cls_142536d50* dst, Cls_142536d50* src)
{
    dst->f00 = src->f00;
    dst->f7c = src->f7c;
    dst->f80 = src->f80;
    dst->f84 = src->f84;
    dst->f88 = src->f88;
    dst->f8c = src->f8c;
    memcpy_s(&dst->f00 + 1, 0x78, &src->f00 + 1, 0x78);
    return dst;
}
}   // namespace f4m_142536dc0

// @f4 0x142536e30
namespace f4m_142536e30 {
struct IdleResultMovementData {
    NiPoint3 p0; float pad0;
    NiPoint3 p1; float pad1;
    NiPoint3 p2; float pad2;
    NiPoint3 p3; float pad3;
    NiPoint3 p4; float pad4;
    NiPoint3 p5; float pad5;
    char pad6[0xa0 - 0x60];
    uint32_t fTotalTime;
    float fStartTime;
    float fEndTime;
    float fStartRotTime;
    float fEndRotTime;
};
class MovementCorrection {
public:
    void SetupCorrectionTargetPosVelAndIdle(const IdleResultMovementData& arAnimData, const NiPoint3& arTargetLocation, const NiPoint3& arTargetOrientation, const NiPoint3& arTargetVelocity, const NiPoint3& arTargetRotSpeed);
    uint32_t eCorrectionType;
    NiPoint3 Parameters[10];
    float fCorrectionStartTime;
    float fCorrectionEndTime;
    float fCorrectionStartRotateTime;
    float fCorrectionEndRotateTime;
    uint32_t fTotalTime;
};

void MovementCorrection::SetupCorrectionTargetPosVelAndIdle(const IdleResultMovementData& arAnimData, const NiPoint3& arTargetLocation, const NiPoint3& arTargetOrientation, const NiPoint3& arTargetVelocity, const NiPoint3& arTargetRotSpeed) {
    Parameters[0] = arTargetLocation;
    Parameters[1] = arTargetOrientation;
    Parameters[2] = arTargetVelocity;
    Parameters[3] = arAnimData.p0;
    Parameters[4] = arAnimData.p1;
    Parameters[5] = arAnimData.p2;
    Parameters[6] = arAnimData.p3;
    Parameters[7] = arTargetRotSpeed;
    Parameters[8] = arAnimData.p4;
    Parameters[9] = arAnimData.p5;
    fCorrectionStartTime = arAnimData.fStartTime;
    fCorrectionEndTime = arAnimData.fEndTime;
    fCorrectionStartRotateTime = arAnimData.fStartRotTime;
    fCorrectionEndRotateTime = arAnimData.fEndRotTime;
    uint32_t t = arAnimData.fTotalTime;
    eCorrectionType = 1;
    fTotalTime = t;
}
}   // namespace f4m_142536e30

// @f4 0x142536f60
namespace f4m_142536f60 {
// Three-component float vector (NiPoint3).
struct Point3
{
    float x;
    float y;
    float z;
};

// Rotation stored as a quaternion.
struct Quaternion
{
    float w;
    float x;
    float y;
    float z;
};

// Source transform: two points, a scale and a rotation.
struct SourceTransform
{
    Point3 origin;          // 0x00
    float pad0c;
    Point3 direction;       // 0x10
    uint8_t pad1c[0x84];
    float scale;            // 0xa0
    Quaternion rotation;    // 0xa4
};

// A typed shape record built from a source transform and two endpoints.
struct ShapeRecord
{
    uint32_t type;
    Point3 start;           // 0x04
    Point3 end;             // 0x10
    uint8_t pad1c[0xc];
    Point3 origin;          // 0x28
    Point3 direction;       // 0x34
    uint8_t pad40[0x3c];
    Quaternion rotation;    // 0x7c
    float scale;            // 0x8c
};

// Fills the record as a type-2 shape between start and end.
void FUN_142536f60(ShapeRecord* record, const SourceTransform* source, const Point3* start, const Point3* end)
{
    record->start = *start;
    record->end = *end;
    record->origin = source->origin;
    record->direction = source->direction;
    record->rotation = source->rotation;
    record->scale = source->scale;
    record->type = 2;
}
}   // namespace f4m_142536f60
