// src/f4staging/f4blk_1416a0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1416ae0d0
namespace f4m_1416ae0d0 {
extern "C" void FUN_1416adec0(void* self, void* out);

struct Vec3_1416ae0d0 {
    float x;
    float y;
    float z;
};

extern "C" void FUN_1416ae0d0(void* self, Vec3_1416ae0d0* out)
{
    uint8_t buffer[0x20];
    FUN_1416adec0(self, buffer);
    float x = *reinterpret_cast<float*>(buffer + 0x10);
    float y = *reinterpret_cast<float*>(buffer + 0x14);
    float z = *reinterpret_cast<float*>(buffer + 0x18);
    out->x = x;
    out->y = y;
    out->z = z;
}
}   // namespace f4m_1416ae0d0

// @f4 0x1416ae350
namespace f4m_1416ae350 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void* DAT_142c4a948[];

struct EffectData_1416ae350 {
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    uint8_t unk1c;
    uint8_t unk1d;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    void* unk30;
};

struct ArrayOwner_1416ae350 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

struct Functor_1416ae350 {
    void** vtbl;
    BSTArrayHeapAllocator* allocator;
};

void FUN_1416ae830(ArrayOwner_1416ae350* owner, uint32_t index, uint32_t flag, uint32_t id, const EffectData_1416ae350& data);
void FUN_141b0f450(void* allocator, void* state);

uint32_t FUN_1416ae350(ArrayOwner_1416ae350* owner, uint32_t id, const EffectData_1416ae350* source)
{
    Functor_1416ae350 functor;
    functor.vtbl = DAT_142c4a948;
    functor.allocator = &owner->allocator;

    uint32_t index = owner->elements.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        owner->allocator.capacity,
        0x40);

    if (index != -1) {
        EffectData_1416ae350 data;
        data.unk00 = source->unk00;
        data.unk04 = source->unk04;
        data.unk08 = source->unk08;
        data.unk0c = source->unk0c;
        data.unk10 = source->unk10;
        data.unk14 = source->unk14;
        data.unk18 = source->unk18;
        data.unk1c = source->unk1c;
        data.unk1d = source->unk1d;
        data.unk20 = source->unk20;
        data.unk24 = source->unk24;
        data.unk28 = source->unk28;
        data.unk2c = source->unk2c;
        data.unk30 = source->unk30;
        FUN_1416ae830(owner, index, 1, id, data);
    }

    void* block = source->unk30;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(block, false);
    return index;
}
}   // namespace f4m_1416ae350

// @f4 0x1416ae4a0
namespace f4m_1416ae4a0 {
struct Object2;
struct StackObj40;
struct StackObj30;

class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t GetItemIndex(void* const& item, uint32_t startIndex) const;
};

struct Object2
{
    float m0;
    float m4;
    float m8;
    unsigned char mc;
    unsigned char md;
    uint8_t pade[0x2];
    float m10;
    float m14;
    float m18;
    float m1c;
    void* m20;
};

struct StackObj40
{
    float m0;
    float m4;
    float m8;
    unsigned char mc;
    unsigned char md;
    uint8_t pade[0x2];
    float m10;
    float m14;
    float m18;
    float m1c;
    void* m20;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c4a948[];
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1416aeae0(void*, int, int, int, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

uint32_t FUN_1416ae4a0(BSTPointerArray* apArg1, uint32_t apArg2, Object2* apArg3)
{
    StackObj30 tmp;
    StackObj40 tmp2;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(apArg1);
    tmp.m0 = DAT_142c4a948;
    tmp.m8 = apArg1;
    uint32_t result = apArg1->AddUninitialized(allocator, apArg1->capacity, 0x30);
    if (result != -1)
    {
        unsigned char c = apArg3->mc;
        float v0 = apArg3->m0;
        float v4 = apArg3->m4;
        unsigned char d = apArg3->md;
        (&tmp2.m0)[0] = v0;
        float v8 = apArg3->m8;
        (&tmp2.m4)[0] = v4;
        tmp2.mc = c;
        tmp2.md = d;
        (&tmp2.m8)[0] = v8;
        float v14 = apArg3->m14;
        (&tmp2.m14)[0] = v14;
        float v10 = apArg3->m10;
        (&tmp2.m10)[0] = v10;
        void* p20 = apArg3->m20;
        tmp2.m20 = p20;
        float v18 = apArg3->m18;
        float v1c = apArg3->m1c;
        void* arg = &tmp2;
        (&tmp2.m18)[0] = v18;
        (&tmp2.m1c)[0] = v1c;
        FUN_1416aeae0(apArg1, result, 1, apArg2, arg);
    }
    void* value = apArg3->m20;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, value, 0);
    return result;
}
}   // namespace f4m_1416ae4a0

