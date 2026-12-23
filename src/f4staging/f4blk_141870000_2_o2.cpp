// src/f4staging/f4blk_141870000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418720e0
namespace f4m_1418720e0 {
void FUN_141986080();

void FUN_1418720e0(void)
{
    FUN_141986080();
    return;
}
}   // namespace f4m_1418720e0

// @f4 0x1418721e0
namespace f4m_1418721e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418721e0)

struct hkMemoryAllocator_1418721e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418721e0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418721e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418721e0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418721e0<Elem_1418721e0>;
}   // namespace f4m_1418721e0

// @f4 0x141872250
namespace f4m_141872250 {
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

void FUN_141872250(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141872250

// @f4 0x1418722b0
namespace f4m_1418722b0 {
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
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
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

extern void FUN_1418720f0(hkReferencedObject* self);

void* FUN_1418722b0(hkReferencedObject* self, unsigned int flags)
{
    FUN_1418720f0(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_1418722b0

// @f4 0x141872310
namespace f4m_141872310 {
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

void FUN_141872310(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_141872310

// @f4 0x141872380
namespace f4m_141872380 {
// src: PC_PDB_2019 0x140060630 (twin 0x141872380)

struct hkMemoryAllocator_141872380 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141872380 {
    uint64_t f;
};

template <typename T>
struct hkArray_141872380 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141872380*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141872380<Elem_141872380>;
}   // namespace f4m_141872380

// @f4 0x141872490
namespace f4m_141872490 {
// src: PC_PDB_2019 0x141872490 (class name, constructor)
// src: PDB 1.10.155 (member names and types)
class hkbGeneratorPartitionInfo
{
public:
    hkbGeneratorPartitionInfo();

    unsigned int m_boneMask[8];
    unsigned int m_partitionMask[1];
    short m_numBones;
    short m_numMaxPartitions;
};

void FUN_1416550c0(void* dst, const int c, int n);  // hkString::memSet (src: PDB 1.10.155)

hkbGeneratorPartitionInfo::hkbGeneratorPartitionInfo()
    : m_numBones(0), m_numMaxPartitions(0)
{
    FUN_1416550c0(m_partitionMask, 0, sizeof(m_partitionMask));
    FUN_1416550c0(m_boneMask, 0, sizeof(m_boneMask));
}
}   // namespace f4m_141872490

// @f4 0x1418724d0
namespace f4m_1418724d0 {
extern void FUN_1416550a0(uint64_t, uint64_t, uint64_t);

int64_t FUN_1418724d0(int64_t argument1,int64_t argument2)
{
  *(uint16_t *)(argument1 + 0x24) = *(uint16_t *)(argument2 + 0x24);
  *(uint16_t *)(argument1 + 0x26) = *(uint16_t *)(argument2 + 0x26);
  FUN_1416550a0((uint64_t)(argument1 + 0x20), (uint64_t)(argument2 + 0x20), (uint64_t)(4));
  FUN_1416550a0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(0x20));
  return argument1;
}
}   // namespace f4m_1418724d0

// @f4 0x141872530
namespace f4m_141872530 {
class hkaSkeleton
{
public:
    struct Partition
    {
        void* name;
        short startBoneIndex;
        short numBones;
    };

    uint8_t unknown000[0x78];
    hkArray<Partition, hkContainerHeapAllocator> m_partitions;
};

class hkbGeneratorPartitionInfo
{
public:
    void initWithPartitionIndices(const hkaSkeleton& skeleton, const short* partitionIndices, int numPartitionIndices);

    unsigned int m_boneMask[8];
    unsigned int m_partitionMask[1];
    short m_numBones;
    short m_numMaxPartitions;
};

static void setPartitionBit(unsigned int* words, int idx) { words[idx >> 5] |= 1 << (idx & 31); }

// src: PC_PDB_2019 0x141872530
void hkbGeneratorPartitionInfo::initWithPartitionIndices(const hkaSkeleton& skeleton, const short* partitionIndices, int numPartitionIndices)
{
    m_numMaxPartitions = (short)skeleton.m_partitions.getSize();
    m_partitionMask[0] = 0;
    for (int i = 0; i < 8; ++i)
        m_boneMask[i] = 0;
    m_numBones = 0;

    for (hkLong i = 0; i < numPartitionIndices; ++i)
    {
        short partitionIndex = partitionIndices[i];
        const hkaSkeleton::Partition& partition = skeleton.m_partitions[partitionIndex];
        setPartitionBit(m_partitionMask, partitionIndex);
        const int startBoneIndex = partition.startBoneIndex;
        const int endBoneIndex = startBoneIndex + partition.numBones;
        const int startWord = startBoneIndex >> 5;
        const int endWord = endBoneIndex >> 5;
        const int startMask = -1 << (startBoneIndex & 31);
        const int endMask = ~(-1 << (endBoneIndex & 31));

        if (startWord != endWord)
        {
            m_boneMask[startWord] = (m_boneMask[startWord] & ~startMask) | startMask;
            if (endMask)
                m_boneMask[endWord] = (m_boneMask[endWord] & ~endMask) | endMask;
            hkString::memSet4(&m_boneMask[startWord + 1], -1, endWord - startWord - 1);
        }
        else
        {
            const hkUint32 mask = startMask & endMask;
            if (mask)
                m_boneMask[startWord] = (m_boneMask[startWord] & ~mask) | mask;
        }

        m_numBones += partition.numBones;
    }
}
}   // namespace f4m_141872530

// @f4 0x141872680
namespace f4m_141872680 {
typedef int16_t hkInt16;
typedef int32_t hkInt32;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename ARRAY>
struct hkBitFieldStorage
{
    ARRAY m_words;
    int m_numBits;
};

template<typename STORAGE>
class hkBitFieldBase
{
public:
    static int countOnes(const hkUint32* words, int numBits);
};

typedef hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > > hkBitField;

class hkaBone;
class hkQsTransformf;

class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;

    hkStringPtr m_name;
    hkArray<hkInt16, hkContainerHeapAllocator> m_parentIndices;
    hkArray<hkaBone, hkContainerHeapAllocator> m_bones;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_referencePose;
    hkArray<float, hkContainerHeapAllocator> m_referenceFloats;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_floatSlots;
    hkArray<LocalFrameOnBone, hkContainerHeapAllocator> m_localFrames;
    hkArray<Partition, hkContainerHeapAllocator> m_partitions;
};

namespace hkString
{
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void memSet4(void* dst, const int value, int numWords)
    {
        hkUint32* dst32 = reinterpret_cast<hkUint32*>(dst);
        for (int i = numWords - 1; i >= 0; --i)
            *(dst32++) = value;
    }
}

// Sets bits [startBit, startBit + numBits) of a word array (the hkBitField range assignment with bit value 1).
static __forceinline void setBitRange(hkUint32* words, int startBit, int numBits, int bitVal)
{
    const int endBit = startBit + numBits;
    const int startWord = startBit >> 5;
    const int endWord = endBit >> 5;
    const hkUint32 startMask = hkUint32(-1 << (startBit & 31));
    const hkUint32 endMask = ~hkUint32(-1 << (endBit & 31));
    const hkUint32 fillValue = hkUint32(-bitVal);

    if (startWord != endWord)
    {
        words[startWord] = (words[startWord] & ~startMask) | (fillValue & startMask);
        if (endMask)
            words[endWord] = (words[endWord] & ~endMask) | (fillValue & endMask);
        hkString::memSet4(&words[startWord + 1], fillValue, endWord - startWord - 1);
    }
    else
    {
        const hkUint32 mask = startMask & endMask;
        if (mask)
            words[startWord] = (words[startWord] & ~mask) | (fillValue & mask);
    }
}

class hkbGeneratorPartitionInfo
{
public:
    enum
    {
        MAX_NUM_BONES = 256,
        MAX_NUM_PARTITIONS = 32
    };

    void initWithAllPartitions(const hkaSkeleton& skeleton);


    hkUint32 m_boneMask[MAX_NUM_BONES / 32];
    hkUint32 m_partitionMask[MAX_NUM_PARTITIONS / 32];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

// Marks every bone and every partition of the skeleton as present.
// src: PC_PDB_2019 0x141872680
void hkbGeneratorPartitionInfo::initWithAllPartitions(const hkaSkeleton& skeleton)
{
    m_numMaxPartitions = hkInt16(skeleton.m_partitions.m_size);
    m_numBones = hkInt16(skeleton.m_bones.m_size);
    setBitRange(m_partitionMask, 0, m_numMaxPartitions, 1);
    setBitRange(m_boneMask, 0, m_numBones, 1);
}
}   // namespace f4m_141872680

// @f4 0x141872770
namespace f4m_141872770 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?mirror@hkbGeneratorPartitionInfo@@QEAAXAEBVhkaSkeleton@@AEBVhkaMirroredSkeleton@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Generator/hkbGeneratorPartitionInfo.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
template<class T0, class T1> class hkStringMap;
template<class T0, class T1> class hkCachedHashMap;
class hkLocalFrame;
struct hkStringMapOperations;
class hkaBone;
class hkaMirroredSkeleton;
class hkaSkeleton;
class hkbGeneratorPartitionInfo;
class hkbGeneratorPartitionInfo
{
public:
	void mirror(hkaSkeleton const & skeleton, hkaMirroredSkeleton const & mirroredSkeleton);
	void initWithPartitionIndices(hkaSkeleton const & skeleton, short const * partitionIndices, int numPartitionIndices);
	unsigned int m_boneMask[8];
	unsigned int m_partitionMask[1];
	short m_numBones;
	short m_numMaxPartitions;
};
class hkaSkeleton : public hkReferencedObject
{
public:
	struct LocalFrameOnBone;
	struct Partition;
	hkStringPtr m_name;
	hkArray<short,hkContainerHeapAllocator> m_parentIndices;
	hkArray<hkaBone,hkContainerHeapAllocator> m_bones;
	hkArray<hkQsTransformf,hkContainerHeapAllocator> m_referencePose;
	hkArray<float,hkContainerHeapAllocator> m_referenceFloats;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_floatSlots;
	hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator> m_localFrames;
	hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator> m_partitions;
};
struct hkStringMapOperations
{
};
template<> class hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
{
public:
	struct Elem;
	hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>::Elem* m_elem;
	int m_numElems;
	int m_hashMod;
	hkStringMapOperations m_ops;
};
template<> class hkStringMap<char const *,hkContainerHeapAllocator>
{
public:
	hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator> m_map;
};
class hkaMirroredSkeleton : public hkReferencedObject
{
public:
	short getPartitionPair(short pi) const;
	short* m_bonePairMap;
	short* m_partitionPairMap;
	const hkaSkeleton* m_skeleton;
	const short* m_parentIndices;
	int m_numBones;
	hkQuaternionf* m_boneInvariants;
	hkStringMap<char const *,hkContainerHeapAllocator> m_annotationNameMap;
	const hkaSkeleton::Partition* m_partitions;
	short m_numPartitions;
};
struct hkBitFieldLocal
{
    const unsigned int* m_words;
    int m_offset;
    int m_numBits;
    int get(int index) const
    {
        const int wordIdx = (index >> 5) - m_offset;
        return ((m_words[wordIdx] >> (index & 31)) & 1);
    }
};
void hkbGeneratorPartitionInfo::mirror(hkaSkeleton const & skeleton, hkaMirroredSkeleton const & mirroredSkeleton)
{
    const int numMax = m_numMaxPartitions;
    short* indices = hkAllocateStack<short>(numMax);
    int numMirrored = 0;
    const hkBitFieldLocal bits = { m_partitionMask, 0, 32 };
    for (short i = 0; i < m_numMaxPartitions; i++)
    {
        if (bits.get(i))
        {
            indices[numMirrored++] = mirroredSkeleton.getPartitionPair(i);
        }
    }
    initWithPartitionIndices(skeleton, indices, numMirrored);
    hkDeallocateStack(indices, numMax);
}
}   // namespace f4m_141872770

// @f4 0x1418728c0
namespace f4m_1418728c0 {
extern uint64_t FUN_141747590(uint64_t, uint32_t);
extern void FUN_141872b60(uint64_t, uint32_t);
extern void FUN_141872c90(uint64_t, uint64_t, uint32_t);

void FUN_1418728c0(int64_t argument1,uint64_t argument2,short argument3)
{
  short value1;
  int value2;

  value2 = (int)argument3;
  value1 = (short)FUN_141747590((uint64_t)(argument1), (uint32_t)(value2));
  if (value1 != *(short *)(argument1 + 0x24)) {
    *(short *)(argument1 + 0x24) = value1;
    FUN_141872b60((uint64_t)(argument1), (uint32_t)(value2));
    FUN_141872c90((uint64_t)(argument1), (uint64_t)(argument2), (uint32_t)(value2));
  }
  return;
}
}   // namespace f4m_1418728c0

// @f4 0x141872a00
namespace f4m_141872a00 {
struct hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;

    struct Partition
    {
        hkStringPtr m_name;
        short m_startBoneIndex;
        short m_numBones;
    };

    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};

class hkbGeneratorPartitionInfo
{
public:
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    short m_numBones;
    short m_numMaxPartitions;

    short getBoneIndexFromTrackIdx(hkaSkeleton const& skeleton, short trackIndex) const;
};

// src: PC_PDB_2019 0x141872a00
short hkbGeneratorPartitionInfo::getBoneIndexFromTrackIdx(hkaSkeleton const& skeleton, short trackIndex) const
{
    short boneIdxOut = trackIndex;
    const hkUint32* partitionMask = m_partitionMask;
    short numTracks = 0;
    for (int i = 0; i < m_numMaxPartitions; ++i)
    {
        if ((partitionMask[i >> 5] >> (i & 0x1f)) & 1)
        {
            const hkaSkeleton::Partition& p = skeleton.m_partitions[i];
            int boneIdx = (int)trackIndex - (int)numTracks + (int)p.m_startBoneIndex;
            if (boneIdx >= p.m_startBoneIndex && boneIdx <= (short)(p.m_startBoneIndex + p.m_numBones - 1))
            {
                boneIdxOut = (short)boneIdx;
                break;
            }
            numTracks += p.m_numBones;
        }
    }
    return boneIdxOut;
}
}   // namespace f4m_141872a00

// @f4 0x141872ae0
namespace f4m_141872ae0 {
typedef int16_t hkInt16;
typedef int32_t hkInt32;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename ARRAY>
struct hkBitFieldStorage
{
    ARRAY m_words;
    int m_numBits;
};

template<typename STORAGE>
class hkBitFieldBase
{
public:
    static int countOnes(const hkUint32* words, int numBits);
};

typedef hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > > hkBitField;

class hkaBone;
class hkQsTransformf;

class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;

    hkStringPtr m_name;
    hkArray<hkInt16, hkContainerHeapAllocator> m_parentIndices;
    hkArray<hkaBone, hkContainerHeapAllocator> m_bones;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_referencePose;
    hkArray<float, hkContainerHeapAllocator> m_referenceFloats;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_floatSlots;
    hkArray<LocalFrameOnBone, hkContainerHeapAllocator> m_localFrames;
    hkArray<Partition, hkContainerHeapAllocator> m_partitions;
};

class hkbGeneratorPartitionInfo
{
public:
    enum
    {
        MAX_NUM_BONES = 256,
        MAX_NUM_PARTITIONS = 32
    };

    void truncateMasksToLOD(const hkaSkeleton& skeleton);

private:
    void truncateBoneMaskToNumBones(int numBones);
    void truncatePartitionMaskToNumBones(const hkaSkeleton& skeleton, int numBones);

    bool getBone(int i) const { return ((m_boneMask[i >> 5] >> (i & 0x1f)) & 1) != 0; }

public:

    hkUint32 m_boneMask[MAX_NUM_BONES / 32];
    hkUint32 m_partitionMask[MAX_NUM_PARTITIONS / 32];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

// Cuts the masks down to the first m_numBones bones that are set (the skeleton's LOD).
// src: PC_PDB_2019 0x141872ae0
void hkbGeneratorPartitionInfo::truncateMasksToLOD(const hkaSkeleton& skeleton)
{
    int numSet = 0;
    int i = 0;
    do
    {
        if (numSet == m_numBones)
            break;
        numSet += (m_boneMask[i >> 5] >> (i & 0x1f)) & 1;
        i++;
    } while (i < MAX_NUM_BONES);
    truncateBoneMaskToNumBones(i);
    truncatePartitionMaskToNumBones(skeleton, i);
}
}   // namespace f4m_141872ae0

// @f4 0x141872e30
namespace f4m_141872e30 {
struct BitFieldWords {
    unsigned int* m_words;  // 00 (the word array)
    int m_numWords;         // 08
};

// src: PC_PDB_2019 0x141872e30 (hkBitFieldImpl::inplaceBitwiseOp<...>)
// ret = op(ret, a) word by word, from the last word down.
void FUN_141872e30(BitFieldWords* ret, const BitFieldWords* a, unsigned int (*op)(unsigned int, unsigned int))
{
    int i = a->m_numWords;
    unsigned int* retWords = ret->m_words;
    const unsigned int* aWords = a->m_words;
    while (i--) {
        retWords[i] = op(retWords[i], aWords[i]);
    }
}
}   // namespace f4m_141872e30

// @f4 0x141872e90
namespace f4m_141872e90 {
struct BitFieldWords {
    unsigned int* m_words;  // 00 (the word array)
    int m_numWords;         // 08
};

// src: PC_PDB_2019 0x141872e90 (hkBitFieldImpl::inplaceBitwiseOp<...>)
// ret = op(ret, a) word by word, from the last word down.
void FUN_141872e90(BitFieldWords* ret, const BitFieldWords* a, unsigned int (*op)(unsigned int, unsigned int))
{
    int i = a->m_numWords;
    unsigned int* retWords = ret->m_words;
    const unsigned int* aWords = a->m_words;
    while (i--) {
        retWords[i] = op(retWords[i], aWords[i]);
    }
}
}   // namespace f4m_141872e90

// @f4 0x141872f30
namespace f4m_141872f30 {
struct DataBuffer
{
    uint32_t* data;
    uint32_t count;
};

void FUN_141872f30(DataBuffer* buffer)
{
    const int32_t count = static_cast<int32_t>(buffer->count);
    uint32_t* data = buffer->data;
    for (int32_t i = count - 1; i >= 0; --i)
        *data++ = 0;
}
}   // namespace f4m_141872f30
