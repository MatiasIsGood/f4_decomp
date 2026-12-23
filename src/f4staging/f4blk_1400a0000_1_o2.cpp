// src/f4staging/f4blk_1400a0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1400a1000
namespace f4m_1400a1000 {
// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t DAT_1438cce04;

// src: PC_PDB_2019
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;         // 08
    uint8_t pad10[0x18 - 0x10];
};

// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    bool IsHandleValid() const { return (m_uiRefCount & 0x3ff) != 0; }

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

class ExtraDataList;

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }     // src: reasoned name

    uint8_t pad08[0x10 - 0x08];
    uint32_t iFormFlags;        // 10
    uint32_t iFormID;           // 14
    uint8_t pad18[0x20 - 0x18];
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool HasAlias() const;
    void MarkAsDeleted();

    uint8_t pad30[0x100 - 0x30];
    ExtraDataList* pExtraList;  // 100
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

class TESPackage;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

class HandleManager;

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = DAT_1438cce04; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}
    BSPointerHandle(T* apPointer);

    Handle m_handle;
};

// src: symbol map (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arPointer);

    // A handle to the object, or the invalid handle when it cannot have one.  src: reasoned name
    static BSPointerHandle<T> GetHandle(T* apPointer)
    {
        if (!apPointer || apPointer->IsHandleValid())
            return CreateHandle(apPointer);
        return BSPointerHandle<T>();
    }
};

template <class T, class Handle>
inline BSPointerHandle<T, Handle>::BSPointerHandle(T* apPointer)
{
    if (!apPointer || apPointer->IsHandleValid()) {
        BSPointerHandle<T, Handle> handle = BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(apPointer);
        m_handle = handle.m_handle;
    } else {
        m_handle.m_handle = DAT_1438cce04;
    }
}

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSPointerHandle<Actor> ActorHandle;

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint8_t pad00[0x28];
};

// src: PC_PDB_2019
class BGSLoadFormData
{
public:
    TESObjectREFR* GetReference();
    Actor* GetActor();

    // src: reasoned name (bit 5 of the load flags)
    bool GetLoadFlag5() const { return (sLoadFlags >> 5) & 1; }
    // src: reasoned name
    void SetLoadFlag5(bool abSet)
    {
        if (abSet)
            sLoadFlags |= 0x20;
        else
            sLoadFlags &= ~0x20;
    }

    uint8_t pad00[0x18];
    uint32_t iChangeFlags;      // 18
    uint8_t pad1c[0x20 - 0x1c];
    uint16_t sLoadFlags;        // 20 src: reasoned name
    uint8_t pad22[0x28 - 0x22];
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

// src: PC_PDB_2019
class ActorPackageLoadFormBuffer
{
public:
    ActorPackageLoadFormBuffer(BGSLoadFormBuffer* apBuffer, TESPackage* apPackage);

