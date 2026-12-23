// src/f4staging/f4blk_1416b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stddef.h>

// @f4 0x1416b0000
namespace f4m_1416b0000 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct Object_1416b0000 {
    char unk00[0x38];
    void* memory;  // 38
};

// src: reasoned (MemoryManager::Deallocate on the heap singleton, constructed on first use); frees the +0x38 buffer. Name unknown.
void FUN_1416b0000(const Object_1416b0000* object)
{
    void* memory = object->memory;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(memory, false);
}
}   // namespace f4m_1416b0000

// @f4 0x1416b0170
namespace f4m_1416b0170 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1416afd40(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1416b0170(void* apArg1, int apArg2)
{
    FUN_1416afd40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1416b0170

// @f4 0x1416b01d0
namespace f4m_1416b01d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1416afdc0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1416b01d0(void* apArg1, int apArg2)
{
    FUN_1416afdc0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1416b01d0

// @f4 0x1416b0230
namespace f4m_1416b0230 {
extern const unsigned char DAT_142dc0b80[];
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f450(void* cbuffer, void* initFence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
extern void FUN_141b0f2e0(void* cbuffer, void* memory, bool aligned);

// AutoRegisterCreator<AnimationStanceData<AnimationBoneTransform>,BSTCreateFactoryManager<BSFixedString,IAnimationStanceData,4> >::`scalar deleting destructor'  // src: PDB 1.10.155
void* FUN_1416b0230(void* thisPtr, int flags)
{
    *(void**)thisPtr = (void*)DAT_142dc0b80;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace f4m_1416b0230

// @f4 0x1416b0280
namespace f4m_1416b0280 {
class IAnimationStanceData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<AnimationStanceData<NiPoint3>, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IAnimationStanceData>* AutoRegisterCreator_AnimationStanceData_NiPoint3_ScalarDeletingDestructor(IBSTCreator<IAnimationStanceData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAnimationStanceData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1416b0280

// @f4 0x1416b02d0
namespace f4m_1416b02d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class IAnimationStanceData;

// src: RTTI (IBSTCreator<IAnimationStanceData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1416b02d0(unsigned int flags);
};

template <>
void* IBSTCreator<IAnimationStanceData>::FUN_1416b02d0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1416b02d0

// @f4 0x1416b0320
namespace f4m_1416b0320 {
class IAnimationStanceData;

// The engine's heap.  src: modding community (MemoryManager)
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}

    static void operator delete(void* block) { FUN_141b0f2e0(&MemoryManager::GetSingleton(), block, false); }

    void* FUN_1416b0320(uint32_t flags);
};

// The deleting destructor (vtable slot 0) of the AutoRegisterFactory that creates AnimationStanceData<NiPoint3>,
// written out by hand: the derived destructor is empty, so only the base class part remains.
template <>
void* IBSTCreator<IAnimationStanceData>::FUN_1416b0320(uint32_t flags)
{
    this->IBSTCreator<IAnimationStanceData>::~IBSTCreator();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1416b0320

// @f4 0x1416b0370
namespace f4m_1416b0370 {
class IAnimationStanceData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<AnimationStanceData<AnimationBoneTransform>, IAnimationStanceData>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IAnimationStanceData>* BSTDerivedCreator_AnimationStanceData_AnimationBoneTransform_ScalarDeletingDestructor(IBSTCreator<IAnimationStanceData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAnimationStanceData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1416b0370

// @f4 0x1416b03c0
namespace f4m_1416b03c0 {
class IAnimationStanceData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<AnimationStanceData<NiPoint3>, IAnimationStanceData>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IAnimationStanceData>* BSTDerivedCreator_AnimationStanceData_NiPoint3_ScalarDeletingDestructor(IBSTCreator<IAnimationStanceData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAnimationStanceData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1416b03c0

// @f4 0x1416b0410
namespace f4m_1416b0410 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* block, bool aligned);

struct ReleasedObject_1416b0410
{
    void* unk00;                     
    void* unk08;                     
    void* unk10;                     
    void* unk18;                     
    void* unk20;                     
    void* unk28;                     
    void* unk30;                     
    void* secondaryBlock;            
};

ReleasedObject_1416b0410* FUN_1416b0410(ReleasedObject_1416b0410* object, int flags)
{
    void* secondaryBlock = object->secondaryBlock;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, secondaryBlock, false);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }

    return object;
}
}   // namespace f4m_1416b0410

// @f4 0x1416b04a0
namespace f4m_1416b04a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1416b04a0(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1416b04a0

// @f4 0x1416b04f0
namespace f4m_1416b04f0 {
class IAnimationStanceData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (IBSTCreator<IAnimationStanceData> vtable slot 0, the scalar deleting destructor)
IBSTCreator<IAnimationStanceData>* IBSTCreator_IAnimationStanceData_ScalarDeletingDestructor(IBSTCreator<IAnimationStanceData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAnimationStanceData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1416b04f0

// @f4 0x1416b0540
namespace f4m_1416b0540 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IAnimationStanceData, vtable slot 0 is its scalar deleting destructor)
class IAnimationStanceData
{
public:
	virtual ~IAnimationStanceData() {}

	void* FUN_1416b0540(unsigned int flags);
};

void* IAnimationStanceData::FUN_1416b0540(unsigned int flags)
{
	this->IAnimationStanceData::~IAnimationStanceData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1416b0540

// @f4 0x1416b0590
namespace f4m_1416b0590 {
struct AnimationBoneTransform;
struct AnimationBoneTransformData;

template <class T>
class BSTPointDefaultOps
{
};

template <class T>
class BSTPoint2Base
{
public:
    T x;
    T y;
};

template <class T, class Ops>
class BSTPoint2 : public BSTPoint2Base<T>, public Ops
{
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

template <class T>
class AnimationStanceFireLocationData
{
public:
    AnimationStanceFireLocationData() : pGrid(0) {}
    AnimationStanceFireLocationData(const AnimationStanceFireLocationData&);
    void Init(
        const AnimationBoneTransformData&,
        const BSTPoint2<char, BSTPointDefaultOps<char> >&,
        const BSTPoint2<float, BSTPointDefaultOps<float> >&,
        const BSTPoint2<float, BSTPointDefaultOps<float> >&);

    uint64_t transform00;
    uint64_t transform08;
    uint64_t transform10;
    uint64_t transform18;
    uint64_t transform20;
    uint64_t transform28;
    void* pGrid;
};

template <class T>
class AnimationStanceNodeLocationData;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* Data() const { return static_cast<T*>(this->data); }
    template <class K, class V>
    unsigned int Add(K k, V v);

    template <class K>
    unsigned int Find(const K& arKey) const
    {
        unsigned int uiIdx = 0xFFFFFFFFu;
        for (unsigned int i = 0; i < size; ++i)
        {
            if (uiIdx != 0xFFFFFFFFu)
            {
                break;
            }
            if (arKey == Data()[i].first)
            {
                uiIdx = i;
            }
        }
        return uiIdx;
    }
};

class IAnimationStanceData
{
public:
    virtual ~IAnimationStanceData();
    uint64_t refCount;
};

template <class T>
class AnimationStanceData : public IAnimationStanceData
{
public:
    virtual unsigned int AddFireLocationData(
        unsigned int auiFireLocationKey,
        const AnimationBoneTransformData& arFireLocationTransformData,
        const BSTPoint2<char, BSTPointDefaultOps<char> >& arGridExtents,
        const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridStart,
        const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridSize);

    BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<T> >, BSTArrayHeapAllocator> NodeLocationDataArray;
    BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<T> >, BSTArrayHeapAllocator> FireLocationDataArray;
};

// src: PC_PDB_2019 0x1416b0590
template <>
unsigned int AnimationStanceData<AnimationBoneTransform>::AddFireLocationData(
    unsigned int auiFireLocationKey,
    const AnimationBoneTransformData& arFireLocationTransformData,
    const BSTPoint2<char, BSTPointDefaultOps<char> >& arGridExtents,
    const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridStart,
    const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridSize)
{
    unsigned int uiIndex = 0xFFFFFFFFu;
    if (FireLocationDataArray.Find(auiFireLocationKey) == 0xFFFFFFFFu)
    {
        uiIndex = FireLocationDataArray.Add(auiFireLocationKey, AnimationStanceFireLocationData<AnimationBoneTransform>());
        FireLocationDataArray.Data()[uiIndex].second.Init(arFireLocationTransformData, arGridExtents, arGridStart, arGridSize);
    }
    return uiIndex;
}
}   // namespace f4m_1416b0590

// @f4 0x1416b0650
namespace f4m_1416b0650 {
struct Item
{
    uint8_t unknown000[0x1c];
};

struct Entry
{
    uint8_t unknown000[0x25];
    int8_t unknown025;
    uint8_t unknown026[0x12];
    Item* unknown038;
};

struct Object
{
    uint8_t unknown000[0x28];
    Entry* entries;
};

void FUN_1416adec0(void* target, Item* item);

void FUN_1416b0650(Object* object, uint32_t index, const int8_t* coord, void* target)
{
    FUN_1416adec0(target, &object->entries[index].unknown038[(uint32_t)(coord[0] * object->entries[index].unknown025 + coord[1])]);
}
}   // namespace f4m_1416b0650

// @f4 0x1416b0680
namespace f4m_1416b0680 {
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class T>
class BSTPoint2Base {
public:
    T x;
    T y;
};

template <class T>
class BSTPointDefaultOps {
};

template <class T, class Ops>
class BSTPoint2 : public BSTPoint2Base<T> {
};

struct AnimationBoneTransformData;

template <class T>
class AnimationStanceFireLocationData {
public:
    AnimationStanceFireLocationData() : uiUnknown20(0) {}
    // The class is not trivial (the array destructor calls an element destructor); its copy is member-wise.
    AnimationStanceFireLocationData(const AnimationStanceFireLocationData& arOther)
        : uiUnknown00(arOther.uiUnknown00), uiUnknown08(arOther.uiUnknown08), uiUnknown10(arOther.uiUnknown10),
          uiUnknown18(arOther.uiUnknown18), uiUnknown20(arOther.uiUnknown20) {}
    void Init(const AnimationBoneTransformData& arFireLocationTransformData, const BSTPoint2<char, BSTPointDefaultOps<char> >& arGridExtents, const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridStart, const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridSize);

    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20;
};

class NiPoint3;

template <class T> class AnimationStanceNodeLocationData;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class Key, class Value>
    uint32_t Add(Key aKey, Value aValue);
    T& operator[](uint32_t auiIndex) { return ((T*)data)[auiIndex]; }
};

class IAnimationStanceData {
public:
    virtual ~IAnimationStanceData();
    uint64_t uiUnknown08; // meaning unknown
};

template <class T>
class AnimationStanceData : public IAnimationStanceData {
public:
    virtual void AddNodeLocationData(uint32_t auiNodeLocationKey, const AnimationBoneTransformData* const apTransformData);
    virtual void AddFireLocationData(uint32_t auiFireLocationKey, const BSTPoint2<char, BSTPointDefaultOps<char> >& arGridExtents, const AnimationBoneTransformData& arFireLocationTransformData);
    virtual uint32_t AddFireLocationData(uint32_t auiFireLocationKey, const AnimationBoneTransformData& arFireLocationTransformData, const BSTPoint2<char, BSTPointDefaultOps<char> >& arGridExtents, const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridStart, const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridSize);

    BSTArray<BSTTuple<uint32_t, AnimationStanceNodeLocationData<T> >, BSTArrayHeapAllocator> NodeLocationDataArray;
    BSTArray<BSTTuple<uint32_t, AnimationStanceFireLocationData<T> >, BSTArrayHeapAllocator> FireLocationDataArray;
};

// src: PC_PDB_2019 0x1416b0680
template <>
uint32_t AnimationStanceData<NiPoint3>::AddFireLocationData(uint32_t auiFireLocationKey, const AnimationBoneTransformData& arFireLocationTransformData, const BSTPoint2<char, BSTPointDefaultOps<char> >& arGridExtents, const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridStart, const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridSize)
{
    BSTArray<BSTTuple<uint32_t, AnimationStanceFireLocationData<NiPoint3> >, BSTArrayHeapAllocator>& arr = FireLocationDataArray;
    uint32_t idx = 0xFFFFFFFF;
    for (uint32_t i = 0; i < arr.size && idx == 0xFFFFFFFF; ++i) {
        if (auiFireLocationKey == arr[i].first)
            idx = i;
    }
    if (idx != 0xFFFFFFFF)
        return 0xFFFFFFFF;

    uint32_t uiIndex = FireLocationDataArray.Add(auiFireLocationKey, AnimationStanceFireLocationData<NiPoint3>());
    FireLocationDataArray[uiIndex].second.Init(arFireLocationTransformData, arGridExtents, arGridStart, arGridSize);
    return uiIndex;
}
}   // namespace f4m_1416b0680

// @f4 0x1416b0740
namespace f4m_1416b0740 {
void FUN_1416adec0(__int64, __int64, __int64, int);

float FUN_1416b0740(__int64 a0, uint32_t a1, __int64 a2, __int64 a3)
{
    struct { __int64 q[4]; } lframe;
    uint32_t v1003;
    __int64 v1004;
    uint32_t v1006;
    __int64 v1007;
    uint32_t v1008;
    __int64 v1009;
    __int64 v1010;
    uint32_t v1011;
    uint32_t v1012;
    uint32_t v1013;
    __int64 v1014;
    float v1029;
    float v1030;
    float v1031;
    v1003 = (uint32_t)(a1);
    v1006 = (uint32_t)(*(signed char*)((char*)((__int64)(a2))));
    v1007 = (__int64)v1003 * 6;
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 0x28));
    v1008 = (uint32_t)(*(signed char*)((char*)(v1004) + (v1007)*8 + 0x15));
    v1011 = (uint32_t)(v1008 * v1006);
    v1012 = (uint32_t)(*(signed char*)((char*)((__int64)(a2)) + 1));
    v1013 = (uint32_t)(v1011 + v1012);
    v1014 = (__int64)v1013 + ((__int64)v1013 << 1);
    v1009 = (__int64)(*(__int64*)((char*)(v1004) + (v1007)*8 + 0x28));
    v1010 = (__int64)(__int64)&lframe;
    FUN_1416adec0((__int64)(a3), (__int64)(v1010), (__int64)(a2), (int)(a3));
    v1029 = (float)(*(float*)((char*)((__int64)&lframe) + 16));
    v1030 = (float)(*(float*)((char*)((__int64)&lframe) + 20));
    *(float*)((char*)(v1009) + (v1014)*4) = (float)(v1029);
    v1031 = (float)(*(float*)((char*)((__int64)&lframe) + 24));
    *(float*)((char*)(v1009) + (v1014)*4 + 4) = (float)(v1030);
    *(float*)((char*)(v1009) + (v1014)*4 + 8) = (float)(v1031);
    return v1031;
}
}   // namespace f4m_1416b0740

// @f4 0x1416b07e0
namespace f4m_1416b07e0 {
void FUN_1416adec0(__int64, __int64, __int64, int);

float FUN_1416b07e0(__int64 a0, __int64 a1, __int64 a2)
{
    struct { __int64 q[4]; } lframe;
    unsigned int v1003;
    unsigned int v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned int v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    __int64 v1011;
    float v1025;
    float v1026;
    float v1027;
    v1004 = (unsigned int)(*(signed char*)((char*)((__int64)(a1))));
    v1003 = (unsigned int)(*(signed char*)((char*)((__int64)(a0)) + 13));
    v1006 = (unsigned int)(v1003 * v1004);
    v1007 = (unsigned int)(*(signed char*)((char*)((__int64)(a1)) + 1));
    v1010 = (unsigned int)(v1006 + v1007);
    v1011 = (__int64)v1010 + ((__int64)v1010 << 1);
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 32));
    v1008 = (__int64)(__int64)&lframe;
    v1009 = (__int64)(__int64)(a2);
    FUN_1416adec0((__int64)(v1009), (__int64)(v1008), (__int64)((__int64)(a2)), (int)((int)(v1010)));
    v1025 = (float)(*(float*)((char*)((__int64)&lframe) + 16));
    v1026 = (float)(*(float*)((char*)((__int64)&lframe) + 20));
    *(float*)((char*)(v1005) + (v1011)*4) = (float)(v1025);
    v1027 = (float)(*(float*)((char*)((__int64)&lframe) + 24));
    *(float*)((char*)(v1005) + (v1011)*4 + 8) = (float)(v1027);
    *(float*)((char*)(v1005) + (v1011)*4 + 4) = (float)(v1026);
    return v1027;
}
}   // namespace f4m_1416b07e0

// @f4 0x1416b0840
namespace f4m_1416b0840 {
struct AnimationBoneTransform;
struct AnimationBoneTransformData;

template <class T>
class AnimationStanceNodeLocationData {
public:
    uint8_t state[84];
};

template <class Key, class Value>
struct BSTTuple {
    Key key;
    Value value;
};

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator {
public:
    uint32_t Add(uint32_t key, const T& value);
};

uint32_t FUN_1416ae5c0(void* array, uint32_t key, void* location);
void FUN_1416b1940(void* location, const AnimationBoneTransformData* data);

template <class T>
class AnimationStanceData {
public:
    // src: PC_PDB_2019 0x1416b0840
    virtual void AddNodeLocationData(uint32_t key, const AnimationBoneTransformData* const data);
private:
    uint64_t unused;
    BSTArray<BSTTuple<uint32_t, AnimationStanceNodeLocationData<T> >, BSTArrayHeapAllocator> NodeLocationDataArray;
};

template <class T>
void AnimationStanceData<T>::AddNodeLocationData(uint32_t auiStanceKey, const AnimationBoneTransformData* const aTransformDataArray)
{
    uint32_t index;
    {
        AnimationStanceNodeLocationData<T> location;
        index = FUN_1416ae5c0(&NodeLocationDataArray, auiStanceKey, &location);
    }
    unsigned char* base = reinterpret_cast<unsigned char*>(NodeLocationDataArray.data) + 4;
    FUN_1416b1940(base + (size_t)index * 0x58, aTransformDataArray);
}

template class AnimationStanceData<AnimationBoneTransform>;
}   // namespace f4m_1416b0840

// @f4 0x1416b0890
namespace f4m_1416b0890 {
extern uint32_t FUN_1416ae730(uint64_t, uint64_t, uint64_t);
extern void FUN_1416b1b90(uint64_t, uint64_t);

void FUN_1416b0890(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  {
    uint8_t buffer38 [48];
    value1 = FUN_1416ae730((uint64_t)((int64_t *)(argument1 + 0x10)), (uint64_t)(argument2), (uint64_t)(buffer38));
  }
  FUN_1416b1b90((uint64_t)(*(int64_t *)(argument1 + 0x10) + 4 + (uint64_t)value1 * 0x28), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_1416b0890

// @f4 0x1416b08e0
namespace f4m_1416b08e0 {
struct BSTTupleUintAnimationStanceFireLocationDataAnimationBoneTransform;  // BSTTuple<uint,AnimationStanceFireLocationData<AnimationBoneTransform>>

// BSTArray<BSTTuple<uint,AnimationStanceFireLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>
struct BSTTupleUintAnimationStanceFireLocationDataAnimationBoneTransformArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintAnimationStanceFireLocationDataAnimationBoneTransformArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(BSTTuple<uint,AnimationStanceFireLocationData<AnimationBoneTransform>>) */);
}
}   // namespace f4m_1416b08e0

// @f4 0x1416b0920
namespace f4m_1416b0920 {
struct BSTTupleUintAnimationStanceFireLocationDataNiPoint3;  // BSTTuple<uint,AnimationStanceFireLocationData<NiPoint3>>

// BSTArray<BSTTuple<uint,AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>
struct BSTTupleUintAnimationStanceFireLocationDataNiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintAnimationStanceFireLocationDataNiPoint3Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(BSTTuple<uint,AnimationStanceFireLocationData<NiPoint3>>) */);
}
}   // namespace f4m_1416b0920

// @f4 0x1416b0960
namespace f4m_1416b0960 {
struct BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransform;  // BSTTuple<uint,AnimationStanceNodeLocationData<AnimationBoneTransform>>

// BSTArray<BSTTuple<uint,AnimationStanceNodeLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>
struct BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransformArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransformArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 88  /* sizeof(BSTTuple<uint,AnimationStanceNodeLocationData<AnimationBoneTransform>>) */);
}
}   // namespace f4m_1416b0960

// @f4 0x1416b09a0
namespace f4m_1416b09a0 {
struct BSTTupleUintAnimationStanceNodeLocationDataNiPoint3;  // BSTTuple<uint,AnimationStanceNodeLocationData<NiPoint3>>

// BSTArray<BSTTuple<uint,AnimationStanceNodeLocationData<NiPoint3>>, BSTArrayHeapAllocator>
struct BSTTupleUintAnimationStanceNodeLocationDataNiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintAnimationStanceNodeLocationDataNiPoint3Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BSTTuple<uint,AnimationStanceNodeLocationData<NiPoint3>>) */);
}
}   // namespace f4m_1416b09a0

