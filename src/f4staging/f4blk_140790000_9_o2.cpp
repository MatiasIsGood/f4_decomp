// src/f4staging/f4blk_140790000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x140799080
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_140799080 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_140799080(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_140799080
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1407990a0
namespace f4m_1407990a0 {
extern float DAT_142c48d68;

void FUN_1407990a0(uint64_t arg1, float arg2, uint64_t arg3)
{
    *reinterpret_cast<uint8_t*>(arg1 + 0x3b) = (*reinterpret_cast<const uint8_t*>(arg1 + 0x3b) & 0xfc);
    *reinterpret_cast<uint8_t*>(arg1 + 0x3b) = (*reinterpret_cast<const uint8_t*>(arg1 + 0x3b) | static_cast<uint8_t>(arg3));
    if (!(static_cast<uint32_t>(arg3) == 0)) {
        if (!(!(arg2 > _mm_cvtss_f32(_mm_setzero_ps())))) {
            *reinterpret_cast<float*>(arg1 + 0x44) = arg2;
            return;
        }
        const float value3 = DAT_142c48d68;
        *reinterpret_cast<float*>(arg1 + 0x44) = value3;
        return;
    }
    const float value3 = DAT_142c48d68;
    *reinterpret_cast<float*>(arg1 + 0x44) = value3;
    return;
}
}   // namespace f4m_1407990a0

// @f4 0x1407990d0
namespace f4m_1407990d0 {
struct Tag {};

struct Object;
struct Object2;

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct Object2
{
    float m0;
    float m4;
    float m8;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c496c8[];
extern unsigned char DAT_142c4a948[];
int FUN_141b10d80(void*, void*, int, int);
void* FUN_142488de0(void*, void*);
void* FUN_1424891c0(void*);
void* FUN_1424cace0(void*, void*, void*);

int FUN_1407990d0(Object* aP0, void* aP1, Object2* apArg1, Tag)
{
    StackObj30 tmp;
    unsigned char tmp2[48];
    StackObj20 tmp3;
    int value = aP0->m8;
    tmp.m8 = aP0;
    tmp.m0 = DAT_142c4a948;
    unsigned int result = FUN_141b10d80(&aP0->m10, &tmp, value, 0x48);
    tmp.m0 = DAT_142c496c8;
    void* value8 = apArg1;
    if (result != -1)
    {
        float value3 = apArg1->m4;
        tmp3.m0 = apArg1->m0;
        float value4 = apArg1->m8;
        tmp3.m4 = value3;
        tmp3.m8 = value4;
        void* result2 = FUN_142488de0(tmp2, aP1);
        uint64_t idx = result;
        void* target = (uint8_t*)aP0->m0 + idx * 72;
        if (target != 0)
        {
            FUN_1424cace0(target, result2, &tmp3);
        }
        FUN_1424891c0(result2);
        value8 = result2;
    }
    FUN_1424891c0(aP1);
    return result;
}
}   // namespace f4m_1407990d0

// @f4 0x1407991a0
namespace f4m_1407991a0 {
extern "C" void FUN_1424cace0(void* self, void* a, void* b);
extern "C" void FUN_1424891c0(void* self);

struct Cls_1407991a0 {
    void* data;
};

extern "C" void FUN_1407991a0(Cls_1407991a0* self, uint32_t index, uint32_t count, void* a, void* b)
{
    uint8_t* rbx = static_cast<uint8_t*>(self->data) + static_cast<uint64_t>(index) * 0x48;
    if (count != 0) {
        uint64_t edi = count;
        do {
            if (rbx != nullptr) {
                FUN_1424cace0(rbx, a, b);
            }
            rbx += 0x48;
            --edi;
        } while (edi != 0);
    }
    FUN_1424891c0(a);
}
}   // namespace f4m_1407991a0

// @f4 0x140799210
namespace f4m_140799210 {
class PathingRequestClosePoint;
namespace { class PathBuilderClosePointPath; }

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

extern const void* DAT_142d01440[];   // vtable of the close-point path builder factory

// Registers a close-point path builder factory under its type id, growing the registry until the insert succeeds.
void** FUN_140799210(void** self, unsigned int typeId)
{
    *self = (void*)DAT_142d01440;
    const unsigned int key = typeId;
    void* factory = self;
    char* registry = FUN_14028a4f0() + 8;
    unsigned int hashOut;
    FUN_141b107a0(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!FUN_140289100(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        FUN_14028a780(registry);
    }
    return self;
}
}   // namespace f4m_140799210

// @f4 0x1407992e0
namespace f4m_1407992e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1407992e0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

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
}   // namespace f4m_1407992e0

// @f4 0x140799330
namespace f4m_140799330 {
struct PositionVector {
    float x;
    float y;
    float z;
};

struct PositionedEntryValue {
    float unknown00;
    float unknown04;
    float unknown08;
    float unknown0c;
    void* unknown10;
    void* unknown18;
    void* reference;
    uint16_t unknown28;
    uint8_t unknown2a;
    uint8_t unknown2b;
};

struct PositionedEntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

class PositionedEntryOwner;

PositionedEntryValue* FUN_142488de0(PositionedEntryValue* destination, const PositionedEntryValue* source);
uint32_t FUN_1407990d0(PositionedEntryArray* entries, PositionedEntryValue* value, const PositionVector* position);

// src: reasoned name from copying the value and appending it with its position.
uint32_t AddPositionedEntry(PositionedEntryOwner* owner, const PositionedEntryValue* value,
                            const PositionVector& position)
{
    PositionVector coordinates;
    coordinates.x = position.x;
    coordinates.y = position.y;
    coordinates.z = position.z;

    PositionedEntryValue storage;
    PositionedEntryValue* copy = FUN_142488de0(&storage, value);
    PositionedEntryArray* entries = reinterpret_cast<PositionedEntryArray*>(
        reinterpret_cast<unsigned char*>(owner) + 0x90);
    return FUN_1407990d0(entries, copy, &coordinates);
}
}   // namespace f4m_140799330

// @f4 0x140799380
namespace f4m_140799380 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t FUN_140799380();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140799380()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 72);
}
}   // namespace f4m_140799380

