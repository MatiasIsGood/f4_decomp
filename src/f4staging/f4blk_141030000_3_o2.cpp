// src/f4staging/f4blk_141030000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSScrapArray.h"

// @f4 0x141033280
namespace f4m_141033280 {
class BSReadWriteLock
{
public:
    void FUN_141b109b0();
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockValue;
};

struct WriteLockScope
{
    BSReadWriteLock* lock;
};

struct RegisteredItem
{
    uint32_t id;
};

struct ItemTable
{
    void FUN_14103c880(const uint32_t& key, RegisteredItem* item);
};

struct ItemGroup
{
    void* unk00;
    ItemTable items;
};

struct ItemRegistry
{
    uint8_t unk00[0x40];
    BSReadWriteLock lock;

    ItemGroup* FUN_141036af0(const void* owner);
    void FUN_141033280(const void* owner, RegisteredItem* item);
};

void ItemRegistry::FUN_141033280(const void* owner, RegisteredItem* item)
{
    WriteLockScope scope = { &lock };
    scope.lock->FUN_141b109b0();
    FUN_141036af0(owner)->items.FUN_14103c880(item->id, item);
    if (scope.lock)
        scope.lock->UnlockWrite();
}
}   // namespace f4m_141033280

// @f4 0x1410333c0
namespace f4m_1410333c0 {
inline void* operator new(size_t, void* p) throw() { return p; }
inline void operator delete(void*, void*) throw() {}

class Actor;
class CombatMember;
struct BSTObjectArenaScrapAlloc;

struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};

class Actor {
public:
    char m_pad[0x20];
    BSHandleRefObject m_refObject;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    ~NiPointer() throw() {
        if (m_pObject) {
            BSHandleRefObject* rc = &m_pObject->m_refObject;
            long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
            if (((prev - 1) & 0x3ff) == 0) {
                ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
            }
        }
    }
};

template <class T>
class CombatHandlePtr {
public:
    NiPointer<T> spObject;
    T* pObject;

    operator T*() const throw() {
        return pObject;
    }
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;

    BSTTuple() throw() {}
    BSTTuple(T1 const& a_first, T2 const& a_second) throw() : first(a_first), second(a_second) {}
};

template <class T, class Allocator, int PageSize>
class BSTObjectArena {
private:
    void* Reserve();

public:
    char m_pad[0x38];
    unsigned int m_uiCount;

    template <class T1, class T2>
    unsigned int Add(T1 aP0, T2 aP1) throw();
};

// src: PC_PDB_2019 0x1410333c0
template <class T, class Allocator, int PageSize>
template <class T1, class T2>
unsigned int BSTObjectArena<T, Allocator, PageSize>::Add(T1 aP0, T2 aP1) throw()
{
    T* item = (T*)Reserve();
    if (item) {
        new (item) T(aP0, aP1);
    }
    return m_uiCount - 1;
}

template unsigned int BSTObjectArena<BSTTuple<Actor*, CombatMember*>, BSTObjectArenaScrapAlloc, 32>::Add<CombatHandlePtr<Actor>, CombatMember*>(CombatHandlePtr<Actor>, CombatMember*) throw();
}   // namespace f4m_1410333c0

// @f4 0x141033430
namespace f4m_141033430 {
extern void* DAT_142c49db8[];
extern uint32_t FUN_141b10d80(BSTArrayBase* base, void* functor, uint32_t capacity, uint32_t itemSize);

class Object_141033430
{
public:
    void* heap;                          
    void** elements;                     
    uint32_t capacity;                   
};

struct Object2_141033430
{
    float x; 
    float y; 
    float z; 
};

struct ScrapPointArray_141033430 : Object_141033430, BSTArrayBase
{
};

struct Functor_141033430
{
    void** vptr;
    Object_141033430* allocator;
};

uint32_t FUN_141033430(ScrapPointArray_141033430* array, const __m128& value)
{
    void** vtable = DAT_142c49db8;
    const uint32_t available = array->capacity;
    Functor_141033430 functor;
    functor.allocator = array;
    functor.vptr = vtable;
    const uint32_t index = FUN_141b10d80(static_cast<BSTArrayBase*>(array), &functor, available, sizeof(Object2_141033430));
    if (index != uint32_t(-1))
    {
        __m128 temp = value;
        Object2_141033430* slot = reinterpret_cast<Object2_141033430*>(array->elements) + index;
        if (slot)
        {
            slot->x = temp.m128_f32[0];
            slot->y = temp.m128_f32[1];
            slot->z = temp.m128_f32[2];
        }
    }
    return index;
}
}   // namespace f4m_141033430

