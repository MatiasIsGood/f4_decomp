// src/f4staging/f4blk_140770000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14077d120
namespace f4m_14077d120 {
// src: PC_PDB_2019 0x14077d120
// Shared/Pathfinding/Pathing/TeleportDoorSearch.cpp: the closure that checks one teleport door by ID.

class BSIntrusiveRefCounted
{
public:
    uint32_t IncRef() const { return (uint32_t)_InterlockedIncrement((long*)&uiRefCount); }
    uint32_t DecRef() const { return (uint32_t)_InterlockedDecrement((long*)&uiRefCount); }
    mutable uint32_t uiRefCount;
};

class PathingDoor : public BSIntrusiveRefCounted
{
public:
    PathingDoor(uint32_t aID);
    virtual ~PathingDoor();

    uint8_t pad0C[0x80 - 0x0C];
};

template <class T>
class BSPathfindingTemporary : public T
{
public:
    BSPathfindingTemporary(uint32_t aID) : T(aID) { this->IncRef(); }
    virtual ~BSPathfindingTemporary() { this->DecRef(); }
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { if (pPtr) pPtr->IncRef(); }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && p->DecRef() == 0)
            delete p;
    }
    T* pPtr;
};

class TeleportDoorChecker
{
public:
    virtual ~TeleportDoorChecker();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual bool CheckDoor(const BSTSmartPointer<PathingDoor>& aspDoor);
};

struct TeleportDoorSearch
{
    uint8_t pad000[0x1C0];
    TeleportDoorChecker* pChecker;
};

struct TeleportDoorSearchClosure
{
    TeleportDoorSearch* pSearch;
    bool FUN_14077d120(uint32_t aID) const;
};

bool TeleportDoorSearchClosure::FUN_14077d120(uint32_t aID) const
{
    bool bResult = false;
    if (pSearch->pChecker)
    {
        BSPathfindingTemporary<PathingDoor> pathingDoor(aID);
        BSTSmartPointer<PathingDoor> sppathingDoor(&pathingDoor);
        bResult = pSearch->pChecker->CheckDoor(sppathingDoor);
    }
    return bResult;
}
}   // namespace f4m_14077d120
