// src/f4staging/f4blk_141fb0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include <type_traits>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141fb8170
namespace f4m_141fb8170 {
// src: PC_PDB_2019 0x141fb8170
struct hkAabb16
{
	hkUint16 m_min[3];
	hkUint16 m_key;
	hkUint16 m_max[3];
	hkUint16 m_key1;
};

template <typename T>
class hkFixedArray
{
public:
	T* m_data;
	int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
};

class hclSimClothData
{
public:
	struct ParticleData;

	struct OverridableSimulationInfo
	{
		hkVector4f m_gravity;
		float m_globalDampingPerSecond;
		float m_collisionTolerance;
	};

	hkUint8 m_pad00[0x38];
	hkArray<ParticleData> m_particleDatas;
	hkUint8 m_pad48[0xf8 - 0x48];
	hkArray<unsigned int> m_landscapeCollisionParticleIndices;
};

class hclSimClothInstance : public hkReferencedObject
{
public:
	const hclSimClothData::OverridableSimulationInfo& getSimulationInfo() const;

	const hclSimClothData* m_simClothData;
	hkArray<hkVector4f> m_particlePositions;
	hkArray<hkVector4f> m_particlePositionsPrevious;
	hkUint8 m_pad38[0x90 - 0x38];
	hkAabb m_landscapeCollisionParticlesAabb;
};

int sortParticleAabbs(const hkAabb& particlesAabb, const hkAabb& collidablesAabb, const hkVector4f* __restrict positions, const hkVector4f* __restrict previousPositions,
	const hclSimClothData::ParticleData* particleDatas, const unsigned int* __restrict particleIndices, int numParticles, const hkSimdFloat32& tolerance, hkAabb16* __restrict aabbsOut);

class hclLandscapeUtil
{
public:
	static void computeContactPlanesBegin(const hclSimClothInstance* __restrict simClothInstance, const hkAabb& collidablesAabb, hkVector4f* __restrict contactPlanes, hkLocalBuffer<hkAabb16>& particleAabbs, int& numActiveParticles);
};

// Clears the contact planes and builds the sorted particle aabbs that overlap the landscape.
void hclLandscapeUtil::computeContactPlanesBegin(const hclSimClothInstance* __restrict simClothInstance, const hkAabb& collidablesAabb, hkVector4f* __restrict contactPlanes, hkLocalBuffer<hkAabb16>& particleAabbs, int& numActiveParticles)
{
	const int numParticles = simClothInstance->m_particlePositions.getSize();
	for (int i = 0; i < numParticles; i++)
	{
		contactPlanes[i].setZero();
	}

	if (collidablesAabb.isEmpty())
	{
		numActiveParticles = 0;
		return;
	}

	const hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(simClothInstance->getSimulationInfo().m_collisionTolerance);
	const hclSimClothData* simClothData = simClothInstance->m_simClothData;
	const unsigned int* indices = simClothData->m_landscapeCollisionParticleIndices.begin();
	const hclSimClothData::ParticleData* particleDatas = simClothData->m_particleDatas.begin();
	hkAabb16* aabbs = particleAabbs.m_data;
	const hkSimdFloat32 sortTolerance = hkSimdFloat32::convert(tolerance.m_real);
	hkAabb expandedAabb = collidablesAabb;
	expandedAabb.expandBy(tolerance);

	numActiveParticles = sortParticleAabbs(simClothInstance->m_landscapeCollisionParticlesAabb, expandedAabb,
		simClothInstance->m_particlePositions.begin(), simClothInstance->m_particlePositionsPrevious.begin(),
		particleDatas, indices, numParticles, sortTolerance, aabbs);
}
}   // namespace f4m_141fb8170

// @f4 0x141fb8290
namespace f4m_141fb8290 {
// src: PC_PDB_2019, fixed buffer base and element storage
template <typename T>
class hkFixedArray
{
public:
    T* begin() { return m_data; }

protected:
    hkFixedArray(T* data, int size) : m_data(data), m_size(size) {}
    T* m_data;
    int m_size;
};

// src: PC_PDB_2019, fixed buffer allocated from the thread stack
template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    // Q14: The constructor and destructor use the exception specifications needed for this cleanup.
    explicit hkLocalBuffer(int size, const char* description = nullptr) throw()
        : hkFixedArray<T>(hkAllocateStack<T>(size, description), size)
    {}
    ~hkLocalBuffer() throw()
    {
        hkDeallocateStack(this->m_data, this->m_size);
    }
};

