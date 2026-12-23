// src/f4staging/f4blk_142530000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <float.h>
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x14253d1d0
namespace f4m_14253d1d0 {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
};

struct ProbeDirection
{
    float heading;  // 00
    float length;   // 04
    bool checkSecondary;  // 08
};

struct SecondaryProbe
{
    bool FUN_14253d020(void* target, const NiPoint3& direction, float radius, float* distance);
};

struct DirectionalProbe
{
    uint8_t unk00[0x40];
    SecondaryProbe secondary;  // 40

    bool FUN_14253b780(void* target, const NiPoint3& direction, bool exact, float* distance);
    bool FUN_14253d1d0(void* target, const ProbeDirection* probe, float radius, bool exact, float* distance);
};

bool DirectionalProbe::FUN_14253d1d0(void* target, const ProbeDirection* probe, float radius, bool exact, float* distance)
{
    NiPoint3 direction = NiPoint3(sinf(probe->heading), cosf(probe->heading), 0.0f) * probe->length;
    *distance = FLT_MAX;
    bool result = FUN_14253b780(target, direction, exact, distance);
    if (probe->checkSecondary)
    {
        if (!secondary.FUN_14253d020(target, direction, radius, distance))
            result = false;
    }
    return result;
}
}   // namespace f4m_14253d1d0

// @f4 0x14253d330
namespace f4m_14253d330 {
struct Object : BSTArrayBase
{
    void* __restrict m8;
    uint32_t m10;
    uint8_t pad14[0x4];
    uint8_t m18;
};

struct Object2
{
    uint32_t m0;
    uint8_t pad4[0xc];
    float m10;
    float m14;
    float m18;
    uint8_t pad1c[0x4];
    uint32_t m20;
    uint8_t pad24[0xc];
    uint32_t m30;
    uint8_t pad34[12];
    uint32_t m40;
    uint8_t pad44[0x4];
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    uint16_t m70;
    uint8_t m72;
};

struct Functor
{
    void* __restrict m0;
    void* m8;
};

extern "C" uint8_t DAT_14302e0d8[];
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
uint32_t FUN_141b10d80(void*, void*, uint32_t, uint32_t);
static inline void Help_1(Object2*& item)
{
    (&item->m70)[0] = 0;
    (&item->m72)[0] = 0;
}

static __forceinline void Help_2(Object2*& item, void* apArg2, void* apArg3)
{
    (&item->m50)[0] = apArg2;
    (&item->m58)[0] = apArg3;
    (&item->m60)[0] = 0;
}

uint32_t FUN_14253d330(Object* apArg1, void* apArg2, void* apArg3)
{
    uint32_t result;
    
    Functor functor;

    (&functor.m0)[0] = DAT_14302e0d8;
    (&functor.m8)[0] = apArg1;
    uint32_t hoist0 = (&apArg1->m10)[0];
    result = FUN_141b10d80(0x18 + ((uint8_t*)apArg1), &functor, hoist0, 0x80);
    {
      Object2* item;
    if (0xFFFFFFFF != result)
    {
        auto t1 = (uint8_t*)apArg1->m8;
        item = (Object2*)(t1 + ((uint64_t)result << 7));
        if (item)
        {
            (&item->m0)[0] = 0;
            (&item->m10)[0] = DAT_145c08da0;
            (&item->m14)[0] = DAT_145c08da4;
            (&item->m18)[0] = DAT_145c08da8;
            (&item->m48)[0] = 0;
            (&item->m20)[0] = 0;
            (&item->m30)[0] = 0;
            (&item->m40)[0] = 0;
            {
                  Object2*& item_in1 = item;
                  void* apArg2_in1 = apArg2;
                  void* apArg3_in1 = apArg3;
                  (&item_in1->m50)[0] = apArg2_in1;
                  (&item_in1->m58)[0] = apArg3_in1;
                  (&item_in1->m60)[0] = 0;
              }
            (&item->m68)[0] = 0;
            Help_1(item);
          }
        }
    }
    return result;
}
}   // namespace f4m_14253d330

// @f4 0x14253d3f0
namespace f4m_14253d3f0 {
// src: PC_PDB_2019 0x14253d3f0

namespace
{
    class VelocitySample
    {
    public:
        VelocitySample(float aP0, float aP1, bool aP2) : x(aP0), y(aP1), bFlag(aP2) {}

        float x;     // 0x00
        float y;     // 0x04
        bool bFlag;  // 0x08
    };
}

// src: RTTI (class key); the inline block lives at +0x08
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t GetCapacity() const { return sizeFlags & 0x7fffffff; }
    void* GetData() { return (sizeFlags & 0x80000000) ? static_cast<void*>(inlineData) : heapData; }