// @f4 0x1416b09f0
namespace f4m_1416b09f0 {
struct MemoryManager;
struct AllocationEntry {
    uint64_t key;
    uint64_t metadata[6];
    void* allocation;
};
struct AllocationArray {
    AllocationEntry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

extern "C" {
    extern MemoryManager DAT_1438cc980;
    extern int32_t DAT_1438cce00;
    void FUN_141b0f450(MemoryManager*, int32_t*);
    void FUN_141b0f2e0(MemoryManager*, void*, bool);
    void FUN_141b111f0(AllocationArray*);
}

void FUN_1416b09f0(AllocationArray* array, bool releaseStorage)
{
    AllocationEntry* entry = array->entries;
    if (entry) {
        const uint32_t count = array->count;
        if (count) {
            size_t remaining = count;
            do {
                void* allocation = entry->allocation;
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
                ++entry;
            } while (--remaining);
        }
        if (releaseStorage)
            FUN_141b111f0(array);
        array->count = 0;
    }
}
}   // namespace f4m_1416b09f0

// @f4 0x1416b0aa0
namespace f4m_1416b0aa0 {
struct BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransform;  // BSTTuple<uint,AnimationStanceNodeLocationData<AnimationBoneTransform>>

// BSTArray<BSTTuple<uint,AnimationStanceNodeLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>
struct BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransformArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransformArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1416b0aa0

// @f4 0x1416b0ae0
namespace f4m_1416b0ae0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_1416b0ae0(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_1416b0ae0

// @f4 0x1416b0bc0
namespace f4m_1416b0bc0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

extern const void* DAT_142dc0ae8[];

class NiPoint3;
class IAnimationStanceData;

struct StanceArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Construct()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};

template <class T>
class AnimationStanceData
{
public:
    const void* const* vtable;
    uint32_t refCount;
    StanceArray first;
    StanceArray second;
};

template <class T, class Base>
struct BSTDerivedCreator
{
    virtual void* DeleteThis(uint32_t flags);
    virtual T* Create();
};

// src: RTTI
template <>
AnimationStanceData<NiPoint3>* BSTDerivedCreator<AnimationStanceData<NiPoint3>, IAnimationStanceData>::Create()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(sizeof(AnimationStanceData<NiPoint3>), 0, false);
    if (memory)
    {
        AnimationStanceData<NiPoint3>* data = static_cast<AnimationStanceData<NiPoint3>*>(memory);
        data->refCount = 0;
        data->vtable = DAT_142dc0ae8;
        data->first.Construct();
        data->second.Construct();
        return data;
    }
    return 0;
}
}   // namespace f4m_1416b0bc0

