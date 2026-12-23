// src/f4staging/f4blk_141f80000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141f891f0
#pragma push_macro("g_vectorfConstants")
namespace f4m_141f891f0 {
#define g_vectorfConstants DAT_143828450

extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
    struct TimerCommand {
        const char *name;
        unsigned ticks;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->name = name;
            entry->ticks = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
    }
};
struct hclVectorBuffer {
    void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    unsigned m_flags;
};
struct hclTriangleBuffer {
    const void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject {
  public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
};
class hclOperator : public hkReferencedObject {
  public:
    const char *m_name;
    unsigned m_type;
};
struct MethodINVERT {};
class hclObjectSpaceMeshMeshDeformOperator : public hclOperator {
    unsigned m_inputBufferIdx, m_outputBufferIdx, m_scaleNormalBehaviour;
    hkArray<unsigned short> m_inputTrianglesSubset;
    template <class Method>
    void _buildTriangleTransforms(const hclBuffer &inputMesh, hkArray<hkMatrix4f> &triangleTransforms) const;
};

// src: PC_PDB_2019 0x141f891f0
template <>
void hclObjectSpaceMeshMeshDeformOperator::_buildTriangleTransforms<MethodINVERT>(
    const hclBuffer &inputMesh, hkArray<hkMatrix4f> &triangleTransforms) const {
    hkMonitorStream::getInstance().timer("TtBuild Triangle Transforms");
    const unsigned short *indices = static_cast<const unsigned short *>(inputMesh.m_triangles.m_bufferStart);
    const hkVector4f *positions = static_cast<const hkVector4f *>(inputMesh.m_positions.m_bufferStart);
    auto buildTransform = [](hkMatrix4f &frame, const hkVector4f &a, const hkVector4f &b,
                             const hkVector4f &c) {
        hkVector4f center;
        center.setAdd(a, b);
        center.add(c);
        center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
        hkVector4f first, second;
        first.setSub(a, center);
        second.setSub(b, center);
        hkVector4f normal;
        normal.setCross(first, second);
        hkSimdFloat32 inverse;
        inverse.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(normal.lengthSquared<3>());
        normal.mul(inverse);
        frame.setCols(first, second, normal, center);
        frame.resetFourthRow();
    };
    const hkArray<unsigned short> &subset = m_inputTrianglesSubset;
    const unsigned count = subset.getSize();
    if (count) {
        const unsigned short *triangle = indices + 3 * subset[0];
        for (unsigned i = 0; i < count; ++i) {
            const hkVector4f &a = positions[triangle[0]];
            const hkVector4f &c = positions[triangle[2]];
            buildTransform(triangleTransforms[i], a, positions[triangle[1]], c);
            triangle = i < count - 1 ? indices + 3 * subset[i + 1] : 0;
        }
    } else {
        const unsigned numTriangles = inputMesh.m_triangles.m_numElements;
        const unsigned short *triangle = indices;
        for (unsigned i = 0; i < numTriangles; ++i) {
            const hkVector4f &a = positions[*triangle++];
            const hkVector4f &b = positions[*triangle++];
            const hkVector4f &c = positions[*triangle++];
            buildTransform(triangleTransforms[i], a, b, c);
        }
    }
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
}   // namespace f4m_141f891f0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f89690
namespace f4m_141f89690 {
// src: PC_PDB_2019 0x141f89690
// Constructor of the cloth object-space skin operator: it names the operator
// and leaves every buffer of the object-space deformer empty.

typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef int hkInt32;

struct hkMatrix4f;

class hkStringPtr
{
public:
    hkStringPtr(const char* text);
    hkStringPtr& operator=(const char* text);
private:
    const char* m_stringAndFlag;
};

template <typename T>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
private:
    T* m_data;
    hkInt32 m_size;
    hkUint32 m_capacityAndFlags;
};

enum hclOperatorType
{
    HCL_OPERATOR_TYPE_INVALID = -1
};

class hclObjectSpaceDeformer
{
public:
    hclObjectSpaceDeformer() {}
private:
    hkArray<hkUint16> m_transformIndices;
    hkArray<hkUint16> m_boneIndices;
    hkArray<float> m_boneWeights;
    hkArray<hkUint32> m_matrixIndices;
    hkArray<hkUint32> m_controlBytes;
};

class hclOperator
{
public:
    hclOperator(hclOperatorType type) : m_referenceCountAndFlags(0xffff0001), m_name(0), m_type(type) {}
    virtual void execute(void);
protected:
    hkUint32 m_referenceCountAndFlags;
    hkStringPtr m_name;
    hclOperatorType m_type;
};

class hclObjectSpaceSkinOperator : public hclOperator
{
public:
    hclObjectSpaceSkinOperator(hclOperatorType type);
    virtual void execute(void);
private:
    hkArray<hkMatrix4f> m_boneFromSkinMeshTransforms;
    hkArray<hkUint16> m_transformSubset;
    hkUint32 m_outputBufferIndex;
    hkUint32 m_transformSetIndex;
    hclObjectSpaceDeformer m_objectSpaceDeformer;
};

hclObjectSpaceSkinOperator::hclObjectSpaceSkinOperator(hclOperatorType type)
    : hclOperator(type), m_outputBufferIndex(0), m_transformSetIndex(0)
{
    m_name = "Skin Operator";
}
}   // namespace f4m_141f89690

