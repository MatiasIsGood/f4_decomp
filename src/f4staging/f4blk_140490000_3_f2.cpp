// src/f4staging/f4blk_140490000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x140493650
namespace f4m_140493650 {
extern "C" float DAT_142c4b1f0;

struct FUN_140493650_Struct {
    uint8_t unk000[0x1bc];
    float unk1bc;
    float unk1c0;
    float unk1c4;
    float unk1c8;
};

extern "C" bool FUN_140493650(FUN_140493650_Struct* self)
{
    if (self->unk1c0 != 0.0f)
        goto fail;
    if (self->unk1c4 != 0.0f)
        goto fail;
    if (self->unk1c8 != 0.0f)
        goto fail;
    if (self->unk1bc != DAT_142c4b1f0)
        goto fail;
    return true;
fail:
    return false;
}
}   // namespace f4m_140493650

// @f4 0x1404936d0
namespace f4m_1404936d0 {
// src: PC_PDB_2019 0x1404936d0
// Applies world-map offset and scale to a map marker coordinate.

// Q5: private types the shared headers lack; layouts from the PDB.
struct NiPoint2 {
	float x;
	float y;
};

struct WORLD_MAP_OFFSET_DATA {
	float fMapScale;
	float fOffsetX;
	float fOffsetY;
	float fOffsetZ;
};

extern const float g_142c48d60;
extern const float g_142c4b1a0;

class TESWorldSpace {
public:
	void AdjustMapMarkerCoord(NiPoint3& aMapCoord, bool abInverse);

private:
	uint8_t _pad0[0x1bc];
	WORLD_MAP_OFFSET_DATA WorldMapOffsetData;
	uint8_t _pad1[0x1d8 - 0x1cc];
	NiPoint2 MinimumCoords;
	NiPoint2 MaximumCoords;
};

void TESWorldSpace::AdjustMapMarkerCoord(NiPoint3& aMapCoord, bool abInverse)
{
	if (abInverse) {
		aMapCoord.x -= WorldMapOffsetData.fOffsetX;
		aMapCoord.y -= WorldMapOffsetData.fOffsetY;
		aMapCoord.z -= WorldMapOffsetData.fOffsetZ;
	}

	float fScale = WorldMapOffsetData.fMapScale;
	if (fScale != g_142c48d60 && fScale != 0.0f) {
		NiPoint3 kCenter;
		kCenter.x = MinimumCoords.x + MaximumCoords.x;
		kCenter.y = MinimumCoords.y + MaximumCoords.y;
		kCenter.z = 0.0f;
		kCenter.x *= g_142c4b1a0;
		kCenter.y *= g_142c4b1a0;

		NiPoint3 kDelta;
		kDelta.x = aMapCoord.x - kCenter.x;
		kDelta.y = aMapCoord.y - kCenter.y;
		kDelta.z = aMapCoord.z - kCenter.z;

		float fFactor = abInverse ? (g_142c48d60 / fScale) : fScale;
		kDelta.x *= fFactor;
		kDelta.y *= fFactor;
		kDelta.z *= fFactor;

		aMapCoord.x = kCenter.x + kDelta.x;
		aMapCoord.y = kCenter.y + kDelta.y;
		aMapCoord.z = kCenter.z + kDelta.z;
	}

	if (!abInverse) {
		aMapCoord.x += WorldMapOffsetData.fOffsetX;
		aMapCoord.y += WorldMapOffsetData.fOffsetY;
		aMapCoord.z += WorldMapOffsetData.fOffsetZ;
	}
}
}   // namespace f4m_1404936d0
