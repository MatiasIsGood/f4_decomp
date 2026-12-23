// src/f4staging/f4blk_142840000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14284cc30
namespace f4m_14284cc30 {
// src: PC_PDB_2019 0x14284cc30

struct ImageSpaceBaseData;
class ImageSpaceData;
struct ImageSpaceModData;

// src: PDB 1.10.155 (the constructor, methods Blend, WeightedAdd, parameter names, members at their offsets, the size, 0x58)
struct ImageSpaceBaseData
{
	ImageSpaceBaseData();

	static void WeightedAdd(ImageSpaceBaseData& aOp1AndDest, const ImageSpaceBaseData& aOp2, float afOp2Weigtht);
	static void Blend(ImageSpaceBaseData& aDest, const ImageSpaceBaseData& aOp1, const ImageSpaceBaseData& aOp2, float afWeigtht);

	float fHDRDataA[9];
	float fCinematicDataA[3];
	float fTintDataA[4];
	float fDOFDataA[6];
};

// src: PDB 1.10.155 (methods Endian, members at their offsets, the size, 0x50)
struct ImageSpaceModData
{
	void Endian();

	float fDataA[20];
};

// src: PDB 1.10.155 (methods ApplyBaseModifier, ApplyModifierData, ApplyModifierDataLimited, ClearModData, NormalizeColors, SetBaseData, parameter names, members at their offsets, the size, 0xb0)
class ImageSpaceData
{
public:
	void ClearModData();
	void SetBaseData(const ImageSpaceBaseData* apBaseData);
	void NormalizeColors();
	void ApplyBaseModifier(const ImageSpaceBaseData& aMult, const ImageSpaceBaseData& aAdd, float afStrength);
	void ApplyModifierData(const ImageSpaceModData& aData);
	void ApplyModifierDataLimited(const ImageSpaceModData& aData);

	ImageSpaceBaseData kBaseData;
	ImageSpaceModData kModData;
	float fHighestTintAmount;
	float fHighestFadeAmount;
};


// src: PDB 1.10.155 (the overload and its parameters), with the body of the game's own copy 0x14000c460
inline float BSMAX(float fA, float fB)
{
	return fA > fB ? fA : fB;
}

void ImageSpaceData::NormalizeColors()
{
	if (kBaseData.fTintDataA[0] > 0.0f)
	{
		kBaseData.fTintDataA[1] *= 1.0f / kBaseData.fTintDataA[0];
		kBaseData.fTintDataA[2] *= 1.0f / kBaseData.fTintDataA[0];
		kBaseData.fTintDataA[3] *= 1.0f / kBaseData.fTintDataA[0];
		kBaseData.fTintDataA[0] = fHighestTintAmount;
	}

	if (kModData.fDataA[0] > 0.0f)
	{
		kModData.fDataA[1] *= 1.0f / kModData.fDataA[0];
		kModData.fDataA[2] *= 1.0f / kModData.fDataA[0];
		kModData.fDataA[3] *= 1.0f / kModData.fDataA[0];
		kModData.fDataA[0] = fHighestFadeAmount;
	}

	// Q14: the two BSMAX stores are written in both branches of this test, kept for the bytes (the PDB lists no such shaping;
	// written once after the test or once before it, the target DIFFERS)
	if (kModData.fDataA[13] == 0.0f)
	{
		kModData.fDataA[13] = kBaseData.fDOFDataA[0];
		kModData.fDataA[14] = kBaseData.fDOFDataA[1];
		kModData.fDataA[15] = kBaseData.fDOFDataA[2];
		kModData.fDataA[18] = kBaseData.fDOFDataA[3];
		kModData.fDataA[16] = BSMAX(kBaseData.fDOFDataA[4], kModData.fDataA[16]);
		kModData.fDataA[17] = BSMAX(kBaseData.fDOFDataA[5], kModData.fDataA[17]);
	}
	else
	{
		kModData.fDataA[16] = BSMAX(kBaseData.fDOFDataA[4], kModData.fDataA[16]);
		kModData.fDataA[17] = BSMAX(kBaseData.fDOFDataA[5], kModData.fDataA[17]);
	}
}
}   // namespace f4m_14284cc30