// @f4 0x141f89830
namespace f4m_141f89830 {
// src: RTTI (hclObjectSpaceSkinOperator, virtual slot 8) and Havok's operator shape: registers the operator's buffer
// usage with the dependency collector, one entry per listed index, or the whole usage block (+0x48) when the list is
// empty. Real name unknown.

struct hclOperatorDependencies;
void FUN_141fb1620(hclOperatorDependencies* deps, uint32_t buffer, uint16_t index, uint32_t flags);
void FUN_141fb2ac0(void* usage, hclOperatorDependencies* deps, uint32_t buffer);

// src: Havok (hkArray<T>)
template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: RTTI (hclObjectSpaceSkinOperator)
class hclObjectSpaceSkinOperator
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void RegisterUsage(hclOperatorDependencies* deps) const;

    char unk08[0x30 - 0x08];
    hkArray<uint16_t> m_indices;     // 30
    char unk40[0x44 - 0x40];
    uint32_t m_bufferIndex;          // 44
    char m_usage[0x10];              // 48
};

void hclObjectSpaceSkinOperator::RegisterUsage(hclOperatorDependencies* deps) const
{
    int count = m_indices.m_size;
    if (count > 0) {
        for (int i = 0; i < count; i++)
            FUN_141fb1620(deps, m_bufferIndex, m_indices.m_data[i], 0);
    } else {
        FUN_141fb2ac0((void*)m_usage, deps, m_bufferIndex);
    }
}
}   // namespace f4m_141f89830

// @f4 0x141f898b0
namespace f4m_141f898b0 {
extern unsigned char DAT_142e8a5c8[];

uint64_t FUN_141f898b0(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0xffff0001u;
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 1;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e8a5c8);
    const __m128 value4 = _mm_load_ps(reinterpret_cast<const float*>(arg2));
    _mm_storeu_ps(reinterpret_cast<float*>(arg1 + 0x20), value4);
    return arg1;
}
}   // namespace f4m_141f898b0

// @f4 0x141f898e0
namespace f4m_141f898e0 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	volatile unsigned int u18;
	char pad1c[0x2c];
	volatile unsigned __int64 u48;
	volatile unsigned int u50;
	volatile unsigned int u54;
	volatile unsigned short u58;
};
extern void* DAT_142e8a830[];
void FUN_141f80440(Object* apThis);

Object* FUN_141f898e0(Object* apThis)
{
	FUN_141f80440(apThis);
	apThis->pVtable = DAT_142e8a830;
	apThis->u54 = 0x80000000;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u18 = 6;
	apThis->u58 = 0;
	return apThis;
}
}   // namespace f4m_141f898e0

// @f4 0x141f89c80
namespace f4m_141f89c80 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	volatile unsigned int u18;
	char pad1c[0x2c];
	volatile unsigned __int64 u48;
	volatile unsigned int u50;
	volatile unsigned int u54;
	volatile unsigned int u58;
};
extern void* DAT_142e8a998[];
void FUN_141f80440(Object* apThis);

