// src/f4staging/f4blk_141eb0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141eb20a0
namespace f4m_141eb20a0 {
void FUN_1414b0120(void* str, const char* text) throw(); // hkStringPtr constructor
void FUN_1414b01e0(void* str, const char* text) throw(); // hkStringPtr assignment

// src: modding community (Havok base classes)
class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() : memSizeAndRefCount(0xFFFF0001) {}

    uint32_t memSizeAndRefCount; // 0x08: size and flags (low 16 bits), reference count (high 16 bits)
};

// src: modding community (hkArray)
template <class T>
struct hkArray
{
    hkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}

    T*       data;             // 0x00
    int32_t  size;             // 0x08
    uint32_t capacityAndFlags; // 0x0C
};

// src: RTTI
class hclOperator : public hkReferencedObject
{
public:
    hclOperator(uint32_t t)
    {
        FUN_1414b0120(name, NULL);
        type = t;
    }
    virtual ~hclOperator();

    uint8_t  name[8]; // 0x10, hkStringPtr
    uint32_t type;    // 0x18
};

// src: RTTI
class hclMeshMeshDeformOperator : public hclOperator
{
public:
    hclMeshMeshDeformOperator();
    hclMeshMeshDeformOperator(int copyTag);
    virtual ~hclMeshMeshDeformOperator();

    hkArray<uint16_t> inputTriangleIndices;  // 0x20
    hkArray<uint16_t> inputVertexIndices;    // 0x30
    hkArray<uint16_t> outputVertexIndices;   // 0x40
    uint8_t           unk50[0x10];
    bool              deformNormals;         // 0x60
};

// A second copy of the default constructor (the bound one is at 0x141dfc7b0); the unused tag only gives this copy a
// name of its own.
hclMeshMeshDeformOperator::hclMeshMeshDeformOperator(int copyTag) : hclOperator(5)
{
    FUN_1414b01e0(name, "Mesh Mesh Deform");
    deformNormals = false;
}
}   // namespace f4m_141eb20a0

