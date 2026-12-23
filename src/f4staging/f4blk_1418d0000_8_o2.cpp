// src/f4staging/f4blk_1418d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1418d8190
namespace f4m_1418d8190 {
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
};

class hknpWorld;
class hkTaskQueue;
class hkThreadPool;
class hkBlockStreamAllocator;
class hkCriticalSection;

template <typename T>
struct hkRefPtr {
    T* m_pntr;
    hkRefPtr() : m_pntr(nullptr) {}
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
};

struct hkMultiThreadCheck {
    uint32_t m_threadId;
    int32_t m_stackTraceId;
    uint16_t m_markCount;
    uint16_t m_markBitStack;

    hkMultiThreadCheck() : m_threadId(0xFFFFFFF1u), m_markCount(0x8000u) {}
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;

    hkReferencedObject(hkFinishLoadedObjectFlag) {}
};

class hkbSpatialQueryInterface {
public:
    virtual ~hkbSpatialQueryInterface();
};

class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {
public:
    hkbPhysicsInterface(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
};

class hkbnpPhysicsInterface : public hkbPhysicsInterface {
public:
    hkRefPtr<hknpWorld> m_world;
    hkRefPtr<hkTaskQueue> m_taskQueue;
    hkRefPtr<hkThreadPool> m_threadPool;
    hkRefPtr<hkBlockStreamAllocator> m_stepLocalAllocator;
    hkMultiThreadCheck m_multiThreadCheck;
    hkCriticalSection* m_criticalSection;
    hkArray<void*> m_newRbHandles;
    hkArray<void*> m_newConstraintHandles;
    hkArray<void*> m_referencedRbHandles;
    hkArray<void*> m_referencedConstraintHandles;
    hkArray<hkRefPtr<const hkReferencedObject>> m_referencedBodiesLocalFrames;

    hkbnpPhysicsInterface(hkFinishLoadedObjectFlag flag);
};

// src: PC_PDB_2019 0x1418d8190
hkbnpPhysicsInterface::hkbnpPhysicsInterface(hkFinishLoadedObjectFlag flag)
    : hkbPhysicsInterface(flag) {}
}   // namespace f4m_1418d8190

// @f4 0x1418d8230
namespace f4m_1418d8230 {
struct Object;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
};

extern unsigned char DAT_142c86ac8[];
extern unsigned char DAT_142dc48b8[];

Object* FUN_1418d8230(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = DAT_142c86ac8;
    uintptr_t value = *(uintptr_t*)apArg2;
    (&apArg1->m8)[0] = (void*)(value & 0xfffffffffffffffc);
    apArg1->m10 = apArg3;
    uintptr_t low = *(uint32_t*)apArg2 & 3;
    *(uintptr_t*)apArg2 = low | (uintptr_t)apArg1;
    apArg1->m0 = DAT_142dc48b8;
    return apArg1;
}
}   // namespace f4m_1418d8230

// @f4 0x1418d8270
namespace f4m_1418d8270 {
struct Object;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
};

extern unsigned char DAT_142c86ac8[];
extern unsigned char DAT_142cbe5e8[];

Object* FUN_1418d8270(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = DAT_142c86ac8;
    uintptr_t value = *(uintptr_t*)apArg2;
    (&apArg1->m8)[0] = (void*)(value & 0xfffffffffffffffc);
    apArg1->m10 = apArg3;
    uintptr_t low = *(uint32_t*)apArg2 & 3;
    *(uintptr_t*)apArg2 = low | (uintptr_t)apArg1;
    apArg1->m0 = DAT_142cbe5e8;
    return apArg1;
}
}   // namespace f4m_1418d8270

// @f4 0x1418d82b0
namespace f4m_1418d82b0 {
struct Object;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
};

extern unsigned char DAT_142c86ac8[];
extern unsigned char DAT_142dd1c80[];

Object* FUN_1418d82b0(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = DAT_142c86ac8;
    uintptr_t value = *(uintptr_t*)apArg2;
    (&apArg1->m8)[0] = (void*)(value & 0xfffffffffffffffc);
    apArg1->m10 = apArg3;
    uintptr_t low = *(uint32_t*)apArg2 & 3;
    *(uintptr_t*)apArg2 = low | (uintptr_t)apArg1;
    apArg1->m0 = DAT_142dd1c80;
    return apArg1;
}
}   // namespace f4m_1418d82b0