// @f4 0x1416b0c50
#pragma push_macro("IAnimationStanceData_DESTRUCTOR_DECLARED")
namespace f4m_1416b0c50 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IAnimationStanceData_DESTRUCTOR_DECLARED
#define IAnimationStanceData_DESTRUCTOR_DECLARED
class IAnimationStanceData {
public:
    virtual ~IAnimationStanceData();
};
#endif

void FUN_1416b0c50(void*, IAnimationStanceData* product)
{
    delete product;
}
}   // namespace f4m_1416b0c50
#pragma pop_macro("IAnimationStanceData_DESTRUCTOR_DECLARED")

// @f4 0x1416b0c70
#pragma push_macro("IAnimationStanceData_DESTRUCTOR_DECLARED")
namespace f4m_1416b0c70 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IAnimationStanceData_DESTRUCTOR_DECLARED
#define IAnimationStanceData_DESTRUCTOR_DECLARED
class IAnimationStanceData {
public:
    virtual ~IAnimationStanceData();
};
#endif

void FUN_1416b0c70(void*, IAnimationStanceData* product)
{
    delete product;
}
}   // namespace f4m_1416b0c70
#pragma pop_macro("IAnimationStanceData_DESTRUCTOR_DECLARED")

// @f4 0x1416b0c90
namespace f4m_1416b0c90 {
struct AnimationBoneTransform {
    float rotation[4];
    float translation[3];
};

template <class T> struct BSTPoint2 {
    T x, y;
};

class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*) throw();
extern void FUN_141b0f2e0(MemoryManager*, void*, bool) throw();