// @f4 0x141eb2130
namespace f4m_141eb2130 {
class hclMeshMeshDeformOperator;

unsigned int FUN_141eb2130(const hclMeshMeshDeformOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141eb2130

// @f4 0x141eb2140
namespace f4m_141eb2140 {
struct Entry_141eb2140
{
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint8_t unk1C[0x30 - 0x1C];
    uint32_t unk30;
};

struct Table_141eb2140
{
    uint8_t unk00[0x30];
    Entry_141eb2140** entries;
};

struct Source_141eb2140
{
    uint8_t unk00[0x28];
    int32_t count28;
    uint8_t unk2C[0x50 - 0x2C];
    int32_t index50;
};

bool* FUN_141eb2140(Source_141eb2140* source, bool* result, Table_141eb2140* table)
{
    int32_t count = source->count28;
    if (count > 0x400)
    {
        *result = false;
        return result;
    }

    Entry_141eb2140* entry = table->entries[source->index50];
    if (entry->unk18 > 0x400)
    {
        *result = false;
        return result;
    }

    if (count == 0)
    {
        *result = entry->unk30 <= 0x400;
        return result;
    }

    *result = true;
    return result;
}
}   // namespace f4m_141eb2140

// @f4 0x141eb2190
namespace f4m_141eb2190 {
struct Context_141eb2190;

void FUN_141fb0710(Context_141eb2190* context, int index);
void FUN_141fb0540(Context_141eb2190* context, int index, int mode);
void FUN_141fb06c0(Context_141eb2190* context, int index, uint32_t item, int pass);

// src: RTTI
class hclMeshMeshDeformOperator {
public:
    uint64_t unk00, unk08, unk10, unk18;
    uint64_t unk20, unk28, unk30, unk38;
    uint16_t* ranges;
    uint64_t unk48;
    int firstIndex;
    int secondIndex;
    uint16_t rangeStart;
    uint16_t rangeEnd;
    uint32_t unk5c;
    uint8_t secondPass;

    void FUN_141eb2190(Context_141eb2190* context);
};

void hclMeshMeshDeformOperator::FUN_141eb2190(Context_141eb2190* context)
{
    FUN_141fb0710(context, firstIndex);
    FUN_141fb0540(context, firstIndex, 0);
    uint32_t count = rangeEnd - rangeStart + 1;
    for (uint32_t i = 0; i < count; i++) {
        int index = (int)i;
        if (ranges[index + 1] - ranges[index] > 0) {
            FUN_141fb06c0(context, secondIndex, index, 0);
            if (secondPass)
                FUN_141fb06c0(context, secondIndex, index, 1);
        }
    }
}
}   // namespace f4m_141eb2190

// @f4 0x141eb2260
namespace f4m_141eb2260 {
class hclMeshMeshDeformOperator;

// src: RTTI (slot 8 of hclMeshMeshDeformOperator's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141eb2260(hclMeshMeshDeformOperator* object)
{
}
}   // namespace f4m_141eb2260

// @f4 0x141eb2840
namespace f4m_141eb2840 {
class hclMeshMeshDeformOperator
{
public:
    enum ScaleNormalBehaviour
    {
        SCALE_NORMAL_IGNORE,
        SCALE_NORMAL_APPLY,
        SCALE_NORMAL_INVERT
    };

    static void _calculateTriangleTransform(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c,
                                            ScaleNormalBehaviour scaleNormalBehaviour, hkMatrix4f& matrixOut);
};

// src: PC_PDB_2019 0x141eb2840
void hclMeshMeshDeformOperator::_calculateTriangleTransform(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c,
                                                                     ScaleNormalBehaviour scaleNormalBehaviour, hkMatrix4f& matrixOut)
{
    switch (scaleNormalBehaviour)
    {
    case SCALE_NORMAL_IGNORE:
    {
        hkVector4f centroid;
        centroid.setAdd(b, a);
        centroid.add(c);
        centroid.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
        hkVector4f edge0;
        edge0.setSub(a, centroid);
        hkVector4f edge1;
        edge1.setSub(b, centroid);
        hkVector4f normal;
        normal.setCross(edge0, edge1);
        normal.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        matrixOut.setCols(edge0, edge1, normal, centroid);
        matrixOut.resetFourthRow();
        break;
    }
    case SCALE_NORMAL_APPLY:
    {
        hkVector4f centroid;
        centroid.setAdd(b, a);
        centroid.add(c);
        centroid.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
        hkVector4f edge0;
        edge0.setSub(a, centroid);
        hkVector4f edge1;
        edge1.setSub(b, centroid);
        hkVector4f normal;
        normal.setCross(edge0, edge1);
        matrixOut.setCols(edge0, edge1, normal, centroid);
        matrixOut.resetFourthRow();
        break;
    }
    case SCALE_NORMAL_INVERT:
    {
        hkVector4f centroid;
        centroid.setAdd(b, a);
        centroid.add(c);
        centroid.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
        hkVector4f edge0;
        edge0.setSub(a, centroid);
        hkVector4f edge1;
        edge1.setSub(b, centroid);
        hkVector4f normal;
        normal.setCross(edge0, edge1);
        hkSimdFloat32 invLengthSquared;
        invLengthSquared.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(normal.lengthSquared<3>());
        normal.mul(invLengthSquared);
        matrixOut.setCols(edge0, edge1, normal, centroid);
        matrixOut.resetFourthRow();
        break;
    }
    }
}
}   // namespace f4m_141eb2840

// @f4 0x141eb2a40
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141eb2a40 {
// twin propagate: copied from matched 0x141f7f4f0 (byte-identical normalised body), references renamed positionally
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141f7f4f0
// Havok hclBoneSpaceMeshMeshDeformOperatorCpu.cpp, __calculateTriangleTransform<MethodIGNORE>.
void FUN_141eb2a40(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkMatrix4f& matrixOut)
{
    hkVector4f center;
    center.setAdd(b, a);
    center.add(c);
    center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());

    hkVector4f edgeA;
    edgeA.setSub(a, center);
    hkVector4f edgeB;
    edgeB.setSub(b, center);

    hkVector4f normal;
    normal.setCross(edgeA, edgeB);
    normal.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

    hkTransformf t;
    t.setColumn<0>(edgeA);
    t.setColumn<1>(edgeB);
    t.setColumn<2>(normal);
    t.setColumn<3>(center);

    matrixOut.set(t);
}
}   // namespace f4m_141eb2a40
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141eb2b30
namespace f4m_141eb2b30 {
// Scales the triangle's normal by one over its squared length.
struct MethodINVERT {
    static void scaleNormal(hkVector4f& normal)
    {
        hkSimdFloat32 invLengthSquared;
        invLengthSquared.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(normal.lengthSquared<3>());
        normal.mul(invLengthSquared);
    }
};

// Builds the frame of a triangle: two edges from the centroid, the scaled normal, and the centroid as translation.
// src: PC_PDB_2019 0x141f7f5e0
void FUN_141eb2b30(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, hkMatrix4f& matrixOut)
{
    hkVector4f centroid;
    centroid.setAdd(b, a);
    centroid.add(c);
    centroid.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());

