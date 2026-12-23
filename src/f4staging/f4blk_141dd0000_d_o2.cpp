// src/f4staging/f4blk_141dd0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141ddd090
namespace f4m_141ddd090 {
extern unsigned long DAT_145b02f18;   // TLS slot holding the thread's monitor stream

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* tag;
        hkUint32 time;
    };

    // Field names inferred from buffer allocation and timer writes.
    char* start;
    char* current;
    char* end;
    char* limit;

    void recordTimer(const char* tag)
    {
        if (current < limit)
        {
            TimerCommand* entry = reinterpret_cast<TimerCommand*>(current);
            entry->tag = tag;
            entry->time = static_cast<hkUint32>(__rdtsc());
            current = reinterpret_cast<char*>(entry + 1);
        }
    }
};

class hclVectorBuffer
{
public:
    void* m_data;
    hkUint32 uiUnknown08;   // meaning unknown: cleared when a shadow shares the data
    hkUint32 uiUnknown0C;   // meaning unknown
    hkUint64 uiUnknown10;   // meaning unknown
};

class hclTriangleBuffer
{
public:
    void* m_data;
    hkUint32 uiUnknown08;   // meaning unknown: cleared when a shadow shares the data
    hkUint32 uiUnknown0C;   // meaning unknown
};

class hclBuffer : public hkReferencedObject
{
public:
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual hkResult UnknownVirtual38();

    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

class hclTransformSet : public hkReferencedObject
{
public:
    virtual void UnknownVirtual20();
    virtual hkResult UnknownVirtual28();
};

class hclClothState : public hkReferencedObject
{
public:
    struct BufferEntry   // name is a guess
    {
        int iBufferIdx;   // name is a guess
        hkUint32 uiUnknown04;      // meaning unknown
        hkUint32 uiUnknown08;      // meaning unknown
        int iShadowIdx;   // name is a guess
    };

    struct TransformSetAccess
    {
        int iTransformSetIdx;   // name is a guess
        hkUint32 uiUnknown04;      // meaning unknown
        hkUint64 uiUnknown08;      // meaning unknown
        hkUint64 uiUnknown10;      // meaning unknown
        hkUint64 uiUnknown18;      // meaning unknown
    };

    hkUint64 uiUnknown10;   // meaning unknown
    hkUint64 uiUnknown18;   // meaning unknown
    hkUint64 uiUnknown20;   // meaning unknown
    hkArray<BufferEntry, hkContainerHeapAllocator> bufferEntries;                // name is a guess
    hkArray<TransformSetAccess, hkContainerHeapAllocator> transformSetEntries;    // name is a guess
};

class hclClothData : public hkReferencedObject
{
public:
    hkUint64 uiUnknown10;   // meaning unknown
    hkUint64 uiUnknown18;   // meaning unknown
    hkUint64 uiUnknown20;   // meaning unknown
    hkUint64 uiUnknown28;   // meaning unknown
    hkUint64 uiUnknown30;   // meaning unknown
    hkUint64 uiUnknown38;   // meaning unknown
    hkUint64 uiUnknown40;   // meaning unknown
    hkUint64 uiUnknown48;   // meaning unknown
    hkUint64 uiUnknown50;   // meaning unknown
    hkArray<hclClothState*, hkContainerHeapAllocator> clothStates;   // name is a guess
};

class hclWorld
{
public:
    void _returnBuffer(void* buffer);
    bool _reusingBuffers() const;
};

class hclSimClothInstance;
class hclAction;
class hclClothInstance;

class hclOperatorExecutionData
{
public:
    float m_timeStep;
    hclWorld* m_world;
    hclClothInstance* m_clothInstance;
    void* m_runtimeBuffer;
    hkBool m_onTheFlyNotifications;
    float m_stateTiming;
};

class hclClothInstance : public hkReferencedObject
{
public:
    void _postExecuteCloth(hclOperatorExecutionData& executionData);

