// src/f4staging/f4blk_141fa0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141fad010
namespace f4m_141fad010 {
class hkaAnimationReferenceFrame;
class hkaAnnotationTrack;
class hkaBone;

// Object member names and extents come from the executable's class reflection.
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;

    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};

class hkaAnimation : public hkReferencedObject
{
public:
    struct DataChunk;

    virtual void sampleTracks(float, hkQsTransformf*, float*) const = 0;
    virtual void samplePartialTracks(float, unsigned int, hkQsTransformf*, unsigned int, float*) const;
    virtual void sampleIndividualTransformTracks(float, const short*, unsigned int, hkQsTransformf*) const = 0;
    virtual void sampleIndividualFloatTracks(float, const short*, unsigned int, float*) const = 0;
    virtual int getSizeInBytes() const = 0;
    virtual int getNumOriginalFrames() const = 0;
    virtual int getNumDataChunks(unsigned int, float) const;
    virtual void getDataChunks(unsigned int, float, DataChunk*, int) const;
    virtual int getMaxSizeOfCombinedDataChunks() const;
    virtual int getMaxDecompressionTempBytes() const;

protected:
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkRefPtr<hkaAnimationReferenceFrame> m_extractedMotion;
    hkArray<hkaAnnotationTrack> m_annotationTracks;
};

class hkaQuantizedAnimation : public hkaAnimation
{
public:
    virtual int getMaxDecompressionTempBytes() const;

private:
    hkArray<unsigned char> m_data;
    unsigned int m_endian;
    const hkaSkeleton* m_skeleton;
};

static_assert(sizeof(hkaAnimation) == 0x38, "Animation base size");
static_assert(sizeof(hkaQuantizedAnimation) == 0x58, "Quantized animation size");
static_assert(sizeof(hkaSkeleton) == 0x88, "Skeleton size");
static_assert(offsetof(hkaSkeleton, m_bones) == 0x28, "Skeleton bone array");
static_assert(offsetof(hkaSkeleton, m_floatSlots) == 0x58, "Skeleton float-slot array");

static inline unsigned int roundUpToVectorWidth(unsigned int count)
{
    const unsigned int mask = sizeof(hkVector4f) / sizeof(float) - 1;
    return (count + mask) & ~mask;
}

// src: PC_PDB_2019 0x141fad010
int hkaQuantizedAnimation::getMaxDecompressionTempBytes() const
{
    const hkaSkeleton& skeleton = *m_skeleton;
    const unsigned int alignedBones = roundUpToVectorWidth(skeleton.m_bones.getSize());
    const unsigned int alignedFloats = roundUpToVectorWidth(skeleton.m_floatSlots.getSize());

    // Scratch stores three pose arrays, one bone-weight array, and four float arrays.
    const unsigned int poseBufferBytes = alignedBones * sizeof(hkQsTransformf);
    const unsigned int boneWeightBytes = alignedBones * sizeof(float);
    const unsigned int floatBufferBytes = alignedFloats * sizeof(float);
    return static_cast<int>(3 * poseBufferBytes + boneWeightBytes + 4 * static_cast<hk_size_t>(floatBufferBytes));
}
}   // namespace f4m_141fad010

// @f4 0x141fad810
namespace f4m_141fad810 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_141fad810()
{
    return true;
}
}   // namespace f4m_141fad810

// @f4 0x141fad820
namespace f4m_141fad820 {
struct Record_141fad820
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 value;
};
unsigned __int64 FUN_141fad820(const Record_141fad820* record)
{
    return record->value;
}
}   // namespace f4m_141fad820

// @f4 0x141fad830
namespace f4m_141fad830 {
class hkaSkeleton;
class hkaQuantizedAnimation { public: unsigned __int64 prefix[9]; const hkaSkeleton* m_skeleton; virtual void setSkeleton(const hkaSkeleton* skeleton); };
// src: PC_PDB_2019 0x141fad830
void hkaQuantizedAnimation::setSkeleton(const hkaSkeleton* skeleton) { m_skeleton = skeleton; }
}   // namespace f4m_141fad830

