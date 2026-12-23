// src/f4staging/f4blk_1419b0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419b1130
namespace f4m_1419b1130 {
// src: PC_PDB_2019 0x1419b1130 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkGeometry;
enum hkbNodeType {};

class hkbProceduralBlenderGenerator
{
public:
    hkbProceduralBlenderGenerator(hkbNodeType);
    virtual ~hkbProceduralBlenderGenerator();
    uint8_t pad08[0x88];
};

struct hkEnum_enum_hkbParametricMotionGenerator_MotionS_827f
{
    hkEnum_enum_hkbParametricMotionGenerator_MotionS_827f() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x7];
};

struct hkArray_hkRefPtr_hkbGenerator_hkContainerHeapAll_101d
{
    hkArray_hkRefPtr_hkbGenerator_hkContainerHeapAll_101d() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkSimdFloat32_hkContainerHeapAllocator
{
    hkArray_hkSimdFloat32_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
    uint8_t pad10[0x8];
};

class hkbParametricMotionGenerator : public hkbProceduralBlenderGenerator
{
public:
    hkbParametricMotionGenerator();

    hkEnum_enum_hkbParametricMotionGenerator_MotionS_827f m_motionSpace;   // 90 hkEnum<enum hkbParametricMotionGenerator::MotionSpaceType,signed char>
    hkArray_hkRefPtr_hkbGenerator_hkContainerHeapAll_101d m_generators;   // 98 hkArray<hkRefPtr<hkbGenerator>,hkContainerHeapAllocator>
    float m_xAxisParameterValue;   // A8
    float m_yAxisParameterValue;   // AC
    uint8_t m_paramsDomain[0x20];   // B0 hkAabb
    hkGeometry* m_animationSpace;   // D0
    hkArray_hkSimdFloat32_hkContainerHeapAllocator m_clipDurations;   // D8 hkArray<hkSimdFloat32,hkContainerHeapAllocator>
};

hkbParametricMotionGenerator::hkbParametricMotionGenerator()
    : hkbProceduralBlenderGenerator((hkbNodeType)0xc), m_motionSpace(), m_generators(), m_xAxisParameterValue(0.0f), m_yAxisParameterValue(0.0f), m_animationSpace(0), m_clipDurations()
{
}
}   // namespace f4m_1419b1130

// @f4 0x1419b12f0
namespace f4m_1419b12f0 {
// src: PC_PDB_2019 0x1419b12f0

extern char DAT_142de4568[];

struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct hkbProceduralBlenderGenerator
{
    void* vtable;
    unsigned char rest[0x3b];
    unsigned char flags;
    unsigned char tail[0x94];
};

struct hkArrayData
{
    void* data;
    int size;
    int capacityAndFlags;
};

extern void FUN_141a66270(void* generator, hkFinishLoadedObjectFlag flag);

struct hkbParametricMotionGenerator
{
    hkbProceduralBlenderGenerator base;
    hkArrayData clipDurations;
    unsigned char tail[0x48];

    hkbParametricMotionGenerator(hkFinishLoadedObjectFlag flag);
};

hkbParametricMotionGenerator::hkbParametricMotionGenerator(hkFinishLoadedObjectFlag flag)
{
    FUN_141a66270(this, flag);
    base.vtable = DAT_142de4568;
    clipDurations.data = nullptr;
    clipDurations.size = 0;
    clipDurations.capacityAndFlags = 0x80000000;
    if (flag.m_finishing != 0)
        base.flags = 0xc;
}
}   // namespace f4m_1419b12f0

// @f4 0x1419b1340
namespace f4m_1419b1340 {
struct Base;
struct Generator;

void FUN_141a662b0(Base* base, void* flag) throw();
void FUN_1419b18a0(Generator* generator, void* flag, void* a) throw();

// src: RTTI hkbParametricMotionGenerator
extern void* DAT_142de4568[];

// src: Havok hkArray note
struct HkArray {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
    HkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}
};

// src: reasoned name
struct Base {
    void** vtable;
    char unknown008[0x90];
    Base(void* flag) { FUN_141a662b0(this, flag); }
};

// src: RTTI hkbParametricMotionGenerator
struct GeneratorHead : Base {
    GeneratorHead(void* flag) : Base(flag) { vtable = DAT_142de4568; }
};

// src: RTTI hkbParametricMotionGenerator
struct Generator : GeneratorHead {
    HkArray motions;
    char unknown0a8[0xd8 - 0xa8];
    HkArray blendTree;

    Generator(void* flag);
};

Generator::Generator(void* flag)
    : GeneratorHead(flag)
{
    FUN_1419b18a0(this, flag, 0);
}
}   // namespace f4m_1419b1340

// @f4 0x1419b13c0
namespace f4m_1419b13c0 {
// src: PC_PDB_2019 0x1419b13c0

class hkStringPtr {
public:
    hkStringPtr& operator=(const char* s);
    const char* m_stringAndFlag;
};

class hkbCharacter;

template <typename T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getSize() const { return m_size; }
    T& operator[](int i) const { return m_data[i]; }
};

