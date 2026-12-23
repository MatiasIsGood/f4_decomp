// src/f4staging/f4blk_1419a0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x1419ac050
namespace f4m_1419ac050 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1419ab800(void* self);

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

hkObj* target_1419ac050(hkObj* self, uint32_t flags) {
    FUN_1419ab800(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x58 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419ac050

// @f4 0x1419ac0b0
namespace f4m_1419ac0b0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_1419ac0b0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1419ac0b0

// @f4 0x1419ac110
namespace f4m_1419ac110 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkaAnimationControlListener;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1419ac110
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkaAnimationControlListener*>::_pushBack(hkMemoryAllocator& alloc, hkaAnimationControlListener* const& t);
}   // namespace f4m_1419ac110

// @f4 0x1419ac170
namespace f4m_1419ac170 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419ac170)

struct hkMemoryAllocator_1419ac170 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419ac170 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419ac170 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419ac170*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419ac170<Elem_1419ac170>;
}   // namespace f4m_1419ac170

// @f4 0x1419ac230
namespace f4m_1419ac230 {
// FUN_1419ac230: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void FUN_1419ac230(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1419ac230(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1419ac230(const uint64_t& t);
}   // namespace f4m_1419ac230

// @f4 0x1419ac2c0
namespace f4m_1419ac2c0 {
// src: PC_PDB_2019 0x1419ac2c0

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

struct hkMemoryRouter
{
    unsigned char m_pad[0x58];
    hkMemoryAllocator* m_heap;

    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    }

    hkMemoryAllocator& heap()
    {
        return *m_heap;
    }
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject
{
public:
    unsigned int m_memSizeAndRefCount;

    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001u) {}
    virtual ~hkReferencedObject();

    static void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
    }
};

template <typename T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int>(0x80000000u)) {}
};

class hkbClipGeneratorInternalState : public hkReferencedObject
{
public:
    unsigned char m_pad0[0x40 - sizeof(hkReferencedObject)];
    hkArray<unsigned char> m_echos;
    unsigned char m_pad1[0x70 - 0x40 - sizeof(hkArray<unsigned char>)];

    hkbClipGeneratorInternalState() {}
    virtual ~hkbClipGeneratorInternalState();
};

class hkbNode : public hkReferencedObject
{
};

class hkbGenerator : public hkbNode
{
};

class hkbClipGenerator : public hkbGenerator
{
public:
    virtual hkReferencedObject* createInternalState();
};

hkReferencedObject* hkbClipGenerator::createInternalState()
{
    return new hkbClipGeneratorInternalState();
}
}   // namespace f4m_1419ac2c0

// @f4 0x1419ac320
namespace f4m_1419ac320 {
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct ClipEchoAllocator
{
    __forceinline hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

class hkbGenerator : public hkReferencedObject
{
    unsigned char m_generatorData[0x78];
};

class hkbClipGenerator : public hkbGenerator
{
public:
    struct Echo
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
        __declspec(align(16)) float m_values[4];
    };

    virtual void getInternalState(hkReferencedObject& internalStateOut) const;

private:
    unsigned char m_clipConfiguration[0x78];
    hkQsTransformf m_extractedMotion;
    hkArray<Echo, ClipEchoAllocator> m_echos;
    float m_localTime;
    float m_time;
    float m_previousUserControlledTimeFraction;
    int m_bufferSize;
    hkBool m_atEnd;
    hkBool m_ignoreStartTime;
    hkBool m_pingPongBackward;
};

class hkbClipGeneratorInternalState : public hkReferencedObject
{
public:
    hkQsTransformf m_extractedMotion;
    hkArray<hkbClipGenerator::Echo, ClipEchoAllocator> m_echos;
    float m_localTime;
    float m_time;
    float m_previousUserControlledTimeFraction;
    int m_bufferSize;
    hkBool m_atEnd;
    hkBool m_ignoreStartTime;
    hkBool m_pingPongBackward;
};

// src: PC_PDB_2019 0x1419ac320
void hkbClipGenerator::getInternalState(hkReferencedObject& internalStateOut) const
{
    hkbClipGeneratorInternalState& state = static_cast<hkbClipGeneratorInternalState&>(internalStateOut);
    state.m_extractedMotion = m_extractedMotion;
    state.m_echos = m_echos;
    state.m_localTime = m_localTime;
    state.m_time = m_time;
    state.m_previousUserControlledTimeFraction = m_previousUserControlledTimeFraction;
    state.m_bufferSize = m_bufferSize;
    state.m_atEnd = m_atEnd;
    state.m_ignoreStartTime = m_ignoreStartTime;
    state.m_pingPongBackward = m_pingPongBackward;
}
}   // namespace f4m_1419ac320

