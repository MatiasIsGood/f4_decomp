// src/f4staging/f4blk_140e10000_6_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x140e16230
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140e16230 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140e16230 (function name, parameters and locals)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class ActorCause;
class ActorValueInfo;
class BGSAnimationSequencer;
class BGSDialogueBranch;
class BGSInventoryItem;
class BGSInventoryList;
class BGSLocation;
class BGSOutfit;
class BGSScene;
class BSFaceGenNiNode;
class ExtraDataList;
class MagicTarget;
class NiAVObject;
class TESActorBase;
class TESContainer;
class TESPackage;
class TESTopicInfo;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct DialogueResponse;
struct TrapData;
struct TrapEntry;
struct TargetEntry;
enum BIPED_OBJECT {};
enum BGSEquipIndex {};
enum EQUIP_TYPE {};
enum IO_TASK_PRIORITY {};
enum ITEM_REMOVE_REASON
{
    IRR_NONE = 0
};

namespace BGSInventoryListEvent
{
    struct Event;
}

// src: PDB 1.10.155 (members, the constructor and the destructor)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, the constructor, QAllocSize, QBuffer and Deallocate)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, operator[],
// AddUninitialized, Add and Clear with its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (the base, the default constructor)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (base, size)
class TESBoundObject : public TESForm
{
public:
    // TESForm::IsCreated (src: PDB 1.10.155): the shared map names the game's copy at this address.
    bool FUN_140153cc0() const;

    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (base; the size, 0x68)
class TESFullName : public BaseFormComponent
{
public:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (class, the virtual destructor and the first virtual functions in the PDB's order)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const class ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const class ActorValueInfo&) const;
    virtual float GetBaseActorValue(const class ActorValueInfo&) const;
};

// src: PDB 1.10.155 (class, the first bases, the new virtual functions up to RemoveItem in the PDB's order, the nested
// struct RemoveItemData declared, the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    // src: PDB 1.10.155 (members, the constructor with its parameters)
    struct RemoveItemData
    {
        RemoveItemData(TESBoundObject* apObject, int aiNumber, ITEM_REMOVE_REASON aeReason, unsigned int auiStackID,
                       TESObjectREFR* apOtherCont, const NiPoint3* apDropLoc, const NiPoint3* apRotate)
            : pObject(apObject), iNumber(aiNumber), eReason(aeReason), pOtherContainer(apOtherCont), pDropLoc(apDropLoc),
              pRotate(apRotate)
        {
            if (auiStackID != 0xffffffff) StackDataA.Add(auiStackID);
        }

        BSTSmallArray<unsigned int, 4> StackDataA;  // 00
        TESBoundObject* pObject;                     // 20
        int iNumber;                                 // 28
        ITEM_REMOVE_REASON eReason;                  // 2c
        TESObjectREFR* pOtherContainer;              // 30
        const NiPoint3* pDropLoc;                    // 38
        const NiPoint3* pRotate;                     // 40
    };

    virtual float GetBaseActorValue(const class ActorValueInfo&) const;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3&, NiPoint3&, TESForm*&, TESForm*);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation*);
    virtual void Update3DPosition(bool);
    virtual void UpdateSoundCallBack(bool);
    virtual bool SetDialoguewithPlayer(bool, bool, TESTopicInfo*);
    virtual void AddDynamicIdleCRC(unsigned int);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int*, unsigned int) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool);
    virtual class BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual class BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene*);
    virtual bool UpdateInDialogue(DialogueResponse*, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch*);
    virtual void StopCurrentDialogue(bool);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(class ActorCause*);
    virtual class ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3&);
    virtual void UpdateRefLight(float);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData&);

protected:
    virtual ~TESObjectREFR();

public:
    uint8_t unknown060[0x98];
    BGSInventoryList* pInventoryList;  // f8
    uint8_t unknown100[0x10];
};

// src: PDB 1.10.155 (base; the size, 0xd0)
class MagicItem : public TESBoundObject
{
public:
    uint8_t unknown068[0x68];
};

// src: PDB 1.10.155 (base)
class AlchemyItem : public MagicItem
{
};

// src: PDB 1.10.155 (class; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x380];
};

// src: PC_PDB_2019 0x140ec2130, 0x140ec2180; src: PDB 1.10.155 (class, the first base, the nested struct
// ScopedInventoryChangeMessageContext with its members, the constructor and the destructor)
class PlayerCharacter : public Actor
{
public:
    struct ScopedInventoryChangeMessageContext
    {
        ScopedInventoryChangeMessageContext(bool aSuppressMessages, bool aSuppressAudio);
        ~ScopedInventoryChangeMessageContext();

        const bool SuppressMessages;
        const bool SuppressAudio;
    };
};

// src: PDB 1.10.155 (class; the member DecrementRef with its parameter)
class BGSCreatedObjectManager
{
public:
    void DecrementRef(AlchemyItem* apItem);
};

// a .data global with no name in the shared map
extern TESObjectREFR* DAT_1459d6fd0;

// a .data global with no name in the shared map
extern BGSCreatedObjectManager* DAT_1458d0788;

namespace
{

// src: PC_PDB_2019 0x140e16230
void DrinkPotionSuccessCallback(MagicItem& arSpell, TESObjectREFR* apTarget, unsigned int aPayload)
{
    MagicItem* pSpell = &arSpell;
    if (!apTarget) return;
    TESObjectREFR* pTarget = apTarget->cFormType == 0x41 ? apTarget : 0;
    if (pTarget)
    {
        PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(pTarget == DAT_1459d6fd0, false);
        TESObjectREFR::RemoveItemData data(static_cast<TESBoundObject*>(pSpell), 1, IRR_NONE, aPayload, 0, 0, 0);
        pTarget->RemoveItem(data);
    }
    if (pTarget && pSpell->FUN_140153cc0())
        DAT_1458d0788->DecrementRef(static_cast<AlchemyItem*>(pSpell));
}

}  // namespace
}   // namespace f4m_140e16230
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