    BGSLoadFormBuffer* pBuffer;     // 00
    TESPackage* pPackage;           // 08
};

// src: PC_PDB_2019 (IPackageData; vtable slots from the code)
class IPackageData
{
public:
    virtual ~IPackageData();
    virtual void vp01();
    virtual void vp02();
    virtual void vp03();
    virtual void vp04();
    virtual void vp05();
    virtual void vp06();
    virtual void InitLoadGame(ActorPackageLoadFormBuffer* apBuffer);   // slot 7
    virtual void vp08(TESPackage* apPackage);                          // slot 8
};

// src: PC_PDB_2019 (Crime)
class Crime
{
public:
    void AddtoActorKnowList(ActorHandle aActor);
};

// src: PC_PDB_2019
class BGSObjectInstanceExtra : public BSExtraData
{
public:
    void InitLoadGame(BGSLoadFormBuffer* apBuffer);
};

// The extra data of type 0x38 (the reference this item was dropped from).  src: reasoned name (layout from the code)
struct ExtraDroppedFrom : BSExtraData
{
    ObjectRefHandle hOwner;     // 18
};

// The extra data of type 0x6c (the actor's package data).  src: reasoned name (layout from the code)
struct ExtraPackageData : BSExtraData
{
    IPackageData* pData;        // 18
};

// The extra data of type 0x19 (the running package).  src: reasoned name (layout from the code)
struct ExtraPackage : BSExtraData
{
    TESPackage* pPackage;       // 18
};

// The object loaded by the extra data of type 0x1a.  src: reasoned name (vtable slot from the code)
class ExtraLoadedObject
{
public:
    virtual ~ExtraLoadedObject();
    virtual void vo01(); virtual void vo02(); virtual void vo03(); virtual void vo04(); virtual void vo05();
    virtual void vo06(); virtual void vo07(); virtual void vo08(); virtual void vo09(); virtual void vo0a();
    virtual void vo0b(); virtual void vo0c(); virtual void vo0d(); virtual void vo0e(); virtual void vo0f();
    virtual void vo10(); virtual void vo11(); virtual void vo12();
    virtual void InitLoadGame(BGSLoadFormBuffer* apBuffer);   // slot 19
};

// The extra data of type 0x1a.  src: reasoned name (layout from the code)
struct ExtraLoadedObjectData : BSExtraData
{
    ExtraLoadedObject* pObject; // 18
};

// The extra data of type 0x34 (crimes the actor knows of).  src: reasoned name (layout from the code)
struct ExtraCrimeList : BSExtraData
{
    BSSimpleList<Crime*>* pCrimes;  // 18
};

// The change flag of each extra data type, indexed by type.  src: reasoned name
extern const uint32_t DAT_1436d0f40[];

// src: PC_PDB_2019
class ExtraDataList
{
public:
    void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    BSExtraData* GetExtraData(uint8_t aType) const;
    bool RemoveExtra(uint8_t aType);
    void AddDroppedItem(TESObjectREFR* apRef);

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 0x1400a1000
void ExtraDataList::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESObjectREFR* pRef = apLoadGameBuffer->GetReference();
    Actor* pActor = apLoadGameBuffer->GetActor();
    ObjectRefHandle hactor = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(pActor);
    NiPointer<TESObjectREFR> spactor;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hactor, spactor);
    NiPointer<TESObjectREFR> spActorRef;
    if (pRef) {
        if (apLoadGameBuffer->iChangeFlags & DAT_1436d0f40[0x38]) {
            ExtraDroppedFrom* pDropped = (ExtraDroppedFrom*)GetExtraData(0x38);
            if (pDropped) {
                NiPointer<TESObjectREFR> spref;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pDropped->hOwner, spref);
                TESObjectREFR* pOwner = spref.m_pObject;
                if (pOwner && !pOwner->IsDeleted()) {
                    pOwner->pExtraList->AddDroppedItem(pRef);
                } else {
                    RemoveExtra(0x38);
                    if (!pRef->HasAlias())
                        pRef->MarkAsDeleted();
                }
                if (pOwner)
                    pOwner->DecRefHandle();
            }
        }
        spActorRef = spactor;
        if (spActorRef.m_pObject) {
            if (apLoadGameBuffer->iChangeFlags & DAT_1436d0f40[0x6c]) {
                ExtraPackageData* pExtra = (ExtraPackageData*)GetExtraData(0x6c);
                if (pExtra && pExtra->pData) {
                    IPackageData* pData = pExtra->pData;
                    ExtraPackage* pPackage = (ExtraPackage*)GetExtraData(0x19);
                    if (pPackage) {
                        const bool bFlag = apLoadGameBuffer->GetLoadFlag5();
                        apLoadGameBuffer->SetLoadFlag5(true);
                        ActorPackageLoadFormBuffer loadGameBuffer(apLoadGameBuffer, pPackage->pPackage);
                        pData->InitLoadGame(&loadGameBuffer);
                        pPackage = (ExtraPackage*)GetExtraData(0x19);
                        pData->vp08(pPackage ? pPackage->pPackage : 0);
                        apLoadGameBuffer->SetLoadFlag5(bFlag);
                    } else {
                        RemoveExtra(0x6c);
                    }
                }
            }
            if (apLoadGameBuffer->iChangeFlags & DAT_1436d0f40[0x1a]) {
                ExtraLoadedObjectData* pExtra = (ExtraLoadedObjectData*)GetExtraData(0x1a);
                if (pExtra && pExtra->pObject)
                    pExtra->pObject->InitLoadGame(apLoadGameBuffer);
            }
            if (apLoadGameBuffer->iChangeFlags & DAT_1436d0f40[0x34]) {
                ExtraCrimeList* pExtra = (ExtraCrimeList*)GetExtraData(0x34);
                if (pExtra) {
                    for (BSSimpleList<Crime*>* pNode = pExtra->pCrimes; pNode; pNode = pNode->m_pkNext) {
                        Crime* pCrime = pNode->m_item;
                        if (pCrime)
                            pCrime->AddtoActorKnowList(BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(pActor));
                    }
                }
            }
            if (apLoadGameBuffer->iChangeFlags & DAT_1436d0f40[0x35]) {
                BGSObjectInstanceExtra* pExtra = (BGSObjectInstanceExtra*)GetExtraData(0x35);
                if (pExtra)
                    pExtra->InitLoadGame(apLoadGameBuffer);
            }
        }
    } else {
        spActorRef = spactor;
    }
    if (spActorRef.m_pObject)
        spActorRef.m_pObject->DecRefHandle();
}
}   // namespace f4m_1400a1000