// @f4 0x1418d82f0
namespace f4m_1418d82f0 {
struct hknpBodyId { unsigned int m_serialAndIndex; };

template <class T>
class hkbnpRefCountedId : public hkReferencedObject {
public:
    T m_id;
};

typedef hkbnpRefCountedId<hknpBodyId> Handle;

extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct HeapAllocator
{
    static hkMemoryAllocator& get(void*) { return DAT_14382a4d0; }
};

void FUN_1418d82f0(hkArray<Handle*, HeapAllocator>& referencedHandles, hkArray<Handle*, HeapAllocator>& newHandles)
{
    for (int i = 0; i < newHandles.getSize(); ++i) {
        Handle* handle = newHandles[i];
        if (handle->getReferenceCount() > 1) {
            handle->addReference();
            referencedHandles.pushBack(newHandles[i]);
        }
    }
    hkReferencedObject::removeReferences(newHandles.begin(), newHandles.getSize());
    newHandles.clear();
    for (int i = referencedHandles.getSize() - 1; i >= 0; --i) {
        Handle* handle = referencedHandles[i];
        if (handle->getReferenceCount() <= 1) {
            handle->removeReference();
            referencedHandles.removeAt(i);
        }
    }
}
}   // namespace f4m_1418d82f0

// @f4 0x1418d8440
namespace f4m_1418d8440 {
struct hknpBodyId { unsigned int m_serialAndIndex; };

template <class T>
class hkbnpRefCountedId : public hkReferencedObject {
public:
    T m_id;
};

typedef hkbnpRefCountedId<hknpBodyId> Handle;

// src: PC_PDB_2019 0x1418d8440
void FUN_1418d8440(hkArray<Handle*, hkContainerHeapAllocator>& referencedHandles, hkArray<Handle*, hkContainerHeapAllocator>& newHandles)
{
    for (int i = 0; i < newHandles.getSize(); ++i) {
        Handle* handle = newHandles[i];
        if (handle->getReferenceCount() > 1) {
            handle->addReference();
            referencedHandles.pushBack(newHandles[i]);
        }
    }
    hkReferencedObject::removeReferences(newHandles.begin(), newHandles.getSize());
    newHandles.clear();
    for (int i = referencedHandles.getSize() - 1; i >= 0; --i) {
        Handle* handle = referencedHandles[i];
        if (handle->getReferenceCount() <= 1) {
            handle->removeReference();
            referencedHandles.removeAt(i);
        }
    }
}
}   // namespace f4m_1418d8440

// @f4 0x1418d87f0
namespace f4m_1418d87f0 {
// src: PC_PDB_2019 0x1418d87f0
class hkLocalFrame;
struct hknpBodyId { unsigned int m_serial; };

struct PropBufferView {
    char pad0[8];
    unsigned int* m_bits;
    char pad1[8];
    unsigned int m_numBits;
    char pad2[4];
    char* m_data;
};

PropBufferView* FUN_1416e6080(void* map, unsigned short key, PropBufferView* def);

class hknpBodyManager {
public:
    char m_pad[0x48];
    char m_propertyMap[16];
};

hkLocalFrame** FUN_1418d87f0(const hknpBodyManager* self, hknpBodyId bodyId, unsigned short key)
{
    PropBufferView* buf = FUN_1416e6080((void*)self->m_propertyMap, key, 0);
    unsigned id = bodyId.m_serial;
    if (buf && buf->m_numBits > id) {
        int i = (int)id;
        if ((buf->m_bits[i >> 5] >> (i & 0x1f)) & 1) {
            return (hkLocalFrame**)(buf->m_data + (unsigned long long)id * 8);
        }
    }
    return 0;
}
}   // namespace f4m_1418d87f0

