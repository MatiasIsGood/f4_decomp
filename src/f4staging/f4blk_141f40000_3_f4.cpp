// src/f4staging/f4blk_141f40000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141f430b0
#pragma push_macro("g_vectorfConstants")
namespace f4m_141f430b0 {
#define g_vectorfConstants DAT_143828450

extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
    struct TimerCommand {
        const char *name;
        unsigned ticks;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->name = name;
            entry->ticks = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
    }
};
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

class hkbContext;
class hkaSkeleton {
public:
  char referencePoseAndFloats[88];
  hkArray<hkStringPtr> m_floatSlots;
};
class hkaAnimatedSkeleton {
public:
  struct Operations {
    void *controlMethods[5];
    void (*sampleAndCombineAnimations)(hkaAnimatedSkeleton *,hkQsTransformf *,float *);
  } *methods;
  char animationControls[40];
  const hkaSkeleton *m_skeleton;
};
class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity,m_numData,m_dataOffset,m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags,m_type;
  };
  struct Tracks {
    int m_numBytes,m_numTracks;
    char masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  bool hasTrack(int id) const {
    return m_tracks->m_numTracks>id && !(m_tracks->m_trackHeaders[id].m_flags&16);
  }
  hkQsTransformf *transforms(int id) {
    return reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks)+m_tracks->m_trackHeaders[id].m_dataOffset);
  }
  int getNumPoseLocal() const {return m_tracks->m_trackHeaders[2].m_numData;}
};
class hkbAnimatedSkeletonGenerator {
  char generatorState[128];
  hkRefPtr<hkaAnimatedSkeleton> m_animatedSkeleton;
public:
  virtual void generate(const hkbContext&,const hkbGeneratorOutput **,hkbGeneratorOutput&,float) const;
};
// src: PC_PDB_2019 0x141f430b0
void hkbAnimatedSkeletonGenerator::generate(const hkbContext& context,const hkbGeneratorOutput **activeChildrenOutput,hkbGeneratorOutput &output,float timeOffset) const {
  output.transforms(0)->setIdentity();
  if ((output.hasTrack(2)?output.getNumPoseLocal():0)>0) {
    hkMonitorStream::getInstance().timer("TthkbAnimatedSkeletonGenerator::generate");
    hkLocalArray<float> tmpFloatSlots(m_animatedSkeleton->m_skeleton->m_floatSlots.getSize());
    tmpFloatSlots.setSize(m_animatedSkeleton->m_skeleton->m_floatSlots.getSize());
    m_animatedSkeleton->methods->sampleAndCombineAnimations(m_animatedSkeleton,output.transforms(2),tmpFloatSlots.begin());
    int count=output.hasTrack(2)?output.getNumPoseLocal()+1:0;
    float *weights=reinterpret_cast<float*>(output.transforms(2)+output.getNumPoseLocal());
    for (int i=0;i<count;++i) weights[i]=1.0f;
    output.m_tracks->m_trackHeaders[2].m_onFraction=1.0f;
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
  }
  output.m_tracks->m_trackHeaders[0].m_onFraction=1.0f;
  if (output.hasTrack(1)) {
    output.transforms(1)->setIdentity();
    output.m_tracks->m_trackHeaders[1].m_onFraction=1.0f;
  }
}
}   // namespace f4m_141f430b0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f43560
namespace f4m_141f43560 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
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
class hkaAnimatedSkeleton : public hkReferencedObject {};
class hkbGenerator {
public:
    virtual ~hkbGenerator();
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
};
class __declspec(novtable) hkbAnimatedSkeletonGenerator : public hkbGenerator {
public:
    virtual ~hkbAnimatedSkeletonGenerator();
    hkRefPtr<hkaAnimatedSkeleton> m_animatedSkeleton;   // 88
};

// src: PC_PDB_2019 0x141f43560
hkbAnimatedSkeletonGenerator::~hkbAnimatedSkeletonGenerator() {
}
}   // namespace f4m_141f43560

