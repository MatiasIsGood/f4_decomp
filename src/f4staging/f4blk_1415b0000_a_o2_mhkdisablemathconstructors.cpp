// src/f4staging/f4blk_1415b0000_a_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1415ba650
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415ba650 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ??$processNode@USection@hkcdStaticMeshTreeBase@@UNodeContext@?$Tree@VDynamicStorage4@hkcdStaticTree@@@hkcdStaticTree@@@ShapeCastQueryScaled@hknpCompressedMeshShapeInternals@@QEBAIAEBUNodeContext@?$Tree@VDynamicStorage4@hkcdStaticTree@@@hkcdStaticTree@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Collide/Shape/Composite/Mesh/Compressed/hknpCompressedMeshShape.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hknpSparseCompactMap;
template<class T0, class T1, int V2, int V3> struct hkcdStaticMeshTreeCommonConfig;
namespace hkcdStaticTree {
	template<class T0> struct DynamicStorage;
}
namespace hkcdStaticTree {
	template<class T0> class Tree;
}
template<class T0, class T1> struct hkcdStaticMeshTree;
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0> class hkRelArray;
struct hkAabb16;
class hkBitField;
class hkRefCountedProperties;
struct hkcdFourAabb;
struct hkcdRay;
struct hkcdSimdTree;
struct hkcdStaticMeshTreeBase;
namespace hkcdStaticTree {
	struct Codec3Axis;
}
namespace hkcdStaticTree {
	struct Codec3Axis4;
}
namespace hkcdStaticTree {
	struct Codec3Axis5;
}
namespace hkcdStaticTree {
	class DynamicStorage4;
}
namespace hkcdStaticTree {
	class DynamicStorage5;
}
class hkcdVertex;
class hknpBody;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpClosestPointsQuery;
struct hknpCollisionDispatchType;
class hknpCollisionFilter;
struct hknpCollisionFlags;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCompositeShape;
class hknpCompressedMeshShape;
struct hknpCompressedMeshShapeData;
struct hknpCompressedMeshShapeInternals;
struct hknpCompressedMeshShapeTree;
struct hknpCompressedMeshShapeTreeDataRun;
struct hknpCompressedMeshShapeTreeDataRunData;
class hknpConvexPolytopeShape;
class hknpConvexShape;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeKeyMask;
struct hknpShapeKeyPath;
struct hknpShapeQueryInfo;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hkcdRay
{
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;
};
namespace hkcdStaticTree {
	struct Codec3Axis
	{
		unsigned char m_xyz[3];
	};
}
namespace hkcdStaticTree {
	struct Codec3Axis5 : public hkcdStaticTree::Codec3Axis
	{
		unsigned char m_hiData;
		unsigned char m_loData;
	};
}
namespace hkcdStaticTree {
	template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis5>
	{
		hkArray<hkcdStaticTree::Codec3Axis5,hkContainerHeapAllocator> m_nodes;
	};
}
namespace hkcdStaticTree {
	class DynamicStorage5 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>
	{
	public:
	};
}
namespace hkcdStaticTree {
	template<> class Tree<hkcdStaticTree::DynamicStorage5> : public hkcdStaticTree::DynamicStorage5
	{
	public:
		hkAabb m_domain;
	};
}
struct hknpCompressedMeshShapeTreeDataRunData
{
	unsigned short m_data;
};
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters;
	struct Primitive;
	struct Section;
	template<class T0> struct PrimitiveDataRunBase
	{
		T0 m_value;
		unsigned char m_index;
		unsigned char m_count;
	};
	struct CodecParameters
	{
		hkVector4f m_origin;
		hkVector4f m_scale;
	};
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	unsigned int m_maxKeyValue;
	hkArray<hkcdStaticMeshTreeBase::Section,hkContainerHeapAllocator> m_sections;
	hkArray<hkcdStaticMeshTreeBase::Primitive,hkContainerHeapAllocator> m_primitives;
	hkArray<unsigned short,hkContainerHeapAllocator> m_sharedVerticesIndex;
};
template<> struct hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>
{
};
struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>
{
};
template<> struct hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun> : public hkcdStaticMeshTreeBase
{
	struct BaseUnaryQuery;
	struct Decoder;
	struct Decoder
	{
		hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;
		hkcdStaticMeshTreeBase::CodecParameters m_packedParms;
		const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const hkcdStaticMeshTreeBase::Primitive* m_primitives;
		const unsigned int* m_packedVertices;
		const unsigned __int64* __restrict m_sharedVertices;
		const unsigned short* m_sharedVerticesIndex;
		int m_firstSharedIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_sectionIndex;
		int m_nodeSectionIndex;
	};
	struct BaseUnaryQuery
	{
		hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21u>,hknpCompressedMeshShapeTreeDataRun>::Decoder m_decoder;
	};
	hkArray<unsigned int,hkContainerHeapAllocator> m_packedVertices;
	hkArray<unsigned __int64,hkContainerHeapAllocator> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun,hkContainerHeapAllocator> m_primitiveDataRuns;
};
namespace hkcdStaticTree {
	struct Codec3Axis4 : public hkcdStaticTree::Codec3Axis
	{
		unsigned char m_data;
	};
}
namespace hkcdStaticTree {
	template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis4>
	{
		hkArray<hkcdStaticTree::Codec3Axis4,hkContainerHeapAllocator> m_nodes;
	};
}
namespace hkcdStaticTree {
	class DynamicStorage4 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>
	{
	public:
	};
}
namespace hkcdStaticTree {
	template<> class Tree<hkcdStaticTree::DynamicStorage4> : public hkcdStaticTree::DynamicStorage4
	{
	public:
		struct NodeContext;
		struct Slot;
		struct Slot
		{
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::Slot
		{
			const hkcdStaticTree::Codec3Axis4* m_node;
		};
		hkAabb m_domain;
	};
}
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
	hkArray<unsigned int,hkContainerHeapAllocator> m_words;
	int m_numBits;
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	unsigned char m_numShapeKeyBits;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
template<> class hknpSparseCompactMap<unsigned short>
{
public:
	unsigned int m_secondaryKeyMask;
	uint32_t m_sencondaryKeyBits;
	hkArray<unsigned short,hkContainerHeapAllocator> m_primaryKeyToIndex;
	hkArray<unsigned short,hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};
class hknpCompositeShape : public hknpShape
{
public:
	hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
	unsigned int m_shapeTagCodecInfo;
};
class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
	hkBitField m_quadIsFlat;
	hknpCompressedMeshShapeData* m_data;
	hkBitField m_triangleIsInterior;
	int m_numTriangles;
	int m_numConvexShapes;
};
struct hknpCompressedMeshShapeInternals : public hknpCompressedMeshShape
{
	struct BaseUnaryQuery;
	struct KeyMask;
	struct ShapeCastQueryBase;
	struct ShapeCastQueryScaled;
	struct BaseUnaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery
	{
		int m_bitsShift;
		const hknpCompressedMeshShapeInternals::KeyMask* m_mask;
	};
	struct ShapeCastQueryBase : public hknpCompressedMeshShapeInternals::BaseUnaryQuery
	{
		hkTransformf m_queryToMesh;
		hknpCollisionQueryContext* m_queryContext;
		const hknpShapeCastQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpQueryFilterData* __restrict m_targetShapeFilterData;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpCompositeShape* m_targetShape;
		char m_queryAndTargetSwapped;
		hknpCollisionQueryCollector* m_collector;
		hknpCollisionQueryCollector* __restrict m_startCollector;
	};
	struct ShapeCastQueryScaled : public hknpCompressedMeshShapeInternals::ShapeCastQueryBase
	{
		unsigned int FUN_1415ba650(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& node) const;
		hkcdRay m_ray;
		hkVector4f m_halfExtent;
		hkTransformf m_targetToWorldWithScale;
		int m_selectResult;
	};
};
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};
namespace hkAabbUtil {
	void calcAabb(hkTransformf const & BvToWorld, hkAabb const & aabb, hkAabb & aabbOut);
}
unsigned int hknpCompressedMeshShapeInternals::ShapeCastQueryScaled::FUN_1415ba650(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& node) const
{
	hkSimdFloat32 fraction;
	fraction = m_collector->m_earlyOutThreshold;
	hkAabb targetAabbWs;
	hkAabbUtil::calcAabb(m_targetToWorldWithScale, node.m_aabb, targetAabbWs);
	int hit;
	hit = 0;
	int zero = 0;
	hkAabb extAabb;
	extAabb.m_min.setSub(targetAabbWs.m_min, m_halfExtent);
	extAabb.m_max.setAdd(targetAabbWs.m_max, m_halfExtent);
	hkVector4f d0;
	d0.setSub(extAabb.m_min, m_ray.m_origin);
	hkVector4f d1 = extAabb.m_max;
	d1.setSub(d1, m_ray.m_origin);
	hkVector4f t0 = d0;
	t0.setMul(t0, m_ray.m_invDirection);
	hkVector4f t1 = d1;
	t1.setMul(t1, m_ray.m_invDirection);
	hkVector4f tmin;
	tmin.setMin(t0, t1);
	hkVector4f tmax;
	tmax.setMax(t0, t1);
	hkSimdFloat32 entry = tmin.horizontalMax<3>();
	entry.setMax(entry, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
	hkSimdFloat32 exit = tmax.horizontalMin<3>();
	hkSimdFloat32 limit = fraction;
	exit.setMin(exit, limit);
	if (entry.isLessEqual(exit))
	{
		hit = 1;
	}
	return entry.isLessEqual(exit);
}
}   // namespace f4m_1415ba650
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415baca0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415baca0 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout

// target: ??$processNode@USection@hkcdStaticMeshTreeBase@@UNodeContext@?$Tree@VDynamicStorage4@hkcdStaticTree@@@hkcdStaticTree@@@ShapeCastQueryScaled@hknpCompressedMeshShapeInternals@@QEBAIAEBUNodeContext@?$Tree@VDynamicStorage4@hkcdStaticTree@@@hkcdStaticTree@@@Z

// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP

// source: Havok/Physics/Physics/Collide/Shape/Composite/Mesh/Compressed/hknpCompressedMeshShape.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS

#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built

#endif


template<class T0> class hknpSparseCompactMap;

template<class T0, class T1, int V2, int V3> struct hkcdStaticMeshTreeCommonConfig;

namespace hkcdStaticTree {

	template<class T0> struct DynamicStorage;

}

namespace hkcdStaticTree {

	template<class T0> class Tree;

}

template<class T0, class T1> struct hkcdStaticMeshTree;

template<class T0> struct hkBitFieldStorage;

template<class T0> class hkBitFieldBase;

template<class T0> class hkRelArray;

struct hkAabb16;

class hkBitField;

class hkRefCountedProperties;

struct hkcdFourAabb;

struct hkcdRay;

struct hkcdSimdTree;

struct hkcdStaticMeshTreeBase;