// @f4 0x1418d8850
namespace f4m_1418d8850 {
// src: PC_PDB_2019 0x1418d8850
class hkSimplePropertyValue;
struct hknpBodyId { unsigned int m_serial; };

struct PropBufferView {
    char pad0[8];
    unsigned int* m_bits;
    char pad1[8];
    unsigned int m_numBits;
    char pad2[4];
    char* m_data;
};

PropBufferView* FUN_1416e6080(void* map, unsigned short key, PropBufferView* def);

class hknpBodyManager {
public:
    char m_pad[0x48];
    char m_propertyMap[16];
};

hkSimplePropertyValue** FUN_1418d8850(const hknpBodyManager* self, hknpBodyId bodyId, unsigned short key)
{
    PropBufferView* buf = FUN_1416e6080((void*)self->m_propertyMap, key, 0);
    unsigned id = bodyId.m_serial;
    if (buf && buf->m_numBits > id) {
        int i = (int)id;
        if ((buf->m_bits[i >> 5] >> (i & 0x1f)) & 1) {
            return (hkSimplePropertyValue**)(buf->m_data + (unsigned long long)id * 8);
        }
    }
    return 0;
}
}   // namespace f4m_1418d8850

// @f4 0x1418d88b0
namespace f4m_1418d88b0 {
struct hknpBodyId
{
    uint32_t value;
};

struct hkbnpStoredMotionInfo
{
    uint8_t data[12];
};

struct PropertyBuffer_1418d88b0
{
    uint8_t pad00[8];
    uint32_t* bits;
    uint8_t pad10[8];
    uint32_t count;
    uint8_t pad1c[4];
    hkbnpStoredMotionInfo* elements;
};

struct hkMapBase_1418d88b0;

extern "C" PropertyBuffer_1418d88b0* FUN_1416e6080(const hkMapBase_1418d88b0* map, uint16_t key, PropertyBuffer_1418d88b0* defaultValue);

class hknpBodyManager
{
public:
    template <typename T>
    T* getProperty(hknpBodyId bodyId, unsigned short key) const;
};

// src: PC_PDB_2019 0x1418d88b0
template <typename T>
T* hknpBodyManager::getProperty(hknpBodyId bodyId, unsigned short key) const
{
    PropertyBuffer_1418d88b0* buffer = FUN_1416e6080((const hkMapBase_1418d88b0*)((uint8_t*)this + 0x48), key, 0);
    if (buffer != 0)
    {
        uint32_t index = bodyId.value;
        if (buffer->count > index)
        {
            uint32_t word = buffer->bits[(int64_t)(int32_t)index >> 5];
            if ((word >> (index & 31)) & 1)
                return &buffer->elements[index];
        }
    }
    return 0;
}

template hkbnpStoredMotionInfo* hknpBodyManager::getProperty<hkbnpStoredMotionInfo>(hknpBodyId bodyId, unsigned short key) const;
}   // namespace f4m_1418d88b0

// @f4 0x1418d8910
namespace f4m_1418d8910 {
struct Functor_1418d8910
{
    void (*unk00)();             
    uint32_t unk08;              
};

void FUN_1418d4b60();
void FUN_1418d8f30(void* arg1, void* arg2, Functor_1418d8910 functor, void* arg3);

void FUN_1418d8910(void* arg1, void* arg2, void* arg3)
{
    Functor_1418d8910 functor;
    functor.unk08 = 0;
    functor.unk00 = FUN_1418d4b60;
    FUN_1418d8f30(arg1, arg2, functor, arg3);
}
}   // namespace f4m_1418d8910

// @f4 0x1418d8950
namespace f4m_1418d8950 {
extern uint8_t DAT_1418d4ac0;

struct Context_1418d8950 {
    void* data;          
    uint32_t count;      
};

void FUN_1418d9050(void* arg1, void* arg2, Context_1418d8950 context, void* arg3);

void FUN_1418d8950(void* arg1, void* arg2, void* arg3)
{
    Context_1418d8950 context;
    context.count = 0;
    context.data = &DAT_1418d4ac0;
    FUN_1418d9050(arg1, arg2, context, arg3);
}
}   // namespace f4m_1418d8950