class hkaAnimatedReferenceFrame {
public:
    uint8_t m_unk00[0x10];
    uint8_t m_frameType;
};

class hkaAnimation {
public:
    uint8_t m_unk00[0x20];
    hkaAnimatedReferenceFrame* m_extractedMotion;
};

class hkaAnimationBinding {
public:
    uint8_t m_unk00[0x18];
    hkaAnimation* m_animation;
};

class hkaDefaultAnimationControl {
public:
    uint8_t m_unk00[0x38];
    hkaAnimationBinding* m_binding;
};

class hkbClipGenerator {
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorOut) const = 0;

    uint8_t m_unk08[0x3b];
    uint8_t m_type;
    uint8_t m_unk44[0x8c];
    hkaDefaultAnimationControl* m_animationControl;
};

class hkbProceduralBlenderGenerator {
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorOut) const;
};

class hkbParametricMotionGenerator : public hkbProceduralBlenderGenerator {
public:
    uint8_t m_unk08[0x88];
    uint8_t m_motionSpace;
    uint8_t m_unk91[7];
    hkArray<hkbClipGenerator*> m_generators;

    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorOut) const;
};

bool hkbParametricMotionGenerator::isValid(const hkbCharacter* character, hkStringPtr& errorOut) const {
    if (m_motionSpace == 0) {
        errorOut = "Motion space type must be selected";
        return false;
    }
    if (m_generators.getSize() < 3) {
        errorOut = "You must have at least three clip generators.";
        return false;
    }
    for (int i = 0; i < m_generators.getSize(); ++i) {
        hkbClipGenerator* clip = m_generators[i];
        if (!clip) {
            errorOut = "At least one of the child clips is null.";
            return false;
        }
        if (clip->m_type != 4) {
            errorOut = "hkbParametricMotionGenerator must only contain clip generators.";
            return false;
        }
        if (!clip->isValid(character, errorOut)) {
            return false;
        }
        if (clip->m_animationControl && clip->m_animationControl->m_binding && clip->m_animationControl->m_binding->m_animation) {
            hkaAnimatedReferenceFrame* frame = clip->m_animationControl->m_binding->m_animation->m_extractedMotion;
            if (!frame || frame->m_frameType != 2) {
                errorOut = "All clips must contain parameterized extracted motion.";
                return false;
            }
        }
    }
    return hkbProceduralBlenderGenerator::isValid(character, errorOut);
}
}   // namespace f4m_1419b13c0

// @f4 0x1419b1850
namespace f4m_1419b1850 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1419b1340(uint64_t, uint64_t);

void FUN_1419b1850(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xf0));
  if (value1 == 0) {
    return;
  }
  FUN_1419b1340((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_1419b1850

// @f4 0x1419b1c30
namespace f4m_1419b1c30 {
struct Record_1419b1c30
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
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    int value;
};
int FUN_1419b1c30(const Record_1419b1c30* record)
{
    return record->value;
}
}   // namespace f4m_1419b1c30

// @f4 0x1419b1c40
namespace f4m_1419b1c40 {
struct TableHolder_1419b1c40
{
    uint8_t unk00[0x98];
    void** entries;              
};

void* FUN_1419b1c40(TableHolder_1419b1c40* holder, int index)
{
    return holder->entries[index];
}
}   // namespace f4m_1419b1c40

// @f4 0x1419b1c60
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("s_alloc")
namespace f4m_1419b1c60 {
#define g_vectorfConstants DAT_143828450
#define s_alloc DAT_14382a4d0

template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) throw()
    {
        m_initialCapacity = capacity;
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    }
    __forceinline ~hkLocalArray() throw()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

struct hkGeometry : public hkReferencedObject {
    hkArray<hkVector4f> m_vertices;
};

extern int FUN_1416550c0(void* buf, int value, int n) throw();

class hkbParametricMotionGenerator {
public:
    virtual void pad00() {}
    virtual void pad01() {}
    virtual void pad02() {}
    virtual void pad03() {}
    virtual void pad04() {}
    virtual void pad05() {}
    virtual void pad06() {}
    virtual void pad07() {}
    virtual void pad08() {}
    virtual void pad09() {}
    virtual void pad10() {}
    virtual void pad11() {}
    virtual void pad12() {}
    virtual void pad13() {}
    virtual void pad14() {}
    virtual void pad15() {}
    virtual void pad16() {}
    virtual void pad17() {}
    virtual void pad18() {}
    virtual void pad19() {}
    virtual void pad20() {}
    virtual void pad21() {}
    virtual void pad22() {}
    virtual void pad23() {}
    virtual void pad24() {}
    virtual void pad25() {}
    virtual void pad26() {}
    virtual void pad27() {}
    virtual void pad28() {}
    virtual void pad29() {}
    virtual int getNumGenerators() const;
    virtual void computeBlendWeights(hkReal* blendWeightsOut) const;
protected:
    __forceinline int numGenerators() const throw() { return getNumGenerators(); }
    void paramToAnimationSpace(const hkVector4f& inMotionSpaceParam, hkVector4f& outAnimSpacePt) const throw();
    void clampAnimationSpaceParam(const hkVector4f& inAnimSpaceParam, hkVector4f& outAnimSpacePt) const throw();
    void sampleWeights(const hkVector4f& inParam, hkLocalArray<int>& activeGeneratorIndices,
                       hkVector4f& activeGeneratorWeights) const throw();
    char m_pad[0xa8 - 8];
    float m_xAxisParameterValue;
    float m_yAxisParameterValue;
    char m_pad2[0xd0 - 0xb0];
    hkGeometry* m_animationSpace;
};

// src: PC_PDB_2019 0x1419b1c60
void hkbParametricMotionGenerator::computeBlendWeights(hkReal* blendWeightsOut) const
{
    FUN_1416550c0(blendWeightsOut, 0, numGenerators() * 4);
    if (m_animationSpace) {
        hkVector4f vec;
        vec.set(m_xAxisParameterValue, m_yAxisParameterValue, 0.0f, 0.0f);
        hkVector4f animSpaceParam;
        paramToAnimationSpace(vec, animSpaceParam);
        hkVector4f clampedParam;
        clampAnimationSpaceParam(animSpaceParam, clampedParam);

        hkLocalArray<int> activeGeneratorIndices(3);
        vec.setZero();
        sampleWeights(clampedParam, activeGeneratorIndices, vec);

        const int n = activeGeneratorIndices.getSize();
        if (n > 0) {
            const float* w = &vec(0);
            const int* idx = activeGeneratorIndices.begin();
            unsigned long long count = (unsigned int)n;
            do {
                const int index = *idx;
                if (index >= 0) {
                    blendWeightsOut[index] = hkMath::clamp(*w, 0.0f, 1.0f);
                }
                idx++;
                w++;
            } while (--count);
        }
    }
}
}   // namespace f4m_1419b1c60
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("s_alloc")

