// src/f4staging/f4blk_141f70000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f7f020
namespace f4m_141f7f020 {
struct Item
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
    uint8_t unknown01c[0x14];
    uint32_t unknown030;
};

struct Array
{
    uint8_t unknown000[0x30];
    Item** items;
};

struct Object
{
    uint8_t unknown000[0x20];
    int32_t index;
    uint8_t unknown024[0x14];
    int32_t count;
};

uint8_t* FUN_141f7f020(Object* object, uint8_t* result, Array* array)
{
    int32_t count = object->count;
    if (count > 0x400)
    {
        *result = 0;
        return result;
    }
    int64_t index = object->index;
    Item* item = array->items[index];
    if (item->unknown018 > 0x400)
    {
        *result = 0;
        return result;
    }
    if (count == 0)
    {
        *result = item->unknown030 <= 0x400;
        return result;
    }
    *result = 1;
    return result;
}
}   // namespace f4m_141f7f020

// @f4 0x141f7f070
namespace f4m_141f7f070 {
class hclBoneSpaceMeshMeshDeformOperator;

// src: RTTI (slot 8 of hclBoneSpaceMeshMeshDeformOperator's vtable, shared with 4 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141f7f070(hclBoneSpaceMeshMeshDeformOperator* object)
{
}
}   // namespace f4m_141f7f070

// @f4 0x141f7f080
namespace f4m_141f7f080 {
extern unsigned long DAT_145b02f18;   // hkMonitorStream TLS slot
extern const char DAT_142c630d0[];    // timer end marker

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

class hclVectorBuffer
{
public:
    hkVector4f* m_data;
    uint32_t m_unk08;
    uint8_t m_stride;
    uint8_t m_unk0D;
    uint16_t m_unk0E;
    uint64_t m_unk10;
};

class hclTriangleBuffer
{
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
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
    uint32_t m_currentShadowIndex;
};

class hclOperator
{
public:
    void* m_vtable;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
};

struct MethodAPPLY;
struct MethodIGNORE;
struct MethodINVERT;

class hclBoneSpaceMeshMeshDeformOperator : public hclOperator
{
public:
    // src: reasoned (values from the dispatch below)
    enum ScaleNormalBehaviour
    {
        SCALE_NORMAL_IGNORE = 0,
        SCALE_NORMAL_APPLY = 1,
        SCALE_NORMAL_INVERT = 2
    };

    unsigned int m_inputBufferIdx;
    unsigned int m_outputBufferIdx;
    hkEnum<ScaleNormalBehaviour, unsigned int> m_scaleNormalBehaviour;
    hkArray<unsigned short, hkContainerHeapAllocator> m_inputTrianglesSubset;

protected:
    void buildTriangleTransforms(const hclBuffer& inputMesh, const hkMatrix4f& ouputMeshFromWorld,
                                 hkArray<hkMatrix4f, hkContainerHeapAllocator>& triangleTransforms) const;

private:
    template <class METHOD>
    void _buildTriangleTransforms(const hclBuffer& inputMesh,
                                  hkArray<hkMatrix4f, hkContainerHeapAllocator>& triangleTransforms) const;
};

// src: PC_PDB_2019 0x141f7f080
void hclBoneSpaceMeshMeshDeformOperator::buildTriangleTransforms(const hclBuffer& inputMesh, const hkMatrix4f& ouputMeshFromWorld,
                                                                 hkArray<hkMatrix4f, hkContainerHeapAllocator>& triangleTransforms) const
{
    switch (m_scaleNormalBehaviour)
    {
    case SCALE_NORMAL_IGNORE:
        _buildTriangleTransforms<MethodIGNORE>(inputMesh, triangleTransforms);
        break;
    case SCALE_NORMAL_INVERT:
        _buildTriangleTransforms<MethodINVERT>(inputMesh, triangleTransforms);
        break;
    default:
        _buildTriangleTransforms<MethodAPPLY>(inputMesh, triangleTransforms);
        break;
    }

    hkMonitorStream& stream = *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = "TtBuild Composite Matrices";
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }

    hkMatrix4f composite;
    composite.setMulAffine(ouputMeshFromWorld, inputMesh.m_worldFromMesh);

    const hkMatrix4f* __restrict src = triangleTransforms.begin();
    hkMatrix4f* __restrict dst = triangleTransforms.begin();
    const hkUint32 numTriangles = triangleTransforms.getSize();
    for (hkUint32 i = 0; i < numTriangles; i++)
    {
        dst->setMulAffine(composite, *src);
        src++;
        dst++;
    }

    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = DAT_142c630d0;
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }
}
}   // namespace f4m_141f7f080