// @f4 0x141033610
namespace f4m_141033610 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t FUN_1410334c0(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void FUN_141033610(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = FUN_1410334c0(sorter, data, low, high);
            if (pivot != 0)
                FUN_141033610(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_141033610

// @f4 0x1410336c0
namespace f4m_1410336c0 {
float FUN_1410b6a90(uint64_t, uint64_t);

uint64_t FUN_1410336c0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const float callResult1 = FUN_1410b6a90(value2, value1);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = 0;
    *reinterpret_cast<float*>(arg1) = callResult1;
    return arg1;
}
}   // namespace f4m_1410336c0

// @f4 0x1410336f0
namespace f4m_1410336f0 {
extern "C" {
    float FUN_1410b6ad0(void* param1, void* param2);
}

struct TargetObject {
    float unk_field_0;
    uint32_t unk_field_4;
};

void* FUN_1410336f0(TargetObject* self, void* param_rdx, void* param_r8) {
    void* param_rax = *(void**)param_rdx;
    float result_xmm0 = FUN_1410b6ad0(param_rax, param_r8);
    self->unk_field_4 = 0;
    self->unk_field_0 = result_xmm0;
    return self;
}
}   // namespace f4m_1410336f0

// @f4 0x141033720
namespace f4m_141033720 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

class Actor;
template<class T, class U>
struct BSTTuple {
    T first;
    U second;
    BSTTuple(const BSTTuple& other) : first(other.first), second(other.second) {}
};
typedef BSTTuple<Actor*, float> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x141033720
void BSTArray<Entry, BSScrapArrayAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace f4m_141033720

// @f4 0x141033830
namespace f4m_141033830 {
// src: PC_PDB_2019 0x141033830
// BSTArray<CombatSearchLocation,BSTArrayHeapAllocator>::ConstructItems<CombatSearchLocation const&>
// (Game/AI/Combat/CombatGroup.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

class TESForm;

struct BGSWorldLocation {
    NiPoint3 Point;
    TESForm* pSpace;
};

struct AITimeStamp {
    float fTime;
};

template <class T>
struct CombatFlagsT {
    T value;
};

class CombatSearchLocation {
public:
    BGSWorldLocation WorldLoc;
    unsigned int hActor;
    int eType;
    AITimeStamp fTimeStamp;
    float fRadius;
    CombatFlagsT<int> Flags;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::ConstructItems<const CombatSearchLocation&>(unsigned int, unsigned int, const CombatSearchLocation&);
}   // namespace f4m_141033830

// @f4 0x141033a00
namespace f4m_141033a00 {
// src: PC_PDB_2019 0x141033a00
// BSTArray<CombatTarget,BSTArrayHeapAllocator>::ConstructItems<CombatTarget const&>
// (Game/AI/Combat/CombatGroup.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

class TESForm;

struct BGSWorldLocation {
    NiPoint3 Point;
    TESForm* pSpace;
};

struct AITimeStamp {
    float fTime;
};

struct ActorHandle {
    unsigned int iBits;
    ActorHandle() {}
    ActorHandle(const ActorHandle& o) : iBits(o.iBits) {}
};

template <class T>
struct CombatFlagsT {
    T value;
};

class CombatActor {
public:
    ActorHandle hActor;
    float fWeightedDPS;
    float fCombatStrength;
    CombatFlagsT<int> Flags;
};

class CombatTarget : public CombatActor {
public:
    int DetectionLevel;
    float fStealthPoints;
    BGSWorldLocation LastKnownLocation;
    BGSWorldLocation LastDetectedLocation;
    BGSWorldLocation LastSeenLocation;
    BGSWorldLocation LastVisibleLocation;
    BGSWorldLocation LastAttackLocation;
    BGSWorldLocation LastDetectedEventLocation;
    AITimeStamp fLastSeenTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    AITimeStamp fLastKnownTimeStamp;
    AITimeStamp fLastAttackTimeStamp;
    AITimeStamp fLastDetectedEventTimeStamp;
    AITimeStamp fSuspectedTimeStamp;
    AITimeStamp fLostTimeStamp;
    ActorHandle hDetectingMember;
    unsigned short usAttackerCount;

    CombatTarget(const CombatTarget& o)
        : CombatActor(o), DetectionLevel(o.DetectionLevel), fStealthPoints(o.fStealthPoints),
          LastKnownLocation(o.LastKnownLocation), LastDetectedLocation(o.LastDetectedLocation),
          LastSeenLocation(o.LastSeenLocation), LastVisibleLocation(o.LastVisibleLocation),
          LastAttackLocation(o.LastAttackLocation), LastDetectedEventLocation(o.LastDetectedEventLocation),
          fLastSeenTimeStamp(o.fLastSeenTimeStamp), fLastDetectedTimeStamp(o.fLastDetectedTimeStamp),
          fLastKnownTimeStamp(o.fLastKnownTimeStamp), fLastAttackTimeStamp(o.fLastAttackTimeStamp),
          fLastDetectedEventTimeStamp(o.fLastDetectedEventTimeStamp), fSuspectedTimeStamp(o.fSuspectedTimeStamp),
          fLostTimeStamp(o.fLostTimeStamp), hDetectingMember(o.hDetectingMember),
          usAttackerCount(o.usAttackerCount)
    {
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<CombatTarget, BSTArrayHeapAllocator>::ConstructItems<const CombatTarget&>(unsigned int, unsigned int, const CombatTarget&);
}   // namespace f4m_141033a00

// @f4 0x141033bb0
namespace f4m_141033bb0 {
class ScrapHeap;
class TESForm;
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};

class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm* pSpace;
};

template<class A, class B> struct BSTTuple {
    A first;
    B second;
    BSTTuple(const A& a, const B& b) : first(a), second(b) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A, class B>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1);
};

template<class T, class Allocator>
template<class A, class B>
// src: PC_PDB_2019 0x141033bb0
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1)
{
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0, aP1);
}

template void BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::ConstructItems(
    unsigned, unsigned, float, BGSWorldLocation);
}   // namespace f4m_141033bb0

