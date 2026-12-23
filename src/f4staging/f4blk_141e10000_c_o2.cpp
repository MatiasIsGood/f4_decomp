// src/f4staging/f4blk_141e10000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x141e1c190
namespace f4m_141e1c190 {
typedef __m128 Vector4;

enum bhkCollisionObjectState : uint32_t
{
    kCollisionStateNone = 0
};

struct hknpCollisionResult
{
    Vector4 Position;
    Vector4 Normal;
    uint32_t uiField20;
    uint64_t uiKey0;
    uint64_t uiKey1;
    uint64_t uiKey2;
    uint64_t uiKey3;
    uint64_t uiKey4;
    uint64_t uiKey5;
    uint32_t uiField58;
    uint32_t uiField5c;
};

struct bhkNPCollisionObject
{
    void* vtable;
    volatile long m_uiRefCount;
};

struct NiPointer
{
    bhkNPCollisionObject* m_pObject;
};

struct CollisionData
{
    uint32_t eColState;
    hknpCollisionResult Point;
    NiPointer spColObj;
};

void FUN_141e1c190(BSTArrayHeapAllocator* array, unsigned int aiStartIndex,
                   unsigned int aiCount, const CollisionData& aP0)
{
    bhkCollisionObjectState* state =
        (bhkCollisionObjectState*)((char*)array->data + (size_t)aiStartIndex * sizeof(CollisionData));
    if (aiCount != 0)
    {
        bhkCollisionObjectState* fields = state + 12;
        for (__int64 i = aiCount; i != 0; --i)
        {
            if (state != nullptr)
            {
                *state = (bhkCollisionObjectState)aP0.eColState;
                *(Vector4*)(fields - 8) = aP0.Point.Position;
                *(Vector4*)(fields - 4) = aP0.Point.Normal;
                *(uint32_t*)(fields + 0) = aP0.Point.uiField20;
                *(uint64_t*)(fields + 2) = aP0.Point.uiKey0;
                *(uint64_t*)(fields + 4) = aP0.Point.uiKey1;
                *(uint64_t*)(fields + 6) = aP0.Point.uiKey2;
                *(uint64_t*)(fields + 8) = aP0.Point.uiKey3;
                *(uint64_t*)(fields + 10) = aP0.Point.uiKey4;
                *(uint64_t*)(fields + 12) = aP0.Point.uiKey5;
                *(uint32_t*)(fields + 14) = aP0.Point.uiField58;
                *(uint32_t*)(fields + 15) = aP0.Point.uiField5c;
                *(bhkNPCollisionObject**)(fields + 16) = aP0.spColObj.m_pObject;
                bhkNPCollisionObject* object = aP0.spColObj.m_pObject;
                if (object != nullptr)
                    _InterlockedIncrement(&object->m_uiRefCount);
                *(bhkNPCollisionObject**)(fields + 16) = object;
            }
            state += 32;
            fields += 32;
        }
    }
}
}   // namespace f4m_141e1c190

// @f4 0x141e1c240
namespace f4m_141e1c240 {
struct Entry_141e1c240 {
    char unused0[0x50];
    uint32_t id;
    char unused54[0x2C];
};

struct Array_141e1c240 {
    Entry_141e1c240* data;
    void* unused8;
    uint32_t count;
};

// Returns the index of the first entry from `start` on whose id (+0x50) is the key, or -1.
int FUN_141e1c240(const Array_141e1c240* array, const uint32_t* key, uint32_t start)
{
    int found = -1;
    for (uint32_t i = start; i < array->count && found == -1; ++i) {
        if (array->data[i].id == *key) {
            found = i;
        }
    }
    return found;
}
}   // namespace f4m_141e1c240

// @f4 0x141e1c290
namespace f4m_141e1c290 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace BSContainer
{
    enum ForEachResult
    {
        ForEachResult_Continue = 1,
        ForEachResult_Stop = 2
    };
}

namespace bhkCharacterPointCollector
{
    struct CollisionData
    {
        uint8_t unknown000[0x80];
    };

    class CollisionHandlerFunc
    {
    public:
        BSContainer::ForEachResult operator()(CollisionData& data);
    };
}