// @f4 0x141f437c0
namespace f4m_141f437c0 {
// src: PC_PDB_2019 0x141f437c0

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" unsigned long DAT_145b02960;
extern "C" __m128 DAT_143828650;
extern "C" __m128 DAT_143828480;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkMemoryRouter {
    unsigned char m_fields[0x58];
    hkMemoryAllocator* m_heap;
    static __forceinline hkMemoryRouter& getInstance() {
        return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    short m_referenceCount;
    unsigned short m_memSizeAndFlags;

    __forceinline hkReferencedObject() : m_referenceCount(1), m_memSizeAndFlags(0xffff) {}
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags((int)0x80000000) {}
};

struct hkbClientSub16 {
    void* m_ptr;
    int m_a;
    int m_b;

    __forceinline hkbClientSub16() : m_ptr(0), m_a(0), m_b(-1) {}
    static void* operator new(size_t sz) {
        return hkMemoryRouter::getInstance().m_heap->blockAlloc((int)sz);
    }
};

class hkbClientCharacterState : public hkReferencedObject {
public:
    hkArray<void*> m_a10;
    hkArray<void*> m_a20;
    hkArray<void*> m_a30;
    hkArray<void*> m_a40;
    hkArray<void*> m_a50;
    hkArray<void*> m_a60;
    unsigned long long m_characterId;
    hkStringPtr m_s78;
    hkStringPtr m_s80;
    hkStringPtr m_s88;
    hkStringPtr m_s90;
    hkStringPtr m_s98;
    void* m_pA0;
    void* m_pA8;
    hkbClientSub16* m_pB0;
    bool m_bB8;
    int m_iBC;
    void* m_pC0;
    unsigned long long m_uC8;
    __m128 m_vD0;
    __m128 m_vE0;
    __m128 m_vF0;
    hkArray<void*> m_a100;
    hkArray<void*> m_a110;

    hkbClientCharacterState(unsigned long long characterId);
    virtual ~hkbClientCharacterState() {}
};

hkbClientCharacterState::hkbClientCharacterState(unsigned long long characterId)
    : m_characterId(characterId),
      m_pA0(0),
      m_pA8(0),
      m_pB0(0),
      m_bB8(false),
      m_iBC(0),
      m_pC0(0) {
    m_pB0 = new hkbClientSub16();
    m_vD0 = _mm_setzero_ps();
    m_vE0 = DAT_143828650;
    m_vF0 = DAT_143828480;
}
}   // namespace f4m_141f437c0

// @f4 0x141f43940
namespace f4m_141f43940 {
// src: PC_PDB_2019 0x141f43940 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

class hkbClientCharacterState : public hkReferencedObject
{
public:
    hkbClientCharacterState(hkFinishLoadedObjectFlag);

