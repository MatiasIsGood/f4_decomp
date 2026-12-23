// src/f4staging/f4blk_141900000_0_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141900110
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141900110 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 layouts. The local Havok helpers are inlined as in the SDK.
typedef hkUint32 hknpShapeKey;
typedef hkUint16 hknpShapeTag;

class hkcdVertex : public hkVector4f
{
};

template <typename T>
struct hkRelArray
{
	hkUint16 m_size;    // 0x00
	hkUint16 m_offset;  // 0x02

	T* begin() { return reinterpret_cast<T*>( reinterpret_cast<char*>( this ) + m_offset ); }
	const T* begin() const { return reinterpret_cast<const T*>( reinterpret_cast<const char*>( this ) + m_offset ); }
	int getSize() const { return m_size; }
};

struct hknpShapeCollector;
class hknpConvexShape;

class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum
	{
		IS_CONVEX_SHAPE = 1 << 0,
		IS_QUAD = 1 << 12
	};

	// Slots between hkReferencedObject and getLeafShapes are unused here.
	virtual void vf20();
	virtual void vf28();
	virtual void vf30();
	virtual void vf38();
	virtual void vf40();
	virtual void vf48();
	virtual void vf50();
	virtual void vf58();
	virtual void vf60();
	virtual void vf68();
	virtual void vf70();
	virtual void vf78();
	virtual void vf80();
	virtual void vf88();
	virtual void vf90();
	virtual void vf98();
	virtual void vfA0();
	virtual void getLeafShapes( hknpShapeKey* keys, int numKeys, hknpShapeCollector* collector ) const;

	const hknpConvexShape* asConvexShape() const { return ( m_flags & IS_CONVEX_SHAPE ) ? reinterpret_cast<const hknpConvexShape*>( this ) : nullptr; }

	hkUint16 m_flags;               // 0x10
	hkUint8 m_numShapeKeyBits;      // 0x12
	hkUint8 m_dispatchType;         // 0x13
	hkReal m_convexRadius;          // 0x14
	hkUint64 m_userData;            // 0x18
	hkUint64 m_properties;          // 0x20
	hkUint64 m_unk28;               // 0x28
};

class hknpConvexShape : public hknpShape
{
public:
	hkRelArray<hkcdVertex> m_vertices;  // 0x30
	hkUint32 m_unk34;                   // 0x34
	hkUint64 m_unk38;                   // 0x38

	const hkcdVertex* getVertices() const { return m_vertices.begin(); }
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
	hkRelArray<hkVector4f> m_planes;  // 0x40
	hkUint32 m_unk44;                 // 0x44
	hkUint64 m_unk48;                 // 0x48
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
	__forceinline void setVertices( hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter d )
	{
		hkVector4f* vertices = m_vertices.begin();
		hkVector4f* planes = m_planes.begin();

		hkVector4f ab; ab.setSub( b, a );
		hkVector4f ac; ac.setSub( c, a );
		hkVector4f plane; plane.setCross( ab, ac );
		const hkSimdFloat32 distance = a.dot<3>( plane );
		const hkSimdFloat32 invLength = plane.lengthInverse<3>();
		plane.setW( -distance );
		plane.mul( invLength );

		vertices[0] = a;
		vertices[1] = b;
		vertices[2] = c;
		vertices[3] = d;
		vertices[0].setInt24W( 0 );
		vertices[1].setInt24W( 1 );
		vertices[2].setInt24W( 2 );
		vertices[3].setInt24W( 3 );

		planes[0] = plane;
		planes[1].setNeg<4>( plane );
		planes[2] = plane;
		planes[3] = plane;
	}
};

struct hknpShapeKeyPath
{
	hknpShapeKey m_key;  // 0x00
	int m_size;          // 0x04

	void reset()
	{
		m_key = hknpShapeKey( -1 );
		m_size = 0;
	}
};

