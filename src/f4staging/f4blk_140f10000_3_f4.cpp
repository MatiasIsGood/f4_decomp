// src/f4staging/f4blk_140f10000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "BSHandleRefObject.h"

// @f4 0x140f13180
#pragma push_macro("VF1")
#pragma push_macro("VF8")
namespace f4m_140f13180 {
#define VF1(n) virtual void vf##n();
#define VF8(a) VF1(a##0) VF1(a##1) VF1(a##2) VF1(a##3) VF1(a##4) VF1(a##5) VF1(a##6) VF1(a##7)

enum PROCESS_TYPE { PT_NONE = -1 };

class TESObjectCELL;
class TESFile;
class ExtraDataList;
class BGSEncounterZone;
class Actor;
class TESObjectREFR;
class HandleManager;

template <unsigned A, unsigned B>
class BSUntypedPointerHandle {
public:
    unsigned iBits;
};

template <class T, class Base>
class BSPointerHandle : public Base {
public:
    BSPointerHandle() { this->iBits = 0; }
    BSPointerHandle(const BSPointerHandle &other) { this->iBits = other.iBits; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class TESForm {
public:
    virtual ~TESForm();
    void SetNeedToChangeProcess(bool abChange);
    TESFile *GetFile(int aiIndex) const;
    char pad08[8];
    unsigned iFormFlags;
    unsigned iFormID;
    unsigned short usInGameFormFlags;
    unsigned char ucFormType;
    char pad1b[5];
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }
    bool IsIgnored() const { return (iFormFlags >> 21) & 1; }
};

class BGSEncounterZone {
public:
    char pad[0x32];
    unsigned char cFlags;
};

class TESObjectCELL {
public:
    void RemoveReference(TESObjectREFR *apRef);
    char pad[0x44];
    unsigned char cellState;
};

class ExtraDataList {
public:
    BSSimpleList<ObjectHandle> *GetDroppedItemList();
    void SetItemDropper(ObjectHandle ahDropper);
    void RemoveDroppedItemList();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    VF8(a0) VF8(a1) VF8(a2) VF8(a3) VF8(a4) VF8(a5) VF8(a6) VF8(a7)
    VF8(b0) VF8(b1) VF8(b2) VF8(b3) VF8(b4) VF8(b5) VF8(b6) VF8(b7)
    VF8(c0) VF8(c1) VF8(c2) VF8(c3) VF8(c4) VF8(c5) VF8(c6)
    VF1(d0) VF1(d1) VF1(d2) VF1(d3) VF1(d4) VF1(d5) VF1(d6)
    virtual bool IsDead(bool abNotEssential) const;
    VF1(e0) VF1(e1) VF1(e2) VF1(e3) VF1(e4) VF1(e5) VF1(e6) VF1(e7) VF1(e8) VF1(e9) VF1(e10)
    virtual void Resurrect(bool abResetInventory, bool abAttach3D);
    bool GetRefRespawns() const;
    BGSEncounterZone *GetEncounterZone() const;
    bool GetEditorDead() const;
    bool GetQuestObject() const;
    void MarkAsDeleted();
    ObjectHandle GetHandle();
    char pad30[0xb8 - 0x30];
    TESObjectCELL *pParentCell;
    char padc0[0x100 - 0xc0];
    ExtraDataList *spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
};

class AIProcess {
public:
    struct Package {
        char pad[0x24];
        unsigned char ucType;
    };
    bool IsAFollower() const;
    void SetFollower(bool abFlag);
    char pad00[0x20];
    Package *pPackage;
};

template <class T, class Owner>
class NiTFlags {
public:
    T uiFlags;
    void SetBit(T aBit, bool abSet) {
        if (abSet)
            uiFlags |= aBit;
        else
            uiFlags &= ~aBit;
    }
};

class Actor : public TESObjectREFR {
public:
    bool GetEssential(bool abIncludeProtected) const;
    bool ShouldReset(unsigned auiCurrentTime, bool abAllowHigh) const;
    PROCESS_TYPE GetCurrentProcessType() const;
    ActorHandle GetActorHandle();
    void DeleteCurrentProcess();
    bool ChangeProcessLevel(bool &abDeleteMeOut, bool abImmediate, bool abNeedToAdd);
    bool MovetoLow(bool abTempChangeListadd);
    char pad110[0x2d0 - 0x110];
    NiTFlags<unsigned int, Actor> m_uFlags;
    char pad2d4[0x300 - 0x2d4];
    AIProcess *pCurrentProcess;
};

template <class T>
class NiPointer {
public:
    T *pObject;
    NiPointer() : pObject(0) {}
    ~NiPointer() {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer &operator=(T *apObject) {
        T *pOld = pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return pObject; }
    T *operator->() const { return pObject; }
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                                NiPointer<T> &spSmartPointerOut);
};

struct HandleEntry {
    unsigned int iHandleEntryBits;
    BSHandleRefObject *pPointer;
};
extern HandleEntry DAT_1438cd030[];

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        HandleEntry &rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T *>(rEntry.pPointer);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != (iBits & 0x3e00000) ||
            (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex)
            spSmartPointerOut = 0;
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.pObject != 0;
}

class ProcessLists {
public:
    void AddReference(ActorHandle ahActor, PROCESS_TYPE aWhichList);
    void RemoveReference(ActorHandle ahActor, PROCESS_TYPE aWhichList);
};

struct BSTObjectArenaScrapAlloc {};

template <class T, class Alloc, unsigned N>
class BSTObjectArena {
public:
    unsigned Add(T &&amValue);
};

class TES {
public:
    bool IsCellLoaded(TESObjectCELL *apCell, bool abIgnorebuffered);
};

class Calendar {
public:
    unsigned GetHoursPassed() const;
};

// BSSimpleList<ObjectHandle>::IsEmpty and RemoveHead (the shared header has no members)
extern bool FUN_1400b3420(const BSSimpleList<ObjectHandle> *self);
extern void FUN_1400b5510(BSSimpleList<ObjectHandle> *self, void *apDeallocateFn, void *apArg);
// TESObjectREFR::GetPersistFlagValue and Actor::GetProcessLevel
extern bool FUN_1403f4da0(const TESObjectREFR *self);
extern int FUN_140db8920(const Actor *self);
extern TES *DAT_145aa4288;
extern Calendar *DAT_1458d0ac0;

// captures of the lambda, in order
struct CleanupClosure {
    ProcessLists *pProcessLists;
    BSTObjectArena<ObjectHandle, BSTObjectArenaScrapAlloc, 32> *pDeleteList;
};

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

// src: PC_PDB_2019 0x140f13180
BSContainer::ForEachResult FUN_140f13180(const CleanupClosure *self, const ObjectHandle &ahItem, bool &abRemove) {
    NiPointer<TESObjectREFR> spitem;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahItem, spitem);
    Actor *pActor = 0;
    if (spitem)
        pActor = spitem->ucFormType == 0x41 ? static_cast<Actor *>(spitem.pObject) : 0;
    if (!pActor) {
        abRemove = true;
    } else if (!pActor->IsIgnored() && pActor->eModelState != 4 &&
               !(pActor->pParentCell && pActor->pParentCell->cellState == 2)) {
        if (pActor->IsDead(false) && !pActor->GetEssential(true) && pActor->GetRefRespawns() &&
            !DAT_145aa4288->IsCellLoaded(pActor->pParentCell, false) &&
            pActor->ShouldReset(DAT_1458d0ac0->GetHoursPassed(), false)) {
            BGSEncounterZone *pZone = pActor->GetEncounterZone();
            if (!(pZone && (pZone->cFlags & 1))) {
                if (!pActor->GetEditorDead())
                    pActor->Resurrect(true, false);
                BSSimpleList<ObjectHandle> *pList = pActor->spExtraList->GetDroppedItemList();
                while (pList) {
                    if (FUN_1400b3420(pList)) {
                        pActor->spExtraList->RemoveDroppedItemList();
                        break;
                    }
                    NiPointer<TESObjectREFR> spdropref;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pList->m_item, spdropref);
                    if (spdropref) {
                        spdropref->spExtraList->SetItemDropper(ObjectHandle());
                        if (!spdropref->GetQuestObject())
                            spdropref->MarkAsDeleted();
                    }
                    FUN_1400b5510(pList, 0, 0);
                }
                abRemove = true;
                pActor->m_uFlags.SetBit(0x200, false);
            }
        } else if (pActor->IsDisabled()) {
            if (pActor->pCurrentProcess)
                self->pProcessLists->RemoveReference(pActor->GetActorHandle(), pActor->GetCurrentProcessType());
            pActor->DeleteCurrentProcess();
            abRemove = true;
            pActor->m_uFlags.SetBit(0x200, false);
        } else if (pActor->iFormFlags & 0x20000) {
            pActor->SetNeedToChangeProcess(false);
            abRemove = true;
            pActor->m_uFlags.SetBit(0x200, false);
            if (pActor->IsDeleted() && !pActor->GetFile(-1) && !FUN_1403f4da0(pActor)) {
                if (pActor->pCurrentProcess)
                    self->pProcessLists->RemoveReference(pActor->GetActorHandle(), pActor->GetCurrentProcessType());
                self->pDeleteList->Add(pActor->GetHandle());
            } else if (pActor->IsDeleted() || pActor->IsDisabled()) {
                if (pActor->pCurrentProcess) {
                    pActor->MovetoLow(false);
                    self->pProcessLists->RemoveReference(pActor->GetActorHandle(), pActor->GetCurrentProcessType());
                    pActor->DeleteCurrentProcess();
                }
            } else if (pActor->pCurrentProcess && pActor->pCurrentProcess->IsAFollower()) {
                if (!(pActor->pCurrentProcess->pPackage &&
                      static_cast<unsigned char>(pActor->pCurrentProcess->pPackage->ucType - 1) <= 1)) {
                    pActor->pCurrentProcess->SetFollower(false);
                    self->pProcessLists->AddReference(pActor->GetActorHandle(),
                                                      static_cast<PROCESS_TYPE>(FUN_140db8920(pActor)));
                }
            } else {
                bool bDeleteMeOut;
                pActor->ChangeProcessLevel(bDeleteMeOut, false, true);
                if (bDeleteMeOut) {
                    if (pActor->pParentCell)
                        pActor->pParentCell->RemoveReference(pActor);
                    self->pDeleteList->Add(pActor->GetHandle());
                } else if (pActor->iFormFlags & 0x20000) {
                    pActor->SetNeedToChangeProcess(false);
                }
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140f13180
#pragma pop_macro("VF1")
#pragma pop_macro("VF8")