    const hclClothData* m_clothData;
    unsigned int m_currentState;
    float m_stateTiming;
    hkArray<hclSimClothInstance*, hkContainerHeapAllocator> m_simClothInstances;
    hkArray<hclBuffer*, hkContainerHeapAllocator> m_buffers;
    hkArray<hclTransformSet*, hkContainerHeapAllocator> m_transformSets;
    hkArray<const hclAction*, hkContainerHeapAllocator> m_actions;
};

// src: PC_PDB_2019 0x141ddd090
void hclClothInstance::_postExecuteCloth(hclOperatorExecutionData& executionData)
{
    const hclClothState* state =
        executionData.m_clothInstance->m_clothData->clothStates[executionData.m_clothInstance->m_currentState];
    executionData.m_clothInstance->m_stateTiming = executionData.m_stateTiming;

    static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18))->recordTimer("TtDisplay Release");
    for (int i = 0; i < state->bufferEntries.getSize(); i++)
    {
        const hclClothState::BufferEntry& entry = state->bufferEntries[i];
        const int bufferIndex = entry.iBufferIdx;
        const int shadowIndex = entry.iShadowIdx;
        if (executionData.m_onTheFlyNotifications)
        {
            executionData.m_clothInstance->m_buffers[bufferIndex]->UnknownVirtual38();
        }
        executionData.m_clothInstance->m_buffers[bufferIndex]->m_currentShadowIndex = bufferIndex;

        if (bufferIndex != shadowIndex)
        {
            const hclBuffer* buffer = executionData.m_clothInstance->m_buffers[bufferIndex];
            hclBuffer* shadow = executionData.m_clothInstance->m_buffers[shadowIndex];
            if (shadow->m_triangles.m_data == buffer->m_triangles.m_data)
                shadow->m_triangles.uiUnknown08 = 0;
            if (shadow->m_positions.m_data == buffer->m_positions.m_data)
                shadow->m_positions.uiUnknown08 = 0;
            if (shadow->m_normals.m_data == buffer->m_normals.m_data)
                shadow->m_normals.uiUnknown08 = 0;
            if (shadow->m_tangents.m_data == buffer->m_tangents.m_data)
                shadow->m_tangents.uiUnknown08 = 0;
            if (shadow->m_biTangents.m_data == buffer->m_biTangents.m_data)
                shadow->m_biTangents.uiUnknown08 = 0;
        }
    }
    static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18))->recordTimer("Et");

    if (executionData.m_onTheFlyNotifications)
    {
        for (int i = 0; i < state->transformSetEntries.getSize(); i++)
        {
            const int transformSetIndex = state->transformSetEntries[i].iTransformSetIdx;
            executionData.m_clothInstance->m_transformSets[transformSetIndex]->UnknownVirtual28();
        }
    }

    if (executionData.m_world->_reusingBuffers())
    {
        static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18))->recordTimer("TtRuntime Buffers Release");
        executionData.m_world->_returnBuffer(executionData.m_runtimeBuffer);
        executionData.m_runtimeBuffer = 0;
        static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18))->recordTimer("Et");
    }
}
}   // namespace f4m_141ddd090

