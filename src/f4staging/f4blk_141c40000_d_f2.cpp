// src/f4staging/f4blk_141c40000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c4d1d0
namespace f4m_141c4d1d0 {
// src: PC_PDB_2019 0x141c4d1d0

class NiAnimationKey {
public:
	enum KeyType {
		NOINTERP,
		LINKEY,
		BEZKEY,
		TCBKEY,
		EULERKEY,
		STEPKEY,
		NUMKEYTYPES
	};

	float m_fTime;

	float GetTime() const { return m_fTime; }
};

typedef void (*NiBoolInterpFunction)(float fTime, const NiAnimationKey* pkKey0, const NiAnimationKey* pkKey1, void* pvResult);

extern NiBoolInterpFunction DAT_145c0ad90[];

class NiBoolKey : public NiAnimationKey {
public:
	bool m_bBool;

	static bool GenInterp(float fTime, NiBoolKey* pkKeys, KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx,
	                      unsigned char ucSize);

	static const NiAnimationKey* GetKeyAt(const NiBoolKey* pkKeys, unsigned int uiIndex, unsigned char ucSize)
	{
		return reinterpret_cast<const NiAnimationKey*>(reinterpret_cast<const char*>(pkKeys) + uiIndex * ucSize);
	}
};
bool NiBoolKey::GenInterp(float fTime, NiBoolKey* pkKeys, KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx,
                          unsigned char ucSize)
{
	if (uiNumKeys == 1 || fTime == -3.402823466e+38f)
		return pkKeys->m_bBool;

	unsigned int uiIndex = uiLastIdx;
	float fPrevTime = GetKeyAt(pkKeys, uiIndex, ucSize)->GetTime();
	if (!(fTime >= fPrevTime)) {
		fPrevTime = pkKeys->GetTime();
		uiIndex = 0;
	}

	unsigned int uiNext = uiIndex + 1;
	float fNextTime = 0.0f;
	while (uiNext < uiNumKeys) {
		fNextTime = GetKeyAt(pkKeys, uiNext, ucSize)->GetTime();
		if (!(fTime > fNextTime))
			break;
		fPrevTime = fNextTime;
		++uiNext;
		++uiIndex;
	}
	if (uiNext >= uiNumKeys)
		uiNext = uiNumKeys - 1;

	NiBoolInterpFunction pfnInterp = DAT_145c0ad90[eType];
	float fRatio = 1.0f;
	if (fNextTime != fPrevTime)
		fRatio = (fTime - fPrevTime) / (fNextTime - fPrevTime);

	bool bResult;
	pfnInterp(fRatio, GetKeyAt(pkKeys, uiIndex, ucSize), GetKeyAt(pkKeys, uiNext, ucSize), &bResult);
	uiLastIdx = uiIndex;
	return bResult;
}
}   // namespace f4m_141c4d1d0
