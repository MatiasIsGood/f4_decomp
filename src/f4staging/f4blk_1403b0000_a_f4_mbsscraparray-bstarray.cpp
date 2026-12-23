// src/f4staging/f4blk_1403b0000_a_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x1403ba0d0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1403ba0d0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;

    explicit BSTArray(uint32_t auiReserve)
    {
        InitialReserve(Functor(this), auiReserve, sizeof(T));
    }

    ~BSTArray()
    {
        if (this->data)
        {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }

    void DestructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* pItems = GetData() + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i)
            pItems[i].~T();
    }

    T* GetData() const { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) { return GetData()[auiIndex]; }

    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(Functor(this), this->capacity, sizeof(T));
        if (uiIndex != uint32_t(-1))
            new (GetData() + uiIndex) T(arItem);
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject)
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

public:
    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class TESObjectCELL;

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void vfunc_4a();
    virtual void vfunc_4b();
    virtual void vfunc_4c();
    virtual void vfunc_4d();
    virtual void vfunc_4e();
    virtual void vfunc_4f();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual bool IsSkyCellRef() const; // +0x2a8

    void IncRefCount() { BSHandleRefObject::IncRefCount(); }
    void DecRefCount() { BSHandleRefObject::DecRefCount(); }

    uint8_t aRefrBasesPad[0x88];    // +0x30..0xb8
    TESObjectCELL* pParentCell;     // +0xb8
    OBJ_REFR data;                  // +0xc0 (Location at +0xd0)
};

class TESWorldSpace : public TESForm
{
public:
    void AddToSky(TESObjectREFR* apRef);
};

class TESFullName : public BaseFormComponent
{
public:
    const char* cFullName;
};

namespace BGSWaterCollisionManager
{
    class AutoWater;
    class BGSWaterUpdateI;
}

class ExtraDataList;
class TESObjectLAND;
class NavMeshArray;

struct EXTERIOR_DATA
{
    int iCellX;
    int iCellY;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    void AssignPersistentRefsToCell(TESObjectCELL* apCell);
    void AddReference(TESObjectREFR* apReference, bool abNoLock);
    TESWorldSpace* GetWorldSpace() const;

private:
    void CellRefLockEnter();
    void CellRefLockLeave() { kSpinLock.Unlock(); }

public:
    BSSpinLock GrassCreateLock;                                         // +0x30
    BSSpinLock GrassTaskLock;                                           // +0x38
    unsigned short sCellFlags;                                          // +0x40
    unsigned short sCellGameFlags;                                      // +0x42
    unsigned char cCellState;                                           // +0x44
    bool bAutoWaterLoaded;                                              // +0x45
    bool bCellDetached;                                                 // +0x46
    BSTSmartPointer<ExtraDataList> spExtraList;                         // +0x48
    EXTERIOR_DATA* pCellDataExterior;                                   // +0x50
    TESObjectLAND* pCellLand;                                           // +0x58
    float fWaterHeight;                                                 // +0x60
    NavMeshArray* pNavMeshes;                                           // +0x68
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA; // +0x70
    BSTSmartPointer<BGSWaterCollisionManager::AutoWater> spAutoWater;   // +0x88
    uint64_t aWaterSet[6];                                              // +0x90
    BSSpinLock kSpinLock;                                               // +0xc0
};

// src: PC_PDB_2019 0x1403ba0d0
void TESObjectCELL::AssignPersistentRefsToCell(TESObjectCELL* apCell)
{
    if (iFormFlags & 0x400)
    {
        CellRefLockEnter();
        BSScrapArray<NiPointer<TESObjectREFR> > skyCellReferences(128);

        int iCellX;
        int iCellY;
        if (!(apCell->sCellFlags & 1) && apCell->pCellDataExterior)
        {
            iCellX = apCell->pCellDataExterior->iCellX;
            iCellY = apCell->pCellDataExterior->iCellY;
        }
        else
        {
            iCellX = 0;
            iCellY = 0;
        }

        for (int i = static_cast<int>(ReferencesA.size) - 1; i >= 0; --i)
        {
            TESObjectREFR* pRef = ReferencesA[i];
            if (pRef)
            {
                NiPointer<TESObjectREFR> spRef(pRef);
                if (!spRef->pParentCell)
                {
                    bool bSkyCell = ((apCell->iFormFlags >> 13) & 1) != 0;
                    if (bSkyCell)
                    {
                        if (spRef->IsSkyCellRef())
                            skyCellReferences.Add(spRef);
                    }
                    else if (!spRef->IsSkyCellRef())
                    {
                        float fX = spRef->data.Location.x;
                        float fFloorX = static_cast<float>(static_cast<int>(fX));
                        int iRefCellX = static_cast<int>(fX - fFloorX >= 0.0f ? fFloorX : fFloorX - 1.0f) >> 12;
                        if (iCellX == iRefCellX)
                        {
                            float fY = spRef->data.Location.y;
                            float fFloorY = static_cast<float>(static_cast<int>(fY));
                            int iRefCellY = static_cast<int>(fY - fFloorY >= 0.0f ? fFloorY : fFloorY - 1.0f) >> 12;
                            if (iCellY == iRefCellY)
                                apCell->AddReference(spRef, false);
                        }
                    }
                }
            }
        }

        for (uint32_t i = 0; i < skyCellReferences.size; ++i)
            apCell->GetWorldSpace()->AddToSky(skyCellReferences[i].m_pObject);

        CellRefLockLeave();
    }
}
}   // namespace f4m_1403ba0d0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
