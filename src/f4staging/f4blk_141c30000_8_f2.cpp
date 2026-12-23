// src/f4staging/f4blk_141c30000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x141c38120
namespace f4m_141c38120 {
// Source: FNV nibsplinetransforminterpolator.cpp; target handle layout and compressed spline parameters.
struct Vector {float x,y,z;Vector(float a,float b,float c):x(a),y(b),z(c){}};
struct Quaternion {float w,x,y,z;Quaternion(float a,float b,float c,float d):w(a),x(b),y(c),z(d){}void FUN_1408067e0();};
struct Transform {Vector translation;Quaternion rotation;float scale;void SetRotation(const Quaternion& q){rotation.w=q.w;rotation.x=q.x;rotation.y=q.y;rotation.z=q.z;}bool Valid() const {return scale!=-3.4028234663852886e+38f||rotation.x!=-3.4028234663852886e+38f||translation.x!=-3.4028234663852886e+38f;}};
struct Spline {void FUN_141c359d0(float,float*,unsigned int,void*,unsigned int,float,float);};
struct Interpolator {virtual void slot0();void* field08;float lastTime;int field14;float startTime,endTime;Spline* data;void* basis;Transform transform;unsigned int translationHandle,rotationHandle,scaleHandle;int field5c;float translationBias,translationMultiplier,rotationBias,rotationMultiplier,scaleBias,scaleMultiplier;bool FUN_141c38120(float,void*,Transform&);};
bool Interpolator::FUN_141c38120(float time,void*,Transform& output){
 if(lastTime==time){output=transform;if(!transform.Valid())return false;return true;}
 float ratio=(time-startTime)/(endTime-startTime);float values[4];
 if(translationHandle!=0xffff){data->FUN_141c359d0(ratio,values,3,basis,translationHandle,translationBias,translationMultiplier);transform.translation.x=values[0];transform.translation.y=values[1];transform.translation.z=values[2];}
 if(rotationHandle!=0xffff){data->FUN_141c359d0(ratio,values,4,basis,rotationHandle,rotationBias,rotationMultiplier);transform.SetRotation(Quaternion(values[0],values[1],values[2],values[3]));transform.rotation.FUN_1408067e0();}
 if(scaleHandle!=0xffff){data->FUN_141c359d0(ratio,values,1,basis,scaleHandle,scaleBias,scaleMultiplier);transform.scale=values[0];}
 output=transform;if(!transform.Valid())return false;lastTime=time;return true;
}
}   // namespace f4m_141c38120

// @f4 0x141c38790
namespace f4m_141c38790 {
struct NiBSplineFloatInterpolator { char pad0[0x30]; float m_fValue; int m_nValue; };
bool FUN_141c55b80(const NiBSplineFloatInterpolator* a, const NiBSplineFloatInterpolator* b);
bool FUN_141c38790(const NiBSplineFloatInterpolator* self, const NiBSplineFloatInterpolator* other)
{
    if (!FUN_141c55b80(self, other))
        return false;
    if (self->m_fValue != other->m_fValue)
        return false;
    return (other->m_nValue == self->m_nValue) ? true : false;
}
}   // namespace f4m_141c38790

// @f4 0x141c38930
namespace f4m_141c38930 {
struct Spline {
    void FUN_141c357c0(float time,float* output,int dimension,void* data,unsigned int start);
};
struct Interpolator {
    virtual void slot0();
    void* field08;
    float lastTime;
    int field14;
    float startTime,endTime;
    Spline* spline;
    void* controlData;
    float cached;
    unsigned int startIndex;
    
    
    bool FUN_141c38930(float time,void* object,float* output);
};
bool Interpolator::FUN_141c38930(float time,void*,float* output)
{
    if(lastTime==time){*output=cached;return true;}
    if(startIndex!=0xffff) {
        spline->FUN_141c357c0((time-startTime)/(endTime-startTime),&cached,1,controlData,startIndex);
    }
    *output=cached;
    lastTime=time;
    return true;
}
}   // namespace f4m_141c38930

// @f4 0x141c38dd0
namespace f4m_141c38dd0 {
// Compares a point B-spline interpolator with another: equal when their base data are equal and they have the
// same constant value and control-point handle.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// src: RTTI (NiBSplineInterpolator)
class NiBSplineInterpolator : public NiObject
{
public:
    bool FUN_141c55b80(NiObject* object);   // NiBSplineInterpolator::IsEqual, the base class's own
};

// src: RTTI (NiBSplinePoint3Interpolator); its two fields as the NIF format names them (NifTools nif.xml).
class NiBSplinePoint3Interpolator : public NiBSplineInterpolator
{
public:
    bool FUN_141c38dd0(NiObject* object);

    unsigned char unknown010[0x20];
    NiPoint3 value;
    uint32_t handle;
};

bool NiBSplinePoint3Interpolator::FUN_141c38dd0(NiObject* object)
{
    bool equal = false;
    if (NiBSplineInterpolator::FUN_141c55b80(object))
    {
        NiBSplinePoint3Interpolator* other = static_cast<NiBSplinePoint3Interpolator*>(object);
        if (value.x == other->value.x && value.y == other->value.y && value.z == other->value.z)
            equal = other->handle == handle;
    }
    return equal;
}
}   // namespace f4m_141c38dd0

// @f4 0x141c38fa0
namespace f4m_141c38fa0 {
struct Point {float x,y,z;Point& operator=(const Point& p){x=p.x;y=p.y;z=p.z;return *this;}};
struct Spline {
    void FUN_141c357c0(float time,Point* output,int dimension,void* data,unsigned int start);
};
struct Interpolator {
    virtual void slot0();
    void* field08;
    float lastTime;
    int field14;
    float startTime,endTime;
    Spline* spline;
    void* controlData;
    Point cached;
    unsigned int startIndex;
    
    
    bool FUN_141c38fa0(float time,void* object,Point* output);
};
bool Interpolator::FUN_141c38fa0(float time,void*,Point* output)
{
    if(lastTime==time){*output=cached;return true;}
    if(startIndex!=0xffff) {
        Point values;
        Point sampled;
        spline->FUN_141c357c0((time-startTime)/(endTime-startTime),&values,3,controlData,startIndex);
        sampled.x=values.x;
        sampled.y=values.y;
        sampled.z=values.z;
        cached=sampled;
    }
    *output=cached;
    lastTime=time;
    return true;
}
}   // namespace f4m_141c38fa0
