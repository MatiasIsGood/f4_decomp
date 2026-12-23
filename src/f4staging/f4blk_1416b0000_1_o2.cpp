// src/f4staging/f4blk_1416b0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x1416b12b0
namespace f4m_1416b12b0 {
void FUN_141b0f2e0(void*,void*,bool);
void FUN_141b0f450(void*,int*);
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Frees a block through the memory manager singleton, initialising it on first use.
inline void Free_1416b12b0(void* apMemory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, apMemory, false);
}

// src: PC_PDB_2019 AnimationBoneTransform
struct AnimationBoneTransform;
// src: RTTI NiAVObject
class NiAVObject;

// src: PC_PDB_2019 AnimationStanceFireLocationData
template <class T>
class AnimationStanceFireLocationData;

// Fire location data generated for one stance; owns a heap block.
template <>
class AnimationStanceFireLocationData<NiPoint3>
{
public:
    AnimationStanceFireLocationData() : pData(0) {}
    AnimationStanceFireLocationData(const AnimationStanceFireLocationData& arData);
    ~AnimationStanceFireLocationData() { Free_1416b12b0(pData); }

    char unk00[0x20];
    void* pData;  // 20
};

template <>
class AnimationStanceFireLocationData<AnimationBoneTransform>
{
public:
    void GenerateData(const NiAVObject* apSkeleton, const NiPoint3& arFireLocationOffset, AnimationStanceFireLocationData<NiPoint3>& arData) const;

    uint64_t unk00[7];
};

// src: PC_PDB_2019 BSTTuple
template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

