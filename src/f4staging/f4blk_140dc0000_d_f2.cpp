// src/f4staging/f4blk_140dc0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"

// @f4 0x140dcd290
namespace f4m_140dcd290 {
class TESCondition
{
public:
	bool IsTrue(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef) const;
};

class PackageLocation
{
public:
	bool IsAtLocation(Actor* apActor, unsigned int auiRadius);
};

struct VENDOR_DATA
{
	unsigned short usStartHour;
	unsigned short usEndHour;
	unsigned int uiLocationRadius;
	unsigned char pad08[8];
	PackageLocation* pVendorLocation;
};

class TESFaction
{
public:
	bool IsVendor() const { return (uiFlags >> 14) & 1; }

	unsigned char pad00[0x58];
	unsigned int uiFlags;
	unsigned char pad5c[0xa8 - 0x5c];
	VENDOR_DATA VendorData;
	TESCondition* pVendorConditions;
};

// The current game hour (0-24).
extern float g_145ac73e4;

namespace
{
	// src: PC_PDB_2019 0x140dcd290
	bool ValidateVendorFaction(Actor& arActor, TESFaction* apFaction)
	{
		if (!apFaction || !apFaction->IsVendor())
		{
			return false;
		}
		const VENDOR_DATA* vendorData = &apFaction->VendorData;
		if (!vendorData || g_145ac73e4 <= vendorData->usStartHour || g_145ac73e4 >= apFaction->VendorData.usEndHour)
		{
			return false;
		}
		if (apFaction->pVendorConditions && !apFaction->pVendorConditions->IsTrue(&arActor, &arActor))
		{
			return false;
		}
		PackageLocation* location = vendorData->pVendorLocation;
		if (location)
		{
			return location->IsAtLocation(&arActor, apFaction->VendorData.uiLocationRadius);
		}
		return true;
	}
}
}   // namespace f4m_140dcd290