// @f4 0x1407993c0
namespace f4m_1407993c0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* pool, int* initFlag) throw();
void FUN_141b0f2e0(void* pool, void* ptr, int flags) throw();

struct PathingRequest
{
    virtual void* DeleteThis(unsigned int flags) throw();
    virtual int GetTypeID() const throw();
    volatile long refCount;
};

struct PathingRequestClosePoint : PathingRequest
{
};

struct PathBuilderClosePointPath;
void FUN_14249c4f0(PathBuilderClosePointPath* path) throw();

struct PathBuilderClosePointPath
{
    volatile long refCount;
};

struct PathingRequestPtr
{
    PathingRequest* ptr;
};

struct ClosePointRequestPtr
{
    PathingRequestClosePoint* ptr;
    ClosePointRequestPtr(PathingRequestClosePoint* request) : ptr(request)
    {
        if (ptr)
            _InterlockedIncrement((long*)&ptr->refCount);
    }
    ~ClosePointRequestPtr()
    {
        PathingRequestClosePoint* request = ptr;
        if (request && _InterlockedDecrement((long*)&request->refCount) == 0)
            request->DeleteThis(1);
    }
};

struct ClosePointPathPtr
{
    PathBuilderClosePointPath* ptr;
    ClosePointPathPtr(const ClosePointPathPtr& other);
    ~ClosePointPathPtr()
    {
        PathBuilderClosePointPath* path = ptr;
        if (path && _InterlockedDecrement((long*)&path->refCount) == 0) {
            FUN_14249c4f0(path);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, path, 0);
        }
    }
};

int FUN_14078e840() throw();
bool FUN_1407994a0(void* builders, const ClosePointRequestPtr& request, ClosePointPathPtr& path) throw();

struct ClosePointPathBuilderFactory
{
    void* vtable;
    char builders;
    bool BuildPath(const PathingRequestPtr& request, ClosePointPathPtr path) throw();
};

// src: reasoned name; owner RTTI AutoRegisterPathBuilderFactory<PathingRequestClosePoint, PathBuilderClosePointPath>, slot 1
bool ClosePointPathBuilderFactory::BuildPath(const PathingRequestPtr& request, ClosePointPathPtr path) throw()
{
    bool result;
    if (request.ptr && request.ptr->GetTypeID() == FUN_14078e840())
        result = FUN_1407994a0(&builders, ClosePointRequestPtr(static_cast<PathingRequestClosePoint*>(request.ptr)), path);
    else
        result = false;
    return result;
}
}   // namespace f4m_1407993c0

