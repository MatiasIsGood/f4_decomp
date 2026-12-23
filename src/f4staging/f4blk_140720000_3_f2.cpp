// src/f4staging/f4blk_140720000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140723660
namespace f4m_140723660 {
// src: PC_PDB_2019 0x140723660

extern unsigned char DAT_1437432d8[];
extern unsigned char DAT_143743128[];
extern "C" bool FUN_140726b70(void* apA, void* apB);

class PackageLocation;

class TESPackageData
{
public:
	virtual ~TESPackageData();
};

class TESFollowPackageData : public TESPackageData
{
public:
	virtual bool Compare(TESPackageData* apCompare);

	PackageLocation* pStartLocation;	// 0x08
	float fTriggerRadius;				// 0x10
};

bool TESFollowPackageData::Compare(TESPackageData* apCompare)
{
	TESFollowPackageData* pCompare = (TESFollowPackageData*)__RTDynamicCast(apCompare, 0, DAT_143743128, DAT_1437432d8, 0);
	if (!pCompare)
		return true;
	if (fTriggerRadius != pCompare->fTriggerRadius)
		return true;
	if (pStartLocation)
	{
		if (FUN_140726b70(pStartLocation, pCompare->pStartLocation))
			return true;
	}
	else
	{
		if (pCompare->pStartLocation != 0)
			return true;
	}
	return false;
}
}   // namespace f4m_140723660

// @f4 0x140723b50
namespace f4m_140723b50 {
extern "C" bool FUN_140725310(void* self, void* other);

extern "C" bool FUN_140723b50(void* self, void* other)
{
    uint8_t* a = reinterpret_cast<uint8_t*>(self);
    uint8_t* b = reinterpret_cast<uint8_t*>(other);
    if (FUN_140725310(a + 8, b + 8)) {
        return true;
    }
    float lhs = *reinterpret_cast<float*>(a);
    float rhs = *reinterpret_cast<float*>(b);
    if (lhs != rhs) {
        return true;
    }
    return false;
}
}   // namespace f4m_140723b50