// @f4 0x1418d8990
namespace f4m_1418d8990 {
struct ArgStruct_1418d8990 {
    void* unk00;       
    uint32_t unk08;    
    uint32_t unk0c;    
};

extern uint8_t DAT_1418d4b00;

extern void FUN_1418d8fc0(void* first, void* second, ArgStruct_1418d8990 third, void* fourth);

void FUN_1418d8990(void* first, void* second, void* third)
{
    ArgStruct_1418d8990 arg;
    arg.unk08 = 0;
    arg.unk00 = &DAT_1418d4b00;
    FUN_1418d8fc0(first, second, arg, third);
}
}   // namespace f4m_1418d8990

// @f4 0x1418d89d0
namespace f4m_1418d89d0 {
struct StreamReader_1418d89d0;
struct ErrorDetails_1418d89d0;
struct Class_1418d89d0;
struct LocalFrame_1418d89d0;

struct LoadOptions_1418d89d0 {
    uint32_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
};

struct ObjectResource_1418d89d0;

struct ResourceVTable_1418d89d0 {
    void* unk00;                
    void* unk08;                
    void* unk10;                
    void (*unk18)(ObjectResource_1418d89d0* resource); 
    void* unk20;                
    void* unk28;                
    void* unk30;                
    void* unk38;                
    void* unk40;                
    LocalFrame_1418d89d0* (*unk48)(ObjectResource_1418d89d0* resource, const char* name, void* context); 
};

struct RefCount_1418d89d0 {
    uint16_t count;             
    uint16_t flags;             
};

struct ObjectResource_1418d89d0 {
    ResourceVTable_1418d89d0* vtable; 
    RefCount_1418d89d0 refCount;      
};

struct GlobalObject_1418d89d0;

struct GlobalVTable_1418d89d0 {
    void* unk00;                
    void* unk08;                
    void* unk10;                
    void* unk18;                
    void* (*unk20)(GlobalObject_1418d89d0* global); 
};

struct GlobalObject_1418d89d0 {
    GlobalVTable_1418d89d0* vtable; 
};

extern GlobalObject_1418d89d0* DAT_145b02b90;

ObjectResource_1418d89d0* FUN_141500d60(StreamReader_1418d89d0* reader, ErrorDetails_1418d89d0* errorOut, LoadOptions_1418d89d0 options);
Class_1418d89d0 const& FUN_1419beca0();
char const* FUN_1414ff3b0(Class_1418d89d0 const* cls);

// src: PC_PDB_2019 0x1418d89d0
LocalFrame_1418d89d0* FUN_1418d89d0(StreamReader_1418d89d0* reader, ErrorDetails_1418d89d0* errorOut)
{
    LocalFrame_1418d89d0* object = 0;
    LoadOptions_1418d89d0 options;
    options.unk00 = 0;
    options.unk08 = 0;
    options.unk10 = 0;

    ObjectResource_1418d89d0* resource = FUN_141500d60(reader, errorOut, options);
    if (resource != 0) {
        GlobalObject_1418d89d0* global = DAT_145b02b90;
        void* context = global->vtable->unk20(global);
        ResourceVTable_1418d89d0* vtable = resource->vtable;
        char const* name = FUN_1414ff3b0(&FUN_1419beca0());
        object = vtable->unk48(resource, name, context);

        if (resource->refCount.flags != 0) {
            uint32_t oldCount;
            uint32_t newCount;
            do {
                oldCount = *(uint32_t*)&resource->refCount;
                newCount = (oldCount & 0xffff0000u) | ((oldCount - 1u) & 0xffffu);
            } while (_InterlockedCompareExchange((long*)&resource->refCount, (long)newCount, (long)oldCount) != (long)oldCount);

            if ((uint16_t)newCount == 0)
                resource->vtable->unk18(resource);
        }
    }
    return object;
}
}   // namespace f4m_1418d89d0