// @f4 0x140799960
namespace f4m_140799960 {
// A point (three floats) passed by value.
struct P9960Point {
    float x;   // 00
    float y;   // 04
    float z;   // 08

    P9960Point(float x, float y, float z) : x(x), y(y), z(z) {}
};

// A key made from a name (0x30 bytes).
struct P9960Key {
    char unk00[0x30];   // 00
};

// The object being reset: a part at +0x08 and the point table at +0x90.
struct P9960Target {
    char unk00[0x08];    // 00
    char part[0x88];     // 08
    char points[0x08];   // 90
};

// What the visitor captures: the source object (its name at +0x10).
struct P9960Capture {
    char* source;   // 00
};

extern float DAT_145c08da0;  // the default point's x
extern float DAT_145c08da4;  // the default point's y
extern float DAT_145c08da8;  // the default point's z

void* FUN_142488de0(P9960Key* key, const void* name);                 // makes a key from a name
void FUN_140288d40(void* part, void* key);                            // clears the part's entry for a key
void FUN_14249cb80(P9960Target* target, uint32_t unk1, uint32_t unk2); // refreshes the target
void FUN_1407990d0(void* points, void* key, P9960Point* point);       // sets the point for a key

// src: reasoned name (a capturing visitor; the real name is not known yet).
// Clears the target's entries for the source's name twice, refreshes the target, then sets the name's point to the
// default point twice. Always continues.
bool FUN_140799960(P9960Capture* capture, P9960Target** target)
{
    const void* name = capture->source + 0x10;
    P9960Key key;
    P9960Target* object = *target;
    FUN_140288d40(object->part, FUN_142488de0(&key, name));
    object = *target;
    FUN_140288d40(object->part, FUN_142488de0(&key, name));
    FUN_14249cb80(*target, 0, 1);
    {
        object = *target;
        P9960Point point(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8);
        FUN_1407990d0(object->points, FUN_142488de0(&key, name), &point);
    }
    {
        object = *target;
        P9960Point point(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8);
        FUN_1407990d0(object->points, FUN_142488de0(&key, name), &point);
    }
    return true;
}
}   // namespace f4m_140799960

// @f4 0x140799ab0
namespace f4m_140799ab0 {
extern const unsigned char DAT_142d01470[];

struct IPathBuilderFactoryBase
{
    const void* vftable;
};

// One slot of the factory scatter table: identifier -> factory, chained to the next slot.
struct PathBuilderFactoryEntry
{
    unsigned int identifier;
    const IPathBuilderFactoryBase* factory;
    PathBuilderFactoryEntry* next;
};

// BSTStaticHashMapBase<unsigned int, const IPathBuilderFactoryBase*, 64>: inline storage, table header, entries.
struct PathBuilderFactoryMap
{
    PathBuilderFactoryEntry staticEntries[64];
    unsigned int padding;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    PathBuilderFactoryEntry* sentinel;
    PathBuilderFactoryEntry* entries;
};

struct NoOpPreviousValueFunctor
{
};

extern "C" void* FUN_14028a4f0();
extern "C" void FUN_141b107a0(unsigned int* aiCRC, unsigned int aData, unsigned int aiCRCStart);
extern "C" bool FUN_140289100(PathBuilderFactoryMap* map, PathBuilderFactoryEntry* entries, unsigned int hash,
                              const unsigned int* key, const IPathBuilderFactoryBase* const* value,
                              NoOpPreviousValueFunctor* previous);
extern "C" void FUN_14028a780(PathBuilderFactoryMap* map);

struct AutoRegisterPathBuilderFactory
{
    const void* vftable;

    AutoRegisterPathBuilderFactory(unsigned int aIdentifier);
};

// src: PC_PDB_2019 0x140799ab0
AutoRegisterPathBuilderFactory::AutoRegisterPathBuilderFactory(unsigned int aIdentifier)
{
    unsigned int identifier = aIdentifier;
    vftable = DAT_142d01470;
    const IPathBuilderFactoryBase* factory = reinterpret_cast<const IPathBuilderFactoryBase*>(this);
    PathBuilderFactoryMap* map = reinterpret_cast<PathBuilderFactoryMap*>(static_cast<uint8_t*>(FUN_14028a4f0()) + 8);

    unsigned int crc;
    FUN_141b107a0(&crc, identifier, 0);
    unsigned int hash = crc;

    NoOpPreviousValueFunctor previous;
    while (!FUN_140289100(map, map->entries, hash, &aIdentifier, &factory, &previous))
        FUN_14028a780(map);
}
}   // namespace f4m_140799ab0