// @f4 0x1400a1300
namespace f4m_1400a1300 {
// src: PC_PDB_2019
class BSExtraData
{
public:
    virtual ~BSExtraData();
    virtual void vx01();
    virtual void vx02();
    virtual void vx03();
    virtual void vx04();
    virtual void vx05(class TESObjectREFR* apRef);             // slot 5

    BSExtraData* pNext;         // 08
    uint8_t pad10[0x18 - 0x10];
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void vf02b();
    virtual void vf02c();
    virtual void vf02d();
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual void vf03b();
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual void vf044();
    virtual void vf045();
    virtual void vf046();
    virtual void vf047();
    virtual void vf048();
    virtual void vf049();
    virtual void vf04a();
    virtual void vf04b();
    virtual void vf04c();
    virtual void vf04d();
    virtual void vf04e();
    virtual void vf04f();
    virtual void vf050();
    virtual void vf051();
    virtual void vf052();
    virtual void vf053();
    virtual void vf054();
    virtual void vf055();
    virtual void vf056();
    virtual void vf057();
    virtual void vf058();
    virtual void vf059();
    virtual void vf05a();
    virtual void vf05b();
    virtual void vf05c();
    virtual void vf05d();
    virtual void vf05e();
    virtual void vf05f();
    virtual void vf060();
    virtual void vf061();
    virtual void vf062();
    virtual void vf063();
    virtual void vf064();
    virtual void vf065();
    virtual void vf066();
    virtual void vf067();
    virtual void vf068();
    virtual void vf069();
    virtual void vf06a();
    virtual void vf06b();
    virtual void vf06c();
    virtual void vf06d();
    virtual void vf06e();
    virtual void vf06f();
    virtual void vf070();
    virtual void vf071();
    virtual void vf072();
    virtual void vf073();
    virtual void vf074();
    virtual void vf075();
    virtual void vf076();
    virtual void vf077();
    virtual void vf078();
    virtual void vf079();
    virtual void vf07a();
    virtual void vf07b();
    virtual void vf07c();
    virtual void vf07d();
    virtual void vf07e();
    virtual void vf07f();
    virtual void vf080();
    virtual void vf081();
    virtual void vf082();
    virtual void vf083();
    virtual void vf084();
    virtual void vf085();
    virtual void vf086();
    virtual void vf087();
    virtual void vf088();
    virtual void vf089();
    virtual void vf08a();
    virtual void vf08b();
    virtual void* Get3D() const;                                // slot 140

    bool IsCreated() const;
    bool GetIs3DParentFlag() const { return (sInGameFormFlags >> 2) & 1; }  // src: reasoned name