// @f4 0x141fad840
namespace f4m_141fad840 {
void FUN_141fad840(uint32_t* dest, int limit, const uint16_t* indices, const uint32_t* values, int count)
{
    if (count <= 0)
        return;

    uint16_t index = indices[0];
    int valueIndex = 0;
    int i = 0;
    int last = count - 1;

    while (i < last)
    {
        if ((int)index >= limit)
            break;
        dest[index] = values[valueIndex];
        ++valueIndex;
        ++i;
        index = indices[i];
    }

    if ((int)index < limit)
        dest[index] = values[valueIndex];
}
}   // namespace f4m_141fad840

// @f4 0x141fad8c0
namespace f4m_141fad8c0 {
// src: PC_PDB_2019 0x141fad8c0
class hkaCompression
{
public:
    static void sampleDynamicScalarsInternal(float* poseOut, int numPoseOut,
        const unsigned short* elements, const float* minimums, const float* spans,
        const unsigned short* values, int n);
};

class hkaQuantizedAnimation
{
private:
    static void sampleDynamicScalars(float* poseOut, int numPoseOut,
        const unsigned short* elements, const float* minimums, const float* spans,
        const unsigned short* values, int n);
};

// src: PC_PDB_2019 0x141fad8c0
void hkaQuantizedAnimation::sampleDynamicScalars(float* poseOut, int numPoseOut,
    const unsigned short* elements, const float* minimums, const float* spans,
    const unsigned short* values, int n)
{
    hkaCompression::sampleDynamicScalarsInternal(
        poseOut, numPoseOut, elements, minimums, spans, values, n);
}
}   // namespace f4m_141fad8c0

// @f4 0x141fad8d0
namespace f4m_141fad8d0 {
class hkaQuantizedQuaternion
{
public:
    static void unpackQuaternions48(hkVector4f& a, hkVector4f& b, hkVector4f& c, hkVector4f& d, unsigned short const* const in);
};

class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion48(unsigned char const* in, hkQuaternionf* out);
};

class hkaQuantizedAnimation
{
private:
    static void sampleRotations(hkQuaternionf* poseOut, int numPoseOut, unsigned short const* elements, unsigned short const* values, int n);
};

// src: PC_PDB_2019 0x141fad8d0
void hkaQuantizedAnimation::sampleRotations(hkQuaternionf* poseOut, int numPoseOut, unsigned short const* elements, unsigned short const* values, int n)
{
    if (n <= 0)
    {
        return;
    }
    int i = 0;
    int k = 0;
    // static version: blocks of four whose last track is still wanted
    {
        hkVector4f b, c, d;
        const int n4 = (n & ~3) - 4;
        if (n4 > 0)
        {
            unsigned short e3 = elements[i + 3];
            for (; i < n4; i += 4, k += 12, e3 = elements[i + 3])
            {
                if (e3 >= numPoseOut)
                {
                    break;
                }
                const unsigned short e0 = elements[i + 0];
                const unsigned short e1 = elements[i + 1];
                const unsigned short e2 = elements[i + 2];
                hkVector4f a;
                hkaQuantizedQuaternion::unpackQuaternions48(a, b, c, d, values + k);
                // Q14: each quaternion is read with load<4> into the pose; a plain copy (poseOut[e].m_vec = a) compiles to
                // the same instructions with xmm0 for all four, where the original alternates xmm0 and xmm1.
                poseOut[e0].m_vec.load<4>((const float*)&a);
                poseOut[e1].m_vec.load<4>((const float*)&b);
                poseOut[e2].m_vec.load<4>((const float*)&c);
                poseOut[e3].m_vec.load<4>((const float*)&d);
            }
        }
    }
    // dynamic version: the remaining tracks one at a time
    while (i < n)
    {
        for (int j = 0; j < 12; j += 3)
        {
            if (i >= n)
            {
                break;
            }
            const unsigned short indexNeeded = elements[i];
            if (indexNeeded >= numPoseOut)
            {
                return;
            }
            hkaSignedQuaternion::unpackSignedQuaternion48((unsigned char const*)(values + k + j), poseOut + indexNeeded);
            i++;
        }
        k += 12;
    }
}
}   // namespace f4m_141fad8d0

