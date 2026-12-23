// src/f4staging/f4blk_141980000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141987280
namespace f4m_141987280 {
void* FUN_1418bc910(void* arg);
void FUN_1419872d0(void* self, void* a, float b, void* c);

void FUN_141987280(void* self, void* a, float b, void* c)
{
    void* result = FUN_1418bc910(c);
    FUN_1419872d0(self, a, b, *(void**)result);
}
}   // namespace f4m_141987280

// @f4 0x1419875e0
namespace f4m_1419875e0 {
struct Table_1419875e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* entries;
};

void* FUN_1419875e0(const Table_1419875e0* table, int index)
{
    return (uint8_t*)table->entries + (int64_t)(index + 1) * 16;
}
}   // namespace f4m_1419875e0

// @f4 0x141987600
namespace f4m_141987600 {
// addr: 0x141987600
// src: reasoned name

struct hkQuaternionf_141987600
{
    __m128 m_quad;
};

struct hkaMirroredSkeleton_141987600
{
    char m_padding[0x38];
    __m128* m_boneInvariants;
};

void FUN_141987600(hkaMirroredSkeleton_141987600* self, int bone, const hkQuaternionf_141987600* axis)
{
    self->m_boneInvariants[bone + 1] = axis->m_quad;
}
}   // namespace f4m_141987600

// @f4 0x141987620
namespace f4m_141987620 {
struct Holder_141987620
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    void* target;     
};

void FUN_1416550a0(void* target, int index, int count);

void FUN_141987620(Holder_141987620* holder, int index, int count)
{
    return FUN_1416550a0(holder->target, index, count + count);
}
}   // namespace f4m_141987620

// @f4 0x141987640
namespace f4m_141987640 {
// src: PC_PDB_2019 0x141987640
unsigned int FUN_141987640(void* self, short index) {
    if (index < 0) return 0xFFFFFFFF; unsigned short* table = *(unsigned short**)((char*)self + 0x18); return table[index];
}
}   // namespace f4m_141987640

// @f4 0x141987660
namespace f4m_141987660 {
void FUN_141987660(int64_t argument1,short argument2,short argument3)
{
  *(short *)(*(int64_t *)(argument1 + 0x10) + (int64_t)argument2 * 2) = argument3;
  *(short *)(*(int64_t *)(argument1 + 0x10) + (int64_t)argument3 * 2) = argument2;
  return;
}
}   // namespace f4m_141987660

// @f4 0x141987690
namespace f4m_141987690 {
struct Holder_141987690
{
    uint64_t unk00;   
    uint64_t unk08;   
    void* ptr;        
};

void FUN_1416550a0(void* ptr, int index, int count);

void FUN_141987690(Holder_141987690* holder, int index, int count)
{
    FUN_1416550a0(holder->ptr, index, count + count);
}
}   // namespace f4m_141987690

// @f4 0x1419876b0
namespace f4m_1419876b0 {
// src: PC_PDB_2019 0x1419876b0
unsigned int FUN_1419876b0(void* self, short index) {
    if (index < 0) return 0xFFFFFFFF;
    unsigned short* table = *(unsigned short**)((char*)self + 0x10);
    return table[index];
}
}   // namespace f4m_1419876b0

// @f4 0x1419876d0
namespace f4m_1419876d0 {
extern void FUN_1417c8ee0(uint64_t, uint64_t, uint64_t);

void FUN_1419876d0(int64_t argument1,int64_t argument2,int64_t argument3)
{
  FUN_1417c8ee0((uint64_t)(argument1 + 0x40), (uint64_t)(*(uint64_t *)(argument2 + 8) & 0xfffffffffffffffe), (uint64_t)(*(uint64_t *)(argument3 + 8) & 0xfffffffffffffffe));
  FUN_1417c8ee0((uint64_t)(argument1 + 0x40), (uint64_t)(*(uint64_t *)(argument3 + 8) & 0xfffffffffffffffe), (uint64_t)(*(uint64_t *)(argument2 + 8) & 0xfffffffffffffffe));
  return;
}
}   // namespace f4m_1419876d0

// @f4 0x141987730
namespace f4m_141987730 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_1417c8ee0(void*, void*, void*);

void FUN_141987730(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_1417c8ee0(&apArg1->m40, apArg2, apArg3);
    FUN_1417c8ee0(&apArg1->m40, apArg3, apArg2);
}
}   // namespace f4m_141987730

// @f4 0x141987780
namespace f4m_141987780 {
struct hkStringMapOperations;

template <class Operations, class Allocator>
class hkCachedHashMap
{
public:
    hkResult get(hkUlong key, hkUlong* value) const;

private:
    struct Pair;
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

class hkaSkeleton;

class hkaMirroredSkeleton : public hkReferencedObject
{
public:
    const char* getAnnotationNamePair(const char* name) const;

private:
    short* m_bonePairMap;
    short* m_partitionPairMap;
    const hkaSkeleton* m_skeleton;
    const short* m_boneParents;
    int m_numBones;
    hkQuaternionf* m_boneInvariants;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_annotationPairMap;
};

// src: PC_PDB_2019 0x141987780
const char* hkaMirroredSkeleton::getAnnotationNamePair(const char* name) const
{
    hkUlong pairedName;
    if (m_annotationPairMap.get(reinterpret_cast<hkUlong>(name), &pairedName) == HK_SUCCESS)
        return reinterpret_cast<const char*>(pairedName);
    return name;
}
}   // namespace f4m_141987780

// @f4 0x141987c30
namespace f4m_141987c30 {
class hkaAnimation {
public:
    struct DataChunk {
        void set(const void* data, unsigned int size) {
            m_data = reinterpret_cast<const unsigned char*>(data);
            m_size = size;
        }
        template <typename T>
        void setArray(const T* data, int count) {
            m_data = reinterpret_cast<const unsigned char*>(data);
            m_size = static_cast<unsigned int>(count * sizeof(T));
        }

        const unsigned char* m_data;
        unsigned int m_size;
    };
};

struct hkQuaternionf {
    uint8_t pad[16];
};

class hkaMirroredSkeleton {
public:
    void getDataChunks(hkaAnimation::DataChunk* dataOut) const;

    uint8_t base_pad[16];
    short* m_bonePairMap;
    short* m_partitionPairMap;
    const void* m_skeleton;
    const short* m_parentIndices;
    int m_numBones;
    hkQuaternionf* m_boneInvariants;
    uint8_t m_annotationNameMap[24];
    const uint8_t (*m_partitions)[16];
    short m_numPartitions;
};

int FUN_1419881d0(const hkaMirroredSkeleton* self);

// src: PC_PDB_2019 0x141987c30
void hkaMirroredSkeleton::getDataChunks(hkaAnimation::DataChunk* dataOut) const {
    dataOut[0].set(this, sizeof(*this));
    dataOut[1].set(m_parentIndices, FUN_1419881d0(this) * sizeof(short));
    dataOut[2].setArray(m_boneInvariants, FUN_1419881d0(this) + 1);
    dataOut[3].set(m_bonePairMap, FUN_1419881d0(this) * sizeof(short));
    dataOut[4].set(m_partitions, m_numPartitions * 16);
}
}   // namespace f4m_141987c30
