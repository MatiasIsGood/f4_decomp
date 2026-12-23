// src/f4staging/f4blk_140800000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include <windows.h>

// @f4 0x140809020
namespace f4m_140809020 {
void FUN_1408090a0(void* apThis);

void* FUN_140809020(void* apThis)
{
	FUN_1408090a0(apThis);
	return apThis;
}
}   // namespace f4m_140809020

// @f4 0x140809040
namespace f4m_140809040 {
void FUN_1408090a0(void*);

void* FUN_140809040(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1408090a0(ptr);
    return apArg1;
}
}   // namespace f4m_140809040

// @f4 0x140809060
namespace f4m_140809060 {
void FUN_1408090a0(void*);

void* FUN_140809060(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1408090a0(ptr);
    return apArg1;
}
}   // namespace f4m_140809060

// @f4 0x140809080
namespace f4m_140809080 {
void FUN_1408090a0(void* apThis);

void* FUN_140809080(void* apThis)
{
	FUN_1408090a0(apThis);
	return apThis;
}
}   // namespace f4m_140809080

// @f4 0x1408090a0
namespace f4m_1408090a0 {
extern char DAT_14374b534;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* manager, void* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* FUN_1408090a0(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &DAT_14374b534;
    Entry* entries;
    if (requested != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<Entry*>(FUN_141b0efd0(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace f4m_1408090a0

// @f4 0x1408093b0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1408093b0 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90

struct hkcdRay {
    hkVector4f m_origin, m_direction, m_invDirection;
    void setEndPoints(const hkVector4f& start, const hkVector4f& end) {

        hkVector4f delta;
        delta.setSub(end, start);
        setOriginDirection(start,delta,hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
    void setOriginDirection(const hkVector4f& start, const hkVector4f& direction, const hkSimdFloat32& fraction) {
        hkVector4f dir;
        dir.setXYZ_W(direction,fraction);
        dir.zeroIfTrue(dir.equalZero());
        hkVector4f inv;
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
        m_direction = dir;
        m_invDirection = inv;
        m_origin = start;
    }
};
class hknpCollisionFilter;
struct hknpQueryFilterData {
    hkHandle<unsigned short,0xffff,struct MaterialTag> m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    hknpQueryFilterData() : m_materialId(hkHandle<unsigned short,0xffff,struct MaterialTag>::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    hknpCollisionQuery() { m_filter=0; m_levelOfDetail=0; }
};
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
        hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUlong> m_shapeUserData;
        void reset() {
            m_bodyId = m_bodyId.invalid(); m_shapeKey = ~0u; m_shapeMaterialId = m_shapeMaterialId.invalid();
            m_shapeCollisionFilterInfo = 0; m_shapeUserData = 0;
        }
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    unsigned m_hitResult;
    hknpCollisionResult() { reset(); }
    void reset() {
        m_queryType = 0; m_hitResult = 0;
        m_position.setZero(); m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.reset(); m_hitBodyInfo.reset();
    }
};

struct hknpRayCastQueryResult : hknpCollisionResult {};
struct hknpRayCastQuery : hknpCollisionQuery {
    hkcdRay m_ray;
    unsigned m_flags;
    hknpRayCastQuery() : m_flags(0) {}
};
class hknpBSWorld : public hkReferencedObject {};
class hknpCollisionQueryCollector;
class CFilter {
public:
    unsigned uiFilter;
};
class bhkPickData {
public:
    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    unsigned eCollectorType;
    bool IncrementPickTime, AllowFailedPicks, bPickFailed;
    bhkPickData(CFilter aiFilter, const hkVector4f& arFrom, const hkVector4f& arTo);
};

// src: PC_PDB_2019 0x1408093b0
bhkPickData::bhkPickData(CFilter aiFilter, const hkVector4f& arFrom, const hkVector4f& arTo) : CustomCollideLayers(0), pnpCollector(0), eCollectorType(3),
        IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false) {
        npCastQuery.m_filterData.m_collisionFilterInfo = aiFilter.uiFilter;
        npCastQuery.m_ray.setEndPoints(arFrom, arTo);
    }
}   // namespace f4m_1408093b0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x140809610
namespace f4m_140809610 {
// src: reasoned name. A 0x28-byte polymorphic item stored in place in the array.
class InPlaceArrayItem28 {
public:
    virtual ~InPlaceArrayItem28();

    char unk08[0x20];  // 08
};

// A BSTArray of 0x28-byte polymorphic items on the engine heap.
struct InPlaceItemArray28 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void FUN_141b10fc0(BSTArrayBase* base);                  // BSTArrayBase's destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// src: reasoned name (the destructor of a BSTArray of in-place polymorphic items, one instance of the template, written out
// as a free function). Destroys every item in place, frees the block, then runs the base destructors.
void FUN_140809610(InPlaceItemArray28* array)
{
    InPlaceArrayItem28* items = static_cast<InPlaceArrayItem28*>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            items->~InPlaceArrayItem28();
        }
        array->Deallocate();
        array->size = 0;
    }
    FUN_141b10fc0(array);
    FUN_141b11250(array);
}
}   // namespace f4m_140809610

// @f4 0x1408096e0
namespace f4m_1408096e0 {
struct Entry
{
    void* key;
    void* value;
    Entry* next;
};

struct TableSize
{
    uint32_t capacity;
    uint32_t freeCount;
};

struct ScatterTable
{
    uint32_t allocatorFlags;
    TableSize size;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14080a700(void** key, void** value);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeEntries(Entry* entries)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, entries, false);
}

void FUN_1408096e0(ScatterTable* table)
{
    Entry* entry = table->entries;
    const uint64_t emptySize = 0;
    if (entry)
    {
        uint32_t remaining = table->size.capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                FUN_14080a700(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        FreeEntries(table->entries);
        memcpy(&table->size, &emptySize, sizeof(table->size));
        table->entries = 0;
    }
    else
    {
        memcpy(&table->size, &emptySize, sizeof(table->size));
    }
    table->nextFree = 0;
}
}   // namespace f4m_1408096e0

// @f4 0x140809810
namespace f4m_140809810 {
struct Object;

struct Member18_Object
{
	char data[0x28];
};

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18_Object k18;
	Member40_Object k40;
};

extern unsigned __int64 DAT_1459d7600;
extern void* DAT_142d05718[];
void FUN_140809610(void*);
void FUN_1408096e0(void*);

void FUN_140809810(Object* apThis)
{
	FUN_140809610(&apThis->k40);
	FUN_1408096e0(&apThis->k18);
	DAT_1459d7600 = 0;
	apThis->pVtable = DAT_142d05718;
}
}   // namespace f4m_140809810

// @f4 0x1408098b0
namespace f4m_1408098b0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_1408098b0(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace f4m_1408098b0

// @f4 0x1408098f0
namespace f4m_1408098f0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_1408098f0(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace f4m_1408098f0

// @f4 0x140809930
namespace f4m_140809930 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_140809930(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace f4m_140809930

// @f4 0x1408099f0
namespace f4m_1408099f0 {
struct UnkTyped_1408099f0
{
    void* type;  // 00
};

struct UnkOwner_1408099f0
{
    void* handler;  // 00
};

extern void* DAT_145b02e50;

UnkTyped_1408099f0* FUN_1416269a0(void* object);
int FUN_140809b90(void* handler, void* object, UnkTyped_1408099f0* typed);
int FUN_1408099f0(UnkOwner_1408099f0* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_1408099f0* typed = FUN_1416269a0(*object);
        if (typed->type == DAT_145b02e50)
        {
            result = FUN_140809b90(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_1408099f0

// @f4 0x140809a50
namespace f4m_140809a50 {
struct UnkTyped_140809a50
{
    void* type;  // 00
};

struct UnkOwner_140809a50
{
    void* handler;  // 00
};

extern void* DAT_145b02e50;

UnkTyped_140809a50* FUN_1416269a0(void* object);
int FUN_140809ce0(void* handler, void* object, UnkTyped_140809a50* typed);
int FUN_140809a50(UnkOwner_140809a50* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140809a50* typed = FUN_1416269a0(*object);
        if (typed->type == DAT_145b02e50)
        {
            result = FUN_140809ce0(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140809a50

// @f4 0x140809ab0
namespace f4m_140809ab0 {
struct UnkTyped_140809ab0
{
    void* type;  // 00
};

struct UnkOwner_140809ab0
{
    void* handler;  // 00
};

extern void* DAT_145b02e50;

UnkTyped_140809ab0* FUN_1416269a0(void* object);
int FUN_140809dc0(void* handler, void* object, UnkTyped_140809ab0* typed);
int FUN_140809ab0(UnkOwner_140809ab0* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140809ab0* typed = FUN_1416269a0(*object);
        if (typed->type == DAT_145b02e50)
        {
            result = FUN_140809dc0(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140809ab0

// @f4 0x140809b10
namespace f4m_140809b10 {
struct Context;
struct TargetObject;

// Interned engine string (one pointer into the string pool); equal strings share the pointer.
struct FixedString
{
    const char* data;

    bool operator==(const FixedString& other) const { return data == other.data; }
};

extern FixedString DAT_145b02e50;

const FixedString* FUN_1416269a0(TargetObject* object);
int FUN_140809f00(Context* context, TargetObject* object);

// Runs the check only for objects carrying the matching name; anything else passes.
int FUN_140809b10(Context** context, TargetObject** object)
{
    int result = 1;
    if (*object && *FUN_1416269a0(*object) == DAT_145b02e50)
        result = FUN_140809f00(*context, *object);
    return result;
}
}   // namespace f4m_140809b10

// @f4 0x140809b90
namespace f4m_140809b90 {
// (anonymous namespace)::ExtractFootIKGraphVarFunctor::operator() (0x140809b90): copies a graph's foot IK variables
// into the cast interface slot filed for its character.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple& operator=(const BSTTuple& arRhs)
    {
        if (&arRhs != this)
        {
            first = arRhs.first;
            second = arRhs.second;
        }
        return *this;
    }

    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

template <unsigned int IndexBits, unsigned int AgeCountBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void V08();
    virtual void V10();
    virtual void V18();
    virtual void V20();
    virtual void V28();
    virtual void V30();
    virtual void V38();
    virtual void V40();
    virtual void V48();
    virtual void V50();
    virtual void V58();
    virtual void V60();
    virtual void V68();
    virtual void V70();
    virtual void V78();
    virtual void V80();
    virtual void V88();
    virtual void V90();
    virtual void V98();
    virtual void VA0();
    virtual bool GetGraphVariableImplBool(const BSFixedString& arVariable, bool& arbValue) const;  // a8
};

class TESObjectREFR
{
public:
    char cPad00[0x48];
    IAnimationGraphManagerHolder AnimGraphHolder;   // 48
};

class hkbCharacter
{
public:
    char cPad00[0x10];
};

class BShkbAnimationGraph
{
public:
    char cPad000[0x1c8];
    hkbCharacter CharacterInstance;     // 1c8
    char cPad1d8[0x3c9 - 0x1d8];
    bool bFootIKEnabled;                // 3c9
};

// One reference's foot IK cast interface.
struct FootIKCastInterface
{
    char cPad00[0x1e];
    void SetGraphVars(bool abFootIKEnabled, bool abLegCastResults, bool abIsSynced)
    {
        bFootIKEnabledInGraph = abFootIKEnabled;
        bLegCastResults = abLegCastResults;
        bIsSynced = abIsSynced;
    }

    bool bFootIKEnabledInGraph; // 1e
    bool bLegCastResults;       // 1f
    bool bIsSynced;             // 20
    char cPad21[0x7];
};

template <class T>
class CastInterfaceArray
{
public:
    T& operator[](unsigned int auiIndex) { return pData[auiIndex]; }

    T* pData;
};

// the graph variables read
extern const BSFixedString DAT_145a587f0;
extern const BSFixedString DAT_145a587f8;
extern const BSFixedString DAT_145a58800;

namespace
{
    // Copies each graph's foot IK variables into the reference's cast interface.
    class ExtractFootIKGraphVarFunctor
    {
    public:
        BSContainer::ForEachResult operator()(BShkbAnimationGraph& arhkbGraph);

        BSTHashMap<const hkbCharacter*, BSTTuple<BSPointerHandle<TESObjectREFR>, int> >* pFootIKData;  // 00
        CastInterfaceArray<FootIKCastInterface>* pCastInterfaces;                                    // 08
        TESObjectREFR* pRef;                                                                         // 10
    };
}

// src: PC_PDB_2019 0x140809b90
BSContainer::ForEachResult ExtractFootIKGraphVarFunctor::operator()(BShkbAnimationGraph& arhkbGraph)
{
    BSTTuple<BSPointerHandle<TESObjectREFR>, int> refrAndCastInterfIdx;
    if (pFootIKData->GetValue(&arhkbGraph.CharacterInstance, refrAndCastInterfIdx) && refrAndCastInterfIdx.second != -1)
    {
        bool bfootIKEnabledInGraph = false;
        bool blegCastResults = false;
        bool bisSynced = false;
        pRef->AnimGraphHolder.GetGraphVariableImplBool(DAT_145a587f0, bfootIKEnabledInGraph);
        if (arhkbGraph.bFootIKEnabled)
            pRef->AnimGraphHolder.GetGraphVariableImplBool(DAT_145a587f8, blegCastResults);
        pRef->AnimGraphHolder.GetGraphVariableImplBool(DAT_145a58800, bisSynced);
        (*pCastInterfaces)[refrAndCastInterfIdx.second].SetGraphVars(bfootIKEnabledInGraph, blegCastResults, bisSynced);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140809b90

// @f4 0x140809ce0
namespace f4m_140809ce0 {
class BShkbAnimationGraph {
public:
	char pad[0x1c8];
	int characterInstance;
};

// BSCRC32::GenerateCRC  // src: PC_PDB_2019 0x141b10830
void FUN_141b10830(unsigned int& out, unsigned __int64 key, unsigned int init);

struct GraphVarValue {
	int tag;
	unsigned int index;
	GraphVarValue& operator=(const GraphVarValue& other)
	{
		if (&other != this)
			index = other.index;
		return *this;
	}
};

struct GraphVarEntry {
	unsigned __int64 key;
	GraphVarValue value;
	GraphVarEntry* next;
};

struct GraphVarMap {
	char p0[0xc];
	unsigned int size;
	char p1[8];
	GraphVarEntry* sentinel;
	char p2[8];
	GraphVarEntry* table;
	bool get(unsigned int hash, unsigned __int64 key, GraphVarValue& out)
	{
		GraphVarEntry* found = 0;
		if (table) {
			GraphVarEntry* e = &table[hash & (size - 1)];
			if (e && e->next) {
				do {
					if (e->key == key) {
						found = e;
						break;
					}
					e = e->next;
				} while (e && e != sentinel);
			}
		}
		bool hit = found != 0;
		if (hit)
			out = found->value;
		return hit;
	}
};

struct RaycastInterface {
	char p[0x1e];
	unsigned char a, b, c;
	char q[7];
};

struct RaycastInterfaceArray { RaycastInterface* data; };

struct QueryFootIKGraphVarFunctor {
	GraphVarMap& map;
	RaycastInterfaceArray* array;
	unsigned char& outA;
	unsigned char& outC;
	unsigned char& outB;
	int operator()(BShkbAnimationGraph& graph);
};

// src: PC_PDB_2019 0x140809ce0  (anonymous namespace QueryFootIKGraphVarFunctor::operator())
int QueryFootIKGraphVarFunctor::operator()(BShkbAnimationGraph& graph)
{
	GraphVarMap& table = map;
	unsigned int hash;
	FUN_141b10830(hash, (unsigned __int64)&graph.characterInstance, 0);
	GraphVarValue refrAndCastInterfIdx;
	if (table.get(hash, (unsigned __int64)&graph.characterInstance, refrAndCastInterfIdx)) {
		unsigned int idx = refrAndCastInterfIdx.index;
		if (idx != 0xFFFFFFFFu) {
			unsigned char& dstC = outC;
			unsigned char& dstB = outB;
			RaycastInterface* r = &array->data[idx];
			outA = r->a;
			dstB = r->b;
			dstC = r->c;
		}
	}
	return 1;
}
}   // namespace f4m_140809ce0

// @f4 0x140809dc0
namespace f4m_140809dc0 {
// (anonymous namespace)::RegisterFootIKDataFunctor::operator() (0x140809dc0): files a graph's character under the
// reference that owns it, unless it is filed already.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

template <unsigned int IndexBits, unsigned int AgeCountBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class hkbCharacter
{
public:
    char cPad00[0x10];
};

class BShkbAnimationGraph
{
public:
    char cPad000[0x1c8];
    hkbCharacter Character;     // 1c8
};

namespace
{
    // Files each graph's character with its owner's handle, for the foot IK update.
    class RegisterFootIKDataFunctor
    {
    public:
        BSContainer::ForEachResult operator()(BShkbAnimationGraph& arhkbGraph);

        BSTHashMap<const hkbCharacter*, BSTTuple<BSPointerHandle<TESObjectREFR>, int> >* pFootIKData;    // 00
        TESObjectREFR* pOwner;                                                                          // 08
    };
}

// src: PC_PDB_2019 0x140809dc0
BSContainer::ForEachResult RegisterFootIKDataFunctor::operator()(BShkbAnimationGraph& arhkbGraph)
{
    const hkbCharacter* pCharacter = &arhkbGraph.Character;
    BSTTuple<BSPointerHandle<TESObjectREFR>, int> kData;
    if (!pFootIKData->GetValue(pCharacter, kData))
    {
        kData.first = pOwner->GetHandle();
        kData.second = -1;
        pFootIKData->SetAt(pCharacter, kData);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140809dc0

// @f4 0x140809f00
namespace f4m_140809f00 {
extern uint32_t DAT_1438cce04;
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

struct AudioGraph_140809f00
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
    uint64_t unk70;    
    uint64_t unk78;    
    uint64_t unk80;    
    uint64_t unk88;    
    uint64_t unk90;    
    uint64_t unk98;    
    uint64_t unka0;    
    uint64_t unka8;    
    uint64_t unkb0;    
    uint64_t unkb8;    
    uint64_t unkc0;    
    uint64_t unkc8;    
    uint64_t unkd0;    
    uint64_t unkd8;    
    uint64_t unke0;    
    uint64_t unke8;    
    uint64_t unkf0;    
    uint64_t unkf8;    
    uint64_t unk100;   
    uint64_t unk108;   
    uint64_t unk110;   
    uint64_t unk118;   
    uint64_t unk120;   
    uint64_t unk128;   
    uint64_t unk130;   
    uint64_t unk138;   
    uint64_t unk140;   
    uint64_t unk148;   
    uint64_t unk150;   
    uint64_t unk158;   
    uint64_t unk160;   
    uint64_t unk168;   
    uint64_t unk170;   
    uint64_t unk178;   
    uint64_t unk180;   
    uint64_t unk188;   
    uint64_t unk190;   
    uint64_t unk198;   
    uint64_t unk1a0;   
    uint64_t unk1a8;   
    uint64_t unk1b0;   
    uint64_t unk1b8;   
    uint64_t unk1c0;   
    uint64_t hashKey;  
};

struct RefAndCast_140809f00
{
    uint32_t unk00;                  
    uint32_t refrAndCastInterfIdx;   

    RefAndCast_140809f00& operator=(const RefAndCast_140809f00& other)
    {
        if (&other != this)
        {
            unk00 = other.unk00;
            refrAndCastInterfIdx = other.refrAndCastInterfIdx;
        }
        return *this;
    }
};

struct FootIKNode_140809f00
{
    void* key;                       
    RefAndCast_140809f00 pair;       
    FootIKNode_140809f00* next;      
};

struct FootIKManager_140809f00
{
    uint64_t unk00;                  
    uint32_t unk08;                  
    uint32_t bucketCount;            
    uint32_t elementCount;           
    uint32_t unk14;                  
    FootIKNode_140809f00* sentinel;  
    uint64_t unk20;                  
    FootIKNode_140809f00* buckets;   
};

struct CastInterfElement_140809f00
{
    uint64_t unk00;      
    uint32_t field08;    
    uint32_t unk0c;      
    uint64_t field10;    
    uint32_t field18;    
    uint8_t field1c;     
    uint8_t field1d;     
    uint16_t unk1e;      
    uint64_t unk20;      
};

struct CastInterfArray_140809f00
{
    CastInterfElement_140809f00* elements;  
};

struct FootIKState_140809f00
{
    FootIKManager_140809f00* manager;        
    CastInterfArray_140809f00* array;        
};

// src: PC_PDB_2019 0x140809f00
int FUN_140809f00(FootIKState_140809f00* self, AudioGraph_140809f00* graph)
{
    FootIKManager_140809f00* manager = self->manager;
    uint64_t key = (uint64_t)&graph->hashKey;
    uint32_t crc;
    FUN_141b10830(reinterpret_cast<uint32_t*>(&(crc)), key, 0);

    FootIKNode_140809f00* buckets = manager->buckets;
    if (buckets == 0)
        return 1;

    uint32_t index = (manager->bucketCount - 1) & crc;
    FootIKNode_140809f00* node = &buckets[index];
    if (node->next == 0)
        return 1;

    FootIKNode_140809f00* previous = 0;
    do
    {
        if (node->key == (void*)key)
            goto found;
        previous = node;
        node = node->next;
    } while (node != manager->sentinel);
    goto done;

found:
    {
        RefAndCast_140809f00 savedPair;
        savedPair = node->pair;
        uint32_t refrAndCastInterfIdx = savedPair.refrAndCastInterfIdx;

        FootIKNode_140809f00* next = node->next;
        if (next == manager->sentinel)
        {
            if (previous != 0)
                previous->next = manager->sentinel;
            node->next = 0;
        }
        else
        {
            node->next = 0;
            memcpy_s(node, sizeof(FootIKNode_140809f00), next, sizeof(FootIKNode_140809f00));
            next->next = 0;
        }
        ++manager->elementCount;

        if (refrAndCastInterfIdx == 0xFFFFFFFF)
            goto done;

        CastInterfElement_140809f00* element = &self->array->elements[refrAndCastInterfIdx];
        element->field1c = 1;
        element->field1d = 1;
        uint32_t interfId = DAT_1438cce04;
        (&element->field08)[0] = interfId;
        element->field10 = 0;
        element->field18 = 0;
    }

done:
    return 1;
}
}   // namespace f4m_140809f00
