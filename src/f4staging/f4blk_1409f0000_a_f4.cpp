// src/f4staging/f4blk_1409f0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x1409fa080
namespace f4m_1409fa080 {
class TESForm {
public:
    virtual ~TESForm();

private:
    unsigned char formData[0x18];
};

class TESObjectCELL : public TESForm {};

class TESWorldSpace : public TESForm {
public:
    enum { kNoMapCoordinateAdjustment = 0x40 };
    void AdjustMapMarkerCoord(NiPoint3&, bool);

    unsigned char worldData[0x68];
    unsigned char worldFlags;
};

class TESObjectREFR : public TESForm {
public:
    TESWorldSpace* GetWorldspace();

    unsigned char referenceData[0x98];
    TESObjectCELL* parentCell;
};

class PlayerCharacter : public TESObjectREFR {
public:
    void SetPlayerMapMarker(const NiPoint3&, TESForm*);
};

extern "C" PlayerCharacter* DAT_145aa4388;

class WorldCameraMode {
public:
    static TESWorldSpace* DetermineMapWorld();
};

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned int*);

public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t, unsigned int, bool);
};

class PipboyCommandResult {
public:
    PipboyCommandResult(unsigned int, bool, bool);

private:
    void* resultData;
    unsigned int commandID;
    bool succeeded;
    bool complete;
};

class PipboyCommand {
public:
    virtual ~PipboyCommand();
    virtual const PipboyCommandResult* DoExecute() = 0;

protected:
    unsigned int commandID;
    unsigned char commandData[0x1c];
};

class SetCustomMapMarkerCommand : public PipboyCommand {
public:
    const PipboyCommandResult* DoExecute() override;

private:
    float x, y;
    bool localMap;
};

// src: PC_PDB_2019 0x1409fa080
const PipboyCommandResult* SetCustomMapMarkerCommand::DoExecute()
{
    TESForm* area;
    if (localMap) {
        if (DAT_145aa4388->GetWorldspace())
            area = DAT_145aa4388->GetWorldspace();
        else
            area = DAT_145aa4388->parentCell;
    } else {
        area = WorldCameraMode::DetermineMapWorld();
    }
    if (area) {
        NiPoint3 position = { x, y, 0.0f };
        if (!localMap && !(static_cast<TESWorldSpace*>(area)->worldFlags & TESWorldSpace::kNoMapCoordinateAdjustment))
            static_cast<TESWorldSpace*>(area)->AdjustMapMarkerCoord(position, true);
        DAT_145aa4388->SetPlayerMapMarker(position, area);
    }
    void* storage = MemoryManager::GetSingleton().Allocate(sizeof(PipboyCommandResult), 0, false);
    return storage ? new (storage) PipboyCommandResult(commandID, true, false) : nullptr;
}
}   // namespace f4m_1409fa080