template <class T> class AnimationStanceFireLocationData {
    T FireLocation;
    BSTPoint2<char> GridExtents;
    BSTPoint2<float> GridStart;
    BSTPoint2<float> GridSize;
    T* pFireLocationGridArray;
public:
    ~AnimationStanceFireLocationData() {
        T* grid = pFireLocationGridArray;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, grid, false);
    }
};

template <class A, class B> struct BSTTuple {
    A first;
    B second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x1416b0c90
void BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>> Element;
    Element* first = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~Element();
}
}   // namespace f4m_1416b0c90

// @f4 0x1416b0d10
namespace f4m_1416b0d10 {
class MemoryManager;
class NiAVObject;
class NiPoint3;
struct AnimationBoneTransform;
extern void FUN_1416ae1d0(const AnimationBoneTransform& arInput, const NiAVObject* apSkeleton,
                         const NiPoint3& arOffset, NiPoint3& arOutput);
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned* apuiInitFence);
extern void* FUN_141b0efd0(MemoryManager* self, unsigned __int64 aSize, unsigned auiAlignment, bool abAlignmentRequired);
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;

class NiPoint3 {
public:
    float x, y, z;
    static void* operator new[](size_t bytes) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, bytes, 0, false);
    }
};
struct AnimationBoneTransform {
    float rotation[4];
    NiPoint3 translation;
};