    uint32_t sizeFlags;  // 0x00
    uint32_t unk04;      // 0x04
    union
    {
        uint8_t inlineData[N];  // 0x08
        void* heapData;         // 0x08
    };
};

template <class T, class Allocator>
class BSTArray
{
public:
    template <class A, class B, class C>
    unsigned int Add(A aP0, B aP1, C aP2)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.GetCapacity(), sizeof(T));
        if (index != uint32_t(-1))
        {
            T* pEntry = static_cast<T*>(allocator.GetData()) + index;
            if (pEntry)
            {
                new (pEntry) T(aP0, aP1, aP2);
            }
        }
        return index;
    }

    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x80
};

template unsigned int BSTArray<VelocitySample, BSTSmallArrayHeapAllocator<120>>::Add<float, float, bool>(float, float, bool);
}   // namespace f4m_14253d3f0

// @f4 0x14253d5a0
namespace f4m_14253d5a0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_14253d5a0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14253d5a0

// @f4 0x14253d5f0
namespace f4m_14253d5f0 {
struct TrackedObject;

// BSTArray<TrackedObject*>: the shared heap block followed by the element count.
struct ObjectArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TrackedObject** items() const { return static_cast<TrackedObject**>(data); }

    uint32_t FUN_14253d5f0(TrackedObject* const& object) const;
};

// Index of the first slot holding object, or 0xffffffff.
uint32_t ObjectArray::FUN_14253d5f0(TrackedObject* const& object) const
{
    uint32_t index = 0xffffffff;
    for (uint32_t i = 0; i < size && index == 0xffffffff; ++i)
    {
        if (items()[i] == object)
            index = i;
    }
    return index;
}
}   // namespace f4m_14253d5f0

// @f4 0x14253d640
namespace f4m_14253d640 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementArbiter;
class MovementPlannerArbiter;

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
    bool FUN_1424e9820(BSFixedString& key, IBSTCreator<MovementArbiter>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f2f950();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementArbiter>* creator = this;
        FUN_140f2f950()->creators.FUN_1424e9820(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementPlannerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementPlannerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >(key)
{
}
}   // namespace f4m_14253d640

// @f4 0x14253d690
namespace f4m_14253d690 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementArbiter;
class MovementPlannerArbiter;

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
    bool FUN_1424e9820(BSFixedString& key, IBSTCreator<MovementArbiter>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f2f950();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementArbiter>* creator = this;
    FUN_140f2f950()->creators.FUN_1424e9820(key, creator);
}
}   // namespace f4m_14253d690

