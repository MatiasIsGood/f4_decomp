// src/f4staging/f4blk_1419f0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1419f7020
namespace f4m_1419f7020 {
// src: PC_PDB_2019 0x1419f7020 (hkArray<hkgpCgoInternal::VertexInfo,hkContainerHeapAllocator>::setSize)

class hkMemoryAllocator;

extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil::_reserve)
hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArrayUtil)
namespace hkArrayUtil
{
    template <class T>
    inline void destruct(T* p, int numElements)
    {
        for (int i = numElements - 1; i >= 0; i--)
            p[i].~T();
    }

    template <class T>
    inline void construct(T* p, int numElements)
    {
        for (int i = 0; i < numElements; i++)
            new (p + i) T;
    }
}

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    struct Allocator
    {
        static hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
    };
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            FUN_1414d7140(alloc, this, newCapacity, sizeof(T));
        }
        hkArrayUtil::destruct<T>(m_data + n, m_size - n);
        hkArrayUtil::construct<T>(m_data + m_size, n - m_size);
        m_size = n;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArray<T, Allocator>)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int size);
};

template <class T, class Allocator>
void hkArray<T, Allocator>::setSize(int size)
{
    this->_setSize(Allocator::Allocator::get(this), size);
}

namespace hkgpCgoInternal
{
    // src: PC_PDB_2019 (hkgpCgoInternal::VertexInfo); member names are reasoned
    struct VertexInfo
    {
        ~VertexInfo();

        hkArrayBase<int> m_triangles;   // 00
        hkArrayBase<int> m_edges;       // 10
        hkArrayBase<int> m_vertices;    // 20
        float m_cost[4];                // 30
    };
}

template void hkArray<hkgpCgoInternal::VertexInfo, hkContainerHeapAllocator>::setSize(int size);
}   // namespace f4m_1419f7020

