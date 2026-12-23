// src/f4staging/f4blk_1403b0000_9_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1403b95f0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1403b95f0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESObjectCELL;
class Actor;
class BSFadeNode;

class BSHandleRefObject : public NiRefObject
{
public:
    unsigned int DecRefCount()
    {
        unsigned int uiCount = static_cast<unsigned int>(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));
        if ((uiCount & 0x3FF) == 0)
            DeleteThis();
        return uiCount;
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
        m_pObject = arOther.m_pObject;
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class AllocatorT = BSTArrayHeapAllocator>
class BSTArray : public AllocatorT, public BSTArrayBase
{
public:
    BSTArray() {}

    explicit BSTArray(uint32_t auiInitialSize)
    {
        BSTArrayAllocatorFunctor<AllocatorT> functor(this);
        InitialReserve(functor, auiInitialSize, sizeof(T));
    }

    void DestroyElements(T* apItems, uint32_t auiCount)
    {
        for (uint32_t i = 0; i < auiCount; ++i)
            apItems[i].~T();
    }

    ~BSTArray()
    {
        T* pItems = static_cast<T*>(this->data);
        if (pItems)
        {
            DestroyElements(pItems, this->size);
            this->Deallocate();
            this->size = 0;
        }
    }

    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex;
        {
            BSTArrayAllocatorFunctor<AllocatorT> functor(this);
            uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        }
        if (uiIndex != static_cast<uint32_t>(-1))
        {
            T* pDest = static_cast<T*>(this->data) + uiIndex;
            if (pDest)
                new (pDest) T(arItem);
        }
        return uiIndex;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual BSFadeNode* IsFadeNode(); // +0x30 (slot 6)

    uint8_t aObjectData[0x100]; // +0x08..+0x107
    struct NiTFlags { uint64_t uiFlags; void ClearBit(uint64_t auiMask) { uiFlags &= ~auiMask; } } kFlags;
};

class BSFadeNode : public NiAVObject
{
public:
    uint8_t aNodeData[0x90]; // +0x110..+0x19f
    float fNearDistSqr;      // +0x1a0
    float fFarDistSqr;       // +0x1a4
    uint8_t aFadeData[0xc];  // +0x1a8..+0x1b3
    float fCurrentFade;      // +0x1b4
    float fBoundRadius;      // +0x1b8
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // TESForm has 74 slots (0..73, +0x000..+0x248); Get3D() is at +0x460 (slot 140)
    virtual void RefSlot74();
    virtual void RefSlot75();
    virtual void RefSlot76();
    virtual void RefSlot77();
    virtual void RefSlot78();
    virtual void RefSlot79();
    virtual void RefSlot80();
    virtual void RefSlot81();
    virtual void RefSlot82();
    virtual void RefSlot83();
    virtual void RefSlot84();
    virtual void RefSlot85();
    virtual void RefSlot86();
    virtual void RefSlot87();
    virtual void RefSlot88();
    virtual void RefSlot89();
    virtual void RefSlot90();
    virtual void RefSlot91();
    virtual void RefSlot92();
    virtual void RefSlot93();
    virtual void RefSlot94();
    virtual void RefSlot95();
    virtual void RefSlot96();
    virtual void RefSlot97();
    virtual void RefSlot98();
    virtual void RefSlot99();
    virtual void RefSlot100();
    virtual void RefSlot101();
    virtual void RefSlot102();
    virtual void RefSlot103();
    virtual void RefSlot104();
    virtual void RefSlot105();
    virtual void RefSlot106();
    virtual void RefSlot107();
    virtual void RefSlot108();
    virtual void RefSlot109();
    virtual void RefSlot110();
    virtual void RefSlot111();
    virtual void RefSlot112();
    virtual void RefSlot113();
    virtual void RefSlot114();
    virtual void RefSlot115();
    virtual void RefSlot116();
    virtual void RefSlot117();
    virtual void RefSlot118();
    virtual void RefSlot119();
    virtual void RefSlot120();
    virtual void RefSlot121();
    virtual void RefSlot122();
    virtual void RefSlot123();
    virtual void RefSlot124();
    virtual void RefSlot125();
    virtual void RefSlot126();
    virtual void RefSlot127();
    virtual void RefSlot128();
    virtual void RefSlot129();
    virtual void RefSlot130();
    virtual void RefSlot131();
    virtual void RefSlot132();
    virtual void RefSlot133();
    virtual void RefSlot134();
    virtual void RefSlot135();
    virtual void RefSlot136();
    virtual void RefSlot137();
    virtual void RefSlot138();
    virtual void RefSlot139();
    virtual NiAVObject* Get3D() const; // slot 140 (+0x460)

    void UpdateReference3D();
    bool GetVisibleDistant() const;

    Actor* AsActor()
    {
        return (cFormType == 0x41) ? reinterpret_cast<Actor*>(this) : 0;
    }
};

class ProcessLists
{
public:
    void ChangeProcessLevel(TESObjectCELL* apCell, bool abChangeToHigh, bool abForce);
};

struct CellProcessState
{
    uint8_t aData[0x100d];
    bool bSkipProcessChange;
};

extern CellProcessState* DAT_1458cf080;
extern ProcessLists* DAT_1458cee98;

class TESObjectCELL : public TESForm
{
private:
    void CellRefLockEnter();

public:
    void UpdateReferences3DandProcess();

    uint8_t aCellHeader[0x50];                                               // +0x20..+0x6f
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;   // +0x70..+0x87
    uint8_t aCellMiddle[0x38];                                               // +0x88..+0xbf
    BSSpinLock kSpinLock;                                                    // +0xc0..+0xc7
};

// src: PC_PDB_2019 0x1403b95f0
void TESObjectCELL::UpdateReferences3DandProcess()
{
    if (DAT_1458cf080 && !DAT_1458cf080->bSkipProcessChange)
        DAT_1458cee98->ChangeProcessLevel(this, false, false);

    CellRefLockEnter();

    BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator> kActorRefs(10);

    for (int32_t i = static_cast<int32_t>(ReferencesA.size) - 1; i >= 0; --i)
    {
        TESObjectREFR* pRaw = ReferencesA[i];
        if (pRaw)
        {
            NiPointer<TESObjectREFR> spRef(pRaw);
            if (spRef->AsActor())
                kActorRefs.Add(spRef);
            else
                spRef->UpdateReference3D();

            if (spRef->GetVisibleDistant() && spRef->Get3D())
            {
                NiAVObject* p3D = spRef->Get3D();
                if (static_cast<uint8_t>((p3D->kFlags.uiFlags >> 14) & 1))
                {
                    BSFadeNode* pFadeNode = p3D->IsFadeNode();
                    if (pFadeNode)
                    {
                        pFadeNode->fNearDistSqr = 0.0f;
                        pFadeNode->fFarDistSqr = 0.0f;
                        pFadeNode->fCurrentFade = 1.0f;
                        pFadeNode->fBoundRadius = 0.0f;
                        pFadeNode->kFlags.ClearBit(0x2000000000ULL);
                    }
                }
            }
        }
        else
        {
            ReferencesA.Remove(i, 1);
        }
    }

    for (uint32_t i = 0; i < kActorRefs.size; ++i)
        kActorRefs[i]->UpdateReference3D();

    kSpinLock.Unlock();
}
}   // namespace f4m_1403b95f0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
