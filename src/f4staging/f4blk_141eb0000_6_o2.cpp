// src/f4staging/f4blk_141eb0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>

// @f4 0x141eb6980
namespace f4m_141eb6980 {
extern "C" {
    extern void* DAT_142e85de8[];
    void __fastcall FUN_141f7eec0(void* p, uint32_t id);
    void __fastcall FUN_1414b01e0(void* dst, const char* s);
}

struct _141eb6980_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141eb6980_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141eb6980_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x88];
    _141eb6980_Base(uint32_t id) { FUN_141f7eec0(this, id); }
};

struct _141eb6980_Mid : public _141eb6980_Base {
    _141eb6980_Mid(uint32_t id) : _141eb6980_Base(id) {
        vtbl = DAT_142e85de8;
    }
};

struct _141eb6980_Op : public _141eb6980_Mid {
    _141eb6980_Arr a1;
    _141eb6980_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141eb6980_Op();
};

_141eb6980_Op::_141eb6980_Op() : _141eb6980_Mid(0x1d) {
    FUN_1414b01e0(nameSlot, "Bone-Space Mesh Mesh Deform Operator (PNTB)");
}
}   // namespace f4m_141eb6980

// @f4 0x141eb69f0
namespace f4m_141eb69f0 {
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

struct Element0_141eb69f0
{
    char data[0x400];
};

struct Element1_141eb69f0
{
    char data[0x280];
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

class hclOperator_FUN_141f7ef90
{
public:
    virtual ~hclOperator_FUN_141f7ef90() throw();
    char pad08[0x98 - 8];
};

class hclBoneSpaceMeshMeshDeformPNTBOperator : public hclOperator_FUN_141f7ef90
{
public:
    virtual ~hclBoneSpaceMeshMeshDeformPNTBOperator() throw();

    hkArray<Element1_141eb69f0> arrayB;     // 0x98
    hkArray<Element0_141eb69f0> arrayA;     // 0xa8
};

hclBoneSpaceMeshMeshDeformPNTBOperator::~hclBoneSpaceMeshMeshDeformPNTBOperator() throw()
{
    arrayA.clearAndDeallocate();
    arrayB.clearAndDeallocate();
}
}   // namespace f4m_141eb69f0

// @f4 0x141eb6ab0
namespace f4m_141eb6ab0 {
class hclBoneSpaceMeshMeshDeformPNTBOperator;

unsigned int FUN_141eb6ab0(const hclBoneSpaceMeshMeshDeformPNTBOperator*)
{
    return 1u;
}
}   // namespace f4m_141eb6ab0

// @f4 0x141eb6ac0
namespace f4m_141eb6ac0 {
void FUN_141f7f020(void*, void*);

void* FUN_141eb6ac0(void* apArg1, void* apArg2)
{
    FUN_141f7f020(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141eb6ac0

// @f4 0x141eb6ae0
namespace f4m_141eb6ae0 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
	char pad28[0x18];
	Member40_Object k40;
};

void FUN_141fb0710(unsigned __int64, unsigned int);
void FUN_141fb0540(unsigned __int64, unsigned int, unsigned int);
void FUN_141fb2580(void*, unsigned __int64, unsigned int, unsigned int);

void FUN_141eb6ae0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141fb0710(auiArg1, apThis->u20);
	FUN_141fb0540(auiArg1, apThis->u20, 0);
	FUN_141fb2580(&apThis->k40, auiArg1, apThis->u24, 0);
	FUN_141fb2580(&apThis->k40, auiArg1, apThis->u24, 1);
	FUN_141fb2580(&apThis->k40, auiArg1, apThis->u24, 2);
	FUN_141fb2580(&apThis->k40, auiArg1, apThis->u24, 3);
}
}   // namespace f4m_141eb6ae0

// @f4 0x141eb6b80
namespace f4m_141eb6b80 {
extern "C" DWORD DAT_145b02f18;
extern "C" const char DAT_142c630d0[];

struct TimerEntry
{
    const char* m_name;
    uint32_t m_time;
    uint32_t m_pad;
};

struct TimerBuffer
{
    char m_pad0[8];
    TimerEntry* __restrict m_current;
    char m_pad1[8];
    TimerEntry* m_end;
};

static __forceinline void timer_begin(TimerBuffer* __restrict tls, const char* name)
{
    TimerEntry*& current = tls->m_current;
    if (current < tls->m_end)
    {
        current->m_name = name;
        unsigned long long stamp = __rdtsc();
        current->m_time = (uint32_t)stamp;
        current = current + 1;
    }
}

namespace hclBoneSpaceDeformer
{
    struct LocalBlockPNTB;
    struct LocalBlockUnpackedPNTB;
}

namespace hclNSBoneSpaceDeformer
{
    struct PackedBlockData;
    struct UnpackedBlockData;
    struct FloatComponent;
    struct SIMDComponent;
}

class hclBuffer;

class hclBoneSpaceMeshMeshDeformOperator
{
    char m_baseData[152];

protected:
    template <class A, class B, class C, class D, class E, class F>
    void _executeCpu(A const*, hclBuffer const&, hclBuffer const&) const;
};

template <class T>
struct BlockArray
{
    T* m_data;
    int m_size;
    int m_capacity;
};

class hclBuffer
{
    char m_data[272];
};

class hclBoneSpaceMeshMeshDeformPNTBOperator : public hclBoneSpaceMeshMeshDeformOperator
{
public:
    BlockArray<hclBoneSpaceDeformer::LocalBlockPNTB> m_localPNTBs;
    BlockArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB> m_localUnpackedPNTBs;