// @f4 0x1416ae5c0
namespace f4m_1416ae5c0 {
// src: PC_PDB_2019 0x1416ae5c0

// Rotation quaternion (16 bytes, implicit copy).  src: PC_PDB_2019 (NiQuaternion: w, x, y, z)
class NiQuaternion {
public:
    float w, x, y, z;
};

// Translation with the engine's user-written member-wise copy constructor (12 bytes).
// Stand-in for NiPoint3, whose kit header does not declare its copy constructor yet.  src: PC_PDB_2019 (NiPoint3)
class BonePoint3 {
public:
    BonePoint3() {}
    BonePoint3(const BonePoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
    float x, y, z;
};

// One bone's rotation and position (28 bytes).  src: PC_PDB_2019 (AnimationBoneTransform)
struct AnimationBoneTransform {
    NiQuaternion kRotate;
    BonePoint3 kTranslate;
};

// The stance's tracked node transforms (84 bytes).  src: PC_PDB_2019 (AnimationStanceNodeLocationData<T>)
template <class T>
class AnimationStanceNodeLocationData {
public:
    T NodeLocationArray[3];
};

// A pair of values.  src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& arFirst, const T2& arSecond) : first(arFirst), second(arSecond) {}
    T1 first;
    T2 second;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1);

private:
    template <class P0, class P1>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0, P1 aP1) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0, aP1);
        }
    }
};

// Appends a (bone index, stance locations) pair built in place; returns its index, or -1.  src: PC_PDB_2019 0x1416ae5c0
template <>
template <>
unsigned int BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform> >, BSTArrayHeapAllocator>::Add<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform> >(unsigned int aP0, AnimationStanceNodeLocationData<AnimationBoneTransform> aP1)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform> >));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform> >(uiIndex, 1, aP0, aP1);
    }
    return uiIndex;
}
}   // namespace f4m_1416ae5c0

// @f4 0x1416ae730
namespace f4m_1416ae730 {
// src: PC_PDB_2019 0x1416ae730

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& aSrc) : x(aSrc.x), y(aSrc.y), z(aSrc.z) {}

    float x;
    float y;
    float z;
};

template <class T>
class AnimationStanceNodeLocationData
{
public:
    NiPoint3 NodeLocationArray[3];
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(T1 aFirst, T2 aSecond) : first(aFirst), second(aSecond) {}

    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class P0, class P1>
    __forceinline void ConstructItem(unsigned int uiIndex, P0 aP0, P1 aP1)
    {
        T* pEntry = static_cast<T*>(data) + uiIndex;
        if (pEntry)
            new (pEntry) T(aP0, aP1);
    }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        unsigned int uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            ConstructItem(uiIndex, aP0, aP1);
        return uiIndex;
    }
};

typedef BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator> AnimationStanceNodeLocationArray;

template unsigned int AnimationStanceNodeLocationArray::Add<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >(
    unsigned int aP0, AnimationStanceNodeLocationData<NiPoint3> aP1);
}   // namespace f4m_1416ae730

// @f4 0x1416ae830
namespace f4m_1416ae830 {
// src: PC_PDB_2019 0x1416ae830

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* aBuffer, unsigned int* aInitFence);
public:
    void Deallocate(void* aMemory, bool aAligned);

    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

struct NiQuaternion {
    NiQuaternion(const NiQuaternion& aOther)
        : m_fW(aOther.m_fW), m_fX(aOther.m_fX), m_fY(aOther.m_fY), m_fZ(aOther.m_fZ) {}

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

struct NiPoint3 {
    NiPoint3(const NiPoint3& aOther)
        : x(aOther.x), y(aOther.y), z(aOther.z) {}

