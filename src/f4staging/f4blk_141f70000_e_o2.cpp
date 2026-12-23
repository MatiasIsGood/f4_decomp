// src/f4staging/f4blk_141f70000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141f7e8b0
namespace f4m_141f7e8b0 {
// A one-byte result returned through memory.
struct Result_141f7e8b0
{
    Result_141f7e8b0(uint8_t value) : value(value) {}

    uint8_t value;
};

struct Object_141f7e8b0
{
    Result_141f7e8b0 FUN_141f7e8b0();
};

// Always returns 0.
Result_141f7e8b0 Object_141f7e8b0::FUN_141f7e8b0()
{
    return Result_141f7e8b0(0);
}
}   // namespace f4m_141f7e8b0

// @f4 0x141f7e8c0
namespace f4m_141f7e8c0 {
class hclOperator;

int FUN_141f7e8c0(const hclOperator*)
{
    return 0;
}
}   // namespace f4m_141f7e8c0

// @f4 0x141f7e8d0
namespace f4m_141f7e8d0 {
class hclOperator;

// src: RTTI (slot 6 of hclOperator's vtable, shared with 33 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141f7e8d0(hclOperator* object)
{
}
}   // namespace f4m_141f7e8d0

// @f4 0x141f7e8e0
namespace f4m_141f7e8e0 {
class hclOperator;

int FUN_141f7e8e0(const hclOperator*)
{
    return 0;
}
}   // namespace f4m_141f7e8e0

// @f4 0x141f7e8f0
namespace f4m_141f7e8f0 {
class hclOperator;

int FUN_141f7e8f0(const hclOperator*)
{
    return 0;
}
}   // namespace f4m_141f7e8f0

// @f4 0x141f7e900
namespace f4m_141f7e900 {
class hclOperator;

int FUN_141f7e900(const hclOperator*)
{
    return 0;
}
}   // namespace f4m_141f7e900

// @f4 0x141f7e910
namespace f4m_141f7e910 {
class hclOperator;

int FUN_141f7e910(const hclOperator*)
{
    return 0;
}
}   // namespace f4m_141f7e910

// @f4 0x141f7e920
namespace f4m_141f7e920 {
// src: PC_PDB_2019 0x141f7e920
extern "C" void FUN_141f78270(void* a1, int);
extern const unsigned long long DAT_142e85b18;  // vtable address

struct hclBonePlanesConstraintSet {
    void* vtable;
    char  pad[0x18];
    void* m_bonePlanes_data;
    int   m_bonePlanes_size;
    int   m_bonePlanes_capacityAndFlags;
};

void* FUN_141f7e920(void* a1)
{
    hclBonePlanesConstraintSet* obj = static_cast<hclBonePlanesConstraintSet*>(a1);
    int* tail = &obj->m_bonePlanes_capacityAndFlags;
    FUN_141f78270(obj, 0xA);
    obj->vtable = (void*)&DAT_142e85b18;
    uint64_t zero = 0;
    *tail = 0x80000000;
    obj->m_bonePlanes_data = (void*)zero;
    obj->m_bonePlanes_size = (int)zero;
    return obj;
}
}   // namespace f4m_141f7e920

// @f4 0x141f7e960
namespace f4m_141f7e960 {
// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator DAT_14382a4d0;     // hkContainerHeapAllocator::s_alloc

struct Plane_141f7e960
{
    char data[0x20];
};

// src: Havok SDK (hkArray layout and flags)
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = DAT_14382a4d0;
            allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

class hclConstraintSet_FUN_141f782c0
{
public:
    virtual ~hclConstraintSet_FUN_141f782c0() throw();
    char pad08[0x20 - 8];
};

class hclBonePlanesConstraintSet : public hclConstraintSet_FUN_141f782c0
{
public:
    virtual ~hclBonePlanesConstraintSet() throw();

    hkArray<Plane_141f7e960> planes;    // 0x20
};

hclBonePlanesConstraintSet::~hclBonePlanesConstraintSet() throw()
{
    planes.clearAndDeallocate();
}
}   // namespace f4m_141f7e960

// @f4 0x141f7e9d0
namespace f4m_141f7e9d0 {
// A one-byte result returned through memory.
struct Result_141f7e9d0
{
    Result_141f7e9d0(uint8_t value) : value(value) {}

    uint8_t value;
};

struct Object_141f7e9d0
{
    Result_141f7e9d0 FUN_141f7e9d0();
};

// Always returns 1.
Result_141f7e9d0 Object_141f7e9d0::FUN_141f7e9d0()
{
    return Result_141f7e9d0(1);
}
}   // namespace f4m_141f7e9d0

// @f4 0x141f7e9e0
namespace f4m_141f7e9e0 {
class hclBonePlanesConstraintSet;

unsigned int FUN_141f7e9e0(const hclBonePlanesConstraintSet*)
{
    return 1u;
}
}   // namespace f4m_141f7e9e0

