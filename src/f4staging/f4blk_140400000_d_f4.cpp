// src/f4staging/f4blk_140400000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x14040da90
namespace f4m_14040da90 {
class BSHandleRefObject : public NiRefObject {
  public:
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
  public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *apObject) {
        T *pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
    T *m_pObject;
};

extern unsigned DAT_1438cce04;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
  public:
    BSUntypedPointerHandle() : iBits(DAT_1438cce04) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
class TESObjectREFR;
class Actor;
class HandleManager;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct HandleEntry {
    unsigned int iHandleEntryBits;
    BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
  public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
    static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut);
    static HandleType CreateHandle(T *apPtr);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle,
                                                                  NiPointer<T> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T *>(rEntry.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
            spSmartPointerOut = 0;
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}
template <class Interface> class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
  public:
    BSPointerHandleSmartPointer(const typename Interface::HandleType &aHandle) { Interface::GetSmartPointer(aHandle, *this); }
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > ActorSmartPointer;
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > ObjectRefSmartPointer;

typedef BSSimpleList<ObjectRefHandle> ObjectRefHandleList;
extern void FUN_1400b4c40(ObjectRefHandleList *self, void *apDeallocateFn, void *apArg); // BSSimpleList::RemoveAll

class BSReadWriteLock {
  public:
    void LockForRead();
    void UnlockRead();
    unsigned int uiWriterThread;
    unsigned int uiLock;
};
template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T &lock) { lock.LockForRead(); }
    static void Unlock(T &lock) { lock.UnlockRead(); }
};
class BSExtraData;
class BaseExtraList {
  public:
    bool HasExtra(unsigned char acType) const;
    BSExtraData *pHead;
    BSExtraData **ppTail;
    unsigned char *pFlags;
};
class ExtraDataList {
  public:
    bool HasType(unsigned char acType) {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(ExtraRWLock);
        return ExtraData.HasExtra(acType);
    }
    ObjectRefHandle GetAshPileRef();
    bool ShouldPopOutWhenDisabledByParent();
    bool ShouldPopInWhenEnabledByParent();

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

namespace SpecialRefMetaData {
enum FLAG { kDisabled = 1 };
}
class BGSLocation {
  public:
    static void SetRefMetaDataFlag(unsigned int auiRefID, SpecialRefMetaData::FLAG aeFlag, bool abVal);
};

class BGSOutfit;
class NiAVObject;
enum ENUM_FORM_ID { kFormCONT = 0x1f, kFormNPC = 0x2d, kFormACHR = 0x41 };
inline bool TestFlagBit(unsigned int auiFlags, unsigned int auiBit) { return ((auiFlags >> auiBit) & 1) != 0; }
class TESForm {
  public:
    virtual ~TESForm();
    virtual void formVf1(); virtual void formVf2(); virtual void formVf3(); virtual void formVf4();
    virtual void formVf5(); virtual void formVf6(); virtual void formVf7(); virtual void formVf8();
    virtual void formVf9(); virtual void formVf10(); virtual void formVf11(); virtual void formVf12();
    virtual void formVf13(); virtual void formVf14(); virtual void formVf15(); virtual void formVf16();
    virtual void formVf17(); virtual void formVf18(); virtual void formVf19(); virtual void formVf20();
    virtual void formVf21(); virtual void formVf22(); virtual void formVf23(); virtual void formVf24();
    virtual void formVf25(); virtual void formVf26(); virtual void formVf27(); virtual void formVf28();
    virtual void formVf29(); virtual void formVf30(); virtual void formVf31(); virtual void formVf32();
    virtual void formVf33(); virtual void formVf34(); virtual void formVf35(); virtual void formVf36();
    virtual void formVf37(); virtual void formVf38(); virtual void formVf39(); virtual void formVf40();
    virtual void SetAltered(bool abAltered);
    virtual void formVf42(); virtual void formVf43(); virtual void formVf44(); virtual void formVf45();
    virtual void formVf46(); virtual void formVf47(); virtual void formVf48(); virtual void formVf49();
    virtual void formVf50(); virtual void formVf51(); virtual void formVf52(); virtual void formVf53();
    virtual void formVf54(); virtual void formVf55(); virtual void formVf56(); virtual void formVf57();
    virtual void formVf58(); virtual void formVf59(); virtual void formVf60(); virtual void formVf61();
    virtual void formVf62(); virtual void formVf63(); virtual void formVf64(); virtual void formVf65();
    virtual void formVf66(); virtual void formVf67(); virtual void formVf68(); virtual void formVf69();
    virtual void formVf70(); virtual void formVf71(); virtual void formVf72(); virtual void formVf73();
    virtual void formVf74(); virtual void formVf75(); virtual void formVf76(); virtual void formVf77();
    virtual void formVf78(); virtual void formVf79(); virtual void formVf80(); virtual void formVf81();
    virtual void formVf82(); virtual void formVf83(); virtual void formVf84(); virtual void formVf85();
    virtual void formVf86(); virtual void formVf87(); virtual void formVf88(); virtual void formVf89();
    virtual void formVf90(); virtual void formVf91(); virtual void formVf92(); virtual void formVf93();
    virtual void formVf94(); virtual void formVf95(); virtual void formVf96(); virtual void formVf97();
    virtual void formVf98(); virtual void formVf99(); virtual void formVf100(); virtual void formVf101();
    virtual void formVf102(); virtual void formVf103(); virtual void formVf104(); virtual void formVf105();
    virtual void formVf106(); virtual void formVf107(); virtual void formVf108(); virtual void formVf109();
    virtual void AddWornOutfitImpl(BGSOutfit *apOutfit, bool abQueueItem);
    virtual void formVf111(); virtual void formVf112(); virtual void formVf113(); virtual void formVf114();
    virtual void formVf115(); virtual void formVf116(); virtual void formVf117(); virtual void formVf118();
    virtual void formVf119(); virtual void formVf120(); virtual void formVf121(); virtual void formVf122();
    virtual void formVf123(); virtual void formVf124(); virtual void formVf125(); virtual void formVf126();
    virtual void formVf127(); virtual void formVf128(); virtual void formVf129(); virtual void formVf130();
    virtual void formVf131(); virtual void formVf132(); virtual void formVf133(); virtual void formVf134();
    virtual void formVf135(); virtual void formVf136(); virtual void formVf137(); virtual void formVf138();
    virtual void formVf139();
    virtual NiAVObject *Get3D() const;
    virtual void formVf141(); virtual void formVf142(); virtual void formVf143(); virtual void formVf144();
    virtual void formVf145(); virtual void formVf146(); virtual void formVf147(); virtual void formVf148();
    virtual void formVf149(); virtual void formVf150(); virtual void formVf151(); virtual void formVf152();
    virtual void formVf153(); virtual void formVf154(); virtual void formVf155(); virtual void formVf156();
    virtual void formVf157(); virtual void formVf158(); virtual void formVf159(); virtual void formVf160();
    virtual void formVf161(); virtual void formVf162(); virtual void formVf163(); virtual void formVf164();
    virtual void formVf165(); virtual void formVf166(); virtual void formVf167(); virtual void formVf168();
    virtual void formVf169(); virtual void formVf170(); virtual void formVf171(); virtual void formVf172();
    virtual void formVf173(); virtual void formVf174(); virtual void formVf175();
    virtual void Disable();
    virtual void ResetInventory(bool abLeveledOnly);

