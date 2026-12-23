// src/f4staging/f4blk_140d30000_f_o2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdlib.h>

// @f4 0x140d3f5c0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140d3f5c0 {
#define NIPOINT3_SPECIAL_MEMBERS

class TESFile;
class TESWorldSpace;
class TESObjectLAND;
class ExtraDataList;
class NavMeshArray;
class TESObjectREFR;
class GridCellArray;

// src: PC_PDB_2019
class BSFixedString {
public:
    BSFixedString(const char* text);
    ~BSFixedString();

private:
    const char* data;
};

// src: modding community
class TESForm {
public:
    virtual ~TESForm();

    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// src: PC_PDB_2019
class TESFullName {
public:
    virtual ~TESFullName();

    BSFixedString fullName;
};


// src: PC_PDB_2019
class TESObjectCELL : public TESForm, public TESFullName {
public:
    void GetWorldXandY(float& x, float& y) const;
    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const { if (IsInterior()) return 0; return pWorldSpace; }

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    ExtraDataList* spExtraList;
    void* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    struct {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase count;
    } ReferencesA;
    void* spAutoWater;
    struct {
        void* allocationContext;
        unsigned int size;
        unsigned int capacity;
        unsigned int freeCount;
        unsigned int freeIndex;
        const void* sentinel;
        void* allocator;
        void* entries;
    } WaterSet;
    BSSpinLock kSpinLock;
    union {
        TESWorldSpace* pWorldSpace;
        unsigned int iTempDataOffset;
    };
};

// src: PC_PDB_2019
class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* LoadCell(int x, int y) throw();
};

// src: PC_PDB_2019
class TESDataHandler {
public:
    TESForm* GetFormOfTypeAtIndex(unsigned char type, unsigned int index);
    TESWorldSpace* GetExtCellDataFromFileByEditorID(const char* editorID, int& x, int& y);
    TESObjectCELL* GetCellFromCellCoord(int x, int y, TESWorldSpace* world, bool load) throw();
    void SetMasterFileLargeBuffer(int size);
};

// src: PC_PDB_2019
class GridCellArray {
public:
    void AttachAllLand3D();
};

// src: PC_PDB_2019
class TES {
public:
    void CancelMasterFileLoads();
    void ResumeMasterFileLoads();
    void LoadInterior(TESObjectCELL* cell, const NiPoint3* position);
    void LeaveInterior(const NiPoint3* position);
    void InitGridCells(const NiPoint3& position, bool attach);

    TESObjectCELL* bufferedCell;
    GridCellArray* distantGrid;
    GridCellArray* loadedGrid;
    GridCellArray* gridCells;
};

// src: PC_PDB_2019
class BGSStoryTeller {
public:
    void RunStartUpQuests();
};

// src: PC_PDB_2019
class Main {
public:
    static void DoBeforeNewOrLoad();
};

namespace SendHUDMessage {
    void ShowHUD();  // src: PC_PDB_2019
}

extern TES* DAT_145aa4288;
extern TESDataHandler* DAT_1458cf080;
extern BGSStoryTeller* DAT_1458d0778;
extern bool DAT_145aa425c;
extern const char* DAT_14378e8b8;
extern const char* DAT_14378e8d0;
extern const char* DAT_14378e8e8;
extern const char* DAT_14378e900;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern const float DAT_142c4cfe8;
extern const float DAT_142c8692c;

namespace {

// src: PC_PDB_2019
struct FindStartingWorld {
    TESWorldSpace* world;
    BSFixedString editorID;
};

}  // namespace

TESForm* FUN_140152eb0(const char* editorID);
void FUN_1400f7a90(TES* tes, TESWorldSpace* world, bool load);
void FUN_140d43940(TESDataHandler* dataHandler, unsigned int type, FindStartingWorld& func) throw();

namespace {

// src: PC_PDB_2019 0x140d3f5c0
bool Main_InitStartCell(TESObjectCELL*& apOutStartCell)
{
    DAT_145aa4288->CancelMasterFileLoads();
    bool initGrid = true;
    apOutStartCell = nullptr;
    NiPoint3 pos(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8);

    if (strlen(DAT_14378e8b8)) {
        apOutStartCell = static_cast<TESObjectCELL*>(FUN_140152eb0(DAT_14378e8b8));
        if (!apOutStartCell) {
            int iy;
            int ix;
            ix = 0;
            iy = 0;
            TESWorldSpace* world = DAT_1458cf080->GetExtCellDataFromFileByEditorID(DAT_14378e8b8, ix, iy);
            if (world) {
                Main::DoBeforeNewOrLoad();
                SendHUDMessage::ShowHUD();
                DAT_145aa425c = true;
                DAT_1458d0778->RunStartUpQuests();
                FUN_1400f7a90(DAT_145aa4288, world, true);
                pos.x = static_cast<float>(ix * 4096) + DAT_142c4cfe8;
                pos.y = static_cast<float>(iy * 4096) + DAT_142c4cfe8;
                pos.z = 0.0f;
                DAT_145aa4288->LeaveInterior(&pos);
                apOutStartCell = DAT_1458cf080->GetCellFromCellCoord(ix, iy, world, false);
                goto finish;
            }
        }
    } else if (strlen(DAT_14378e8e8) && strlen(DAT_14378e900)) {
        int ix = atoi(DAT_14378e8e8);
        int iy = atoi(DAT_14378e900);
        TESWorldSpace* world = static_cast<TESWorldSpace*>(DAT_1458cf080->GetFormOfTypeAtIndex(0x4a, 0));
        FindStartingWorld func = {world, DAT_14378e8d0};
        FUN_140d43940(DAT_1458cf080, 0x4a, func);
        if (world) {
            apOutStartCell = world->LoadCell(ix, iy);
            if (!apOutStartCell) {
                apOutStartCell = DAT_1458cf080->GetCellFromCellCoord(ix, iy, world, true);
            }
        }
    }

    if (apOutStartCell) {
        Main::DoBeforeNewOrLoad();
        SendHUDMessage::ShowHUD();
        DAT_145aa425c = true;
        if (apOutStartCell) {
            if (apOutStartCell->IsInterior()) {
                DAT_145aa4288->LoadInterior(apOutStartCell, &pos);
            } else {
                FUN_1400f7a90(DAT_145aa4288, apOutStartCell->GetWorldSpace(), true);
                apOutStartCell->GetWorldXandY(pos.x, pos.y);
                pos.x += DAT_142c8692c;
                pos.y += DAT_142c8692c;
                pos.z = 0.0f;
                DAT_145aa4288->LeaveInterior(&pos);
            }
            initGrid = false;
        }
        DAT_1458cf080->SetMasterFileLargeBuffer(-1);
        if (initGrid) {
            DAT_145aa4288->InitGridCells(pos, true);
            DAT_145aa4288->gridCells->AttachAllLand3D();
        }
    }

finish:
    DAT_145aa4288->ResumeMasterFileLoads();
    return apOutStartCell == nullptr;
}

}  // namespace
}   // namespace f4m_140d3f5c0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
