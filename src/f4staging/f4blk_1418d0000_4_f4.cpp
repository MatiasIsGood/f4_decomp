// src/f4staging/f4blk_1418d0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"

// @f4 0x1418d4050
namespace f4m_1418d4050 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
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
    hkMemoryAllocator* m_heap;   // 58
};
template <typename T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject {
public:
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSize != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if ((lNew & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSize == 0xffff ? static_cast<int>(nbytes) : b->m_memSize);
    }
    union {
        mutable long m_refCountWord;   // 08
        struct { uint16_t m_referenceCount; uint16_t m_memSize; };
    };
    uint32_t m_pad0c;
};
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};
class hkbGenerator : public hkReferencedObject {
public:
    virtual ~hkbGenerator();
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
};
class __declspec(novtable) hkbTransitionEffect : public hkbGenerator {
public:
    virtual ~hkbTransitionEffect() {}
    void* FUN_1418d4050(unsigned flags);   // scalar deleting destructor
    hkRefPtr<hkReferencedObject> m_toGeneratorSelfTransition;   // 90
    uint64_t unk98;
    uint64_t unka0;
};

// unnamed: hkbTransitionEffect scalar deleting destructor
void* hkbTransitionEffect::FUN_1418d4050(unsigned flags) {
    this->hkbTransitionEffect::~hkbTransitionEffect();
    if (flags & 1)
        hkbTransitionEffect::operator delete(this, sizeof(hkbTransitionEffect));
    return this;
}
}   // namespace f4m_1418d4050

// @f4 0x1418d42c0
namespace f4m_1418d42c0 {
class hkTaskQueue : public hkReferencedObject {};
class hkThreadPool : public hkReferencedObject {};
class hkBlockStreamAllocator : public hkReferencedObject {};
class hkCriticalSection;
struct hkMultiThreadCheck {
  unsigned m_threadId;
  int m_stackTraceId;
  unsigned short m_markCount, m_markBitStack;
  hkMultiThreadCheck() : m_threadId(-15), m_markCount(0x8000) {}
};
class hknpCollisionFilter : public hkReferencedObject {
protected:
  unsigned char m_type;
};
namespace hknpGroupCollisionFilterTypes {
template <int, int, int, int> struct Config {};
} // namespace hknpGroupCollisionFilterTypes
template <class Config>
class hknpGroupCollisionFilterBase : public hknpCollisionFilter {
  __declspec(align(16)) int m_nextFreeSystemGroup;
  unsigned m_collisionLookupTable[32];

public:
  hknpGroupCollisionFilterBase();
};
class hknpGroupCollisionFilter
    : public hknpGroupCollisionFilterBase<
          hknpGroupCollisionFilterTypes::Config<5, 5, 5, 16>> {
public:
  hknpGroupCollisionFilter() { m_type = 2; }
};
struct hknpWorldCinfo {
  char m_worldConfiguration[168];
  hkRefPtr<hknpCollisionFilter> m_collisionFilter;
};
class hknpWorld : public hkReferencedObject {
  char m_worldState[0x6d0 - sizeof(hkReferencedObject)];

public:
  hknpWorld(const hknpWorldCinfo &);
};
class hkbSpatialQueryInterface {
public:
  virtual ~hkbSpatialQueryInterface();
};
class hkbPhysicsInterface : public hkReferencedObject,
                            public hkbSpatialQueryInterface {};
class __multiple_inheritance hkbnpPhysicsInterface;
class hkbnpPhysicsInterface : public hkbPhysicsInterface {
  hkRefPtr<hknpWorld> m_world;
  hkRefPtr<hkTaskQueue> m_taskQueue;
  hkRefPtr<hkThreadPool> m_threadPool;
  hkRefPtr<hkBlockStreamAllocator> m_stepLocalAllocator;
  hkMultiThreadCheck m_multiThreadCheck;
  hkCriticalSection *m_criticalSection;
  hkArray<void *> m_newRbHandles, m_newConstraintHandles, m_referencedRbHandles,
      m_referencedConstraintHandles;
  hkArray<hkRefPtr<const hkReferencedObject>> m_referencedBodiesLocalFrames;

protected:
  void init(hknpWorld *, hkTaskQueue *, hkThreadPool *,
            hkBlockStreamAllocator *);

public:
  hkbnpPhysicsInterface(hknpWorldCinfo &, hkTaskQueue *, hkThreadPool *,
                        hkBlockStreamAllocator *);
};
// src: PC_PDB_2019 0x1418d42c0
hkbnpPhysicsInterface::hkbnpPhysicsInterface(
    hknpWorldCinfo &cinfo, hkTaskQueue *taskQueue, hkThreadPool *threadPool,
    hkBlockStreamAllocator *stepLocalStreamAllocator) {
  hkRefPtr<hknpGroupCollisionFilter> filter;
  filter.setAndDontIncrementRefCount(new hknpGroupCollisionFilter);
  if (!cinfo.m_collisionFilter)
    cinfo.m_collisionFilter = filter.val();
  hknpWorld *world = new hknpWorld(cinfo);
  init(world, taskQueue, threadPool, stepLocalStreamAllocator);
  world->removeReference();
}
}   // namespace f4m_1418d42c0

