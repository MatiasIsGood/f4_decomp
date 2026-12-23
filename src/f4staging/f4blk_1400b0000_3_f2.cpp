// src/f4staging/f4blk_1400b0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1400b32e0
namespace f4m_1400b32e0 {
struct Record32e0 {
    int32_t tag;
    uint32_t unk004;
    uint32_t unk008;
    float value;
    int32_t zero;
};

extern float DAT_142c48d60;

bool FUN_1400b32e0(Record32e0* s) { return s->tag == -1 && DAT_142c48d60 == s->value && s->zero == 0; }
}   // namespace f4m_1400b32e0

// @f4 0x1400b3300
namespace f4m_1400b3300 {
extern float DAT_1436d2870;
extern float DAT_1458d06b0;
extern float DAT_1458d06b4;
extern float DAT_1458d06b8;
extern float DAT_1458d06bc;
extern float DAT_1458d06c0;

struct ExtraLightDataStruct // src: PDB 1.10.155
{
	float fFOV;
	float fFade;
	float fEndDistanceCap;
	float fShadowDepthBias;
	float fSpotNearClip;
	float fVolumetricLightIntensity;
};

struct ExtraLightData // src: PDB 1.10.155
{
	void* vtable;
	void* pNext;
	unsigned short usFlags;
	unsigned char cEtype;
	unsigned char pad[5];
	ExtraLightDataStruct Data;
};

// src: PDB 1.10.155 - ExtraLightData::IsDefault
bool FUN_1400b3300(ExtraLightData* p)
{
	return DAT_1458d06b0 == p->Data.fFOV
	    && DAT_1458d06b4 == p->Data.fFade
	    && DAT_1458d06b8 == p->Data.fEndDistanceCap
	    && DAT_1436d2870 == p->Data.fShadowDepthBias
	    && DAT_1458d06bc == p->Data.fSpotNearClip
	    && DAT_1458d06c0 == p->Data.fVolumetricLightIntensity;
}
}   // namespace f4m_1400b3300

// @f4 0x1400b3360
namespace f4m_1400b3360 {
struct FloatParameters
{
    float values[6];
};

extern float DAT_1458d06b0;
extern float DAT_1458d06b4;
extern float DAT_1458d06b8;
extern float DAT_1436d2870;
extern float DAT_1458d06bc;
extern float DAT_1458d06c0;

bool FUN_1400b3360(const FloatParameters& parameters)
{
    return DAT_1458d06b0 == parameters.values[0] &&
           DAT_1458d06b4 == parameters.values[1] &&
           DAT_1458d06b8 == parameters.values[2] &&
           DAT_1436d2870 == parameters.values[3] &&
           DAT_1458d06bc == parameters.values[4] &&
           DAT_1458d06c0 == parameters.values[5];
}
}   // namespace f4m_1400b3360