// @f4 0x1419b1e60
namespace f4m_1419b1e60 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xd0];
    Object2* md0; // +0xd0
};

struct Object2
{
    virtual void vf0(int);
};

void FUN_141a66790(void*);

void FUN_1419b1e60(Object* apArg1)
{
    FUN_141a66790(apArg1);
    if (apArg1->md0 != 0)
    {
        apArg1->md0->vf0(1);
    }
    apArg1->md0 = 0;
}
}   // namespace f4m_1419b1e60

// @f4 0x1419b1ea0
#pragma push_macro("hkSse_DP1")
#pragma push_macro("hkSse_DP2")
#pragma push_macro("hkSse_DP3")
#pragma push_macro("hkSse_cosCoeff0")
#pragma push_macro("hkSse_cosCoeff1")
#pragma push_macro("hkSse_cosCoeff2")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_fourOverPi")
#pragma push_macro("hkSse_intOne")
#pragma push_macro("hkSse_signMask")
#pragma push_macro("hkSse_sinCoeff0")
#pragma push_macro("hkSse_sinCoeff1")
#pragma push_macro("hkSse_sinCoeff2")
namespace f4m_1419b1ea0 {
#define hkSse_signMask DAT_142db9e00
#define hkSse_fourOverPi DAT_142db9e40
#define hkSse_intOne DAT_142db9ec0
#define hkSse_DP1 DAT_142db9e50
#define hkSse_DP2 DAT_142db9e60
#define hkSse_DP3 DAT_142db9e70
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_cosCoeff0 DAT_142db9dd0
#define hkSse_cosCoeff1 DAT_142db9de0
#define hkSse_cosCoeff2 DAT_142db9df0
#define hkSse_floatOne DAT_142db9e80
#define hkSse_sinCoeff0 DAT_142db9da0
#define hkSse_sinCoeff1 DAT_142db9db0
#define hkSse_sinCoeff2 DAT_142db9dc0


struct CoordinateMapping {
    hkVector4f parameters[9];
    signed char mode;
};

void FUN_1419b1ea0(const CoordinateMapping* mapping, const hkVector4f& input, hkVector4f& output)
{
    switch (mapping->mode) {
    case 1:
        output = input;
        output(3) = 0.0f;
        break;
    case 2: {
        float angle = input(0);
        float radius = input(1);
        output(1) = radius * hkMath::cos(angle);
        output(0) = radius * hkMath::sin(angle);
        break;
    }
    default:
        output = input;
    }
}
}   // namespace f4m_1419b1ea0
#pragma pop_macro("hkSse_DP1")
#pragma pop_macro("hkSse_DP2")
#pragma pop_macro("hkSse_DP3")
#pragma pop_macro("hkSse_cosCoeff0")
#pragma pop_macro("hkSse_cosCoeff1")
#pragma pop_macro("hkSse_cosCoeff2")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_fourOverPi")
#pragma pop_macro("hkSse_intOne")
#pragma pop_macro("hkSse_signMask")
#pragma pop_macro("hkSse_sinCoeff0")
#pragma pop_macro("hkSse_sinCoeff1")
#pragma pop_macro("hkSse_sinCoeff2")