// @f4 0x141f7f2f0
namespace f4m_141f7f2f0 {
class hclBoneSpaceMeshMeshDeformOperator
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

// src: PC_PDB_2019 0x141f7f2f0
void hclBoneSpaceMeshMeshDeformOperator::_calculateTriangleTransform(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c,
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
}   // namespace f4m_141f7f2f0

// @f4 0x141f7f4f0
namespace f4m_141f7f4f0 {
// src: PC_PDB_2019 0x141f7f4f0
struct MethodIGNORE;

template <class Method>
void __calculateTriangleTransform(const hkVector4f&, const hkVector4f&, const hkVector4f&, hkMatrix4f&);

template <>
void __calculateTriangleTransform<MethodIGNORE>(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c,
    hkMatrix4f& matrixOut)
{
    // src: reasoned names for the centroid, radial axes, and triangle normal.
    hkVector4f centroid;
    centroid.setAdd(a, b);
    centroid.add(c);
    centroid.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());

    hkVector4f axisA;
    hkVector4f axisB;
    axisA.setSub(a, centroid);
    axisB.setSub(b, centroid);

    hkVector4f normal;
    normal.setCross(axisA, axisB);
    normal.fastNormalize3();

    matrixOut.setCols(axisA, axisB, normal, centroid);
    matrixOut.resetFourthRow();
}
}   // namespace f4m_141f7f4f0

// @f4 0x141f7f5e0
namespace f4m_141f7f5e0 {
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
template <class Method>
void __calculateTriangleTransform(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, hkMatrix4f& matrixOut)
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
    Method::scaleNormal(normal);

    matrixOut.setCols(e0, e1, normal, centroid);
    matrixOut.resetFourthRow();
}

template void __calculateTriangleTransform<MethodINVERT>(const hkVector4f&, const hkVector4f&, const hkVector4f&, hkMatrix4f&);
}   // namespace f4m_141f7f5e0

// @f4 0x141f7f760
namespace f4m_141f7f760 {
// src: PC_PDB_2019 0x141f7f760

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

class hclBoneSpaceMeshMeshDeformOperator : public hclOperator
{
public:
	enum ScaleNormalBehaviour
	{
		SCALE_NORMAL_IGNORE = 0,
		SCALE_NORMAL_APPLY = 1,
		SCALE_NORMAL_INVERT = 2
	};

	hkUint32 m_inputBufferIdx;
	hkUint32 m_outputBufferIdx;
	hkEnum<ScaleNormalBehaviour, hkUint32> m_scaleNormalBehaviour;
	hkArray<hkUint16> m_inputTrianglesSubset;

private:
	template <typename METHOD>
	void _buildTriangleTransforms(const hclBuffer& inputMesh, hkArray<hkMatrix4f>& triangleTransforms) const;
};

template <typename METHOD>
void hclBoneSpaceMeshMeshDeformOperator::_buildTriangleTransforms(const hclBuffer& inputMesh, hkArray<hkMatrix4f>& triangleTransforms) const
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

template void hclBoneSpaceMeshMeshDeformOperator::_buildTriangleTransforms<MethodAPPLY>(const hclBuffer& inputMesh, hkArray<hkMatrix4f>& triangleTransforms) const;
}   // namespace f4m_141f7f760

// @f4 0x141f7fa50
#pragma push_macro("g_vectorfConstants")
namespace f4m_141f7fa50 {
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
class hclBoneSpaceMeshMeshDeformOperator : public hclOperator {
    unsigned m_inputBufferIdx, m_outputBufferIdx, m_scaleNormalBehaviour;
    hkArray<unsigned short> m_inputTrianglesSubset;
    template <class Method>
    void _buildTriangleTransforms(const hclBuffer &inputMesh, hkArray<hkMatrix4f> &triangleTransforms) const;
};

// src: PC_PDB_2019 0x141f7fa50
template <>
void hclBoneSpaceMeshMeshDeformOperator::_buildTriangleTransforms<MethodIGNORE>(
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
}   // namespace f4m_141f7fa50
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f7fdc0
#pragma push_macro("g_vectorfConstants")
namespace f4m_141f7fdc0 {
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
class hclBoneSpaceMeshMeshDeformOperator : public hclOperator {
    unsigned m_inputBufferIdx, m_outputBufferIdx, m_scaleNormalBehaviour;
    hkArray<unsigned short> m_inputTrianglesSubset;
    template <class Method>
    void _buildTriangleTransforms(const hclBuffer &inputMesh, hkArray<hkMatrix4f> &triangleTransforms) const;
};

// src: PC_PDB_2019 0x141f7fdc0
template <>
void hclBoneSpaceMeshMeshDeformOperator::_buildTriangleTransforms<MethodINVERT>(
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
}   // namespace f4m_141f7fdc0
#pragma pop_macro("g_vectorfConstants")
