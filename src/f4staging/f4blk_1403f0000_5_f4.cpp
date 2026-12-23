// src/f4staging/f4blk_1403f0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "ActorValueOwner.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <string.h>

// @f4 0x1403f5d70
namespace f4m_1403f5d70 {
// Tests whether a reference's inventory holds a quest object: the inventory list's items are visited under its read
// lock; a reference without an inventory list has none.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; members after CommonLibF4 TESObjectREFRs.h and BSLock.h.
struct BSReadWriteLock
{
    uint8_t unknown000[0x8];
};

void FUN_141b10930(BSReadWriteLock* lock);  // BSReadWriteLock::lock_read (src: CommonLibF4 BSLock.h, id 1573164)
void FUN_141b10bf0(BSReadWriteLock* lock);  // BSReadWriteLock::UnlockRead (src: F4SE 0.6.23 GameTypes.h)

// src: CommonLibF4 BSLock.h (BSAutoReadLock: takes the read lock, releases it when the scope ends)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& mutex) : lock(&mutex)
    {
        FUN_141b10930(lock);
    }

    ~BSAutoReadLock()
    {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }

private:
    BSReadWriteLock* lock;
};

// src: PDB 1.10.155 (type, member and method names)
class HasQuestObjectFunctor
{
public:
    HasQuestObjectFunctor() : bFound(false)
    {
    }

    bool QFound() const
    {
        return bFound;
    }

    bool bFound;  // 00
};

// The inventory list's item array (CommonLibF4: BSTArray<BGSInventoryItem>).
struct InventoryItemArray
{
    uint32_t FUN_14041d550(HasQuestObjectFunctor& functor) const;

    uint8_t unknown000[0x18];
};

class BGSInventoryList
{
public:
    uint8_t unknown000[0x58];
    InventoryItemArray data;  // 58
    uint8_t unknown070[0x8];
    BSReadWriteLock rwLock;   // 78
};

// src: RTTI (TESObjectREFR); the member after CommonLibF4 TESObjectREFRs.h
class TESObjectREFR
{
public:
    bool HasQuestObject() const;

    uint8_t unknown000[0xF8];
    BGSInventoryList* inventoryList;  // F8
};

// src: PDB 1.10.155 (function name)
bool TESObjectREFR::HasQuestObject() const
{
    HasQuestObjectFunctor hasQuestObject;
    BGSInventoryList* list = inventoryList;
    if (list) {
        {
            BSAutoReadLock locker(list->rwLock);
            list->data.FUN_14041d550(hasQuestObject);
        }
        return hasQuestObject.QFound();
    }
    return false;
}
}   // namespace f4m_1403f5d70

// @f4 0x1403f5de0
namespace f4m_1403f5de0 {
// Source: disassembly of 0x1403f5de0 (and the kept loops 0x1404dc380, 0x1401afab0, 0x1401ab280) + PC_PDB_2019 layouts
// (pdb_class BGSInventoryList, BGSInventoryItem) + shared headers TESForm.h, BSTEventSource.h, BSTArray.h,
// BSReadWriteLock.h, TESObjectREFR.h base list

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct LOADED_REF_DATA;
class TESObjectCELL;
class TESBoundObject;
namespace BGSInventoryListEvent {
    struct Event;
}

// BSTSmartPointer: the shared headers hold only some specialisations; every one has the PDB field pPtr
template<class T0, template<class> class T1> class BSTSmartPointer
{
public:
    T0* pPtr;   // 0x0
};

namespace BSContainer {
    enum ForEachResult {
        FOR_EACH_STOP = 0,       // src: reasoned (0x1401ab280 returns 0 once it found its item)
        FOR_EACH_CONTINUE = 1    // src: reasoned (0x1401afab0 goes on while the functor returns 1)
    };
}

enum EXTRA_DATA_TYPE {
    EXTRA_ALIAS_INSTANCE_ARRAY = 0x88   // src: reasoned (the extra this function looks for: an aliased object)
};

// BSReadWriteLock.h layout, plus its members (Q5 debt: flag-only; the PDB marks uiLock volatile, the shared header leaves it out)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;   // 0x0
    unsigned int uiLock;   // 0x4
};

class BSAutoReadLock   // src: reasoned (scoped read lock: LockForRead in the constructor, null-tested UnlockRead at the end)
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

    BSReadWriteLock* pLock;   // 0x0
};