// src: PC_PDB_2019 BSTArray
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class A, class B>
    uint32_t Add(A a, B b);

    T* begin() { return size == 0 ? 0 : static_cast<T*>(this->data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

// src: RTTI IAnimationStanceData (the vtable pointer is declared by the derived class here)
class IAnimationStanceData
{
public:
    uint64_t unk08;
};

// src: PC_PDB_2019 AnimationStanceData<AnimationBoneTransform>
template <class T>
class AnimationStanceData;

template <>
class AnimationStanceData<AnimationBoneTransform> : public IAnimationStanceData
{
public:
    typedef BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3> > OutEntry_1416b12b0;
    typedef BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform> > FireEntry_1416b12b0;

    virtual void FUN_1416b12b0(unsigned int auiFireLocationKey, const NiAVObject* apSkeleton, const NiPoint3& arFireLocationOffset, BSTArray<OutEntry_1416b12b0, BSTArrayHeapAllocator>& arFireLocationArray);

    BSTArray<BSTTuple<unsigned int, uint64_t>, BSTArrayHeapAllocator> NodeLocationDataArray;  // 10
    BSTArray<FireEntry_1416b12b0, BSTArrayHeapAllocator> FireLocationDataArray;               // 28
};

// src: PC_PDB_2019 0x1416b12b0
void AnimationStanceData<AnimationBoneTransform>::FUN_1416b12b0(unsigned int auiFireLocationKey, const NiAVObject* apSkeleton, const NiPoint3& arFireLocationOffset, BSTArray<OutEntry_1416b12b0, BSTArrayHeapAllocator>& arFireLocationArray)
{
    unsigned int uiKeyGroup = auiFireLocationKey & 0xFFFF0000;

    OutEntry_1416b12b0* pOut = static_cast<OutEntry_1416b12b0*>(arFireLocationArray.data);
    if (pOut)
    {
        uint32_t uiSize = arFireLocationArray.size;
        for (uint32_t i = 0; i < uiSize; ++i)
            pOut[i].second.~AnimationStanceFireLocationData<NiPoint3>();
        arFireLocationArray.size = 0;
    }

    FireEntry_1416b12b0* pIter = FireLocationDataArray.begin();
    FireEntry_1416b12b0* pEnd = FireLocationDataArray.end();
    for (; pIter != pEnd; ++pIter)
    {
        if (auiFireLocationKey == 0xFFFFFFFF || (pIter->first & 0xFFFF0000) == uiKeyGroup)
        {
            uint32_t uiIndex = arFireLocationArray.Add(auiFireLocationKey == 0xFFFFFFFF ? pIter->first : (unsigned short)pIter->first, AnimationStanceFireLocationData<NiPoint3>());
            pIter->second.GenerateData(apSkeleton, arFireLocationOffset, arFireLocationArray[uiIndex].second);
        }
    }
}
}   // namespace f4m_1416b12b0

// @f4 0x1416b1410
namespace f4m_1416b1410 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// AnimationStanceData<NiPoint3>::GenerateFireLocationDataArray  // src: PC_PDB_2019 0x1416b1410

struct NiAVObject;  // src: PDB 1.10.155

// AnimationStanceFireLocationData<NiPoint3>  // src: PDB 1.10.155
struct FireLocationData {
    char pad[0x20];
    void* pFireLocationGridArray;  // +0x20
};

// BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>  // src: PDB 1.10.155
struct FireLocationTuple {
    uint32_t key;  // +0x00
    char pad[4];
    FireLocationData data;  // +0x08
};

// BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct FireLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// AnimationStanceData<NiPoint3>  // src: PDB 1.10.155
struct AnimationStanceData {
    char pad[40];
    FireLocationArray FireLocationDataArray;  // +0x28

    void FUN_1416b1410(uint32_t auiFireLocationKey, const NiAVObject* apSkeleton,
                       const NiPoint3& arFireLocationOffset, FireLocationArray* arFireLocationArray);
};

extern void FUN_141b0f450(unsigned char* cbuffer, unsigned int* fence);
extern void FUN_141b0f2e0(unsigned char* cbuffer, void* ptr, bool freeAll);
extern uint32_t FUN_1416ae4a0(FireLocationArray* array, uint32_t key, FireLocationData* item);
extern void FUN_1416b0e30(const void* source, const NiAVObject* skeleton, const NiPoint3& offset,
                          FireLocationData* dest);

void AnimationStanceData::FUN_1416b1410(uint32_t auiFireLocationKey, const NiAVObject* apSkeleton,
                                        const NiPoint3& arFireLocationOffset, FireLocationArray* arFireLocationArray)
{
    const NiAVObject* skeleton = apSkeleton;
    uint32_t keyHigh = auiFireLocationKey & 0xFFFF0000;
    FireLocationTuple* outBuffer = (FireLocationTuple*)arFireLocationArray->data;
    if (arFireLocationArray->data != nullptr)
    {
        uint32_t count = arFireLocationArray->size;
        if (arFireLocationArray->size != 0)
        {
            void** entry = (void**)((char*)outBuffer + 0x28);
            int64_t remaining = count;
            do
            {
                void* ptr = *entry;
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(DAT_1438cc980, ptr, false);
                entry = (void**)((char*)entry + 0x30);
            } while (--remaining != 0);
            skeleton = apSkeleton;
        }
        arFireLocationArray->size = 0;
    }

    uint32_t srcCount1 = this->FireLocationDataArray.size;
    char* pBuffer = srcCount1 == 0 ? nullptr : (char*)this->FireLocationDataArray.data;
    uint32_t srcCount2 = this->FireLocationDataArray.size;
    char* pEnd = srcCount2 == 0 ? nullptr : (char*)this->FireLocationDataArray.data + (uint64_t)srcCount2 * 48;
    if (pBuffer != pEnd)
    {
        for (;;)
        {
            if (auiFireLocationKey == 0xFFFFFFFF ||
                ((*(uint32_t*)pBuffer & 0xFFFF0000) == keyHigh))
            {
                uint32_t foundKey = auiFireLocationKey == 0xFFFFFFFF ? *(uint32_t*)pBuffer : *(uint16_t*)pBuffer;
                FireLocationData item;
                item.pFireLocationGridArray = nullptr;
                uint32_t index = FUN_1416ae4a0(arFireLocationArray, foundKey, &item);
                FUN_1416b0e30(pBuffer + 8, skeleton, arFireLocationOffset,
                              (FireLocationData*)((char*)arFireLocationArray->data + (uint64_t)index * 48 + 8));
            }
            pBuffer += 48;
            if (pBuffer == pEnd)
                return;
        }
    }
}
}   // namespace f4m_1416b1410

// @f4 0x1416b1570
namespace f4m_1416b1570 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	bool SetSize(unsigned int auiSize);

	unsigned int GetSize() const { return size; }
	T& operator[](unsigned int i) { return static_cast<T*>(this->data)[i]; }
	const T& operator[](unsigned int i) const { return static_cast<T*>(this->data)[i]; }
};

template <class T1, class T2>
struct BSTTuple
{
	T1 first;
	T2 second;
};