// @f4 0x1418d4510
namespace f4m_1418d4510 {
extern "C" {
    __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);
    __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
    extern uint32_t DAT_145b02960;
    extern char DAT_14382a4d0[];
}

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;

    static __forceinline hkMemoryRouter& getInstance() {
        return *reinterpret_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    }
};

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

class hkCriticalSection {
public:
    uint8_t m_section[0x28];

    __forceinline ~hkCriticalSection() {
        DeleteCriticalSection(m_section);
    }

    static __forceinline void operator delete(void* p) {
        hkMemoryRouter::getInstance().m_heap->blockFree(p, static_cast<int>(sizeof(hkCriticalSection)));
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
class hkRefPtr {
public:
    T* m_pntr;

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    __forceinline T* val() const { return m_pntr; }
    __forceinline T* operator->() const { return m_pntr; }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjectArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjectArray() {
        T* p = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            p[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkSignal {
public:
    void unsubscribeAll(void* object);
    uint8_t m_slots[0x18];
};

class hknpWorld : public hkReferencedObject {
public:
    uint8_t m_state[0x4c0];
    hkSignal m_sig4d0;
    hkSignal m_sig4e8;
    uint8_t m_mid[0x58];
    hkSignal m_sig558;
};

class hkTaskQueue : public hkReferencedObject {};
class hkThreadPool : public hkReferencedObject {};
class hkBlockStreamAllocator : public hkReferencedObject {};

class hkaRaycastInterface {
public:
    virtual ~hkaRaycastInterface() {}
};

class hkbSpatialQueryInterface : public hkaRaycastInterface {
public:
    virtual ~hkbSpatialQueryInterface() {}
};

class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {
public:
    virtual ~hkbPhysicsInterface() {}
};

// src: PC_PDB_2019 0x1418d4510
class hkbnpPhysicsInterface : public hkbPhysicsInterface {
public:
    virtual ~hkbnpPhysicsInterface();

protected:
    void cleanUpHandles();

    hkRefPtr<hknpWorld> m_world;
    hkRefPtr<hkTaskQueue> m_taskQueue;
    hkRefPtr<hkThreadPool> m_threadPool;
    hkRefPtr<hkBlockStreamAllocator> m_stepLocalAllocator;
    uint8_t m_multiThreadCheck[0x10];
    hkCriticalSection* m_criticalSection;
    hkPodArray<void*> m_newRbHandles;
    hkPodArray<void*> m_newConstraintHandles;
    hkPodArray<void*> m_referencedRbHandles;
    hkPodArray<void*> m_referencedConstraintHandles;
    hkObjectArray<hkRefPtr<hkReferencedObject> > m_referencedBodiesLocalFrames;
};

// src: PC_PDB_2019 0x1418d4510
hkbnpPhysicsInterface::~hkbnpPhysicsInterface() {
    if (m_world.val()) {
        m_world->m_sig4e8.unsubscribeAll(this);
        m_world->m_sig558.unsubscribeAll(this);
        m_world->m_sig4d0.unsubscribeAll(this);
        delete m_criticalSection;
    }
    cleanUpHandles();
}
}   // namespace f4m_1418d4510

// @f4 0x1418d4b60
namespace f4m_1418d4b60 {
class hkStreamReader;
class hkStreamWriter;
class hkTaskQueue;
class hkThreadPool;
class hkBlockStreamAllocator;
class hkCriticalSection;
class hknpMotionManager;
class hknpShape;
class hknpWorld;
struct hknpConstraintIdDiscriminant;
template <class TReferencedHandle> struct hkbnpRefCountedId;

// src: PDB 1.10.155 (the nested enumeration)
class hknpBody
{
public:
    enum SpuFlagsEnum;
};

// src: PDB 1.10.155 (base, size 0x10; the virtual functions are not written)
class hkLocalFrame : public hkReferencedObject
{
};

// src: PDB 1.10.155 (base, the constructors with their parameter names, the destructor, getStreamWriter, members at their offsets, size 0x20)
class hkOArchive : public hkReferencedObject
{
public:
    hkOArchive(hkArray<char>& arr, hkBool bs);
    hkOArchive(void* mem, int memSize, hkBool bs);
    hkOArchive(const char* filename, hkBool bs);
    hkOArchive(hkStreamWriter* sw, hkBool bs);
    virtual ~hkOArchive();
    hkStreamWriter* getStreamWriter();

private:
    hkRefPtr<hkStreamWriter> m_writer;
    hkBool m_byteSwap;
};

// src: PDB 1.10.155 (base, the constructors with their parameter names, the destructor, getStreamReader, members at their offsets, size 0x20)
class hkIArchive : public hkReferencedObject
{
public:
    hkIArchive(const void* mem, int memSize, hkBool byteswap);
    hkIArchive(const char* filename, hkBool bs);
    hkIArchive(hkStreamReader* sb, hkBool bs);
    virtual ~hkIArchive();
    hkStreamReader* getStreamReader();

private:
    hkRefPtr<hkStreamReader> m_streamReader;
    hkBool m_byteSwap;
};

namespace hkSerializeUtil
{
    // src: PDB 1.10.155 (the enumerators and their values)
    enum SaveOptionBits
    {
        SAVE_DEFAULT = 0,
        SAVE_TEXT_FORMAT = 1,
        SAVE_SERIALIZE_IGNORED_MEMBERS = 2,
        SAVE_WRITE_ATTRIBUTES = 4,
        SAVE_CONCISE = 8
    };

    // src: PDB 1.10.155 (the constructors, the flag storage at offset 0, size 0x4; the flags base is written as the flags member)
    struct SaveOptions
    {
        SaveOptions(SaveOptionBits b) : m_flags(static_cast<int>(b)) {}
        SaveOptions& useText(unsigned int);
        SaveOptions& useBinary(unsigned int);
        SaveOptions& useConcise(unsigned int);
        hkFlags<SaveOptionBits, int> m_flags;
    };

    struct ErrorDetails;

    hkResult save(const void* object, const hkClass& klass, hkStreamWriter* writer, SaveOptions options = SaveOptions(SAVE_DEFAULT));
    template <class TLoadedObject>
    TLoadedObject* loadObject(hkStreamReader* reader, ErrorDetails* errorOut);
}

extern "C" const hkClass DAT_145b098f0; // the hkLocalFrame class

// src: PDB 1.10.155 (base and size 0x4)
struct hknpBodyIdBaseDiscriminant
{
};
// src: PDB 1.10.155 (base and size 0x4)
struct hknpBodyId : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (base and size 0x4)
struct hknpMotionIdBaseDiscriminant
{
};
// src: PDB 1.10.155 (base and size 0x4)
struct hknpMotionId : hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (base and size 0x1)
struct hknpBodyQualityIdBaseDiscriminant
{
};
// src: PDB 1.10.155 (base and size 0x1)
struct hknpBodyQualityId : hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (base and size 0x2)
struct hknpMaterialIdBaseDiscriminant
{
};
// src: PDB 1.10.155 (base and size 0x2)
struct hknpMaterialId : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (base and size 0x4)
struct hknpCollisionFlags : hkFlags<void, int>
{
};

// src: PDB 1.10.155 (accessWords, set, getSize, members at their offsets, size 0x18; the storage members are written flat)
class hkBitField
{
public:
    unsigned int* accessWords() { return m_words.begin(); }
    void set(int bit) { accessWords()[bit >> 5] |= 1u << (bit & 31); }
    int getSize() const { return m_numBits; }

private:
    hkArray<unsigned int> m_words;
    int m_numBits;
    int unknown014;
};

// src: PDB 1.10.155 (the nested struct and its members, setProperty with its parameter names and body, members at their offsets, size 0xc8)
class hknpBodyManager
{
public:
    struct PropertyBuffer
    {
        static PropertyBuffer* construct(int propertySize, int capacity, const PropertyBuffer* source);
        static void destruct(PropertyBuffer* buffer);

        int m_bufferSize;
        int m_propertySize;
        hkBitField m_occupancy;
        void* m_properties;
    };

    struct ScheduledBodyChange;

    template <class TStoredProperty>
    void setProperty(hknpBodyId bodyId, unsigned short key, const TStoredProperty& value)
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer) {
            buffer = PropertyBuffer::construct(sizeof(TStoredProperty), m_bodies.getCapacity(), 0);
            m_propertyMap.insert(key, buffer);
        } else if (bodyId.value() >= static_cast<unsigned int>(buffer->m_occupancy.getSize())) {
            PropertyBuffer* newBuffer = PropertyBuffer::construct(sizeof(TStoredProperty), m_bodies.getCapacity(), buffer);
            PropertyBuffer::destruct(buffer);
            buffer = newBuffer;
            m_propertyMap.insert(key, buffer);
        }
        buffer->m_occupancy.set(static_cast<int>(bodyId.value()));
        reinterpret_cast<TStoredProperty*>(buffer->m_properties)[bodyId.value()] = value;
    }

private:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    uint8_t unknown021[3];
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16> m_previousAabbs;
    hkArray<hkStringPtr> m_bodyNames;
    hkMap<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short> > m_propertyMap;
    unsigned int m_numAllocatedBodies;
    unsigned int m_numMarkedBodies;
    unsigned int m_peakBodyIndex;
    uint8_t unknown064[4];
    hkArray<hknpBodyId> m_activeBodyIds;
    hkArray<unsigned char> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange> m_scheduledBodyChanges;
    hkArray<unsigned int> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId> m_bodiesToAddAsActive;
    hkArray<hknpBodyId> m_bodiesToAddAsInactive;
};

// src: PDB 1.10.155 (base, m_bodyManager at its offset, size 0x6d0; the remaining members are not written)
class hknpWorld : public hkReferencedObject
{
public:
    hknpBodyManager m_bodyManager;

private:
    uint8_t unknown0d8[0x6d0 - 0xd8];
};

// src: PDB 1.10.155 (members at their offsets, m_localFrame, size 0x60)
struct hknpBodyCinfo
{
    const hknpShape* m_shape;
    hknpBodyId m_reservedBodyId;
    hknpMotionId m_motionId;
    hknpBodyQualityId m_qualityId;
    hknpMaterialId m_materialId;
    unsigned int m_collisionFilterInfo;
    hknpCollisionFlags m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    unsigned __int64 m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkFlags<enum hknpBody::SpuFlagsEnum, unsigned char> m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};

// src: PDB 1.10.155 (members at their offsets, size 0x10; the static members are not written)
class hkMultiThreadCheck
{
public:
    unsigned int m_threadId;
    int m_stackTraceId;
    unsigned short m_markCount;
    unsigned short m_markBitStack;

private:
    uint8_t unknown00c[4];
};

// src: PDB 1.10.155 (onBodyCreatedSignal, members at their offsets, size 0xa0; the base class members before offset 0x18 are not written)
class hkbnpPhysicsInterface
{
public:
    void onBodyCreatedSignal(hknpWorld* world, const hknpBodyCinfo* cinfo, hknpBodyId bodyId);

private:
    uint8_t unknown000[0x18];
    hkRefPtr<hknpWorld> m_world;
    hkRefPtr<hkTaskQueue> m_taskQueue;
    hkRefPtr<hkThreadPool> m_threadPool;
    hkRefPtr<hkBlockStreamAllocator> m_stepLocalAllocator;
    hkMultiThreadCheck m_multiThreadCheck;
    hkCriticalSection* m_criticalSection;
    hkArray<hkbnpRefCountedId<hknpBodyId>*> m_newRbHandles;
    hkArray<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> >*> m_newConstraintHandles;
    hkArray<hkbnpRefCountedId<hknpBodyId>*> m_referencedRbHandles;
    hkArray<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> >*> m_referencedConstraintHandles;
    hkArray<hkRefPtr<const hkReferencedObject> > m_referencedBodiesLocalFrames;
};

// src: PC_PDB_2019 0x1418d4b60
void hkbnpPhysicsInterface::onBodyCreatedSignal(hknpWorld* world, const hknpBodyCinfo* cinfo, hknpBodyId bodyId)
{
    if (cinfo->m_localFrame.val()) {
        hkArray<char> buffer;
        hkSerializeUtil::save(cinfo->m_localFrame.val(), DAT_145b098f0, hkOArchive(buffer, false).getStreamWriter());

        hkLocalFrame* localFrame = hkSerializeUtil::loadObject<hkLocalFrame>(
            hkIArchive(buffer.begin(), buffer.getSize(), false).getStreamReader(), 0);

        world->m_bodyManager.setProperty(bodyId, static_cast<unsigned short>(0x1404), localFrame);
        m_referencedBodiesLocalFrames.pushBack(localFrame);
        localFrame->removeReference();
    }
}
}   // namespace f4m_1418d4b60