// shared/misc/bgsinventoryitem.h (PDB size 0x10)
class BGSInventoryItem
{
public:
    class Stack;

    bool HasExtra(EXTRA_DATA_TYPE eType) const;
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;   // 0x0
    BSTSmartPointer<Stack, ::BSTSmartPointerIntrusiveRefCount> spStackData;   // 0x8
};

// shared/misc/bgsinventorylist.h (PDB size 0x80)
// A position in an array.
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    template<class Functor> void ForEach(Functor& aFunctor) const
    {
        BSAutoReadLock kLock(&RWLock);
        BSContainer::ForEachResult eResult = BSContainer::FOR_EACH_CONTINUE;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
            eResult = aFunctor(*it);
            if (eResult != BSContainer::FOR_EACH_CONTINUE) {
                break;
            }
        }
    }

    typedef BSTArrayIterator<const BGSInventoryItem> const_iterator;
    const_iterator begin() const { return const_iterator(DataA.size == 0 ? 0 : static_cast<const BGSInventoryItem*>(DataA.data)); }
    const_iterator end() const { return const_iterator(DataA.size == 0 ? 0 : static_cast<const BGSInventoryItem*>(DataA.data) + DataA.size); }

    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;   // 0x58
    float fCachedWeight;   // 0x70
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;   // 0x74
    mutable BSReadWriteLock RWLock;   // 0x78
};

class TESContainer;

// TESForm::GetFormComponent (PC_PDB_2019 0x140154b60; private in TESForm, not declared in TESForm.h, no map name)
BaseFormComponent* FUN_140154b60(TESForm* apForm, unsigned int auiComponentType);

// the captures of the lambda ForEachInventoryItem hands to TESContainer::ForEachContainerObject (0x140420e50 stores them
// at +0x20 / +0x28: the scratch item, then the functor)
template<class Functor> struct ContainerObjectClosure   // src: reasoned (the lambda's capture block)
{
    BGSInventoryItem& rScratchItem;   // 0x0
    Functor& rFunctor;   // 0x8
};

class HasAliasedObjectFunctor;
// TESContainer::ForEachContainerObject<lambda in ForEachInventoryItem<HasAliasedObjectFunctor>> (named in the map; its
// lambda type cannot be spelled, so it is called through its address with the capture block)
BSContainer::ForEachResult FUN_14041e3a0(TESContainer* apContainer, const ContainerObjectClosure<HasAliasedObjectFunctor>& arClosure);

// TESObjectREFR.h layout, plus the member this file defines (Q5 debt: TESObjectREFR.h is flag-only)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    bool HasAliasedObject() const;

    // PC_PDB_2019 0x140420e50 (kept copy of the same template); body as its disassembly shows it
    template<class Functor> void ForEachInventoryItem(Functor& arFunctor, bool abSkipIfOriginalContainer) const
    {
        if (pInventoryList) {
            pInventoryList->ForEach(arFunctor);
        } else if (!abSkipIfOriginalContainer && data.pObjectReference) {
            TESContainer* pContainer = reinterpret_cast<TESContainer*>(FUN_140154b60(reinterpret_cast<TESForm*>(data.pObjectReference), 'CNTN'));   // Q14: TESBoundObject and TESContainer are not declared here
            if (pContainer) {
                ContainerObjectClosure<Functor> kClosure = { BGSInventoryItem::GetScratchItem(), arFunctor };
                FUN_14041e3a0(pContainer, kClosure);
            }
        }
    }

    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;   // 0x10b
};

static_assert(offsetof(BGSInventoryList, DataA) == 0x58, "DataA");
static_assert(offsetof(BGSInventoryList, RWLock) == 0x78, "RWLock");
static_assert(sizeof(BGSInventoryItem) == 0x10, "BGSInventoryItem");

// tesobjectrefr.cpp (PC_PDB_2019 class HasAliasedObjectFunctor, size 1: bFound at 0x0; operator() is 0x140428640)
class HasAliasedObjectFunctor
{
public:
    HasAliasedObjectFunctor() : bFound(false) {}
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        BSContainer::ForEachResult eResult = BSContainer::FOR_EACH_CONTINUE;
        if (arItem.HasExtra(EXTRA_ALIAS_INSTANCE_ARRAY)) {
            bFound = true;
            eResult = BSContainer::FOR_EACH_STOP;
        }
        return eResult;
    }

    bool bFound;   // 0x0
};

