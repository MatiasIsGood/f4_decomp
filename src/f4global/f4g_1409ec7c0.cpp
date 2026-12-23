// src: PC_PDB_2019 0x1409ec7c0
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include <intrin.h>

class ActorValueInfo;
class BSExtraData;
class BGSObjectInstanceExtra
{
public:
    virtual ~BGSObjectInstanceExtra();
};
class HandleManager;
namespace BGSMod { namespace Attachment { class Mod; } }

template <class T1, class T2> struct BSTTuple { T1 first; T2 second; };
typedef BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> ModAndIndex;

// The engine's intrusive smart pointer.
template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& arHandle, NiPointer<T>& arSmartPointer);
};

template <class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValue
{
public:
    unsigned char pad_000[0xd8];
    ActorValueInfo* pCarryWeight;   // 0xd8
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;
    void* pHead;
    void* pTail;
    unsigned char* pFlags;
};

// Read lock held for a scope.
class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { FUN_141b10930(pLock); }
    ~BSAutoReadLock() { if (pLock) FUN_141b10bf0(pLock); }
    static void FUN_141b10930(BSReadWriteLock* apLock);
    static void FUN_141b10bf0(BSReadWriteLock* apLock);
    BSReadWriteLock* pLock;
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aeType) const
    {
        BSAutoReadLock kLock(&ExtraLock);
        return Extras.GetExtraData(aeType);
    }
    unsigned int uiRefCount;   // 0x0
    BaseExtraList Extras;      // 0x8
    mutable BSReadWriteLock ExtraLock;   // 0x20
};

class ModTreeNode;
class RefCountedGlobal
{
public:
    virtual ~RefCountedGlobal();
    unsigned int uiRefCount;
};

// A scrap-heap array with an initial reservation.
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    class iterator
    {
    public:
        iterator(T* ap) : p(ap) {}
        iterator(const iterator& a) : p(a.p) {}
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& a) const { return p != a.p; }
        T* p;
    };
    BSScrapArray(uint32_t auiCount)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        this->InitialReserve(kFunctor, auiCount, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
    }
    iterator begin() { return iterator(this->size ? static_cast<T*>(this->data) : 0); }
    iterator end() { return iterator(this->size ? static_cast<T*>(this->data) + this->size : 0); }
};
struct ModLambda { NiPointer<TESObjectREFR>* psprobot; BGSObjectInstanceExtra** ppobjectInstanceExtra; };
struct LooseInner { BGSObjectInstanceExtra** ppobjectInstanceExtra; };
struct LooseOuter { bool* pbFound; LooseInner* pInner; };
struct LooseWrap { LooseOuter* pOuter; };

int FUN_1409ecab0(ModLambda* apThis, ModAndIndex* apEntry);
void FUN_1409f0b40(BGSObjectInstanceExtra* apThis, LooseWrap* apFunc);
template<class It> __forceinline void ForEachIt(It first, uint32_t uiSize, ModAndIndex* pData, ModLambda& rFunc)
{
    ModAndIndex* pEnd = !uiSize ? 0 : pData + (size_t)uiSize;
    for (; first != It(pEnd); ++first)
        if (FUN_1409ecab0(&rFunc, &*first) != 1)
            break;
}
float FUN_140d871f0(Actor* apActor);
void FUN_1409e8db0(const ModTreeNode* apNode, BSScrapArray<ModAndIndex>* apMods);

extern unsigned char DAT_1437599b0;
extern volatile int DAT_143759a9c;
extern int DAT_143759aa0;
extern void* DAT_145a5f8b8;
extern bool DAT_145a5f8a4;
extern RefCountedGlobal* DAT_145a5f908;
extern BSTArray<void*, BSTArrayHeapAllocator> DAT_145a5f9d0;
extern float DAT_145a5f8cc;
extern float DAT_145a5f8c8;
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > DAT_145a5f970;
extern ModTreeNode* DAT_145a5f8a8;
extern BGSObjectInstanceExtra* DAT_145a5f8c0;

namespace BuildABot
{
void BuildMod(bool aGiveLooseModsToPlayer)
{
    DAT_1437599b0 = 1;
    DAT_145a5f8b8 = 0;
    DAT_145a5f8a4 = false;
    RefCountedGlobal* pOld = DAT_145a5f908;
    if (pOld)
    {
        DAT_145a5f908 = 0;
        if (_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
            delete pOld;
    }
    DAT_145a5f8cc = 0.0f;
    DAT_145a5f8c8 = 0.0f;
    if (DAT_145a5f9d0.data)
    {
        DAT_145a5f9d0.Deallocate();
        DAT_145a5f9d0.size = 0;
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hrobot = DAT_145a5f970;
    NiPointer<TESObjectREFR> sprobot;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hrobot, sprobot);
    if (sprobot)
    {
        Actor* pactor = sprobot->cFormType == 0x41 ? static_cast<Actor*>(sprobot.m_pObject) : 0;
        if (pactor)
        {
            const ActorValueInfo& rCarryWeight = *BSTSingletonImplicit<ActorValue>::QInstance().pCarryWeight;
            DAT_145a5f8cc = pactor->GetActorValue(rCarryWeight);
            DAT_145a5f8c8 = FUN_140d871f0(pactor);
        }
        BGSObjectInstanceExtra* pobjectInstanceExtra = reinterpret_cast<BGSObjectInstanceExtra*>(sprobot->spExtraList.pPtr->GetByType(0x35));

        int iState = DAT_143759a9c;
        if (iState != DAT_143759aa0 && DAT_145a5f8a8)
        {
            BSScrapArray<ModAndIndex> currentModsAndIndx(0x14);
            FUN_1409e8db0(DAT_145a5f8a8, &currentModsAndIndx);

            ModLambda kLambda = { &sprobot, &pobjectInstanceExtra };
            uint32_t uiSize = currentModsAndIndx.size;
            ModAndIndex* pIter = !uiSize ? 0 : static_cast<ModAndIndex*>(currentModsAndIndx.data);
            ForEachIt(BSScrapArray<ModAndIndex>::iterator(pIter), uiSize, static_cast<ModAndIndex*>(currentModsAndIndx.data), kLambda);
        }

        if (aGiveLooseModsToPlayer && DAT_145a5f8c0)
        {
            bool bFound = false;
            LooseInner kInner = { &pobjectInstanceExtra };
            LooseOuter kOuter = { &bFound, &kInner };
            LooseWrap kWrap = { &kOuter };
            FUN_1409f0b40(DAT_145a5f8c0, &kWrap);
        }
    }
    delete DAT_145a5f8c0;
    DAT_145a5f8c0 = 0;
}
}
