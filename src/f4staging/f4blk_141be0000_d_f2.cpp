// src/f4staging/f4blk_141be0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141bed080
namespace f4m_141bed080 {
class NiPoint3 {
public:
    float x,y,z;
    NiPoint3() {}
    NiPoint3(float a,float b,float c):x(a),y(b),z(c){}
    NiPoint3(const NiPoint3& v):x(v.x),y(v.y),z(v.z){}
    NiPoint3& operator=(const NiPoint3& v){x=v.x;y=v.y;z=v.z;return *this;}
    NiPoint3 operator-(const NiPoint3& v)const{return NiPoint3(x-v.x,y-v.y,z-v.z);}
    NiPoint3 operator*(float s)const{return NiPoint3(x*s,y*s,z*s);}
    bool operator==(const NiPoint3& v)const{return x==v.x && y==v.y && z==v.z;}
};
extern "C" const NiPoint3 DAT_145c08da0;
class NiSegment {public:NiPoint3 m_kOrigin,m_kDirection;};
class NiParallelogram {public:NiPoint3 m_kOrigin,m_kEdge0,m_kEdge1;};
class NiCapsule {public:NiSegment m_kSegment;float m_fRadius;};
class NiBoundingVolume {public:virtual ~NiBoundingVolume();};
class NiCapsuleBV:public NiBoundingVolume {
public:
 NiPoint3 m_kCenter,m_kAxis;float m_fExtent;NiCapsule m_kCapsule;
 static bool CapsuleCapsuleTestIntersect(float,const NiBoundingVolume&,const NiPoint3&,const NiBoundingVolume&,const NiPoint3&);
};
class NiSqrDistance {public:
 static float Compute(const NiSegment&,const NiSegment&,float&,float&);
 static float Compute(const NiSegment&,const NiParallelogram&,float&,float&,float&);
};
// src: PC_PDB_2019 0x141bed080
bool NiCapsuleBV::CapsuleCapsuleTestIntersect(float fTime,const NiBoundingVolume& kABV0,const NiPoint3& kV0,const NiBoundingVolume& kABV1,const NiPoint3& kV1) {
 const NiCapsuleBV& a=static_cast<const NiCapsuleBV&>(kABV0);
 const NiCapsuleBV& b=static_cast<const NiCapsuleBV&>(kABV1);
 NiPoint3 velocity=kV1-kV0;
 float distance,fS0;
 if(velocity==DAT_145c08da0) {
  float fS1;
  distance=NiSqrDistance::Compute(a.m_kCapsule.m_kSegment,b.m_kCapsule.m_kSegment,fS0,fS1);
 }else{
  float fP0,fP1;
  NiParallelogram kPgm;
  kPgm.m_kOrigin=b.m_kCapsule.m_kSegment.m_kOrigin;
  kPgm.m_kEdge0=b.m_kCapsule.m_kSegment.m_kDirection;
  kPgm.m_kEdge1=velocity*fTime;
  distance=NiSqrDistance::Compute(a.m_kCapsule.m_kSegment,kPgm,fS0,fP0,fP1);
 }
 float radius=a.m_kCapsule.m_fRadius+b.m_kCapsule.m_fRadius;
 return distance<=radius*radius;
}


}   // namespace f4m_141bed080
