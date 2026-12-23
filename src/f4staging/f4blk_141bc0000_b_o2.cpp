// src/f4staging/f4blk_141bc0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <stdlib.h>

// @f4 0x141bcb3f0
namespace f4m_141bcb3f0 {
struct BinaryOutput {
    struct Methods {
        void* unknown[6];
        size_t (*write)(BinaryOutput*, const void*, size_t);
    };
    const Methods* methods;
    size_t position;

    void WriteBytes(const void* data, uint32_t bytes) {
        position += methods->write(this, data, bytes);
    }
    template<class T>
    void Write(const T& value) {
        WriteBytes(&value, sizeof(T));
    }
    template<class T>
    void WriteArray(const T* data, uint32_t count) {
        WriteBytes(data, count * static_cast<uint32_t>(sizeof(T)));
    }
};

struct NiStream {
    uint8_t unknown00[0x3a0];
    BinaryOutput* output;
};
struct PartitionObject {
    struct Methods {
        void* unknown[30];
        void (*saveBinary)(PartitionObject*, NiStream&);
    };
    const Methods* methods;
};
struct Renderer;
struct IndexBuffer;
struct MappedIndices {
    void* resource;
    uint8_t unknown08[0x18];
    uint32_t offset;
    const uint8_t* base;
    const uint8_t* local;
    const uint16_t* Data() const {
        return reinterpret_cast<const uint16_t*>(resource ? base + offset : local);
    }
};
extern Renderer DAT_1461e0900;
MappedIndices* FUN_141d0dd30(Renderer*, IndexBuffer*, bool readOnly);
void FUN_141d0dec0(Renderer*, MappedIndices*);

struct NiSkinPartition {
    struct Partition {
        IndexBuffer* triangleBuffer;
        uint64_t vertexDesc;
        PartitionObject* additionalData;
        uint16_t* bones;
        float* weights;
        uint16_t* vertexMap;
        uint8_t* boneIndices;
        uint16_t* indices;
        uint16_t* stripLengths;
        uint16_t vertexCount, triangleCount, boneCount, stripCount, bonesPerVertex;
        uint8_t lodLevel, globalVertexBuffer;

        void SaveBinary(NiStream& stream, uint32_t) const;
    };
};
static_assert(sizeof(NiSkinPartition::Partition) == 0x58, "partition stride");
uint32_t FUN_141bcb950(const NiSkinPartition::Partition* partition);

// src: NiSkinPartition RTTI and its save routine, which visits each 0x58-byte partition.
void NiSkinPartition::Partition::SaveBinary(NiStream& stream, uint32_t) const
{
    stream.output->Write(vertexCount);
    stream.output->Write(triangleCount);
    stream.output->Write(boneCount);
    stream.output->Write(stripCount);
    stream.output->Write(bonesPerVertex);
    stream.output->WriteArray(bones, boneCount);

    bool hasVertexMap = vertexMap != 0;
    stream.output->Write(hasVertexMap);
    if (hasVertexMap)
        stream.output->WriteArray(vertexMap, vertexCount);

    const uint32_t weightCount = static_cast<uint32_t>(vertexCount) * bonesPerVertex;
    bool hasWeights = weights != 0;
    stream.output->Write(hasWeights);
    if (hasWeights)
        stream.output->WriteArray(weights, weightCount);

    uint32_t indexCount;
    if (stripCount == 0) {
        indexCount = triangleCount * 3;
    } else {
        stream.output->WriteArray(stripLengths, stripCount);
        indexCount = FUN_141bcb950(this);
    }
    bool hasIndices = indices != 0;
    stream.output->Write(hasIndices);
    if (hasIndices)
        stream.output->WriteArray(indices, indexCount);

    bool hasBoneIndices = boneIndices != 0;
    stream.output->Write(hasBoneIndices);
    if (hasBoneIndices)
        stream.output->WriteArray(boneIndices, weightCount);

    stream.output->Write(lodLevel);
    stream.output->Write(globalVertexBuffer);
    stream.output->Write(vertexDesc);

    MappedIndices* mapped = FUN_141d0dd30(&DAT_1461e0900, triangleBuffer, true);
    stream.output->WriteArray(mapped->Data(), triangleCount * 3);
    FUN_141d0dec0(&DAT_1461e0900, mapped);

    bool hasAdditionalData = additionalData != 0;
    stream.output->Write(hasAdditionalData);
    if (additionalData)
        additionalData->methods->saveBinary(additionalData, stream);
}
}   // namespace f4m_141bcb3f0

