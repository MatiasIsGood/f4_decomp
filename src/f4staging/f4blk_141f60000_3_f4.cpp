// src/f4staging/f4blk_141f60000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141f63540
namespace f4m_141f63540 {
// src: checked FO4 array-release reference. Derived/base identity follows target RTTI vtables; member layouts and packed reference ownership reconstructed from target.
struct Allocator{virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void Free(void*,unsigned);};extern Allocator DAT_14382a4d0;
struct Ref{virtual void slot0();virtual void slot1();virtual void slot2();virtual void DeleteThis();union Count{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;}count;void RemoveReference(){if(count.words.size){long before,after;do{before=count.bits;Count next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);if((unsigned short)after==0)DeleteThis();}}};
struct RefPtr{Ref* value;void Reset(){if(value)value->RemoveReference();value=0;}~RefPtr(){Reset();}};
template<class T>struct Array{T* data;int count;unsigned capacity;void Clear(Allocator& allocator){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)allocator.Free(data,(cap&0x3fffffffu)*sizeof(T));data=0;capacity=0x80000000u;}~Array(){Clear(DAT_14382a4d0);}};
struct Entry{void* first;void* second;};struct Member{void* value;void FUN_1414b01c0();~Member(){FUN_1414b01c0();}};
struct hkBaseObject{virtual ~hkBaseObject(){} };
struct hkSkinnedRefMeshShape:hkBaseObject{unsigned short memorySizeAndFlags,referenceCount;unsigned fieldc;RefPtr shape;Array<unsigned short> indices;Array<Entry> sections;Member member;virtual ~hkSkinnedRefMeshShape();};
hkSkinnedRefMeshShape::~hkSkinnedRefMeshShape(){shape.Reset();indices.Clear(DAT_14382a4d0);}
}   // namespace f4m_141f63540

// @f4 0x141f63c80
namespace f4m_141f63c80 {
// src: PC_PDB_2019 0x141f63c80 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };
class hkbGeneratorOutput;

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag);
    virtual ~hkbNode();
    uint8_t pad08[0x48];
};

class hkbGeneratorPartitionInfo
{
public:
    hkbGeneratorPartitionInfo();
    ~hkbGeneratorPartitionInfo();

    uint8_t data[0x40];
};

class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag c0) : hkbNode(c0), m50() {}

    hkbGeneratorPartitionInfo m50;   // 50
};

struct hkArray_hkbBlenderGenerator_hkContainerHeapAlloc_a858
{
    hkArray_hkbBlenderGenerator_hkContainerHeapAlloc_a858() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_short_hkContainerHeapAllocator
{
    hkArray_short_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkEnum_enum_BSCyclicBlendTransitionGenerator_Cur_7faa
{
    hkEnum_enum_BSCyclicBlendTransitionGenerator_Cur_7faa() : unk00((uint8_t)0xff) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0xf];
};

class BSCyclicBlendTransitionGenerator : public hkbGenerator
{
public:
    BSCyclicBlendTransitionGenerator(hkFinishLoadedObjectFlag);

    hkbGenerator* m_pBlenderGenerator;   // 90
    uint8_t m_EventToFreezeBlendValue[0x10];   // 98 hkbEventProperty
    uint8_t m_EventToCrossBlend[0x10];   // A8 hkbEventProperty
    uint8_t m_TransitionOutEvent[0x10];   // B8 hkbEventProperty
    uint8_t m_TransitionInEvent[0x10];   // C8 hkbEventProperty
    float m_fBlendParameter;   // D8
    float m_fTransitionDuration;   // DC
    uint8_t m_eBlendCurve[0x8];   // E0 hkEnum<enum hkbBlendCurveUtils::BlendCurve,signed char>
    hkArray_hkbBlenderGenerator_hkContainerHeapAlloc_a858 m_pTransitionBlenderGeneratorsA;   // E8 hkArray<hkbBlenderGenerator *,hkContainerHeapAllocator>
    hkArray_short_hkContainerHeapAllocator m_sortedChildren;   // F8 hkArray<short,hkContainerHeapAllocator>
    hkbGeneratorOutput* m_pTempOutput;   // 108
    hkEnum_enum_BSCyclicBlendTransitionGenerator_Cur_7faa m_currentMode;   // 110 hkEnum<enum BSCyclicBlendTransitionGenerator::CurrentBlendMode,signed char>
};

BSCyclicBlendTransitionGenerator::BSCyclicBlendTransitionGenerator(hkFinishLoadedObjectFlag aFlag)
    : hkbGenerator(aFlag), m_pTransitionBlenderGeneratorsA(), m_sortedChildren(), m_pTempOutput(0), m_currentMode()
{
    if (aFlag.unk00) {
        *(uint8_t*)((uint8_t*)this + 0x43) = (uint8_t)0x10;
    }
}
}   // namespace f4m_141f63c80
