// src/f4staging/f4blk_140790000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"
#include <float.h>
#include <atomic>

// @f4 0x140794220
namespace f4m_140794220 {
extern "C" void FUN_142503970(void* elem, void* dst);

uint8_t FUN_140794220(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            FUN_142503970(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 80;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_140794220

// @f4 0x140794280
namespace f4m_140794280 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d00b80[];
extern const void* const DAT_142d00ba0[];

struct FixedString140794280 {
    const char* data;
};

struct FactoryManager140794280 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager140794280* FUN_14028a410();
// Register a creator under a name.
void FUN_14028ab10(void* factories, const FixedString140794280& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator140794280 {
    const void* const* vftable;

    AutoRegisterCreator140794280* FUN_140794280(const FixedString140794280& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator140794280* AutoRegisterCreator140794280::FUN_140794280(const FixedString140794280& name)
{
    vftable = DAT_142d00b80;
    void* self = this;
    FUN_14028ab10(FUN_14028a410()->factories, name, self);
    vftable = DAT_142d00ba0;
    return this;
}
}   // namespace f4m_140794280

// @f4 0x1407942d0
namespace f4m_1407942d0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestFlyHover;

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
    bool FUN_14028ab10(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_14028a410();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    FUN_14028a410()->creators.FUN_14028ab10(key, creator);
}
}   // namespace f4m_1407942d0

// @f4 0x140794320
namespace f4m_140794320 {
extern const uint8_t DAT_142d00b80;
extern const uint8_t DAT_142d00bc0;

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

FactoryInstance* FUN_14028a410();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140288f90(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_14028a6d0(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_140794320(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d00b80;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d00bc0;
    return factory;
}
}   // namespace f4m_140794320

// @f4 0x1407943e0
namespace f4m_1407943e0 {
// One element of the copied array; only its size matters here (0x50 bytes).
struct ArrayElement {
    uint8_t data[0x50];
};

// The engine's array of ArrayElement: the shared heap allocator followed by the
// shared element count.  The allocator is at offset 0, the count at 0x10.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    // Empty arrays hand out a null pair, so one size test builds both ends.
    ArrayElement* begin() const {
        return base.size == 0 ? 0 : static_cast<ArrayElement*>(allocator.data);
    }
    ArrayElement* end() const {
        return base.size == 0 ? 0 : static_cast<ArrayElement*>(allocator.data) + base.size;
    }
};

// Constructors the shared header does not declare yet.  src: PDB 1.10.155
extern void FUN_141b10fd0(BSTArrayHeapAllocator* self);
extern void FUN_141b10d00(BSTArrayBase* self);
// BSTArrayBase::InitialReserve, called by placeholder until the header declares it.
extern void FUN_141b10d50(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& functor,
                          uint32_t count, uint32_t itemSize);
// Appends a copy of one element to the array.
extern void FUN_140794940(ElementArray* self, ArrayElement& item);

ElementArray* FUN_1407943e0(ElementArray* self, const ElementArray* src) {
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->allocator);
    FUN_141b10d50(&self->base, functor, src->base.size, sizeof(ArrayElement));
    for (ArrayElement& element : *src) {
        FUN_140794940(self, element);
    }
    return self;
}
}   // namespace f4m_1407943e0

// @f4 0x140794480
namespace f4m_140794480 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140794480(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140794480

// @f4 0x1407944c0
namespace f4m_1407944c0 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x30];
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	Member10_Arg1 k10;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
};

struct Member10_Object
{
	char data[0x30];
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	Member10_Object k10;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
};

void FUN_142488de0(void*, void*);

Object* FUN_1407944c0(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	FUN_142488de0(&apThis->k10, &apArg1->k10);
	apThis->u40 = apArg1->u40;
	apThis->u44 = apArg1->u44;
	apThis->u48 = apArg1->u48;
	return apThis;
}
}   // namespace f4m_1407944c0

// @f4 0x140794520
namespace f4m_140794520 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

// Position with a squared-distance bound, an embedded record, and two more bounds.
struct BoundedPosition140794520 {
    NiPoint3 position;
    float maxDistance;
    uint8_t record[0x2b]; // built by its own constructor
    bool resolved;
    float unknown3C;
    float maxRange;
    float maxHeight;
    float unknown48;
};

extern NiPoint3 DAT_145c08da0; // the zero point

void FUN_142488da0(void* record);

// src: reasoned name (constructor: zero position, every bound at FLT_MAX)
BoundedPosition140794520* FUN_140794520(BoundedPosition140794520* object)
{
    object->position = DAT_145c08da0;
    object->maxDistance = FLT_MAX;
    FUN_142488da0(object->record);
    object->maxRange = FLT_MAX;
    object->maxHeight = FLT_MAX;
    object->unknown48 = 0.0f;
    object->resolved = false;
    return object;
}
}   // namespace f4m_140794520

// @f4 0x1407945b0
namespace f4m_1407945b0 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class Member_FUN_1424891c0
{
public:
    ~Member_FUN_1424891c0() throw();
    char storage[0x40];
};

struct Element_1407945b0
{
    ~Element_1407945b0() throw() {}
    char head[0x10];
    Member_FUN_1424891c0 member;
};

class Array_1407945b0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~Array_1407945b0() throw();
};

