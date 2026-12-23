// src/f4staging/f4blk_140eb0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x140ebd140
namespace f4m_140ebd140 {
class BGSLocation {
public:
    void LoadLocation();
    void UnloadLocation();

    unsigned char locationData[0x108];
    volatile int loadCount;
};

class TESObjectCELL {
public:
    BGSLocation* GetLocation();
};

class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromKey(unsigned int key) const;
    BGSLocation* GetLocationForWorldCoord(const NiPoint3& position) const;
    TESObjectCELL* LoadCell(int x, int y);
};

class TESDataHandler {
public:
    TESObjectCELL* NewCell(const char* editorID, int x, int y, TESWorldSpace* worldSpace);
};

class TES {
public:
    void CancelMasterFileLoads();
    void ResumeMasterFileLoads();
};

class PlayerCharacter {
public:
    void ClearCellsIfTargetNotLoaded(TESObjectCELL* cell, TESWorldSpace* worldSpace);

protected:
    void PositionPlayer(const NiPoint3& position, const NiPoint3& rotation, TESObjectCELL* cell, bool resetWeather);
    void PositionPlayerExterior(const NiPoint3& position, const NiPoint3& rotation, TESWorldSpace* worldSpace,
                                bool resetWeather);
};

class BGSEncounterZone;
void* ResolveCachedOrCreatedData(void* owner);
extern "C" void FUN_140ec4e50(BGSEncounterZone* zone);
extern "C" TES* DAT_145aa4288;
extern "C" TESDataHandler* DAT_1458cf080;
extern "C" PlayerCharacter* DAT_145aa4388;
inline float FloorCoordinate(float coordinate)
{
    const float integral = static_cast<float>(static_cast<int>(coordinate));
    return coordinate - integral >= 0.0f ? integral : integral - 1.0f;
}

// src: PC_PDB_2019 0x140ebd140
void PlayerCharacter::PositionPlayerExterior(const NiPoint3& position, const NiPoint3& rotation,
                                             TESWorldSpace* worldSpace, bool resetWeather)
{
    if (!worldSpace)
        return;

    DAT_145aa4288->CancelMasterFileLoads();
    const int x = static_cast<int>(FloorCoordinate(position.x)) >> 12;
    const int y = static_cast<int>(FloorCoordinate(position.y)) >> 12;
    const unsigned int key = (static_cast<unsigned int>(static_cast<short>(x)) << 16) | static_cast<unsigned short>(y);
    TESObjectCELL* cell = worldSpace->GetCellFromKey(key);
    BGSLocation* location = cell ? cell->GetLocation() : worldSpace->GetLocationForWorldCoord(position);
    if (location && location->loadCount > 0)
        location->LoadLocation();
    else
        location = 0;

    FUN_140ec4e50(static_cast<BGSEncounterZone*>(ResolveCachedOrCreatedData(worldSpace)));
    ClearCellsIfTargetNotLoaded(cell, worldSpace);
    if (!cell) {
        cell = worldSpace->LoadCell(x, y);
        if (!cell)
            cell = DAT_1458cf080->NewCell(0, x, y, worldSpace);
    }

    if (location)
        location->UnloadLocation();
    DAT_145aa4288->ResumeMasterFileLoads();
    if (cell)
        DAT_145aa4388->PositionPlayer(position, rotation, cell, resetWeather);
}
}   // namespace f4m_140ebd140