// src: PC_PDB_2019, simulation data and the collision tolerance used here.
// Opaque members preserve the layout of fields whose types remain unresolved.
class hclSimClothData
{
public:
    struct ParticleData;

    struct OverridableSimulationInfo
    {
        hkVector4f m_gravity;
        float m_globalDampingPerSecond;
        float m_collisionTolerance;
    };

    std::aligned_storage<0x38, 8>::type m_particleDataPrefix;
    hkArray<ParticleData> m_particleDatas;
    std::aligned_storage<0xb0, 8>::type m_particleDataSuffix;
    hkArray<unsigned int> m_landscapeCollisionParticleIndices;
    std::aligned_storage<0x18, 8>::type m_simulationInfoPrefix;
    OverridableSimulationInfo m_simulationInfo;
};

// src: PC_PDB_2019
class hclSimClothInstance : public hkReferencedObject
{
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f> m_particlePositions;
    hkArray<hkVector4f> m_particlePositionsPrevious;
    hkArray<hkVector4f> m_particleNormals;
    hkAabb m_particlesAabb;
    hkAabb m_collisionParticlesAabb;
    hkAabb m_landscapeCollisionParticlesAabb;
};

// src: PC_PDB_2019
class hclCollisionTriangles
{
public:
    struct Triangle;
};

// src: PC_PDB_2019
// Q14: These calls use the exception specifications of the surrounding cleanup.
void sortTriangleAabbs(const hkAabb& particlesAabb,
                       const hclCollisionTriangles::Triangle* __restrict triangles,
                       int numTriangles, hkAabb16* __restrict aabbsOut) throw();
void collideParticlesAndTriangles(const hkVector4f* __restrict positions,
                                 const hkVector4f* __restrict previousPositions,
                                 int numParticles,
                                 hkAabb16* __restrict particleAabbs,
                                 const hclCollisionTriangles::Triangle* __restrict triangles,
                                 int numTriangles,
                                 const hkAabb16* __restrict triangleAabbs,
                                 const hkSimdFloat32& tolerance,
                                 hkVector4f* __restrict contactPlanes) throw();

class hclLandscapeUtil
{
public:
    static void computeContactPlanesAddTriangles(
        const hclSimClothInstance* __restrict simClothInstance,
        const hclCollisionTriangles::Triangle* __restrict triangles,
        int numTriangles,
        hkLocalBuffer<hkAabb16>& particleAabbs,
        int numActiveParticles,
        hkVector4f* __restrict contactPlanes);
};

// src: PC_PDB_2019 0x141fb8290
void hclLandscapeUtil::computeContactPlanesAddTriangles(
    const hclSimClothInstance* __restrict simClothInstance,
    const hclCollisionTriangles::Triangle* __restrict triangles,
    int numTriangles,
    hkLocalBuffer<hkAabb16>& particleAabbs,
    int numActiveParticles,
    hkVector4f* __restrict contactPlanes)
{
    if (numTriangles == 0)
    {
        return;
    }

    const hkAabb& particlesAabb = simClothInstance->m_landscapeCollisionParticlesAabb;
    // Q14: Bind the position arrays before allocating the triangle buffer.
    const hkArray<hkVector4f>& positions = simClothInstance->m_particlePositions;
    const hkArray<hkVector4f>& previousPositions = simClothInstance->m_particlePositionsPrevious;
    const hkSimdFloat32 radius = hkSimdFloat32::fromFloat(
        simClothInstance->m_simClothData->m_simulationInfo.m_collisionTolerance);
    hkLocalBuffer<hkAabb16> triangleAabbs(numTriangles + 4);
    sortTriangleAabbs(particlesAabb, triangles, numTriangles, triangleAabbs.begin());
    const hkVector4f* __restrict positionData = positions.begin();
    const hkVector4f* __restrict previousPositionData = previousPositions.begin();
    hkAabb16* __restrict particleAabbData = particleAabbs.begin();
    collideParticlesAndTriangles(
        positionData, previousPositionData,
        numActiveParticles, particleAabbData, triangles, numTriangles,
        triangleAabbs.begin(), radius, contactPlanes);
}
}   // namespace f4m_141fb8290

