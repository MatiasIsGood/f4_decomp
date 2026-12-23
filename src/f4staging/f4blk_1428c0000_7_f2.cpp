// src/f4staging/f4blk_1428c0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1428c7180
namespace f4m_1428c7180 {
// Reference: saved FO3 particle color interpolation source (read-only), adapted to target's cache and alpha propagation.
struct MyColorA {float r,g,b,a;};
struct Point3ParameterData {float field0,field4,field8,m_fXValue,m_fYValue,field14,field18,field1c;};
struct Type {const char* name;const Type* base;};extern const Type DAT_145c0bf40;
struct AlphaTarget {void FUN_14281a880(float,bool);};
struct Objects {
unsigned int field0;
unsigned int field4;
unsigned int field8;
unsigned int fieldc;
unsigned int field10;
unsigned int field14;
unsigned int field18;
unsigned int field1c;
unsigned int field20;
unsigned int field24;
unsigned int field28;
unsigned int field2c;
unsigned int field30;
unsigned int field34;
unsigned int field38;
unsigned int field3c;
unsigned int field40;
unsigned int field44;
unsigned int field48;
unsigned int field4c;
unsigned int field50;
unsigned int field54;
unsigned int field58;
unsigned int field5c;
unsigned int field60;
unsigned int field64;
unsigned int field68;
unsigned int field6c;
unsigned int field70;
unsigned int field74;
unsigned int field78;
unsigned int field7c;
unsigned int field80;
unsigned int field84;
unsigned int field88;
unsigned int field8c;
unsigned int field90;
unsigned int field94;
unsigned int field98;
unsigned int field9c;
unsigned int fielda0;
unsigned int fielda4;
unsigned int fielda8;
unsigned int fieldac;
unsigned int fieldb0;
unsigned int fieldb4;
unsigned int fieldb8;
unsigned int fieldbc;
unsigned int fieldc0;
unsigned int fieldc4;
unsigned int fieldc8;
unsigned int fieldcc;
unsigned int fieldd0;
unsigned int fieldd4;
unsigned int fieldd8;
unsigned int fielddc;
unsigned int fielde0;
unsigned int fielde4;
unsigned int fielde8;
unsigned int fieldec;
unsigned int fieldf0;
unsigned int fieldf4;
unsigned int fieldf8;
unsigned int fieldfc;
unsigned int field100;
unsigned int field104;
unsigned int field108;
unsigned int field10c;
unsigned int field110;
unsigned int field114;
unsigned int field118;
unsigned int field11c;
unsigned int field120;
unsigned int field124;
AlphaTarget** data;};
struct NiPSysData {virtual void slot0();virtual void slot1();virtual const Type* GetType()const;
 unsigned int field8,fieldc,field10;unsigned short m_usNumParticles,field16;
unsigned int field18;
unsigned int field1c;
unsigned int field20;
unsigned int field24;
unsigned int field28;
unsigned int field2c;
unsigned int field30;
unsigned int field34;
unsigned int field38;
unsigned int field3c;
MyColorA* m_pkParticleColors;
unsigned int field48;
unsigned int field4c;
unsigned int field50;
unsigned int field54;
unsigned int field58;
unsigned int field5c;
unsigned int field60;
unsigned int field64;
unsigned int field68;
unsigned int field6c;
unsigned int field70;
unsigned int field74;
unsigned int field78;
unsigned int field7c;
unsigned int field80;
unsigned int field84;
unsigned int field88;
unsigned int field8c;
Point3ParameterData* m_pkParticleInfo;
unsigned int field98;
unsigned int field9c;
unsigned int fielda0;
unsigned int fielda4;
unsigned int fielda8;
unsigned int fieldac;
Objects* objects;
 bool IsKindOf(const Type* want)const{for(const Type* t=GetType();t;t=t->base)if(t==want)return true;return false;}
};
struct BSPSysSimpleColorModifierCand {
unsigned int field0;
unsigned int field4;
unsigned int field8;
unsigned int fieldc;
unsigned int field10;
unsigned int field14;
unsigned int field18;
unsigned int field1c;
unsigned int field20;
unsigned int field24;
unsigned int field28;
unsigned int field2c;
MyColorA m_kColor1,m_kColor2,m_kColor3;float m_fFadeInPercent,m_fFadeOutPercent,m_fColor1End,m_fColor2Start,m_fColor2End,m_fColor3Start;bool dirty;
 void FUN_1428c7520();bool FUN_1428c7180(float,NiPSysData*);
};
bool BSPSysSimpleColorModifierCand::FUN_1428c7180(float fTime, NiPSysData* pkData)

{

    unsigned short usNumParticlesTmp;

    MyColorA* pkColors8;

    float fRangeVal;

    float fRange4;

    unsigned short us4;

    float fNormAge3;

    Point3ParameterData* pkInfo3;

    float kFLerp1;

    float fLerp4;

    float fFadeOutLerpA;

    float fFadeInLerp3;

    Point3ParameterData* pkParticleInfo3;



    pkColors8 = pkData->m_pkParticleColors;

    if (!pkColors8)

        return true;



    if(dirty){FUN_1428c7520();dirty=false;}
    fRange4 = m_fColor2Start - m_fColor1End;

    fRangeVal = m_fColor3Start - m_fColor2End;



    usNumParticlesTmp = pkData->m_usNumParticles;

    for (us4 = 0; us4 < usNumParticlesTmp; us4++)

    {

        pkParticleInfo3 = pkData->m_pkParticleInfo;

        pkInfo3 = &pkParticleInfo3[us4];

        fNormAge3 = pkInfo3->m_fXValue / pkInfo3->m_fYValue;



        if (fRange4 != 0.0 && fNormAge3 < m_fColor2Start)

        {

            if (fNormAge3 < m_fColor1End)

            {

                pkColors8[us4].r = m_kColor1.r;

                pkColors8[us4].g = m_kColor1.g;

                pkColors8[us4].b = m_kColor1.b;

            }

            else

            {

                kFLerp1 = (fNormAge3 - m_fColor1End) / fRange4;

                pkColors8[us4].r = m_kColor1.r + (m_kColor2.r - m_kColor1.r) * kFLerp1;

                pkColors8[us4].g = m_kColor1.g + (m_kColor2.g - m_kColor1.g) * kFLerp1;

                pkColors8[us4].b = m_kColor1.b + (m_kColor2.b - m_kColor1.b) * kFLerp1;

            }

        }

        else if (fRangeVal != 0.0 && fNormAge3 > m_fColor2End)

        {

            if (fNormAge3 > m_fColor3Start)

            {

                pkColors8[us4].r = m_kColor3.r;

                pkColors8[us4].g = m_kColor3.g;

                pkColors8[us4].b = m_kColor3.b;

            }

            else

            {

                fLerp4 = (fNormAge3 - m_fColor2End) / fRangeVal;

                pkColors8[us4].r = m_kColor2.r + (m_kColor3.r - m_kColor2.r) * fLerp4;

                pkColors8[us4].g = m_kColor2.g + (m_kColor3.g - m_kColor2.g) * fLerp4;

                pkColors8[us4].b = m_kColor2.b + (m_kColor3.b - m_kColor2.b) * fLerp4;

            }

        }

        else

        {

            pkColors8[us4].r = m_kColor2.r;

            pkColors8[us4].g = m_kColor2.g;

            pkColors8[us4].b = m_kColor2.b;

        }



        if (m_fFadeOutPercent != 0.0 && fNormAge3 > m_fFadeOutPercent)

        {

            fFadeOutLerpA = (fNormAge3 - m_fFadeOutPercent) / (1.0f - m_fFadeOutPercent);

            pkColors8[us4].a = m_kColor2.a + (m_kColor3.a - m_kColor2.a) * fFadeOutLerpA;

        }

        else if (m_fFadeInPercent != 0.0 && fNormAge3 < m_fFadeInPercent)

        {

            float alpha=m_kColor1.a;float change=m_kColor2.a-alpha;fFadeInLerp3=fNormAge3/m_fFadeInPercent;change*=fFadeInLerp3;pkColors8[us4].a=alpha+change;
        }

        else

        {

            pkColors8[us4].a = m_kColor2.a;

        }

    }

    if(!pkData->IsKindOf(&DAT_145c0bf40))return true;
    {
        for(unsigned short i=0;i<usNumParticlesTmp;++i)pkData->objects->data[i]->FUN_14281a880(pkColors8[i].a,false);
    }
    return true;
}
}   // namespace f4m_1428c7180

// @f4 0x1428c7dd0
namespace f4m_1428c7dd0 {
extern "C" bool FUN_141c64ff0(void* self, void* other);

struct Cls_1428c7dd0 {
    uint8_t unk00[0x30];
    float field30;
    float field34;
    float field38;
    float field3c;
};

extern "C" bool FUN_1428c7dd0(Cls_1428c7dd0* self, Cls_1428c7dd0* other)
{
    if (!FUN_141c64ff0(self, other)) {
        return false;
    }
    if (other->field30 != self->field30) {
        return false;
    }
    if (other->field34 != self->field34) {
        return false;
    }
    if (other->field38 != self->field38) {
        return false;
    }
    if (other->field3c != self->field3c) {
        return false;
    }
    return true;
}
}   // namespace f4m_1428c7dd0