extern const NiPoint3 DAT_145c08da0;   // NiPoint3::ZERO

class NiAVObject;

struct AnimationBoneTransform
{
	float data[7];
};

template <class T>
class AnimationStanceNodeLocationData
{
public:
	T Locations[3];
};

namespace AnimationStanceDataUtils
{
	void TransformData(const AnimationBoneTransform& arSource, const NiAVObject* apSkeleton, const NiPoint3& arOffset, NiPoint3& arResult);
}

class IAnimationStanceData
{
public:
	virtual ~IAnimationStanceData();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void GenerateNodeLocationDataArray(const NiAVObject* apSkeleton, BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator>& arNodeLocationArray) = 0;

	unsigned int uiRefCount;
};

template <class T>
class AnimationStanceData : public IAnimationStanceData
{
public:
	virtual void GenerateNodeLocationDataArray(const NiAVObject* apSkeleton, BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator>& arNodeLocationArray);

	BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<T> >, BSTArrayHeapAllocator> NodeLocationDataArray;
};

// src: PC_PDB_2019 0x1416b1570
template <class T>
void AnimationStanceData<T>::GenerateNodeLocationDataArray(const NiAVObject* apSkeleton, BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator>& arNodeLocationArray)
{
	arNodeLocationArray.SetSize(NodeLocationDataArray.GetSize());
	for (unsigned int i = 0; i < NodeLocationDataArray.GetSize(); ++i)
	{
		arNodeLocationArray[i].first = NodeLocationDataArray[i].first;
		const AnimationStanceNodeLocationData<T>& rSource = NodeLocationDataArray[i].second;
		AnimationStanceNodeLocationData<NiPoint3>& rResult = arNodeLocationArray[i].second;
		for (unsigned int j = 0; j < 3; ++j)
		{
			AnimationStanceDataUtils::TransformData(rSource.Locations[j], apSkeleton, DAT_145c08da0, rResult.Locations[j]);
		}
	}
}

template class AnimationStanceData<AnimationBoneTransform>;
}   // namespace f4m_1416b1570

// @f4 0x1416b1650
namespace f4m_1416b1650 {
struct Rest {
    uint32_t words[9];
};

struct Entry40 {
    uint32_t id;
    Rest rest;
};

struct SourceList {
    uint8_t pad0[0x10];
    Entry40* data;
    uint8_t pad1[0x8];
    uint32_t count;
};

struct DestList {
    Entry40* data;
};

void FUN_1416b27b0(DestList* dest, uint32_t count);
void FUN_1416b11a0(const Rest* source, void* context, Rest* dest);

void FUN_1416b1650(SourceList* source, void* context, DestList* dest)
{
    FUN_1416b27b0(dest, source->count);
    for (uint32_t i = 0; i < source->count; ++i) {
        dest->data[i].id = source->data[i].id;
        FUN_1416b11a0(&source->data[i].rest, context, &dest->data[i].rest);
    }
}
}   // namespace f4m_1416b1650

// @f4 0x1416b16e0
namespace f4m_1416b16e0 {
// BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIAnimationStanceDataEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIAnimationStanceDataEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IAnimationStanceData>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIAnimationStanceDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIAnimationStanceDataEntry* GetNewEntry(BSFixedStringIBSTCreatorIAnimationStanceDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIAnimationStanceDataEntry* BSFixedStringIBSTCreatorIAnimationStanceDataEntryKernel::GetNewEntry(BSFixedStringIBSTCreatorIAnimationStanceDataEntry* entries)
{
    BSFixedStringIBSTCreatorIAnimationStanceDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1416b16e0

// @f4 0x1416b1740
namespace f4m_1416b1740 {
extern char DAT_145b03108;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1416b1740() const;
};

const void* BGSProcedureRangeExecState::FUN_1416b1740() const
{
    return &DAT_145b03108;
}
}   // namespace f4m_1416b1740

// @f4 0x1416b1750
namespace f4m_1416b1750 {
extern char DAT_145b03100;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1416b1750() const;
};

const void* BGSProcedureRangeExecState::FUN_1416b1750() const
{
    return &DAT_145b03100;
}
}   // namespace f4m_1416b1750

