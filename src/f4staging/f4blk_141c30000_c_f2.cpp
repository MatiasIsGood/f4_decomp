// src/f4staging/f4blk_141c30000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x141c3c470
namespace f4m_141c3c470 {
// Source: FNV nimaterialcolorcontroller.cpp, adapted to current target fields and two color slots.
struct Color {float r,g,b; void Clamp(){if(r<0)r=0;else if(r>1)r=1;if(g<0)g=0;else if(g>1)g=1;if(b<0)b=0;else if(b>1)b=1;}};
extern const float DAT_142e1cc08;
extern const Color DAT_145c0a048;
struct Material {char fields[0x120];Color a,b;};
struct Target {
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
virtual Material* GetMaterial();};
struct Interpolator {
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
virtual bool Update(float,Target*,Color&);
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
virtual bool AlwaysUpdate() const;
};
struct UpdateData {float time;};
struct Controller {virtual void slot0();int references,padC;unsigned short flags,pad12;float frequency,phase,lo,hi,start,last,weight,time;int pad34;Target* target;void* next;Interpolator* interp;unsigned short channel;
 bool GetManagerControlled() const {return (bool)((flags>>5)&1);}
 bool FUN_141c25c70(float);
 void FUN_141c3c470(UpdateData&);
};
void Controller::FUN_141c3c470(UpdateData& data){
 if(GetManagerControlled())time=DAT_142e1cc08;
 else if(FUN_141c25c70(data.time)&&(!interp||!interp->AlwaysUpdate()))return;
 if(interp){Color value;if(interp->Update(time,target,value)){
 Color color; color.r=value.r;color.g=value.g;color.b=value.b;color.Clamp();
 if(target){Material* material=target->GetMaterial();if(channel&1){material->a=color;material->b=DAT_145c0a048;}else{material->a=DAT_145c0a048;material->b=color;}}
 }}
}
}   // namespace f4m_141c3c470

// @f4 0x141c3cfc0
#pragma push_macro("FOUR")
#pragma push_macro("RESERVED")
namespace f4m_141c3cfc0 {
extern const float DAT_142e1cc08; // Invalid animation time (-FLT_MAX).

class NiPointLight;
class NiCamera;
class NiUpdateData {
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags, RenderObjects, FadeNodeDepth;
};

#define RESERVED(n) virtual void Reserved##n();
#define FOUR(a,b,c,d) RESERVED(a) RESERVED(b) RESERVED(c) RESERVED(d)
class NiObject : public NiRefObject {
public:
    FOUR(2,3,4,5) FOUR(6,7,8,9) FOUR(10,11,12,13) FOUR(14,15,16,17)
    RESERVED(18) RESERVED(19)
    virtual NiPointLight* IsNodePointLight();
    FOUR(21,22,23,24) FOUR(25,26,27,28) FOUR(29,30,31,32)
    FOUR(33,34,35,36) FOUR(37,38,39,40) RESERVED(41)
};
class NiObjectNET : public NiObject {};
class NiPointLight : public NiObjectNET {
public:
    char lightData[0x128];
    NiPoint3 radius;
    void SetRadius(float value) {
        radius.x = value;
        radius.y = value;
        radius.z = value;
    }
};
class NiInterpolator : public NiObject {
public:
    RESERVED(42) RESERVED(43)
    virtual bool Update(float time, NiObjectNET* target, float& value);
    FOUR(45,46,47,48) FOUR(49,50,51,52) FOUR(53,54,55,56)
    virtual bool AlwaysUpdate() const;
};
class NiTimeController : public NiObject {
public:
    virtual void Update(NiUpdateData&);
    RESERVED(43) RESERVED(44) RESERVED(45)
    virtual float ComputeScaledTime(float time);
    unsigned short flags;
    float frequency, phase, lowKeyTime, highKeyTime, startTime;
    float lastTime, weightedLastTime, scaledTime;
    NiObjectNET* target;
    NiTimeController* next;

    bool GetFlag(unsigned short mask, unsigned int shift) const {
        return ((flags & mask) >> shift) != 0;
    }
    bool DontDoUpdate(float time) {
        if (!GetFlag(0x08, 3) || (time == lastTime && !GetFlag(0x80, 7)))
            return true;
        if (GetFlag(0x40, 6)) {
            float scaled = ComputeScaledTime(time);
            if (scaled == scaledTime && !GetFlag(0x80, 7))
                return true;
            scaledTime = scaled;
        }
        flags &= ~0x80;
        return false;
    }
};
class NiFloatInterpController : public NiTimeController {
public:
    NiInterpolator* interpolator;
};
class NiLightRadiusController : public NiFloatInterpController {
public:
    virtual void Update(NiUpdateData& arUpdateData);
};
#undef FOUR
#undef RESERVED

// src: PC_PDB_2019 0x141c3cfc0
void NiLightRadiusController::Update(NiUpdateData& arUpdateData) {
    if (GetFlag(0x20, 5))
        scaledTime = DAT_142e1cc08;
    bool skip = DontDoUpdate(arUpdateData.fTime);
    if (interpolator && (!skip || interpolator->AlwaysUpdate())) {
        float fvalue = 0.0f;
        if (interpolator->Update(scaledTime, target, fvalue) && target) {
            NiPointLight* light = target->IsNodePointLight();
            if (light)
                light->SetRadius(fvalue);
        }
    }
}
}   // namespace f4m_141c3cfc0
#pragma pop_macro("FOUR")
#pragma pop_macro("RESERVED")