    uint8_t pad08[0x14 - 0x08];
    uint32_t iFormID;           // 14
    uint16_t sInGameFormFlags;  // 18
    uint8_t cFormType;          // 1a
};

class TESObjectREFR;
class Actor;

// Casts a reference to an actor (null for anything else).  src: reasoned name
inline Actor* AsActor(TESObjectREFR* apRef);

// src: PC_PDB_2019
class TESObjectREFR : public TESForm
{
public:
    void AttachToParentRef3D();
    void AttachAllChildRef3D();
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
public:
    static void SayToCallBack(void* apData, bool abSuccess);
};

inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef ? (apRef->cFormType == 0x41 ? (Actor*)apRef : 0) : 0;
}

// src: PC_PDB_2019
class BGSLoadFormData
{
public:
    TESObjectREFR* GetReference();

    uint8_t pad00[0x18];
    uint32_t iChangeFlags;      // 18
};

// src: PC_PDB_2019
class BGSLoadFormBuffer
{
public:
    uint8_t pad00[0x28];
    BGSLoadFormData LoadFormData;   // 28
};

// src: PC_PDB_2019
class ActiveEffectList
{
public:
    void FinishLoad(BGSLoadFormBuffer* apBuffer);
};

// The extra data of type 0x71 (a pending say-to topic).  src: reasoned name (layout from the code)
struct ExtraSayToTopicInfo : BSExtraData
{
    void* pTopic;               // 18 src: reasoned name
    void* pTopicInfo;           // 20 src: reasoned name
};

// The extra data of type 0x32 (active effects).  src: reasoned name (layout from the code)
struct ExtraActorMagicEffects : BSExtraData
{
    uint8_t pad18[0x38 - 0x18];
    ActiveEffectList Effects;   // 38
};

// src: PC_PDB_2019
struct ExtraInteraction : BSExtraData
{
    void FinishLoadGame(Actor* apActor);
};

// src: PC_PDB_2019
struct ExtraGroupConstraint : BSExtraData
{
    void FinishLoadGame(TESObjectREFR* apRef);
};

// src: PC_PDB_2019
struct ExtraScriptedAnimDependence : BSExtraData
{
    void FinishLoadGame(TESObjectREFR& arRef);
};

// src: PC_PDB_2019
struct ExtraAliasInstanceArray : BSExtraData
{
    void FinishLoadGame(TESObjectREFR* apRef);

    void* pAliases;             // 18
    uint32_t uiCapacity;        // 20
    uint32_t pad24;
    uint32_t uiSize;            // 28 (array size)
};

// src: PC_PDB_2019
struct ExtraPowerArmor : BSExtraData
{
    void FinishLoadGame(Actor& arActor);
};

namespace Workshop
{
    // src: PC_PDB_2019
    struct ExtraData : BSExtraData
    {
        void FinishLoadGame(TESObjectREFR& arRef);
    };
}

// src: PC_PDB_2019
struct ExtraObjectBreakable : BSExtraData
{
    void FinishLoadGame(TESObjectREFR& arRef);
};

// src: PC_PDB_2019
struct ExtraRadioRepeater : BSExtraData
{
    void FinishLoadGame(TESObjectREFR& arRef);
};

struct ExtraLinkedRef;

// The closure of the linked-ref ForEach lambda.  src: reasoned name
struct LinkedRefFixup
{
    TESObjectREFR** ppRef;
    ExtraLinkedRef* pExtra;
    bool* pChanged;
};

// The closure of the linked-ref-children ConditionalRemove lambda (captures nothing).  src: reasoned name
struct LinkedRefChildFilter
{
};

// src: PC_PDB_2019 (BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16> >)
struct LinkedRefArray
{
    void FUN_1400a5c10(LinkedRefFixup& arFunctor);           // ForEach<lambda>
};

// src: PC_PDB_2019 (BSTArray<ExtraLinkedRefChildren::LinkedRefChild, BSTSmallArrayHeapAllocator<16> >)
struct LinkedRefChildArray
{
    void FUN_1400a41d0(LinkedRefChildFilter& arFunctor, bool abShrink);   // ConditionalRemove<lambda>
};