// @f4 0x140799b70
namespace f4m_140799b70 {
// The builder table the factory registers into; only the fields the factory
// touches are modelled.  src: reasoned name
struct PathBuilderBase {
    char pad00[4];       // 0x000
    uint32_t mask;       // 0x004
    uint32_t count;      // 0x008
    char pad0c[4];       // 0x00c
    void* head;          // 0x010
    char pad18[0x600];   // 0x018
    void* buckets;       // 0x618
};

// The registered path-builder factory object.  src: RTTI (class key)
struct PathingFactory {
    void* vtable;        // 0x000
};

extern "C" void* FUN_14028a4f0();
extern "C" void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);
extern "C" bool FUN_140289100(PathBuilderBase* self, void* buckets, uint32_t hash,
                              const int* key, void** owner, uint8_t* flag);
extern "C" void FUN_14028a780(PathBuilderBase* self);
extern "C" char DAT_142d014a0[];

// Registers the path-builder factory in the global builder table and returns it.
// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestRotate, PathBuilderRotatePath>)
PathingFactory* FUN_140799b70(PathingFactory* self, int kind)
{
    int key = kind;
    self->vtable = DAT_142d014a0;
    void* owner = self;

    PathBuilderBase* base = (PathBuilderBase*)((char*)FUN_14028a4f0() + 8);

    uint32_t hash;
    FUN_141b107a0(&hash, (uint32_t)key, 0);
    uint32_t id = hash;

    uint8_t flag;
    while (!FUN_140289100(base, base->buckets, id, &kind, &owner, &flag))
        FUN_14028a780(base);

    return self;
}
}   // namespace f4m_140799b70

// @f4 0x140799c30
namespace f4m_140799c30 {
// src: PC_PDB_2019 0x140799c30

class PathingRequestStopMoving {};

class IPathBuilderFactoryBase {
public:
    void* vftable;
};

namespace {
class PathBuilderStopMovingPath {};
}

struct PathBuilderFactoryEntry;

struct PathBuilderFactoryScatterTable {
    struct NoOpPreviousValueFunctor {};

    uint8_t pad00[0x618];
    PathBuilderFactoryEntry* pEntries;
};

struct PathBuilderFactoryManager {
    uint8_t pad00[8];
    PathBuilderFactoryScatterTable kTable;
};

extern "C" {
extern void* DAT_142d01488[];
PathBuilderFactoryManager* FUN_14028a4f0();
bool FUN_140289100(
    PathBuilderFactoryScatterTable* apTable,
    PathBuilderFactoryEntry* apEntries,
    uint32_t auiHash,
    const uint32_t& arKey,
    const IPathBuilderFactoryBase* const& arValue,
    PathBuilderFactoryScatterTable::NoOpPreviousValueFunctor& arFunctor);
void FUN_14028a780(PathBuilderFactoryScatterTable* apTable);
void FUN_141b107a0(uint32_t& arCRC, uint32_t aData, uint32_t aSeed);
}

template <class TRequest, class TBuilder>
class AutoRegisterPathBuilderFactory : public IPathBuilderFactoryBase, public TBuilder {
public:
    AutoRegisterPathBuilderFactory(unsigned int aIdentifier);
};

// src: PC_PDB_2019 0x140799c30
template <>
AutoRegisterPathBuilderFactory<PathingRequestStopMoving, PathBuilderStopMovingPath>::AutoRegisterPathBuilderFactory(unsigned int aIdentifier) {
    vftable = DAT_142d01488;
    uint32_t uiId = aIdentifier;
    const IPathBuilderFactoryBase* pFactory = this;
    PathBuilderFactoryScatterTable* pTable = &FUN_14028a4f0()->kTable;
    uint32_t uiCRC;
    FUN_141b107a0(uiCRC, uiId, 0);
    uint32_t uiHash = uiCRC;
    PathBuilderFactoryScatterTable::NoOpPreviousValueFunctor kFunctor;
    while (!FUN_140289100(pTable, pTable->pEntries, uiHash, aIdentifier, pFactory, kFunctor)) {
        FUN_14028a780(pTable);
    }
}
}   // namespace f4m_140799c30

// @f4 0x140799da0
namespace f4m_140799da0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140799da0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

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
}   // namespace f4m_140799da0