template<class T> struct BSTPointDefaultOps {};
template<class T, class Ops = BSTPointDefaultOps<T> > struct BSTPoint2 {
    T x, y;
    BSTPoint2& operator=(const BSTPoint2& point) {
        x = point.x;
        y = point.y;
        return *this;
    }
};
template<class T> class AnimationStanceFireLocationData {
public:
    T FireLocation;
    BSTPoint2<char> GridExtents;
    BSTPoint2<float> GridStart, GridSize;
    T* pFireLocationGridArray;

    void GenerateData(const NiAVObject* apSkeleton, const NiPoint3& arFireLocationOffset,
                      AnimationStanceFireLocationData<NiPoint3>& arFireLocationData) const;
};

template<>
// src: PC_PDB_2019 0x1416b0d10
void AnimationStanceFireLocationData<AnimationBoneTransform>::GenerateData(
    const NiAVObject* apSkeleton, const NiPoint3& arFireLocationOffset,
    AnimationStanceFireLocationData<NiPoint3>& arFireLocationData) const
{
    FUN_1416ae1d0(FireLocation, apSkeleton, arFireLocationOffset, arFireLocationData.FireLocation);
    arFireLocationData.GridExtents = GridExtents;
    arFireLocationData.GridStart = GridStart;
    arFireLocationData.GridSize = GridSize;
    unsigned count = GridExtents.x * GridExtents.y;
    arFireLocationData.pFireLocationGridArray = count ? new NiPoint3[count] : 0;
    for (unsigned i = 0; i < count; ++i)
        FUN_1416ae1d0(pFireLocationGridArray[i], apSkeleton, arFireLocationOffset,
                      arFireLocationData.pFireLocationGridArray[i]);
}
}   // namespace f4m_1416b0d10