// @f4 0x1419f71b0
namespace f4m_1419f71b0 {
void FUN_1419f71b0(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_1419f71b0

// @f4 0x1419f71e0
namespace f4m_1419f71e0 {
void FUN_1419f71e0(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_1419f71e0

// @f4 0x1419f7210
namespace f4m_1419f7210 {
namespace hkgpIndexedMeshDefinitions
{
    struct Triangle;
}

namespace hkgpCgoInternal
{
    struct HTriangle
    {
        hkgpIndexedMeshDefinitions::Triangle* m_triangle;

        hkgpIndexedMeshDefinitions::Triangle* triangle() const;
    };

    // src: PC_PDB_2019 0x1419f7210
    hkgpIndexedMeshDefinitions::Triangle* HTriangle::triangle() const
    {
        return m_triangle;
    }
}
}   // namespace f4m_1419f7210

// @f4 0x1419f7220
namespace f4m_1419f7220 {
extern unsigned char DAT_142df1628[];
extern unsigned char DAT_142dcc548[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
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

static __forceinline void HkAssignZero(void*& ref)
{
    if (ref != 0)
    {
        HkRemoveReference(ref);
    }
    (&ref)[0] = 0;
}

struct Collector
{
    void* m0;
    unsigned int m8;
    uint8_t padc[0x4];
    void* m10;
    unsigned int m18;
    uint8_t pad1c[0x4];
    void* m20;
    void* m28;
    void* m30;
    short m38;
    uint8_t pad3a[0x6];
    unsigned int m40;
    uint8_t pad44[0x4];
    void* m48;
    unsigned int m50;
    uint8_t pad54[0x4];
    void* m58;
    void* m60;
    void* m68;
    short m70;
    uint8_t pad72[0x6];
    unsigned int m78;
    uint8_t pad7c[0x4];
    const char* m80;
    void* m88;
};

Collector* FUN_1419f7220(Collector* collector, const char* localFrameName)
{
    collector->m8 = 0xffff0001;
    void* zero = 0;
    (&collector->m0)[0] = DAT_142df1628;
    collector->m18 = 0xffff0001;
    collector->m10 = DAT_142dcc548;
    (&collector->m28)[0] = zero;
    collector->m40 = 0x7f7fffee;
    collector->m50 = 0xffff0001;
    collector->m48 = DAT_142dcc548;
    (&collector->m60)[0] = zero;
    collector->m78 = 0;
    (&collector->m80)[0] = localFrameName;
    (&collector->m88)[0] = zero;
    (&collector->m20)[0] = zero;
    HkAssignZero(collector->m28);
    collector->m30 = zero;
    collector->m38 = -1;
    collector->m58 = zero;
    HkAssignZero(collector->m60);
    collector->m68 = zero;
    collector->m70 = -1;
    return collector;
}
}   // namespace f4m_1419f7220

// @f4 0x1419f7340
namespace f4m_1419f7340 {
// src: PC_PDB_2019 0x1419f7340
// Havok/Behavior/Behavior/Utils/hkbClosestLocalFrameCollector.cpp

class hkLocalFrameGroup;
class hkLocalFrameCollector;
class hkbCharacter;

class hkLocalFrame : public hkReferencedObject
{
public:
    virtual void getLocalTransform(hkTransform& transform) const = 0;
    virtual void setLocalTransform(const hkTransform& transform) = 0;
    virtual void getLocalPosition(hkVector4& position) const = 0;
    virtual void getNearbyFrames(const hkVector4& target, hkReal maxDistance, hkLocalFrameCollector& collector) const = 0;
    virtual const char* getName() const = 0;
    virtual const hkLocalFrame* getParentFrame() const = 0;
    virtual void setParentFrame(const hkLocalFrame* parentFrame) = 0;
    virtual int getNumChildFrames() const = 0;
    virtual hkLocalFrame* getChildFrame(int i) const = 0;
    virtual const hkLocalFrameGroup* getGroup() const = 0;
    virtual void setGroup(const hkLocalFrameGroup* localFrameGroup) = 0;
};

class hkLocalFrameCollector : public hkReferencedObject
{
public:
    virtual void addFrame(const hkLocalFrame* localFrame, hkReal distance) = 0;
};

class hkbHandle : public hkReferencedObject
{
public:
    const hkLocalFrame* m_frame;
    hkRefPtr<hkReferencedObject> m_rigidBody;
    hkbCharacter* m_character;
    hkInt16 m_animationBoneIndex;

    __forceinline hkbHandle& operator=(const hkbHandle& other)
    {
        m_frame = other.m_frame;
        m_rigidBody = other.m_rigidBody;
        m_character = other.m_character;
        m_animationBoneIndex = other.m_animationBoneIndex;
        return *this;
    }
};

class hkbClosestLocalFrameCollector : public hkLocalFrameCollector
{
public:
    virtual void addFrame(const hkLocalFrame* frame, hkReal distance);

    hkbHandle m_handle;
    hkReal m_closestDist;
    hkbHandle m_defaultHandle;
    hkReal m_minDistance;
    const char* m_localFrameName;
    const hkLocalFrameGroup* m_group;
};

void hkbClosestLocalFrameCollector::addFrame(const hkLocalFrame* frame, hkReal distance)
{
    const char* name = frame->getName();

    // An empty name or "*" accepts every frame; a leading or trailing '*' matches a suffix or a prefix.
    if (m_localFrameName && m_localFrameName[0] && !(m_localFrameName[0] == '*' && m_localFrameName[1] == 0))
    {
        if (!name)
            return;

        int len = hkString::strLen(m_localFrameName);
        int result;
        if (m_localFrameName[0] == '*' || m_localFrameName[len - 1] == '*')
        {
            int nameLen = hkString::strLen(name);
            if (nameLen < len - 1)
                return;

            if (m_localFrameName[0] == '*')
                result = hkString::strCmp(name + (nameLen - len + 1), m_localFrameName + 1);
            else
                result = hkString::strNcmp(name, m_localFrameName, len - 1);
        }
        else
        {
            result = hkString::strCmp(m_localFrameName, name);
        }
        if (result != 0)
            return;
    }

    if (m_group && m_group != frame->getGroup())
        return;

    if (distance >= m_closestDist)
        return;

    if (distance >= m_minDistance)
    {
        m_handle = m_defaultHandle;
        m_handle.m_frame = frame;
        m_closestDist = distance;
    }
}
}   // namespace f4m_1419f7340

// @f4 0x1419f7500
namespace f4m_1419f7500 {
struct Object;

struct Object
{
    int8_t pad0[88];
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    int16_t m70; // +0x70
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    uint32_t m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o;
    o = (HkReferencedObject*)p;
    if (((o->m8 >> 16u) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 4294901760) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        uint32_t oldVal, newVal;
        long* word = (long*)&o->m8;
        do
        {
            oldVal = *word;
            newVal = (4294901760 & oldVal) | ((oldVal - 0x1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((0xffff & newVal) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_1419f7500(Object* apArg1, void* __restrict apArg2)
{
    apArg1->m58 = 0;
    if ((&apArg1->m60)[0])
    {
        HkRemoveReference((apArg1->m60));
    }
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m70 = 0xffffu;
    if (apArg2 != nullptr)
    {
        HkAddReference(apArg2);
    }
    if ((&apArg1->m60)[0] != 0)
    {
        HkRemoveReference(((&apArg1->m60)[0]));
    }
    apArg1->m60 = apArg2;
}
}   // namespace f4m_1419f7500

// @f4 0x1419f75f0
namespace f4m_1419f75f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    uint16_t m70; // +0x70
};



struct HkReferencedObject
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf2() throw();
    virtual void vf3();
    int m8; // +0x8
};

static inline void HkRemoveReference(void* __restrict p)
{
    HkReferencedObject* o;
    o = (HkReferencedObject*)p;
    if ((((&o->m8)[0] >> 16) & 0xffff) != 0)
    {
        long* word;
        word = (long*)&o->m8;
        unsigned long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (0xffff0000 & oldVal) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if (0 == (0xffff & newVal))
        {
            o->vf3();
        }
    }
}

void FUN_1419f75f0(Object* apArg1, void* apArg2, unsigned short apArg3)
{
    apArg1->m58 = 0;
    if ((&apArg1->m60)[0] != 0)
    {
        HkRemoveReference((((&apArg1->m60)[0])));
    }
    (&apArg1->m60)[0] = 0;
    (&apArg1->m68)[0] = 0;
    apArg1->m70 = apArg3;
    apArg1->m68 = apArg2;
}
}   // namespace f4m_1419f75f0

// @f4 0x1419f7690
namespace f4m_1419f7690 {
// The collector stores its minimum-distance setting at offset 0x78.
struct hkbClosestLocalFrameCollector
{
    char reserved[120];
    float m_minDistance;
};

// src: PC_PDB_2019 0x1419f7690
// hkbClosestLocalFrameCollector::setMinimumDistance(float)
void FUN_1419f7690(hkbClosestLocalFrameCollector* self, float minDistance)
{
    self->m_minDistance = minDistance;
}
}   // namespace f4m_1419f7690

// @f4 0x1419f76a0
namespace f4m_1419f76a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x88];
    void* m88; // +0x88
};


void FUN_1419f76a0(Object* apArg1, void* apArg2)
{
    apArg1->m88 = apArg2;
}
}   // namespace f4m_1419f76a0

// @f4 0x1419f76b0
namespace f4m_1419f76b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142df15f8[];

Object* FUN_1419f76b0(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142df15f8;
    return apArg1;
}
}   // namespace f4m_1419f76b0

// @f4 0x1419f76d0
namespace f4m_1419f76d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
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
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
class hkLocalFrameCollector : public hkReferencedObject {
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x1419f76d0 (HK_DECLARE_CLASS_ALLOCATOR sized delete)
void hkLocalFrameCollector::operator delete(void* p, size_t nbytes) {
    hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSizeAndFlags == 0xffff) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
}
}   // namespace f4m_1419f76d0

// @f4 0x1419f7720
namespace f4m_1419f7720 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1419f7720(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419f7720

// @f4 0x1419f7770
namespace f4m_1419f7770 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1419f7770(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419f7770

// @f4 0x1419f77d0
namespace f4m_1419f77d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14198beb0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1419f77d0(hkObj* self, uint32_t flags) {
    FUN_14198beb0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419f77d0

// @f4 0x1419f7a60
namespace f4m_1419f7a60 {
// src: PDB facts (names, parameter order and layout of hkbCharacterControllerControlData)
// target: ?calculateDesiredVelocity@hkbCharacterControllerDriverUtils@@SAXAEBUhkbCharacterControllerControlData@@AEBVhkVector4f@@11AEBVhkQsTransformf@@AEAV3@M@Z
// source: Havok/Behavior/Behavior/Driver/CharacterController/hkbCharacterControllerDriverUtils.cpp
struct hkbCharacterControllerControlData;
class hkbCharacterControllerDriverUtils
{
public:
	static void calculateDesiredVelocity(hkbCharacterControllerControlData const & controlData, hkVector4f const & worldUp, hkVector4f const & characterControllerVelocity, hkVector4f const & previousPosition, hkQsTransformf const & currentTransform, hkVector4f & desiredVelocity, float timestep);
};
struct hkbCharacterControllerControlData
{
	hkVector4f m_initialVelocity;
	float m_verticalGain;
	float m_horizontalCatchUpGain;
	float m_maxVerticalSeparation;
	float m_maxHorizontalSeparation;
	float m_motionMode;
	float m_setInitialVelocity;
	float m_initialVelocityCoordinates;
	float m_forceDownwardMomentum;
};

void hkbCharacterControllerDriverUtils::calculateDesiredVelocity(hkbCharacterControllerControlData const& controlData, hkVector4f const& worldUp, hkVector4f const& characterControllerVelocity, hkVector4f const& previousPosition, hkQsTransformf const& currentTransform, hkVector4f& desiredVelocity, float timestep)
{
	desiredVelocity.setZero();
	hkVector4f initialVelocityWS;
	initialVelocityWS.setRotatedDir(currentTransform.m_rotation, controlData.m_initialVelocity);
	initialVelocityWS.setInterpolate(controlData.m_initialVelocity, initialVelocityWS, controlData.m_initialVelocityCoordinates);
	hkVector4f velocity;
	velocity.setInterpolate(characterControllerVelocity, initialVelocityWS, controlData.m_setInitialVelocity);
	// the game adds a zeroed vector here (addps with the register zeroed at +0x36, listing +0x14d)
	hkVector4f additionalVelocity;
	additionalVelocity.setZero();
	velocity.add(additionalVelocity);
	hkVector4f displacement;
	displacement.setSub(currentTransform.m_translation, previousPosition);
	displacement.mul(1.0f / timestep);
	float downward = hkMath::min2(0.0f, characterControllerVelocity.dot<3>(worldUp).getReal());
	float adjust = (downward - worldUp.dot<3>(displacement).getReal()) * controlData.m_forceDownwardMomentum;
	displacement.addMul(adjust, worldUp);
	desiredVelocity.setInterpolate(displacement, velocity, controlData.m_motionMode);
}
}   // namespace f4m_1419f7a60

// @f4 0x1419f7c70
namespace f4m_1419f7c70 {
void FUN_1419f7d10(void*);
void FUN_1419f7d20(void*);
void FUN_1419f7d60(void*);
void FUN_1419f7dc0(void*);
void FUN_1419f7f40(void*);
void FUN_1419f8030(void*);
void* FUN_141a02b20();
void* FUN_141a02c80(void*);
void FUN_141a7ebb0(void*);

void* FUN_1419f7c70()
{
    void* result = FUN_141a02b20();
    void* result2 = FUN_141a02c80(result);
    if (result2 != 0)
    {
        FUN_1419f7d10(result2);
        FUN_1419f7d20(result2);
        FUN_1419f7d60(result2);
        FUN_1419f7dc0(result2);
        FUN_1419f7f40(result2);
        FUN_1419f8030(result2);
        FUN_141a7ebb0(result2);
    }
    return result2;
}
}   // namespace f4m_1419f7c70

// @f4 0x1419f7ce0
namespace f4m_1419f7ce0 {
extern void FUN_141a02b70(uint64_t);
extern uint64_t FUN_141a02c80(void);
extern void FUN_141a03210(uint64_t);

void FUN_1419f7ce0(void)
{
  uint64_t value1;

  value1 = FUN_141a02c80();
  FUN_141a02b70((uint64_t)(value1));
  FUN_141a03210((uint64_t)(value1));
  return;
}
}   // namespace f4m_1419f7ce0

// @f4 0x1419f7d10
namespace f4m_1419f7d10 {
void FUN_141a0f0d0();

void FUN_1419f7d10(void)
{
    FUN_141a0f0d0();
    return;
}
}   // namespace f4m_1419f7d10

// @f4 0x1419f7d20
namespace f4m_1419f7d20 {
void FUN_1419f89b0(void*, const char*, void (*)());
void FUN_1419face0();
void FUN_1419fe2b0(void*);
void FUN_1419ff320(void*);
void FUN_141a01130(void*);

void FUN_1419f7d20(void* apArg1)
{
    FUN_1419fe2b0(apArg1);
    FUN_1419ff320(apArg1);
    FUN_141a01130(apArg1);
    FUN_1419f89b0(apArg1, "dofile", FUN_1419face0);
}
}   // namespace f4m_1419f7d20

// @f4 0x1419f7d60
namespace f4m_1419f7d60 {
extern void FUN_1419f89b0(uint64_t, uint64_t, uint64_t);
extern void FUN_1419f9cd0(void);
extern void FUN_1419f9dc0(void);
extern void FUN_1419f9ee0(void);

void FUN_1419f7d60(uint64_t argument1)
{
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbGetVariable"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419f9cd0)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbSetVariable"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419f9dc0)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbGetTimestep"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419f9ee0)));
  return;
}
}   // namespace f4m_1419f7d60

// @f4 0x1419f7dc0
namespace f4m_1419f7dc0 {
extern void FUN_1419f89b0(uint64_t, uint64_t, uint64_t);
extern void FUN_1419f8b00(void);
extern void FUN_1419f8b60(void);
extern void FUN_1419f8bc0(void);
extern void FUN_1419f8c20(void);
extern void FUN_1419f8cb0(void);
extern void FUN_1419f8d00(void);
extern void FUN_1419f8e50(void);
extern void FUN_1419f8f80(void);
extern void FUN_1419f9540(void);
extern void FUN_1419f9600(void);
extern void FUN_1419f9f30(void);
extern void FUN_1419fa140(void);
extern void FUN_1419fa350(void);
extern void FUN_1419fa4f0(void);
extern void FUN_1419fa640(void);
extern void FUN_1419fa6e0(void);

void FUN_1419f7dc0(uint64_t argument1)
{
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbGetNumBones"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419f8cb0)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbGetBoneName"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419f8d00)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbGetBoneIndex"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419f8f80)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbGetBoneParent"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419f8e50)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbGetOldBoneLocalSpace"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419f9540)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbGetOldBoneModelSpace"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419f9600)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbGetOldWorldFromModel"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419f8b00)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbGetCharacterControllerVelocity"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419f8b60)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbGetCharacterControllerIsSupported"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419f8bc0)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbGetCharacterControllerSupportingNormal"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419f8c20)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbAssignPlaneDockingTarget"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419fa4f0)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbAssignLineDockingTarget"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419fa350)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbAssignNullDockingTarget"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419fa640)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbLoadAnimationAssets"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419f9f30)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbUnloadAnimationAssets"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419fa140)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbGetUpAxis"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419fa6e0)));
  return;
}
}   // namespace f4m_1419f7dc0