namespace hkcdStaticTree {

	struct Codec3Axis;

}

namespace hkcdStaticTree {

	struct Codec3Axis4;

}

namespace hkcdStaticTree {

	struct Codec3Axis5;

}

namespace hkcdStaticTree {

	class DynamicStorage4;

}

namespace hkcdStaticTree {

	class DynamicStorage5;

}

class hkcdVertex;

class hknpBody;

struct hknpBodyId;

struct hknpBodyIdBaseDiscriminant;

struct hknpBodyQualityId;

struct hknpBodyQualityIdBaseDiscriminant;

struct hknpClosestPointsQuery;

struct hknpCollisionDispatchType;

class hknpCollisionFilter;

struct hknpCollisionFlags;

struct hknpCollisionQuery;

class hknpCollisionQueryCollector;

struct hknpCollisionQueryContext;

class hknpCollisionQueryDispatcherBase;

class hknpCompositeShape;

class hknpCompressedMeshShape;

struct hknpCompressedMeshShapeData;

struct hknpCompressedMeshShapeInternals;

struct hknpCompressedMeshShapeTree;

struct hknpCompressedMeshShapeTreeDataRun;

struct hknpCompressedMeshShapeTreeDataRunData;

class hknpConvexPolytopeShape;

class hknpConvexShape;

struct hknpMaterialId;

struct hknpMaterialIdBaseDiscriminant;

struct hknpMotionId;

struct hknpMotionIdBaseDiscriminant;

struct hknpQueryFilterData;

class hknpShape;

struct hknpShapeCastQuery;

struct hknpShapeKeyMask;

struct hknpShapeKeyPath;

struct hknpShapeQueryInfo;

class hknpShapeTagCodec;

class hknpTriangleShape;

struct hkcdRay

{

	hkVector4f m_origin;

	hkVector4f m_direction;

	hkVector4f m_invDirection;

};

namespace hkcdStaticTree {

	struct Codec3Axis

	{

		unsigned char m_xyz[3];

	};

}

namespace hkcdStaticTree {