// @f4 0x1416b1760
namespace f4m_1416b1760 {
extern "C" uint64_t FUN_1416b1760(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1416b1760

// @f4 0x1416b1780
namespace f4m_1416b1780 {
class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    static MemoryManager* GetSingleton();
protected:
    static void UpdateInitState(char* state, unsigned int* initStatus);
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
inline MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

struct AnimationBoneTransform {
    float components[7];
    static void* operator new[](size_t size) {
        return MemoryManager::GetSingleton()->Allocate(size, 0, false);
    }
};
struct AnimationBoneTransformData;
namespace AnimationStanceDataUtils {
    void ConvertTransformData(const AnimationBoneTransformData& source, AnimationBoneTransform& dest);
}

template <class T> class BSTPointDefaultOps {};
template <class T, class Ops> class BSTPoint2 {
public:
    T x, y;
    BSTPoint2& operator=(const BSTPoint2& other) { x = other.x; y = other.y; return *this; }
};

template <class T> class AnimationStanceFireLocationData {
public:
    T FireLocation;
    BSTPoint2<char, BSTPointDefaultOps<char> > GridExtents;
    BSTPoint2<float, BSTPointDefaultOps<float> > GridStart;
    BSTPoint2<float, BSTPointDefaultOps<float> > GridSize;
    T* pFireLocationGridArray;
    void Init(const AnimationBoneTransformData& arFireLocationTransformData,
        const BSTPoint2<char, BSTPointDefaultOps<char> >& arGridExtents,
        const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridStart,
        const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridSize);
};

// src: PC_PDB_2019 0x1416b1780
template <>
void AnimationStanceFireLocationData<AnimationBoneTransform>::Init(
    const AnimationBoneTransformData& arFireLocationTransformData,
    const BSTPoint2<char, BSTPointDefaultOps<char> >& arGridExtents,
    const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridStart,
    const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridSize) {
    AnimationStanceDataUtils::ConvertTransformData(arFireLocationTransformData, FireLocation);
    GridExtents = arGridExtents;
    GridStart = arGridStart;
    GridSize = arGridSize;
    unsigned int count = GridExtents.x * GridExtents.y;
    if (count != 0) {
        pFireLocationGridArray = new AnimationBoneTransform[count];
        memset(pFireLocationGridArray, 0, sizeof(AnimationBoneTransform) * count);
    }
}
}   // namespace f4m_1416b1780

// @f4 0x1416b1b90
namespace f4m_1416b1b90 {
// Fills the three points of a triangle-like record (12 bytes each) from three source entries (32 bytes each):
// each entry is converted by FUN_1416adec0 and the point part of the result is kept. Real names unknown.

// src: Gamebryo (NiPoint3)
struct NiPoint31416b1b90
{
    NiPoint31416b1b90& operator=(const NiPoint31416b1b90& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }

    float x, y, z;
};

struct Converted1416b1b90
{
    char unk00[0x10];
    NiPoint31416b1b90 point;   // 10
    float unk1c;               // 1c
};

struct Source1416b1b90
{
    Converted1416b1b90 FUN_1416adec0() const;

    char data[0x20];
};

struct Triangle1416b1b90
{
    void SetPoints(const Source1416b1b90* sources);

    NiPoint31416b1b90 points[3];     // 00
};

void Triangle1416b1b90::SetPoints(const Source1416b1b90* sources)
{
    for (int i = 0; i < 3; ++i) {
        Converted1416b1b90 converted = sources[i].FUN_1416adec0();
        points[i] = converted.point;
    }
}
}   // namespace f4m_1416b1b90

// @f4 0x1416b1c20
namespace f4m_1416b1c20 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned* apuiInitFence);
extern void FUN_141b0f2e0(MemoryManager* self, void* apMem, bool abAlignmentRequired);

class NiBinaryStream {
public:
    struct Methods {
        void* operations[5];
        size_t (*read)(NiBinaryStream*, void*, size_t);
    } *methods;
    size_t absolutePosition;
    void Read(void* destination, size_t bytes) {
        absolutePosition += methods->read(this, destination, bytes);
    }
};

struct AnimationBoneTransform {
    float rotation[4];
    float translation[3];
};

template <class T> class AnimationStanceNodeLocationData {
public:
    AnimationStanceNodeLocationData() {}
    AnimationStanceNodeLocationData(const AnimationStanceNodeLocationData& o) {
        for (int i = 0; i < 3; ++i)
            nodeLocationArray[i] = o.nodeLocationArray[i];
    }
    T nodeLocationArray[3];
};

template <class T> class AnimationStanceFireLocationData {
public:
    AnimationStanceFireLocationData() { pFireLocationGridArray = 0; }
    AnimationStanceFireLocationData(const AnimationStanceFireLocationData& o) : FireLocation(o.FireLocation), pFireLocationGridArray(o.pFireLocationGridArray) {
        gridExtents[0] = o.gridExtents[0];
        gridExtents[1] = o.gridExtents[1];
        for (int i = 0; i < 4; ++i)
            grid[i] = o.grid[i];
    }
    ~AnimationStanceFireLocationData() {
        T* grid = pFireLocationGridArray;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, grid, false);
    }
    T FireLocation;
    char gridExtents[2];
    float grid[4];
    T* pFireLocationGridArray;
};