Array_1407945b0::~Array_1407945b0() throw()
{
    Element_1407945b0* elems = (Element_1407945b0*)data;
    if (elems)
    {
        uint32_t n = size;
        if (n != 0)
        {
            for (uint64_t i = n; i > 0; --i)
            {
                elems->~Element_1407945b0();
                ++elems;
            }
        }
        Deallocate();
        size = 0;
    }
}
}   // namespace f4m_1407945b0

// @f4 0x140794650
namespace f4m_140794650 {
// FUN_140794650: runs FUN_1407945b0 on its part at +0x170, then FUN_14077b5a0 on itself.
// src: reasoned (name unknown)
struct Inner_140794650 {
    uint64_t unk00;  // 00

    void FUN_1407945b0();
};

struct Object_140794650 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    Inner_140794650 part;  // 170

    void FUN_14077b5a0();
    void FUN_140794650();
};

void Object_140794650::FUN_140794650()
{
    part.FUN_1407945b0();
    FUN_14077b5a0();
}
}   // namespace f4m_140794650

// @f4 0x140794680
namespace f4m_140794680 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x30];
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	Member10_Arg1 k10;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
};

struct Member10_Object
{
	char data[0x30];
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	Member10_Object k10;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
};

void FUN_1424891f0(void*, void*);

Object* FUN_140794680(Object* apThis, Arg1* apArg1)
{
	FUN_1424891f0(&apThis->k10, &apArg1->k10);
	apThis->u40 = apArg1->u40;
	apThis->u44 = apArg1->u44;
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u48 = apArg1->u48;
	return apThis;
}
}   // namespace f4m_140794680