class BSTArray
{
public:
    BSContainer::ForEachResult FUN_141e1c290(bhkCharacterPointCollector::CollisionHandlerFunc& functor);

    bhkCharacterPointCollector::CollisionData* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

BSContainer::ForEachResult BSTArray::FUN_141e1c290(bhkCharacterPointCollector::CollisionHandlerFunc& functor)
{
    BSContainer::ForEachResult result = BSContainer::ForEachResult_Continue;
    bhkCharacterPointCollector::CollisionData* begin = count == 0 ? 0 : data;
    bhkCharacterPointCollector::CollisionData* end = count == 0 ? 0 : data + count;
    for (bhkCharacterPointCollector::CollisionData* element = begin; element != end; ++element)
    {
        result = functor(*element);
        if (result != BSContainer::ForEachResult_Continue)
            break;
    }
    return result;
}
}   // namespace f4m_141e1c290

// @f4 0x141e1c300
namespace f4m_141e1c300 {
// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141e1c300Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A reference-counted collision object.  src: PC_PDB_2019 bhkNPCollisionObject (NiRefObject count at 0x08)
class bhkNPCollisionObject {
public:
    virtual ~bhkNPCollisionObject();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer<bhkNPCollisionObject>
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        T* object = other.m_pObject;
        if (object) {
            object->IncRefCount();
        }
        m_pObject = object;
    }

    T* m_pObject;
};

// One body of a collision result.  src: PC_PDB_2019 hknpCollisionResult::BodyInfo
struct Unknown141e1c300BodyInfo {
    uint32_t m_bodyId;
    uint16_t m_shapeMaterialId;
    uint32_t m_shapeKey;
    uint32_t m_shapeCollisionFilterInfo;
    uint64_t m_shapeUserData;
};

// A collision query result.  src: PC_PDB_2019 hknpCollisionResult
struct Unknown141e1c300CollisionResult {
    __m128 m_position;
    __m128 m_normal;
    float m_fraction;
    Unknown141e1c300BodyInfo m_queryBodyInfo;
    Unknown141e1c300BodyInfo m_hitBodyInfo;
    uint32_t m_queryType;
    uint32_t m_hitResult;
};

// One collected collision.  src: PC_PDB_2019 bhkCharacterPointCollector::CollisionData
struct Unknown141e1c300CollisionData {
    uint32_t eColState;
    Unknown141e1c300CollisionResult Point;
    NiPointer<bhkNPCollisionObject> spColObj;
};

// A BSTArray<NiPointer<bhkNPCollisionObject> > on the heap allocator.
class Unknown141e1c300ObjectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef NiPointer<bhkNPCollisionObject> Item;

    void Add(const Item& item)
    {
        Unknown141e1c300Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Item));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Item*>(data) + index) Item(item);
        }
    }
};

// The lambda: collects the collision object of every collision.
struct Unknown141e1c300Lambda {
    Unknown141e1c300ObjectArray& rObjects;

    BSContainer::ForEachResult operator()(const Unknown141e1c300CollisionData& data) const
    {
        rObjects.Add(data.spColObj);
        return BSContainer::kContinue;
    }
};

// A position in the array.
template <class T>
class Unknown141e1c300Iterator {
public:
    explicit Unknown141e1c300Iterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    Unknown141e1c300Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown141e1c300Iterator& other) const { return item != other.item; }

    T* item;
};

// The 16-byte aligned heap block of a BSTArray.  src: PC_PDB_2019 BSTAlignedHeapArrayAllocator<16>::Allocator
class Unknown141e1c300Allocator {
public:
    void* data;
    uint32_t capacity;
};

// A BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>.
class Unknown141e1c300Array : public Unknown141e1c300Allocator, public BSTArrayBase {
public:
    typedef Unknown141e1c300CollisionData Item;

    Unknown141e1c300Iterator<const Item> begin() const
    {
        const Item* first = nullptr;
        if (size) {
            first = static_cast<const Item*>(data);
        }
        return Unknown141e1c300Iterator<const Item>(first);
    }
    Unknown141e1c300Iterator<const Item> end() const
    {
        const Item* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Item*>(data) + size;
        }
        return Unknown141e1c300Iterator<const Item>(last);
    }

    // Calls the lambda on every item until it asks to stop.
    // src: PC_PDB_2019 0x141e1c300 (BSTArray<bhkCharacterPointCollector::CollisionData>::ForEach<lambda>)
    BSContainer::ForEachResult FUN_141e1c300(const Unknown141e1c300Lambda& functor) const;
};