    void SetDisabled(bool abDisabled);
    bool IsCreated() const;
    bool GetFormFlag(unsigned bit) const { return TestFlagBit(iFormFlags, bit); }
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

    void *pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESObjectCONT : public TESForm {
  public:
    char pad20[0x149 - 0x20];
    char cFlags;
};
class TESNPC : public TESForm {
  public:
    char pad20[0x70 - 0x20];
    int iActorBaseFlags;
    char pad74[0x2b0 - 0x74];
    BGSOutfit *pDefOutfit;
};
class TESObjectCELL {
  public:
    char pad00[0x44];
    unsigned char cCellState;
};
struct __declspec(align(16)) OBJ_REFR {
    char Angle[0x10];
    char Location[0x10];
    TESForm *pObjectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
  public:
    void Enable(bool aResetInventory);
    static bool IsAshPile(const TESForm &arForm);
    void InitFromLeveledItemBase();
    bool HasNonStartsEnabledAlias() const;
    ObjectRefHandleList *GetEnableStateChildList();
    ObjectRefHandle GetHandle() {
        if ((m_uiRefCount & 0x3ff) == 0)
            return ObjectRefHandle();
        return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
    }
    bool ShouldRespawn() const {
        bool bRespawn = false;
        if (!IsCreated()) {
            switch (data.pObjectReference->GetFormType()) {
            case kFormCONT:
                bRespawn = TestFlagBit(static_cast<TESObjectCONT *>(data.pObjectReference)->cFlags, 1);
                break;
            case kFormNPC:
                bRespawn = TestFlagBit(static_cast<TESNPC *>(data.pObjectReference)->iActorBaseFlags, 3);
                break;
            default:
                bRespawn = !GetFormFlag(30);
                break;
            }
        }
        return bRespawn;
    }

