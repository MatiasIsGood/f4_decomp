// src/f4staging/f4blk_141f80000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141f85330
namespace f4m_141f85330 {
extern void* DAT_142e88af8[]; // ??_7hclLocalRangeConstraintSet@@6B@

void FUN_141f78270(void* object, int type); // base constructor

#pragma pack(push, 4)
// src: RTTI (Havok cloth hclLocalRangeConstraintSet)
struct hclLocalRangeConstraintSet_141f85330
{
    hclLocalRangeConstraintSet_141f85330* FUN_141f85330(); // constructor

    void**   vtable;   // 0x00
    uint8_t  unk08[0x18];
    struct Settings
    {
        void Init()
        {
            flags = 0x80000000;
            unk00 = NULL;
            unk08 = 0;
        }

        void*    unk00; // 0x20
        uint32_t unk08; // 0x28
        uint32_t flags; // 0x2c
        uint8_t  unk10[4];
        float    scale; // 0x34
        float    unk18; // 0x38
    } settings;
};
#pragma pack(pop)

hclLocalRangeConstraintSet_141f85330* hclLocalRangeConstraintSet_141f85330::FUN_141f85330()
{
    FUN_141f78270(this, 5);
    vtable = DAT_142e88af8;
    settings.Init();
    settings.scale = 1.0f;
    settings.unk18 = 0.0f;
    return this;
}
}   // namespace f4m_141f85330

// @f4 0x141f85380
namespace f4m_141f85380 {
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

struct Range_141f85380
{
    char data[0x10];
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

class hclLocalRangeConstraintSet : public hclConstraintSet_FUN_141f782c0
{
public:
    virtual ~hclLocalRangeConstraintSet() throw();

    hkArray<Range_141f85380> ranges;    // 0x20
};

hclLocalRangeConstraintSet::~hclLocalRangeConstraintSet() throw()
{
    ranges.clearAndDeallocate();
}
}   // namespace f4m_141f85380

// @f4 0x141f853f0
namespace f4m_141f853f0 {
unsigned char* FUN_141f853f0(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141f853f0

// @f4 0x141f85400
namespace f4m_141f85400 {
struct hclBufferUsage {enum Component {Position=0,Normal=1};};
class hclBufferUsageTracker {public:void flagVertexRead(unsigned int,unsigned int,hclBufferUsage::Component);};
enum hclConstraintSetType {UnknownConstraintSet=0};
class hclConstraintSet:public hkReferencedObject {
public:hkStringPtr m_name;hkEnum<hclConstraintSetType,unsigned int> m_type;
};
class hclLocalRangeConstraintSet:public hclConstraintSet {
public:
    struct LocalConstraint {unsigned short m_particleIndex,m_referenceVertex;float m_maximumDistance,m_maxNormalDistance,m_minNormalDistance;};
    hkArray<LocalConstraint,hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    virtual void getBufferUsage(hclBufferUsageTracker& tracker)const;
};
// src: PC_PDB_2019 0x141f85400
void hclLocalRangeConstraintSet::getBufferUsage(hclBufferUsageTracker& tracker)const {
    for(int i=0;i<m_localConstraints.getSize();++i) {
        const LocalConstraint& constraint=m_localConstraints[i];
        tracker.flagVertexRead(m_referenceMeshBufferIdx,constraint.m_referenceVertex,hclBufferUsage::Position);
        tracker.flagVertexRead(m_referenceMeshBufferIdx,constraint.m_referenceVertex,hclBufferUsage::Normal);
    }
}
}   // namespace f4m_141f85400

// @f4 0x141f85490
namespace f4m_141f85490 {
class hclLocalRangeConstraintSet;

unsigned int FUN_141f85490(const hclLocalRangeConstraintSet*)
{
    return 0x1u;
}
}   // namespace f4m_141f85490

// @f4 0x141f854a0
namespace f4m_141f854a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long slot);

extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
extern const char DAT_142ea8550[];

class hclSimClothInstance;
class hclClothInstance;
struct hclBuffer;

struct hkMonitorStreamEntry {
    const char* m_commandAndMonitor;
    unsigned int m_time;
};

struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

struct hclVectorBuffer {
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer {
    const void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned char m_use16BitsIndices;
    char m_pad[2];
};

struct hclBuffer {
    char m_pad0[0x10];
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    char m_pad1[0xB0];
    unsigned int m_currentShadowIndex;
};

struct hclVector4fArray {
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hclBufferArray {
    hclBuffer** m_data;
    int m_size;
    int m_capacityAndFlags;
    hclBuffer* operator[](int index) const { return m_data[index]; }
};

class hclSimClothInstance {
public:
    char m_pad0[0x18];
    hclVector4fArray m_particlePositions;
    hclVector4fArray m_particlePositionsPrevious;
};

class hclClothInstance {
public:
    char m_pad0[0x30];
    hclBufferArray m_buffers;
};

void FUN_141f878f0(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, hkVector4f stiffness);
void FUN_141f87980(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, hkVector4f stiffness);
void FUN_141f87a20(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, hkVector4f stiffness);
void FUN_141f87ab0(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, hkVector4f stiffness);
void FUN_141f87b50(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, int shape, hkVector4f stiffness);
void FUN_141f87c30(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, int shape, hkVector4f stiffness);
void FUN_141f87d10(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, int shape, hkVector4f stiffness);
void FUN_141f87df0(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, int shape, hkVector4f stiffness);
void FUN_141f87ed0(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, int shape, hkVector4f stiffness);
void FUN_141f87fb0(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, int shape, hkVector4f stiffness);
void FUN_141f880a0(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, int shape, hkVector4f stiffness);
void FUN_141f88180(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, int shape, hkVector4f stiffness);

class hclConstraintSet {
public:
    struct EmptyFunctor {};
    struct PreserveVelocityFunctor {};
    char m_pad[0x18];
    virtual void apply(hclSimClothInstance* simClothInstance, const hclClothInstance* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const;
};

class hclLocalRangeConstraintSet : public hclConstraintSet {
public:
    enum ShapeType { SHAPE_SPHERE, SHAPE_CAPSULE };
    struct LocalConstraint {};
    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    float m_stiffness;
    ShapeType m_shapeType;
    hkBool m_applyNormalComponent;