// @f4 0x141fb83e0
namespace f4m_141fb83e0 {
// Collision of cloth particles against one convex; the resulting contact
// planes are appended. Real name: hclLandscapeUtil::computeContactPlanesAddConvex // src: PDB 1.10.155

struct LandscapeCollisionData
{
    char pad0[0x134];
    float m_landscapeRadius; // 0x134
};

struct OverridableSimulationInfo
{
    char pad0[0x14];
    float m_collisionTolerance; // 0x14
};

struct SimClothData
{
    LandscapeCollisionData m_landscapeCollisionData;
};

struct ParticlePositions
{
    void* m_data;
};

struct SimClothInstance
{
    char pad0[0x10];
    SimClothData* m_simClothData;                    // 0x10
    ParticlePositions m_particlePositions;            // 0x18
    char pad1[8];
    ParticlePositions m_particlePositionsPrevious;    // 0x28
};

struct ConvexShape
{
    char pad0[0x10];
    int m_type; // 0x10
};

struct Convex
{
    ConvexShape* m_convex; // 0x00
};

struct ParticleAabbs
{
    void* m_data; // 0x00
};

struct SimdFloat
{
    __m128 m_real;
};

extern "C"
{
    const OverridableSimulationInfo* FUN_141ddaf30(const SimClothInstance* instance); // getSimulationInfo
    void FUN_141fbc3e0(void* data, void* prev, int num, void* aabbs, const Convex* convex, const SimdFloat* radius, const SimdFloat* tolerance, void* planes);
    void FUN_141fb9f90(void* data, void* prev, int num, void* aabbs, const Convex* convex, const SimdFloat* radius, const SimdFloat* tolerance, void* planes);
    void FUN_141fbcaf0(void* data, void* prev, int num, void* aabbs, const Convex* convex, const SimdFloat* radius, const SimdFloat* tolerance, void* planes);
    void FUN_141fbaf80(void* data, void* prev, int num, void* aabbs, const Convex* convex, const SimdFloat* radius, const SimdFloat* tolerance, void* planes);
    void FUN_141fba850(void* data, void* prev, int num, void* aabbs, const Convex* convex, const SimdFloat* radius, const SimdFloat* tolerance, void* planes);
    void FUN_141fbb5b0(void* data, void* prev, int num, void* aabbs, const Convex* convex, const SimdFloat* radius, const SimdFloat* tolerance, void* planes);
    void FUN_141fbbce0(void* data, void* prev, int num, void* aabbs, const Convex* convex, const SimdFloat* radius, const SimdFloat* tolerance, void* planes);
}

void FUN_141fb83e0(const SimClothInstance* instance, const Convex* convex, const ParticleAabbs* particleAabbs, int numActiveParticles, void* contactPlanes)
{
    if (convex == nullptr)
        return;

    SimdFloat radius;
    radius.m_real = _mm_set1_ps(instance->m_simClothData->m_landscapeCollisionData.m_landscapeRadius);

    const OverridableSimulationInfo* info = FUN_141ddaf30(instance);

    void* positions = instance->m_particlePositions.m_data;
    void* previousPositions = instance->m_particlePositionsPrevious.m_data;

    SimdFloat tolerance;
    tolerance.m_real = _mm_set1_ps(info->m_collisionTolerance);

    const ConvexShape* shape = convex->m_convex;

    switch (shape->m_type)
    {
    case 0: // hclSphereShape
        FUN_141fbc3e0(positions, previousPositions, numActiveParticles, particleAabbs->m_data, convex, &radius, &tolerance, contactPlanes);
        break;
    case 2: // hclCapsuleShape
        FUN_141fb9f90(positions, previousPositions, numActiveParticles, particleAabbs->m_data, convex, &radius, &tolerance, contactPlanes);
        break;
    case 3: // hclTaperedCapsuleShape
        FUN_141fbcaf0(positions, previousPositions, numActiveParticles, particleAabbs->m_data, convex, &radius, &tolerance, contactPlanes);
        break;
    case 5: // hclConvexHeightFieldShape
        FUN_141fbaf80(positions, previousPositions, numActiveParticles, particleAabbs->m_data, convex, &radius, &tolerance, contactPlanes);
        break;
    case 9: // hclConvexGeometryShape
        FUN_141fba850(positions, previousPositions, numActiveParticles, particleAabbs->m_data, convex, &radius, &tolerance, contactPlanes);
        break;
    case 11: // hclConvexPlanesShape
        FUN_141fbb5b0(positions, previousPositions, numActiveParticles, particleAabbs->m_data, convex, &radius, &tolerance, contactPlanes);
        break;
    case 1: // hclPlaneShape
        FUN_141fbbce0(positions, previousPositions, numActiveParticles, particleAabbs->m_data, convex, &radius, &tolerance, contactPlanes);
        break;
    default:
        break;
    }
}
}   // namespace f4m_141fb83e0