// @f4 0x14253d6e0
namespace f4m_14253d6e0 {
// Vtables stored into the object during construction.
extern void* DAT_143033898;
extern void* DAT_1430338d8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* FUN_140f2f950(CreatorObject* object);
void FUN_1424e9820(void* subobject, void* manager, CreatorObject** owner);
void FUN_14253a3d0(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* FUN_14253d6e0(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_143033898;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140f2f950(object);
    FUN_1424e9820(&base->field_08, manager, &self);
    object->vtable = &DAT_1430338d8;
    FUN_14253a3d0(flag, manager);
    return object;
}
}   // namespace f4m_14253d6e0

// @f4 0x14253d750
namespace f4m_14253d750 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14253d750: construct the array allocator and base, then return it.
void* FUN_14253d750(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14253d750

// @f4 0x14253d770
namespace f4m_14253d770 {
extern "C" void FUN_141b10d00(void* self);
extern "C" void FUN_141b10d50(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142d18d38;

struct BSTSmallArray_14253d770 {
    uint32_t capacity;
    uint32_t pad04;
    uint8_t unk08[0x78];
    uint32_t size;
    uint32_t pad84;
    void* allocator;
};

extern "C" BSTSmallArray_14253d770* FUN_14253d770(BSTSmallArray_14253d770* self, uint32_t count)
{
    self->capacity = 0x80000000U;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(self) + 0x80);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &DAT_142d18d38;
    functor.allocator = self;
    FUN_141b10d50(reinterpret_cast<uint8_t*>(self) + 0x80, &functor, count, 0xC);
    return self;
}
}   // namespace f4m_14253d770

// @f4 0x14253d7e0
namespace f4m_14253d7e0 {
extern void FUN_141b10d00(BSTArrayBase*);
extern const void* const DAT_14302e0d8[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);
extern void FUN_141b117a0(void*);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeAlignedScrapArrayFor80ByteEntries(uint8_t* fields, uint32_t count) {
    FUN_141b117a0(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    FUN_141b10d00(entries);
    const void* callback[] = {DAT_14302e0d8, fields};
    FUN_141b10d50(entries, callback, count, 0x80);
    return fields;
}
}   // namespace f4m_14253d7e0

// @f4 0x14253d880
namespace f4m_14253d880 {
extern "C" void FUN_141b10d00(void* self);
extern "C" void FUN_141b10d50(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142d18d38;

struct BSTSmallArray_14253d770 {
    uint32_t capacity;
    uint32_t pad04;
    uint8_t unk08[0x78];
    uint32_t size;
    uint32_t pad84;
    void* allocator;
};

extern "C" BSTSmallArray_14253d770* FUN_14253d880(BSTSmallArray_14253d770* self, uint32_t count)
{
    self->capacity = 0x80000000U;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(self) + 0x80);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &DAT_142d18d38;
    functor.allocator = self;
    FUN_141b10d50(reinterpret_cast<uint8_t*>(self) + 0x80, &functor, count, 0xC);
    return self;
}
}   // namespace f4m_14253d880

// @f4 0x14253dae0
namespace f4m_14253dae0 {
void FUN_1425633e0(void* object, const void* source);

// Copies the source into the object: the common part with FUN_1425633e0, then the 32-bit value at +0xA0; returns the object.
char* FUN_14253dae0(char* object, const char* source)
{
    FUN_1425633e0(object, source);
    *reinterpret_cast<uint32_t*>(object + 0xA0) = *reinterpret_cast<const uint32_t*>(source + 0xA0);
    return object;
}
}   // namespace f4m_14253dae0

// @f4 0x14253db90
namespace f4m_14253db90 {
struct IMovementPlannerAgent;  // IMovementPlannerAgent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<IMovementPlannerAgent*, BSTArrayHeapAllocator>
struct IMovementPlannerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14253db90();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IMovementPlannerAgentPtrArray::FUN_14253db90()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14253db90

// @f4 0x14253dbd0
namespace f4m_14253dbd0 {
// FUN_14253dbd0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14253dbd0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_14253dbd0 {
    void FUN_14253dbd0();

    SmallArrayAllocator_14253dbd0 allocator;  // 00
    BSTArrayBase              base;       // 80
};

void SmallArray_14253dbd0::FUN_14253dbd0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_14253dbd0

// @f4 0x14253dc10
namespace f4m_14253dc10 {
struct Ref
{
    virtual void Delete(uint32_t flags);
    volatile long refCount;
    long a;
};

struct Elem
{
    char pad[0x48];
    Ref* ref;
    char pad2[0x80 - 0x50];
};

void FUN_141b11960(void* self);
void FUN_141b10fc0(void* self);
void FUN_141b11990(void* self);

struct Container
{
    void* field0;
    Elem* data;
    char pad[0x18 - 0x10];
    uint32_t count;

    void FUN_14253dc10();
};

void Container::FUN_14253dc10()
{
    Elem* e = data;
    if (e)
    {
        uint32_t n0 = count;
        if (n0)
        {
            uint64_t n = n0;
            do
            {
                Ref* r = e->ref;
                if (r)
                {
                    if (_InterlockedDecrement(&r->refCount) == 0)
                        r->Delete(1);
                }
                ++e;
                --n;
            } while (n);
        }
        FUN_141b11960(this);
        count = 0;
    }
    FUN_141b10fc0(&count);
    FUN_141b11990(this);
}
}   // namespace f4m_14253dc10

// @f4 0x14253dcd0
namespace f4m_14253dcd0 {
// FUN_14253dcd0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14253dcd0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_14253dcd0 {
    void FUN_14253dcd0();

    SmallArrayAllocator_14253dcd0 allocator;  // 00
    BSTArrayBase              base;       // 80
};

void SmallArray_14253dcd0::FUN_14253dcd0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_14253dcd0

// @f4 0x14253de00
namespace f4m_14253de00 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted14253de00 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer14253de00 {
    RefCounted14253de00* object;

    SmartPointer14253de00* FUN_14253de00(const SmartPointer14253de00& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer14253de00* SmartPointer14253de00::FUN_14253de00(const SmartPointer14253de00& other)
{
    RefCounted14253de00* newObject = other.object;
    RefCounted14253de00* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_14253de00

// @f4 0x14253de40
namespace f4m_14253de40 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted14253de40 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer14253de40 {
    RefCounted14253de40* object;

    SmartPointer14253de40* FUN_14253de40(const SmartPointer14253de40& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer14253de40* SmartPointer14253de40::FUN_14253de40(const SmartPointer14253de40& other)
{
    RefCounted14253de40* newObject = other.object;
    RefCounted14253de40* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_14253de40

// @f4 0x14253de80
namespace f4m_14253de80 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted14253de80 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer14253de80 {
    RefCounted14253de80* object;

    SmartPointer14253de80* FUN_14253de80(const SmartPointer14253de80& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer14253de80* SmartPointer14253de80::FUN_14253de80(const SmartPointer14253de80& other)
{
    RefCounted14253de80* newObject = other.object;
    RefCounted14253de80* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_14253de80