// @f4 0x141bcb760
namespace f4m_141bcb760 {
class BSGeometrySegmentData;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiSkinPartition
{
public:
    class Partition
    {
    public:
        bool IsEqual(Partition const& kPartition);
        unsigned int GetStripLengthSum() const;

        void* pRendererData;                    // 0x00
        unsigned __int64 uiVertexDesc;          // 0x08
        NiPointer<BSGeometrySegmentData> spSegmentData; // 0x10
        unsigned short* m_pusBones;             // 0x18
        float* m_pfWeights;                     // 0x20
        unsigned short* m_pusVertexMap;         // 0x28
        unsigned char* m_pucBonePalette;        // 0x30
        unsigned short* m_pusTriList;           // 0x38
        unsigned short* m_pusStripLengths;      // 0x40
        unsigned short m_usVertices;            // 0x48
        unsigned short m_usTriangles;           // 0x4a
        unsigned short m_usBones;               // 0x4c
        unsigned short m_usStrips;              // 0x4e
        unsigned short m_usBonesPerVertex;      // 0x50
        unsigned char m_ucLODLevel;             // 0x52
        bool m_bGlobalVB;                       // 0x53
    };
};

// src: PC_PDB_2019 0x141bcb760
bool NiSkinPartition::Partition::IsEqual(Partition const& kPartition)
{
    if (m_usVertices != kPartition.m_usVertices)
        return false;
    if (m_usTriangles != kPartition.m_usTriangles)
        return false;
    if (m_usBones != kPartition.m_usBones)
        return false;
    if (m_usStrips != kPartition.m_usStrips)
        return false;
    if (m_usBonesPerVertex != kPartition.m_usBonesPerVertex)
        return false;

    if (memcmp(m_pusBones, kPartition.m_pusBones, m_usBones * sizeof(unsigned short)) != 0)
        return false;
    if (memcmp(m_pusVertexMap, kPartition.m_pusVertexMap, m_usVertices * sizeof(unsigned short)) != 0)
        return false;
    unsigned int uiBoneCount = m_usBonesPerVertex * m_usVertices;
    if (memcmp(m_pfWeights, kPartition.m_pfWeights, uiBoneCount * sizeof(float)) != 0)
        return false;

    if (m_usStrips == 0)
    {
        if (memcmp(m_pusTriList, kPartition.m_pusTriList, m_usTriangles * (3 * sizeof(unsigned short))) != 0)
            return false;
    }
    else
    {
        if (memcmp(m_pusStripLengths, kPartition.m_pusStripLengths, m_usStrips * sizeof(unsigned short)) != 0)
            return false;
        if (memcmp(m_pusTriList, kPartition.m_pusTriList, GetStripLengthSum() * sizeof(unsigned short)) != 0)
            return false;
    }

    if ((m_pucBonePalette == NULL) != (kPartition.m_pucBonePalette == NULL))
        return false;
    if (m_pucBonePalette != NULL)
    {
        if (memcmp(m_pucBonePalette, kPartition.m_pucBonePalette, uiBoneCount) != 0)
            return false;
    }
    return true;
}
}   // namespace f4m_141bcb760

// @f4 0x141bcb8e0
namespace f4m_141bcb8e0 {
extern "C" void FUN_141b3d920(void* ptr);

struct Cls_141bcb8e0 {
    uint8_t unk00[0x20];
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

extern "C" void FUN_141bcb8e0(Cls_141bcb8e0* self, uint8_t flag)
{
    FUN_141b3d920(self->unk20);
    self->unk20 = nullptr;
    if (flag == 0) {
        FUN_141b3d920(self->unk28);
        self->unk28 = nullptr;
    }
    FUN_141b3d920(self->unk30);
    self->unk30 = nullptr;
    if (flag == 0) {
        FUN_141b3d920(self->unk38);
        self->unk38 = nullptr;
    }
}
}   // namespace f4m_141bcb8e0

// @f4 0x141bcb950
namespace f4m_141bcb950 {
// src: PC_PDB_2019 0x141bcb950
// Gamebryo/CoreLibs/NiMain/NiSkinPartition.cpp

class NiSkinPartition
{
public:
    class Partition
    {
    public:
        unsigned int GetStripLengthSum() const;

