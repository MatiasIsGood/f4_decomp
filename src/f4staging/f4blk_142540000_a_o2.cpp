// src/f4staging/f4blk_142540000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSTArray_inst.h"
#include "NiPoint3A.h"
#include <new>

// @f4 0x14254a1e0
namespace f4m_14254a1e0 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source14254a1e0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* FUN_14254a1e0(Source14254a1e0* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_14254a1e0

// @f4 0x14254a220
namespace f4m_14254a220 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementPlannerAgentNavmeshBounds;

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
    bool FUN_140282840(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140282470();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentNavmeshBounds, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementPlannerAgentNavmeshBounds, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        FUN_140282470()->creators.FUN_140282840(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementPlannerAgentNavmeshBounds, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentNavmeshBounds, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementPlannerAgentNavmeshBounds, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentNavmeshBounds, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_14254a220

// @f4 0x14254a270
namespace f4m_14254a270 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementPlannerAgentNavmeshBounds;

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
    bool FUN_140282840(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140282470();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentNavmeshBounds, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    FUN_140282470()->creators.FUN_140282840(key, creator);
}
}   // namespace f4m_14254a270

// @f4 0x14254a2c0
namespace f4m_14254a2c0 {
// Vtables stored into the object during construction.
extern void* DAT_143034dc8;
extern void* DAT_143034e08;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* FUN_140282470(CreatorObject* object);
void FUN_140282840(void* subobject, void* manager, CreatorObject** owner);
void FUN_1424e6dc0(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* FUN_14254a2c0(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_143034dc8;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_143034e08;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_14254a2c0

// @f4 0x14254a330
namespace f4m_14254a330 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<NiPoint3A>: a BSTArray<NiPoint3A, BSScrapArrayAllocator>.
class NiPoint3AScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    NiPoint3AScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
NiPoint3AScrapArray* NiPoint3AScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(NiPoint3A) */);
    return this;
}
}   // namespace f4m_14254a330

// @f4 0x14254a3a0
namespace f4m_14254a3a0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<NiPoint3A, BSScrapArrayAllocator>
class NiPoint3AScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    NiPoint3AScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
NiPoint3AScrapBSTArray* NiPoint3AScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(NiPoint3A) */);
    return this;
}
}   // namespace f4m_14254a3a0

// @f4 0x14254a410
namespace f4m_14254a410 {
void FUN_141b10d00(void* array);  // the array base's constructor

// Sets the first field to 0x80000000 and constructs the array at +0x2A8; returns the object.
char* FUN_14254a410(char* object)
{
    *reinterpret_cast<uint32_t*>(object) = 0x80000000;
    FUN_141b10d00(object + 0x2A8);
    return object;
}
}   // namespace f4m_14254a410

// @f4 0x14254a460
namespace f4m_14254a460 {
void FUN_141b10d00(void* array);  // the array base's constructor

// Marks the first field with 0x80000000, constructs the array at +0x2A8 and returns the object.
char* FUN_14254a460(char* object)
{
    *reinterpret_cast<uint32_t*>(object) = 0x80000000;
    FUN_141b10d00(object + 0x2A8);
    return object;
}
}   // namespace f4m_14254a460

// @f4 0x14254a660
namespace f4m_14254a660 {
void FUN_141b10d00(void*);
void FUN_142488da0(void*);

struct Object {
    int m0;
    uint8_t pad4[0x4];
    unsigned int m8;
    uint8_t padc[0x2ac];
    unsigned int m2b8;
    uint8_t pad2bc[0x4];
    unsigned char m2c0;
    uint8_t pad2c1[0x29];
    unsigned char m2ea;
    uint8_t pad2eb[0x5];
    void* m2f0;
    ~Object() throw() {}
};

Object* FUN_14254a660(Object* apArg1)
{
    uint8_t* p = (uint8_t*)apArg1 + 0x2b0;
    apArg1->m0 = 0;
    (&apArg1->m8)[0] = 0x80000000;
    FUN_141b10d00(p);
    apArg1->m2b8 = 4294967295;
    FUN_142488da0(p + 0x10);
    apArg1->m2f0 = 0;
    ((&apArg1->m2ea)[0]) |= 2;
    return (Object*)(apArg1);
}
}   // namespace f4m_14254a660

// @f4 0x14254a710
namespace f4m_14254a710 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_14254a710();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14254a710()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14254a710

// @f4 0x14254a740
namespace f4m_14254a740 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_14254a740();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14254a740()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14254a740

// @f4 0x14254a790
namespace f4m_14254a790 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_14254a790();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14254a790()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14254a790

// @f4 0x14254a7c0
namespace f4m_14254a7c0 {
struct SharedBuffer
{
    long references;
};

void FUN_142532870(SharedBuffer* buffer);

struct BufferReference
{
    SharedBuffer* buffer;