    char pad30[0xb8 - 0x30];
    TESObjectCELL *pParentCell;
    OBJ_REFR data;
    char padf0[0x100 - 0xf0];
    ExtraDataList *spExtraList;
    char pad108[8];
};
extern bool FUN_140481c40(TESObjectREFR *self); // TESObjectREFR::IsEnableStateInverse

enum PROCESS_TYPE { kProcessHigh = 0, kProcessLow = 3 };
enum IO_TASK_PRIORITY { kIOPriorityNone };
class Actor;
class ProcessLists;
class ModelLoader;
class TES;
extern ProcessLists *DAT_1458cee98;
extern TES *DAT_145aa4288;
extern ModelLoader *DAT_1458cee90;
struct PACKAGE_DATA {
    unsigned int iPackFlags;
    char cPackType;
};
class TESPackage : public TESForm {
  public:
    PACKAGE_DATA PackData;
};
struct ActorPackage {
    BSSpinLock PackageLock;
    TESPackage *pPackage;
};
class AIProcess {
  public:
    AIProcess();
    ~AIProcess();
    void FadeIn(Actor *, bool abTeleport);
    static void *operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    static void operator delete(void *apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    void *pMiddleLow;
    void *pMiddleHigh;
    void *pHigh;
    ActorPackage CurrentPackage;
    char pad28[0xe8 - 0x28];
};
class Actor : public TESObjectREFR {
  public:
    ActorHandle GetActorHandle();
    bool RecalcLeveledActor(unsigned int auiCurrentTime);
    TESNPC *GetNPC() const;
    bool ChangeProcessLevel(bool &abDeleteMeOut, bool abImmediate, bool abNeedToAdd);
    void EvaluatePackageAfter3DLoaded(bool abResetAI);
    void Process(float afDelta);
    void EquipBestWeapon();