        void* pRendererData;                    // +0x00
        unsigned __int64 uiVertexDesc;          // +0x08
        void* spSegmentData;                    // +0x10
        unsigned short* m_pusBones;             // +0x18
        float* m_pfWeights;                     // +0x20
        unsigned short* m_pusVertexMap;         // +0x28
        unsigned char* m_pucBonePalette;        // +0x30
        unsigned short* m_pusTriList;           // +0x38
        unsigned short* m_pusStripLengths;      // +0x40
        unsigned short m_usVertices;            // +0x48
        unsigned short m_usTriangles;           // +0x4a
        unsigned short m_usBones;               // +0x4c
        unsigned short m_usStrips;              // +0x4e
        unsigned short m_usBonesPerVertex;      // +0x50
        unsigned char m_ucLODLevel;             // +0x52
        bool m_bGlobalVB;                       // +0x53
    };
};

unsigned int NiSkinPartition::Partition::GetStripLengthSum() const
{
    unsigned int uiSum = 0;
    for (unsigned int i = 0; i < m_usStrips; ++i)
        uiSum += m_pusStripLengths[i];
    return uiSum;
}
}   // namespace f4m_141bcb950

// @f4 0x141bcba30
namespace f4m_141bcba30 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned __int64 u20;
};
extern void* DAT_142e18e38[];
void FUN_141b94ee0(Object* apThis);

Object* FUN_141bcba30(Object* apThis)
{
	FUN_141b94ee0(apThis);
	apThis->pVtable = DAT_142e18e38;
	apThis->u18 = 0;
	apThis->u10 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_141bcba30

// @f4 0x141bcba70
namespace f4m_141bcba70 {
extern int DAT_1438cce00;struct Allocator{void FUN_141b0f450(int*);void FUN_141b0f2e0(void*,bool);};extern Allocator DAT_1438cc980;extern void* DAT_142e18e38[];extern void* DAT_142c4cc38[];extern long DAT_145c08e70;struct Header{int count;int unknown;};struct Element{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void FUN_141bcac50();};struct Object{void* vtable;void* field08;void* field10;Element* keys;void FUN_141bcba70();};void Object::FUN_141bcba70(){vtable=DAT_142e18e38;Element* data=keys;if(data){Header* header=reinterpret_cast<Header*>(data)-1;int count=header->count;Element* end=data+count;for(--count;count>=0;--count)(--end)->FUN_141bcac50();if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(header,false);}vtable=DAT_142c4cc38;_InterlockedDecrement(&DAT_145c08e70);}
}   // namespace f4m_141bcba70

// @f4 0x141bcbb20
namespace f4m_141bcbb20 {
// The game's shared allocator state and scrap heap.  src: modding community
extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

extern "C" void FUN_141b0f450(void* manager, uint32_t* state);
extern "C" void FUN_141b0f2e0(void* manager, void* block, uint32_t flags);
extern "C" void FUN_141bcac50(void* element);

// One element of the managed array; only its stride is known here.  src: 0x58-byte stride in the destructor loop
struct Element {
    uint8_t bytes[0x58];
};

// A heap block holding a counted array: the count precedes the elements.  src: RTTI (BSTArray)
struct ArrayBlock {
    int32_t count;   // 0x00
    uint32_t pad;    // 0x04
    Element items[1]; // 0x08
};

// Owner of the counted array, kept as a pointer and a cached count.  src: reasoned name (layout from the stores)
struct Owner {
    uint64_t pad00[2]; // 0x00
    int32_t count;     // 0x10
    uint32_t pad14;    // 0x14
    Element* data;     // 0x18
};

void FUN_141bcbb20(Owner* self, Element* data, int32_t count)
{
    if (self->data != NULL) {
        ArrayBlock* block = (ArrayBlock*)((char*)self->data - 8);
        int32_t n = block->count;
        Element* end = self->data + n;
        while (--n >= 0) {
            FUN_141bcac50(--end);
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, 0);
    }
    self->count = count;
    self->data = data;
}
}   // namespace f4m_141bcbb20

// @f4 0x141bcbc30
namespace f4m_141bcbc30 {
struct NiRTTI;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
};

namespace BSGraphics { class TriShape; }
class NiSkinPartition : public NiObject {
public:
    struct Partition {
        BSGraphics::TriShape* shape;
        uint64_t vertexDesc;
        NiObject* skinData;
        uint16_t* bones;
        float* weights;
        uint16_t* vertexMap;
        uint8_t* bonePalette;
        uint16_t* triangles;
        uint16_t* stripLengths;
        uint16_t numVertices, numTriangles, numBones, numStrips, bonesPerVertex;
        uint8_t lodLevel;
        bool globalVB;
    };

    unsigned int numPartitions;
    Partition* partitions;
    bool GetLevelActive(unsigned int mode, unsigned int level);
};

extern "C" const bool DAT_143849860[2][4][3];

// src: PC_PDB_2019 0x141bcbc30
bool NiSkinPartition::GetLevelActive(unsigned int mode, unsigned int level)
{
    bool active = false;
    for (unsigned int i = 0; i < numPartitions; ++i) {
        const Partition& partition = partitions[i];
        if (DAT_143849860[mode][level][partition.lodLevel]) {
            active = true;
            break;
        }
    }
    return active;
}
}   // namespace f4m_141bcbc30