// @f4 0x1419f7f40
namespace f4m_1419f7f40 {
extern void FUN_1419f89b0(uint64_t, uint64_t, uint64_t);
extern void FUN_1419f8a30(void);
extern void FUN_1419f8a80(void);
extern void FUN_1419f9080(void);
extern void FUN_1419f9140(void);
extern void FUN_1419f9210(void);
extern void FUN_1419f92f0(void);
extern void FUN_1419f9710(void);
extern void FUN_1419f97a0(void);
extern void FUN_1419f9880(void);
extern void FUN_1419f9940(void);

void FUN_1419f7f40(uint64_t argument1)
{
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbGetHandleEventName"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419f9880)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbFireEvent"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419f97a0)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbIsNodeActive"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419f9940)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbIsBoneValid"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419f9710)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbGetWorldFromModel"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419f8a30)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbSetWorldFromModel"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419f8a80)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbGetBoneLocalSpace"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419f9080)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbSetBoneLocalSpace"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419f9140)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbGetBoneModelSpace"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419f9210)));
  FUN_1419f89b0((uint64_t)(argument1), (uint64_t)("hkbSetBoneModelSpace"), (uint64_t)(reinterpret_cast<uint64_t>(FUN_1419f92f0)));
  return;
}
}   // namespace f4m_1419f7f40