    uint8_t m_deformableSkinIds[0x10];   // 10 hkArray<unsigned __int64,hkContainerHeapAllocator>
    uint8_t m_rigidSkinIds[0x10];   // 20 hkArray<unsigned __int64,hkContainerHeapAllocator>
    uint8_t m_externalEventIds[0x10];   // 30 hkArray<short,hkContainerHeapAllocator>
    uint8_t m_auxiliaryInfo[0x10];   // 40 hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>,hkContainerHeapAllocator>
    uint8_t m_activeEventIds[0x10];   // 50 hkArray<short,hkContainerHeapAllocator>
    uint8_t m_activeVariableIds[0x10];   // 60 hkArray<short,hkContainerHeapAllocator>
    unsigned __int64 m_characterId;   // 70
    hkStringPtr m_instanceName;   // 78
    hkStringPtr m_templateName;   // 80
    hkStringPtr m_fullPathToProject;   // 88
    hkStringPtr m_localScriptsPath;   // 90
    hkStringPtr m_remoteScriptsPath;   // 98
    uint8_t m_behaviorData[0x8];   // A0 hkRefPtr<hkbBehaviorGraphData>
    uint8_t m_behaviorInternalState[0x8];   // A8 hkRefPtr<hkbBehaviorGraphInternalState>
    void* m_nodeIdToInternalStateMap;   // B0 hkPointerMap<unsigned short,hkReferencedObject *,hkContainerHeapAllocator>*
    uint8_t m_visible[0x4];   // B8 hkBool
    float m_elapsedSimulationTime;   // BC
    uint8_t m_skeleton[0x10];   // C0 hkRefPtr<hkaSkeleton>
    uint8_t m_worldFromModel[0x30];   // D0 hkQsTransformf
    uint8_t m_poseModelSpace[0x10];   // 100 hkArray<hkQsTransformf,hkContainerHeapAllocator>
    uint8_t m_rigidAttachmentTransforms[0x10];   // 110 hkArray<hkQsTransformf,hkContainerHeapAllocator>
};

hkbClientCharacterState::hkbClientCharacterState(hkFinishLoadedObjectFlag flag)
    : m_instanceName(flag), m_templateName(flag), m_fullPathToProject(flag), m_localScriptsPath(flag), m_remoteScriptsPath(flag)
{
}
}   // namespace f4m_141f43940

// @f4 0x141f439b0
namespace f4m_141f439b0 {
extern "C" {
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
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    ~hkStringPtr();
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

template <class KEY>
struct hkMapOperations {};

template <class KEY, class VAL, class OPS>
class hkMapBase {
public:
    ~hkMapBase();
    void clearAndDeallocate(hkMemoryAllocator& alloc);
    uint8_t m_storage[0x10];
};

template <class KEY, class VAL, class OPS, class ALLOC>
class hkMap : public hkMapBase<KEY, VAL, OPS> {
public:
    __forceinline ~hkMap() {
        this->clearAndDeallocate(ALLOC::get());
    }

    static __forceinline void operator delete(void* p) {
        hkMemoryRouter::getInstance().m_heap->blockFree(p, static_cast<int>(sizeof(hkMap)));
    }
};

class hkbAuxiliaryNodeInfo : public hkReferencedObject {};
class hkbBehaviorGraphData : public hkReferencedObject {};
class hkbBehaviorGraphInternalState : public hkReferencedObject {};
class hkaSkeleton : public hkReferencedObject {};

struct __declspec(align(16)) hkQsTransformf {
    float m_data[12];
};

// src: PC_PDB_2019 0x141f439b0
class hkbClientCharacterState : public hkReferencedObject {
public:
    virtual ~hkbClientCharacterState();

    hkPodArray<uint64_t> m_deformableSkinIds;
    hkPodArray<uint64_t> m_rigidSkinIds;
    hkPodArray<int16_t> m_externalEventIds;
    hkObjectArray<hkRefPtr<hkbAuxiliaryNodeInfo> > m_auxiliaryInfo;
    hkPodArray<int16_t> m_activeEventIds;
    hkPodArray<int16_t> m_activeVariableIds;
    uint64_t m_characterId;
    hkStringPtr m_instanceName;
    hkStringPtr m_templateName;
    hkStringPtr m_fullPathToProject;
    hkStringPtr m_localScriptsPath;
    hkStringPtr m_remoteScriptsPath;
    hkRefPtr<hkbBehaviorGraphData> m_behaviorData;
    hkRefPtr<hkbBehaviorGraphInternalState> m_behaviorInternalState;
    hkMap<uint64_t, uint64_t, hkMapOperations<uint64_t>, hkContainerHeapAllocator>* m_nodeIdToInternalStateMap;
    uint8_t m_visible;
    float m_elapsedSimulationTime;
    hkRefPtr<hkaSkeleton> m_skeleton;
    hkQsTransformf m_worldFromModel;
    hkPodArray<hkQsTransformf> m_poseModelSpace;
    hkPodArray<hkQsTransformf> m_rigidAttachmentTransforms;
};

// src: PC_PDB_2019 0x141f439b0
hkbClientCharacterState::~hkbClientCharacterState() {
    delete m_nodeIdToInternalStateMap;
}
}   // namespace f4m_141f439b0

// @f4 0x141f43e30
namespace f4m_141f43e30 {
// src: PC_PDB_2019 0x141f43e30

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char DAT_14382a4d0[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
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
struct hkRefPtr {
    T* m_pntr;

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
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
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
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

struct hkStringMapOperations {};

template <class Ops, class Alloc>
class hkCachedHashMap {
public:
    uint8_t unk[0x18];
    ~hkCachedHashMap();
};

class hkRemoteObjectClientSideListener {
public:
    virtual ~hkRemoteObjectClientSideListener() {}
};

class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener {
public:
    virtual ~hkbBehaviorClient();
    uint64_t unk18;                                                  // +0x18
    hkObjArray<hkRefPtr<hkReferencedObject> > m_unk20;               // +0x20
    hkPodArray<uint64_t> m_unk30;                                    // +0x30
    hkRefPtr<hkReferencedObject> m_unk40;                            // +0x40
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_unk48; // +0x48
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_unk60; // +0x60
};

hkbBehaviorClient::~hkbBehaviorClient() {
}
}   // namespace f4m_141f43e30