    hkVector4f e0;
    e0.setSub(a, centroid);
    hkVector4f e1;
    e1.setSub(b, centroid);

    hkVector4f normal;
    normal.setCross(e0, e1);
    MethodINVERT::scaleNormal(normal);

    matrixOut.setCols(e0, e1, normal, centroid);
    matrixOut.resetFourthRow();
}
}   // namespace f4m_141eb2b30

// @f4 0x141eb2cb0
namespace f4m_141eb2cb0 {
// src: PC_PDB_2019 0x141eb2cb0

extern "C" unsigned long DAT_145b02f18;
extern const char DAT_142e9c428[];   // "TtBuild Triangle Transforms"
extern const char DAT_142c630d0[];   // "Et"

class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		unsigned int m_time0;
		unsigned int m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<unsigned int>(__rdtsc());
		}
	};

	static __forceinline hkMonitorStream& __cdecl getInstance()
	{
		return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
	}

	__forceinline hkBool memoryAvailable() const
	{
		return m_end.val() < m_capacityMinus16.val();
	}

	__forceinline char* getEnd() const { return m_end.val(); }
	__forceinline void setEnd(char* p) { m_end = p; }

public:
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};

struct hclVectorBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
	hkUint32 m_flags;
};

struct hclTriangleBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
	hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject
{
public:
	hclVectorBuffer m_positions;
	hclTriangleBuffer m_triangles;
	hclVectorBuffer m_normals;
	hclVectorBuffer m_tangents;
	hclVectorBuffer m_biTangents;
	hkMatrix4f m_worldFromMesh;
	hkMatrix4f m_meshFromWorld;
	hkUint32 m_currentShadowIndex;
};

class hclOperator : public hkReferencedObject
{
public:
	const char* m_name;
	hkUint32 m_operatorID;
	hkUint32 m_type;
};

struct MethodIGNORE
{
	static __forceinline void scaleNormal(hkVector4f& normal)
	{
		normal.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
	}
};

struct MethodAPPLY
{
	static __forceinline void scaleNormal(hkVector4f& normal)
	{
	}
};

struct MethodINVERT
{
	static __forceinline void scaleNormal(hkVector4f& normal)
	{
		hkSimdReal invLengthSquared;
		invLengthSquared.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(normal.lengthSquared<3>());
		normal.mul(invLengthSquared);
	}
};

template <typename METHOD>
__forceinline void __calculateTriangleTransform(const hkVector4f& v0, const hkVector4f& v1, const hkVector4f& v2, hkMatrix4f& triangleTransform)
{
	hkVector4f centroid;
	centroid.setAdd(v0, v1);
	centroid.add(v2);
	centroid.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_3>());

	hkVector4f edge0; edge0.setSub(v0, centroid);
	hkVector4f edge1; edge1.setSub(v1, centroid);
	hkVector4f normal; normal.setCross(edge0, edge1);
	METHOD::scaleNormal(normal);
	triangleTransform.setCols(edge0, edge1, normal, centroid);
	triangleTransform.resetFourthRow();
}