// @f4 0x141ddd2f0
namespace f4m_141ddd2f0 {
extern uint32_t DAT_145b02f18;
extern const char DAT_142e45df0[];
extern const char DAT_142c630d0[];
extern void* (*DAT_142c175d0)(uint32_t);

struct TraceEntry_141ddd2f0
{
    const char* label;
    uint32_t ticks;
    uint32_t unk0c;
};

struct TraceBuffer_141ddd2f0
{
    uint8_t unk00[0x08];
    TraceEntry_141ddd2f0* write;
    uint8_t unk10[0x08];
    TraceEntry_141ddd2f0* end;
};

static inline void PushTrace_141ddd2f0(const char* label)
{
    TraceBuffer_141ddd2f0* trace = (TraceBuffer_141ddd2f0*)DAT_142c175d0(DAT_145b02f18);
    TraceEntry_141ddd2f0* entry = trace->write;
    if (entry < trace->end)
    {
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        trace->write = entry + 1;
    }
}

struct ClothInstance_141ddd2f0;
struct World_141ddd2f0;
struct SourceGroup_141ddd2f0;
struct Item_141ddd2f0;

struct Link_141ddd2f0
{
    int32_t itemIndex;
    int32_t unk04;
    uint64_t unk08;
};

struct SourceGroup_141ddd2f0
{
    uint8_t unk00[0x18];
    int32_t* itemIndices;
    int32_t itemCount;
    int32_t unk24;
    Link_141ddd2f0* links;
    int32_t linkCount;
};

struct World_141ddd2f0
{
    uint8_t unk00[0x48];
    Item_141ddd2f0** items;
    uint8_t unk50[0x08];
    SourceGroup_141ddd2f0** groups;
};

struct ClothInstance_141ddd2f0
{
    uint8_t unk00[0x10];
    World_141ddd2f0* world;
    int32_t worldIndex;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
    Item_141ddd2f0** externalItems;
};

struct Item_141ddd2f0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual uint8_t* unk28(uint8_t* buffer);
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual uint32_t unk50(const World_141ddd2f0* world, const ClothInstance_141ddd2f0* instance, uint8_t* buffer);
    virtual uint32_t unk58(const ClothInstance_141ddd2f0* instance);
    virtual void unk60(const ClothInstance_141ddd2f0* instance, uint8_t* buffer);
};

// src: PC_PDB_2019 0x141ddd2f0
void* FUN_141ddd2f0(const ClothInstance_141ddd2f0* instance, const World_141ddd2f0* world, void* buffer)
{
    PushTrace_141ddd2f0(DAT_142e45df0);

    SourceGroup_141ddd2f0* group = instance->world->groups[instance->worldIndex];
    uint8_t* cursor = static_cast<uint8_t*>(buffer);
    uint32_t largest = 0;

    for (int32_t i = 0; i < group->itemCount; ++i)
    {
        Item_141ddd2f0* item = instance->world->items[group->itemIndices[i]];
        cursor += item->unk50(world, instance, cursor);
        uint32_t value = item->unk58(instance);
        if (value > largest)
            largest = value;
    }

    for (int32_t i = 0; i < group->itemCount; ++i)
    {
        Item_141ddd2f0* item = instance->world->items[group->itemIndices[i]];
        item->unk60(instance, cursor);
    }

    cursor += largest;

    for (int32_t i = 0; i < group->linkCount; ++i)
    {
        int32_t itemIndex = *(const int32_t*)((uintptr_t)(i * 16) + (uintptr_t)group->links);
        Item_141ddd2f0* item = instance->externalItems[itemIndex];
        if (item)
            cursor = item->unk28(cursor);
    }

    PushTrace_141ddd2f0(DAT_142c630d0);
    return cursor;
}
}   // namespace f4m_141ddd2f0

// @f4 0x141ddd6a0
namespace f4m_141ddd6a0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141ddd6a0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141ddd6a0