    void executeCpu(hclBuffer const& inputMesh, hclBuffer const& bufferOut) const;
};

// src: PC_PDB_2019 0x141eb6b80
void hclBoneSpaceMeshMeshDeformPNTBOperator::executeCpu(hclBuffer const& inputMesh, hclBuffer const& bufferOut) const
{
    TimerBuffer* __restrict tls = (TimerBuffer*)TlsGetValue(DAT_145b02f18);
    timer_begin(tls, "TtBone-Space Mesh Mesh Deform (PNTB)");

    unsigned int tangent = ((const char*)&bufferOut)[0x60];
    uint32_t normal = ((const char*)&bufferOut)[0x48];
    int component = ((const int8_t*)&bufferOut)[0x20];
    {
      unsigned int bitangent = ((const char*)&bufferOut)[0x78];
      tangent &= 1;
      normal &= 1;
      component &= 1;
      bitangent &= 1;
      component = (component << 12) + (normal << 8) + (tangent << 4) + bitangent;
    }

    if (m_localPNTBs.m_size > 0)
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPNTB,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent>(
                m_localPNTBs.m_data, inputMesh, bufferOut);
            break;
        case 4096:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPNTB,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent>(
                m_localPNTBs.m_data, inputMesh, bufferOut);
            break;
        case 0x1100:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPNTB,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent>(
                m_localPNTBs.m_data, inputMesh, bufferOut);
            break;
        case 0x1110:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPNTB,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent>(
                m_localPNTBs.m_data, inputMesh, bufferOut);
            break;
        case 0x1111u:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPNTB,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent>(
                m_localPNTBs.m_data, inputMesh, bufferOut);
            break;
        }
    }
    else
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent>(
                m_localUnpackedPNTBs.m_data, inputMesh, bufferOut);
            break;
        case 0x1000:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent>(
                m_localUnpackedPNTBs.m_data, inputMesh, bufferOut);
            break;
        case 0x1100:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent>(
                m_localUnpackedPNTBs.m_data, inputMesh, bufferOut);
            break;
        case 0x1110:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent>(
                m_localUnpackedPNTBs.m_data, inputMesh, bufferOut);
            break;
        case 0x1111u:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent>(
                m_localUnpackedPNTBs.m_data, inputMesh, bufferOut);
            break;
        }
    }

    timer_begin(tls, DAT_142c630d0);
}
}   // namespace f4m_141eb6b80