// @f4 0x1419ac570
namespace f4m_1419ac570 {
class hkMemoryAllocator {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int& reqNumBytesInOut);   // src: reasoned (slot 3)

    template <class T> T* _bufAlloc(int& numElemsInOut);
};

class hkbClipGenerator {
public:
    struct Echo {
        char d[16];   // src: reasoned
    };
};

// src: PC_PDB_2019 0x14193b610
template <class T>
T* hkMemoryAllocator::_bufAlloc(int& numElemsInOut)
{
    int numBytes = numElemsInOut * (int)sizeof(T);
    T* p = (T*)bufAlloc(numBytes);
    numElemsInOut = numBytes / (int)sizeof(T);
    return p;
}

template hkbClipGenerator::Echo* hkMemoryAllocator::_bufAlloc<hkbClipGenerator::Echo>(int&);
}   // namespace f4m_1419ac570

// @f4 0x1419ac5f0
namespace f4m_1419ac5f0 {
class Allocator_1419ac5f0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t DAT_14382a4d0;
extern const void* const DAT_142c4a7c0[];

struct PairBuffer_1419ac5f0 {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* data;
    uint32_t unk48;
    int32_t count;
};

void FUN_1419ac5f0(PairBuffer_1419ac5f0* buffer)
{
    int32_t count = buffer->count;
    buffer->unk48 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 16;
        Allocator_1419ac5f0* allocator = reinterpret_cast<Allocator_1419ac5f0*>(&DAT_14382a4d0);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_1419ac5f0

// @f4 0x1419ac650
namespace f4m_1419ac650 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1419ac650(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1419ac650

// @f4 0x1419ac680
namespace f4m_1419ac680 {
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

void FUN_1419ac680(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419ac680

// @f4 0x1419ac6d0
namespace f4m_1419ac6d0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* memory, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* memory, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        return DAT_14382a4d0;
    }
};

namespace hkbClipGenerator
{
struct __declspec(align(16)) Echo
{
    float m_data[4];
};
}

template <class T>
class hkArrayBase
{
protected:
    enum { CAPACITY_MASK = 0x3fffffff };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x1419ac6d0
template <>
hkArray<hkbClipGenerator::Echo, hkContainerHeapAllocator>&
hkArray<hkbClipGenerator::Echo, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < a.m_size)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator::get();
        if (m_capacityAndFlags >= 0)
            allocator.bufFree(m_data, capacity * static_cast<int>(sizeof(hkbClipGenerator::Echo)));

        int numBytes = a.m_size * static_cast<int>(sizeof(hkbClipGenerator::Echo));
        m_data = static_cast<hkbClipGenerator::Echo*>(allocator.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(hkbClipGenerator::Echo));
    }

    const int count = a.m_size;
    m_size = count;
    hkbClipGenerator::Echo* dest = m_data;
    const hkbClipGenerator::Echo* source = a.m_data;
    for (int i = 0; i < count; ++i)
        dest[i] = source[i];
    return *this;
}
}   // namespace f4m_1419ac6d0

// @f4 0x1419ac860
namespace f4m_1419ac860 {
// src: PDB 1.10.155

struct hkTrait {
    template <bool B> struct TraitBool {};
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkbClipGenerator { struct __declspec(align(16)) Echo { __m128 v; }; };

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkArrayBase<T>& copyFromArray_1419ac860(hkMemoryAllocator& alloc, const hkArrayBase<T>& a, hkTrait::TraitBool<true>);
};

template <>
hkArrayBase<hkbClipGenerator::Echo>& hkArrayBase<hkbClipGenerator::Echo>::copyFromArray_1419ac860(hkMemoryAllocator& alloc, const hkArrayBase<hkbClipGenerator::Echo>& a, hkTrait::TraitBool<true>) {
    int oldCap = getCapacity();
    if (oldCap < a.m_size) {
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, oldCap * static_cast<int>(sizeof(hkbClipGenerator::Echo)));
        }
        int numBytes = a.m_size * static_cast<int>(sizeof(hkbClipGenerator::Echo));
        m_data = static_cast<hkbClipGenerator::Echo*>(alloc.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(hkbClipGenerator::Echo));
    }
    int n = a.m_size;
    m_size = n;
    hkbClipGenerator::Echo* dst = m_data;
    const hkbClipGenerator::Echo* src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_1419ac860