Object* FUN_141f89c80(Object* apThis)
{
	FUN_141f80440(apThis);
	apThis->pVtable = DAT_142e8a998;
	apThis->u54 = 0x80000000;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u18 = 7;
	apThis->u58 = 0;
	return apThis;
}
}   // namespace f4m_141f89c80

// @f4 0x141f89cd0
namespace f4m_141f89cd0 {
void FUN_141f804a0(void*, void*);

void* FUN_141f89cd0(void* apArg1, void* apArg2)
{
    FUN_141f804a0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141f89cd0

// @f4 0x141f89d90
namespace f4m_141f89d90 {
struct Object
{
	void** pVtable;
	unsigned int u8;
};
extern void* DAT_142e8c368[];

Object* FUN_141f89d90(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = DAT_142e8c368;
	return apThis;
}
}   // namespace f4m_141f89d90

// @f4 0x141f89db0
namespace f4m_141f89db0 {
class hclAction;

int FUN_141f89db0(const hclAction*)
{
    return 0;
}
}   // namespace f4m_141f89db0

// @f4 0x141f89dc0
namespace f4m_141f89dc0 {
unsigned char* FUN_141f89dc0(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141f89dc0

// @f4 0x141f89dd0
namespace f4m_141f89dd0 {
extern "C" {
    extern __m128 DAT_142db9ea0; 
    extern __m128 DAT_142db9eb0; 
}



















__m128 FUN_141f89dd0(__m128 input)
{
    __m128 three = DAT_142db9ea0;
    __m128 half = DAT_142db9eb0;

    __m128 rsqrt_val = _mm_rsqrt_ps(input);
    
    
    __m128 inv_input = _mm_mul_ps(input, rsqrt_val);
    inv_input = _mm_mul_ps(inv_input, rsqrt_val);

    
    __m128 diff = _mm_sub_ps(three, inv_input);

    
    __m128 scale = _mm_mul_ps(half, rsqrt_val);
    __m128 result = _mm_mul_ps(diff, scale);

    return result;
}
}   // namespace f4m_141f89dd0

// @f4 0x141f89e00
namespace f4m_141f89e00 {
extern unsigned char DAT_142e8cbc8[];

uint64_t FUN_141f89e00(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0xffff0001u;
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e8cbc8);
    const __m128 value4 = _mm_load_ps(reinterpret_cast<const float*>(arg2));
    _mm_storeu_ps(reinterpret_cast<float*>(arg1 + 0x20), value4);
    return arg1;
}
}   // namespace f4m_141f89e00

// @f4 0x141f89e30
namespace f4m_141f89e30 {
extern "C" {
    extern __m128 DAT_142db9ea0; 
    extern __m128 DAT_142db9eb0; 
}



















__m128 FUN_141f89e30(__m128 input)
{
    __m128 three = DAT_142db9ea0;
    __m128 half = DAT_142db9eb0;

    __m128 rsqrt_val = _mm_rsqrt_ps(input);
    
    
    __m128 inv_input = _mm_mul_ps(input, rsqrt_val);
    inv_input = _mm_mul_ps(inv_input, rsqrt_val);

    
    __m128 diff = _mm_sub_ps(three, inv_input);

    
    __m128 scale = _mm_mul_ps(half, rsqrt_val);
    __m128 result = _mm_mul_ps(diff, scale);

    return result;
}
}   // namespace f4m_141f89e30

// @f4 0x141f89e60
namespace f4m_141f89e60 {
struct hkArray { void* data; int size; int capacityAndFlags; void Init() { data = 0; size = 0; capacityAndFlags = 0x80000000; } };
void* FUN_141f78270(void*, int);
class hclStandardLinkConstraintSet {
public:
    virtual ~hclStandardLinkConstraintSet() {}
    char pad[0x18]; hkArray links;
    hclStandardLinkConstraintSet* FUN_141f89e60();
};
hclStandardLinkConstraintSet* hclStandardLinkConstraintSet::FUN_141f89e60() {
    FUN_141f78270(this, 1);
    this->hclStandardLinkConstraintSet::~hclStandardLinkConstraintSet();
    links.Init();
    return this;
}
}   // namespace f4m_141f89e60

// @f4 0x141f89ea0
namespace f4m_141f89ea0 {
unsigned char* FUN_141f89ea0(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141f89ea0

// @f4 0x141f89eb0
namespace f4m_141f89eb0 {
class hclStandardLinkConstraintSet;

unsigned int FUN_141f89eb0(const hclStandardLinkConstraintSet*)
{
    return 1u;
}
}   // namespace f4m_141f89eb0

// @f4 0x141f89ec0
namespace f4m_141f89ec0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long DAT_145b02f18; // hkMonitorStream thread-local index
extern const char DAT_142c630d0[];  // timer end marker

// Per-thread timer command stream.
struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

struct hkMonitorStreamTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time;
};

struct TtLinkSolverInput {
    void* unk00;
    void* unk08;
    char* stepInfo;
    void* links;
};

struct TtLinkSolver {
    char pad00[0x20];
    void* linkData;
    int numLinks;
};

void FUN_141f89fb0(int numLinks, void* links, void* bodies, void* linkData, const __m128* step);

static inline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkMonitorStreamTimerCommand* cmd = reinterpret_cast<hkMonitorStreamTimerCommand*>(stream->m_end);
        cmd->m_commandAndMonitor = name;
        cmd->m_time = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(cmd + 1);
    }
}

// src: STRING "TtSolve Links" (timer around the link solver step)
void TtLinkSolver_SolveLinks(TtLinkSolver* solver, TtLinkSolverInput* input, void* unused1, void* unused2, float stepSize)
{
    if (stepSize > 0.0f) {
        void* links = input->links;
        void* bodies = *reinterpret_cast<void**>(input->stepInfo + 0x38);
        hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
        TimerCommand(stream, "TtSolve Links");
        __m128 step = _mm_set1_ps(stepSize);
        FUN_141f89fb0(solver->numLinks, links, bodies, solver->linkData, &step);
        TimerCommand(stream, DAT_142c630d0);
    }
}
}   // namespace f4m_141f89ec0

// @f4 0x141f89fb0
namespace f4m_141f89fb0 {
class hclSimClothData
{
public:
    struct ParticleData
    {
        float m_mass;
        float m_invMass;
        float m_radius;
        float m_friction;
    };
};

struct hclStandardLinkData
{
    hkUint16 m_particleA;
    hkUint16 m_particleB;
    hkReal m_restLength;
    hkReal m_stiffness;
};

// Q14: Out-of-place direction with in-place length update keeps length/correction
// in xmm3 (lenInv's register) and direction in the copied register.
static inline hkSimdFloat32 normalizeLinkDelta3(hkVector4fParameter delta, hkVector4f& dirOut)
{
    hkSimdFloat32 len2 = delta.lengthSquared<3>();
    hkSimdFloat32 len = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    dirOut.setMul(delta, len);
    len.mul(len2);
    return len;
}

// src: PC_PDB_2019 0x141f89fb0
void solveStandardLinkBatch(int batchSize, hkVector4f* positions, hclSimClothData::ParticleData const* datas, void const* linkData, hkSimdFloat32 const& constraintStiffness)
{
    const hclStandardLinkData* links = static_cast<const hclStandardLinkData*>(linkData);
    for (int i = 0; i < batchSize; ++i)
    {
        const hclStandardLinkData& link = links[i];
        int a = link.m_particleA;
        int b = link.m_particleB;

        hkVector4f delta;
        delta.setSub(positions[b], positions[a]);

        hkVector4f dir;
        hkSimdFloat32 len = normalizeLinkDelta3(delta, dir);

        hkSimdFloat32 restLen(link.m_restLength);
        hkSimdFloat32 stiff(link.m_stiffness);
        hkSimdFloat32 diff = (len - restLen) * stiff * constraintStiffness;
        dir.mul(diff);

        // Q14: Broadcast invMass into hkVector4f and multiply in place before add/sub
        // so register allocation places delta in xmm5 and dir/correction in xmm4.
        hkVector4f invMassA;
        invMassA.setAll(datas[a].m_invMass);
        hkVector4f invMassB;
        invMassB.setAll(datas[b].m_invMass);
        invMassA.mul(dir);
        invMassB.mul(dir);
        positions[a].add(invMassA);
        positions[b].sub(invMassB);
    }
}
}   // namespace f4m_141f89fb0