    char pad110[0x300 - 0x110];
    AIProcess *pCurrentProcess;
    char pad308[0x43c - 0x308];
    unsigned int uiFlags;
    unsigned int uiMoreFlags;
};
extern PROCESS_TYPE FUN_140db8920(const Actor *self); // Actor::GetProcessLevel
extern void FUN_140dadd70(Actor *self);
extern void FUN_140dadd80(Actor *self);

class ProcessLists {
  public:
    static ProcessLists *GetSingleton() { return DAT_1458cee98; }
    void RemoveReference(ActorHandle ahActor, PROCESS_TYPE aWhichList);
    void AddReference(ActorHandle ahActor, PROCESS_TYPE aWhichList);
    void AddActorToTempChangeList(Actor *apActor);
};
class NiPoint3;
class TES {
  public:
    static TES *GetSingleton() { return DAT_145aa4288; }
    bool IsCellLoaded(TESObjectCELL *apCell, bool abIgnorebuffered);
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL *apCell, NiPoint3 *apPos);
};
class ModelLoader {
  public:
    static ModelLoader *GetSingleton() { return DAT_1458cee90; }
    bool IsReferenceQueued(const TESObjectREFR *apRef) const;
    void QueueReference(TESObjectREFR *apRef, IO_TASK_PRIORITY aePriority, bool abAllowQueueReferenceQueuing);
};
class PlayerCharacter {
  public:
    void CheckForQuestTargetUpdate(TESObjectREFR *apMovingRef);
};
namespace DeferredDeleter {
void Add(const ObjectRefHandle &ahRef);
}
extern PlayerCharacter *DAT_145aa4388;

// src: PC_PDB_2019 0x14040da90
void TESObjectREFR::Enable(bool aResetInventory) {
    if (GetFormFlag(11)) {
        SetAltered(true);
        SetDisabled(false);
        if (!spExtraList->HasType(0x36) && !(sInGameFormFlags & 1))
            BGSLocation::SetRefMetaDataFlag(iFormID, SpecialRefMetaData::kDisabled, false);
        ObjectRefSmartPointer spashpileref(spExtraList->GetAshPileRef());
        if (spashpileref && IsAshPile(*spashpileref))
            spashpileref->Enable(true);
        Actor *pActor = GetFormType() == kFormACHR ? static_cast<Actor *>(this) : 0;
        if (pActor) {
            if (pActor->pCurrentProcess) {
                ProcessLists::GetSingleton()->RemoveReference(pActor->GetActorHandle(), FUN_140db8920(pActor));
                delete pActor->pCurrentProcess;
            }
            pActor->uiFlags |= 0x10000000;
            pActor->pCurrentProcess = new AIProcess;
            ProcessLists::GetSingleton()->AddReference(pActor->GetActorHandle(), kProcessLow);
        }
        switch (data.pObjectReference->GetFormType()) {
        case kFormCONT:
            if (aResetInventory)
                ResetInventory(!ShouldRespawn());
            break;
        case kFormNPC:
            if (pActor && aResetInventory) {
                if (!pActor->HasNonStartsEnabledAlias())
                    pActor->RecalcLeveledActor(0xffffffff);
                pActor->ResetInventory(!pActor->ShouldRespawn());
                if (!TestFlagBit(pActor->uiMoreFlags, 12)) {
                    BGSOutfit *pOutfit = pActor->GetNPC()->pDefOutfit;
                    AddWornOutfitImpl(pOutfit, pParentCell ? pParentCell->cCellState != 0 : false);
                }
            }
            break;
        default:
            InitFromLeveledItemBase();
            break;
        }
        bool bQueued = false;
        if (pParentCell) {
            if (TES::GetSingleton()->IsCellLoaded(pParentCell, false) && !Get3D() && !ModelLoader::GetSingleton()->IsReferenceQueued(this)) {
                bQueued = true;
                if (pActor)
                    ProcessLists::GetSingleton()->AddActorToTempChangeList(pActor);
                if (!GetFormFlag(5))
                    ModelLoader::GetSingleton()->QueueReference(this, TES::GetSingleton()->GetCellPriority(pParentCell, 0), false);
            }
        }
        if (pActor) {
            bool bDeleteMeOut = false;
            if (!bQueued) {
                pActor->ChangeProcessLevel(bDeleteMeOut, false, false);
                if (bDeleteMeOut) {
                    DeferredDeleter::Add(pActor->GetHandle());
                    return;
                }
            }
            if (pActor->pCurrentProcess) {
                pActor->EvaluatePackageAfter3DLoaded(true);
                if (FUN_140db8920(pActor) != kProcessHigh)
                    pActor->Process(0.0f);
                pActor->pCurrentProcess->FadeIn(pActor, true);
                if (FUN_140db8920(pActor) == kProcessHigh)
                    FUN_140dadd70(pActor);
                else
                    FUN_140dadd80(pActor);
                TESPackage *pPackage = pActor->pCurrentProcess->CurrentPackage.pPackage;
                if (pPackage && TestFlagBit(pPackage->PackData.iPackFlags, 23))
                    pActor->EquipBestWeapon();
            }
        }
        DAT_145aa4388->CheckForQuestTargetUpdate(this);
        ObjectRefHandleList *pChildList = GetEnableStateChildList();
        while (pChildList) {
            ObjectRefHandleList *pNext = pChildList->m_pkNext;
            if (!pNext && !pChildList->m_item.iBits)
                break;
            ObjectRefSmartPointer spchild(pChildList->m_item);
            if (spchild) {
                if (FUN_140481c40(spchild)) {
                    spchild->spExtraList->ShouldPopOutWhenDisabledByParent();
                    spchild->Disable();
                } else {
                    if (spchild->spExtraList->ShouldPopInWhenEnabledByParent())
                        spchild->iFormFlags |= 0x8000000;
                    spchild->Enable(true);
                }
                pChildList = pNext;
            } else {
                ObjectRefHandleList *pRemoved = pChildList->m_pkNext;
                if (pRemoved) {
                    pChildList->m_pkNext = pRemoved->m_pkNext;
                    pChildList->m_item.iBits = pRemoved->m_item.iBits;
                    pRemoved->m_pkNext = 0;
                    FUN_1400b4c40(pRemoved, 0, 0);
                    MemoryManager::Instance().Deallocate(pRemoved, false);
                } else {
                    pChildList->m_item.iBits = 0;
                }
            }
        }
    }
}
}   // namespace f4m_14040da90