BSContainer::ForEachResult Unknown141e1c300Array::FUN_141e1c300(const Unknown141e1c300Lambda& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (const Item& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            result = BSContainer::kStop;
            break;
        }
    }
    return result;
}
}   // namespace f4m_141e1c300

// @f4 0x141e1c440
namespace f4m_141e1c440 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b114f0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_141e1c440(RecordArray* self)
{
    FUN_141b114f0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141e1c440

// @f4 0x141e1c580
namespace f4m_141e1c580 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void FUN_141b10fc0(void*);
void FUN_141b11720(Object*);
void FUN_141b11790(Object*);

void FUN_141e1c580(Object* apArg1)
{
    Object3* value7 = (Object3*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object3* value6 = (Object3*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = &apArg1->m0->m70;
            int value2 = apArg1->m10;
            Object3* cur = (Object3*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object4* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x80);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        FUN_141b11720(apArg1);
        apArg1->m10 = 0;
        value7 = value6;
    }
    FUN_141b10fc0(&apArg1->m10);
    FUN_141b11790(apArg1);
}
}   // namespace f4m_141e1c580

// @f4 0x141e1c6c0
namespace f4m_141e1c6c0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x70];
	NiRefObject* p70;
};


Object* FUN_141e1c6c0(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p70 = apThis->p70)
	{
		if (_InterlockedDecrement(&p70->m_uiRefCount) == 0)
			p70->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141e1c6c0

// @f4 0x141e1c730
namespace f4m_141e1c730 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void FUN_141e1af90(void* p);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* FUN_141e1c730(void* p, uint32_t flags) {
    FUN_141e1af90(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
        r->m_heap->blockFree(p, 0x3f0);
    }
    return p;
}
}   // namespace f4m_141e1c730

// @f4 0x141e1c780
namespace f4m_141e1c780 {
extern void FUN_141e1c190(uint8_t*, uint32_t, uint32_t, const void*);
extern const void* const DAT_142c6b140[];

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertAlignedArrayValueOfSize80(uint8_t* fields, const void* value) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x80);
    if (index != UINT32_MAX) {
        FUN_141e1c190(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_141e1c780

// @f4 0x141e1c7f0
namespace f4m_141e1c7f0 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize80(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x80);
}
}   // namespace f4m_141e1c7f0

// @f4 0x141e1c830
namespace f4m_141e1c830 {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

class bhkCharacterPointCollector
{
public:
    // An element of the array; its fields are not identified yet.
    struct CollisionData
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        NiPointer<NiRefObject> unk70;
        uint64_t unk78;
    };
};

// The block of a BSTArray with aligned elements.  src: PC_PDB_2019 (class name)
class BSTAlignedHeapArrayAllocatorBase
{
public:
    void Deallocate();

    void* data;
    uint32_t capacity;
};

// src: PC_PDB_2019 (class name)
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    class Allocator : public BSTAlignedHeapArrayAllocatorBase
    {
    };
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x141e1c830
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool freeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        if (freeMemory) {
            this->Deallocate();
        }
        size = 0;
    }
}

template void BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear(bool);
}   // namespace f4m_141e1c830

// @f4 0x141e1c8b0
namespace f4m_141e1c8b0 {
struct RefObj_141e1c8b0 {
    virtual ~RefObj_141e1c8b0();
    virtual void DeleteThis();
    long refCount;
};

struct Elem_141e1c8b0 {
    uint64_t head[14];
    RefObj_141e1c8b0* ptr;
    uint64_t tail;
    ~Elem_141e1c8b0() {
        RefObj_141e1c8b0* o = ptr;
        if (o && _InterlockedDecrement(&o->refCount) == 0) {
            o->DeleteThis();
        }
    }
};

struct Arr_141e1c8b0 {
    Elem_141e1c8b0* data;
    uint32_t cap;
    uint32_t extra;
    uint32_t size;
    void DestructItems(uint32_t idx, uint32_t count);
};

// src: PC_PDB_2019 0x141e1c8b0
void Arr_141e1c8b0::DestructItems(uint32_t idx, uint32_t count) {
    Elem_141e1c8b0* p = &data[idx];
    for (uint32_t i = 0; i < count; ++i) {
        p->~Elem_141e1c8b0();
        ++p;
    }
}
}   // namespace f4m_141e1c8b0