    BufferReference& FUN_14254a7c0(SharedBuffer* replacement);
};

BufferReference& BufferReference::FUN_14254a7c0(SharedBuffer* replacement)
{
    SharedBuffer* previous = buffer;
    if (replacement != previous)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->references);
        buffer = replacement;
        FUN_142532870(previous);
    }
    return *this;
}
}   // namespace f4m_14254a7c0

// @f4 0x14254a830
namespace f4m_14254a830 {
struct Item_14254a830 {
    char bytes[0xA8];
};

struct Array_14254a830 {
    uint32_t flags;
    uint32_t unused4;
    Item_14254a830* heap;
    Item_14254a830* Data()
    {
        if (flags & 0x80000000) {
            return reinterpret_cast<Item_14254a830*>(&heap);
        }
        return heap;
    }
};

// Returns item `index` of a small-buffer array of 0xA8-byte items: stored inline at +0x8 while bit 31 of the first
// field is set, otherwise in the block that +0x8 points to.
Item_14254a830* FUN_14254a830(Array_14254a830* array, uint32_t index)
{
    return array->Data() + index;
}
}   // namespace f4m_14254a830

// @f4 0x14254a860
namespace f4m_14254a860 {
struct Item_14254a860 {
    char bytes[0xA8];
};

struct Array_14254a860 {
    uint32_t flags;
    uint32_t unused4;
    Item_14254a860* heap;
    Item_14254a860* Data()
    {
        if (flags & 0x80000000) {
            return reinterpret_cast<Item_14254a860*>(&heap);
        }
        return heap;
    }
};

// Returns item `index` of a small-buffer array of 0xA8-byte items: inline at +0x8 when bit 31 of the first field is
// set, else in the heap block +0x8 points to.
Item_14254a860* FUN_14254a860(Array_14254a860* array, uint32_t index)
{
    return array->Data() + index;
}
}   // namespace f4m_14254a860

// @f4 0x14254a890
namespace f4m_14254a890 {
__int64 FUN_14254a890(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14254a890

// @f4 0x14254a8a0
namespace f4m_14254a8a0 {
struct Entry168 {
    char bytes[0xA8];
};

// Advances an iterator over 0xA8-byte entries by one entry and returns the iterator.
Entry168** FUN_14254a8a0(Entry168** iterator)
{
    ++*iterator;
    return iterator;
}
}   // namespace f4m_14254a8a0

// @f4 0x14254a8b0
namespace f4m_14254a8b0 {
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1,
    };
}

// src: PC_PDB_2019 (NiPoint2, 8 bytes)
class NiPoint2
{
public:
    NiPoint2(float afX, float afY) : x(afX), y(afY) {}
    explicit NiPoint2(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y) {}

    float x;
    float y;
};

// src: PC_PDB_2019 (BSNavmeshMath)
class BSNavmeshMath
{
public:
    static bool Find2DIntersection(const NiPoint2& arA0, const NiPoint2& arA1, const NiPoint2& arB0, const NiPoint2& arB1);
};

class BSPathingSolution;

namespace
{
// Tests a path edge against the edges of the path's sampled points.
// src: layout from the functor's constructor 0x14254a4b0 (scrap array of points, solution, flag)
struct CheckPathAgainstPolygonFunctor
{
    BSContainer::ForEachResult operator()(const NiPoint3A& arEdgeVert0, const NiPoint3A& arEdgeVert1);

    BSTArray<NiPoint3A, BSScrapArrayAllocator> kPoints;        // 0x00
    const BSPathingSolution* pSolution;     // 0x20
    bool bIntersects;                       // 0x28
};

// src: PC_PDB_2019 0x14254a8b0
BSContainer::ForEachResult CheckPathAgainstPolygonFunctor::operator()(const NiPoint3A& arEdgeVert0, const NiPoint3A& arEdgeVert1)
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    for (uint32_t i = 0; i < kPoints.size - 1; ++i)
    {
        if (eResult != BSContainer::FER_CONTINUE)
            break;
        const NiPoint3A& pNext = static_cast<const NiPoint3A*>(kPoints.QBuffer())[i + 1];
        const NiPoint3A& pCur = static_cast<const NiPoint3A*>(kPoints.QBuffer())[i];
        bIntersects = BSNavmeshMath::Find2DIntersection(NiPoint2(pCur), NiPoint2(pNext), NiPoint2(arEdgeVert0), NiPoint2(arEdgeVert1));
        if (bIntersects)
            eResult = BSContainer::FER_STOP;
    }
    return eResult;
}
}
}   // namespace f4m_14254a8b0