// @f4 0x141bcbc90
namespace f4m_141bcbc90 {
struct SortedIndexArray {
    const uint16_t* entries;
    uint32_t capacity;
    uint32_t size;

    bool FUN_141bcbc90(const SortedIndexArray& required) const;
};

bool SortedIndexArray::FUN_141bcbc90(const SortedIndexArray& required) const
{
    uint32_t index = 0;
    for (uint32_t needed = 0; needed < required.size; ++needed) {
        while (index < size && entries[index] < required.entries[needed]) {
            ++index;
        }
        if (index == size || entries[index] != required.entries[needed]) {
            return false;
        }
        ++index;
    }
    return true;
}
}   // namespace f4m_141bcbc90

// @f4 0x141bcbd30
namespace f4m_141bcbd30 {
// src: PC_PDB_2019 0x141bcbd30
template <class T>
class NiTPrimitiveSet
{
protected:
    // src: reasoned names for the backing array, capacity, and element count
    T* m_pElements;
    unsigned int m_uiCapacity;
    unsigned int m_uiSize;
};

// src: PC_PDB_2019 0x141bcbd30
class NiSkinPartition
{
public:
    class BoneSet : public NiTPrimitiveSet<unsigned short>
    {
    public:
        unsigned int MergedSize(const BoneSet& kThat) const;

    private:
        int iWValue;
    };
};

// src: PC_PDB_2019 0x141bcbd30
unsigned int NiSkinPartition::BoneSet::MergedSize(const BoneSet& kThat) const
{
    const unsigned int endBone = UINT16_MAX;
    unsigned int thatIndex = 0;
    unsigned int thisIndex = 0;
    unsigned int mergedSize = 0;
    unsigned short thisBone = m_pElements[thisIndex];
    unsigned int thatBone = kThat.m_pElements[thatIndex];

    // Q14: Keep the explicit next indices and compare the widened right-hand value as a bone index.
    while (thisBone != endBone || static_cast<unsigned short>(thatBone) != endBone)
    {
        const unsigned short thatBoneIndex = static_cast<unsigned short>(thatBone);
        if (thatBoneIndex < thisBone)
        {
            const unsigned int nextIndex = thatIndex + 1;
            thatBone = nextIndex < kThat.m_uiSize ? kThat.m_pElements[nextIndex] : endBone;
            thatIndex = nextIndex;
        }
        else
        {
            if (thatBoneIndex == thisBone)
            {
                const unsigned int nextIndex = thatIndex + 1;
                thatBone = nextIndex < kThat.m_uiSize ? kThat.m_pElements[nextIndex] : endBone;
                thatIndex = nextIndex;
            }
            const unsigned int nextIndex = thisIndex + 1;
            thisBone = nextIndex < m_uiSize ? m_pElements[nextIndex] : static_cast<unsigned short>(endBone);
            thisIndex = nextIndex;
        }
        ++mergedSize;
    }

    return mergedSize;
}
}   // namespace f4m_141bcbd30

// @f4 0x141bcbde0
namespace f4m_141bcbde0 {
void* NiMalloc(size_t size);
void NiFree(void* memory);

class NiSkinPartition {
public:
    class BoneSet {
    public:
        void Merge(const BoneSet& other);