// @f4 0x141e1c910
namespace f4m_141e1c910 {
// A 128-byte element.
struct Item141e1c910 {
    char bytes[0x80];
};

// A BSTArray of 128-byte items: the heap block, then the element count.
struct ItemArray141e1c910 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10

    void FUN_141e1c910(uint32_t destIndex, uint32_t srcIndex, uint32_t count);
};

// BSTArray<T>::MoveItems for 128-byte items: move `count` items from `srcIndex` to `destIndex`.
void ItemArray141e1c910::FUN_141e1c910(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    base.MoveItems(allocator.data, destIndex, srcIndex, count, sizeof(Item141e1c910));
}
}   // namespace f4m_141e1c910

// @f4 0x141e1c940
namespace f4m_141e1c940 {
// The base of intrusively reference-counted scene objects.  src: modding community
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (IsZero(count)) {
            DeleteThis();
        }
    }

    // Whether a reference count has run out.
    static bool IsZero(const long& count) { return count == 0; }

    volatile long refCount;
};

// A counted reference to a scene object.  src: modding community
template <class Type>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    Type* object;
};

// A 0x80-byte element that holds a counted reference at 0x70.
struct Element {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    NiPointer<NiRefObject> object;
    uint64_t unk78;
};

// An array of such elements, laid out as the engine's dynamic array.
struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    Element* Elements() { return static_cast<Element*>(data); }

    // Destroys `count` elements starting at index `start`.
    void DestroyItems(uint32_t start, uint32_t count)
    {
        Element* items = Elements() + start;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~Element();
        }
    }

    void FUN_141e1c940(uint32_t index, uint32_t count);
};

// Removes `count` elements starting at `index`: destroys them and closes the gap. Removing every element just
// empties the array.
void ElementArray::FUN_141e1c940(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            DestroyItems(0, size);
            size = 0;
        }
    } else {
        DestroyItems(index, count);
        MoveItems(data, index, index + count, size - index - count, sizeof(Element));
        size -= count;
    }
}
}   // namespace f4m_141e1c940

// @f4 0x141e1ca30
namespace f4m_141e1ca30 {
typedef uint64_t code_t(...);


void* FUN_141e1c940(int64_t *a1,uint32_t a2,uint32_t a3);

int64_t * FUN_141e1ca30(int64_t *a1,int64_t *a2,int64_t *a3)
{
  
  union { uint64_t u1; unsigned char pad_1[8]; };
  
    u1 = (*a3 - *a1) >> 7;
    FUN_141e1c940(a1,0xffffffff & u1,1);
    int64_t * ret_p2;
    if ((int)a1[2] == 0) {
      *a2 = 0;
      { ret_p2 = a2; goto exit_p2; }
    }
    *a2 = (u1 & 0xffffffff) * 0x80 + *a1;
  ret_p2 = a2;
  exit_p2:
  return ret_p2;
}
}   // namespace f4m_141e1ca30

// @f4 0x141e1caa0
namespace f4m_141e1caa0 {
typedef uint64_t code_t(...);


void* FUN_141e1cb10(int64_t *a1,uint32_t a2,uint32_t a3);

int64_t * FUN_141e1caa0(int64_t *a1,int64_t *a2,int64_t *a3)
{
  
  union { uint64_t u1; unsigned char pad_1[8]; };
  
    u1 = (*a3 - *a1) >> 7;
    FUN_141e1cb10(a1,0xffffffff & u1,1);
    int64_t * ret_p2;
    if ((int)a1[2] == 0) {
      *a2 = 0;
      { ret_p2 = a2; goto exit_p2; }
    }
    *a2 = (u1 & 0xffffffff) * 0x80 + *a1;
  ret_p2 = a2;
  exit_p2:
  return ret_p2;
}
}   // namespace f4m_141e1caa0