// @f4 0x14254a9d0
namespace f4m_14254a9d0 {
class MovementAgent;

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
//   AutoRegisterCreator<MovementPlannerAgentNavmeshBounds, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementPlannerAgentNavmeshBounds_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_14254a9d0

// @f4 0x14254aa20
namespace f4m_14254aa20 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_14254aa20(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_14254aa20(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14254aa20

// @f4 0x14254aa70
namespace f4m_14254aa70 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_14254aa70(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_14254aa70(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14254aa70

// @f4 0x14254aac0
namespace f4m_14254aac0 {
class MovementAgent;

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
//   BSTDerivedCreator<MovementPlannerAgentNavmeshBounds, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementPlannerAgentNavmeshBounds_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_14254aac0

// @f4 0x14254ab10
namespace f4m_14254ab10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1425490c0(void*, int);

void* FUN_14254ab10(void* apArg1, int apArg2)
{
    FUN_1425490c0(apArg1, apArg2);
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
}   // namespace f4m_14254ab10

// @f4 0x14254ab70
namespace f4m_14254ab70 {
class BGSKeyword;
class ScrapHeap;

// BSTTuple<BGSKeyword*, uint>
struct BSTTupleBGSKeywordUint {
    BGSKeyword* first;   // 0x00
    uint32_t second;     // 0x08
};

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
};

// Makes room for one more item at the end, growing the block when needed;
// returns its index, or -1.
uint32_t FUN_14254ab70(BSTTupleBGSKeywordUintArrayScrap* array)
{
    uint32_t currentCapacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    return array->AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSKeywordUint));
}
}   // namespace f4m_14254ab70

// @f4 0x14254abb0
namespace f4m_14254abb0 {
extern "C" void* FUN_14254af30(void* self);
extern "C" void FUN_1425633e0(void* self, void* other);

struct Cls_14254abb0 {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct Cls_14254abb0_arg {
    uint8_t unk00[0xa0];
    uint32_t unkA0;
};

extern "C" uint32_t FUN_14254abb0(Cls_14254abb0* self, Cls_14254abb0_arg* other)
{
    void* obj = FUN_14254af30(self);
    if (obj != nullptr) {
        FUN_1425633e0(obj, other);
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0xa0) = other->unkA0;
    }
    return self->unk38 - 1;
}
}   // namespace f4m_14254abb0

// @f4 0x14254ac00
namespace f4m_14254ac00 {
struct Array_14254ac00 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// Adds one uninitialised 16-byte item to a scrap-heap array; returns its index.
uint32_t FUN_14254ac00(Array_14254ac00* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace f4m_14254ac00

// @f4 0x14254ac50
namespace f4m_14254ac50 {
struct ScrapArray
{
    void* heap;
    void* elements;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void FUN_14254ac50(bool releaseStorage);
};

void FUN_141b114b0(ScrapArray* array);

void ScrapArray::FUN_14254ac50(bool releaseStorage)
{
    if (elements)
    {
        if (releaseStorage)
        {
            FUN_141b114b0(this);
        }
        count = 0;
    }
}
}   // namespace f4m_14254ac50

// @f4 0x14254ac90
namespace f4m_14254ac90 {
struct Slot {
    uint8_t unk00[0xa8];
};

void FUN_142563e20(Slot* slot);

struct SlotSmallArray {
    void FUN_14254ac90(uint32_t index, uint32_t count);

    uint32_t flags;
    uint32_t unk04;
    Slot* heapData;
};

// Default-constructs count slots starting at index.
void SlotSmallArray::FUN_14254ac90(uint32_t index, uint32_t count) {
    Slot* data = (flags & 0x80000000) ? reinterpret_cast<Slot*>(&heapData) : heapData;
    Slot* slot = &data[index];
    if (count) {
        uint64_t remaining = count;
        do {
            if (slot) {
                FUN_142563e20(slot);
            }
            ++slot;
        } while (--remaining);
    }
}
}   // namespace f4m_14254ac90

// @f4 0x14254acf0
namespace f4m_14254acf0 {
// src: reasoned name unknown; kept as the placeholder.
// Creator slot that allocates a 0x318-byte MovementPlannerAgentNavmeshBounds and constructs it.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);
void* FUN_142548fc0(void* self);

void* FUN_14254acf0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x318, 0, false);
    if (mem)
        return FUN_142548fc0(mem);
    return nullptr;
}
}   // namespace f4m_14254acf0

// @f4 0x14254ad40
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_14254ad40 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void FUN_14254ad40(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_14254ad40
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x14254ad60
namespace f4m_14254ad60 {
// Does nothing (an empty override or callback).
void FUN_14254ad60()
{
}
}   // namespace f4m_14254ad60

// @f4 0x14254ad70
namespace f4m_14254ad70 {
// FUN_14254ad70: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 16-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_14254ad70 {
    void FUN_14254ad70(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_14254ad70::FUN_14254ad70(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 16);
}
}   // namespace f4m_14254ad70

// @f4 0x14254ae40
namespace f4m_14254ae40 {
struct Element_14254ae40 {
    uint8_t unk00[0xa8];
};

struct Array_14254ae40 {
    uint32_t flags;
    uint32_t unk04;
    Element_14254ae40* data;
};

struct Source_14254ae40 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(uint32_t* outCount);
};

void FUN_14254afc0(Array_14254ae40* array, uint32_t count);
void FUN_142564180(Element_14254ae40* element, Source_14254ae40* source);

bool FUN_14254ae40(Source_14254ae40* source, Array_14254ae40* array)
{
    uint32_t count;
    source->unk20(&count);
    FUN_14254afc0(array, count);

    for (uint32_t i = 0; i < count; i++)
    {
        Element_14254ae40* data = (array->flags & 0x80000000) ? (Element_14254ae40*)((uint8_t*)array + 8) : array->data;
        uint32_t index = i;
        Element_14254ae40* element = &data[index];
        FUN_142564180(element, source);
    }

    return true;
}
}   // namespace f4m_14254ae40

// @f4 0x14254aee0
namespace f4m_14254aee0 {
// src: reasoned name

void FUN_142564180(void*, void*);

bool FUN_14254aee0(char* rcx, char* rdx)
{
    FUN_142564180(rdx, rcx);
    return 1;
}
}   // namespace f4m_14254aee0

// @f4 0x14254af30
namespace f4m_14254af30 {
struct Pool_14254af30;

extern "C" void* FUN_141b138a0(Pool_14254af30* pool, unsigned int size);

struct Block_14254af30
{
    unsigned char data[0x1500];
    Block_14254af30* next;
};

struct Pool_14254af30
{
    unsigned char pad_0[0x10];
    Block_14254af30** tail;
    Block_14254af30* current;
    Block_14254af30* recycled;
    unsigned char* cursor;
    Block_14254af30* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_14254af30(Pool_14254af30* pool)
{
    Block_14254af30* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x1500)
    {
        Block_14254af30* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_14254af30*)FUN_141b138a0(pool, 0x1508);
        }
        if (fresh != 0)
        {
            Block_14254af30** link = &fresh->next;
            *link = 0;
            Block_14254af30** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0xa8;
    return result;
}
}   // namespace f4m_14254af30

// @f4 0x14254afc0
namespace f4m_14254afc0 {
extern "C" {
bool FUN_141b10ff0(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool FUN_141b112d0(void* alloc, uint32_t count, uint32_t itemSize);
bool FUN_141b11360(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool FUN_141b119a0(void* alloc, uint32_t count, uint32_t itemSize, uint32_t localSize);
bool FUN_141b11a60(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
void FUN_141b11be0(void* alloc);
void FUN_141b10fc0(void* base);
void FUN_140021bd0(void* ptr);
}

extern "C" void FUN_14254ac90(void* arr, uint32_t startIndex, uint32_t count);
extern "C" void FUN_1425327d0(void* arr, uint32_t startIndex, uint32_t count);
extern "C" void FUN_142563e80(void* p);

class SmallAlloc_14254afc0 {
public:
    void* GetData() {
        return local ? static_cast<void*>(localBuf) : heapData;
    }
    uint32_t GetCapacity() const {
        return capacity;
    }
    bool Allocate(uint32_t count, uint32_t itemSize) {
        return FUN_141b119a0(this, count, itemSize, 672u);
    }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) {
        return FUN_141b11a60(this, minCount, frontCount, shiftCount, backCount, itemSize, 672u);
    }

    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t unk04;
    union {
        void* heapData;
        uint8_t localBuf[672];
    };
};


struct Elem_14254afc0 {
    uint8_t unk00[0xa8];
    ~Elem_14254afc0() { FUN_142563e80(this); }
};

class BSTArraySetSize_14254afc0 : public SmallAlloc_14254afc0, public BSTArrayBase {
public:

    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x14254afc0
bool BSTArraySetSize_14254afc0::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (GetData()) {
            uint32_t count = size;
            Elem_14254afc0* p = static_cast<Elem_14254afc0*>(GetData());
            for (uint32_t i = 0; i < count; ++i) {
                p->~Elem_14254afc0();
                ++p;
            }
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > GetCapacity()) {
        if (GetCapacity() == 0) {
            ok = Allocate(newSize, sizeof(Elem_14254afc0));
        } else {
            ok = Reallocate(newSize, size, 0, 0, sizeof(Elem_14254afc0));
        }
        if (ok) {
            FUN_14254ac90(this, size, newSize - size);
        }
    } else if (newSize < size) {
        FUN_1425327d0(this, newSize, size - newSize);
    } else {
        FUN_14254ac90(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_14254afc0
