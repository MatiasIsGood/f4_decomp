// src/f4staging/f4blk_140810000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <emmintrin.h>
#include "BSScrapArray.h"

// @f4 0x140818030
namespace f4m_140818030 {
struct UnkTyped_140818030
{
    void* type;  // 00
};

struct UnkOwner_140818030
{
    void* handler;  // 00
};

extern void* DAT_145b02e50;

UnkTyped_140818030* FUN_1416269a0(void* object);
int FUN_140818150(void* handler, void* object, UnkTyped_140818030* typed);
int FUN_140818030(UnkOwner_140818030* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140818030* typed = FUN_1416269a0(*object);
        if (typed->type == DAT_145b02e50)
        {
            result = FUN_140818150(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140818030

// @f4 0x140818090
namespace f4m_140818090 {
// Link endpoint embedded in the objects being connected.
struct LinkEndpoint
{
    uint8_t endpointData[0x10];

    void FUN_14081bd00(LinkEndpoint* first);
    void FUN_14081a910(LinkEndpoint* second);
};

// Data in front of the endpoint of a source object.
struct SourceHeader
{
    uint8_t headerData[0x140];
};

// Source object; its endpoint sits at 0x140.
struct SourceObject : SourceHeader, LinkEndpoint
{
};

// Data in front of the endpoint of a target object.
struct TargetHeader
{
    uint8_t headerData[0x170];
};

// Target object; its endpoint sits at 0x170.
struct TargetObject : TargetHeader, LinkEndpoint
{
};

void FUN_14080f830(LinkEndpoint* endpoint, SourceObject* source, LinkEndpoint* target);

// Connection between an endpoint and a source, in either direction.
struct LinkRequest
{
    LinkEndpoint* endpoint;
    SourceObject* source;  // 0x08
    bool reversed;         // 0x10

    int FUN_140818090(TargetObject* target);
};

// Links the target's endpoint to the request's endpoint and source in the requested order; always returns 1.
int LinkRequest::FUN_140818090(TargetObject* target)
{
    if (reversed)
    {
        target->FUN_14081bd00(source);
        target->FUN_14081a910(endpoint);
        FUN_14080f830(endpoint, source, target);
    }
    else
    {
        target->FUN_14081bd00(endpoint);
        target->FUN_14081a910(source);
    }
    return 1;
}
}   // namespace f4m_140818090

// @f4 0x140818150
namespace f4m_140818150 {
struct Localm68;
struct Arg1;
struct Localm98;
struct Object;

struct Localm68
{
	char pad00[0x60];
};

struct Member1c8_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x1c8];
	Member1c8_Arg1 k1c8;
};

struct Localm98
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	void* p20;
	unsigned __int64 u28;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern void* DAT_142d05ba0[];
void FUN_141720530(void*, void*, unsigned int, unsigned int);
void FUN_14161bee0(Arg1*, void*);
void FUN_1416a5670(void*);
void FUN_1417205b0(void*);

unsigned int FUN_140818150(Object* apThis, Arg1* apArg1)
{
	Localm98 kLocalm98;
	Localm68 kLocalm68;
	FUN_141720530(&kLocalm68, &apArg1->k1c8, 0, 0);
	kLocalm98.pVtable = DAT_142d05ba0;
	kLocalm98.u18 = apThis->u0;
	kLocalm98.u8 = 0;
	kLocalm98.p20 = &kLocalm68;
	unsigned __int64 v0 = apThis->u8;
	kLocalm98.u10 = 1;
	kLocalm98.u28 = v0;
	FUN_14161bee0(apArg1, &kLocalm98);
	FUN_1416a5670(&kLocalm98);
	FUN_1417205b0(&kLocalm68);
	return 0;
}
}   // namespace f4m_140818150

// @f4 0x140818200
namespace f4m_140818200 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d05a08;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140818200(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d05a08;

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
}   // namespace f4m_140818200

// @f4 0x140818250
namespace f4m_140818250 {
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

// Heap object whose destructor clears the reference at 0x10.
struct ClearedReference
{
    uint8_t pad00[0x10];
    void* target;  // 0x10

    ~ClearedReference() { target = 0; }

    ClearedReference* FUN_140818250(uint32_t flags);
};

// Deleting destructor: destroys the object and frees it when asked to.
ClearedReference* ClearedReference::FUN_140818250(uint32_t flags)
{
    this->~ClearedReference();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140818250

// @f4 0x1408182a0
namespace f4m_1408182a0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

struct Object1408182a0 {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object1408182a0* FUN_1408182a0(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object1408182a0* Object1408182a0::FUN_1408182a0(uint32_t flags)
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
}   // namespace f4m_1408182a0

// @f4 0x1408182f0
namespace f4m_1408182f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1408182f0(void* apArg1, int apArg2)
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
}   // namespace f4m_1408182f0

// @f4 0x140818350
namespace f4m_140818350 {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: modding community (BSTSmartPointer with the intrusive reference count: one counted reference)
struct IntrusiveCountedPointer {
    IntrusiveCountedObject* object;
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one intrusively counted
// reference, written out). Drops the reference, deleting the object when it was the last, and returns the holder's
// memory to the engine heap when bit 0 of flags is set.
IntrusiveCountedPointer* FUN_140818350(IntrusiveCountedPointer* holder, uint32_t flags)
{
    IntrusiveCountedObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140818350

// @f4 0x1408183c0
namespace f4m_1408183c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. An object seen only as the parts its destructor destroys.
struct DeletedObject1408183c0 {
    char unk000[0x58];
    char part058[8];  // 58
};

void FUN_141b41e60(void* part);  // destroys a member

// src: reasoned name (a scalar deleting destructor, written out). Destroys the member at +0x58,
// then returns the memory to the engine heap when bit 0 of flags is set.
void* FUN_1408183c0(DeletedObject1408183c0* object, unsigned int flags)
{
    FUN_141b41e60(object->part058);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1408183c0

// @f4 0x140818420
namespace f4m_140818420 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_141b41e60(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. A heap object holding BSFixedStrings at +0 and +0x58.
struct TwoStringHolder58 {
    void* first;          // 00 (a BSFixedString)
    char unk08[0x50];
    void* second;         // 58 (a BSFixedString)
};

// src: reasoned name (the scalar deleting destructor of such an object, written out). Releases the strings
// (second first) and returns the memory to the engine heap when bit 0 of flags is set.
TwoStringHolder58* FUN_140818420(TwoStringHolder58* holder, uint32_t flags)
{
    FUN_141b41e60(&holder->second);
    FUN_141b41e60(&holder->first);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140818420

// @f4 0x140818490
namespace f4m_140818490 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14080c080(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140818490(void* apArg1, int apArg2)
{
    FUN_14080c080(apArg1, apArg2);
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
}   // namespace f4m_140818490

// @f4 0x1408184f0
namespace f4m_1408184f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140810600(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1408184f0(void* apArg1, int apArg2)
{
    FUN_140810600(apArg1, apArg2);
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
}   // namespace f4m_1408184f0

// @f4 0x140818550
namespace f4m_140818550 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140817a80(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140818550(void* object, uint32_t flags)
{
    FUN_140817a80(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140818550

// @f4 0x1408185b0
namespace f4m_1408185b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1416a5670(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1408185b0(void* object, uint32_t flags)
{
    FUN_1416a5670(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1408185b0

// @f4 0x140818610
namespace f4m_140818610 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d059f0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140818610(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d059f0;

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
}   // namespace f4m_140818610

// @f4 0x140818660
namespace f4m_140818660 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct Member_140818660
{
    void FUN_140817810(); // destructor

    uint8_t unk00[8];
};

struct Object_140818660
{
    Object_140818660* FUN_140818660(uint32_t flags);
    void              FUN_140819340(bool full); // base class destructor

    uint8_t          unk00[0x40];
    Member_140818660 member; // 0x40
};

// Deleting destructor: destroys the member and the base, and frees the object when bit 0 is set.
Object_140818660* Object_140818660::FUN_140818660(uint32_t flags)
{
    member.FUN_140817810();
    FUN_140819340(true);
    if (flags & 1)
    {
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_140818660

// @f4 0x1408186d0
namespace f4m_1408186d0 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, unsigned int*);

class SynchronizedAnimationSingleton;
extern SynchronizedAnimationSingleton* DAT_145a588f0;

// src: RTTI
class ISynchronizedAnimationSingleton {
public:
    virtual ~ISynchronizedAnimationSingleton() {}
};

class SynchronizedAnimationSingleton : public ISynchronizedAnimationSingleton {
public:
    ~SynchronizedAnimationSingleton() { DAT_145a588f0 = NULL; }
    void* FUN_1408186d0(unsigned int flags);

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(memory, false);
    }
};

void* SynchronizedAnimationSingleton::FUN_1408186d0(unsigned int flags)
{
    this->SynchronizedAnimationSingleton::~SynchronizedAnimationSingleton();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1408186d0

// @f4 0x140818740
namespace f4m_140818740 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140818740(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140818740

// @f4 0x1408187a0
namespace f4m_1408187a0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1408187a0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1408187a0

// @f4 0x140818800
namespace f4m_140818800 {
// src: RTTI (BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor): an array allocator for 16-byte aligned heap
// blocks, with its functor.
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;         // 00
    uint32_t capacity;  // 08
};

// A BSTArray seen as its allocator and base parts.
struct AlignedHeapArrayParts {
    BSTAlignedHeapArrayAllocator<16> allocator;  // 00
    BSTArrayBase base;  // 10
};

// src: reasoned name. One 0x150-byte item of the array.
struct ArrayItem150 {
    char unk[0x150];
};

void FUN_140814b60(AlignedHeapArrayParts* array, uint32_t index, uint32_t count, const ArrayItem150& value);  // constructs items

// src: reasoned name (BSTArray<T, A>::push_back, one instance of the template). Makes room for one 0x150-byte item
// through the allocator functor and copies the value in; returns its index, or -1.
uint32_t FUN_140818800(AlignedHeapArrayParts* array, const ArrayItem150& value)
{
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity, 0x150);
    if (index != 0xffffffff) {
        FUN_140814b60(array, index, 1, value);
    }
    return index;
}
}   // namespace f4m_140818800

// @f4 0x140818870
namespace f4m_140818870 {
extern void* DAT_142c4b9d0[];
struct SmallArray { uint32_t capacity; uint32_t padding; union { uint32_t* heap; uint32_t inlineData[2]; }; uint32_t count; };
struct Allocator { void* vtable; SmallArray* array; };
uint32_t FUN_141b10d80(uint32_t*, Allocator*, uint32_t, uint32_t);
uint32_t FUN_140818870(SmallArray* array, const uint32_t* value) {
 Allocator allocator = { DAT_142c4b9d0, array };
 uint32_t index = FUN_141b10d80(&array->count, &allocator, array->capacity & 0x7fffffff, 4);
 if (index != uint32_t(-1)) { uint32_t* data = (array->capacity & 0x80000000) ? array->inlineData : array->heap; uint32_t* slot = data + index; if (slot) *slot = *value; }
 return index;
}
}   // namespace f4m_140818870

// @f4 0x1408188f0
namespace f4m_1408188f0 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// An object with an intrusive reference count at +8.
struct RefCountedEntry8 {
    void* m_unk00;
    volatile long m_refCount;
};

// A smart pointer to such an object: copying it takes a reference.
struct EntryPointer8 {
    RefCountedEntry8* m_object;

    EntryPointer8(const EntryPointer8& a_rhs) :
        m_object(a_rhs.m_object)
    {
        if (a_rhs.m_object)
            _InterlockedIncrement(&a_rhs.m_object->m_refCount);
    }
};

// A scrap array of smart pointers.
struct EntryPointerScrapArray_1408188f0 : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t FUN_1408188f0(const EntryPointer8& a_item);
};

// Appends a copy of a_item; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t EntryPointerScrapArray_1408188f0::FUN_1408188f0(const EntryPointer8& a_item)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(EntryPointer8));
    if (index != 0xFFFFFFFF)
        new (&static_cast<EntryPointer8*>(data)[index]) EntryPointer8(a_item);
    return index;
}
}   // namespace f4m_1408188f0

// @f4 0x140818960
namespace f4m_140818960 {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_140818960(CountedArray* array, Counted** value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *value;
            if (*value) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*value)->refCount));
            }
        }
    }
    return index;
}
}   // namespace f4m_140818960

// @f4 0x140818ac0
namespace f4m_140818ac0 {
extern "C" void* FUN_14081b3c0(void* self);
extern "C" void FUN_141b41d70(void* a, void* b);

struct Cls_140818ac0 {
    uint8_t unk00[0x10];
    uint8_t unk10[0x30];
    uint8_t unk40[0x0c];
    float f4c;
    uint8_t unk50[0x08];
    uint8_t unk58[0x08];
};

extern "C" uint32_t FUN_140818ac0(Cls_140818ac0* self, Cls_140818ac0* src)
{
    Cls_140818ac0* obj = static_cast<Cls_140818ac0*>(FUN_14081b3c0(self));
    if (obj != nullptr) {
        FUN_141b41d70(obj, src);
        __m128 xmm0 = _mm_load_ps(reinterpret_cast<const float*>(src->unk10));
        _mm_store_ps(reinterpret_cast<float*>(obj->unk10), xmm0);
        xmm0 = _mm_load_ps(reinterpret_cast<const float*>(src->unk10 + 0x10));
        _mm_store_ps(reinterpret_cast<float*>(obj->unk10 + 0x10), xmm0);
        xmm0 = _mm_load_ps(reinterpret_cast<const float*>(src->unk10 + 0x20));
        _mm_store_ps(reinterpret_cast<float*>(obj->unk10 + 0x20), xmm0);
        obj->f4c = 1.0f;
        xmm0 = _mm_load_ps(reinterpret_cast<const float*>(src->unk40));
        _mm_store_ps(reinterpret_cast<float*>(obj->unk40), xmm0);
        *reinterpret_cast<uint32_t*>(obj->unk50) = *reinterpret_cast<const uint32_t*>(src->unk50);
        FUN_141b41d70(obj->unk58, src->unk58);
    }
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x30) - 1;
}
}   // namespace f4m_140818ac0

// @f4 0x140818bc0
namespace f4m_140818bc0 {
// src: reasoned name. A container whose item count is at +0x38.
struct PushContainerBC0 {
    char unk00[0x38];
    uint32_t count;  // 38
};

void* FUN_14081b510(PushContainerBC0* container);  // makes room for one more item
void FUN_140816d50(void* item, const void* value);  // constructs the item from the value

// src: reasoned name (one instance of a push template). Appends a copy of the value and returns the new item's
// index.
uint32_t FUN_140818bc0(PushContainerBC0* container, const void* value)
{
    void* slot = FUN_14081b510(container);
    if (slot) {
        FUN_140816d50(slot, value);
    }
    return container->count - 1;
}
}   // namespace f4m_140818bc0

// @f4 0x140818c00
namespace f4m_140818c00 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140818c00(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140818c00

// @f4 0x140818c40
namespace f4m_140818c40 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140818c40(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140818c40

// @f4 0x140818c80
namespace f4m_140818c80 {
// src: RTTI (BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor): an array allocator for 16-byte aligned heap
// blocks, with its functor.
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;         // 00
    uint32_t capacity;  // 08
};

// A BSTArray on 16-byte aligned heap blocks, seen as its allocator and base parts.
struct AlignedHeapArrayParts {
    BSTAlignedHeapArrayAllocator<16> allocator;  // 00
    BSTArrayBase base;                           // 10
};

// src: reasoned name (BSTArray<T, BSTAlignedHeapArrayAllocator<16>>::AddUninitialized, one instance of the
// template). Makes room for one more 0x150-byte item and returns its index, or -1.
uint32_t FUN_140818c80(AlignedHeapArrayParts* array)
{
    uint32_t capacity = array->allocator.capacity;
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor allocator(&array->allocator);
    return array->base.AddUninitialized(allocator, capacity, 0x150);
}
}   // namespace f4m_140818c80

// @f4 0x140818cc0
namespace f4m_140818cc0 {
// The small-block allocator of a 32-bit-handle array. Its first word holds the capacity
// with the top bit set when the sole element is stored inline instead of on the heap.
// include/ does not model this allocator type yet.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlags;
    uint32_t pad0C;
    union {
        uint32_t* heapData;
        uint32_t inlineData;
    };
};

// The array object: its allocator first, then the shared element-count base.
struct HandleArray {
    BSTSmallArrayHeapAllocator<8> allocator;
    BSTArrayBase base;
};

// Adds one uninitialized 32-bit handle to the array and returns its index.
uint32_t FUN_140818cc0(HandleArray* self)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> functor(&self->allocator);
    return self->base.AddUninitialized(functor, self->allocator.capacityAndFlags & 0x7FFFFFFF, sizeof(uint32_t));
}
}   // namespace f4m_140818cc0

// @f4 0x140818d00
namespace f4m_140818d00 {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t FUN_140818d00(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140818d00

// @f4 0x140818d40
namespace f4m_140818d40 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140818d40(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140818d40

// @f4 0x140818d80
namespace f4m_140818d80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140818d80(void*, uint32_t bytes)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, bytes, 16, true);
}
}   // namespace f4m_140818d80

// @f4 0x140818dd0
namespace f4m_140818dd0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140818dd0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140818dd0

// @f4 0x140818e20
namespace f4m_140818e20 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140818e20(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140818e20

// @f4 0x140818e70
namespace f4m_140818e70 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140818e70(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140818e70

// @f4 0x140818ec0
namespace f4m_140818ec0 {
struct StreamChunk
{
    uint8_t payload[0xc00];
    uint8_t* nextPayload;
};

struct StreamIterator
{
    uint8_t* position;
    StreamChunk* chunk;

    StreamIterator(uint8_t* position, StreamChunk* chunk) : position(position), chunk(chunk) {}
    StreamIterator(const StreamIterator& other) : position(other.position), chunk(other.chunk) {}
};

struct ChunkStream
{
    size_t length;
    StreamChunk* firstChunk;
    StreamChunk* lastChunk;
    StreamChunk* writeChunk;
    size_t capacity;
    uint8_t* readPosition;
    uint8_t* writePosition;

    StreamIterator FUN_140818ec0() const;
};

inline uint8_t* NextReadablePosition(uint8_t* position, StreamChunk* chunk)
{
    if (chunk && position >= chunk->payload + sizeof(chunk->payload))
    {
        uint8_t* next = chunk->nextPayload;
        if (next)
            position = next;
    }
    return position;
}

StreamIterator ChunkStream::FUN_140818ec0() const
{
    uint8_t* end = writePosition;
    uint8_t* position = readPosition;
    return end == position
        ? StreamIterator(NextReadablePosition(position, writeChunk), 0)
        : StreamIterator(firstChunk ? end : 0, firstChunk);
}
}   // namespace f4m_140818ec0

// @f4 0x140818f30
namespace f4m_140818f30 {
// A position in the queue: the current item and the queue that owns it (null for the end).
struct QueueIterator140818f30 {
    QueueIterator140818f30(char* item, void* owner) : item(item), owner(owner) {}
    char* item;
    void* owner;
};

// A block queue: items live in 0xc00-byte blocks; the link to the next block follows each block.
struct BlockQueue140818f30 {
    void* owner;      // 00
    char pad08[8];
    char* block;      // 10
    char pad18[8];
    char* readPos;    // 20
    char* writePos;   // 28

    // The read position, moved to the next block when it is at the end of the current one.
    char* ReadItem() const
    {
        char* item = readPos;
        if (block != NULL)
        {
            char* const* link = reinterpret_cast<char* const*>(block + 0xc00);
            if (item >= reinterpret_cast<const char*>(link) && *link != NULL)
            {
                item = *link;
            }
        }
        return item;
    }

    QueueIterator140818f30 FUN_140818f30() const;
};

// begin(): the first unread item, or the end iterator when the queue is empty.
QueueIterator140818f30 BlockQueue140818f30::FUN_140818f30() const
{
    return writePos == readPos ? QueueIterator140818f30(ReadItem(), NULL)
                               : QueueIterator140818f30(owner ? writePos : NULL, owner);
}
}   // namespace f4m_140818f30

// @f4 0x140818fa0
namespace f4m_140818fa0 {
// src: reasoned name. A block of a chunked queue: 0x2a00 bytes of items, then the link to the next block.
struct QueueBlock2A00 {
    char items[0x2a00];    // 000
    QueueBlock2A00* next;  // 2a00
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition2A00 {
    QueuePosition2A00(char* item, QueueBlock2A00* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock2A00* block;  // 08
};

// src: reasoned name. A chunked queue of 0x2a00-byte blocks.
struct ChunkedQueue2A00 {
    void* unk00;           // 00
    QueueBlock2A00* first;  // 08
    void* unk10;           // 10
    QueueBlock2A00* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueue2A00Reader_140818fa0 : public ChunkedQueue2A00 {
public:
    QueuePosition2A00 FUN_140818fa0();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition2A00 ChunkedQueue2A00Reader_140818fa0::FUN_140818fa0()
{
    return writePosition == readPosition ? QueuePosition2A00(ReadStart(), 0)
                                         : QueuePosition2A00(first ? writePosition : 0, first);
}
}   // namespace f4m_140818fa0
