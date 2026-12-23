// src/f4staging/f4blk_141c30000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c397d0
namespace f4m_141c397d0 {
struct SplineVector
{
    float x, y, z;
    SplineVector& operator=(const SplineVector& v) { x=v.x; y=v.y; z=v.z; return *this; }
    SplineVector(float a, float b, float c) : x(a), y(b), z(c)
    {}
};
struct SplineQuaternion
{
    float w, x, y, z;
    SplineQuaternion(float a, float b, float c, float d)
    {
        FUN_141ba8a70(a, b, c, d);
    }
    void FUN_141ba8a70(float, float, float, float);
    void FUN_1408067e0();
};
struct SplineTransform
{
    SplineVector translation;
    SplineQuaternion rotation;
    float scale;
    bool Valid() const
    {
        return scale != -3.4028234663852886e+38f || rotation.x != -3.4028234663852886e+38f ||
               translation.x != -3.4028234663852886e+38f;
    }
};
struct SplineData
{
    void FUN_141c357c0(float, float*, unsigned, void*, unsigned);
};
struct SplineWork
{
    unsigned char prefix[0x10];
    float lastTime, reserved, startTime, endTime;
    SplineData* data;
    void* basis;
    SplineTransform transform;
    unsigned translationHandle, rotationHandle, scaleHandle;
    bool FUN_141c397d0(float, void*, SplineTransform&);
};
bool SplineWork::FUN_141c397d0(float time, void*, SplineTransform& output)

{

    if (lastTime == time)

    {

        output = transform;

        if (!transform.Valid())

            return false;

        return true;

    }

    float ratio = (time - startTime) / (endTime - startTime);

    float values[4];

    if (translationHandle != 0xffff)

    {

        data->FUN_141c357c0(ratio, values, 3, basis, translationHandle);

        transform.translation = SplineVector(values[0], values[1], values[2]);

    }

    if (rotationHandle != 0xffff)

    {

        data->FUN_141c357c0(ratio, values, 4, basis, rotationHandle);

        SplineQuaternion quat(values[0], values[1], values[2], values[3]);

        quat.FUN_1408067e0();

        transform.rotation = quat;

    }

    if (scaleHandle != 0xffff)

    {

        data->FUN_141c357c0(ratio, values, 1, basis, scaleHandle);

        transform.scale = values[0];

    }

    output = transform;

    if (!transform.Valid())

        return false;

    lastTime = time;

    return true;

}
}   // namespace f4m_141c397d0

// @f4 0x141c39ba0
namespace f4m_141c39ba0 {
struct TransformInterpolator {
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual void slot25();
virtual void slot26();
virtual void slot27();
virtual void slot28();
virtual void slot29();
virtual void slot30();
virtual void slot31();
virtual void slot32();
virtual void slot33();
virtual void slot34();
virtual void slot35();
virtual void slot36();
virtual void slot37();
virtual void slot38();
virtual void slot39();
virtual void slot40();
virtual void slot41();
virtual void slot42();
virtual void slot43();
virtual void slot44();
virtual void slot45();
virtual void slot46();
virtual void slot47();
virtual void slot48();
virtual void slot49();
virtual void slot50();
virtual void slot51();
virtual void slot52();
virtual void slot53();
virtual void slot54();
virtual void slot55();
virtual void slot56();
virtual void slot57();
virtual void slot58();
virtual void slot59();
virtual void slot60();
virtual unsigned GetNumCPs(unsigned short);
 unsigned char reserved[0x28];float x;unsigned char gap[12];float y;unsigned char gap2[8];float z;
 bool FUN_141c39ba0(unsigned short);
};
bool TransformInterpolator::FUN_141c39ba0(unsigned short channel) {
 switch(channel){
 case 0:if(GetNumCPs(channel)>0)return false;return x != -3.4028234663852886e+38f;
 case 1:if(GetNumCPs(channel)>0)return false;return y != -3.4028234663852886e+38f;
 case 2:if(GetNumCPs(channel)>0)return false;return z != -3.4028234663852886e+38f;
 default:return false;
 }
}
}   // namespace f4m_141c39ba0
