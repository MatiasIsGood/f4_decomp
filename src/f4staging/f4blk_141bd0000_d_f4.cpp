// src/f4staging/f4blk_141bd0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSIntrusiveRefCounted.h"

// @f4 0x141bddb20
namespace f4m_141bddb20 {
class NiNode;
class NiPick;

// Type information of an engine object: its name and the type it derives from.  src: PDB 1.10.155
struct NiRTTI
{
    const char* m_pcName;         // 0x00
    const NiRTTI* m_pkBaseRTTI;   // 0x08
};

// A counted reference to a scene object; the object keeps its count at +0x8.  src: PDB 1.10.155
struct NiPointerAVObject
{
    class NiAVObject* m_pObject;   // 0x00
};

// The element array behind the scene graph and the pick results.  src: PDB 1.10.155
template <class T>
class NiTArray
{
public:
    virtual void dtr_NiTArray();   // slot 0 (+0x0)
    T* m_pBase;                    // 0x08
    unsigned short m_usMaxSize;    // 0x10
    unsigned short m_usSize;       // 0x12
    unsigned short m_usESize;      // 0x14
    unsigned short m_usGrowBy;     // 0x16
};

// Base of everything the scene graph holds: 0x120 bytes of name, transform, bounds and flags.  src: PDB 1.10.155
class NiAVObject
{
public:
    virtual void dtr_NiRefObject();          // slot 0 (+0x0)
    virtual void DeleteThis();               // slot 1 (+0x8)
    virtual const NiRTTI* GetRTTI() const;   // slot 2 (+0x10)
private:
    unsigned char m_aucUnreadData[0x118];    // 0x18..0x120
};

// A scene graph node; the traversal walks its children and nothing else.  src: PDB 1.10.155
class NiNode : public NiAVObject
{
public:
    NiTArray<NiPointerAVObject> m_kChildren;   // 0x120
    unsigned int m_uDirtyState;                // 0x138
    float m_fMeshLODFadeAmount;                // 0x13c
};

namespace NiCollisionTraversals
{
bool FindIntersectionsNode(const NiPoint3& kOrigin, const NiPoint3& kDir, NiPick& kPick, NiNode* pkNode);

// One intersection test of the chain installed for the whole game.  src: PDB 1.10.155
class IFindIntersections : public BSIntrusiveRefCounted
{
public:
    virtual void dtr_IFindIntersections(unsigned int uiFlags) = 0;                                        // +0x0
    virtual bool TestApplies(NiNode* pkNode) = 0;                                                         // +0x8
    virtual bool FindIntersections(const NiPoint3& kOrigin, const NiPoint3& kDir, NiPick& kPick,
        NiNode* pkNode) = 0;                                                                              // +0x10

    unsigned int DecRef()
    {
        return (unsigned int)_InterlockedExchangeAdd((long*)&uiRefCount, -1) - 1;
    }
};


// A counted pointer to an intersection test.  src: PDB 1.10.155
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& r)
    {
        if (r.pPtr)
            _InterlockedIncrement((long*)&r.pPtr->uiRefCount);
        pPtr = r.pPtr;
    }
    ~BSTSmartPointer()
    {
        if (pPtr && pPtr->DecRef() == 0)
            pPtr->dtr_IFindIntersections(1);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& r)
    {
        T* pOld = pPtr;
        if (r.pPtr)
            _InterlockedIncrement((long*)&r.pPtr->uiRefCount);
        pPtr = r.pPtr;
        if (pOld && pOld->DecRef() == 0)
            pOld->dtr_IFindIntersections(1);
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
    T* pPtr;   // 0x00
};


// Picks the first installed test that accepts the node it is handed.  src: PDB 1.10.155
struct FindApplicableTest
{
    FindApplicableTest(NiNode* apNode) : pNode(apNode) {}
    NiNode* pNode;                                      // 0x00
    BSTSmartPointer<IFindIntersections> pApplicableTest;   // 0x08
};
}

// What a pick collects and how it reports a hit.  src: PDB 1.10.155
class NiPick
{
public:
    enum PickType
    {
        FIND_ALL = 0,
        FIND_FIRST = 1,
    };
    enum SortType
    {
        SORT = 0,
        NO_SORT = 1,
    };
    enum IntersectType
    {
        BOUND_INTERSECT = 0,
        TRI_INTERSECT = 1,
        ALT_TRI_INTERSECT = 2,
    };
    enum CoordinateType
    {
        WORLD = 0,
        LOCAL = 1,
    };

    // The records collected so far.  src: PDB 1.10.155
    class Record;

    class Results
    {
    public:
        NiTArray<NiPointerAVObject> m_kRecords;   // 0x00
        unsigned int m_uiValidResults;            // 0x18
        unsigned char m_aucUnreadData[4];         // 0x1c
    };