// @f4 0x140794730
namespace f4m_140794730 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140794730(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140794730

// @f4 0x140794780
namespace f4m_140794780 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140794780(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140794780

// @f4 0x1407947d0
namespace f4m_1407947d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1407947d0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1407947d0

// @f4 0x140794820
namespace f4m_140794820 {
class BSPathingRequest;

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
//   BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestFlyHover_BSPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* object, uint32_t flags)
{
    object->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140794820

// @f4 0x140794870
namespace f4m_140794870 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424891c0(void*);

void* FUN_140794870(void* apArg1, int apArg2)
{
    FUN_1424891c0((char*)apArg1 + 0x10);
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
}   // namespace f4m_140794870

// @f4 0x1407948d0
namespace f4m_1407948d0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

class Member_FUN_1407945b0
{
public:
    ~Member_FUN_1407945b0() throw();

    char data[0x10];
};

class Base_FUN_14077b5a0
{
public:
    ~Base_FUN_14077b5a0() throw();

    char pad000[0x170];
};

class Owner_1407948d0 : public Base_FUN_14077b5a0
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    void* FUN_1407948d0(uint32_t flags);

    Member_FUN_1407945b0 member;    // 0x170
};

void* Owner_1407948d0::FUN_1407948d0(uint32_t flags)
{
    this->Owner_1407948d0::~Owner_1407948d0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1407948d0

// @f4 0x140794a10
namespace f4m_140794a10 {
struct BSPathingGoal;  // BSPathingGoal

// BSTArray<BSPathingGoal, BSTArrayHeapAllocator>
struct BSPathingGoalArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingGoalArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 80  /* sizeof(BSPathingGoal) */);
}
}   // namespace f4m_140794a10

// @f4 0x140794a50
namespace f4m_140794a50 {
extern "C" void FUN_1424891c0(void* member);

struct _140794a50_Elem {
    uint8_t pad00[0x10];
    uint8_t member[0x40];
    ~_140794a50_Elem() { FUN_1424891c0(member); }
};

struct _ElementArray_140794a50 : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(_140794a50_Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_140794a50_Elem();
            ++p;
        }
    }

    void ClearElements_140794a50(bool dealloc);
};

// Destroys all array elements via FUN_1424891c0 and optionally frees the buffer.
// src: reasoned name
void _ElementArray_140794a50::ClearElements_140794a50(bool dealloc) {
    if (data) {
        if (size) {
            DestroyItems((_140794a50_Elem*)data, size);
        }
        if (dealloc) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140794a50

// @f4 0x140794b50
namespace f4m_140794b50 {
class MemoryManager;
class PathingRequestFlyHover;
class BSPathingRequest;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern PathingRequestFlyHover* FUN_140793ca0(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator();
    virtual PathingRequestFlyHover* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
PathingRequestFlyHover* BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x188;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_140793ca0(storage);
    }
    return nullptr;
}
}   // namespace f4m_140794b50

// @f4 0x140794ba0
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_140794ba0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_140794ba0(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_140794ba0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140794bc0
namespace f4m_140794bc0 {
struct PathLocation;
extern void FUN_1424891c0(PathLocation* location);

struct PathLocation {
    float position[3];
    unsigned char locationData[36];
    ~PathLocation() { FUN_1424891c0(this); }
};

class BSPathingGoal {
    unsigned char goalData[16];
    PathLocation location;
    unsigned char remainingData[16];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x140794bc0
void BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    BSPathingGoal* first = static_cast<BSPathingGoal*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~BSPathingGoal();
}
}   // namespace f4m_140794bc0

// @f4 0x140794c00
namespace f4m_140794c00 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_140794c00(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140794c00(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 80);
}
}   // namespace f4m_140794c00

// @f4 0x140794c50
namespace f4m_140794c50 {
// The object that reports the entry count.  src: reasoned name
struct CountSource {
    virtual void slot0();                     // +0x00
    virtual void slot1();                     // +0x08
    virtual void slot2();                     // +0x10
    virtual void slot3();                     // +0x18
    virtual void GetCount(uint32_t* pCount);  // +0x20
};

// One 0x50-byte entry.  src: reasoned name
struct Entry {
    uint8_t m_auData[0x50];
};

// The entry array: the data block at +0x00.  src: reasoned name
struct EntryArray {
    Entry* m_pData;   // +0x00
};

// Prepares the array for the requested entry count.  src: traced callee
extern "C" void FUN_140794d20(EntryArray* pArray, uint32_t uiCount);
// Builds one entry.  src: traced callee
extern "C" void FUN_142503a00(Entry* pEntry, CountSource* pSource);

// Rebuilds every entry from the source.  src: reasoned name
bool FUN_140794c50(CountSource* pSource, EntryArray* pArray)
{
    uint32_t uiCount;
    pSource->GetCount(&uiCount);

    FUN_140794d20(pArray, uiCount);

    for (uint32_t i = 0; i < uiCount; ++i)
        FUN_142503a00(&pArray->m_pData[i], pSource);

    return true;
}
}   // namespace f4m_140794c50

// @f4 0x140794cc0
namespace f4m_140794cc0 {
// src: reasoned name

void FUN_142503a00(void*, void*);

bool FUN_140794cc0(char* rcx, char* rdx)
{
    FUN_142503a00(rdx, rcx);
    return 1;
}
}   // namespace f4m_140794cc0

// @f4 0x140794ce0
namespace f4m_140794ce0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140794ce0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140794ce0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 80);
}
}   // namespace f4m_140794ce0

