// src/f4staging/f4blk_1403d0000_6_f2_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"

// @f4 0x1403d6950
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1403d6950 {
#define NIPOINT3OPS_SPECIAL_MEMBERS

class TESWorldSpace;
template <class T0, class T1> class BSTArray;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

template <class T> class NiPointer
{
public:
    NiPointer(const NiPointer& aspObject)
    {
        T* pObject = aspObject.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;   // 0x0
};

// Only the cell flags this function tests; bit 0 marks an interior cell.
class TESObjectCELL
{
public:
    unsigned char pad00[0x40];
    unsigned char cCellFlags;   // 0x40
};

class DoorTeleportData
{
public:
    TESWorldSpace* GetTeleportWorldSpace();
    TESObjectCELL* GetTeleportCell();
    const NiPoint3& GetTeleportPosition();
};

template <class T> class NiTListItem
{
public:
    NiTListItem* pNext;   // 0x0
    NiTListItem* pPrev;   // 0x8
    T item;                 // 0x10
};

template <class T> class NiTPointerList
{
public:
    const T& GetNext(void*& akPos) const
    {
        const T& element = ((NiTListItem<T>*)akPos)->item;
        akPos = ((NiTListItem<T>*)akPos)->pNext;
        return element;
    }
    void* FindPos(const T& element) const
    {
        void* kStart = pHead;
        while (kStart)
        {
            void* kPos = kStart;
            if (element == GetNext(kStart))
                return kPos;
        }
        return 0;
    }
    NiTListItem<T>* pHead;   // 0x0
};

extern TESForm* DAT_1459d6f48;

DoorTeleportData* FUN_14047fc20(TESObjectREFR* apRef);                     // TESObjectREFR::GetTeleport
float FUN_14040f560(TESObjectREFR* apRef, const NiPoint3& arPoint);         // TESObjectREFR::GetDistanceFromPoint
unsigned int FUN_1403cd480(BSTArray<TESObjectREFR*, BSScrapArrayAllocator>* apArray, NiPointer<TESObjectREFR> aspRef);   // BSTArray::Add

namespace
{
    struct BuildTeleportDoorsA
    {
        const NiPoint3* pPoint1;                                     // 0x0
        const NiPoint3* pPoint2;                                     // 0x8
        float fRadius1;                                              // 0x10
        float fRadius2;                                              // 0x14
        float* pBestDistance;                                        // 0x18
        TESWorldSpace* pBestWorldSpace;                              // 0x20
        NiPoint3* pBestPosition;                                     // 0x28
        bool (*pFilter)(TESObjectREFR* apRef, void* apData);         // 0x30
        void* pFilterData;                                           // 0x38
        bool bFound;                                                 // 0x40
        BSTArray<TESObjectREFR*, BSScrapArrayAllocator>* pDoors;     // 0x48
        NiTPointerList<TESObjectCELL*>* pCells;                      // 0x50

        BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR>& aspRef) const;
    };

    // src: PC_PDB_2019 0x1403d6950
    BSContainer::ForEachResult BuildTeleportDoorsA::operator()(NiPointer<TESObjectREFR>& aspRef) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        TESObjectREFR* pRef = aspRef.m_pObject;
        if (pRef)
        {
            bool bInRange = true;
            const NiPoint3& rPos = pRef->data.Location;
            if (fRadius1 != FLT_MAX)
            {
                float fDX = rPos.x - pPoint1->x;
                float fDY = rPos.y - pPoint1->y;
                float fDZ = rPos.z - pPoint1->z;
                if (fDX * fDX + fDY * fDY + fDZ * fDZ >= fRadius1 * fRadius1)
                    bInRange = false;
            }
            if (bInRange && fRadius2 != FLT_MAX && (fRadius1 != fRadius2 || *pPoint1 != *pPoint2))
            {
                float fDX = rPos.x - pPoint2->x;
                float fDY = rPos.y - pPoint2->y;
                float fDZ = rPos.z - pPoint2->z;
                if (fDY * fDY + fDX * fDX + fDZ * fDZ >= fRadius2 * fRadius2)
                    bInRange = false;
            }
            if (bInRange)
            {
                if (pFilter(pRef, pFilterData))
                {
                    eResult = BSContainer::Stop;
                    const_cast<BuildTeleportDoorsA*>(this)->bFound = true;
                }
                else
                {
                    TESForm* pBase = (TESForm*)aspRef.m_pObject->data.pObjectReference;
                    if (pBase->cFormType == 0x20 && pBase != DAT_1459d6f48)
                    {
                        DoorTeleportData* pTeleport = FUN_14047fc20(aspRef.m_pObject);
                        if (pTeleport)
                        {
                            TESWorldSpace* pWorldSpace = pTeleport->GetTeleportWorldSpace();
                            TESObjectCELL* pCell = pTeleport->GetTeleportCell();
                            if (pCell && !(pCell->cCellFlags & 1))
                                pCell = 0;
                            if (pWorldSpace)
                            {
                                float fScore = FLT_MAX;
                                if (fRadius1 != FLT_MAX)
                                {
                                    float fDiff = fRadius1 - FUN_14040f560(aspRef.m_pObject, *pPoint1);
                                    if (fDiff < FLT_MAX)
                                        fScore = fDiff;
                                }
                                if (fRadius2 != FLT_MAX && fRadius2 != fRadius1)
                                {
                                    float fDiff = fRadius2 - FUN_14040f560(aspRef.m_pObject, *pPoint2);
                                    if (fDiff < fScore)
                                        fScore = fDiff;
                                }
                                if (!pBestWorldSpace || fScore > *pBestDistance)
                                {
                                    *pBestDistance = fScore;
                                    *pBestPosition = pTeleport->GetTeleportPosition();
                                    const_cast<BuildTeleportDoorsA*>(this)->pBestWorldSpace = pWorldSpace;
                                }
                            }
                            else if (pCell)
                            {
                                if (!pCells->FindPos(pCell))
                                    FUN_1403cd480(pDoors, aspRef);
                            }
                        }
                    }
                }
            }
        }
        return eResult;
    }
}
}   // namespace f4m_1403d6950
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