// @f4 0x140799df0
namespace f4m_140799df0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140799df0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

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
}   // namespace f4m_140799df0

// @f4 0x140799e40
namespace f4m_140799e40 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140799e40(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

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
}   // namespace f4m_140799e40

// @f4 0x140799eb0
namespace f4m_140799eb0 {
extern unsigned DAT_1438cce00;  // src: PC_PDB_2019, uiinitFence

// src: PC_PDB_2019
class MemoryManager {
public:
    void Deallocate(void* memory, bool alignmentRequired) throw();

protected:
    static void UpdateInitState(char* storage, unsigned* initFence) throw();

    friend class BSPathingSolution;
};

extern MemoryManager DAT_1438cc980;  // src: PC_PDB_2019, cbuffer

// src: RTTI
class BSPathingRequest {
public:
    virtual ~BSPathingRequest() throw();
    virtual unsigned QClassType() const throw();  // src: reasoned name for the virtual type query

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    long DecRefCount() { return _InterlockedDecrement(&refCount); }

protected:
    long refCount;  // src: reasoned name from intrusive reference counting
};

// src: PC_PDB_2019
class PathingRequest : public BSPathingRequest {
public:
    long DecRefCount() { return _InterlockedExchangeAdd(&refCount, -1) - 1; }
};

extern "C" unsigned FUN_14077b640() throw();

// src: PC_PDB_2019
class BSPathingSolution {
public:
    ~BSPathingSolution() throw();

    long DecRefCount() { return _InterlockedDecrement(&refCount); }

    static void operator delete(void* memory) throw() {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(memory, false);
    }

private:
    long refCount;  // src: reasoned name from intrusive reference counting
};

// src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* ptr) {
        if (ptr) {
            ptr->IncRefCount();
        }
    }

    template <class T>
    static void Release(T* ptr) {
        if (ptr && ptr->DecRefCount() == 0) {
            delete ptr;
        }
    }
};

// src: PC_PDB_2019
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* ptr) throw() : pPtr(ptr) { RefCount::Acquire(pPtr); }
    BSTSmartPointer(const BSTSmartPointer& other) throw() : pPtr(other.pPtr) {
        RefCount::Acquire(pPtr);
    }
    ~BSTSmartPointer() throw() { RefCount::Release(pPtr); }

    T* get() const { return pPtr; }

private:
    T* pPtr;
};

// src: PC_PDB_2019
class BSPathBuilder {
public:
    BSPathBuilder(const BSTSmartPointer<BSPathingRequest>& request,
                  const BSTSmartPointer<BSPathingSolution>& solution) throw();
    virtual ~BSPathBuilder() throw();
    virtual bool BuildPath() throw();

private:
    // The builder owns this state. Its fields are accessed by its out-of-line members.
    std::aligned_storage<0x58, 8>::type state;
};

namespace {
// src: PC_PDB_2019
class PathBuilderPathingRequest {
protected:
    bool BuildPath(const BSTSmartPointer<PathingRequest>& request,
                   const BSTSmartPointer<BSPathingSolution>& solution) const throw() {
        BSPathBuilder builder(request.get(), solution);
        return builder.BuildPath();
    }
};
}  // namespace

// src: RTTI
class IPathBuilderFactoryBase {
public:
    virtual ~IPathBuilderFactoryBase();
    virtual bool BuildPath(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                           BSTSmartPointer<BSPathingSolution> aspRetSolution) const throw() = 0;
};

// src: PC_PDB_2019
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory : public IPathBuilderFactoryBase, private Builder {
public:
    virtual bool BuildPath(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                           BSTSmartPointer<BSPathingSolution> aspRetSolution) const throw();
};

// src: PC_PDB_2019 0x140799eb0
template <>
bool AutoRegisterPathBuilderFactory<PathingRequest, PathBuilderPathingRequest>::BuildPath(
    const BSTSmartPointer<BSPathingRequest>& aspRequest,
    BSTSmartPointer<BSPathingSolution> aspRetSolution) const throw() {
    bool builtPath;
    if (aspRequest.get() && aspRequest.get()->QClassType() == FUN_14077b640()) {
        BSTSmartPointer<PathingRequest> request(static_cast<PathingRequest*>(aspRequest.get()));
        builtPath = PathBuilderPathingRequest::BuildPath(request, aspRetSolution);
    } else {
        builtPath = false;
    }
    return builtPath;
}
}   // namespace f4m_140799eb0