template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

typedef BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform> > NodeEntry;
typedef BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform> > FireEntry;

struct NodeArray : BSTArrayHeapAllocator, BSTArrayBase {};
struct FireArray : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void DestructItems(unsigned start, unsigned count) {
        FireEntry* first = static_cast<FireEntry*>(data) + start;
        for (unsigned i = 0; i < count; ++i)
            first[i].~FireEntry();
    }
    __forceinline void Clear() {
        if (data) {
            DestructItems(0, size);
            size = 0;
        }
    }
};

extern unsigned FUN_1416ae5c0(NodeArray* self, unsigned key, AnimationStanceNodeLocationData<AnimationBoneTransform> value);
extern unsigned FUN_1416ae350(FireArray* self, unsigned key, AnimationStanceFireLocationData<AnimationBoneTransform> value);
extern void FUN_1416b2040(void* self, NiBinaryStream& arStream);

class IAnimationStanceData {
public:
    virtual ~IAnimationStanceData();
    virtual bool LoadBinary(NiBinaryStream& arStream) = 0;
};

template <class T> class AnimationStanceData : public IAnimationStanceData {
public:
    char pad[8];
    NodeArray NodeLocationDataArray;
    FireArray FireLocationDataArray;
    virtual bool LoadBinary(NiBinaryStream& arStream);
};

template <>
// src: PC_PDB_2019 0x1416b1c20
bool AnimationStanceData<AnimationBoneTransform>::LoadBinary(NiBinaryStream& arStream)
{
    unsigned int uiloadVersion = 1;
    arStream.Read(&uiloadVersion, 4);
    unsigned int uinodeLocationDataCount = 0;
    arStream.Read(&uinodeLocationDataCount, 4);
    if (NodeLocationDataArray.data)
        NodeLocationDataArray.size = 0;
    for (unsigned int i = 0; i < uinodeLocationDataCount; ++i) {
        unsigned int uistanceKey = 0;
        arStream.Read(&uistanceKey, 4);
        size_t idx = FUN_1416ae5c0(&NodeLocationDataArray, uistanceKey, AnimationStanceNodeLocationData<AnimationBoneTransform>());
        AnimationBoneTransform* t = reinterpret_cast<AnimationBoneTransform*>(
            reinterpret_cast<char*>(&static_cast<NodeEntry*>(NodeLocationDataArray.data)->second) + idx * sizeof(NodeEntry));
        for (int j = 0; j < 3; ++j)
            arStream.Read(&t[j], sizeof(AnimationBoneTransform));
    }
    unsigned int uifireLocationDataCount = 0;
    arStream.Read(&uifireLocationDataCount, 4);
    FireArray* fires = &FireLocationDataArray;
    fires->Clear();
    for (unsigned int i = 0; i < uifireLocationDataCount; ++i) {
        unsigned int uistanceKey = 0;
        arStream.Read(&uistanceKey, 4);
        unsigned idx = FUN_1416ae350(fires, uistanceKey, AnimationStanceFireLocationData<AnimationBoneTransform>());
        FUN_1416b2040(&static_cast<FireEntry*>(fires->data)[idx].second, arStream);
    }
    return true;
}
}   // namespace f4m_1416b1c20

// @f4 0x1416b1e30
namespace f4m_1416b1e30 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned* apuiInitFence);
extern void FUN_141b0f2e0(MemoryManager* self, void* apMem, bool abAlignmentRequired);

class NiBinaryStream {
public:
    struct Methods {
        void* operations[5];
        size_t (*read)(NiBinaryStream*, void*, size_t);
    } *methods;
    size_t absolutePosition;
    void Read(void* destination, size_t bytes) {
        absolutePosition += methods->read(this, destination, bytes);
    }
};

