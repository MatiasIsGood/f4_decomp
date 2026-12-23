// src/f4staging/f4blk_140800000_c_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "MagicTarget.h"
#include "ActorState.h"

// @f4 0x14080c080
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14080c080 {
// src: PC_PDB_2019 0x14080c080
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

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
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

class BSTAlignedHeapArrayAllocatorBase
{
public:
    void* QBuffer() { return pBuffer; }
    void Deallocate();

protected:
    ~BSTAlignedHeapArrayAllocatorBase();

public:
    void* pBuffer;
    unsigned int iAllocSize;
};

template <int Alignment>
struct BSTAlignedHeapArrayAllocator
{
    class BSTAlignedHeapArrayAllocator_Allocator : public BSTAlignedHeapArrayAllocatorBase {};
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiAllocSize;   // the top bit is set while the local buffer is used
};

template <unsigned int LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return (uiAllocSize & 0x80000000) ? cLocalBuffer : pHeapBuffer; }

    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[LocalSize];
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        Clear(true);
    }

    void Clear(bool abFreeMemory)
    {
        if (this->QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pEntry = static_cast<T*>(this->QBuffer()) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i)
        {
            pEntry->~T();
            ++pEntry;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // Placeholders for the TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void Unused250(), Unused258(), Unused260(), Unused268(), Unused270(), Unused278(), Unused280(), Unused288();
    virtual void Unused290(), Unused298(), Unused2A0(), Unused2A8(), Unused2B0(), Unused2B8(), Unused2C0(), Unused2C8();
    virtual void Unused2D0(), Unused2D8(), Unused2E0(), Unused2E8(), Unused2F0(), Unused2F8(), Unused300(), Unused308();
    virtual void Unused310(), Unused318(), Unused320(), Unused328(), Unused330(), Unused338(), Unused340(), Unused348();
    virtual void Unused350(), Unused358(), Unused360(), Unused368(), Unused370(), Unused378(), Unused380(), Unused388();
    virtual void Unused390(), Unused398(), Unused3A0(), Unused3A8(), Unused3B0(), Unused3B8(), Unused3C0(), Unused3C8();
    virtual void Unused3D0(), Unused3D8(), Unused3E0(), Unused3E8(), Unused3F0(), Unused3F8(), Unused400(), Unused408();
    virtual void Unused410(), Unused418(), Unused420(), Unused428(), Unused430(), Unused438(), Unused440(), Unused448();
    virtual void Unused450(), Unused458(), Unused460(), Unused468(), Unused470(), Unused478(), Unused480(), Unused488();
    virtual void Unused490(), Unused498(), Unused4A0(), Unused4A8(), Unused4B0(), Unused4B8(), Unused4C0(), Unused4C8();
    virtual void Unused4D0(), Unused4D8(), Unused4E0(), Unused4E8(), Unused4F0(), Unused4F8(), Unused500(), Unused508();
    virtual void Unused510(), Unused518(), Unused520(), Unused528(), Unused530(), Unused538(), Unused540(), Unused548();
    virtual void Unused550(), Unused558(), Unused560(), Unused568(), Unused570(), Unused578(), Unused580(), Unused588();
    virtual void Unused590(), Unused598(), Unused5A0(), Unused5A8(), Unused5B0(), Unused5B8(), Unused5C0(), Unused5C8();
    virtual void Unused5D0(), Unused5D8(), Unused5E0(), Unused5E8(), Unused5F0(), Unused5F8();
    virtual bool IsDead(bool abNotEssential) const;   // +0x600

    unsigned char unk030[0xe0];   // the other bases and fields of TESObjectREFR (not used here)
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool ShouldBeRagdolled() const;

    unsigned char unk138[0x24c];   // fields not used here
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMyKiller;   // 0x384
    unsigned char unk388[0xb4];   // fields not used here
    unsigned int uiFlags;   // 0x43c
};

class BGSAction;

class ActionInput
{
public:
    enum ACTIONPRIORITY : int;
    struct Data
    {
        Data(float afValue) : fValue(afValue) {}
        float fValue;   // name is a guess
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData);

public:
    NiPointer<TESObjectREFR> spRef;         // +08 name is a guess
    NiPointer<TESObjectREFR> spTargetRef;   // +10 name is a guess
    BGSAction* pAction;                     // +18 name is a guess
    ACTIONPRIORITY ePriority;               // +20 name is a guess
    Data data;                              // +24 name is a guess
};

class ActionOutput
{
public:
    ActionOutput() : uiUnknown10(0), pUnknown18(0), pUnknown20(0), uiUnknown28(0) {}

    BSFixedString strEvent;         // +00 name is a guess
    BSFixedString strSecondEvent;   // +08 name is a guess
    uint32_t uiUnknown10;           // meaning unknown
    void* pUnknown18;               // meaning unknown (zeroed as a pointer)
    void* pUnknown20;               // meaning unknown (zeroed as a pointer)
    uint32_t uiUnknown28;           // meaning unknown
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData)
        : ActionInput(aePriority, apRef, apAction, apTargetRef, aData), uiUnknown58(0)
    {
    }
    virtual ~BGSActionData() {}

    uint32_t uiUnknown58;   // meaning unknown
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData)
        : BGSActionData(aePriority, apRef, apAction, apTargetRef, aData)
    {
    }

    virtual bool DoIt();
};