struct hknpShapeTagPathEntry
{
	const hknpShape* m_parentShape;  // 0x00
	hknpShapeKey m_shapeKey;         // 0x08
	hknpShapeTag m_shapeTag;         // 0x0c
	hkUint16 m_unk0E;                // 0x0e
	hkUint64 m_unk10;                // 0x10
	hkUint64 m_unk18;                // 0x18
};

template <typename T, unsigned int N>
struct hkFixedInplaceArray
{
	T m_data[N];
	int m_size;

	void clear() { m_size = 0; }
};

struct hknpShapeCollector
{
	enum Flags
	{
		IS_TRANSLATION_ZERO = 1 << 0,
		IS_ROTATION_IDENTITY = 1 << 2,
		IS_LEAF = 1 << 3,
		IS_TRIANGLE = 1 << 4
	};

	__forceinline void reset( const hkTransformf& bodyToWorld )
	{
		m_shapeOut = nullptr;
		m_parentShape = nullptr;
		m_parentShapeKeyPath.reset();
		m_transformOut = bodyToWorld;
		m_shapeTagPath.clear();
		m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
		m_flags = IS_LEAF;
		if ( bodyToWorld.getRotation().isApproximatelyEqualSimd( hkMatrix3f::getIdentity(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() ) )
		{
			m_flags |= IS_ROTATION_IDENTITY;
			if ( bodyToWorld.getTranslation().allEqual<3>( hkVector4f::getZero(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() ) )
			{
				m_flags |= IS_TRANSLATION_ZERO;
			}
		}
		for ( unsigned int i = 0; i < 10; i++ )
		{
			m_shapeTags[i] = hknpShapeTag( -1 );
		}
	}

	__forceinline void prepareShape()
	{
		if ( m_flags & IS_TRIANGLE )
		{
			hknpTriangleShape* triangle = m_triangleShapePrototype;
			const hkUint16 flags = m_trianglesFlags[0];
			triangle->setVertices( m_vertices[0], m_vertices[1], m_vertices[2], m_vertices[3] );
			triangle->m_convexRadius = m_convexRadius;
			triangle->m_flags = flags;
			triangle->m_userData = m_parentShape->m_userData;
			if ( !( flags & hknpShape::IS_QUAD ) )
			{
				hkVector4f* vertices = triangle->m_vertices.begin();
				vertices[3] = vertices[0];
			}
			m_shapeOut = triangle;
		}
		m_shapeTagOut = m_shapeTags[0];
	}

	hkTransformf m_transformOut;                                    // 0x000
	hkVector4f m_scaleOut;                                          // 0x040
	hkUint32 m_flags;                                               // 0x050
	const hknpShape* m_shapeOut;                                    // 0x058
	hknpShapeTag m_shapeTagOut;                                     // 0x060
	hknpTriangleShape* m_triangleShapePrototype;                    // 0x068
	const hknpShape* m_parentShape;                                 // 0x070
	hknpShapeKeyPath m_parentShapeKeyPath;                          // 0x078
	hkFixedInplaceArray<hknpShapeTagPathEntry, 8> m_shapeTagPath;   // 0x080
	hkVector4f m_vertices[40];                                      // 0x190
	hknpShapeTag m_shapeTags[10];                                   // 0x410
	hkUint16 m_trianglesFlags[10];                                  // 0x424
	hkReal m_convexRadius;                                          // 0x438
	hkUint8 m_shapeBuffer[2048];                                    // 0x440
	int m_debugNumShapesStored;                                     // 0xc40
};

struct hknpManifoldCollisionCache
{
	hknpShapeKey m_shapeKey;  // 0x00
	hkUint32 m_unk04;         // 0x04

	hknpShapeKey getShapeKey() const { return m_shapeKey; }
};

struct hknpManifold
{
	int m_numPoints;                                  // 0x00
	hkReal m_minimumDistance;                         // 0x04
	hkUint64 m_unk08;                                 // 0x08
	hkVector4f m_normal;                              // 0x10
	hkVector4f m_weldNormal;                          // 0x20
	hkReal m_distances[4];                            // 0x30
	hkVector4f m_positions[4];                        // 0x40
	hkVector4f m_gskPosition;                         // 0x80
	hkUint8 m_manifoldType;                           // 0x90
	hkUint8 m_useIncreasedIterations;                 // 0x91
	hkUint8 m_isNewSurface;                           // 0x92
	hkUint8 m_isNewManifold;                          // 0x93
	int m_numVerticesOfQuad;                          // 0x94
	const void* m_materialB;                          // 0x98
	hkUint32 m_shapeKeyA;                             // 0xa0
	hkUint32 m_shapeKeyB;                             // 0xa4
	hknpManifoldCollisionCache* m_collisionCache;     // 0xa8
	hknpManifoldCollisionCache* m_collisionCacheInMainMemory;  // 0xb0
	hkUint64 m_unkB8;                                 // 0xb8
	hkVector4f m_comAOffset;                          // 0xc0
	hkVector4f m_comBOffset;                          // 0xd0
	hkVector4f m_invInertiaAndMassFactorA;            // 0xe0
	hkVector4f m_invInertiaAndMassFactorB;            // 0xf0
};

class hknpBody
{
public:
	const hkTransformf& getTransform() const { return m_transform; }

	hkTransformf m_transform;          // 0x00
	hkUint32 m_flags;                  // 0x40
	hkUint32 m_collisionFilterInfo;    // 0x44
	const hknpShape* m_shape;          // 0x48
};

class hknpBodyQuality;
class hknpMotion;
class hknpMaterial;

struct hknpCdBodyBase
{
	const hknpBody* m_body;        // 0x00
	const hknpBodyQuality* m_quality;         // 0x08
	const hknpMotion* m_motion;          // 0x10
	const hknpShape* m_rootShape;  // 0x18
	const hknpMaterial* m_material;        // 0x20
	hkUint32 m_shapeKey;           // 0x28
};

struct hkcdWeldingUtil
{
	struct Config
	{
		hkReal m_radiusA;    // 0x00
		hkReal m_tolerance;  // 0x04
	};
};

inline hkUint32 hkRealToOrderedUint( const hkReal& in )
{
	hkInt32 i = *reinterpret_cast<const hkInt32*>( &in );
	return ( hkUint32( i >> 31 ) | hkUint32( 0x80000000 ) ) ^ hkUint32( i );
}

struct hknpWeldingUtil : public hkcdWeldingUtil
{
	struct ManifoldData
	{
		hkVector4f m_triangleNormal;  // 0x00
		hkVector4f m_normal;          // 0x10
		hkVector4f m_gskPosition;     // 0x20
		union
		{
			hkReal m_real;
			hkUint32 m_ordered;
		} m_distance;                 // 0x30
		hkUint8 m_dimB;               // 0x34
		hkBool m_isTriangleOrQuad;    // 0x35
		hknpManifold* m_manifold;     // 0x38
		hkUint16 m_weldedBy;          // 0x40
	};

	static void neighborWeldConvex( const hkcdWeldingUtil::Config& config, const hknpCdBodyBase& cdBodyB, hknpManifold* manifolds,
		ManifoldData* extraDatas, int manifoldStriding, int numManifolds, hknpShapeCollector* leafShapeCollector );
};

namespace hkAlgorithm
{
	template <typename T>
	class less
	{
	public:
		bool operator() ( const T& a, const T& b ) const { return a.m_distance.m_ordered < b.m_distance.m_ordered; }
	};

	template <typename T, typename L>
	void quickSortRecursive( T* pArr, int d, int h, L cmpLess );

	template <typename T, typename L>
	__forceinline void quickSort( T* pArr, int numElements, L cmpLess )
	{
		if ( numElements > 1 )
		{
			quickSortRecursive( pArr, 0, numElements - 1, cmpLess );
		}
	}

	template <typename T>
	inline void quickSort( T* pArr, int numElements )
	{
		quickSort( pArr, numElements, less<T>() );
	}
}

// src: PC_PDB_2019 0x141900110
void hknpWeldingUtil::neighborWeldConvex( const hkcdWeldingUtil::Config& config, const hknpCdBodyBase& cdBodyB, hknpManifold* manifolds,
	ManifoldData* __restrict extraDatas, int manifoldStriding, int numManifolds, hknpShapeCollector* __restrict leafShapeCollector )
{
	const hknpShape* compositeShape = cdBodyB.m_body->m_shape;
	{
		hknpManifold* manifold = manifolds;
		for ( int i = 0; i < numManifolds; i++ )
		{
			ManifoldData& md = extraDatas[i];
			md.m_distance.m_ordered = hkRealToOrderedUint( md.m_distance.m_real );
			md.m_manifold = manifold;
			md.m_weldedBy = hkUint16( 0x8000 | i );
			manifold = hkAddByteOffset( manifold, manifoldStriding );
		}
	}

	hkAlgorithm::quickSort( extraDatas, numManifolds );

	hkSimdReal tolerance; tolerance.setFromFloat( config.m_tolerance );

	for ( int i = 0; i < numManifolds - 1; i++ )
	{
		ManifoldData& manifoldA = extraDatas[i];
		hkVector4 planeA = manifoldA.m_normal;
		hkVector4 positionA = manifoldA.m_gskPosition;
		hkSimdReal planeOffset = positionA.dot<3>( planeA ) + tolerance;
		for ( int j = i + 1; j < numManifolds; j++ )
		{
			ManifoldData& manifold = extraDatas[j];
			if ( manifold.m_weldedBy < i )
			{
				continue;
			}
			hkVector4 positionB = manifold.m_gskPosition;
			if ( positionB.dot<3>( planeA ) > planeOffset )
			{
				continue;
			}
			hknpShapeKey leafKey = manifold.m_manifold->m_collisionCache->getShapeKey();
			manifold.m_weldedBy = hkUint16( i );
			leafShapeCollector->reset( cdBodyB.m_body->getTransform() );
			compositeShape->getLeafShapes( &leafKey, 1, leafShapeCollector );
			leafShapeCollector->prepareShape();
			const hknpConvexShape* __restrict cvx = leafShapeCollector->m_shapeOut->asConvexShape();

			// Q14: Bind the neighbor normal by reference before comparing A to B.
			const hkVector4& normalB = manifold.m_normal;
			if ( manifoldA.m_normal.distanceToSquared( normalB ) < hkSimdReal::fromFloat( 0.02f ) )
			{
				continue;
			}

			const hkTransformf& transform = leafShapeCollector->m_transformOut;
			// Q14: Share the rotation and subtract the translation from each point
			// before rotating the two normals in A, B order.
			const hkMatrix3f& rotation = transform.getRotation();
			hkVector4 offsetA = positionA; offsetA.sub( transform.getTranslation() );
			hkVector4 pointAinB; pointAinB._setRotatedInverseDir( rotation, offsetA );
			hkVector4 offsetB = positionB; offsetB.sub( transform.getTranslation() );
			hkVector4 pointBinB; pointBinB._setRotatedInverseDir( rotation, offsetB );
			hkVector4 normalAInB; normalAInB._setRotatedInverseDir( rotation, manifoldA.m_normal );
			hkVector4 normalBinB; normalBinB._setRotatedInverseDir( rotation, normalB );

			const hkcdVertex* vertices = cvx->getVertices();
			const int numVertices = cvx->m_vertices.getSize();
			hkVector4 orth;
			hkVector4 bestPoint;
			// Q14: Initialize the current normal together with its declaration.
			hkVector4 bestNormal = normalBinB;
			orth.setNeg<4>( normalBinB );
			orth.subMul( normalAInB, orth.dot<3>( normalAInB ) );
			orth.normalize<3>();
			// Q14: Compute the fixed search offset before initializing bestPoint.
			hkVector4 offset; offset.setMul( normalAInB, hkVector4::getConstant<HK_QUADREAL_INV_15>() );
			bestPoint = pointBinB;

			do
			{
				// Q14: the best value and the test point set up before the candidate copy
				hkSimdReal bestv = hkSimdReal::getConstant<HK_QUADREAL_0>();
				hkVector4 testPoint = bestPoint; testPoint.add( offset );
				hkVector4 newBest = bestPoint;
				for ( int k = 0; k < numVertices; k++ )
				{
					const hkcdVertex& v = vertices[k];
					hkVector4 dir; dir.setSub( v, pointBinB );
					if ( dir.dot<3>( normalBinB ) > -hkSimdReal::getConstant<HK_QUADREAL_INV_15>() )
					{
						continue;
					}
					dir.setSub( v, testPoint );
					hkSimdReal upCoord = dir.dot<3>( normalAInB );
					if ( !upCoord.isGreaterZero() )
					{
						continue;
					}
					hkSimdReal ortCoord = dir.dot<3>( orth );
					if ( !ortCoord.isGreaterZero() )
					{
						continue;
					}
					hkSimdReal len2 = ortCoord * ortCoord + upCoord * upCoord;
					hkSimdReal sinAngle = len2.sqrtInverse() * upCoord;
					if ( sinAngle > bestv )
					{
						newBest = v;
						bestv = sinAngle;
					}
				}

				// Q14: the height of A above the new best point computed before the unchanged-point test
				hkVector4 toA; toA.setSub( pointAinB, newBest );
				const hkSimdReal height = toA.dot<3>( normalAInB );
				if ( newBest.equal( bestPoint ).allAreSet() )
				{
					bestNormal = normalAInB;
					break;
				}
				if ( height.isLessZero() )
				{
					hkVector4 dir2; dir2.setSub( newBest, bestPoint );
					hkSimdReal a = dir2.dot<3>( normalAInB );
					hkSimdReal b = dir2.dot<3>( orth );
					bestNormal.setMul( orth, -a );
					bestNormal.addMul( normalAInB, b );
					bestNormal.normalize<3>();
					break;
				}
				bestPoint = newBest;
			} while (true);

			hkVector4 weldedNormal; weldedNormal.setRotatedDir( transform.getRotation(), bestNormal );
			manifold.m_normal = weldedNormal;
		}
	}

	for ( int i = 0; i < numManifolds; ++i )
	{
		ManifoldData& md = extraDatas[i];
		// Q14: Refer to the corrected normal in place during the contact updates.
		const hkVector4& newNormal = md.m_normal;
		if ( md.m_manifold->m_normal.equal( newNormal ).allAreSet<hkVector4ComparisonMask::MASK_XYZ>() )
		{
			continue;
		}
		hknpManifold* manifold = md.m_manifold;
		const int numPoints = manifold->m_numPoints;
		hkVector4 radiusA; radiusA.setAll( config.m_radiusA );
		hkVector4 minDistance = hkVector4::getConstant<HK_QUADREAL_MAX>();
		hkSimdReal cosAngle = newNormal.dot<3>( manifold->m_normal );
		hkVector4 delta; delta.setAddMul( manifold->m_normal, newNormal, -cosAngle );
		hkSimdReal absCosAngle; absCosAngle.setAbs( cosAngle );
		for ( int p = 0; p < numPoints; p += 4 )
		{
			hkVector4 d; d.load<4>( &manifold->m_distances[p] );
			d.add( radiusA );
			// Q14: Use the current position as the base of each position update.
			manifold->m_positions[0].setAddMul( manifold->m_positions[0], delta, d.getComponent<0>() );
			manifold->m_positions[1].setAddMul( manifold->m_positions[1], delta, d.getComponent<1>() );
			manifold->m_positions[2].setAddMul( manifold->m_positions[2], delta, d.getComponent<2>() );
			manifold->m_positions[3].setAddMul( manifold->m_positions[3], delta, d.getComponent<3>() );
			d.mul( absCosAngle );
			d.sub( radiusA );
			minDistance.setMin( minDistance, d );
			d.store<4>( &manifold->m_distances[p] );
		}
		minDistance.horizontalMin<4>().store<1>( &manifold->m_minimumDistance );
		manifold->m_normal = newNormal;
	}
}
}   // namespace f4m_141900110
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
