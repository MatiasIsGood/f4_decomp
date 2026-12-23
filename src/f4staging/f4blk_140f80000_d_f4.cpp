// src/f4staging/f4blk_140f80000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>
#include <windows.h>
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSHandleRefObject.h"
#include "IAnimationGraphManagerHolder.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include "BSNonReentrantSpinLock.h"

// @f4 0x140f8d1c0
namespace f4m_140f8d1c0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(uint32_t auiNewContext) {
        uiOldContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = auiNewContext;
    }

    ~AutoMemContext() {
        DAT_146a8c9c0 = uiOldContext;
    }

private:
    uint32_t uiOldContext;
};

class BSNonReentrantSpinLock {
public:
    void Lock() {
        uint32_t uiSpinCount = 0;
        while (_InterlockedCompareExchange(
                   reinterpret_cast<long*>(&uiLock), 1, 0) != 0) {
            if (uiSpinCount < 10000) {
                ++uiSpinCount;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&uiLock), 0);
    }

    uint32_t uiLock;
};

template <int Bits, int GenerationBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther)
        : iHandle(arOther.iHandle) {}

    bool operator==(const BSUntypedPointerHandle& arOther) const {
        return iHandle == arOther.iHandle;
    }

    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(
                 reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    ~NiPointer() {
        if (pObject) {
            pObject->DecRefCount();
        }
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class NiAVObject;
class TESObjectANIO;
class QueuedAnimationObject;
class HandleManager;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void Predestroy();
    virtual void GetEditorLocation();
    virtual void GetEditorLocation1();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialogueWithPlayer();
    virtual void GetFullLODRef();
    virtual void GetFullLODRefConst();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void HasKeywordHelper();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void PauseCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void RemoveByType();
    virtual void EquipItem();
    virtual void UnequipItem();
    virtual void AddObjectToContainer();
    virtual void GetWornItem();
    virtual void GetInventoryItemCount();
    virtual void RemoveAllItems();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetWorldSpace();
    virtual void GetCurrentLocation();
    virtual void GetActorValueOwner();
    virtual void GetKeywordFormBase();
    virtual void IsCrimeToActivate();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetScale();
    virtual void SetScale();
    virtual void IsRefInWater();
    virtual void IsRefUnderwater();
    virtual void GetWaterLevel();
    virtual void GetSubmergedLevel();
    virtual void GetRef3DLoaded();
    virtual void SetRef3DLoaded();
    virtual void Load3D();
    virtual void Release3D();
    virtual void Set3D();
    virtual void Set3DUpdateFlag();
    virtual void Clear3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void Get3DUpdateFlag();
    virtual void Set3DPosition();
    virtual void Set3DRotation();
    virtual void Update3D();
    virtual void GetCurrent3D();
    virtual NiAVObject* Get3D() const;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(
        BSPointerHandle<T>& arHandle,
        NiPointer<T>& arspRef);
};

struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T* p = pObject;
        if (p) {
            p->ReleaseRef();
        }
    }

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class AnimationObject {
public:
    virtual ~AnimationObject();

    void ReleaseRef() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0) {
            delete this;
        }
    }

    void* pLoadCallback;
    void* pDrawCallback;
    uint32_t uiRefCount;
    BSPointerHandle<TESObjectREFR> hRef;
    TESObjectANIO* pAnio;
    QueuedAnimationObject* pQueuedObj;
    NiAVObject* pObject3D;
    NiAVObject* pAttachParent;
    bool bLoaded;
    bool bUnloaded;
};

class BSInputEnableLayer {
public:
    uint32_t DecRef();

    void ReleaseRef() {
        if (DecRef() == 0) {
            MemoryManager::Instance().Deallocate(this, false);
        }
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) {
        return static_cast<T*>(this->data)[auiIndex];
    }

    uint32_t QSize() const { return this->size; }