// @f4 0x141e1cb10
namespace f4m_141e1cb10 {
struct RefObject
{
    virtual void vf0();
    virtual void vf1();
    long refcount;
};

struct CollisionData
{
    uint8_t pad0[0x70];
    RefObject* pntr;
    uint8_t pad78[8];
};

class CollisionArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void RemoveFast(uint32_t aiIndex, uint32_t aiHowMany);
};

void CollisionArray::RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t rest = size - aiIndex - aiHowMany;
    uint32_t count = (rest < aiHowMany) ? rest : aiHowMany;

    CollisionData* pItem = (CollisionData*)data + aiIndex;
    for (uint32_t i = 0; i < aiHowMany; ++i)
    {
        RefObject* obj = pItem[i].pntr;
        if (obj)
        {
            long refs = _InterlockedDecrement(&obj->refcount);
            if (refs == 0)
                obj->vf1();
        }
    }

    MoveItems(data, aiIndex, size - count, count, 0x80);
    size -= aiHowMany;
}
}   // namespace f4m_141e1cb10

// @f4 0x141e1cbc0
namespace f4m_141e1cbc0 {
struct Sub_141e1cbc0
{
    uint32_t unk00;
    uint16_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
};

struct Entry_141e1cbc0
{
    __m128 unk00;
    __m128 unk10;
    uint32_t unk20;
    Sub_141e1cbc0 unk28;
    Sub_141e1cbc0 unk40;
    uint64_t unk58;
};

struct EntryArray_141e1cbc0
{
    Entry_141e1cbc0* data;
    int32_t size;
    uint32_t flags;
};

extern "C" void FUN_1414d7200(void* lock, EntryArray_141e1cbc0* array, uint32_t count);

static inline void InitSubHead_141e1cbc0(Sub_141e1cbc0* sub)
{
    sub->unk00 = 0x7fffffff;
    sub->unk08 = 0xffffffffu;
}

static inline void InitSubTail_141e1cbc0(Sub_141e1cbc0* sub)
{
    sub->unk04 = 0xffff;
    sub->unk0c = 0;
    sub->unk10 = 0;
}

Entry_141e1cbc0* FUN_141e1cbc0(EntryArray_141e1cbc0* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(lock, array, 0x60);

    Entry_141e1cbc0* entry = array->data + array->size;
    if (entry != 0)
    {
        uint64_t zero = 0;
        entry->unk20 = 0x7f7fffee;
        entry->unk58 = zero;
        uint16_t ones = 0xffff;
        entry->unk00 = _mm_setzero_ps();
        entry->unk10 = _mm_setzero_ps();
        InitSubHead_141e1cbc0(&entry->unk28);
        entry->unk28.unk04 = ones;
        entry->unk28.unk0c = 0;
        entry->unk28.unk10 = zero;
        InitSubHead_141e1cbc0(&entry->unk40);
        entry->unk40.unk04 = ones;
        entry->unk40.unk0c = 0;
        entry->unk40.unk10 = zero;
    }

    return array->data + array->size++;
}
}   // namespace f4m_141e1cbc0

// @f4 0x141e1ccf0
namespace f4m_141e1ccf0 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

struct Object2
{
    __m128 m0;
    __m128 m10;
    int m20;
    uint8_t pad24[0x4];
    int m28;
    unsigned short m2c;
    uint8_t pad2e[0x2];
    unsigned int m30;
    int m34;
    void* m38;
    int m40;
    unsigned short m44;
    uint8_t pad46[0x2];
    unsigned int m48;
    int m4c;
    void* m50;
    void* m58;
};

extern unsigned char DAT_14382a4d0[];
void FUN_1414d7200(void*, Object*, int);

void* FUN_141e1ccf0(Object* apArg1)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        FUN_1414d7200(DAT_14382a4d0, apArg1, 0x60);
    }
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 96));
    if (sub != 0)
    {
        sub->m20 = 0x7f7fffee;
        (&sub->m58)[0] = 0;
        (&sub->m0)[0] = _mm_setzero_ps();
        sub->m10 = _mm_setzero_ps();
        (&sub->m28)[0] = 0x7fffffff;
        sub->m30 = 0xffffffff;
        sub->m2c = 0xffff;
        sub->m34 = 0;
        sub->m38 = 0;
        sub->m40 = 0x7fffffff;
        sub->m48 = 0xffffffff;
        sub->m44 = 0xffff;
        sub->m4c = 0;
        sub->m50 = 0;
    }
    void* value4 = (uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 96);
    apArg1->m8 = apArg1->m8 + 1;
    return value4;
}
}   // namespace f4m_141e1ccf0

