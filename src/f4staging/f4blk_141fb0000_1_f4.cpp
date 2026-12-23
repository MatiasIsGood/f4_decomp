// src/f4staging/f4blk_141fb0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141fb1100
namespace f4m_141fb1100 {
struct Allocator;extern Allocator DAT_14382a4d0;
struct Element_FUN_141fb0c70 {char data[0x128];Element_FUN_141fb0c70();void FUN_141fb0da0();~Element_FUN_141fb0c70(){FUN_141fb0da0();}};
struct Array_FUN_141fb1100;void FUN_1414d7140(int*,Allocator*,Array_FUN_141fb1100*,int,int);
struct Array_FUN_141fb1100 {Element_FUN_141fb0c70* data;int count,capacity;void FUN_141fb1100(Allocator*,int);};
void Array_FUN_141fb1100::FUN_141fb1100(Allocator* allocator,int n){int cap=capacity&0x3fffffff;if(cap<n){int twice=cap*2;int next=n<twice?twice:n;int status;FUN_1414d7140(&status,allocator,this,next,296);}int removed=count-n;Element_FUN_141fb0c70* end=data+n;while(--removed>=0)end[removed].~Element_FUN_141fb0c70();int added=n-count;Element_FUN_141fb0c70* first=data+count;for(int i=0;i<added;++i)new(first+i)Element_FUN_141fb0c70;count=n;}
}   // namespace f4m_141fb1100

// @f4 0x141fb12e0
namespace f4m_141fb12e0 {
struct hkResult
{
    hkResult() throw() {}
    int m_enum;
};

class hkMemoryAllocator;

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

    template <typename T>
    static void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    template <typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
            ::new (static_cast<void*>(t + i)) T;
    }
};

struct hclBufferUsageTracker
{
    struct BufferTracker
    {
        BufferTracker();
        ~BufferTracker();
        char data[0x128];
    };
};

extern hkMemoryAllocator DAT_14382a4d0;

template <typename T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    T* m_data;              // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int size);
};

// src: PC_PDB_2019 0x141fb12e0
template <>
void hkArray<hclBufferUsageTracker::BufferTracker, hkContainerHeapAllocator>::setSize(int size)
{
    this->_reserve(DAT_14382a4d0, size);
    hkArrayUtil::destruct(this->m_data + size, this->m_size - size);
    hkArrayUtil::construct(this->m_data + this->m_size, size - this->m_size);
    this->m_size = size;
}
}   // namespace f4m_141fb12e0

// @f4 0x141fb13c0
namespace f4m_141fb13c0 {
// The container heap allocator's static instance is not in the symbol map, so the arrays reach it through its placeholder.
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

class hclTransformSetUsageTracker;
struct hclTransformSetUsage;

class hclOperator
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void fillUsage(hclTransformSetUsageTracker& tracker) const;
};

struct hclTransformSetUsage
{
    struct TransformTracker
    {
        ~TransformTracker();
        uint64_t unk0;
        uint64_t unk8;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
    };
};

struct hclUsedTransformSet
{
    int transformSetIndex;
    int pad04;
    hclTransformSetUsage usage;
    uint8_t tail00;
    uint8_t tail01;
    uint8_t tail02;
    uint8_t tail03;
    uint8_t tail04;
    uint8_t tail05;
    uint8_t tail06;
    uint8_t tail07;
    uint8_t tail08;
    uint8_t tail09;
    uint8_t tail0a;
    uint8_t tail0b;
    uint8_t tail0c;
    uint8_t tail0d;
    uint8_t tail0e;
    uint8_t tail0f;
    uint8_t tail10;
    uint8_t tail11;
    uint8_t tail12;
    uint8_t tail13;
    uint8_t tail14;
    uint8_t tail15;
    uint8_t tail16;
};

struct hclClothState
{
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    hkArray<int, ContainerHeap> m_usedOperators;
    uint64_t unk28;
    uint64_t unk30;
    hkArray<hclUsedTransformSet, ContainerHeap> m_usedTransformSets;
};

class hclClothData
{
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    hkArray<hclOperator*, ContainerHeap> m_operators;
    hkArray<hclClothState*, ContainerHeap> m_clothStateDatas;
};

class hclTransformSetUsageTracker
{
public:
    struct ComponentTransformTrackers
    {
        hclTransformSetUsage::TransformTracker m_trackers[2];
    };

    static void trackClothDataTransformSetUsage(hclClothData* clothData);

protected:
    hclTransformSetUsageTracker(const hclClothData* clothData);
    void getTransformSetUsageResult(unsigned int transformSetIndex, hclTransformSetUsage& usage) const;

    const hclClothData* m_clothData;
    hkArray<ComponentTransformTrackers, ContainerHeap> m_transformSetTransformUsage;
};

// src: PC_PDB_2019 0x141fb13c0
void hclTransformSetUsageTracker::trackClothDataTransformSetUsage(hclClothData* clothData)
{
    for (int s = 0; s < clothData->m_clothStateDatas.getSize(); ++s)
    {
        hclClothState* state = clothData->m_clothStateDatas[s];
        hclTransformSetUsageTracker tracker(clothData);
        for (int i = 0; i < state->m_usedOperators.getSize(); ++i)
        {
            clothData->m_operators[state->m_usedOperators[i]]->fillUsage(tracker);
        }
        for (int i = 0; i < state->m_usedTransformSets.getSize(); ++i)
        {
            hclUsedTransformSet& u = state->m_usedTransformSets[i];
            tracker.getTransformSetUsageResult(u.transformSetIndex, u.usage);
        }
    }
}
}   // namespace f4m_141fb13c0

// @f4 0x141fb1c20
namespace f4m_141fb1c20 {
struct Half_FUN_141db2150
{
    ~Half_FUN_141db2150();
    char data[0x48];
};

// An element holding two halves, destroyed last to first.
struct Pair_141fb1c20
{
    Half_FUN_141db2150 halves[2];
};

// Destroys count elements in reverse order.
void FUN_141fb1c20(Pair_141fb1c20* elements, int32_t count)
{
    for (int32_t i = count - 1; i >= 0; --i)
        elements[i].~Pair_141fb1c20();
}
}   // namespace f4m_141fb1c20

// @f4 0x141fb1e40
namespace f4m_141fb1e40 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int size);
    virtual void BlockFree(void* block, int size);
    virtual void* BufAlloc(int& size);
    virtual void BufFree(void* buffer, int size);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct Part
{
    uint8_t unk00[0x48];

    ~Part() { FUN_141db2150(); }
    void FUN_141db2150();
};

struct PartPair
{
    Part parts[2];

};

struct PartPairArray
{
    PartPair* data;
    int size;
    int capacityAndFlags;
};

struct PartOwner
{
    void* unk00;
    PartPairArray pairs;

    void FUN_141fb1e40();
};

void PartOwner::FUN_141fb1e40()
{
    PartPair* items = pairs.data;
    for (int i = pairs.size - 1; i >= 0; --i)
        items[i].~PartPair();
    pairs.size = 0;
    if (pairs.capacityAndFlags >= 0)
    {
        hkMemoryAllocator* allocator = &DAT_14382a4d0;
        allocator->BufFree(pairs.data, (pairs.capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(PartPair)));
    }
    pairs.data = 0;
    pairs.capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141fb1e40
