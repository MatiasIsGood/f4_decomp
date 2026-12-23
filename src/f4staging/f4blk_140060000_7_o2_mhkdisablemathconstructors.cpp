// src/f4staging/f4blk_140060000_7_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x140067f60
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_140067f60 {
// src: PC_PDB_2019 0x140067f60
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

extern const hkVector4f DAT_143828470, DAT_143828480, DAT_143828660, DAT_1438286b0;
extern const float DAT_142c4cfe0;

class hkcdVertex : public hkVector4f {};
namespace hkcdGsk {
    enum GetClosestPointStatus { LAST_USABLE=4 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<unsigned> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA,m_pointAinA;
    };
    struct Cache {
        unsigned char m_vertexIds[4],m_dimAb;
    };
    GetClosestPointStatus getClosestPoint(const hkcdVertex*,int,const hkcdVertex*,int,
        const GetClosestPointInput&, Cache* __restrict, GetClosestPointOutput&);
}
static_assert(sizeof(hkcdGsk::GetClosestPointInput)==112 && sizeof(hkcdGsk::GetClosestPointOutput)==48 && sizeof(hkcdGsk::Cache)==5,"closest point ABI");
static __forceinline void closestOnTriangle(const hkVector4f& p,const hkcdVertex* v,hkVector4f& closest) {
    hkVector4f lo,hi;
    lo.setXYZ_W(DAT_143828470,DAT_1438286b0);
    hi.setXYZ_W(DAT_143828480,DAT_143828660);
    hkVector4f e0,e1,e2,d0,d1,d2;
    e0.setSub(v[1],v[0]);
    e1.setSub(v[2],v[1]);
    d1=p;
    e2.setSub(v[0],v[2]);
    d2=p;
    d0.setSub(p,v[0]);
    d1.sub(v[1]);
    d2.sub(v[2]);
    hkVector4f n,c0,c1,c2,side;
    n.setCross(e0,e1);
    c0.setCross(e0,d0);
    c1.setCross(e1,d1);
    c2.setCross(e2,d2);
    hkVector4fUtil::dot3_1vs3(n,c0,c1,c2,side);
    if (side.greater(lo).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        hkSimdFloat32 t;
        t.setDiv<HK_ACC_12_BIT,HK_DIV_SET_ZERO>(n.dot<3>(d0),n.lengthSquared<3>());
        closest.setSubMul(p,n,t);
    } else {
        hkVector4f lengths,dots,ts;
        hkVector4fUtil::dot3_3vs3(e0,e0,e1,e1,e2,e2,lengths);
        hkVector4fUtil::dot3_3vs3(d0,e0,d1,e1,d2,e2,dots);
        ts.setDiv<HK_ACC_12_BIT,HK_DIV_SET_ZERO>(dots,lengths);
        ts.setClamped(ts,lo,hi);
        d1.subMul(e1,ts.getComponent<1>());
        d2.subMul(e2,ts.getComponent<2>());
        d0.subMul(e0,ts.getComponent<0>());
        hkVector4f& best=d0;
        best.setSelect(d1.lengthSquared<3>().greater(d0.lengthSquared<3>()),d0,d1);
        best.setSelect(best.lengthSquared<3>().less(d2.lengthSquared<3>()),best,d2);
        closest.setSub(p,best);
    }
}

class hknpConvexShapeUtil {
public:
    static bool getClosestPoints(const hkcdVertex*,int,float,const hkcdVertex*,int,float,
        const hkTransformf&,hkSimdFloat32*,hkVector4f* __restrict,hkVector4f* __restrict);
};
bool hknpConvexShapeUtil::getClosestPoints(const hkcdVertex* queryVertices,int numQueryVertices,float queryRadius,
    const hkcdVertex* targetVertices,int numTargetVertices,float targetRadius,const hkTransformf& queryToTarget,
    hkSimdFloat32* distance,hkVector4f* __restrict normal,hkVector4f* __restrict pointOnTarget)
{
    const hkSimdFloat32 radiusA=hkSimdFloat32::fromFloat(queryRadius);
    const hkSimdFloat32 radiusB=hkSimdFloat32::fromFloat(targetRadius);
    const hkSimdFloat32 radii=radiusA+radiusB;
    if (numQueryVertices==1 && numTargetVertices==3) {
        hkVector4f p,closest,dir;
        p._setTransformedPos(queryToTarget,queryVertices[0]);
        closestOnTriangle(p,targetVertices,closest);
        dir.setSub(p,closest);
        const hkSimdFloat32 d=dir.normalizeWithLength<3>()-radii;
        if (d.isLess(*distance)) {
            hkVector4f hit;
            hit.setAddMul(closest,dir,radiusB);
            *pointOnTarget=hit;
            *distance=d;
            *normal=dir;
            return true;
        }
        return false;
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate=DAT_142c4cfe0;
        input.m_handlePenetration=1;
        input.m_coreCollisionTolerance=hkSimdFloat32::convert(DAT_143828660.m_quad);
        input.m_aTb=queryToTarget;
        hkcdGsk::Cache cache={{0,0,0,0},0x41};
        hkcdGsk::GetClosestPointOutput output;
        const hkcdGsk::GetClosestPointStatus status=hkcdGsk::getClosestPoint(
            targetVertices,numTargetVertices,queryVertices,numQueryVertices,input,&cache,output);
        hkSimdFloat32 d;
        d.setSub(output.m_distance,radii);
        if (status<=hkcdGsk::LAST_USABLE && d.isLess(*distance)) {
            hkVector4f hit;
            hit.setSubMul(output.m_pointAinA,output.m_normalInA,radiusB);
            *pointOnTarget=hit;
            *distance=d;
            normal->setNeg<4>(output.m_normalInA);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140067f60
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