// @f4 0x141e1cda0
namespace f4m_141e1cda0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    uint8_t pad34[0x4];
    void* m38; // +0x38
    uint8_t pad40[0xf8];
    unsigned char m138; // +0x138
};


extern unsigned char DAT_142e9b010[];
void FUN_141a6c670(Object*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_141e1cda0(Object* apArg1)
{
    void* value = apArg1->m38;
    apArg1->m0 = DAT_142e9b010;
    if (value != 0)
    {
        if (apArg1->m138 != 0)
        {
            apArg1->m138 = 0;
        }
        HkRemoveReference(value);
        apArg1->m38 = 0;
    }
    apArg1->m30 = 0x7fffffff;
    FUN_141a6c670(apArg1);
}
}   // namespace f4m_141e1cda0

// @f4 0x141e1ce60
namespace f4m_141e1ce60 {
// Base of the engine's reference-counted objects; the destructor keeps the
// live-object count.  src: shared symbol map (??_7NiRefObject@@6B@)
extern uint32_t DAT_145c08e70;
extern "C" long _InterlockedDecrement(long volatile* value);
extern "C" long _InterlockedCompareExchange(long volatile* destination, long exchange, long comparand);

class NiRefObject {
public:
    virtual ~NiRefObject() throw()
    {
        _InterlockedDecrement((long*)&DAT_145c08e70);
    }

    uint32_t m_uiRefCount;   // +0x08
};

// A physics object that takes part in reference counting: the low half of the
// word at +0x08 is the number of owning references, the high half is zero for
// an object that is not tracked.  src: reasoned name (the atomics and the
// initial value 0xffff0001 the constructor writes)
class hkReferencedObject {
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Destroy();

    union RefCountWord {
        uint32_t value;   // +0x08 the word the atomics compare and swap
        struct {
            uint16_t referenceCount;    // +0x08 number of owning references
            uint16_t memSizeAndFlags;   // +0x0a zero when the object is not tracked
        };
    };

    RefCountWord refCount;   // +0x08
};

// The owning pointer the character side keeps on a physics object. Clearing it
// drops the reference; the object is destroyed with the last one.  src: reasoned
// name (the atomics; the shared symbol map's NiRefObjectPtr)
class NiRefObjectPtr {
public:
    ~NiRefObjectPtr() throw() { Clear(); }

    void Clear()
    {
        hkReferencedObject* object = m_pObject;
        if (object != 0 && object->refCount.memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = object->refCount.value;
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1u) & 0xFFFFu);
            } while (_InterlockedCompareExchange((long*)&object->refCount.value,
                                                 (long)newValue, (long)oldValue) != (long)oldValue);
            if ((uint16_t)newValue == 0)
                object->Destroy();
        }
        m_pObject = 0;
    }

    hkReferencedObject* m_pObject;   // +0x00
};

void FUN_141e1af90(void* collector);
extern uint32_t DAT_146577330;

// The collector that gathers the character's contacts.  src: reasoned name
// (it is destroyed from the character proxy and its own body releases the
// contacts it holds)
class bhkCharacterPointCollector {
public:
    ~bhkCharacterPointCollector() throw() { FUN_141e1af90(this); }

    uint64_t m_words[160];
};

// The character shape proxy the controller keeps: the physics proxy object it
// drives and the point collector for its contacts.
// src: RTTI (??_7bhkCharacterProxy@@6B@)
class bhkCharacterProxy : public NiRefObject {
public:
    ~bhkCharacterProxy() throw();

    NiRefObjectPtr m_characterProxy;         // +0x10
    uint64_t m_unk18;                        // +0x18
    bhkCharacterPointCollector m_collector;  // +0x20
};

bhkCharacterProxy::~bhkCharacterProxy()
{
    m_characterProxy.Clear();
    --DAT_146577330;
}
}   // namespace f4m_141e1ce60
