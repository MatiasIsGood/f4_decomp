// src/f4staging/f4blk_1402b0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x1402b2a70
#pragma push_macro("VSLOT")
namespace f4m_1402b2a70 {
class NiAVObject;

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTestScenegraph, bool abTestCollision);
};

extern BSFixedString DAT_1458d5010;

// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld
{
public:
    void FUN_141d6d890();   // markForWrite
    void FUN_141d6d8d0();   // markForRead
    void FUN_141d6d8b0();   // unmarkForWrite
    void FUN_141d6d8f0();   // unmarkForRead
};

class bhkWorld
{
public:
    uint8_t pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool DAT_146a8d539;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dc7b90 / 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->FUN_141d6d8d0();
        else
            pWorld->FUN_141d6d890();
    }

    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType)
    {
        if (!DAT_146a8d539)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Lock();
            }
            else
                pWorld = 0;
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class TESObjectCELL
{
public:
    bhkWorld* FUN_1403b49a0();   // TESObjectCELL::GetbhkWorld
};

#define VSLOT(n) virtual void VirtualSlot##n();

class TESObjectREFR
{
public:
    VSLOT(000) VSLOT(001) VSLOT(002) VSLOT(003) VSLOT(004) VSLOT(005) VSLOT(006) VSLOT(007) VSLOT(008) VSLOT(009)
    VSLOT(010) VSLOT(011) VSLOT(012) VSLOT(013) VSLOT(014) VSLOT(015) VSLOT(016) VSLOT(017) VSLOT(018) VSLOT(019)
    VSLOT(020) VSLOT(021) VSLOT(022) VSLOT(023) VSLOT(024) VSLOT(025) VSLOT(026) VSLOT(027) VSLOT(028) VSLOT(029)
    VSLOT(030) VSLOT(031) VSLOT(032) VSLOT(033) VSLOT(034) VSLOT(035) VSLOT(036) VSLOT(037) VSLOT(038) VSLOT(039)
    VSLOT(040) VSLOT(041) VSLOT(042) VSLOT(043) VSLOT(044) VSLOT(045) VSLOT(046) VSLOT(047) VSLOT(048) VSLOT(049)
    VSLOT(050) VSLOT(051) VSLOT(052) VSLOT(053) VSLOT(054) VSLOT(055) VSLOT(056) VSLOT(057) VSLOT(058) VSLOT(059)
    VSLOT(060) VSLOT(061) VSLOT(062) VSLOT(063) VSLOT(064) VSLOT(065) VSLOT(066) VSLOT(067) VSLOT(068) VSLOT(069)
    VSLOT(070) VSLOT(071) VSLOT(072) VSLOT(073) VSLOT(074) VSLOT(075) VSLOT(076) VSLOT(077) VSLOT(078) VSLOT(079)
    VSLOT(080) VSLOT(081) VSLOT(082) VSLOT(083) VSLOT(084) VSLOT(085) VSLOT(086) VSLOT(087) VSLOT(088) VSLOT(089)
    VSLOT(090) VSLOT(091) VSLOT(092) VSLOT(093) VSLOT(094) VSLOT(095) VSLOT(096) VSLOT(097) VSLOT(098) VSLOT(099)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)

    uint8_t pad008[0xb8 - 0x8];
    TESObjectCELL* pParentCell;   // B8
};

struct HavokBodySaveLoad
{
    uint8_t data[0x38];
};

struct BSTObjectArenaHeapAlloc
{
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char Buffer[sizeof(T) * N];
        Page* pNext;
    };

    class iterator
    {
    public:
        iterator(char* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}
        iterator() {}
        iterator& operator=(const iterator& arRHS) { pPos = arRHS.pPos; pPage = arRHS.pPage; return *this; }
        bool operator!=(const iterator& arRHS) const { return pPos != arRHS.pPos; }

        char* pPos;
        Page* pPage;
    };

    char* GetEndPos() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= (char*)&pCurr->pNext && pCurr->pNext)
            pPos = (char*)pCurr->pNext;
        return pPos;
    }

    iterator begin()
    {
        return (pCurrHeadPos == pCurrAddPos) ? end() : iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    iterator end() { return iterator(GetEndPos(), 0); }

    Page* pHead;          // 00
    Page** ppTail;        // 08
    Page* pCurr;          // 10
    Page* pAvail;         // 18
    char* pCurrAddPos;    // 20
    char* pCurrHeadPos;   // 28
    unsigned int Size;    // 30
};

typedef BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16> LimbPhysicsArena;

// stand-in for the lambda passed to BSVisit::TraverseScenegraphNPCollision (captures by reference)
struct ApplyLimbLoadDataFunctor
{
    ApplyLimbLoadDataFunctor(LimbPhysicsArena::iterator& arIter, bool& arApplied, LimbPhysicsArena& arArena)
        : rIter(arIter), rApplied(arApplied), rArena(arArena) {}

    LimbPhysicsArena::iterator& rIter;
    bool& rApplied;
    LimbPhysicsArena& rArena;
};

namespace BSVisit
{
    void FUN_1402bb400(NiAVObject* apObject, const ApplyLimbLoadDataFunctor& afFunctor);   // TraverseScenegraphNPCollision<lambda>
}

namespace
{
    // src: PC_PDB_2019 0x1402b2a70
    bool ApplyCachedHavokPhysicsLoadData(TESObjectREFR& arRefr, LimbPhysicsArena& arLimbPhysicsLoadData)
    {
        bool appliedData = false;
        if (arLimbPhysicsLoadData.Size)
        {
            NiAVObject* p3D = arRefr.Get3D();
            if (p3D)
            {
                NiAVObject* pObject = BSUtilities::GetObjectByName(p3D, DAT_1458d5010, true, true);
                if (pObject)
                {
                    bhkWorldLock lock(arRefr.pParentCell ? arRefr.pParentCell->FUN_1403b49a0() : 0, bhkWorldLock::kWrite);
                    LimbPhysicsArena::iterator limbPhysicsLoadDataIter = arLimbPhysicsLoadData.begin();
                    if (limbPhysicsLoadDataIter != arLimbPhysicsLoadData.end())
                        BSVisit::FUN_1402bb400(pObject, ApplyLimbLoadDataFunctor(limbPhysicsLoadDataIter, appliedData, arLimbPhysicsLoadData));
                }
            }
        }
        return appliedData;
    }
}
}   // namespace f4m_1402b2a70
#pragma pop_macro("VSLOT")