// src: PC_PDB_2019
struct ExtraLinkedRef : BSExtraData
{
    LinkedRefArray LinkedRefs;  // 18
};

// src: PC_PDB_2019
struct ExtraLinkedRefChildren : BSExtraData
{
    LinkedRefChildArray Children;   // 18
};

// The extra data of type 0x16 (a chain of extra data finished with the reference).  src: reasoned name (layout from the code)
struct ExtraDependentList : BSExtraData
{
    BSExtraData* pHead;         // 18
};

// The change flag of each extra data type, indexed by type.  src: reasoned name
extern const uint32_t DAT_1436d0f40[];

// src: PC_PDB_2019
class ExtraDataList
{
public:
    void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    BSExtraData* GetExtraData(uint8_t aType) const;
    void RemoveExtra(BSExtraData* apExtra, bool abDelete);

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 0x1400a1300
void ExtraDataList::FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESObjectREFR* pRef = apLoadGameBuffer->LoadFormData.GetReference();
    if (apLoadGameBuffer->LoadFormData.iChangeFlags & DAT_1436d0f40[0x71]) {
        ExtraSayToTopicInfo* pSay = (ExtraSayToTopicInfo*)GetExtraData(0x71);
        if (pSay) {
            Actor* pActor = AsActor(pRef);
            if (pActor)
                Actor::SayToCallBack((void*)(uintptr_t)pRef->iFormID, pSay->pTopic && pSay->pTopicInfo);
        }
    }
    if (pRef) {
        if (apLoadGameBuffer->LoadFormData.iChangeFlags & DAT_1436d0f40[0x32]) {
            ExtraActorMagicEffects* pEffects = (ExtraActorMagicEffects*)GetExtraData(0x32);
            if (pEffects)
                pEffects->Effects.FinishLoad(apLoadGameBuffer);
        }
        if (apLoadGameBuffer->LoadFormData.iChangeFlags & DAT_1436d0f40[0xa9]) {
            ExtraInteraction* pInteraction = (ExtraInteraction*)GetExtraData(0xa9);
            if (pInteraction)
                pInteraction->FinishLoadGame(AsActor(pRef));
        }
        if (apLoadGameBuffer->LoadFormData.iChangeFlags & DAT_1436d0f40[0xae]) {
            ExtraGroupConstraint* pConstraint = (ExtraGroupConstraint*)GetExtraData(0xae);
            if (pConstraint)
                pConstraint->FinishLoadGame(pRef);
        }
        if (apLoadGameBuffer->LoadFormData.iChangeFlags & DAT_1436d0f40[0xaf]) {
            ExtraScriptedAnimDependence* pDependence = (ExtraScriptedAnimDependence*)GetExtraData(0xaf);
            if (pDependence)
                pDependence->FinishLoadGame(*pRef);
        }
        if (apLoadGameBuffer->LoadFormData.iChangeFlags & DAT_1436d0f40[0x88]) {
            ExtraAliasInstanceArray* pAliases = (ExtraAliasInstanceArray*)GetExtraData(0x88);
            if (pAliases) {
                pAliases->FinishLoadGame(pRef);
                if (pAliases->uiSize == 0)
                    RemoveExtra(pAliases, true);
            }
        }
        if (apLoadGameBuffer->LoadFormData.iChangeFlags & DAT_1436d0f40[0xbb]) {
            ExtraPowerArmor* pPowerArmor = (ExtraPowerArmor*)GetExtraData(0xbb);
            Actor* pActor = AsActor(pRef);
            if (pPowerArmor && pActor)
                pPowerArmor->FinishLoadGame(*pActor);
        }
        if (apLoadGameBuffer->LoadFormData.iChangeFlags & DAT_1436d0f40[0xbf]) {
            Workshop::ExtraData* pWorkshop = (Workshop::ExtraData*)GetExtraData(0xbf);
            if (pWorkshop)
                pWorkshop->FinishLoadGame(*pRef);
        }
        if (apLoadGameBuffer->LoadFormData.iChangeFlags & DAT_1436d0f40[0x50]) {
            ExtraLinkedRef* pLinkedRef = (ExtraLinkedRef*)GetExtraData(0x50);
            if (pLinkedRef) {
                TESObjectREFR* pOwner = pRef;
                bool bChanged = true;
                LinkedRefFixup fixup = { &pOwner, pLinkedRef, &bChanged };
                pLinkedRef->LinkedRefs.FUN_1400a5c10(fixup);
            }
        }
        ExtraLinkedRefChildren* pChildren = (ExtraLinkedRefChildren*)GetExtraData(0x51);
        if (pChildren) {
            LinkedRefChildFilter filter;
            pChildren->Children.FUN_1400a41d0(filter, true);
        }
        if (apLoadGameBuffer->LoadFormData.iChangeFlags & DAT_1436d0f40[0xc6]) {
            ExtraObjectBreakable* pBreakable = (ExtraObjectBreakable*)GetExtraData(0xc6);
            if (pBreakable)
                pBreakable->FinishLoadGame(*pRef);
        }
        if (apLoadGameBuffer->LoadFormData.iChangeFlags & DAT_1436d0f40[0x82]) {
            ExtraRadioRepeater* pRepeater = (ExtraRadioRepeater*)GetExtraData(0x82);
            if (pRepeater)
                pRepeater->FinishLoadGame(*pRef);
        }
        if (pRef->IsCreated() && pRef->Get3D() && pRef->GetIs3DParentFlag()) {
            pRef->AttachToParentRef3D();
            pRef->AttachAllChildRef3D();
        }
        if (apLoadGameBuffer->LoadFormData.iChangeFlags & DAT_1436d0f40[0x16]) {
            ExtraDependentList* pList = (ExtraDependentList*)GetExtraData(0x16);
            if (pList) {
                for (BSExtraData* pExtra = pList->pHead; pExtra; pExtra = pExtra->pNext)
                    pExtra->vx05(pRef);
            }
        }
    }
}
}   // namespace f4m_1400a1300