// @f4 0x140794d20
namespace f4m_140794d20 {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// src: PC_PDB_2019 (class name)
class BSPathingLocation
{
public:
    // src: PC_PDB_2019
    ~BSPathingLocation();

    uint64_t unk00;
};

// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
class BSPathingGoal
{
public:
    uint64_t unk00;
    uint64_t unk08;
    BSPathingLocation unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count);
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x140794d20
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = FUN_141b10ff0(this, newSize, sizeof(T));
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
        DestructItems(newSize, size - newSize);
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace f4m_140794d20

// @f4 0x140794e10
namespace f4m_140794e10 {
extern "C" void FUN_142503970(void* elem, void* dst);

uint8_t FUN_140794e10(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            FUN_142503970(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 80;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_140794e10

// @f4 0x140794e70
namespace f4m_140794e70 {
// src: reasoned name

void FUN_142503970(void*, void*);

bool FUN_140794e70(char* rcx, char* rdx)
{
    FUN_142503970(rdx, rcx);
    return 1;
}
}   // namespace f4m_140794e70

// @f4 0x140794f40
namespace f4m_140794f40 {
extern uint8_t DAT_142d00bf8[];
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern void FUN_140792510(void);

uint64_t * FUN_140794f40(uint64_t *argument1)
{
  FUN_140792510();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142d00bf8);
  *(uint32_t *)(argument1 + 0x2c) = 0;
  *(float *)((int64_t)argument1 + 0x164) = DAT_145c08da0;
  *(float *)(argument1 + 0x2d) = DAT_145c08da4;
  *(float *)((int64_t)argument1 + 0x16c) = DAT_145c08da8;
  argument1[0x2e] = 0;
  *(uint32_t *)(argument1 + 0x2f) = 0;
  *(uint16_t *)((int64_t)argument1 + 0x17c) = 1;
  *(uint8_t *)((int64_t)argument1 + 0x17e) = 0;
  return argument1;
}
}   // namespace f4m_140794f40

// @f4 0x140794fc0
namespace f4m_140794fc0 {
extern "C" void FUN_140792570(void* self, void* other);
extern "C" uint8_t DAT_142d00bf8[];

struct Cls_140794fc0 {
    uint8_t unk00[0x160];
    uint32_t unk160;
    uint32_t unk164;
    uint32_t unk168;
    uint32_t unk16c;
    uint32_t unk170;
    uint32_t unk174;
    uint32_t unk178;
    uint16_t unk17c;
    uint8_t unk17e;
};

extern "C" Cls_140794fc0* FUN_140794fc0(Cls_140794fc0* self, Cls_140794fc0* other)
{
    FUN_140792570(self, other);
    void* vtbl = DAT_142d00bf8;
    *reinterpret_cast<void**>(self) = vtbl;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk160 = 0;
    self->unk164 = other->unk164;
    self->unk168 = other->unk168;
    self->unk16c = other->unk16c;
    self->unk170 = other->unk170;
    self->unk174 = other->unk174;
    self->unk178 = other->unk178;
    self->unk17c = other->unk17c;
    self->unk17e = other->unk17e;
    return self;
}
}   // namespace f4m_140794fc0