// @f4 0x141f7e9f0
namespace f4m_141f7e9f0 {
struct hclTransformSetUsage {
    enum Component {
        COMPONENT_TRANSLATION = 0,
        COMPONENT_ROTATION = 1,
    };
};

class hclTransformSetUsageTracker {
public:
    void flagTransformRead(unsigned int setIdx, unsigned int transformIdx, hclTransformSetUsage::Component comp);
};

struct Entry32_f7e9f0 {
    char pad[0x12];
    hkUint16 m_idx;
    char pad2[0x20 - 0x14];
};

struct Obj_141f7e9f0 {
    char pad[0x20];
    hkArray<Entry32_f7e9f0> m_entries;
    unsigned int m_setIdx;

    void FUN_141f7e9f0(hclTransformSetUsageTracker* tracker);
};

void Obj_141f7e9f0::FUN_141f7e9f0(hclTransformSetUsageTracker* tracker) {
    const int n = m_entries.getSize();
    const Entry32_f7e9f0* entry = m_entries.begin();
    for (int i = 0; i < n; ++i, ++entry) {
        tracker->flagTransformRead(m_setIdx, entry->m_idx, hclTransformSetUsage::COMPONENT_ROTATION);
    }
}
}   // namespace f4m_141f7e9f0

// @f4 0x141f7ea60
namespace f4m_141f7ea60 {
// When a_amount is positive, forwards to FUN_141f7ec10 (a_alternate set) or FUN_141f7eab0 with the same arguments.

void FUN_141f7ec10(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, float a_amount);
void FUN_141f7eab0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, float a_amount);

void FUN_141f7ea60(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, float a_amount, bool a_alternate)
{
	if (a_amount > 0.0f) {
		if (a_alternate)
			FUN_141f7ec10(a_arg1, a_arg2, a_arg3, a_arg4, a_amount);
		else
			FUN_141f7eab0(a_arg1, a_arg2, a_arg3, a_arg4, a_amount);
	}
}
}   // namespace f4m_141f7ea60

// @f4 0x141f7eab0
namespace f4m_141f7eab0 {
extern __m128 DAT_143828470;
extern const __m128 DAT_142ea79a0;

struct Transform4 {
    __m128 column0;  // +0x00
    __m128 column1;  // +0x10
    __m128 column2;  // +0x20
    __m128 column3;  // +0x30
};

struct TransformSet {
    void* unk00;
    void* unk08;
    Transform4* transforms;  // +0x10
};

struct SimulationInput {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    TransformSet** transformSets;  // +0x40
};

struct ParticleState {
    void* unk00;
    void* unk08;
    void* unk10;
    __m128* positions;  // +0x18
};

struct PlaneConstraint {
    __m128 plane;              // +0x00: normal in xyz, offset in w
    uint16_t particleIndex;    // +0x10
    uint16_t transformIndex;   // +0x12
    float stiffness;           // +0x14
    uint64_t unk18;
};

inline __m128 RotateDirection(const Transform4& transform, const __m128& direction)
{
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(direction, direction, 0x00), transform.column0),
                                 _mm_mul_ps(_mm_shuffle_ps(direction, direction, 0x55), transform.column1)),
                      _mm_mul_ps(_mm_shuffle_ps(direction, direction, 0xaa), transform.column2));
}

inline __m128 TransformPosition(const Transform4& transform, const __m128& point)
{
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(point, point, 0x00), transform.column0), transform.column3),
                                 _mm_mul_ps(_mm_shuffle_ps(point, point, 0x55), transform.column1)),
                      _mm_mul_ps(_mm_shuffle_ps(point, point, 0xaa), transform.column2));
}

inline __m128 Dot3(const __m128& a, const __m128& b)
{
    __m128 product = _mm_mul_ps(a, b);
    return _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(product, product, 0x00), _mm_shuffle_ps(product, product, 0x55)),
                      _mm_shuffle_ps(product, product, 0xaa));
}

inline __m128 BroadcastW(const __m128& value)
{
    __m128 w = _mm_and_ps(_mm_load_ps(reinterpret_cast<const float*>(&DAT_142ea79a0)), value);
    w = _mm_or_ps(_mm_shuffle_ps(w, w, 0x4e), w);
    return _mm_or_ps(_mm_shuffle_ps(w, w, 0xb1), w);
}

inline __m128 Select(const __m128& mask, const __m128& whenSet, const __m128& whenClear)
{
    return _mm_or_ps(_mm_and_ps(whenSet, mask), _mm_andnot_ps(mask, whenClear));
}

struct PlaneConstraintSet {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    PlaneConstraint* constraints;  // +0x20
    int32_t constraintCount;       // +0x28
    int32_t unk2C;
    int32_t transformSetIndex;     // +0x30

    void FUN_141f7eab0(ParticleState* state, SimulationInput* input, void* context, float strength);
};

