// src/f4staging/f4blk_140790000_4_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"

// @f4 0x140794040
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140794040 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140794040 (function name; class, base, member, method and parameter names, layouts)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts of the stand-in types that follow)

class BSNavmeshInfo;
template <class T, class TAllocator> class BSTArray;

// src: PDB 1.10.155 (members, the copy assignment with its parameter, the size 0x30); a private stand-in because the
// kit's BSPathingLocation.h carries data members only, and the element copy calls this assignment out of line
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& arLoc);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// src: PDB 1.10.155 (members, the constructors, the destructor, the copy assignment with its parameter, the size 0x50)
class BSPathingGoal
{
public:
    BSPathingGoal(const BSPathingGoal& arGoal);
    BSPathingGoal();
    ~BSPathingGoal();

    const BSPathingGoal& operator=(const BSPathingGoal& arGoal)
    {
        Location = arGoal.Location;
        fZDelta = arGoal.fZDelta;
        fGoalRadius = arGoal.fGoalRadius;
        TargetPoint = arGoal.TargetPoint;
        fTargetAngleTolerance = arGoal.fTargetAngleTolerance;
        fNormalizedSpeedAtGoal = arGoal.fNormalizedSpeedAtGoal;
        return *this;
    }

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// src: PDB 1.10.155 (class template, member pCurrent, the constructor with its parameter,
// operator!= with its parameter, operator* and operator++)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TAllocatorElement>
    friend class BSTArray;

public:
    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template over the kit's BSTArrayHeapAllocator and BSTArrayBase: bases, begin, end,
// operator[] with its parameter, QAllocSize, SetSize with its parameter, SetAllocSize with its parameter, Add
// with its parameter, and the member template CopyTo with its parameter); SetSize and Add are declared only,
// the game calls them
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()));
    }

    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }

    unsigned int QAllocSize() const { return TAllocator::QAllocSize(); }

    bool SetSize(unsigned int aiNewSize);

    unsigned int Add(const T& aValue);

    bool SetAllocSize(unsigned int aiAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<TAllocator>(this), QAllocSize(), aiAllocSize, sizeof(T));
    }

    template <class TOther, class TAllocatorOther>
    bool CopyTo(BSTArray<TOther, TAllocatorOther>& arDestArray) const
    {
        bool bResult = false;
        if (arDestArray.size >= size)
        {
            unsigned int uiIndex = 0;
            for (BSTArrayConstIterator<T> srcIt = begin(), srcItEnd = end(); srcIt != srcItEnd; ++srcIt)
                arDestArray[uiIndex++] = *srcIt;
            arDestArray.SetSize(size);
            bResult = true;
        }
        else if (arDestArray.QAllocSize() >= size || arDestArray.SetAllocSize(size))
        {
            unsigned int uiIndex = 0;
            const unsigned int uiDestSize = arDestArray.size;
            for (BSTArrayConstIterator<T> srcIt = begin(), srcItEnd = end(); srcIt != srcItEnd; ++srcIt)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = *srcIt;
                else
                    arDestArray.Add(*srcIt);
            }
            bResult = true;
        }
        return bResult;
    }
};

template bool BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::CopyTo<BSPathingGoal, BSTArrayHeapAllocator>(
    BSTArray<BSPathingGoal, BSTArrayHeapAllocator>&) const;
}   // namespace f4m_140794040
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