// @f4 0x1400a1b60
namespace f4m_1400a1b60 {
// A list of extra data, cleared of entries by type (stand-in).
struct ExtraDataStore;

void FUN_140043ea0(ExtraDataStore* a_store, unsigned char a_type);

// The object whose flags decide whether one more type is cleared (earlier fields not known here).
struct FlaggedObject
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	unsigned int unk40;
	unsigned int m_flags;
};

// Clears extra data of types 0x41, 0x3C and 0x40 from the store, and of type 0x12 too when the object's top flag bit
// is set.
void FUN_1400a1b60(ExtraDataStore* a_store, FlaggedObject* a_object)
{
	FUN_140043ea0(a_store, 0x41);
	FUN_140043ea0(a_store, 0x3C);
	FUN_140043ea0(a_store, 0x40);
	if (a_object->m_flags & 0x80000000)
		FUN_140043ea0(a_store, 0x12);
}
}   // namespace f4m_1400a1b60

// @f4 0x1400a1bb0
namespace f4m_1400a1bb0 {
struct BSReadWriteLock {
    volatile uint32_t writerThread;
    volatile uint32_t lock;
};

extern "C" void FUN_141b10930(BSReadWriteLock* lock);
extern "C" void FUN_141b10bf0(BSReadWriteLock* lock);

struct BSAutoReadLockPtr {
    BSReadWriteLock* lock;
    BSAutoReadLockPtr(BSReadWriteLock* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoReadLockPtr() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct BSExtraData {
    uint64_t vftable;
    BSExtraData* next;
    uint16_t pad10;
    uint8_t type12;
};

struct ExtraDataList {
    uint64_t vftable;
    BSExtraData* head;
    uint64_t pad10;
    uint8_t* presence;
    BSReadWriteLock lock20;

    bool HasType(uint8_t type) const {
        bool result = false;
        if (presence) {
            uint32_t byteIdx = static_cast<uint32_t>(type) >> 3;
            if (byteIdx < 0x1b) {
                result = (presence[byteIdx] & (1 << (type & 7))) != 0;
            }
        }
        return result;
    }
};

extern "C" void FUN_1400436a0(const ExtraDataList* self, uint8_t type);

// src: PC_PDB_2019 0x1400a1bb0
void fn_1400a1bb0(const ExtraDataList* self) {
    bool present[0xd6];
    uint32_t counts[0xd6] = {0};
    for (uint8_t i = 0; i < 0xd6; ++i) {
        bool has = false;
        {
            BSAutoReadLockPtr guard(const_cast<BSReadWriteLock*>(&self->lock20));
            has = self->HasType(i);
        }
        present[i] = has;
        if (has) {
            FUN_1400436a0(self, i);
        }
    }
    for (BSExtraData* cur = self->head; cur; cur = cur->next) {
        ++counts[cur->type12];
    }
}
}   // namespace f4m_1400a1bb0

// @f4 0x1400a1f20
namespace f4m_1400a1f20 {
struct ExtraDataStore;
struct VisitedObject;

// The extra data of type 0x50: a list of entries starts at +0x18.
struct ListExtra
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* m_entries;
};

// What the visit over the entries carries: the object looked for, the extra and the result flag.
struct EntryVisit
{
	VisitedObject** object;
	ListExtra* extra;
	bool* found;
};

ListExtra* FUN_1400436a0(ExtraDataStore* a_store, unsigned char a_type);
void FUN_1400a5ce0(void** a_entries, EntryVisit& a_visit);

// Looks the object up among the entries of the store's extra data of type 0x50.
void FUN_1400a1f20(ExtraDataStore* a_store, VisitedObject* a_object)
{
	ListExtra* extra = FUN_1400436a0(a_store, 0x50);
	if (extra && a_object)
	{
		VisitedObject* object = a_object;
		bool found = false;
		EntryVisit visit = { &object, extra, &found };
		FUN_1400a5ce0(&extra->m_entries, visit);
	}
}
}   // namespace f4m_1400a1f20

// @f4 0x1400a1f80
namespace f4m_1400a1f80 {
extern "C" char DAT_142c51fe8[];
extern "C" void FUN_141b41d40(void* p);

struct S {
    void* vtbl;    // +0
    void* f8;      // +8
    uint16_t f10;  // +0x10
    uint8_t type;  // +0x12
    char pad[5];   // +0x13
    char f18[8];   // +0x18
};

S* FUN_1400a1f80(S* self)
{
    self->type = 6;
    self->f8 = nullptr;
    self->f10 = 0;
    self->vtbl = DAT_142c51fe8;
    FUN_141b41d40((char*)self + 0x18);
    return self;
}
}   // namespace f4m_1400a1f80

// @f4 0x1400a1fc0
namespace f4m_1400a1fc0 {
// Reads a packed record from a byte stream: one 32-bit value widened into a
// 64-bit field, a byte header with three byte flags, and three 32-bit fields.
// src: reasoned name from the packed-record reader family

struct Record
{
    unsigned long long value;  // +0x00
    unsigned char header;      // +0x08
    unsigned char flag09;      // +0x09
    unsigned char flag0a;      // +0x0a
    unsigned char flag0b;      // +0x0b
    unsigned int field0c;      // +0x0c
    unsigned int field10;      // +0x10
    unsigned int field14;      // +0x14
};

struct Reader
{
    char pad00[0x10];
    unsigned char* cursor;  // +0x10

    void ReadBytes(void* dst, unsigned int count)
    {
        unsigned char* out = (unsigned char*)dst;
        for (unsigned int i = 0; i < count; ++i)
            out[i] = *cursor++;
    }
};

void FUN_1400a1fc0(Record* record, Reader* reader)
{
    unsigned int value = 0;
    reader->ReadBytes(&value, 4);

    record->header = *reader->cursor++;
    record->flag09 = *reader->cursor++;
    record->flag0a = *reader->cursor++;
    record->flag0b = *reader->cursor++;
    reader->ReadBytes(&record->field0c, 4);
    reader->ReadBytes(&record->field10, 4);
    reader->ReadBytes(&record->field14, 4);

    record->value = value;
}
}   // namespace f4m_1400a1fc0
