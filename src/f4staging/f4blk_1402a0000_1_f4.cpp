// src/f4staging/f4blk_1402a0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x1402a1460
namespace f4m_1402a1460 {
// src: PC_PDB_2019 0x1402a1460 (the target)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names are ours; bytes with no member names are gaps named by their offset)

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apItem) : pCurrent(apItem) {}

    T* pCurrent;
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: begin and end; the const overloads are declared only)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const;
    BSTArrayConstIterator<T> end() const;

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
};

// src: PDB 1.10.155 (the class template, base, the size, 0x20)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(const BSScrapArray<T>& aCopy);
    BSScrapArray(unsigned int auiReserveSize, unsigned int auiInitialSize);
    BSScrapArray(unsigned int auiReserveSize);
    BSScrapArray();
};

namespace BSDismember
{
    struct ConnectedTRI;
    struct MeatCapData;
}

// src: PDB 1.10.155 (the destructor, the constructor, members at their offsets, the size, 0x347010, gaps named by their offset)
namespace BSDismember
{
    struct MeatCapData
    {
        // src: PDB 1.10.155 (the destructor, the constructor, members at their offsets, the size, 0x208)
        struct EdgeIntersect
        {
            EdgeIntersect();
            ~EdgeIntersect();

            unsigned __int64 uiTriID[64];
            unsigned short uiEdgeVert0;
            unsigned short uiEdgeVert1;
            unsigned short uiIntersectedVert;
            unsigned short uiNumIntersections;
        };

        MeatCapData();
        ~MeatCapData();

        unsigned char unknown000[0x3a000];
        BSDismember::MeatCapData::EdgeIntersect EdgeIntersectA[6144];
        unsigned char unknown346000[0x1010];
    };
}

// src: PDB 1.10.155 (the destructor, the constructor, parameter names, members at their offsets, the size, 0x30)
namespace BSDismember
{
    struct ConnectedTRI
    {
        ConnectedTRI(unsigned __int64 auiTriID);
        ~ConnectedTRI();

        unsigned __int64 uiMyTriID;
        BSScrapArray<unsigned int> EdgeIndex;
        bool bVisited;
    };
}

// src: PDB 1.10.155 (the constructor, methods operator=, members at their offsets, the size, 0x20)
namespace BSDismember
{
    class FindLoopFunctor
    {
    public:
        FindLoopFunctor(BSScrapArray<BSDismember::ConnectedTRI>& arConnectivityA, BSDismember::MeatCapData* apMeatCapData);
        BSDismember::FindLoopFunctor& operator=(const BSDismember::FindLoopFunctor&);

        bool FindLoop(unsigned __int64 aTriID);
        unsigned int QConnected() const;

        BSScrapArray<BSDismember::ConnectedTRI>& rConnectivityA;
        BSDismember::MeatCapData* pMeatCapData;
        unsigned __int64 LastTri;
        unsigned int Connected;
        bool bLoopFound;
    };
}

// src: PC_PDB_2019 0x1402a1460 (FindLoop and its parameter)
bool BSDismember::FindLoopFunctor::FindLoop(unsigned __int64 aTriID)
{
    if (!bLoopFound)
    {
        for (BSDismember::ConnectedTRI& rConnectivityTri : rConnectivityA)
        {
            if (rConnectivityTri.uiMyTriID == aTriID)
            {
                if (!rConnectivityTri.bVisited)
                {
                    for (unsigned int uiEdgeIndex : rConnectivityTri.EdgeIndex)
                    {
                        for (unsigned int uiIntersect = 0;
                             uiIntersect < pMeatCapData->EdgeIntersectA[uiEdgeIndex].uiNumIntersections;
                             ++uiIntersect)
                        {
                            unsigned __int64 uiNextTriID = pMeatCapData->EdgeIntersectA[uiEdgeIndex].uiTriID[uiIntersect];

                            if (uiNextTriID != LastTri && uiNextTriID != aTriID)
                            {
                                if (!rConnectivityTri.bVisited)
                                {
                                    rConnectivityTri.bVisited = true;
                                    ++Connected;
                                    LastTri = aTriID;
                                }

                                bLoopFound = FindLoop(uiNextTriID);
                            }

                            if (bLoopFound)
                                break;
                        }

                        if (bLoopFound)
                            break;
                    }
                }
                else
                {
                    bLoopFound = true;
                }

                break;
            }
        }
    }

    return bLoopFound;
}
}   // namespace f4m_1402a1460
