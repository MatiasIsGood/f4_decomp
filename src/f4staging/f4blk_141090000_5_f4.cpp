// src/f4staging/f4blk_141090000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1410954b0
namespace f4m_1410954b0 {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiValue, unsigned int auiSeed);
}

struct BSAutoReadLock
{
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }
    BSReadWriteLock* pLock;
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    unsigned int uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class Actor;

class CombatTargetLocationAngle
{
public:
    float fAngle;
    float fWidth;
    float fStart;
    float fEnd;
};

class CombatTargetReservation
{
public:
    bool CanReserveTarget(BSPointerHandle<Actor> ahActor, const CombatTargetLocationAngle& arAngle) const;
};

struct ReservationEntry
{
    unsigned int uiKey;
    CombatTargetReservation* pValue;
    ReservationEntry* pNext;
};

struct ReservationMap
{
    __forceinline const ReservationEntry* Find(unsigned int auiKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        const ReservationEntry* pResult = 0;
        if (pEntries) {
            const ReservationEntry* pcur = &pEntries[uiHash & (uiCapacity - 1)];
            if (pcur && pcur->pNext) {
                do {
                    if (pcur->uiKey == auiKey) {
                        pResult = pcur;
                        break;
                    }
                    pcur = pcur->pNext;
                } while (pcur && pcur != pSentinel);
            }
        }
        return pResult;
    }

    __forceinline bool GetAt(unsigned int auiKey, CombatTargetReservation*& arValue) const
    {
        const ReservationEntry* pentry = Find(auiKey);
        const bool bfound = pentry != 0;
        if (bfound)
            arValue = pentry->pValue;
        return bfound;
    }

    unsigned int uiPad00;
    unsigned int uiPad04;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const ReservationEntry* pSentinel;
    uint64_t uiAllocPad;
    ReservationEntry* pEntries;
};

class CombatTargetMap
{
public:
    bool CanReserveTarget(unsigned int auiTargetID, BSPointerHandle<Actor> ahActor, const CombatTargetLocationAngle& arAngle) const;

    void* pSingletonPad;
    ReservationMap kReservationMap;
    mutable BSReadWriteLock kLock;
};

// src: PC_PDB_2019 0x1410954b0
bool CombatTargetMap::CanReserveTarget(unsigned int auiTargetID, BSPointerHandle<Actor> ahActor, const CombatTargetLocationAngle& arAngle) const
{
    BSAutoReadLock kLocker(&kLock);
    bool bResult;
    CombatTargetReservation* pReservation;
    if (kReservationMap.GetAt(auiTargetID, pReservation))
        bResult = pReservation->CanReserveTarget(ahActor, arAngle);
    else
        bResult = true;
    return bResult;
}
}   // namespace f4m_1410954b0
