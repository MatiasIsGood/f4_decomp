// src/f4staging/f4blk_142000000_3_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142003ee0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_142003ee0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK, Common/GeometryUtilities/Mesh/hkMeshVertexBuffer.h (the members this file uses); private
// stand-ins until include/ has the types
struct hkVertexFormat
{
	enum ComponentType
	{
		TYPE_NONE = 0,
		TYPE_INT8,
		TYPE_UINT8,
		TYPE_INT16,
		TYPE_UINT16,
		TYPE_INT32,
		TYPE_UINT32,
		TYPE_UINT8_DWORD,
		TYPE_ARGB32,
		TYPE_FLOAT16,
		TYPE_FLOAT32,
		TYPE_VECTOR4,
		TYPE_LAST
	};

	enum ComponentUsage
	{
		USAGE_NONE = 0,
		USAGE_POSITION,
		USAGE_NORMAL,
		USAGE_COLOR,
		USAGE_TANGENT,
		USAGE_BINORMAL,
		USAGE_BLEND_MATRIX_INDEX,
		USAGE_BLEND_WEIGHTS,
		USAGE_BLEND_WEIGHTS_LAST_IMPLIED,
		USAGE_TEX_COORD,
		USAGE_POINT_SIZE,
		USAGE_USER,
		USAGE_LAST
	};

	enum HintFlags
	{
		FLAG_READ = 1,
		FLAG_WRITE = 2,
		FLAG_DYNAMIC = 4,
		FLAG_NOT_SHARED = 8
	};

	struct Element
	{
		hkEnum<ComponentType, hkUint8> m_dataType;
		hkUint8 m_numValues;
		hkEnum<ComponentUsage, hkUint8> m_usage;
		hkUint8 m_subUsage;
		hkFlags<HintFlags, hkUint8> m_flags;
		hkUint8 m_pad[3];
	};
};

class hkMeshVertexBuffer
{
public:
	struct LockedVertices
	{
		struct Buffer
		{
			void* m_start;
			int m_stride;
			struct hkVertexFormat::Element m_element;
		};
	};
};

// src: Havok 2013.2.0 SDK, hkMeshVertexBufferUtil.cpp
// src: PDB 1.10.155 0x142003ee0 (the function's name and its parameters)
void hkMeshVertexBufferUtil_convertFloat32ToUint8(const hkMeshVertexBuffer::LockedVertices::Buffer& srcBuffer, const hkMeshVertexBuffer::LockedVertices::Buffer& dstBuffer, int numVertices)
{
	const hkVertexFormat::Element& srcElement = srcBuffer.m_element;
	const hkVertexFormat::Element& dstElement = dstBuffer.m_element;

	const int srcStride = srcBuffer.m_stride;
	const int dstStride = dstBuffer.m_stride;

	const hkUint8* srcV = (const hkUint8*)srcBuffer.m_start;
	hkUint8* dstV = (hkUint8*)dstBuffer.m_start;

	if (srcElement.m_numValues == dstElement.m_numValues)
	{
		const int numValues = srcElement.m_numValues;
		for (int i = 0; i < numVertices; i++, dstV += dstStride, srcV += srcStride)
		{
			const hkFloat32* src = (const hkFloat32*)srcV;
			for (int j = 0; j < numValues; j++)
			{
				hkSimdReal v;
				v.load<1>(&src[j]);
				v.mul(hkSimdReal::getConstant<HK_QUADREAL_255>());
				hkInt32 dstI32;
				v.storeSaturateInt32(&dstI32);
				dstV[j] = hkUint8(dstI32);
			}
		}
		return;
	}

	if (srcElement.m_usage == hkVertexFormat::USAGE_BLEND_WEIGHTS && dstElement.m_usage == hkVertexFormat::USAGE_BLEND_WEIGHTS_LAST_IMPLIED)
	{
		if (srcElement.m_numValues != dstElement.m_numValues - 1)
		{
			return;
		}
		const int numValues = dstElement.m_numValues;
		for (int i = 0; i < numVertices; i++, dstV += dstStride, srcV += srcStride)
		{
			const hkFloat32* src = (const hkFloat32*)srcV;
			for (int j = 0; j < numValues; j++)
			{
				hkSimdReal v;
				v.load<1>(&src[j]);
				v.mul(hkSimdReal::getConstant<HK_QUADREAL_255>());
				hkInt32 dstI32;
				v.storeSaturateInt32(&dstI32);
				dstV[j] = hkUint8(dstI32);
			}
		}
		return;
	}

	if (srcElement.m_usage == hkVertexFormat::USAGE_BLEND_WEIGHTS_LAST_IMPLIED || dstElement.m_usage == hkVertexFormat::USAGE_BLEND_WEIGHTS)
	{
		if (dstElement.m_numValues != srcElement.m_numValues - 1)
		{
			return;
		}
		const int numValues = dstElement.m_numValues;
		for (int i = 0; i < numVertices; i++, dstV += dstStride, srcV += srcStride)
		{
			hkSimdReal sum;
			sum.setZero();
			const hkFloat32* src = (const hkFloat32*)srcV;
			hkInt32 dstI32;
			for (int j = 0; j < numValues; j++)
			{
				hkSimdReal v;
				v.load<1>(&src[j]);
				v.mul(hkSimdReal::getConstant<HK_QUADREAL_255>());
				sum.add(v);
				v.storeSaturateInt32(&dstI32);
				dstV[j] = hkUint8(dstI32);
			}
			(hkSimdReal::getConstant<HK_QUADREAL_255>() - sum).storeSaturateInt32(&dstI32);
			dstV[numValues] = hkUint8(dstI32);
		}
		return;
	}
}
}   // namespace f4m_142003ee0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