// @f4 0x1419ac9f0
namespace f4m_1419ac9f0 {
class hkaDefaultAnimationControlMapperData;

class hkaMirroredSkeleton
{
public:
    hkInt16 getBonePair(hkInt16 boneIndex) const;
    void mirrorPairedBone(hkQsTransformf& transform, int boneIndex, bool additive) const;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    struct Partition
    {
        hkStringPtr m_name;
        hkInt16 m_startBoneIndex;
        hkInt16 m_numBones;
    };

    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<struct hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<hkReal> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<struct LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};

template <typename Array>
struct hkBitFieldStorage;

template <typename Storage>
class hkBitFieldBase
{
public:
    static int countOnes(const hkUint32* words, int numBits);
};

class hkbGeneratorPartitionInfo
{
public:
    hkInt16 getTrackIndexFromBoneIndex(hkInt16 boneIndex) const
    {
        if (boneIndex == 0) {
            return 0;
        }
        if (m_numPartitions <= 0) {
            return boneIndex;
        }
        typedef hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32> > > BitField;
        return static_cast<hkInt16>(BitField::countOnes(m_boneMask, boneIndex));
    }

    bool hasMaskedBone(hkInt16 boneIndex) const
    {
        const hkLong index = boneIndex;
        return ((m_boneMask[index >> 5] >> (static_cast<int>(index) & 31)) & 1) != 0;
    }

    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask;
    hkInt16 m_numBones;
    hkInt16 m_numPartitions;
};

class hkbGeneratorOutput
{
public:
    enum { TRACK_POSE = 2, FLAG_DISABLED = 0x10 };

    struct TrackHeader
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSize;
        hkReal m_onFraction;
        hkUint8 m_flags;
        hkUint8 m_type;
    };

    struct Tracks
    {
        int m_numBytes;
        int m_numTracks;
        int m_reserved[2];
        TrackHeader m_trackHeaders[TRACK_POSE + 1];
    };

    Tracks* m_tracks;
};

class hkbClipGeneratorUtils
{
public:
    static void convertTrackPoseToBonePose(int numTracks, hkQsTransformf* trackPose, hkbGeneratorOutput& output,
        const hkArray<hkInt16>& trackToBoneIndices, const hkInt16* partitionIndices, hkInt16 numPartitions,
        const hkaDefaultAnimationControlMapperData* mapperData, const hkQsTransformf* referencePose, bool additive,
        const hkaSkeleton* skeleton, const hkaMirroredSkeleton* mirroredSkeleton,
        const hkbGeneratorPartitionInfo& partitionInfo, bool mirrorTransforms);
};

