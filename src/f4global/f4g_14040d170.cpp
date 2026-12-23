#include "Actor.h"
#include "AIProcess.h"
#include "NiPointer.h"

class BGSLocation;
class BGSSaveLoadGame;
class ExtraDataList;
class NiAVObject;
class ProcessLists;
class TES;
class TESWorldSpace;
class TaskQueueInterface;
class bhkCharacterController;

class NiNode;
class NiRTTI;
class NiAVObject : public NiRefObject {
  public:
    virtual const NiRTTI *GetRTTI() const;
    virtual const NiNode *IsNodeConst() const;
    virtual NiNode *IsNode();
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
extern ObjectRefHandle DAT_1438cce04;
// CreateHandle fills the result address supplied before the reference argument.
extern ObjectRefHandle *FUN_14000a8a0(ObjectRefHandle *result, TESObjectREFR *apRef);

static inline bool IsPersistent(const TESForm *form) { return (form->iFormFlags >> 10) & 1; }
static inline bool IsInitiallyDisabled(const TESForm *form) { return (form->iFormFlags >> 11) & 1; }
static inline bool DontSave(const TESForm *form) { return (form->sInGameFormFlags >> 6) & 1; }
class TESObjectCELL : public TESForm {
  public:
    char cellData[0x20];
    unsigned char ucCellFlags;
    char cellState[3];
    unsigned char cCellState;
    char cellContents[0x83];
    TESWorldSpace *pWorldSpace;