void PlaneConstraintSet::FUN_141f7eab0(ParticleState* state, SimulationInput* input, void* context, float strength)
{
    int32_t count = constraintCount;
    const TransformSet* transformSet = input->transformSets[transformSetIndex];
    __m128* positions = state->positions;
    const PlaneConstraint* constraint = constraints;
    for (int32_t i = 0; i < count; ++i, ++constraint) {
        const __m128 zero = DAT_143828470;
        __m128& position = positions[constraint->particleIndex];
        const __m128 normal = RotateDirection(transformSet->transforms[constraint->transformIndex], constraint->plane);
        const __m128 origin = TransformPosition(transformSet->transforms[constraint->transformIndex], zero);
        const __m128 distance = _mm_add_ps(Dot3(_mm_sub_ps(position, origin), normal), BroadcastW(constraint->plane));
        const __m128 scale = _mm_set1_ps(strength * constraint->stiffness);
        const __m128 inside = _mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(distance), 31));
        position = Select(inside, _mm_add_ps(_mm_mul_ps(_mm_mul_ps(scale, _mm_sub_ps(_mm_setzero_ps(), distance)), normal), position), position);
    }
}
}   // namespace f4m_141f7eab0

// @f4 0x141f7eec0
namespace f4m_141f7eec0 {
extern "C" void* DAT_142e858f8;
extern "C" void* DAT_142e85c38;
void FUN_1414b0120(void*, const char*);
void* FUN_1414b01e0(void*, const char*);

struct hkStringPtr {
    const char* m_stringAndFlag;

    hkStringPtr(const char* s)
    {
        FUN_1414b0120(this, s);
    }

    hkStringPtr& operator=(const char* s)
    {
        return *(hkStringPtr*)FUN_1414b01e0(this, s);
    }
};

struct hkReferencedObject {
    void* vftable;
    uint32_t m_memSizeAndFlags;

    hkReferencedObject()
        : m_memSizeAndFlags(0xffff0001)
    {
    }
};

struct hclOperator : hkReferencedObject {
    hkStringPtr m_name;
    uint32_t m_type;
    uint32_t pad1c;

    hclOperator(uint32_t type)
        : m_name((vftable = &DAT_142e858f8, (const char*)0))
        , m_type(type)
    {
    }
};

struct hkArray {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;

    hkArray()
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }

    hkArray(int)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }
};

struct hclBoneSpaceDeformer {
    hkArray m_fourBlendEntries;
    hkArray m_threeBlendEntries;
    hkArray m_twoBlendEntries;
    hkArray m_oneBlendEntries;
    hkArray m_controlBytes;
};

struct hclBoneSpaceMeshMeshDeformOperator : hclOperator {
    uint32_t m_inputBufferIdx;
    uint32_t m_outputBufferIdx;
    uint32_t m_scaleNormalBehaviour;
    uint32_t pad2c;
    hkArray m_inputTrianglesSubset;
    hclBoneSpaceDeformer m_boneSpaceDeformer;
    uint64_t pad90;

    hclBoneSpaceMeshMeshDeformOperator(uint32_t type);
};

hclBoneSpaceMeshMeshDeformOperator::hclBoneSpaceMeshMeshDeformOperator(uint32_t type)
    : hclOperator(type)
    , m_inputTrianglesSubset((vftable = &DAT_142e85c38, 0))
{
    m_name = "Mesh Mesh Deform Operator";
}
}   // namespace f4m_141f7eec0

// @f4 0x141f7ef90
namespace f4m_141f7ef90 {
extern const void* DAT_142e85c38[];
extern const void* DAT_142e858f8[];
extern const void* DAT_142c4a7c0[];

struct HavokAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* block, uint32_t size);
};

extern HavokAllocator DAT_14382a4d0;

struct OperatorName
{
    const char* text;
};

struct DeformMapping
{
    void* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

void FUN_1414b01c0(OperatorName* name);
void FUN_141df6320(DeformMapping* mapping);

struct VertexIndexArray
{
    uint16_t* indices;
    int32_t count;
    int32_t capacityAndFlags;

    void ClearAndFree()
    {
        int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
        {
            HavokAllocator* allocator = &DAT_14382a4d0;
            allocator->Free(indices, (capacity & 0x3fffffff) * sizeof(uint16_t));
        }
        indices = 0;
        capacityAndFlags = INT32_MIN;
    }
};

struct BoneSpaceMeshDeformOperator
{
    const void** dispatch;
    uint32_t referenceState;
    uint32_t operatorFlags;
    OperatorName name;
    void* inputs;
    void* outputs;
    uint32_t meshIndex;
    uint32_t bufferIndex;
    VertexIndexArray vertices;
    DeformMapping mapping;

    void FUN_141f7ef90();
};

void BoneSpaceMeshDeformOperator::FUN_141f7ef90()
{
    dispatch = DAT_142e85c38;
    FUN_141df6320(&mapping);
    vertices.ClearAndFree();
    dispatch = DAT_142e858f8;
    FUN_1414b01c0(&name);
    dispatch = DAT_142c4a7c0;
}
}   // namespace f4m_141f7ef90