    private:
        unsigned int GetBone(unsigned int index) const
        {
            return index < count ? bones[index] : 0xffff;
        }

        unsigned short* bones;
        unsigned int capacity;
        unsigned int count;
    };
};

// src: PC_PDB_2019 0x141bcbde0
void NiSkinPartition::BoneSet::Merge(const BoneSet& other)
{
    const unsigned short end = 0xffff;
    // An empty set stores the end marker at its first slot.
    unsigned short leftBone = bones[0];
    unsigned int rightBone = other.bones[0];
    unsigned int right = 0;
    unsigned int left = 0;
    unsigned int mergedCount = 0;
    const unsigned int mergedCapacity = count + other.count;
    unsigned short* merged = static_cast<unsigned short*>(NiMalloc(mergedCapacity * sizeof(unsigned short)));

    while (leftBone != end || static_cast<unsigned short>(rightBone) != end) {
        unsigned short bone;
        if (static_cast<unsigned short>(rightBone) < leftBone) {
            bone = static_cast<unsigned short>(rightBone);
            rightBone = other.GetBone(++right);
        } else {
            bone = leftBone;
            if (static_cast<unsigned short>(rightBone) == leftBone)
                rightBone = other.GetBone(++right);
            leftBone = static_cast<unsigned short>(GetBone(++left));
        }
        merged[mergedCount++] = bone;
    }

    NiFree(bones);
    capacity = mergedCapacity;
    bones = merged;
    count = mergedCount;
}
}   // namespace f4m_141bcbde0

// @f4 0x141bcbf00
namespace f4m_141bcbf00 {
// The compare function handed to bsearch.  src: reasoned name
extern "C" char DAT_141bcc080[];

// The table scanned by the searches.  src: reasoned name
struct SearchSet {
    char pad00[0x0c];
    uint32_t count;    // +0x0c
    void* data;        // +0x00
};

// One group of keys to look up.  src: reasoned name
struct Group {
    void* entries;     // +0x00
    char pad08[4];
    uint32_t count;    // +0x0c
};

// The lookup state.  src: reasoned name
struct Lookup {
    void* values;      // +0x00
    char pad08[4];
    uint32_t count;    // +0x0c
};

extern "C" __declspec(dllimport) void* __cdecl bsearch(const void* key, const void* base, size_t count,
                                            size_t width, int (__cdecl* compare)(const void*, const void*));

// Tells whether every key of the three groups is present in the value table.
// src: reasoned name
bool FUN_141bcbf00(Lookup* self, const uint16_t* keys, const Group* groups)
{
    for (uint32_t i = 0; i < 3; ++i) {
        const Group* group = &groups[keys[i]];
        uint32_t count = group->count;

        uint32_t j = 0;
        if (count != 0) {
            uint64_t offset = 0;
            do {
                uint16_t key = *(const uint16_t*)((const char*)group->entries + offset);
                if (bsearch(&key, self->values, self->count, 2,
                            (int (__cdecl*)(const void*, const void*))(void*)DAT_141bcc080) == NULL)
                    return false;
                ++j;
                offset += 8;
            } while (j < count);
        }
    }

    return true;
}
}   // namespace f4m_141bcbf00

// @f4 0x141bcbfd0
namespace f4m_141bcbfd0 {
int __cdecl DAT_141bcc080(const void* a, const void* b);

struct Entry_141bcbfd0
{
    uint16_t id;
    char pad[6];
};

struct IdArray_141bcbfd0
{
    uint16_t* data;             // 0x00
    char pad08[4];
    uint32_t size;              // 0x0c
};

struct EntryArray_141bcbfd0
{
    Entry_141bcbfd0* data;      // 0x00
    char pad08[4];
    uint32_t size;              // 0x0c
};

bool FUN_141bcbfd0(IdArray_141bcbfd0* sorted, EntryArray_141bcbfd0* entries)
{
    uint32_t count = entries->size;
    uint32_t i = 0;
    if (count)
    {
        uint64_t offset = i;
        do
        {
            uint16_t key = *(uint16_t*)((char*)entries->data + offset);
            if (!bsearch(&key, sorted->data, sorted->size, sizeof(uint16_t), DAT_141bcc080))
                return false;
            ++i;
            offset += sizeof(Entry_141bcbfd0);
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_141bcbfd0