// @f4 0x1418d8b20
namespace f4m_1418d8b20 {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0

struct BodyId_14063fbd0 {
    unsigned int value;
    BodyId_14063fbd0() {}
};

struct ThreadSafetyCheck_14063fbd0 {
    uint8_t unk00[8];
};

struct BodyManager_14063fbd0 {
    uint8_t unk00[0x680];
};

void FUN_1414b2700(ThreadSafetyCheck_14063fbd0* check) throw();
void FUN_1414b28c0(ThreadSafetyCheck_14063fbd0* check) throw();
void FUN_1418d8ce0(BodyManager_14063fbd0* manager, BodyId_14063fbd0 id, unsigned short key, const float& value) throw();

struct World_14063fbd0 {
    uint8_t unk00[0x10];
    BodyManager_14063fbd0 bodyManager;
    ThreadSafetyCheck_14063fbd0 threadSafety;
    void FUN_1418d8b20(BodyId_14063fbd0 bodyId, unsigned short key, const float& value);
};

struct WriteGuard_14063fbd0 {
    ThreadSafetyCheck_14063fbd0& check;
    WriteGuard_14063fbd0(ThreadSafetyCheck_14063fbd0& c) : check(c) { FUN_1414b2700(&check); }
    ~WriteGuard_14063fbd0() { FUN_1414b28c0(&check); }
};

void World_14063fbd0::FUN_1418d8b20(BodyId_14063fbd0 bodyId, unsigned short key, const float& value)
{
    WriteGuard_14063fbd0 guard(threadSafety);
    FUN_1418d8ce0(&bodyManager, bodyId, key, value);
}
}   // namespace f4m_1418d8b20

// @f4 0x1418d8b90
namespace f4m_1418d8b90 {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0

struct BodyId_14063fbd0 {
    unsigned int value;
    BodyId_14063fbd0() {}
};

struct ThreadSafetyCheck_14063fbd0 {
    uint8_t unk00[8];
};

struct BodyManager_14063fbd0 {
    uint8_t unk00[0x680];
};

void FUN_1414b2700(ThreadSafetyCheck_14063fbd0* check) throw();
void FUN_1414b28c0(ThreadSafetyCheck_14063fbd0* check) throw();
void FUN_1418d8dc0(BodyManager_14063fbd0* manager, BodyId_14063fbd0 id, unsigned short key, const float& value) throw();

struct World_14063fbd0 {
    uint8_t unk00[0x10];
    BodyManager_14063fbd0 bodyManager;
    ThreadSafetyCheck_14063fbd0 threadSafety;
    void FUN_1418d8b90(BodyId_14063fbd0 bodyId, unsigned short key, const float& value);
};

struct WriteGuard_14063fbd0 {
    ThreadSafetyCheck_14063fbd0& check;
    WriteGuard_14063fbd0(ThreadSafetyCheck_14063fbd0& c) : check(c) { FUN_1414b2700(&check); }
    ~WriteGuard_14063fbd0() { FUN_1414b28c0(&check); }
};

void World_14063fbd0::FUN_1418d8b90(BodyId_14063fbd0 bodyId, unsigned short key, const float& value)
{
    WriteGuard_14063fbd0 guard(threadSafety);
    FUN_1418d8dc0(&bodyManager, bodyId, key, value);
}
}   // namespace f4m_1418d8b90

// @f4 0x1418d8c00
namespace f4m_1418d8c00 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;
typedef unsigned int hkBool32;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator DAT_14382a4d0;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

class hkBitField
{
public:
    void set(int index) { m_words.m_data[index >> 5] |= 1 << (index & 31); }

    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;
    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

class hkLocalFrame : public hkReferencedObject
{
};

struct hkSimplePropertyValue
{
    hkUint64 m_data;
};

class hknpBody;
class hknpWorld;
class hknpMotionManager;

class hknpBodyManager
{
public:
    // Per-body property storage of one property key: occupancy bits + one value slot per body.
    struct PropertyBuffer
    {
        static PropertyBuffer* construct(int propertySize, int capacity, const PropertyBuffer* oldBuffer);
        static void destruct(PropertyBuffer* buffer);

        int m_bufferSize;
        hkBitField m_occupancy;
        void* m_properties;
    };