	struct Codec3Axis5 : public hkcdStaticTree::Codec3Axis

	{

		unsigned char m_hiData;

		unsigned char m_loData;

	};

}

namespace hkcdStaticTree {

	template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis5>

	{

		hkArray<hkcdStaticTree::Codec3Axis5,hkContainerHeapAllocator> m_nodes;

	};

}

namespace hkcdStaticTree {

	class DynamicStorage5 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>

	{

	public:

	};

}

namespace hkcdStaticTree {

	template<> class Tree<hkcdStaticTree::DynamicStorage5> : public hkcdStaticTree::DynamicStorage5
	{
	public:
		struct Slot { hkAabb m_aabb; hkPadSpu<int> m_index; };
		struct NodeContext : Slot { const hkcdStaticTree::Codec3Axis5* m_node; };
		hkAabb m_domain;
	};

}

struct hknpCompressedMeshShapeTreeDataRunData

{

	unsigned short m_data;

};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>

{

	struct CodecParameters;

	struct Primitive;

	struct Section;

	template<class T0> struct PrimitiveDataRunBase

	{

		T0 m_value;

		unsigned char m_index;

		unsigned char m_count;

	};

	struct CodecParameters

	{

		hkVector4f m_origin;

		hkVector4f m_scale;

	};

	int m_numPrimitiveKeys;

	int m_bitsPerKey;

	unsigned int m_maxKeyValue;

	hkArray<hkcdStaticMeshTreeBase::Section,hkContainerHeapAllocator> m_sections;

	hkArray<hkcdStaticMeshTreeBase::Primitive,hkContainerHeapAllocator> m_primitives;

	hkArray<unsigned short,hkContainerHeapAllocator> m_sharedVerticesIndex;

};

template<> struct hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>

{

};

struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>

{

};

template<> struct hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun> : public hkcdStaticMeshTreeBase

{

	struct BaseUnaryQuery;

	struct Decoder;

	struct Decoder

	{

		hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;

		hkcdStaticMeshTreeBase::CodecParameters m_packedParms;

		const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>* m_mesh;

		const hkcdStaticMeshTreeBase::Section* m_section;

		const hkcdStaticMeshTreeBase::Primitive* m_primitives;

		const unsigned int* m_packedVertices;

		const unsigned __int64* __restrict m_sharedVertices;

		const unsigned short* m_sharedVerticesIndex;

		int m_firstSharedIndex;

		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;

		int m_sectionIndex;

		int m_nodeSectionIndex;

	};

	struct BaseUnaryQuery

	{

		hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21u>,hknpCompressedMeshShapeTreeDataRun>::Decoder m_decoder;

	};

	hkArray<unsigned int,hkContainerHeapAllocator> m_packedVertices;

	hkArray<unsigned __int64,hkContainerHeapAllocator> m_sharedVertices;

	hkArray<hknpCompressedMeshShapeTreeDataRun,hkContainerHeapAllocator> m_primitiveDataRuns;

};

namespace hkcdStaticTree {

	struct Codec3Axis4 : public hkcdStaticTree::Codec3Axis

	{

		unsigned char m_data;

	};

}

namespace hkcdStaticTree {

	template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis4>

	{

		hkArray<hkcdStaticTree::Codec3Axis4,hkContainerHeapAllocator> m_nodes;

	};

}

namespace hkcdStaticTree {

	class DynamicStorage4 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>

	{

	public:

	};

}

namespace hkcdStaticTree {

	template<> class Tree<hkcdStaticTree::DynamicStorage4> : public hkcdStaticTree::DynamicStorage4

	{

	public:

		struct NodeContext;

		struct Slot;

		struct Slot

		{

			hkAabb m_aabb;

			hkPadSpu<int> m_index;

		};

		struct NodeContext : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::Slot

		{

			const hkcdStaticTree::Codec3Axis4* m_node;

		};

		hkAabb m_domain;

	};

}

template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >

{

	hkArray<unsigned int,hkContainerHeapAllocator> m_words;

	int m_numBits;

};

template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >

{

public:

	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;

};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >

{

public:

};

struct hknpCollisionDispatchType

{

	enum Enum {};

};

class hknpShape : public hkReferencedObject

{

public:

	enum FlagsEnum {};

	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;

	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;

	unsigned char m_numShapeKeyBits;

	float m_convexRadius;

	unsigned __int64 m_userData;

