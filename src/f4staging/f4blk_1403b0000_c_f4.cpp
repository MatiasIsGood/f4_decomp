// src/f4staging/f4blk_1403b0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x1403bcfc0
namespace f4m_1403bcfc0 {
// src: PC_PDB_2019 0x1403bcfc0
// Shared/TESForms/World/TESObjectCELL.cpp
// Drops the precalculated combined references and clears the calculation dates.

class TESObjectLAND;
class NavMeshArray;
class TESWorldSpace;
class LOADED_CELL_DATA;
class BGSLightingTemplate;

class BaseExtraList
{
public:
    bool RemoveExtra(unsigned char aType);
};

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();
};

class ExtraDataList
{
public:
    uint64_t unk00;           // +0x00
    BaseExtraList extraList;  // +0x08
    uint64_t unk10;           // +0x10
    uint64_t unk18;           // +0x18
    BSReadWriteLock lock;     // +0x20
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

struct BSTArrayOfReferences
{
    uint64_t unk00;  // +0x00
    uint64_t unk08;  // +0x08
    uint64_t unk10;  // +0x10
};

struct WaterSetStorage
{
    uint64_t unk00;  // +0x00
    uint64_t unk08;  // +0x08
    uint64_t unk10;  // +0x10
    uint64_t unk18;  // +0x18
    uint64_t unk20;  // +0x20
    uint64_t unk28;  // +0x28
};

class TESForm
{
public:
    uint64_t unk00;  // +0x00
    uint64_t unk08;  // +0x08
    uint64_t unk10;  // +0x10
    uint64_t unk18;  // +0x18
};

class TESFullName
{
public:
    uint64_t unk00;  // +0x00
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    void ReAddCombinedObjectRefs();
    void ClearPreCalcedData();

    uint64_t unk28;                         // +0x28
    BSSpinLock GrassCreateLock;             // +0x30
    BSSpinLock GrassTaskLock;               // +0x38
    unsigned short sCellFlags;              // +0x40
    unsigned short sCellGameFlags;          // +0x42
    unsigned char cCellState;               // +0x44
    bool bAutoWaterLoaded;                  // +0x45
    bool bCellDetached;                     // +0x46
    ExtraDataList* spExtraList;             // +0x48
    void* pCellData;                        // +0x50
    TESObjectLAND* pCellLand;               // +0x58
    float fWaterHeight;                     // +0x60
    NavMeshArray* pNavMeshes;               // +0x68
    BSTArrayOfReferences ReferencesA;       // +0x70
    uint64_t spAutoWater;                   // +0x88
    WaterSetStorage WaterSet;               // +0x90
    BSSpinLock kSpinLock;                   // +0xC0
    TESWorldSpace* pWorldSpace;             // +0xC8
    LOADED_CELL_DATA* pLoadedData;          // +0xD0
    BGSLightingTemplate* pLightingTemplate; // +0xD8
    uint64_t hVisibilityData;               // +0xE0
    unsigned int RootVisibilityCellID;      // +0xE8
    unsigned short usVisCalcDate;           // +0xEC
    unsigned short usPreCombineDate;        // +0xEE
};

extern bool DAT_1436e9c18;

void TESObjectCELL::ClearPreCalcedData()
{
    if (DAT_1436e9c18)
    {
        ReAddCombinedObjectRefs();

        ExtraDataList* pExtraList = spExtraList;
        {
            BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(pExtraList->lock);
            pExtraList->extraList.RemoveExtra(0xC5);
        }

        usVisCalcDate = 0;
        usPreCombineDate = 0;
    }
}
}   // namespace f4m_1403bcfc0