    // Sets property `key` of body `id`, growing (or creating) the key's buffer as needed.
    // src: PC_PDB_2019 0x1418d8c00
    template<typename T>
    void setProperty(hknpBodyId id, hkUint16 key, const T& value)
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer)
        {
            buffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), 0);
            m_propertyMap.insert(key, buffer);
        }
        else if (id.value() >= static_cast<unsigned int>(buffer->m_occupancy.m_numBits))
        {
            PropertyBuffer* newBuffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), buffer);
            PropertyBuffer::destruct(buffer);
            buffer = newBuffer;
            m_propertyMap.insert(key, buffer);
        }
        buffer->m_occupancy.set(id.value());
        static_cast<T*>(buffer->m_properties)[id.value()] = value;
    }

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    char m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<int, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<void*, hkContainerHeapAllocator> m_bodyNames;
    hkMap<hkUint16, PropertyBuffer*> m_propertyMap;
};

template void hknpBodyManager::setProperty<hkLocalFrame*>(hknpBodyId id, hkUint16 key, hkLocalFrame* const& value);
}   // namespace f4m_1418d8c00

// @f4 0x1418d8ce0
namespace f4m_1418d8ce0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;
typedef unsigned int hkBool32;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator DAT_14382a4d0;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

class hkBitField
{
public:
    void set(int index) { m_words.m_data[index >> 5] |= 1 << (index & 31); }

    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;
    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

class hkLocalFrame : public hkReferencedObject
{
};

struct hkSimplePropertyValue
{
    hkUint64 m_data;
};

class hknpBody;
class hknpWorld;
class hknpMotionManager;

class hknpBodyManager
{
public:
    // Per-body property storage of one property key: occupancy bits + one value slot per body.
    struct PropertyBuffer
    {
        static PropertyBuffer* construct(int propertySize, int capacity, const PropertyBuffer* oldBuffer);
        static void destruct(PropertyBuffer* buffer);

        int m_bufferSize;
        hkBitField m_occupancy;
        void* m_properties;
    };

    // Sets property `key` of body `id`, growing (or creating) the key's buffer as needed.
    // src: PC_PDB_2019 0x1418d8ce0
    template<typename T>
    void setProperty(hknpBodyId id, hkUint16 key, const T& value)
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer)
        {
            buffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), 0);
            m_propertyMap.insert(key, buffer);
        }
        else if (id.value() >= static_cast<unsigned int>(buffer->m_occupancy.m_numBits))
        {
            PropertyBuffer* newBuffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), buffer);
            PropertyBuffer::destruct(buffer);
            buffer = newBuffer;
            m_propertyMap.insert(key, buffer);
        }
        buffer->m_occupancy.set(id.value());
        static_cast<T*>(buffer->m_properties)[id.value()] = value;
    }

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    char m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<int, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<void*, hkContainerHeapAllocator> m_bodyNames;
    hkMap<hkUint16, PropertyBuffer*> m_propertyMap;
};

template void hknpBodyManager::setProperty<hkSimplePropertyValue>(hknpBodyId id, hkUint16 key, const hkSimplePropertyValue& value);
}   // namespace f4m_1418d8ce0