class hclMeshMeshDeformOperator : public hclOperator
{
public:
	hkArray<hkUint16> m_inputTrianglesSubset;

private:
	template <typename METHOD>
	void _buildTriangleTransforms(const hclBuffer& inputMesh, hkArray<hkMatrix4f>& triangleTransforms) const;
};

template <typename METHOD>
void hclMeshMeshDeformOperator::_buildTriangleTransforms(const hclBuffer& inputMesh, hkArray<hkMatrix4f>& triangleTransforms) const
{
	{
		hkMonitorStream& mStream = hkMonitorStream::getInstance();
		if (mStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
			h->m_commandAndMonitor = DAT_142e9c428;
			h->setTime();
			mStream.setEnd(reinterpret_cast<char*>(h + 1));
		}
	}

	const hkUint32 numSubsetTriangles = m_inputTrianglesSubset.getSize();
	const hkUint16* triangles = static_cast<const hkUint16*>(inputMesh.m_triangles.m_bufferStart);
	const hkVector4f* positions = static_cast<const hkVector4f*>(inputMesh.m_positions.m_bufferStart);

	if (numSubsetTriangles)
	{
		const hkUint16* triangle = triangles + 3 * m_inputTrianglesSubset[0];
		for (hkUint32 i = 0; i < numSubsetTriangles; i++)
		{
			const hkUint16 index0 = triangle[0];
			const hkUint16 index1 = triangle[1];
			const hkUint16 index2 = triangle[2];
			const hkVector4f& v0 = positions[index0];
			const hkVector4f& v1 = positions[index1];
			const hkVector4f& v2 = positions[index2];
			__calculateTriangleTransform<METHOD>(v0, v1, v2, triangleTransforms[i]);
			triangle = (i < numSubsetTriangles - 1) ? triangles + 3 * m_inputTrianglesSubset[i + 1] : 0;
		}
	}
	else
	{
		const hkUint32 numTriangles = inputMesh.m_triangles.m_numElements;
		const hkUint16* triangle = triangles;
		for (hkUint32 i = 0; i < numTriangles; i++)
		{
			const hkVector4f& v0 = positions[*triangle++];
			const hkVector4f& v1 = positions[*triangle++];
			const hkVector4f& v2 = positions[*triangle++];
			__calculateTriangleTransform<METHOD>(v0, v1, v2, triangleTransforms[i]);
		}
	}

	{
		hkMonitorStream& mStream = hkMonitorStream::getInstance();
		if (mStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
			h->m_commandAndMonitor = DAT_142c630d0;
			h->setTime();
			mStream.setEnd(reinterpret_cast<char*>(h + 1));
		}
	}
}

template void hclMeshMeshDeformOperator::_buildTriangleTransforms<MethodAPPLY>(const hclBuffer& inputMesh, hkArray<hkMatrix4f>& triangleTransforms) const;
}   // namespace f4m_141eb2cb0

// @f4 0x141eb2fa0
#pragma push_macro("g_vectorfConstants")
namespace f4m_141eb2fa0 {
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
struct MethodIGNORE {};
class hclMeshMeshDeformOperator : public hclOperator {
    hkArray<unsigned short> m_inputTrianglesSubset;
    template <class Method>
    void _buildTriangleTransforms(const hclBuffer &inputMesh, hkArray<hkMatrix4f> &triangleTransforms) const;
};

// src: PC_PDB_2019 0x141eb2fa0
template <>
void hclMeshMeshDeformOperator::_buildTriangleTransforms<MethodIGNORE>(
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
        normal.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        frame.setCols(first, second, normal, center);
        frame.resetFourthRow();
    };
    const unsigned count = m_inputTrianglesSubset.getSize();
    if (count) {
        const unsigned short *triangle = indices + 3 * m_inputTrianglesSubset[0];
        for (unsigned i = 0; i < count; ++i) {
            const hkVector4f &a = positions[triangle[0]];
            const hkVector4f &c = positions[triangle[2]];
            buildTransform(triangleTransforms[i], a, positions[triangle[1]], c);
            triangle = i < count - 1 ? indices + 3 * m_inputTrianglesSubset[i + 1] : 0;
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
}   // namespace f4m_141eb2fa0
#pragma pop_macro("g_vectorfConstants")
