// src/f4staging/f4blk_140770000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140776650
namespace f4m_140776650 {
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0) {
            delete apObject;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject) {
            RefManager::Release(pObject);
        }
    }
    template <class U>
    BSTSmartPointer& operator=(const BSTSmartPointer<U, RefManager>& arOther)
    {
        T* pOld = pPtr;
        T* pNew = arOther.pPtr;
        if (pNew) {
            RefManager::Acquire(pNew);
        }
        pPtr = pNew;
        if (pOld) {
            RefManager::Release(pOld);
        }
        return *this;
    }
    T* pPtr;
};

class BSPathingSpace
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual ~BSPathingSpace();
    volatile long uiRefCount;
};

class PathingSpace : public BSPathingSpace
{
};

class Pathing
{
public:
    void MakePathingSpace(unsigned int auiSpaceID, BSTSmartPointer<PathingSpace>& arspSpace);
};

extern "C" Pathing* DAT_1458cd038;

class BSPathingCell
{
public:
    virtual ~BSPathingCell();
    virtual void GetSpace(BSTSmartPointer<BSPathingSpace>& aspRetSpace) const = 0;
    volatile long uiRefCount;
};

struct PathingCellInfo
{
    unsigned int uiWorldSpaceID;   // +0x10
    unsigned int uiCellID;         // +0x14
};

class PathingCell : public BSPathingCell
{
public:
    virtual void GetSpace(BSTSmartPointer<BSPathingSpace>& aspRetSpace) const;

    PathingCellInfo Info;   // +0x10
};

// src: PC_PDB_2019 0x140776650
void PathingCell::GetSpace(BSTSmartPointer<BSPathingSpace>& aspRetSpace) const
{
    BSTSmartPointer<PathingSpace> sppace;
    if (Info.uiWorldSpaceID)
        DAT_1458cd038->MakePathingSpace(Info.uiWorldSpaceID, sppace);
    else
        DAT_1458cd038->MakePathingSpace(Info.uiCellID, sppace);
    aspRetSpace = sppace;
}
}   // namespace f4m_140776650
