// src/f4staging/f4blk_140310000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140312360
namespace f4m_140312360 {
class TESEffectShader
{
public:
    float AnimateValue(float afCurrentValue, float afTimeDelta, float afTime, bool abFade, float afFadeIn,
        float afFadeOut, float afFullTime, float afFullValue, float afPersistentValue, float afMinFadeRate);
};

// src: PC_PDB_2019 0x140312360
float TESEffectShader::AnimateValue(float afCurrentValue, float afTimeDelta, float afTime, bool abFade,
    float afFadeIn, float afFadeOut, float afFullTime, float afFullValue, float afPersistentValue,
    float afMinFadeRate)
{
    float value;
    if (abFade && afTime > afFadeIn + afFullTime)
    {
        value = 0.0f;
        if (afFadeOut > value)
        {
            float fadeRate = afPersistentValue != value ? afPersistentValue : afFullValue;
            fadeRate /= afFadeOut;
            fadeRate = fadeRate >= afMinFadeRate ? fadeRate : afMinFadeRate;
            const float fadedValue = afCurrentValue - fadeRate * afTimeDelta;
            if (fadedValue >= value)
                value = fadedValue;
        }
    }
    else if (!(afTime >= afFadeIn))
    {
        value = afFullValue;
        const float fadedValue = (afTimeDelta / afFadeIn) * value + afCurrentValue;
        if (value >= fadedValue)
            value = fadedValue;
    }
    else if (!((afTime -= afFadeIn) >= afFullTime))
    {
        value = afFullValue;
    }
    else if (!((afTime -= afFullTime) >= afFadeOut))
    {
        const float valueDifference = afFullValue - afPersistentValue;
        const float fadeRange = valueDifference < 0.0f ? -valueDifference : valueDifference;
        const float fadedValue = afCurrentValue - fadeRange * (afTimeDelta / afFadeOut);
        value = afPersistentValue > fadedValue ? afPersistentValue : fadedValue;
    }
    else
    {
        value = afPersistentValue;
    }
    return value;
}
}   // namespace f4m_140312360

// @f4 0x140312b10
namespace f4m_140312b10 {
class NiColorA {
public:
	float r;
	float g;
	float b;
	float a;

	NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
	NiColorA(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}

	NiColorA& operator+=(const NiColorA& kOther) {
		r += kOther.r;
		g += kOther.g;
		b += kOther.b;
		a += kOther.a;
		return *this;
	}
	NiColorA& operator-=(const NiColorA& kOther) {
		r -= kOther.r;
		g -= kOther.g;
		b -= kOther.b;
		a -= kOther.a;
		return *this;
	}
	NiColorA& operator*=(float fScalar) {
		r *= fScalar;
		g *= fScalar;
		b *= fScalar;
		a *= fScalar;
		return *this;
	}
	NiColorA operator+(const NiColorA& kOther) const {
		NiColorA kResult = *this;
		kResult += kOther;
		return kResult;
	}
	NiColorA operator-(const NiColorA& kOther) const {
		NiColorA kResult = *this;
		kResult -= kOther;
		return kResult;
	}
	NiColorA operator*(float fScalar) const {
		NiColorA kResult = *this;
		kResult *= fScalar;
		return kResult;
	}
};

// src: PC_PDB_2019 0x140312b10
NiColorA FUN_140312b10(const float* apKeyTimes, const NiColorA* apKeyValues, unsigned int auiNumKeys, float afCurrentTime)
{
	NiColorA kResult;
	if (auiNumKeys != 0) {
		float fLastTime = apKeyTimes[auiNumKeys - 1];
		float fFirstTime = apKeyTimes[0];
		float fTime = afCurrentTime;
		if (fTime > fLastTime) {
			fTime = fLastTime;
		} else if (fTime < fFirstTime) {
			fTime = fFirstTime;
		}

		unsigned int uiHigh = 0;
		while (uiHigh < auiNumKeys && fTime > apKeyTimes[uiHigh]) {
			uiHigh++;
		}
		unsigned int uiLow = 0;
		if (uiHigh != 0) {
			uiLow = uiHigh - 1;
		}

		float fLowTime = apKeyTimes[uiLow];
		float fHighTime = apKeyTimes[uiHigh];
		if (fLowTime != fHighTime) {
			float fT = (fTime - fLowTime) / (fHighTime - fLowTime);
			kResult = apKeyValues[uiLow] + (apKeyValues[uiHigh] - apKeyValues[uiLow]) * fT;
		} else {
			kResult = apKeyValues[uiLow];
		}
	}
	return kResult;
}
}   // namespace f4m_140312b10