    virtual void apply(hclSimClothInstance* simClothInstance, const hclClothInstance* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const;
};

__forceinline hkVector4f makeStiffnessVector(float value)
{
    hkVector4f result;
    result.setAll(value);
    return result;
}

// src: PC_PDB_2019 0x141f854a0
void hclLocalRangeConstraintSet::apply(hclSimClothInstance* simClothInstance, const hclClothInstance* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const
{
    (void)index;
    if (constraintStiffness > 0.0f) {
        hclBuffer* buffer = clothInstance->m_buffers[(int)clothInstance->m_buffers[(int)m_referenceMeshBufferIdx]->m_currentShadowIndex];
        hkVector4f* positions = simClothInstance->m_particlePositions.m_data;
        hkVector4f* previous = simClothInstance->m_particlePositionsPrevious.m_data;
        hkMonitorStream* stream = (hkMonitorStream*)TlsGetValue(DAT_145b02f18);
        if (stream->m_end < stream->m_capacityMinus16) {
            hkMonitorStreamEntry* entry = (hkMonitorStreamEntry*)stream->m_end;
            entry->m_commandAndMonitor = DAT_142ea8550;
            entry->m_time = (unsigned int)__rdtsc();
            stream->m_end = (char*)(entry + 1);
        }
        bool positionsUseSimd = (buffer->m_positions.m_flags & 1) != 0;
        bool hasNormals = m_applyNormalComponent && buffer->m_normals.m_bufferStart != nullptr;
        bool normalsUseSimd = hasNormals && (buffer->m_normals.m_flags & 1) != 0;
        if (hasNormals) {
            if (positionsUseSimd) {
                if (normalsUseSimd) {
                    if (preserveVelocity) {
                        FUN_141f87fb0(this, positions, previous, buffer, (int)m_shapeType, makeStiffnessVector(constraintStiffness));
                    } else {
                        FUN_141f87ed0(this, positions, previous, buffer, (int)m_shapeType, makeStiffnessVector(constraintStiffness));
                    }
                } else if (preserveVelocity) {
                    FUN_141f88180(this, positions, previous, buffer, (int)m_shapeType, makeStiffnessVector(constraintStiffness));
                } else {
                    FUN_141f880a0(this, positions, previous, buffer, (int)m_shapeType, makeStiffnessVector(constraintStiffness));
                }
            } else if (normalsUseSimd) {
                if (preserveVelocity) {
                    FUN_141f87df0(this, positions, previous, buffer, (int)m_shapeType, makeStiffnessVector(constraintStiffness));
                } else {
                    FUN_141f87d10(this, positions, previous, buffer, (int)m_shapeType, makeStiffnessVector(constraintStiffness));
                }
            } else if (preserveVelocity) {
                FUN_141f87c30(this, positions, previous, buffer, (int)m_shapeType, makeStiffnessVector(constraintStiffness));
            } else {
                FUN_141f87b50(this, positions, previous, buffer, (int)m_shapeType, makeStiffnessVector(constraintStiffness));
            }
        } else {
            if (positionsUseSimd) {
                if (preserveVelocity) {
                    FUN_141f87ab0(this, positions, previous, buffer, makeStiffnessVector(constraintStiffness));
                } else {
                    FUN_141f87a20(this, positions, previous, buffer, makeStiffnessVector(constraintStiffness));
                }
            } else if (preserveVelocity) {
                FUN_141f87980(this, positions, previous, buffer, makeStiffnessVector(constraintStiffness));
            } else {
                FUN_141f878f0(this, positions, previous, buffer, makeStiffnessVector(constraintStiffness));
            }
        }
        if (stream->m_end < stream->m_capacityMinus16) {
            hkMonitorStreamEntry* entry = (hkMonitorStreamEntry*)stream->m_end;
            entry->m_commandAndMonitor = DAT_142c630d0;
            entry->m_time = (unsigned int)__rdtsc();
            stream->m_end = (char*)(entry + 1);
        }
    }
}
}   // namespace f4m_141f854a0