// @f4 0x141fb8620
namespace f4m_141fb8620 {
extern __m128 DAT_142db9ea0;
extern __m128 DAT_142db9eb0;

static inline void Help_1(__int64& v1012, __int64& v1008, __int64& a1)
{
    v1012 = (__int64)(v1008 - (__int64)(a1));
}

void FUN_141fb8620(__int64 a0, __int64 a1)
{
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    float v1009;
    __m128 t5001;
    __m128 v1010;
    __m128 v1011;
    __int64 v1012;
    __m128 v1013;
    __m128 v1014;
    __m128 v1015;
    __m128 v1016;
    __m128 v1017;
    __m128 v1018;
    __m128 v1019;
    __m128 v1020;
    __m128 v1021;
    __m128 v1022;
    __m128 v1023;
    __m128 v1024;
    __m128 v1025;
    __m128 v1026;
    __m128 v1027;
    __m128 v1028;
    __m128 v1029;
    __m128 v1030;
    __m128 v1031;
    __m128 v1032;
    __m128 v1033;
    __m128 v1034;
    __m128 v1035;
    __m128 v1036;
    __m128 v1037;
    __m128 v1038;
    __m128 v1039;
    __m128 v1040;
    __m128 v1041;
    __m128 v1042;
    __m128 v1043;
    __m128 v1044;
    __m128 v1045;
    __m128 v1046;
    __m128 v1047;
    __m128 v1048;
    __m128 v1049;
    __m128 v1050;
    __m128 v1051;
    __m128 v1052;
    __m128 v1053;
    __m128 v1054;
    __m128 v1055;
    __m128 v1056;
    __m128 v1057;
    __m128 v1058;
    __m128 v1059;
    __m128 v1060;
    v1006 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 16));
    v1007 = (__int64)(*(int*)((char*)((__int64)(a0)) + 32));
    v1008 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 24));
    v1009 = (float)(*(float*)((char*)(v1006) + 308));
    t5001 = _mm_set1_ps(v1009);
    v1010 = (__m128)(t5001);
    if (v1007 > (__int64)0) {
        v1011 = _mm_setzero_ps();
        {
            __int64& v1012_in1 = v1012;
            __int64& v1008_in1 = v1008;
            __int64& a1_in1 = a1;
            v1012_in1 = (__int64)(v1008_in1 - (__int64)(a1_in1));
        }
        v1013 = DAT_142db9eb0;
        v1014 = DAT_142db9ea0;
        do {
            v1015 = (__m128)(*(__m128*)((char*)((__int64)(a1))));
            v1016 = (__m128)(v1011);
            v1017 = (__m128)(v1015);
            v1018 = _mm_mul_ps(v1015, v1017);
            v1019 = (__m128)(v1018);
            v1020 = (__m128)(v1018);
            v1021 = _mm_shuffle_ps(v1020, v1018, (int)0);
            v1022 = _mm_shuffle_ps(v1019, v1018, (int)85);
            v1023 = _mm_shuffle_ps(v1018, v1018, (int)170);
            v1024 = _mm_add_ps(v1022, v1021);
            v1025 = _mm_add_ps(v1024, v1023);
            v1026 = (__m128)(v1014);
            v1027 = _mm_sub_ps(v1016, v1025);
            v1028 = _mm_rsqrt_ps(v1025);
            v1029 = (__m128)(v1025);
            v1030 = _mm_cmple_ps(v1029, v1011);
            v1031 = _mm_cmplt_ps(v1027, v1011);
            v1032 = (__m128)(v1028);
            v1033 = _mm_mul_ps(v1032, v1025);
            v1034 = _mm_mul_ps(v1033, v1028);
            v1035 = _mm_mul_ps(v1028, v1013);
            v1006 = _mm_movemask_ps(v1031);
            v1036 = _mm_sub_ps(v1026, v1034);
            v1037 = (__m128)(v1031);
            v1038 = _mm_mul_ps(v1036, v1035);
            v1039 = _mm_andnot_ps(v1037, v1015);
            v1040 = _mm_andnot_ps(v1030, v1038);
            v1041 = _mm_mul_ps(v1040, v1015);
            v1042 = _mm_and_ps(v1041, v1031);
            v1043 = _mm_or_ps(v1042, v1039);
            if ((unsigned int)(v1006) != (unsigned int)0) {
                v1044 = (__m128)(*(__m128*)((char*)(v1012) + (__int64)(a1)));
                v1045 = _mm_mul_ps(v1044, v1043);
                v1046 = (__m128)(v1045);
                v1047 = _mm_unpackhi_ps(v1046, v1043);
                v1048 = _mm_shuffle_ps(v1045, v1047, (int)196);
                v1049 = (__m128)(v1048);
                v1050 = _mm_shuffle_ps(v1049, v1048, (int)78);
                v1051 = _mm_add_ps(v1050, v1048);
                v1052 = (__m128)(v1051);
                v1053 = _mm_shuffle_ps(v1052, v1051, (int)177);
                v1054 = _mm_add_ps(v1053, v1051);
                v1055 = (__m128)(v1011);
                v1056 = _mm_add_ps(v1054, v1010);
                v1057 = _mm_sub_ps(v1055, v1056);
                v1058 = (__m128)(v1043);
                v1059 = _mm_unpackhi_ps(v1058, v1057);
                v1060 = _mm_shuffle_ps(v1043, v1059, (int)196);
                *(__m128*)((char*)((__int64)(a1))) = (__m128)(v1060);
            }
            a1 = (__int64)((__int64)(a1) + (__int64)16);
            v1007 = (__int64)(v1007 - (__int64)1);
        } while (v1007 != (__int64)0);
        (__int64)(v1006);
    }
}
}   // namespace f4m_141fb8620