    float x;
    float y;
    float z;
};

struct AnimationBoneTransform {
    NiQuaternion Rotation;
    NiPoint3 Translation;
};

template <class T>
struct BSTPointDefaultOps {
};

template <class T, class Ops = BSTPointDefaultOps<T> >
struct BSTPoint2 {
    BSTPoint2(const BSTPoint2& aOther) : x(aOther.x), y(aOther.y) {}

    T x;
    T y;
};

template <class T>
class AnimationStanceFireLocationData {
public:
    ~AnimationStanceFireLocationData() {
        T* grid = pFireLocationGridArray;
        MemoryManager::GetSingleton().Deallocate(grid, false);
    }

    T FireLocation;
    BSTPoint2<char, BSTPointDefaultOps<char> > GridExtents;
    BSTPoint2<float, BSTPointDefaultOps<float> > GridStart;
    BSTPoint2<float, BSTPointDefaultOps<float> > GridSize;
    T* pFireLocationGridArray;
};

template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}

    T1 first;
    T2 second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class P0, class P1>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0, P1 aP1);
};

template <class T, class Allocator>
template <class P0, class P1>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0, P1 aP1) {
    T* items = static_cast<T*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++items) {
        new (items) T(aP0, aP1);
    }
}

template void BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform> >, BSTArrayHeapAllocator>::ConstructItems<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform> >(
    unsigned int aiStartIndex,
    unsigned int aiCount,
    unsigned int aP0,
    AnimationStanceFireLocationData<AnimationBoneTransform> aP1);
}   // namespace f4m_1416ae830

// @f4 0x1416aeae0
namespace f4m_1416aeae0 {
extern char DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(void*, unsigned*);
extern void FUN_141b0f2e0(void*, void*, bool);

struct StanceGridPoint {
    float x, y, z;
};

struct StancePair {
    float x, y;
    StancePair(const StancePair& p) : x(p.x), y(p.y) {}
};
struct StanceGridSize {
    signed char x, y;
    StanceGridSize(const StanceGridSize& s) : x(s.x), y(s.y) {}
};
struct StanceGrid {
    StanceGridPoint position;
    StanceGridSize size;
    StancePair first, second;
    StanceGridPoint* samples;
    ~StanceGrid() {
        void* allocation = samples;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
    }
};

struct IndexedStanceGrid {
    unsigned key;
    StanceGrid value;
    IndexedStanceGrid(unsigned key, const StanceGrid& entry) : key(key), value(entry) {}
};

// src: animation stance grid initialization and stream reader
void ConstructStanceGrids(BSTArrayHeapAllocator* storage, unsigned first, unsigned count,
                   unsigned key, StanceGrid entry) {
    IndexedStanceGrid* next = static_cast<IndexedStanceGrid*>(storage->data) + first;
    for (unsigned i = 0; i < count; ++i, ++next)
        new (next) IndexedStanceGrid(key, entry);
}
}   // namespace f4m_1416aeae0

// @f4 0x1416aed00
namespace f4m_1416aed00 {
struct StanceRotation {
    float w, x, y, z;
};

struct StancePosition {
    float x, y, z;

    StancePosition(const StancePosition& p) : x(p.x), y(p.y), z(p.z) {}
};

struct StanceTransform {
    StanceRotation rotation;
    StancePosition position;
};

struct AnimationBoneTransform {
    StanceTransform transforms[3];
};

struct IndexedBoneTransform {
    unsigned key;
    AnimationBoneTransform transform;

    IndexedBoneTransform(unsigned key, const AnimationBoneTransform& value)
        : key(key), transform(value) {}
};

// src: reasoned from the animation stance array append
void ConstructStanceBoneTransforms(BSTArrayHeapAllocator* storage, unsigned first, unsigned count,
                                  unsigned key, AnimationBoneTransform value)
{
    IndexedBoneTransform* next = static_cast<IndexedBoneTransform*>(storage->data) + first;
    for (unsigned i = 0; i < count; ++i, ++next)
        new (next) IndexedBoneTransform(key, value);
}
}   // namespace f4m_1416aed00
