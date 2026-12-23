#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "Actor.h"

class BGSSoundDescriptorForm;
class BGSTerrainManager;
class TESWorldSpace;

class TESObjectCELL {
public:
    unsigned char pad_0000[0x40];
    unsigned short sCellFlags;   // 0x40

    bool IsInterior() const { return (sCellFlags & 1) != 0; }
};

class BGSTerrainManager {
public:
    enum UPDATE_TYPE { UT_0, UT_1, UT_2 };
    void Update(const NiPoint3 &aViewPos, const UPDATE_TYPE &aeUpdateType, bool abExteriorPreload);
};

class DoorTeleportData {
public:
    unsigned char pad_0000[0x24];
    unsigned char cFlags;   // 0x24

    bool GetNoAutosave() const { return ((cFlags >> 1) & 1) != 0; }
};

class PlayerCharacter : public Actor {};

class TESObjectDOOR {
public:
    unsigned char pad_0000[0x120];
    BGSSoundDescriptorForm *pCloseSound;   // 0x120

    static void DoorTeleportPlayerArrivalCallback(__int64 aiArrivalData);
};

struct NiTransform {
    float m_Rotate[12];
    NiPoint3 m_Translate;   // 0x30
    float m_fScale;
};

struct NiAVObject {
    unsigned char pad_0000[0x70];
    NiTransform m_kWorld;   // 0x70
};

template <class T> struct NiPointer {
    T *m_pObject;
    T *operator->() const { return m_pObject; }
};

class BSSceneGraph {
public:
    unsigned char pad_0000[0x140];
    NiPointer<NiAVObject> spCamera;   // 0x140 (NiPointer<NiCamera>; only the NiAVObject part is read)
};

class ProcessLists {
public:
    unsigned char pad_0000[0x217];
    bool bUpdateActorsInPlayerCell;   // 0x217
};

extern PlayerCharacter *DAT_145aa4388;
extern BSSceneGraph *DAT_145aa4358;
extern ProcessLists *DAT_1458cee98;

extern TESWorldSpace *FUN_14040f290(const TESObjectREFR *apThis);
extern bool FUN_140d85f40(Actor *apThis, TESObjectCELL *apCell, TESWorldSpace *apWorld, float afHeading, NiPoint3 &arInOutLocation);
extern void FUN_140d77c50(Actor *apThis, const NiPoint3 &arPos, float fHeading, float fPitch, TESObjectCELL *apInterior, TESWorldSpace *apWorld, bool abUpdateData, bool abFromMount, bool abIgnorePlayerFollowerWarpRestrictions);
extern void FUN_14033dbb0();
extern void FUN_1412be3f0(const BGSSoundDescriptorForm *apSoundForm, bool abOverrideToUIOutputModel);
extern DoorTeleportData *FUN_14047fc20(const TESObjectREFR *apThis);
extern void FUN_1403be790();
extern BGSTerrainManager *FUN_140493070(TESWorldSpace *apThis, bool abAllowCreate);
extern void FUN_1403b8620(TESObjectCELL *apThis);
extern void FUN_140eacef0(PlayerCharacter *apThis);

// TESObjectREFR::GetLocation returns the point by value; the shared header carries no methods.
static inline NiPoint3 GetLocation(const TESObjectREFR *apRef) { return apRef->data.Location; }

// src: PC_PDB_2019 0x14033d9c0
void TESObjectDOOR::DoorTeleportPlayerArrivalCallback(__int64 aiArrivalData)
{
    TESObjectREFR *pDoor = reinterpret_cast<TESObjectREFR *>(aiArrivalData);
    TESObjectCELL *pCell = DAT_145aa4388->pParentCell;
    TESWorldSpace *pWorld = FUN_14040f290(DAT_145aa4388);
    float fHeading = DAT_145aa4388->data.Angle.z;
    float fPitch = DAT_145aa4388->data.Angle.x;
    NiPoint3 moveAheadLoc;
    moveAheadLoc = GetLocation(DAT_145aa4388);
    FUN_140d85f40(DAT_145aa4388, pCell, pWorld, fHeading, moveAheadLoc);
    FUN_140d77c50(DAT_145aa4388, moveAheadLoc, fHeading, fPitch, pCell, pWorld, false, false, false);

    bool bAutosave = true;
    if (pDoor) {
        FUN_14033dbb0();
        BGSSoundDescriptorForm *pSound = reinterpret_cast<TESObjectDOOR *>(pDoor->data.pObjectReference)->pCloseSound;
        if (pSound)
            FUN_1412be3f0(pSound, true);
        if (FUN_14047fc20(pDoor))
            bAutosave = !FUN_14047fc20(pDoor)->GetNoAutosave();
    }

    if (pCell) {
        if (!pCell->IsInterior() && FUN_14040f290(DAT_145aa4388)) {
            FUN_1403be790();
            FUN_140493070(FUN_14040f290(DAT_145aa4388), false)->Update(
                DAT_145aa4358->spCamera->m_kWorld.m_Translate, BGSTerrainManager::UT_2, false);
        } else if (pCell->IsInterior() && DAT_1458cee98->bUpdateActorsInPlayerCell) {
            FUN_1403b8620(DAT_145aa4388->pParentCell);
        }
        if (bAutosave)
            FUN_140eacef0(DAT_145aa4388);
    }
}