// @f4 0x141fb8760
namespace f4m_141fb8760 {
extern "C" const hkVector4f DAT_142eaaf40;

class hclSimClothData;

class hclSimClothInstance : public hkReferencedObject
{
public:
	const hclSimClothData* m_simClothData;
	hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositions;
};

class hclConstraintSet : public hkReferencedObject
{
public:
	const char* m_name;
	hkUint32 m_constraintId;
};

class hclStandardLinkConstraintSet : public hclConstraintSet
{
public:
	struct Link
	{
		hkUint16 m_particleA;
		hkUint16 m_particleB;
		hkReal m_restLength;
		hkReal m_stiffness;
	};

	hkArray<Link, hkContainerHeapAllocator> m_links;
};

class hclLandscapeUtil
{
public:
	static void releaseStuckParticles(
		const hclSimClothInstance* __restrict simClothInstance,
		const hclStandardLinkConstraintSet* constraintSet,
		const hkSimdFloat32& stretchFactorSquared,
		hkVector4f* __restrict contactPlanes);
};

// src: PC_PDB_2019 0x141fb8760
void hclLandscapeUtil::releaseStuckParticles(
	const hclSimClothInstance* __restrict simClothInstance,
	const hclStandardLinkConstraintSet* constraintSet,
	const hkSimdFloat32& stretchFactorSquared,
	hkVector4f* __restrict contactPlanes)
{
	int numLinks = constraintSet->m_links.getSize();
	const hkVector4f* positions = simClothInstance->m_particlePositions.begin();
	const hclStandardLinkConstraintSet::Link* link = constraintSet->m_links.begin();

	for (int i = 0; i < numLinks; ++i)
	{
		const hkUint16 indexB = link->m_particleB;
		const hkUint16 indexA = link->m_particleA;
		hkVector4f delta;
		delta.setSub(positions[indexB], positions[indexA]);
		const hkReal restLength = link->m_restLength;
		++link;

		const hkSimdFloat32 distSq = delta.lengthSquared<3>();
		const hkSimdFloat32 restSq = hkSimdFloat32::convert(_mm_set1_ps(restLength * restLength));
		const hkSimdFloat32 limit = restSq * stretchFactorSquared;
		const hkVector4fComparison mask = limit.less(distSq);
		const hkVector4f zeroVector = DAT_142eaaf40;

		contactPlanes[indexA].setSelect(mask, zeroVector, contactPlanes[indexA]);
		contactPlanes[indexB].setSelect(mask, zeroVector, contactPlanes[indexB]);
	}
}
}   // namespace f4m_141fb8760