// src: PC_PDB_2019 0x1419ac9f0
void hkbClipGeneratorUtils::convertTrackPoseToBonePose(int numTracks, hkQsTransformf* trackPose,
    hkbGeneratorOutput& output, const hkArray<hkInt16>& trackToBoneIndices, const hkInt16* partitionIndices,
    hkInt16 numPartitions, const hkaDefaultAnimationControlMapperData*, const hkQsTransformf*, bool additive,
    const hkaSkeleton* skeleton, const hkaMirroredSkeleton* mirroredSkeleton,
    const hkbGeneratorPartitionInfo& partitionInfo, bool mirrorTransforms)
{
    hkbGeneratorOutput::Tracks* tracks = output.m_tracks;
    const hkbGeneratorOutput::TrackHeader& poseHeader = tracks->m_trackHeaders[hkbGeneratorOutput::TRACK_POSE];
    if (tracks->m_numTracks <= hkbGeneratorOutput::TRACK_POSE ||
        (poseHeader.m_flags & hkbGeneratorOutput::FLAG_DISABLED) != 0) {
        return;
    }

    const hkLong poseOffset = poseHeader.m_dataOffset;
    hkQsTransformf* pose = reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(tracks) + poseOffset);
    hkReal* boneWeights = reinterpret_cast<hkReal*>(
        reinterpret_cast<char*>(tracks) + (poseOffset + static_cast<hkLong>(poseHeader.m_numData) * sizeof(hkQsTransformf)));
    const int numPoseBones = poseHeader.m_numData;
    const bool mirror = mirroredSkeleton != 0;
    const bool identityMapping = trackToBoneIndices.isEmpty();
    int bonesWritten = 0;

    if (numPartitions > 0) {
        hkInt16 firstTrack = 0;
        hkInt16 partitionTrack = 0;
        for (int partitionIndex = 0; partitionIndex < numPartitions; ++partitionIndex) {
            if (bonesWritten >= numPoseBones) {
                break;
            }
            const hkaSkeleton::Partition& partition = skeleton->m_partitions[partitionIndices[partitionIndex]];
            if (partitionTrack < partition.m_numBones) {
                hkInt16 trackIndex = firstTrack;
                const hkInt16 trackOffset = static_cast<hkInt16>(-firstTrack);
                do {
                    hkInt16 poseIndex;
                    if (bonesWritten >= numPoseBones || (poseIndex = trackIndex) >= numTracks) {
                        break;
                    }
                    hkQsTransformf& transform = trackPose[trackIndex];
                    if (mirror) {
                        const hkInt16 boneIndex = mirroredSkeleton->getBonePair(
                            static_cast<hkInt16>(partition.m_startBoneIndex + trackOffset + trackIndex));
                        poseIndex = partitionInfo.getTrackIndexFromBoneIndex(boneIndex);
                        if (poseIndex >= numPoseBones ||
                            (partitionInfo.m_numPartitions > 0 && !partitionInfo.hasMaskedBone(boneIndex))) {
                            continue;
                        }
                        if (mirrorTransforms) {
                            mirroredSkeleton->mirrorPairedBone(transform, boneIndex, additive);
                        }
                    }
                    if (poseIndex < numPoseBones) {
                        pose[poseIndex] = transform;
                        ++bonesWritten;
                        boneWeights[poseIndex] = 1.0f;
                    }
                } while ((partitionTrack = static_cast<hkInt16>(trackOffset + ++trackIndex)) < partition.m_numBones);
            }
            partitionTrack = 0;
            firstTrack += partition.m_numBones;
        }
    } else {
        for (hkInt16 trackIndex = 0; trackIndex < static_cast<hkInt16>(numTracks); ++trackIndex) {
            hkInt16 boneIndex = identityMapping ? trackIndex : trackToBoneIndices[trackIndex];
            hkQsTransformf& transform = trackPose[trackIndex];
            if (boneIndex == -1) {
                continue;
            }
            if (mirror) {
                boneIndex = mirroredSkeleton->getBonePair(boneIndex);
                if (boneIndex >= numPoseBones) {
                    continue;
                }
                if (mirrorTransforms) {
                    mirroredSkeleton->mirrorPairedBone(transform, boneIndex, additive);
                }
            }
            if (boneIndex < numPoseBones) {
                pose[boneIndex] = transform;
                ++bonesWritten;
                boneWeights[boneIndex] = 1.0f;
            }
        }
    }
    boneWeights[numPoseBones] = static_cast<hkReal>(bonesWritten == numPoseBones);
}
}   // namespace f4m_1419ac9f0

// @f4 0x1419acdf0
namespace f4m_1419acdf0 {
// src: PC_PDB_2019 0x1419acdf0
extern "C" unsigned char DAT_14382a4d0[];

class hkContainerHeapAllocator {};

template <typename T, typename Alloc = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaAnimationBinding {
public:
    unsigned char m_f00[0x30];
    hkArray<short> m_floatTrackToFloatSlotIndices;
};

class hkbClipGeneratorUtils {
public:
    static void generateWeightedFloatSlots(int numFloatSlots, float* floatSlotValues, int numCharacterFloatSlots, const hkaAnimationBinding& binding, float weight, float* characterFloatSlotValues);
};

void hkbClipGeneratorUtils::generateWeightedFloatSlots(int numFloatSlots, float* floatSlotValues, int numCharacterFloatSlots, const hkaAnimationBinding& binding, float weight, float* characterFloatSlotValues) {
    bool useIdentity = (binding.m_floatTrackToFloatSlotIndices.m_size == 0);
    for (int i = 0; i < numFloatSlots; ++i) {
        int slotIdx = useIdentity ? i : binding.m_floatTrackToFloatSlotIndices.m_data[i];
        if (slotIdx < numCharacterFloatSlots) {
            characterFloatSlotValues[slotIdx] = weight * floatSlotValues[i];
        }
    }
}
}   // namespace f4m_1419acdf0