// src: PC_PDB_2019 0x1403f5de0
bool TESObjectREFR::HasAliasedObject() const
{
    HasAliasedObjectFunctor hasAliasedObject;
    const bool bSkipIfOriginalContainer = true;   // src: reasoned
    ForEachInventoryItem(hasAliasedObject, bSkipIfOriginalContainer);
    return hasAliasedObject.bFound;
}
}   // namespace f4m_1403f5de0

// @f4 0x1403f5fa0
namespace f4m_1403f5fa0 {
struct NiRTTI
{
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};
class NiNode;
class NiControllerManager;
class TESDataHandler;
class NiLight;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* m_pObject;
};

template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;   // 0x10
    virtual NiNode* IsNode();                // 0x20
    virtual const NiNode* IsNode() const;    // 0x18
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    void* m_spControllers;
    void* pExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    void* m_pkParent;                 // 0x28
    unsigned char pad_0030[0xd8];
    unsigned __int64 m_uFlags;        // 0x108
    unsigned __int64 uiUserData;
    float fFadeAmount;
};

class NiNode : public NiAVObject
{
public:
    NiTArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

class BSValueNode : public NiNode
{
public:
    unsigned char pad_0140[4];
    int iValue;   // 0x144
};

class TESModel
{
public:
    virtual ~TESModel();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual const char* GetModel();   // 0x38
    BSFixedString cModel;   // 0x08
};

class TESObjectLIGH
{
public:
    unsigned char pad_0000[0x68];
    TESModel kModel;          // 0x68
    unsigned char pad_0078[0x154 - 0x78];
    unsigned int uiFlags;     // 0x154
    bool IsPortalStrict() const { return ((uiFlags >> 5) & 1) != 0; }
};

class BGSAddonNode
{
public:
    unsigned char pad_0000[0x68];
    TESModel kModel;          // 0x68
    unsigned char pad_0078[0xb8 - 0x78];
    TESObjectLIGH* pLight;    // 0xb8
    unsigned char pad_00c0[2];
    unsigned char ucFlags;    // 0xc2
};

namespace BSModelDB { namespace DBTraits {
struct ArgsType
{
    ArgsType() : pTexSub(0)
    {
        b0 = 0; b1 = 0; b2 = 1; b3 = 1; b4 = 0; b5 = 1;
    }
    void* pTexSub;
    unsigned char b0 : 1;
    unsigned char b1 : 1;
    unsigned char b2 : 1;
    unsigned char b3 : 1;
    unsigned char b4 : 1;
    unsigned char b5 : 1;
    unsigned char b6 : 1;
    unsigned char b7 : 1;
};
} }

extern const NiRTTI DAT_145fff100;
extern TESDataHandler* DAT_1458cf080;

BGSAddonNode* FUN_1401128c0(TESDataHandler* apThis, unsigned int auiIndex);
NiLight* FUN_140320a60(TESObjectLIGH* apThis, void* apRef, NiAVObject* apNode, bool a, bool b, bool c, void* p, float f, bool d);
struct AddonLightVisitor { BGSAddonNode** ppaddonNode; };
void FUN_140423710(NiAVObject* apRoot, AddonLightVisitor& arFunc);
const char* FUN_141b41fe0(const BSFixedString* apThis);
unsigned int FUN_141b42170(const BSFixedString* apThis);
NiObject* FUN_141b94b00(NiObject* apThis);
NiControllerManager* FUN_141c0f840(const NiObjectNET* apObject);
int FUN_141c8e0c0(const char* apPath, NiPointer<NiNode>& arResult, const BSModelDB::DBTraits::ArgsType& arArgs);

inline bool IsKindOf(const NiObject* apObj, const NiRTTI* apRTTI)
{
    const NiRTTI* pRTTI = apObj->GetRTTI();
    while (pRTTI)
    {
        if (pRTTI == apRTTI)
            return true;
        pRTTI = pRTTI->m_pkBaseRTTI;
    }
    return false;
}

class TESObjectREFR
{
public:
    static bool AddAddonNodes(NiNode* apNode);
};

// vtable helpers
class NiNodeCalls : public NiNode
{
public:
    virtual void v28(); virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50();
    virtual void v58(); virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78(); virtual void v80();
    virtual void v88(); virtual void v90(); virtual void v98(); virtual void va0(); virtual void va8(); virtual void vb0();
    virtual void vb8(); virtual void vc0(); virtual void vc8(); virtual void vd0(); virtual void vd8(); virtual void ve0();
    virtual void ve8(); virtual void vf0(); virtual void vf8(); virtual void v100(); virtual void v108(); virtual void v110();
    virtual void v118(); virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138(); virtual void v140();
    virtual void v148(); virtual void v150(); virtual void v158(); virtual void v160();
    virtual void SetAppCulled(bool abCulled);   // 0x168
    virtual void v170(); virtual void v178(); virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
    virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8(); virtual void v1c0(); virtual void v1c8();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // 0x1d0
    virtual void v1d8(); virtual void v1e0(); virtual void v1e8(); virtual void v1f0();
    virtual void DetachChildAt(unsigned int auiIndex);   // 0x1f8
};

// src: PC_PDB_2019 0x1403f5fa0
bool TESObjectREFR::AddAddonNodes(NiNode* apNode)
{
    if (!apNode)
        return false;
    NiNodeCalls* pNode = static_cast<NiNodeCalls*>(apNode);
    bool bAdded = false;
    if (IsKindOf(apNode, &DAT_145fff100))
    {
        BGSAddonNode* paddonNode = FUN_1401128c0(DAT_1458cf080, static_cast<BSValueNode*>(apNode)->iValue);
        if (paddonNode)
        {
            for (unsigned int i = 0; i < apNode->m_kChildren.m_usSize; ++i)
            {
                NiAVObject* pChild = apNode->m_kChildren.m_pBase[i].m_pObject;
                if (pChild && (!FUN_141c0f840(pChild) || !paddonNode->pLight))
                {
                    NiNode* pChildNode = pChild->IsNode();
                    if (pChildNode && FUN_141b41fe0(&pChildNode->m_kName) && !strncmp(FUN_141b41fe0(&pChildNode->m_kName), "BASE", 4))
                        static_cast<NiNodeCalls*>(pChildNode)->DetachChildAt(i);
                }
            }
            if (FUN_141b42170(&paddonNode->kModel.cModel) && !(paddonNode->ucFlags & 1))
            {
                BSModelDB::DBTraits::ArgsType argstype;
                NiPointer<NiNode> spnode;
                if (FUN_141c8e0c0(paddonNode->kModel.GetModel(), spnode, argstype) == 0)
                {
                    NiAVObject* pClone = static_cast<NiAVObject*>(FUN_141b94b00(spnode.m_pObject));
                    pNode->AttachChild(pClone, true);
                    bAdded = true;
                }
            }
            TESObjectLIGH* pLight = paddonNode->pLight;
            if (pLight)
            {
                if (pLight->IsPortalStrict())
                {
                    if (bAdded)
                        pNode->SetAppCulled(true);
                }
                else
                {
                    if (FUN_141b42170(&pLight->kModel.cModel))
                    {
                        BSModelDB::DBTraits::ArgsType argstype;
                        NiPointer<NiNode> spnode;
                        FUN_141c8e0c0(pLight->kModel.GetModel(), spnode, argstype);
                        NiAVObject* pClone = static_cast<NiAVObject*>(FUN_141b94b00(spnode.m_pObject));
                        pNode->AttachChild(pClone, true);
                    }
                    NiLight* pkLight = FUN_140320a60(pLight, 0, apNode, false, false, false, 0, 0.0f, false);
                    AddonLightVisitor kVisitor = { &paddonNode };
                    FUN_140423710((NiAVObject*)pkLight, kVisitor);
                }
            }
        }
    }
    for (unsigned int i = 0; i < apNode->m_kChildren.m_usSize; ++i)
    {
        NiAVObject* pChild = apNode->m_kChildren.m_pBase[i].m_pObject;
        if (pChild)
        {
            NiNode* pChildNode = pChild->IsNode();
            if (pChildNode)
                bAdded |= AddAddonNodes(pChildNode);
        }
    }
    if (bAdded)
    {
        apNode->m_uFlags |= 2;
        apNode->m_uFlags &= ~0x10ULL;
    }
    return bAdded;
}
}   // namespace f4m_1403f5fa0
