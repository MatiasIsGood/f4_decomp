// src/f4staging/f4blk_1407a0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSSpinLock.h"

// @f4 0x1407a2000
namespace f4m_1407a2000 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407a2000(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407a2000

// @f4 0x1407a2080
namespace f4m_1407a2080 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407a2080(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407a2080

// @f4 0x1407a2110
namespace f4m_1407a2110 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1407a2110 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1407a2110 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1407a2110* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1407a2110* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1407a2110(void* context, Entry1407a2110** item)
{
    EntryManager1407a2110* manager = DAT_1438ccfd0;
    Entry1407a2110* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1407a2110

// @f4 0x1407a2160
namespace f4m_1407a2160 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407a2160(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407a2160

// @f4 0x1407a21e0
namespace f4m_1407a21e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1407a21e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407a21e0

// @f4 0x1407a2200
namespace f4m_1407a2200 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1407a2200(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407a2200

// @f4 0x1407a2270
namespace f4m_1407a2270 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1407a2270(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1407a2270

// @f4 0x1407a22b0
namespace f4m_1407a22b0 {
void FUN_1400115b0(void* apArg1);

int FUN_1407a22b0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1407a22b0

// @f4 0x1407a22f0
namespace f4m_1407a22f0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1407a22f0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1407a22f0

// @f4 0x1407a23a0
namespace f4m_1407a23a0 {
// src: PC_PDB_2019 0x1407a23a0

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(NiPoint3 const& aOther) : x(aOther.x), y(aOther.y), z(aOther.z) {}

    float x;    // 0x00
    float y;    // 0x04
    float z;    // 0x08
};

class BSPathingAvoidNode
{
public:
    BSPathingAvoidNode(NiPoint3 aPosition, float aRadius, float aHeight)
        : position(aPosition), fRadius(aRadius), fHeight(aHeight), uiFlags(0) {}

    NiPoint3 position;   // 0x00
    NiPoint3 normal;     // 0x0c
    float fRadius;       // 0x18
    float fHeight;       // 0x1c
    uint32_t uiFlags;    // 0x20
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    template <class A, class B, class C>
    void ConstructItem(uint32_t index, A aP0, B aP1, C aP2)
    {
        T* pEntry = static_cast<T*>(data) + index;
        if (pEntry)
            new (pEntry) T(aP0, aP1, aP2);
    }

    template <class A, class B, class C>
    unsigned int Add(A aP0, B aP1, C aP2)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, capacity, sizeof(T));
        if (index != uint32_t(-1))
            ConstructItem(index, aP0, aP1, aP2);
        return index;
    }

    BSTArrayBase base;  // 0x10
};

template unsigned int BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::Add<NiPoint3, float, float>(NiPoint3, float, float);
}   // namespace f4m_1407a23a0

// @f4 0x1407a2450
namespace f4m_1407a2450 {
// src: PC_PDB_2019 0x1407a2450
// BSTArray<PathBuilderFlight::ActionInfo,BSScrapArrayAllocator>::ConstructItems<PathBuilderFlight::ActionInfo const&>
// (Shared/Pathfinding/Builders/PathBuilderFlight.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

struct NiQuaternion {
    float w, x, y, z;
    NiQuaternion() {}
    NiQuaternion(const NiQuaternion& o) : w(o.w), x(o.x), y(o.y), z(o.z) {}
};

class TESIdleForm;

namespace PathBuilderFlight {
class ActionInfo {
public:
    const TESIdleForm* pIdle;
    NiPoint3 Translation;
    NiQuaternion Rotation;
    float fDuration;
    float fAverageSpeed;
};
}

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

template void BSTArray<PathBuilderFlight::ActionInfo, BSScrapArrayAllocator>::ConstructItems<const PathBuilderFlight::ActionInfo&>(unsigned int, unsigned int, const PathBuilderFlight::ActionInfo&);
}   // namespace f4m_1407a2450

// @f4 0x1407a2650
namespace f4m_1407a2650 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};

class BSPathingAvoidNode {
    enum AVOID_NODE_TYPE { kPoint };
    NiPoint3 Point1, Point2;
    float fRadius, fCost;
    AVOID_NODE_TYPE eType;
public:
    BSPathingAvoidNode(const NiPoint3& point, float radius, float cost)
        : Point1(point), fRadius(radius), fCost(cost), eType(kPoint) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2);
};

template<> template<>
// src: PC_PDB_2019 0x1407a2650
void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::ConstructItems<NiPoint3, float, float>(
    unsigned aiStartIndex, unsigned aiCount, NiPoint3 aP0, float aP1, float aP2)
{
    BSPathingAvoidNode* next = static_cast<BSPathingAvoidNode*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSPathingAvoidNode(aP0, aP1, aP2);
}
}   // namespace f4m_1407a2650

// @f4 0x1407a27b0
namespace f4m_1407a27b0 {
class Visitor
{
public:
    uint32_t FUN_1407a1c40(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t FUN_1407a27b0(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::FUN_1407a27b0(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->FUN_1407a1c40(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1407a27b0

// @f4 0x1407a2830
namespace f4m_1407a2830 {
class PathingRequestFly;
class PathBuilderFlight
{
public:
    class PathBuilderFlyPath;
};

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestFly, PathBuilderFlight::PathBuilderFlyPath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = FUN_14028a4f0() + 8;
    unsigned int hashOut;
    FUN_141b107a0(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!FUN_140289100(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        FUN_14028a780(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestFly, PathBuilderFlight::PathBuilderFlyPath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1407a2830

// @f4 0x1407a28f0
namespace f4m_1407a28f0 {
void* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* out, unsigned int key, unsigned int seed);
bool FUN_140289100(void* table, void* nodes, unsigned int hash, unsigned int* key, void** value, void* slot);
void FUN_14028a780(void* table);

// One node of the pathing factory's class map.
struct PathBuilderFactoryNode {
    unsigned int key;
    void* value;
    PathBuilderFactoryNode* next;
};

// Open bucket table whose 64 nodes are stored inline in the object.
class PathBuilderFactoryTable {
public:
    unsigned int unk00;
    unsigned int bucketCount;
    unsigned int freeCount;
    unsigned int unk0C;
    PathBuilderFactoryNode* sentinel;
    PathBuilderFactoryNode nodes[64];
    PathBuilderFactoryNode* nodesPtr;
};

class PathingFactoryManager {
public:
    BSSpinLock lock;
    PathBuilderFactoryTable table;
};

// Vtable of AutoRegisterPathBuilderFactory<PathingRequestFlyAction,
// PathBuilderFlight::PathBuilderFlyActionPath>.  src: RTTI
extern char DAT_142d016d0;

__forceinline bool InsertWithGrow(PathBuilderFactoryTable* table, unsigned int hash, unsigned int* key, void** value)
{
    bool slot;
    while (!FUN_140289100(table, table->nodesPtr, hash, key, value, &slot))
    {
        FUN_14028a780(table);
    }
    return true;
}

// Installs the fly-action path-builder factory vtable and registers the class id
// with the pathing factory manager's class map.
// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestFlyAction, PathBuilderFlight::PathBuilderFlyActionPath>)
void* RegisterFlyActionPathBuilderFactory(void* object, unsigned int classID)
{
    unsigned int hashKey = classID;
    *(void**)object = &DAT_142d016d0;
    void* self = object;
    PathingFactoryManager* manager = (PathingFactoryManager*)FUN_14028a4f0();
    PathBuilderFactoryTable* table = &manager->table;
    unsigned int hash;
    FUN_141b107a0(&hash, hashKey, 0);
    InsertWithGrow(table, hash, &classID, &self);
    return object;
}
}   // namespace f4m_1407a28f0

// @f4 0x1407a29b0
namespace f4m_1407a29b0 {
class PathingRequestFlyHover;
class PathBuilderFlight
{
public:
    class PathBuilderFlyHoverPath;
};

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestFlyHover, PathBuilderFlight::PathBuilderFlyHoverPath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = FUN_14028a4f0() + 8;
    unsigned int hashOut;
    FUN_141b107a0(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!FUN_140289100(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        FUN_14028a780(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestFlyHover, PathBuilderFlight::PathBuilderFlyHoverPath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1407a29b0

// @f4 0x1407a2a70
namespace f4m_1407a2a70 {
class PathingRequestFlyLand;
class PathBuilderFlight
{
public:
    class PathBuilderFlyLandPath;
};

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestFlyLand, PathBuilderFlight::PathBuilderFlyLandPath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = FUN_14028a4f0() + 8;
    unsigned int hashOut;
    FUN_141b107a0(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!FUN_140289100(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        FUN_14028a780(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestFlyLand, PathBuilderFlight::PathBuilderFlyLandPath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1407a2a70

// @f4 0x1407a2b30
namespace f4m_1407a2b30 {
class PathingRequestFlyOrbit;
class PathBuilderFlight
{
public:
    class PathBuilderFlyOrbitPath;
};

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestFlyOrbit, PathBuilderFlight::PathBuilderFlyOrbitPath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = FUN_14028a4f0() + 8;
    unsigned int hashOut;
    FUN_141b107a0(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!FUN_140289100(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        FUN_14028a780(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestFlyOrbit, PathBuilderFlight::PathBuilderFlyOrbitPath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1407a2b30

// @f4 0x1407a2bf0
namespace f4m_1407a2bf0 {
class PathingRequestFlyTakeOff;
class PathBuilderFlight
{
public:
    class PathBuilderFlyTakeOffPath;
};

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestFlyTakeOff, PathBuilderFlight::PathBuilderFlyTakeOffPath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = FUN_14028a4f0() + 8;
    unsigned int hashOut;
    FUN_141b107a0(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!FUN_140289100(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        FUN_14028a780(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestFlyTakeOff, PathBuilderFlight::PathBuilderFlyTakeOffPath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1407a2bf0

// @f4 0x1407a2cb0
namespace f4m_1407a2cb0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void* storage;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<T, BSScrapArrayAllocator> for elements of 0x30 bytes.
struct ScrapRecordArray : BSScrapArrayAllocator, BSTArrayBase
{
};

BSTArrayBase* FUN_141b10d00(BSTArrayBase* size);
bool FUN_141b10d50(BSTArrayBase* size, BSTArrayBase::IAllocatorFunctor* allocator,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array with room for initialCapacity elements.
ScrapRecordArray* FUN_1407a2cb0(ScrapRecordArray* array, uint32_t initialCapacity)
{
    array->heap = 0;
    array->storage = 0;
    array->capacity = 0;
    FUN_141b10d00(array);
    ScrapAllocatorFunctor allocator(array);
    const uint32_t elementSize = 0x30;
    FUN_141b10d50(array, &allocator, initialCapacity, elementSize);
    return array;
}
}   // namespace f4m_1407a2cb0

// @f4 0x1407a2d20
namespace f4m_1407a2d20 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<NiPoint3>: a BSTArray<NiPoint3, BSScrapArrayAllocator>.
class NiPoint3ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    NiPoint3ScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
NiPoint3ScrapArray* NiPoint3ScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 12  /* sizeof(NiPoint3) */);
    return this;
}
}   // namespace f4m_1407a2d20

// @f4 0x1407a2d90
namespace f4m_1407a2d90 {
void FUN_1407a2ea0(void* apThis);

void* FUN_1407a2d90(void* apThis)
{
	FUN_1407a2ea0(apThis);
	return apThis;
}
}   // namespace f4m_1407a2d90

// @f4 0x1407a2dc0
namespace f4m_1407a2dc0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<PathBuilderFlight::ActionInfo, BSScrapArrayAllocator>
class PathBuilderFlight_ActionInfoScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    PathBuilderFlight_ActionInfoScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
PathBuilderFlight_ActionInfoScrapBSTArray* PathBuilderFlight_ActionInfoScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 48  /* sizeof(PathBuilderFlight::ActionInfo) */);
    return this;
}
}   // namespace f4m_1407a2dc0

// @f4 0x1407a2e30
namespace f4m_1407a2e30 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<NiPoint3, BSScrapArrayAllocator>
class NiPoint3ScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    NiPoint3ScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
NiPoint3ScrapBSTArray* NiPoint3ScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 12  /* sizeof(NiPoint3) */);
    return this;
}
}   // namespace f4m_1407a2e30

// @f4 0x1407a2ea0
namespace f4m_1407a2ea0 {
extern "C" {
    extern void* DAT_142c49db8[];
    void __fastcall FUN_141b10d00(void* scrap);
    bool __fastcall FUN_141b10d50(void* scrap, void* functor, uint32_t count, uint32_t elemSz);
}

struct _1407a2ea0_Functor {
    void* vtbl;
    void* target;
};

struct _1407a2ea0_Arr {
    void* data;
    uint64_t f08;
    uint32_t f10;
    uint8_t pad14[4];
    uint32_t size;

    // src: reasoned name
    _1407a2ea0_Arr* __fastcall InitCap(uint32_t a, uint32_t b);
};

// Initializes scrap array fields and reserves capacity up to max(a, b).
_1407a2ea0_Arr* __fastcall _1407a2ea0_Arr::InitCap(uint32_t a, uint32_t b) {
    data = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&size);
    _1407a2ea0_Functor fn;
    fn.vtbl = DAT_142c49db8;
    size = 0;
    fn.target = this;
    if (FUN_141b10d50(&size, &fn, (a > b) ? a : b, 12)) {
        if (b != 0) {
            size = b;
        }
    }
    return this;
}
}   // namespace f4m_1407a2ea0