// @f4 0x141ddd700
namespace f4m_141ddd700 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141ddd700(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141ddd700

// @f4 0x141ddd760
namespace f4m_141ddd760 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141ddd760(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141ddd760

// @f4 0x141ddd7f0
namespace f4m_141ddd7f0 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141ddd7f0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141ddd7f0

// @f4 0x141ddd870
namespace f4m_141ddd870 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct ClothAllocator
{
    virtual void Destroy(unsigned flags);
    virtual void* Allocate(int bytes);
    virtual void Free(void* address, int bytes);
};

struct ClothMemoryRouter
{
    void* routerState[11];
    ClothAllocator* heap;
};

struct hclClothInstance
{
    void* vtable;
    uint16_t references;
    uint16_t allocationSize;
    uint32_t flags;
    uint64_t clothState[10];

    hclClothInstance* FUN_141ddd870(unsigned deletionFlags);
};

extern unsigned long DAT_145b02960;
void FUN_141ddc230(hclClothInstance* cloth);

hclClothInstance* hclClothInstance::FUN_141ddd870(unsigned deletionFlags)
{
    FUN_141ddc230(this);
    if (deletionFlags & 1)
    {
        const uint16_t recordedSize = allocationSize;
        int bytes = sizeof(hclClothInstance);
        if (recordedSize != 0xffff)
            bytes = recordedSize;

        ClothMemoryRouter* router = static_cast<ClothMemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->heap->Free(this, bytes);
    }
    return this;
}
}   // namespace f4m_141ddd870

// @f4 0x141ddd8d0
namespace f4m_141ddd8d0 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_141ddd8d0(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141ddd8d0(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141ddd8d0

// @f4 0x141ddd930
namespace f4m_141ddd930 {
typedef void* Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void FUN_141ddd930(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_141ddd930(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141ddd930

// @f4 0x141ddd990
namespace f4m_141ddd990 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_141ddd990(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141ddd990(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141ddd990

// @f4 0x141ddd9f0
namespace f4m_141ddd9f0 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void FUN_1414d7200(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void FUN_141ddd9f0(Allocator& allocator, const Element& value);
};
void Array::FUN_141ddd9f0(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) FUN_1414d7200(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141ddd9f0

// @f4 0x141ddda40
namespace f4m_141ddda40 {
// The array-like object whose size field lives at offset 0xC.
struct GrowTarget {
    void* unk00;       // 0x0
    uint32_t unk08;    // 0x8
    uint32_t size;     // 0xC
};

// Grows/reallocates the backing store.  src: callee named in the pack.
int* FUN_1414d7140(int* out, void* alloc, GrowTarget* obj, int count, int elemSize);

// Ensures the backing store can hold at least `count` elements; writes whether a
// reallocation happened into *out and returns out.
int* FUN_141ddda40(GrowTarget* obj, int* out, void* alloc, int count)
{
    int cap = (int)(obj->size & 0x3fffffff);
    if (cap < count) {
        int wanted = count;
        int doubled = cap + cap;
        if (wanted < doubled)
            wanted = doubled;
        FUN_1414d7140(out, alloc, obj, wanted, 8);
        return out;
    }
    *out = 0;
    return out;
}
}   // namespace f4m_141ddda40

// @f4 0x141ddda90
namespace f4m_141ddda90 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_141ddda90(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141ddda90

// @f4 0x141dddae0
namespace f4m_141dddae0 {
// src: Havok 2014 SDK (hkBaseTypes.h, hkArray.h, hkArray.inl, hkArrayUtil.h)
class hkMemoryAllocator;

enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult {
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

hkResult FUN_1414d7140(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);

// Copy-constructs n plain-data items at t from tcopy.
template <typename T>
inline void constructWithCopy(T* t, int n, const T& tcopy)
{
    for (int i = 0; i < n; ++i) {
        t[i] = tcopy;
    }
}

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = int(0x3FFFFFFF)
    };

    int getCapacity() const { return m_capacityAndFlags & int(CAPACITY_MASK); }

    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return FUN_1414d7140(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Resizes the array to n entries, filling any new ones with a copy of fill.
template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    _reserve(alloc, n);
    constructWithCopy(m_data + m_size, n - m_size, fill);
    m_size = n;
}

template class hkArrayBase<void*>;
}   // namespace f4m_141dddae0

// @f4 0x141dddb70
namespace f4m_141dddb70 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void FUN_141dddb70(hkArray8* self, void* alloc, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        FUN_1414d7140(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace f4m_141dddb70

// @f4 0x141dddc30
namespace f4m_141dddc30 {
// Allocator interface; slot 4 frees a block of the given size.
class BlockAllocator
{
public:
    virtual ~BlockAllocator();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Free(void* memory, uint32_t size);
};

extern BlockAllocator DAT_14382a4d0;

// Array of 8-byte items: bit 31 of capacity marks storage the array does not own.
struct ItemArray
{
    uint64_t* items;
    uint32_t size;      // 0x08
    int32_t capacity;   // 0x0c
};

// Empties the array, freeing owned storage, and leaves it with no storage.
void FUN_141dddc30(ItemArray* array)
{
    array->size = 0;
    if (array->capacity >= 0)
    {
        BlockAllocator* allocator = &DAT_14382a4d0;
        allocator->Free(array->items, (array->capacity & 0x3fffffff) * sizeof(uint64_t));
    }
    array->items = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141dddc30

// @f4 0x141dddc90
namespace f4m_141dddc90 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char DAT_14382a4d0;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FreeBlock();
};

void BufferStub::FreeBlock()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&DAT_14382a4d0;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_141dddc90

// @f4 0x141dddcf0
namespace f4m_141dddcf0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141dddcf0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dddcf0

// @f4 0x141dddda0
namespace f4m_141dddda0 {
// FUN_141dddda0: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_141dddda0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141dddda0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141dddda0(const uint64_t& t);
}   // namespace f4m_141dddda0

// @f4 0x141ddde00
namespace f4m_141ddde00 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void FUN_141ddde00(hkArray8* self, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        FUN_1414d7140(&res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace f4m_141ddde00

// @f4 0x141dddea0
namespace f4m_141dddea0 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void FUN_141dddea0(hkArray8* self, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        FUN_1414d7140(&res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace f4m_141dddea0

// @f4 0x141dddfa0
namespace f4m_141dddfa0 {
// FUN_141dddfa0: 199 bytes.
// Real name (PC_PDB_2019): hclCharacterUtils::constructInstanceToDataCollidableMap
// Declaration: static void hclCharacterUtils::constructInstanceToDataCollidableMap(hclClothInstance const* clothInstance, hkPointerMap<hclCollidable const*,hclCollidable const*,hkContainerHeapAllocator>& mapOut)
// Decorated: ?constructInstanceToDataCollidableMap@hclCharacterUtils@@SAXPEBVhclClothInstance@@AEAV?$hkPointerMap@PEBVhclCollidable@@PEBV1@UhkContainerHeapAllocator@@@@@Z
// Original source file: Havok/Cloth/Cloth/Utilities/Character/hclCharacterUtils.cpp
// Tag it: // src: PC_PDB_2019 0x141dddfa0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x141dddfa0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


extern "C" unsigned char DAT_14382a4d0[];
unsigned FUN_1416dca50(void* map, void* allocator, unsigned __int64 key, unsigned __int64 value);   // hkMapBase<uint64,uint64>::insert

class hclCollidable;

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hclSimClothData
{
    char pad00[0xa8];
    hkArray<const hclCollidable*> m_collidables;    // 0xa8
};

struct hclSimClothInstance
{
    char pad00[0xd0];
    const hclCollidable** m_collidables;            // 0xd0
};

struct hclClothData
{
    char pad00[0x18];
    hkArray<hclSimClothData*> m_simClothDatas;      // 0x18
};

struct hclClothInstance
{
    char pad00[0x10];
    const hclClothData* m_clothData;                // 0x10
    char pad18[0x8];
    hkArray<hclSimClothInstance*> m_simClothInstances;  // 0x20
};

struct hkContainerHeapAllocator;
template <typename K, typename V, typename A>
struct hkPointerMap
{
    void* m_elem;
    unsigned m_numElems;
    unsigned m_hashMod;
};

class hclCharacterUtils
{
public:
    static void constructInstanceToDataCollidableMap(const hclClothInstance* clothInstance, hkPointerMap<const hclCollidable*, const hclCollidable*, hkContainerHeapAllocator>& mapOut);
};

// src: PC_PDB_2019 0x141dddfa0
void hclCharacterUtils::constructInstanceToDataCollidableMap(const hclClothInstance* clothInstance, hkPointerMap<const hclCollidable*, const hclCollidable*, hkContainerHeapAllocator>& mapOut)
{
    const hclClothData* clothData = clothInstance->m_clothData;
    for (int i = 0; i < clothData->m_simClothDatas.m_size; ++i)
    {
        const hclSimClothData* simData = clothData->m_simClothDatas.m_data[i];
        const hclSimClothInstance* simInstance = clothInstance->m_simClothInstances.m_data[i];
        for (int j = 0; j < simData->m_collidables.m_size; ++j)
        {
            FUN_1416dca50(&mapOut, DAT_14382a4d0, (unsigned __int64)simInstance->m_collidables[j], (unsigned __int64)simData->m_collidables.m_data[j]);
        }
    }
}
}   // namespace f4m_141dddfa0