// @f4 0x141fadaf0
namespace f4m_141fadaf0 {
// hkQsTransformf: 48 bytes (3 × hkVector4f) // src: reasoned
struct hkQsTransformf {
    char pad[48];
};

// hkContainerTempAllocator singleton // src: PDB 1.10.155
struct hkContainerTempAllocator {
    void* vtable;
};

extern "C" hkContainerTempAllocator DAT_14382a4c8;

// hkArray layout: m_data (ptr), m_size (int), m_capacityAndFlags (int) // src: PDB 1.10.155
template <class T, class Alloc>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArray<hkQsTransformf, hkContainerTempAllocator> constructor // src: PDB 1.10.155
hkArray<hkQsTransformf, hkContainerTempAllocator>* FUN_141fadaf0(
    hkArray<hkQsTransformf, hkContainerTempAllocator>* pThis, int n)
{
    hkQsTransformf* pData = nullptr;
    int capacity = 0x80000000;
    int originalN = n;

    pThis->m_data = nullptr;
    pThis->m_size = 0;
    pThis->m_capacityAndFlags = 0x80000000;

    if (n != 0)
    {
        int byteSize = n * 48;
        void** pVtbl = (void**)DAT_14382a4c8.vtable;
        pData = (hkQsTransformf*)((void*(*) (hkContainerTempAllocator*, int*))(pVtbl[3]))(&DAT_14382a4c8, &byteSize);
        n = byteSize / 48;
    }

    pThis->m_size = originalN;
    if (n != 0)
        capacity = n;

    pThis->m_data = pData;
    pThis->m_capacityAndFlags = capacity;
    return pThis;
}
}   // namespace f4m_141fadaf0