    __forceinline void RemoveFast(uint32_t auiIndex) {
        uint32_t uiMoveCount = 1;
        uint32_t uiTailCount = this->size - auiIndex - 1;
        if (uiTailCount < uiMoveCount) {
            uiMoveCount = uiTailCount;
        }
        T* pElem = static_cast<T*>(this->data) + auiIndex;
        pElem->~T();
        MoveItems(this->data, auiIndex, this->size - uiMoveCount, uiMoveCount, sizeof(T));
        --this->size;
    }
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer {
};

template <class T, template <class> class Op>
class BSTSingletonSDM {
public:
    uint8_t cSingletonStorage;
};

class TESObjectList;
class TESRegionList;
class TESObjectCELL;
class BGSAddonNode;

class TESDataHandler {
public:
    uint8_t cSingletonBase;
    TESObjectList* pObjects;
    BSTArray<TESForm*> formArrays[159];
    TESRegionList* pRegionList;
    void* pInteriorCellsVtbl;
    TESObjectCELL** pInteriorCellsData;
    uint32_t uiInteriorCellsCapacity;
    uint32_t uiInteriorCellsSize;
    void* pAddonNodesVtbl;
    BGSAddonNode** pAddonNodesData;
    uint32_t uiAddonNodesCapacity;
    uint32_t uiAddonNodesSize;
    void* pBadFormsVtbl;
    void* pBadFormsHead;
    uint64_t uiBadFormsCount;
    uint32_t uiNextID;
    TESFile* pActiveFile;
    BSSimpleList<TESFile*> Files;
    BSTArray<TESFile*> CompiledFiles;
    BSTArray<TESFile*> SmallCompiledFiles;
    BSTArray<uint32_t> ReleasedFormIDs;
    BSTArray<void*> ActivePlugins;
    BSTArray<void*> ReservedCollections[2];
    uint64_t uiLoadedFormCount;
    uint64_t uiLoadedModState;
    bool bMasterSave;
    bool bBlockSave;
    bool bSaveLoadGame;
    bool bAutoSaving;
    bool bExportingPlugin;
    bool bClearingData;
};

extern TESDataHandler* DAT_1458cf080;
extern uint32_t DAT_145aa4390;

class AnimationObjects
    : public BSTSingletonSDM<AnimationObjects, BSTSingletonSDMOpStaticBuffer> {
public:
    void ReleaseAnimationObjectForRef(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);

    BSTArray<
        BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>,
        BSTArrayHeapAllocator>
        AnimObject;
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>
        pInputEnableLayer;
    unsigned int iInputLayerID;
    BSNonReentrantSpinLock ObjectALock;
};

// src: PC_PDB_2019 0x140f8d1c0
void AnimationObjects::ReleaseAnimationObjectForRef(
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) {
    AutoMemContext kMemContext(101);
    BSAutoLock<BSNonReentrantSpinLock> kLock(ObjectALock);

    bool bRemoved = false;
    NiPointer<TESObjectREFR> sprefr;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
        ahRef, sprefr);
    NiAVObject* p3D = sprefr ? sprefr->Get3D() : 0;

    for (uint32_t i = 0; i < AnimObject.QSize(); ++i) {
        BSTSmartPointer<AnimationObject>& rspObj = AnimObject[i];
        if (rspObj && (rspObj->hRef == ahRef || rspObj->pAttachParent == p3D) && !rspObj->bUnloaded) {
            AnimObject.RemoveFast(i);
            --i;
            bRemoved = true;
        }
    }

    if (!DAT_1458cf080->bClearingData && ahRef.iHandle == DAT_145aa4390 && bRemoved) {
        BSInputEnableLayer* pLayer = pInputEnableLayer.pObject;
        if (pLayer) {
            pInputEnableLayer.pObject = 0;
            if (pLayer->DecRef() == 0) {
                MemoryManager::Instance().Deallocate(pLayer, false);
            }
        }
        iInputLayerID = 0x7FFFFFFFu;
    }
}
}   // namespace f4m_140f8d1c0

// @f4 0x140f8df20
namespace f4m_140f8df20 {
class AnimationObject;
class BSInputEnableLayer;
class HandleManager;
class NiAVObject;
class NiNode;

extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: whole-program knowledge that GetSmartPointer does not capture &arSmartPointer
    __declspec(noalias) static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arSmartPointer);
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    T* pPtr;

    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
};

class BGSSaveLoadBuffer
{
public:
    char* pBuffer;   // 0x00
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    BGSSaveLoadBuffer Buffer;      // 0x08
    unsigned int iBufferSize;      // 0x10
    unsigned int iBufferPosition;  // 0x14

protected:
    void ExpandBuffer(unsigned int auiNewSize);

public:
    void SaveFormID(unsigned int auiFormID, unsigned int aUnusedMetaData = 0);
    void SaveFormID(const TESForm* apForm, unsigned int aUnusedMetaData = 0);