    bool IsSkyCell() const { return (iFormFlags >> 13) & 1; }
    bool IsInterior() const { return ucCellFlags & 1; }
    bool IsAttached() const { return cCellState == 8; }
    TESWorldSpace *GetWorldSpace() const { return IsInterior() ? 0 : pWorldSpace; }
};

struct LOADED_REF_DATA {
    char loadedData[0x20];
    unsigned char bHavokLoaded : 1;
};

// The reference uses virtual slots beyond the form interface.
struct ReferenceMethods {
    void *formAndReferenceMethods[106];
    // The virtual call passes the object first and the result buffer second.
    NiPoint3 *(*GetStartingLocation)(const TESObjectREFR *, NiPoint3 *);
    void *positionMethods[29];
    void (*Set3D)(TESObjectREFR *, NiAVObject *, bool);
    void *modelMethods[3];
    NiAVObject *(*Get3D)(const TESObjectREFR *);
    void *sceneMethods[49];
    TESObjectCELL *(*GetSaveParentCell)(const TESObjectREFR *);
    void (*SetParentCell)(TESObjectREFR *, TESObjectCELL *);
    bool (*IsDead)(const TESObjectREFR *, bool);
};
static inline ReferenceMethods *Methods(TESObjectREFR *ref) {
    return *reinterpret_cast<ReferenceMethods **>(ref);
}
static inline bool QHavokLoaded(const TESObjectREFR *ref) {
    if (ref->pLoadedData)
        return ref->pLoadedData->bHavokLoaded;
    return false;
}
inline Actor *AsActor(TESObjectREFR *apRef) {
    return apRef->cFormType == 0x41 ? static_cast<Actor *>(apRef) : 0;
}

extern BGSLocation *FUN_14040eff0(const TESObjectREFR *self);
extern bool FUN_14063bbe0(const TESObjectREFR &arRefr, bool aEnable);
extern void FUN_140480b20(TESObjectREFR *self, TESObjectREFR *apRef);
extern TESObjectCELL *FUN_1404968a0(TESWorldSpace *self);
extern TESObjectCELL *FUN_140066950(const TESWorldSpace *self, unsigned int auiKey);
extern void FUN_140436aa0(unsigned int auiFormID, bool abLoaded);
extern bool FUN_1400f73a0(TES *self, TESObjectCELL *apCell, bool abIgnorebuffered);
extern bool FUN_140023f30(const ExtraDataList *self, unsigned char acType);
extern void FUN_140095e90(ExtraDataList *self);
extern void FUN_140153b50(TESForm *self, bool abDeath);
extern TESForm *FUN_140096380(ExtraDataList *self);
extern void FUN_140096330(ExtraDataList *self, TESObjectREFR *apRef);
extern void FUN_1404959e0(TESWorldSpace *self, TESObjectREFR *apRef);
extern void FUN_1403df920(TESObjectCELL *self, TESObjectREFR *apRef, bool abOnTop);
extern void FUN_140d5a6e0(TaskQueueInterface *self, TESObjectREFR *apRef);
extern bhkCharacterController *FUN_140d73a00(const Actor *self);
extern void FUN_141d98640(bhkCharacterController *self, const NiPoint3A &arPos);
extern void FUN_140495980(TESWorldSpace *self, TESObjectREFR *apRef);
extern void FUN_1404965f0(TESWorldSpace *self, TESObjectREFR *apRef);
extern void FUN_140da7470(Actor *self, bool abMoving);
extern void FUN_140e29120(AIProcess *self);
extern void FUN_1403b6420(TESObjectCELL *self, TESObjectREFR *apRef);
extern void FUN_140f097d0(ProcessLists *self, Actor *apActor);
extern void FUN_140401810(const TESObjectREFR *self);
extern void FUN_140401640(const TESObjectREFR *self);
extern void FUN_140d5a7b0(TaskQueueInterface *self, TESObjectREFR *apRef);
extern void FUN_140d59fc0(TaskQueueInterface *self, TESObjectREFR *apRef);
extern int FUN_1400678c0(float afVal);
extern TESObjectCELL *FUN_140495a00(const TESWorldSpace *self);
extern void FUN_140cdc9d0(BGSSaveLoadGame *self, TESForm *apForm, bool abUnloadWhileLoadingSaveGame);
extern void FUN_140d241c0(const ObjectRefHandle &ahRef);
extern void FUN_140434c70(const NiPointer<TESObjectREFR> &ahRef, BGSLocation *apOldLoc,
                          BGSLocation *apNewLoc);
// The door handle travels by address in the second argument.
extern void FUN_140e3ccc0(AIProcess *self, const ObjectRefHandle &ahDoor, bool abWithoutAnimation);

// Finds the nodes of a moved actor's 3D that need new parents.
struct FixupRootNode {
    Actor *&rpActor;
    NiNode *&rpRootNode;
    FixupRootNode(Actor *&arpActor, NiNode *&arpRootNode) : rpActor(arpActor), rpRootNode(arpRootNode) {}
};
extern void FUN_14041dd70(NiNode *apRoot, FixupRootNode &arFunctor);

extern TES *DAT_145aa4288;
extern TaskQueueInterface *DAT_145ac64f0;
extern ProcessLists *DAT_1458cee98;
extern TESObjectREFR *DAT_145aa4388;
extern BGSSaveLoadGame *DAT_145a73360;
extern __declspec(thread) int DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
class BSAutoMemoryContext {
  public:
    int iOldContext;
    BSAutoMemoryContext(int aiContext) : iOldContext(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~BSAutoMemoryContext() { DAT_146a8c9c0 = iOldContext; }
};

inline float Floor(float afValue) {
    float ftruncated = static_cast<float>(static_cast<int>(afValue));
    if (!(afValue - ftruncated >= 0.0f))
        ftruncated -= 1.0f;
    return ftruncated;
}
inline unsigned int MakeCellKey(int aiX, int aiY) {
    return (static_cast<unsigned int>(static_cast<short>(aiX)) << 16) | static_cast<unsigned short>(aiY);
}

// The static TESObjectREFR entry takes the reference first, with no implicit object.
// src: PC_PDB_2019 0x14040d170
void MoveRefToNewSpace(TESObjectREFR *apRef, TESObjectCELL *apInterior, TESWorldSpace *apWorld) {
    Actor *pactor = AsActor(apRef);
    BGSLocation *poldlocation = 0;
    if (pactor)
        poldlocation = FUN_14040eff0(pactor);

    bool bnotify = FUN_14063bbe0(*apRef, false);
    FUN_140480b20(apRef, 0);
    if (apInterior && !apInterior->IsInterior())
        apInterior = 0;
    if (apInterior || apWorld) {

        bool bremove = false;
        bool bsamecell = false;
        // The save parent supplies the world when the reference has no live cell.
        TESObjectCELL *parent = apRef->pParentCell;
        bool battach = false;
        bool bdetach = false;
        TESWorldSpace *poldworld = 0;
        if (!parent)
            parent = Methods(apRef)->GetSaveParentCell(apRef);
        if (parent)
            poldworld = parent->GetWorldSpace();
        TESObjectCELL *poldcell = apRef->pParentCell;
        TESObjectCELL *pnewcell;
        if (apWorld) {
            if (poldcell && poldcell->IsSkyCell())
                pnewcell = FUN_1404968a0(apWorld);
            else {
                int ix = static_cast<int>(Floor(apRef->data.Location.x)) >> 12;
                int iy = static_cast<int>(Floor(apRef->data.Location.y)) >> 12;
                pnewcell = FUN_140066950(apWorld, MakeCellKey(ix, iy));
            }
        } else {
            pnewcell = apInterior;
        }

        if (pnewcell && pnewcell->IsAttached()) {
            if (!(poldcell && poldcell->IsAttached())) {
                if (Methods(apRef)->Get3D(apRef) || IsInitiallyDisabled(apRef))
                    FUN_140436aa0(apRef->iFormID, true);
            }
        } else {
            if (poldcell && poldcell->IsAttached())
                FUN_140436aa0(apRef->iFormID, false);
            if (!pnewcell || !FUN_1400f73a0(DAT_145aa4288, pnewcell, false))
                Methods(apRef)->Set3D(apRef, 0, true);
        }
        if (pnewcell && poldcell && Methods(apRef)->Get3D(apRef) &&
            (pnewcell->IsInterior() || poldcell->IsInterior()) &&
            FUN_140023f30(apRef->spExtraList.pPtr, 0x5c)) {
            NiNode *prootnode = Methods(apRef)->Get3D(apRef)->IsNode();
            if (prootnode) {
                FixupRootNode kfunctor(pactor, prootnode);
                FUN_14041dd70(prootnode, kfunctor);
            }
        }
        if (Methods(apRef)->IsDead(apRef, false)) {
            FUN_140095e90(apRef->spExtraList.pPtr);
            FUN_140153b50(apRef, false);
        }

        if (apInterior) {
            {
                BSAutoMemoryContext kcontext(100);
                if (poldcell != apInterior) {
                    bdetach = true;
                    if (!AsActor(apRef)) {
                        if (!FUN_140096380(apRef->spExtraList.pPtr))
                            FUN_140096330(apRef->spExtraList.pPtr, apRef);
                    }
                    if (poldworld && IsPersistent(apRef))
                        FUN_1404959e0(poldworld, apRef);
                    if (!FUN_1400f73a0(DAT_145aa4288, apInterior, false) && !IsPersistent(apRef) &&
                        !AsActor(apRef)) {
                        bremove = true;
                    } else {
                        bool bhadhavok = QHavokLoaded(apRef);
                        FUN_1403df920(apInterior, apRef, false);
                        if (!bhadhavok && QHavokLoaded(apRef))
                            bdetach = false;
                    }
                } else {
                    bsamecell = true;
                }
                if (FUN_1400f73a0(DAT_145aa4288, apInterior, true))
                    battach = true;
            }
            if (bsamecell && battach)
                FUN_140d5a6e0(DAT_145ac64f0, apRef);
        } else {
            if (poldcell && poldcell->IsInterior())
                bdetach = true;
            if (poldworld != apWorld) {
                if (!AsActor(apRef)) {
                    if (!FUN_140096380(apRef->spExtraList.pPtr))
                        FUN_140096330(apRef->spExtraList.pPtr, apRef);
                }
            }
            if (IsPersistent(apRef) && poldworld != apWorld && !(pnewcell == poldcell && poldcell)) {
                if (poldworld)
                    FUN_1404959e0(poldworld, apRef);
                FUN_140495980(apWorld, apRef);
            }
            if (pnewcell) {
                if (pnewcell == poldcell) {
                    bsamecell = true;
                } else {
                    if (!FUN_1400f73a0(DAT_145aa4288, pnewcell, false) && !IsPersistent(apRef) &&
                        !AsActor(apRef)) {
                        bremove = true;
                    } else if (pnewcell->IsSkyCell()) {
                        FUN_1404965f0(pnewcell->GetWorldSpace(), apRef);
                    } else {
                        FUN_1403df920(pnewcell, apRef, false);
                    }
                    if (FUN_1400f73a0(DAT_145aa4288, pnewcell, true)) {
                        if (poldworld != apWorld) {
                            battach = true;
                            bdetach = true;
                            if (pactor) {
                                FUN_140da7470(pactor, true);
                                if (pactor->pCurrentProcess)
                                    FUN_140e29120(pactor->pCurrentProcess);
                            }
                        } else if (bdetach && poldcell && FUN_1400f73a0(DAT_145aa4288, poldcell, true)) {
                            FUN_140d5a6e0(DAT_145ac64f0, apRef);
                        }
                    }
                }
            } else {
                if (poldcell)
                    FUN_1403b6420(poldcell, apRef);
                if (!IsPersistent(apRef) && !AsActor(apRef))
                    bremove = true;
            }
        }

        if (bsamecell && pactor) {
            bhkCharacterController *pcontroller = FUN_140d73a00(pactor);
            if (pcontroller)
                FUN_141d98640(pcontroller, pactor->data.Location);
        }
        if (pactor && !battach && !(apRef->pParentCell == poldcell && poldcell)) {
            if (pnewcell || IsPersistent(pactor))
                FUN_140f097d0(DAT_1458cee98, pactor);
            else
                bremove = true;
        }
        if (Methods(apRef)->Get3D(apRef) && pnewcell) {
            if (pnewcell->cCellState == 7 || pnewcell->cCellState == 8)
                FUN_140401640(apRef);
            else
                FUN_140401810(apRef);
        }

        bool bdetached;
        if (bdetach && Methods(apRef)->Get3D(apRef)) {
            bdetached = true;
            FUN_140d5a7b0(DAT_145ac64f0, apRef);
        } else {
            bdetached = false;
        }
        if (battach) {
            const bool binit =
                (!QHavokLoaded(apRef) && pactor && Methods(apRef)->Get3D(apRef) && pnewcell->IsAttached() &&
                 pactor->pCurrentProcess && pactor->pCurrentProcess->ucProcessLevel < 2) ||
                bdetached;
            if (!binit)
                FUN_140d5a6e0(DAT_145ac64f0, apRef);
            else
                FUN_140d59fc0(DAT_145ac64f0, apRef);
        }

        if (!DontSave(apRef) && apRef != DAT_145aa4388) {
            if (apRef->pParentCell != poldcell) {
                apRef->AddChange(8);
            } else if (!poldcell) {
                NiPoint3 startingLocation;
                Methods(apRef)->GetStartingLocation(apRef, &startingLocation);
                const int ix = FUN_1400678c0(apRef->data.Location.x);
                if (FUN_1400678c0(startingLocation.x) != ix)
                    apRef->AddChange(8);
                else {
                    const int iy = FUN_1400678c0(apRef->data.Location.y);
                    if (FUN_1400678c0(startingLocation.y) != iy)
                        apRef->AddChange(8);
                }
            }
        }

        if (bremove) {
            if (Methods(apRef)->Get3D(apRef) || apRef->eModelState == 1)
                Methods(apRef)->Set3D(apRef, 0, true);
            TESObjectCELL *persistentCell = apWorld ? FUN_140495a00(apWorld) : poldcell;
            Methods(apRef)->SetParentCell(apRef, persistentCell);
            if (pactor && pactor->pCurrentProcess)
                FUN_140e3ccc0(pactor->pCurrentProcess, ObjectRefHandle(DAT_1438cce04), false);
            apRef->AddChange(8);
            FUN_140cdc9d0(DAT_145a73360, apRef, false);
            Methods(apRef)->SetParentCell(apRef, 0);
            ObjectRefHandle handle;
            if (!(apRef->m_uiRefCount & 0x3ff))
                handle = DAT_1438cce04;
            else
                FUN_14000a8a0(&handle, apRef);
            FUN_140d241c0(handle);
        }
    }

    if (bnotify && Methods(apRef)->Get3D(apRef))
        FUN_14063bbe0(*apRef, true);
    if (pactor) {
        BGSLocation *pnewlocation = FUN_14040eff0(pactor);
        if (poldlocation != pnewlocation) {
            NiPointer<TESObjectREFR> spref(apRef);
            FUN_140434c70(spref, poldlocation, pnewlocation);
        }
    }
}