	hkRefCountedProperties* m_properties;

	unsigned char pad_0028[0x8];

};

template<> class hknpSparseCompactMap<unsigned short>

{

public:

	unsigned int m_secondaryKeyMask;

	uint32_t m_sencondaryKeyBits;

	hkArray<unsigned short,hkContainerHeapAllocator> m_primaryKeyToIndex;

	hkArray<unsigned short,hkContainerHeapAllocator> m_valueAndSecondaryKeys;

};

class hknpCompositeShape : public hknpShape

{

public:

	hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;

	unsigned int m_shapeTagCodecInfo;

};

class hknpCompressedMeshShape : public hknpCompositeShape

{

public:

	hkBitField m_quadIsFlat;

	hknpCompressedMeshShapeData* m_data;

	hkBitField m_triangleIsInterior;

	int m_numTriangles;

	int m_numConvexShapes;

};

struct hknpCompressedMeshShapeInternals : public hknpCompressedMeshShape

{

	struct BaseUnaryQuery;

	struct KeyMask;

	struct ShapeCastQueryBase;

	struct ShapeCastQueryScaled;

	struct BaseUnaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery

	{

		int m_bitsShift;

		const hknpCompressedMeshShapeInternals::KeyMask* m_mask;

	};

	struct ShapeCastQueryBase : public hknpCompressedMeshShapeInternals::BaseUnaryQuery

	{

		hkTransformf m_queryToMesh;

		hknpCollisionQueryContext* m_queryContext;

		const hknpShapeCastQuery* m_query;

		const hknpShapeQueryInfo* m_queryShapeInfo;

		const hknpQueryFilterData* __restrict m_targetShapeFilterData;

		const hknpShapeTagCodec* m_targetShapeTagCodec;

		const hknpShapeQueryInfo* m_targetShapeInfo;

		const hknpCompositeShape* m_targetShape;

		char m_queryAndTargetSwapped;

		hknpCollisionQueryCollector* m_collector;

		hknpCollisionQueryCollector* __restrict m_startCollector;

	};

	struct ShapeCastQueryScaled : public hknpCompressedMeshShapeInternals::ShapeCastQueryBase

	{

		template<class T0, class T1> unsigned int processNode(const T1& node) const;

		hkcdRay m_ray;

		hkVector4f m_halfExtent;

		hkTransformf m_targetToWorldWithScale;

		int m_selectResult;

	};

};

class hknpCollisionQueryCollector : public hkBaseObject

{

public:

	int m_hints;

	hkSimdFloat32 m_earlyOutThreshold;

};

namespace hkAabbUtil {

	void calcAabb(hkTransformf const & BvToWorld, hkAabb const & aabb, hkAabb & aabbOut);

}

template<> unsigned int hknpCompressedMeshShapeInternals::ShapeCastQueryScaled::processNode<hknpCompressedMeshShapeTree, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext>(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& node) const

{

	hkSimdFloat32 fraction;

	fraction = m_collector->m_earlyOutThreshold;

	hkAabb targetAabbWs;

	hkAabbUtil::calcAabb(m_targetToWorldWithScale, node.m_aabb, targetAabbWs);

	int hit;

	hit = 0;

	int zero = 0;

	hkAabb extAabb;

	extAabb.m_min.setSub(targetAabbWs.m_min, m_halfExtent);

	extAabb.m_max.setAdd(targetAabbWs.m_max, m_halfExtent);

	hkVector4f d0;

	d0.setSub(extAabb.m_min, m_ray.m_origin);

	hkVector4f d1 = extAabb.m_max;

	d1.setSub(d1, m_ray.m_origin);

	hkVector4f t0 = d0;

	t0.setMul(t0, m_ray.m_invDirection);

	hkVector4f t1 = d1;

	t1.setMul(t1, m_ray.m_invDirection);

	hkVector4f tmin;

	tmin.setMin(t0, t1);

	hkVector4f tmax;

	tmax.setMax(t0, t1);

	hkSimdFloat32 entry = tmin.horizontalMax<3>();

	entry.setMax(entry, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

	hkSimdFloat32 exit = tmax.horizontalMin<3>();

	hkSimdFloat32 limit = fraction;

	exit.setMin(exit, limit);

	if (entry.isLessEqual(exit))

	{

		hit = 1;

	}

	return entry.isLessEqual(exit);

}
}   // namespace f4m_1415baca0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