    PickType m_ePickType;                 // 0x00
    SortType m_eSortType;                 // 0x04
    IntersectType m_eIntersectType;       // 0x08
    CoordinateType m_eCoordinateType;     // 0x0c
    bool m_bFrontOnly;                    // 0x10
    bool m_bObserveAppCullFlag;           // 0x11
    unsigned char m_aucUnreadData[6];     // 0x12
    NiPointerAVObject m_spRoot;           // 0x18
    Results m_pickResults;                // 0x20
    Record* m_pLastAddedRecord;           // 0x40
    bool m_bReturnTexture;                // 0x48
    bool m_bReturnNormal;                 // 0x49
    bool m_bReturnSmoothNormal;           // 0x4a
    bool m_bReturnColor;                  // 0x4b
};

// The installed-test array; the shared bases give it its layout.  src: PDB 1.10.155
struct IntersectionTestArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Holds the intersection tests installed for the whole game.  src: PDB 1.10.155
struct InstalledIntersectionTests
{
    IntersectionTestArray m_kTests;   // 0x00
};

extern const NiRTTI DAT_145c09000;               // NiSwitchNode::ms_RTTI
extern InstalledIntersectionTests DAT_145c0a708;  // the installed tests

// NiPick::Results::AddNew
extern void FUN_141bdf340(NiPick::Results* pkResults, NiNode* pkNode);
// NiCollisionTraversals::FindIntersections
extern bool FUN_141bdc900(const NiPoint3& kOrigin, const NiPoint3& kDir, NiPick& kPick, NiAVObject* pkObject);
// NiCollisionTraversals::FindIntersectionsSwitchNode
extern bool FUN_141bde960(const NiPoint3& kOrigin, const NiPoint3& kDir, NiPick& kPick, NiNode* pkNode);
// the array's ForEach, run with the finder functor
extern void FUN_141bdeae0(IntersectionTestArray* pkTests, NiCollisionTraversals::FindApplicableTest* pkFunctor);

// True when the object's type is the given type or derives from it.
static bool NiIsKindOf(const NiRTTI* pkObjectRTTI, const NiRTTI* pkRTTI)
{
    while (pkObjectRTTI != nullptr)
    {
        if (pkObjectRTTI == pkRTTI)
            return true;
        pkObjectRTTI = pkObjectRTTI->m_pkBaseRTTI;
    }
    return false;
}

inline bool GetApplicableTest(NiNode* pkNode, NiCollisionTraversals::BSTSmartPointer<NiCollisionTraversals::IFindIntersections>& rspTest)
{
    NiCollisionTraversals::FindApplicableTest kFunctor(pkNode);
    FUN_141bdeae0(&DAT_145c0a708.m_kTests, &kFunctor);
    if (kFunctor.pApplicableTest.pPtr != nullptr)
        rspTest = kFunctor.pApplicableTest;
    return kFunctor.pApplicableTest.pPtr != nullptr;
}

// src: PC_PDB_2019 0x141bddb20
bool NiCollisionTraversals::FindIntersectionsNode(const NiPoint3& kOrigin, const NiPoint3& kDir,
    NiPick& kPick, NiNode* pkNode)
{
    bool bIntersects = false;
    bool bDone = false;
    if (kPick.m_eIntersectType == NiPick::BOUND_INTERSECT && kPick.m_ePickType == NiPick::FIND_FIRST)
    {
        FUN_141bdf340(&kPick.m_pickResults, pkNode);
        return true;
    }

    unsigned int uiChild = 0;
    if (pkNode != nullptr && NiIsKindOf(pkNode->GetRTTI(), &DAT_145c09000))
    {
        bIntersects = FUN_141bde960(kOrigin, kDir, kPick, pkNode);
    }
    else
    {
        BSTSmartPointer<IFindIntersections> spTest;
        if (GetApplicableTest(pkNode, spTest))
        {
            bDone = true;
            bIntersects = spTest->FindIntersections(kOrigin, kDir, kPick, pkNode);
        }
    }
    if (bDone || bIntersects)
        return bIntersects;
    {
        bool bStop = false;
        do
        {
            if (uiChild >= pkNode->m_kChildren.m_usSize)
                break;
            if (kPick.m_ePickType == NiPick::FIND_FIRST && kPick.m_eSortType == NiPick::NO_SORT
                && kPick.m_pickResults.m_uiValidResults != 0)
            {
                bIntersects = true;
                bStop = bIntersects;
            }
            else
            {
                NiAVObject* pChild = pkNode->m_kChildren.m_pBase[uiChild].m_pObject;
                if (pChild != nullptr)
                    bIntersects = FUN_141bdc900(kOrigin, kDir, kPick, pChild) || bIntersects;
            }
            ++uiChild;
        }
        while (!bStop);
    }
    return bIntersects;
}
}   // namespace f4m_141bddb20