    template <class T>
    void SaveSimpleData(T aData)
    {
        const unsigned int uiNewPosition = iBufferPosition + sizeof(T);
        if (uiNewPosition > iBufferSize)
            ExpandBuffer(uiNewPosition);
        // Q14: local destination pointer keeps the game's SIB operand order at the second array reload
        char* pDst = Buffer.pBuffer + iBufferPosition;
        *reinterpret_cast<T*>(pDst) = aData;
        iBufferPosition = uiNewPosition;
    }

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aUnusedMetaData)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aUnusedMetaData);
    }

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aUnusedMetaData)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aUnusedMetaData);
    }

    void SaveDataEndian(const void*, unsigned int, unsigned int, unsigned int);
};

class NiAVObject : public NiRefObject
{
public:
    BSFixedString m_kName;         // 0x10
    void* m_spControllers;         // 0x18
    void* m_ppkExtra;              // 0x20
    NiNode* m_pkParent;            // 0x28
    NiTransform m_kLocal;          // 0x30
    NiTransform m_kWorld;          // 0x70
    NiPoint3 m_kWorldBoundCenter;  // 0xb0
    float m_fWorldBoundRadius;     // 0xbc
    NiTransform m_kPreviousWorld;  // 0xc0
    void* m_spCollisionObject;     // 0x100
    unsigned __int64 m_uFlags;     // 0x108

    bool GetAppCulled() const { return (m_uFlags & 1) != 0; }
};

class AnimationObject : public IAnimationGraphManagerHolder
{
public:
    void* spAnimationGraphManager;                                         // 0x08
    void* spLoadingTask;                                                   // 0x10
    unsigned int uiRefCount;                                               // 0x18
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;   // 0x1c
    TESForm* pTESAnimObject;                                               // 0x20
    NiPointer<NiAVObject> spLoaded3D;                                      // 0x28
    void* spQueuedAnimObj;                                                 // 0x30
    unsigned __int64 BackupCheckOnRelease;                                 // 0x38
    bool bAttachVisible;                                                   // 0x40
    bool bLoadOnFinishLoadSave;                                            // 0x41
};

class AnimationObjects : public BSTSingletonSDM<AnimationObjects, BSTSingletonSDMOpStaticBuffer>
{
public:
    BSTArray<BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> AnimObject;   // 0x08
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> pInputEnableLayer;                          // 0x20
    unsigned int iInputLayerID;                                                                                       // 0x28
    BSNonReentrantSpinLock ObjectALock;                                                                               // 0x2c

    BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>& AnimAt(unsigned int i)
    {
        return static_cast<BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>*>(AnimObject.data)[i];
    }

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// Saves the input-enable layer id and each animation object's reference form id, animation form id, and visibility.
void AnimationObjects::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)   // src: PC_PDB_2019 0x140f8df20
{
    apSaveGameBuffer->SaveData(&iInputLayerID, sizeof(iInputLayerID), 0);

    unsigned int icount = AnimObject.size;
    apSaveGameBuffer->SaveData(&icount, sizeof(icount), 0);

    for (unsigned int i = 0; i < icount; i++)
    {
        if (AnimAt(i))
        {
            {
                BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef = AnimAt(i)->hRef;
                NiPointer<TESObjectREFR> spRef;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
                apSaveGameBuffer->SaveFormID(spRef.m_pObject, 0);
            }
            apSaveGameBuffer->SaveFormID(AnimAt(i)->pTESAnimObject->GetFormID(), 0);

            bool bvisible = AnimAt(i)->bAttachVisible;
            if (AnimAt(i)->spLoaded3D.m_pObject && !AnimAt(i)->spLoaded3D.m_pObject->GetAppCulled())
                bvisible = true;

            apSaveGameBuffer->SaveData(&bvisible, sizeof(bvisible), 0);
        }
        else
        {
            apSaveGameBuffer->SaveFormID(DAT_1438cce04.iBits, 0);
            apSaveGameBuffer->SaveFormID(0U, 0);

            bool bvisible = false;
            apSaveGameBuffer->SaveData(&bvisible, sizeof(bvisible), 0);
        }
    }
}
}   // namespace f4m_140f8df20