// @f4 0x1416b0e30
namespace f4m_1416b0e30 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void FUN_141b0f450(MemoryManager *, unsigned *);
void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);

struct GridPoint {
  float x, y, z;

  static void *operator new[](size_t bytes) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, bytes, 0, false);
  }
  GridPoint(float x, float y, float z) : x(x), y(y), z(z) {}
  GridPoint() {}
  GridPoint operator*(float scale) const {
    return GridPoint(x * scale, y * scale, z * scale);
  }
  GridPoint operator+(const GridPoint &p) const {
    return GridPoint(x + p.x, y + p.y, z + p.z);
  }
  GridPoint &operator=(const GridPoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct StanceSceneNode {
  char nodeState[0x6c];
  float scale;
};
struct StanceGridSize {
  signed char x, y;
  StanceGridSize &operator=(const StanceGridSize &rhs) {
    x = rhs.x;
    y = rhs.y;
    return *this;
  }
};
struct StanceGridPair {
  float x, y;
  StanceGridPair &operator=(const StanceGridPair &rhs) {
    x = rhs.x;
    y = rhs.y;
    return *this;
  }
};
struct AnimationStanceGrid {
  GridPoint origin;
  StanceGridSize size;
  StanceGridPair first, second;
  GridPoint *points;
};

inline GridPoint transformPoint(const GridPoint &point,
                                const StanceSceneNode *node,
                                const GridPoint &translation) {
  return point * (node ? node->scale : 1.0f) + translation;
}

// Transforms the origin and samples of an animation stance grid.
void FUN_1416b0e30(const AnimationStanceGrid &source,
                   const StanceSceneNode *node, const GridPoint &translation,
                   AnimationStanceGrid &result) {
  result.origin = transformPoint(source.origin, node, translation);
  result.size = source.size;
  result.first = source.first;
  result.second = source.second;
  unsigned count = source.size.x * source.size.y;
  result.points = count ? new GridPoint[count] : 0;
  for (unsigned i = 0; i < count; ++i) {
    const GridPoint &point = source.points[i];
    GridPoint &target = result.points[i];
    target = transformPoint(point, node, translation);
  }
}
}   // namespace f4m_1416b0e30