// @f4 0x141033cd0
namespace f4m_141033cd0 {
// src: reasoned name
struct RefObject
{
    uint8_t m_auGap00[8];
    long    m_nRefCount;  // 0x08
};

// src: reasoned name
struct Self
{
    RefObject** m_pArray;  // 0x00
};

// src: reasoned name — fills a range with a referenced value.
void FUN_141033cd0(Self* self, uint32_t index, uint32_t count, RefObject* value)
{
    RefObject** p = self->m_pArray + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (p)
        {
            *p = value;
            if (value)
                _InterlockedIncrement(&value->m_nRefCount);
        }
        ++p;
    }
}
}   // namespace f4m_141033cd0

// @f4 0x141033d00
namespace f4m_141033d00 {
class CombatMember;
class CombatCluster;
class ScrapHeap;
class __declspec(align(16)) NiPoint3A {
public:
    float x, y, z;
    NiPoint3A(const NiPoint3A& p) : x(p.x), y(p.y), z(p.z) {}
};
struct ClusterMember {
    CombatMember* member;
    const CombatCluster* cluster;
    NiPoint3A position;
    ClusterMember(CombatMember* m, const CombatCluster* c, const NiPoint3A& p)
        : member(m), cluster(c), position(p) {}
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A, class B, class C>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1, C aP2);
};

template<class T, class Allocator>
template<class A, class B, class C>
// src: PC_PDB_2019 0x141033d00
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1, C aP2)
{
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0, aP1, aP2);
}

template void BSTArray<ClusterMember, BSScrapArrayAllocator>::ConstructItems(
    unsigned, unsigned, CombatMember*, const CombatCluster*, NiPoint3A);
}   // namespace f4m_141033d00

// @f4 0x141033f60
namespace f4m_141033f60 {
class TESFileArray;
struct TESFileContainer { const TESFileArray* array; };
class TESForm {
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    long refCount;
    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class HandleManager;
template<class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef T Object;
};
template<class Interface>
class BSPointerHandleSmartPointer {
public:
    typename Interface::Object* ptr;
    BSPointerHandleSmartPointer(const BSPointerHandleSmartPointer& other) : ptr(other.ptr) {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~BSPointerHandleSmartPointer() throw() {
        if (ptr)
            ptr->DecRefCount();
    }
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > DoorPtr;
struct CombatSearchDoor {
    unsigned doorHandle, linkedDoorHandle;
    unsigned short state;
    unsigned char flags;
    void FUN_141024e10(TESObjectREFR*, TESObjectREFR*) throw();
    CombatSearchDoor(TESObjectREFR* door, const DoorPtr& linkedDoor) {
        FUN_141024e10(door, linkedDoor.ptr);
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1);
};
template<> template<>
// src: PC_PDB_2019 0x141033f60
void BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::ConstructItems<TESObjectREFR*, DoorPtr>(
    unsigned aiStartIndex, unsigned aiCount, TESObjectREFR* aP0, DoorPtr aP1) {
    CombatSearchDoor* next = static_cast<CombatSearchDoor*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) CombatSearchDoor(aP0, aP1);
}
}   // namespace f4m_141033f60