// @f4 0x141fadb80
namespace f4m_141fadb80 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4c8[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141fadb80(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4c8;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141fadb80

// @f4 0x141fadbe0
namespace f4m_141fadbe0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4c8[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141fadbe0(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4c8;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141fadbe0

// @f4 0x141fadd10
namespace f4m_141fadd10 {
// Havok object model types, layouts from the PDB. // src: PDB 1.10.155

struct hkBaseObject {
    const void* __vftable; // 0x00
};

// Reference-counted Havok base object. m_memSizeAndRefCount packs the allocation
// size in its high word and the reference count in its low word; a zero size
// disables reference counting. // src: PDB 1.10.155, CommonLibF4
struct hkReferencedObject : hkBaseObject {
    union {
        volatile long m_memSizeAndRefCount;
        struct {
            uint16_t m_refCount;
            uint16_t m_memSize;
        };
    };
};

struct hkVector4f { // src: PDB 1.10.155
    __m128 m_quad;
};

struct hkMatrix4f {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

struct hkBool { // src: PDB 1.10.155
    char m_bool;
    hkBool& operator=(bool b)
    {
        m_bool = (char)b;
        return *this;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hclVectorBuffer { // src: PDB 1.10.155
    void* m_bufferStart;        // 0x00
    unsigned int m_numElements; // 0x08
    unsigned char m_stride;     // 0x0c
    unsigned int m_flags;       // 0x10
};

struct hclTriangleBuffer { // src: PDB 1.10.155
    const void* m_bufferStart;   // 0x00
    unsigned int m_numElements;  // 0x08
    unsigned char m_stride;      // 0x0c
    hkBool m_use16BitsIndices;   // 0x0d
};

struct __declspec(align(16)) hclBuffer : hkReferencedObject { // src: PDB 1.10.155
    hclVectorBuffer m_positions;      // 0x10
    hclTriangleBuffer m_triangles;    // 0x28
    hclVectorBuffer m_normals;        // 0x38
    hclVectorBuffer m_tangents;       // 0x50
    hclVectorBuffer m_biTangents;     // 0x68
    hkMatrix4f m_worldFromMesh;       // 0x80
    hkMatrix4f m_meshFromWorld;       // 0xc0
    unsigned int m_currentShadowIndex; // 0x100
};

struct hclBufferLayout { // src: PDB 1.10.155
    struct BufferElement {
        unsigned char m_vectorConversion;
        unsigned char m_vectorSize;
        unsigned char m_slotId;
        unsigned char m_slotStart;
    };
    struct Slot {
        unsigned char m_flags;
        unsigned char m_stride;
    };
    BufferElement m_elementsLayout[4];
    Slot m_slots[4];
    unsigned char m_numSlots;
    unsigned char m_triangleFormat;
};

struct __declspec(align(8)) hclBufferDefinition : hkReferencedObject { // src: PDB 1.10.155
    const char* m_name;             // 0x10 (hkStringPtr)
    int m_type;                     // 0x18
    int m_subType;                  // 0x1c
    unsigned int m_numVertices;     // 0x20
    unsigned int m_numTriangles;    // 0x24
    hclBufferLayout m_bufferLayout; // 0x28
};

struct __declspec(align(8)) hclScratchBufferDefinition : hclBufferDefinition { // src: PDB 1.10.155
    hkArray<unsigned short> m_triangleIndices; // 0x48
    hkBool m_storeNormals;                    // 0x58
    hkBool m_storeTangentsAndBiTangents;      // 0x59
};

struct __declspec(align(16)) hclScratchBuffer : hclBuffer { // src: PDB 1.10.155
    const hclScratchBufferDefinition* m_definition; // 0x110
};

extern const unsigned char DAT_142eaa5c8[]; // hclScratchBuffer vtable // src: PDB 1.10.155

void FUN_141e18a80(hclBuffer* self); // hclBuffer::hclBuffer // src: PDB 1.10.155

// hclScratchBuffer::hclScratchBuffer // src: PDB 1.10.155
hclScratchBuffer* FUN_141fadd10(hclScratchBuffer* self, hclScratchBufferDefinition* bufferDefinition)
{
    FUN_141e18a80(self);

    self->m_definition = bufferDefinition;
    self->__vftable = DAT_142eaa5c8;

    if (bufferDefinition->m_memSize != 0)
    {
        long previous;
        long updated;
        do
        {
            previous = bufferDefinition->m_memSizeAndRefCount;
            updated = previous ^ (((previous + 1) ^ previous) & 0xffff);
        } while (_InterlockedCompareExchange(&bufferDefinition->m_memSizeAndRefCount, updated, previous) !=
                 previous);
    }

    unsigned int numVertices = bufferDefinition->m_numVertices;

    self->m_positions.m_stride = 16;
    self->m_positions.m_bufferStart = nullptr;
    self->m_positions.m_flags = 1;
    self->m_positions.m_numElements = numVertices;

    if (bufferDefinition->m_storeNormals.m_bool != 0)
    {
        self->m_normals.m_numElements = numVertices;
        self->m_normals.m_bufferStart = nullptr;
        self->m_normals.m_stride = 16;
        self->m_normals.m_flags = 1;
    }

    if (bufferDefinition->m_storeTangentsAndBiTangents.m_bool != 0)
    {
        self->m_tangents.m_numElements = numVertices;
        self->m_tangents.m_bufferStart = nullptr;
        self->m_tangents.m_stride = 16;
        self->m_tangents.m_flags = 1;
        self->m_biTangents.m_numElements = numVertices;
        self->m_biTangents.m_bufferStart = nullptr;
        self->m_biTangents.m_stride = 16;
        self->m_biTangents.m_flags = 1;
    }

    if (bufferDefinition->m_numTriangles > 0)
    {
        unsigned short* indices = bufferDefinition->m_triangleIndices.m_data;
        self->m_triangles.m_stride = 6;
        self->m_triangles.m_bufferStart = indices;
        unsigned int numTriangles = bufferDefinition->m_numTriangles;
        self->m_triangles.m_numElements = numTriangles;
        self->m_triangles.m_use16BitsIndices = true;
    }
    else
    {
        self->m_triangles.m_numElements = 0;
        self->m_triangles.m_bufferStart = nullptr;
    }

    return self;
}
}   // namespace f4m_141fadd10

// @f4 0x141faddf0
namespace f4m_141faddf0 {
class hkReferencedObject
{
public: // members
    virtual ~hkReferencedObject();
    virtual void getClassType();
    virtual void calcContentStatistics();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// Base-class destructor.
void FUN_141e18b50(void* object);

class hclScratchBuffer
{
public: // members
    virtual ~hclScratchBuffer();

    char data[0x108];
    hkReferencedObject* m_buffer; // 110
};

// src: RTTI hclScratchBuffer
hclScratchBuffer::~hclScratchBuffer()
{
    m_buffer->removeReference();
    FUN_141e18b50(this);
}
}   // namespace f4m_141faddf0

// @f4 0x141fade60
namespace f4m_141fade60 {
class hclScratchBuffer;

// src: RTTI (slot 4 of hclScratchBuffer's vtable); the function's name is not known. Returns the buffer's size in bytes:
// one 0x80-aligned block of 16-byte vertices (count at +0x20 of the definition at +0x110) per stored channel.
int FUN_141fade60(hclScratchBuffer* object)
{
    const char* definition = *reinterpret_cast<const char* const*>(reinterpret_cast<const char*>(object) + 0x110);
    uint8_t channels = (definition[0x59] ? 2 : 0) + ((definition[0x58] != 0) + 1);
    return channels * ((*reinterpret_cast<const int*>(definition + 0x20) * 16 + 0x7F) & ~0x7F);
}
}   // namespace f4m_141fade60

// @f4 0x141fadea0
namespace f4m_141fadea0 {
class hclBufferDefinition : public hkReferencedObject
{
public:
    char m_bufferMetadata[0x10];
    hkUint32 m_numVertices;
    hkUint32 m_numTriangles;
    char m_bufferLayout[0x20];
};

class hclScratchBufferDefinition : public hclBufferDefinition
{
public:
    hkArray<hkUint16, hkContainerHeapAllocator> m_triangleIndices;
    bool m_storeNormals;
    bool m_storeTangentsAndBiTangents;
};

class hclBuffer : public hkReferencedObject
{
    struct Channel
    {
        hkVector4f* m_data;
        char m_channelMetadata[0x10];
    };

protected:
    Channel m_positions;
    char m_triangleData[0x10];
    Channel m_normals;
    Channel m_tangents;
    Channel m_biTangents;
    hkMatrix4f m_objectToWorld;
    hkMatrix4f m_worldToObject;

public:
    virtual void* _prepareRuntimeBuffers(void* buffer);
};

class hclScratchBuffer : public hclBuffer
{
    char m_runtimeBufferState[0x10];
    const hclScratchBufferDefinition* m_definition;

public:
    virtual void* _prepareRuntimeBuffers(void* buffer);
};

// src: PC_PDB_2019 0x141fadea0
void* hclScratchBuffer::_prepareRuntimeBuffers(void* buffer)
{
    const int channelBytes = (m_definition->m_numVertices * sizeof(hkVector4f) + 127) & ~127u;
    m_positions.m_data = static_cast<hkVector4f*>(buffer);
    buffer = static_cast<char*>(buffer) + channelBytes;

    if (m_definition->m_storeNormals)
    {
        m_normals.m_data = static_cast<hkVector4f*>(buffer);
        buffer = static_cast<char*>(buffer) + channelBytes;
    }
    if (m_definition->m_storeTangentsAndBiTangents)
    {
        m_tangents.m_data = static_cast<hkVector4f*>(buffer);
        buffer = static_cast<char*>(buffer) + channelBytes;
        m_biTangents.m_data = static_cast<hkVector4f*>(buffer);
        return static_cast<char*>(buffer) + channelBytes;
    }
    return buffer;
}
}   // namespace f4m_141fadea0

// @f4 0x141fadef0
namespace f4m_141fadef0 {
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
void FUN_141fadef0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141fadef0

// @f4 0x141fadf40
namespace f4m_141fadf40 {
void FUN_141faddf0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclScratchBuffer; REASONED destroys the object and conditionally releases its storage.
void* DeletehclScratchBuffer(void* object, uint32_t flags) {
    FUN_141faddf0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 288 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141fadf40

// @f4 0x141fadfa0
namespace f4m_141fadfa0 {
extern void* DAT_142eaa728;

class hclShadowBufferDefinition {
public:
    void* vftable;
    mutable union RefAndFlags {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    } m_ref;
    uint32_t pad0c;
    char pad10[0x10];
    uint32_t m_numVertices;
    uint32_t m_numTriangles;
    char pad28[0x20];
    uint16_t* m_triangleIndices;
    uint32_t m_triangleIndicesSize;
    uint32_t m_triangleIndicesCap;
    bool m_shadowPositions;
    bool m_shadowNormals;
    bool m_shadowTangents;
    bool m_shadowBiTangents;
    char pad5c[4];
};

struct hclShadowChannel {
    void* m_data;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint8_t pad0d[3];
    uint32_t m_slot;
    uint32_t pad14;
};

struct hclShadowTriangles {
    uint16_t* m_data;
    uint32_t m_numElements;
    volatile uint8_t m_stride;
    volatile uint8_t m_format;
    uint8_t pad0e[2];
};

class hclBuffer {
public:
    hclBuffer();
    virtual ~hclBuffer();

    uint64_t pad08;
    void* m_positionsData;
    uint32_t m_positionsCount;
    uint8_t m_positionsStride;
    uint8_t pad1d[3];
    uint32_t m_positionsSlot;
    uint32_t pad24;
    hclShadowTriangles m_triangles;
    hclShadowChannel m_normals;
    hclShadowChannel m_tangents;
    hclShadowChannel m_biTangents;
    char pad80[0x90];
};

class hclShadowBuffer : public hclBuffer {
public:
    const hclShadowBufferDefinition* m_definition;
    uint64_t pad118;

    hclShadowBuffer(const hclShadowBufferDefinition* bufferDefinition);
};

// src: PC_PDB_2019 0x141fadfa0
hclShadowBuffer::hclShadowBuffer(const hclShadowBufferDefinition* bufferDefinition)
    : hclBuffer(), m_definition(bufferDefinition) {
    if (bufferDefinition->m_ref.m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = bufferDefinition->m_ref.m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&bufferDefinition->m_ref.m_memSizeAndRefCount, newVal, oldVal) != oldVal);
    }

    uint32_t numVertices = bufferDefinition->m_numVertices;

    if (bufferDefinition->m_shadowPositions) {
        m_positionsData = 0;
        m_positionsCount = numVertices;
        m_positionsStride = 16;
        m_positionsSlot = 1;
    } else {
        m_positionsData = 0;
        m_positionsCount = 0;
    }

    if (bufferDefinition->m_shadowNormals) {
        m_normals.m_data = 0;
        m_normals.m_numElements = numVertices;
        m_normals.m_stride = 16;
        m_normals.m_slot = 1;
    } else {
        m_normals.m_data = 0;
        m_normals.m_numElements = 0;
    }

    if (bufferDefinition->m_shadowTangents) {
        m_tangents.m_data = 0;
        m_tangents.m_numElements = numVertices;
        m_tangents.m_stride = 16;
        m_tangents.m_slot = 1;
    } else {
        m_tangents.m_data = 0;
        m_tangents.m_numElements = 0;
    }

    if (bufferDefinition->m_shadowBiTangents) {
        m_biTangents.m_data = 0;
        m_biTangents.m_numElements = numVertices;
        m_biTangents.m_stride = 16;
        m_biTangents.m_slot = 1;
    } else {
        m_biTangents.m_data = 0;
        m_biTangents.m_numElements = 0;
    }

    if (bufferDefinition->m_numTriangles > 0) {
        uint16_t* triangleIndices = bufferDefinition->m_triangleIndices;
        m_triangles.m_stride = 6;
        m_triangles.m_data = triangleIndices;
        m_triangles.m_numElements = bufferDefinition->m_numTriangles;
        m_triangles.m_format = 1;
    } else {
        m_triangles.m_numElements = 0;
        m_triangles.m_data = 0;
    }
}
}   // namespace f4m_141fadfa0
