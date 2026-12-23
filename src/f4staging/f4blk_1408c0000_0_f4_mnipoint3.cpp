// src/f4staging/f4blk_1408c0000_0_f4_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1408c0660
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1408c0660 {
#define NIPOINT3_SPECIAL_MEMBERS

// Copies a point component by component.
inline void CopyPoint(NiPoint3& arTo, const NiPoint3& arFrom)
{
    arTo = NiPoint3(arFrom.x, arFrom.y, arFrom.z);
}

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    long iLock;
};

// Holds a read lock for its scope.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// src: PC_PDB_2019 (Actor)
class Actor
{
public:
    BSPointerHandle<Actor> GetActorHandle();
};

// src: PC_PDB_2019 (CombatPositionMap: the reserved positions by actor and slot at 0x08, their lock at 0x38)
class CombatPositionMap
{
public:
    enum POSITION
    {
    };

    bool GetReservedPosition(Actor* apActor, NiPoint3& arLocation, POSITION aePosition) const;

private:
    // An actor's reservation of one position slot (the table's key).
    struct ReservationKey
    {
        ReservationKey(const BSPointerHandle<Actor>& ahActor, POSITION aePosition) : uiActorHandle(ahActor.kHandle.uiBits), ePosition(aePosition) {}

        bool operator==(const ReservationKey& arOther) const { return uiActorHandle == arOther.uiActorHandle && ePosition == arOther.ePosition; }

        unsigned int uiActorHandle;   // 0x00
        POSITION ePosition;           // 0x04
    };

    // src: PC_PDB_2019 (BSTHashMap<ReservationKey, NiPoint3>: its capacity at 0x0c, the end marker at 0x18, the entries at 0x28)
    class ReservationMap
    {
    public:
        struct Entry
        {
            ReservationKey kKey;   // 0x00
            NiPoint3 kValue;       // 0x08
            Entry* pNext;          // 0x18
        };

        // Copies the key's value out; false when the key has none.
        bool GetAt(const ReservationKey& arKey, NiPoint3& arValue) const
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
            const Entry* pEntry = Find(arKey, uiHash);
            const bool bFound = pEntry != 0;
            if (bFound)
                CopyPoint(arValue, pEntry->kValue);
            return bFound;
        }

    private:
        const Entry* Find(const ReservationKey& arKey, unsigned int auiHash) const
        {
            const Entry* pFound = 0;
            if (pEntries)
            {
                const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
                if (pEntry && pEntry->pNext)
                {
                    do
                    {
                        if (pEntry->kKey == arKey)
                        {
                            pFound = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    } while (pEntry && pEntry != pEndMarker);
                }
            }
            return pFound;
        }

        char cData00[0x0c];
        unsigned int uiCapacity;   // 0x0c
        char cData10[0x18 - 0x10];
        Entry* pEndMarker;         // 0x18
        char cData20[0x28 - 0x20];
        Entry* pEntries;           // 0x28
    };

    char cData00[0x08];
    ReservationMap kReservedPositions;   // 0x08
    mutable BSReadWriteLock kLock;       // 0x38
};

// The position the actor reserved in the slot; false when it has none.
// src: PC_PDB_2019 0x1408c0660
bool CombatPositionMap::GetReservedPosition(Actor* apActor, NiPoint3& arLocation, POSITION aePosition) const
{
    bool bFound = false;
    BSAutoReadLock kAutoLock(&kLock);
    if (kReservedPositions.GetAt(ReservationKey(apActor->GetActorHandle(), aePosition), arLocation))
        bFound = true;
    return bFound;
}
}   // namespace f4m_1408c0660
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
