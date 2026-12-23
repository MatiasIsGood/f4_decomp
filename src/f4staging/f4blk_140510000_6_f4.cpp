// src/f4staging/f4blk_140510000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140516490
namespace f4m_140516490 {
// src: PC_PDB_2019 0x140516490
// `anonymous namespace'::ModifyMapMarkerFunctor::operator()(TESForm*) (TESScriptFunctions.cpp)
// Built without /EHsc (the game function has no exception frame).

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class HandleManager;
class MapMarkerData;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }

    T* pItem;
};

// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator first, then the element count)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(!this->size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!this->size ? 0 : (T*)this->data + this->size); }

    void Free()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: RTTI (BSHandleRefObject; its NiRefObject base owns the virtual functions and the count)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    MapMarkerData* GetMapMarkerData();
};

class TESWorldSpace : public TESForm
{
public:
    void BuildMapMarkerList(BSScrapArray<BSPointerHandle<TESObjectREFR> >& arMarkers, bool abOnlyVisible);
};

class MapMarkerData
{
public:
    bool GetHidden() const;
    void SetVisible(bool abVisible);
    bool GetTravelLoc() const;
    void SetTravelLoc(bool abTravel);
};

namespace TravelMarkerStateChange
{
    void NotifyOfChange(const BSPointerHandle<TESObjectREFR>& arRef, const MapMarkerData* apData, unsigned int auiFlags,
        bool abVisible);
}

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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // noalias: the game keeps spref in a register after the call (no reload).
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

struct ModifyMapMarkerFunctor
{
    BSContainer::ForEachResult FUN_140516490(TESForm* apForm);

    BSScrapArray<ObjectRefHandle> kMarkers;
    int iOnlyIfNotHidden;
    int iVisible;
    int iCanTravel;
};

BSContainer::ForEachResult ModifyMapMarkerFunctor::FUN_140516490(TESForm* apForm)
{
    TESWorldSpace* pWorld = static_cast<TESWorldSpace*>(apForm);
    kMarkers.Free();
    pWorld->BuildMapMarkerList(kMarkers, false);
    BSScrapArray<ObjectRefHandle>::iterator itBegin = kMarkers.begin();
    BSScrapArray<ObjectRefHandle>::iterator& rIt = itBegin;
    for (BSScrapArray<ObjectRefHandle>::iterator itEnd = kMarkers.end(); rIt != itEnd; ++rIt)
    {
        ObjectRefHandle it = *rIt;
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(it, spref);
        if (spref)
        {
            MapMarkerData* pData = spref->GetMapMarkerData();
            if (pData && (!iOnlyIfNotHidden || !pData->GetHidden()))
            {
                if (!iVisible)
                {
                    pData->SetVisible(false);
                    pData->SetTravelLoc(false);
                }
                else
                {
                    pData->SetVisible(true);
                    if (!pData->GetTravelLoc())
                    {
                        pData->SetTravelLoc(iCanTravel != 0);
                    }
                }
                spref->AddChange(0x80000000);
                TravelMarkerStateChange::NotifyOfChange(it, pData, 0, iVisible != 0);
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140516490