struct NiPoint3 {
    float x, y, z;
};

template <class T> class AnimationStanceNodeLocationData {
public:
    AnimationStanceNodeLocationData() {}
    AnimationStanceNodeLocationData(const AnimationStanceNodeLocationData& o) {
        for (int i = 0; i < 3; ++i)
            nodeLocationArray[i] = o.nodeLocationArray[i];
    }
    T nodeLocationArray[3];
};

template <class T> class AnimationStanceFireLocationData {
public:
    AnimationStanceFireLocationData() { pFireLocationGridArray = 0; }
    AnimationStanceFireLocationData(const AnimationStanceFireLocationData& o) : FireLocation(o.FireLocation), pFireLocationGridArray(o.pFireLocationGridArray) {
        gridExtents[0] = o.gridExtents[0];
        gridExtents[1] = o.gridExtents[1];
        for (int i = 0; i < 4; ++i)
            grid[i] = o.grid[i];
    }
    ~AnimationStanceFireLocationData() {
        T* grid = pFireLocationGridArray;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, grid, false);
    }
    T FireLocation;
    char gridExtents[2];
    float grid[4];
    T* pFireLocationGridArray;
};

template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

typedef BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> > NodeEntry;
typedef BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3> > FireEntry;

struct NodeArray : BSTArrayHeapAllocator, BSTArrayBase {};
struct FireArray : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void DestructItems(unsigned start, unsigned count) {
        FireEntry* first = static_cast<FireEntry*>(data) + start;
        for (unsigned i = 0; i < count; ++i)
            first[i].~FireEntry();
    }
    __forceinline void Clear() {
        if (data) {
            DestructItems(0, size);
            size = 0;
        }
    }
};

extern unsigned FUN_1416ae730(NodeArray* self, unsigned key, AnimationStanceNodeLocationData<NiPoint3> value);
extern unsigned FUN_1416ae4a0(FireArray* self, unsigned key, AnimationStanceFireLocationData<NiPoint3> value);
extern void FUN_1416b21f0(void* self, NiBinaryStream& arStream);

class IAnimationStanceData {
public:
    virtual ~IAnimationStanceData();
    virtual bool LoadBinary(NiBinaryStream& arStream) = 0;
};

template <class T> class AnimationStanceData : public IAnimationStanceData {
public:
    char pad[8];
    NodeArray NodeLocationDataArray;
    FireArray FireLocationDataArray;
    virtual bool LoadBinary(NiBinaryStream& arStream);
};

template <>
// src: PC_PDB_2019 0x1416b1e30
bool AnimationStanceData<NiPoint3>::LoadBinary(NiBinaryStream& arStream)
{
    unsigned int uiloadVersion = 1;
    arStream.Read(&uiloadVersion, 4);
    unsigned int uinodeLocationDataCount = 0;
    arStream.Read(&uinodeLocationDataCount, 4);
    if (NodeLocationDataArray.data)
        NodeLocationDataArray.size = 0;
    for (unsigned int i = 0; i < uinodeLocationDataCount; ++i) {
        unsigned int uistanceKey = 0;
        arStream.Read(&uistanceKey, 4);
        size_t idx = FUN_1416ae730(&NodeLocationDataArray, uistanceKey, AnimationStanceNodeLocationData<NiPoint3>());
        NiPoint3* t = reinterpret_cast<NiPoint3*>(
            reinterpret_cast<char*>(&static_cast<NodeEntry*>(NodeLocationDataArray.data)->second) + idx * sizeof(NodeEntry));
        for (int j = 0; j < 3; ++j)
            arStream.Read(&t[j], sizeof(NiPoint3));
    }
    unsigned int uifireLocationDataCount = 0;
    arStream.Read(&uifireLocationDataCount, 4);
    FireArray* fires = &FireLocationDataArray;
    fires->Clear();
    for (unsigned int i = 0; i < uifireLocationDataCount; ++i) {
        unsigned int uistanceKey = 0;
        arStream.Read(&uistanceKey, 4);
        unsigned idx = FUN_1416ae4a0(fires, uistanceKey, AnimationStanceFireLocationData<NiPoint3>());
        FUN_1416b21f0(&static_cast<FireEntry*>(fires->data)[idx].second, arStream);
    }
    return true;
}
}   // namespace f4m_1416b1e30