class HandleManager;

enum
{
    INDEX_MASK = (1u << 21) - 1,
    AGE_MASK = ((1u << 5) - 1) << 21,
    IN_USE_BIT = 1u << 26
};

struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & INDEX_MASK;
            uint32_t uiAge = uiHandle & AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & IN_USE_BIT) || (rEntry.uiBits & AGE_MASK) != uiAge
                || (aspObject->m_uiRefCount >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

// AnimationSystemUtils::GetDefaultObjectForActionInstantInitializeToBaseState (PC_PDB_2019 callee name)
BGSAction* FUN_140802c30();

extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;   // compared with Actor::hMyKiller (the empty handle)

class BSTransformDeltaEvent;
template <class Event> class BSTEventSource;
enum BSEventNotifyControl : int;

struct CharacterData
{
    unsigned char unk000[0x100];   // fields not used here
    BSFixedString unk100;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;   // 0x108
    BSTArray<void*> unk110;
    BSFixedString unk128;
    unsigned char unk130[0x14];
    bool unk144;
    unsigned char unk145[0xb];
};

class BGSSynchronizedAnimationInstance : public BSTEventSink<BSTransformDeltaEvent>, public BSIntrusiveRefCounted
{
public:
    virtual ~BGSSynchronizedAnimationInstance();
    virtual BSEventNotifyControl ProcessEvent(const BSTransformDeltaEvent& arEvent, BSTEventSource<BSTransformDeltaEvent>* apSource);

    void RevertActorForSyncAnim(Actor& arActor);

    BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> CurSceneCharactersA;   // 0x10
    BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 2> AllSceneCharactersA;   // 0x28
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefrHandleManager;

BGSSynchronizedAnimationInstance::~BGSSynchronizedAnimationInstance()
{
    for (uint32_t i = 0; i < AllSceneCharactersA.size; ++i)
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& rhRef = AllSceneCharactersA[i];
        NiPointer<TESObjectREFR> sprefr;
        RefrHandleManager::GetSmartPointer(rhRef, sprefr);
        if (sprefr)
        {
            Actor* pActor = sprefr->cFormType == 0x41 ? static_cast<Actor*>(sprefr.m_pObject) : 0;   // ACHR
            if (pActor)
                pActor->uiFlags &= ~0x800000;
        }
    }

    bool bFound = false;
    for (uint32_t i = 0; i < CurSceneCharactersA.size && !bFound; ++i)
    {
        NiPointer<TESObjectREFR> sprefr;
        RefrHandleManager::GetSmartPointer(CurSceneCharactersA[i].hRef, sprefr);
        if (sprefr)
        {
            Actor* pActor = sprefr->cFormType == 0x41 ? static_cast<Actor*>(sprefr.m_pObject) : 0;
            if (pActor && pActor->IsDead(false))
            {
                for (uint32_t j = 0; j < CurSceneCharactersA.size && !bFound; ++j)
                    bFound = pActor->hMyKiller.iBits != DAT_1438cce04.iBits && pActor->hMyKiller.iBits == CurSceneCharactersA[j].hRef.iBits;
            }
        }
    }

    for (uint32_t i = 0; i < CurSceneCharactersA.size; ++i)
    {
        NiPointer<TESObjectREFR> sprefr;
        RefrHandleManager::GetSmartPointer(CurSceneCharactersA[i].hRef, sprefr);
        if (sprefr)
        {
            Actor* pActor = sprefr->cFormType == 0x41 ? static_cast<Actor*>(sprefr.m_pObject) : 0;
            if (pActor)
            {
                if (pActor->nLifeState == 7)
                {
                    if (!pActor->ShouldBeRagdolled())
                        pActor->uiFlags |= 0x40;
                }
                else if (!CurSceneCharactersA[i].unk144 && !pActor->ShouldBeRagdolled())
                {
                    TESActionData actionData(ActionInput::ACTIONPRIORITY(2), sprefr, FUN_140802c30(), 0, 0.0f);
                    actionData.DoIt();
                }
                RevertActorForSyncAnim(*pActor);
            }
        }
    }
}
}   // namespace f4m_14080c080
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