// @f4 0x1418d8dc0
namespace f4m_1418d8dc0 {
// src: PC_PDB_2019 0x1418d8dc0
class hkMemoryAllocator { public: virtual void v0(); };
extern hkMemoryAllocator DAT_14382a4d0;

class hknpBodyManager;
#pragma pack(push, 2)
struct hkbnpStoredMotionInfo {
    unsigned char a;
    unsigned char pad;
    unsigned short b, c, d, e, f;
};
#pragma pack(pop)
template<class K> struct hkMapOperations {};
template<class K, class V, class Ops> class hkMapBase {
public:
    V getWithDefault(K key, V def) const;
    unsigned int insert(hkMemoryAllocator& a, K key, V v);
};

struct hknpBodyId { unsigned int m_value; };
class hknpBodyManager {
public:
    struct PropertyBuffer {
        static PropertyBuffer* construct(int elemSize, int capacity, const PropertyBuffer* old);
        static void destruct(PropertyBuffer* p);
        char pad0[8];
        unsigned int* bitmap;
        char pad1[8];
        unsigned int count;
        char pad2[4];
        hkbnpStoredMotionInfo* data;
    };
    char pad0[0x1c];
    unsigned int bodiesCap;
    char pad1[0x48 - 0x20];
    hkMapBase<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short> > propertyMap;
};
typedef hknpBodyManager::PropertyBuffer PropertyBuffer;

void FUN_1418d8dc0(hknpBodyManager* self, hknpBodyId bodyId, unsigned short key, const hkbnpStoredMotionInfo* value)
{
    PropertyBuffer* pb = self->propertyMap.getWithDefault(key, 0);
    if (!pb) {
        pb = PropertyBuffer::construct(12, self->bodiesCap & 0x3fffffff, 0);
        self->propertyMap.insert(DAT_14382a4d0, key, pb);
    } else if (bodyId.m_value >= pb->count) {
        PropertyBuffer* n = PropertyBuffer::construct(12, self->bodiesCap & 0x3fffffff, pb);
        PropertyBuffer::destruct(pb);
        pb = n;
        self->propertyMap.insert(DAT_14382a4d0, key, pb);
    }
    int id = (int)bodyId.m_value;
    pb->bitmap[id >> 5] |= 1u << (id & 31);
    hkbnpStoredMotionInfo* dst = &pb->data[bodyId.m_value];
    dst->a = value->a;
    dst->b = value->b;
    dst->c = value->c;
    dst->d = value->d;
    dst->e = value->e;
    dst->f = value->f;
}
}   // namespace f4m_1418d8dc0

// @f4 0x1418d8ed0
namespace f4m_1418d8ed0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4();
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};

extern Object* DAT_145b02b90;
void* FUN_1414ff3b0(void*);
void* FUN_1419beca0();

void FUN_1418d8ed0(Object2* apArg1)
{
    void* result = DAT_145b02b90->vf4();
    Object3* value2 = apArg1->m0;
    void* result2 = FUN_1419beca0();
    void* result3 = FUN_1414ff3b0(result2);
    ((void (*)(void*, void*, void*))value2->m48)(apArg1, result3, result);
}
}   // namespace f4m_1418d8ed0

// @f4 0x1418d8f30
namespace f4m_1418d8f30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int DAT_145b02960;
extern unsigned char DAT_142c86ac8[];
extern unsigned char DAT_142dd1ce0[];

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);
    virtual void blockFree(void* objectMemory, unsigned int nbytes);
};

struct hkUptr2 { hkUptr x; hkUptr y; };

struct hkMemberSlotStub {
    void** m_vft;
    hkUptr m_objRef;
    hkUptr volatile m_member;
    float m_event[4];
};

void* FUN_1418d8f30(void* owner, hkUptr member, hkUptr2 const& event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(DAT_145b02960)) + 0x58);
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x28));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        __m128 ev = _mm_loadu_ps(reinterpret_cast<float const*>(&event));
        p->m_vft = reinterpret_cast<void**>(DAT_142c86ac8);
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_vft = reinterpret_cast<void**>(DAT_142dd1ce0);
        _mm_storeu_ps(p->m_event, ev);
        return p;
    }
    return 0;
}
}   // namespace f4m_1418d8f30

// @f4 0x1418d8fc0
namespace f4m_1418d8fc0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int DAT_145b02960;
extern unsigned char DAT_142c86ac8[];
extern unsigned char DAT_142dd1cc0[];

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);
    virtual void blockFree(void* objectMemory, unsigned int nbytes);
};

struct hkUptr2 { hkUptr x; hkUptr y; };

struct hkMemberSlotStub {
    void** m_vft;
    hkUptr m_objRef;
    hkUptr volatile m_member;
    float m_event[4];
};

void* FUN_1418d8fc0(void* owner, hkUptr member, hkUptr2 const& event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(DAT_145b02960)) + 0x58);
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x28));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        __m128 ev = _mm_loadu_ps(reinterpret_cast<float const*>(&event));
        p->m_vft = reinterpret_cast<void**>(DAT_142c86ac8);
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_vft = reinterpret_cast<void**>(DAT_142dd1cc0);
        _mm_storeu_ps(p->m_event, ev);
        return p;
    }
    return 0;
}
}   // namespace f4m_1418d8fc0
