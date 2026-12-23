// src/f4staging/f4blk_140190000_c_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x14019c530
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14019c530 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// The engine's interned string handle, with the members this needs.  src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    const char* QString() const;
    unsigned int QLength() const;

    void* pData;
};

// The engine array template, with the members this needs.  src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(data)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }

    void DestructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItem = static_cast<T*>(data) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i)
            pItem[i].~T();
    }

    void Clear(bool abFreeMemory = true)
    {
        if (data) {
            DestructItems(0, size);
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }

    template <class A0, class A1>
    unsigned int Add(A0 a0, A1 a1)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), capacity, sizeof(T));
        if (uiIndex != 0xffffffff)
            new (&static_cast<T*>(data)[uiIndex]) T(a0, a1);
        return uiIndex;
    }

    template <class A0, class A1, class A2, class A3>
    unsigned int Add(A0 a0, A1 a1, A2 a2, A3 a3)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), capacity, sizeof(T));
        if (uiIndex != 0xffffffff)
            new (&static_cast<T*>(data)[uiIndex]) T(a0, a1, a2, a3);
        return uiIndex;
    }

    template <class T2, class A2>
    bool CopyTo(BSTArray<T2, A2>& arDest) const;
};

// A scrap-heap array.  src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(unsigned int auiInitialSize)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        this->InitialReserve(kFunctor, auiInitialSize, sizeof(T));
    }
};

// src: PC_PDB_2019 (BSTTuple)
template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(T1 aFirst, T2 aSecond) : first(aFirst), second(aSecond) {}

    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (SubgraphIdentifier)
struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;
};

// src: PC_PDB_2019 (BGSBehaviorRootData)
struct BGSBehaviorRootData
{
    BSFixedString IdleManagerRootToUse;   // 0x0
    BSFixedString BehaviorRootFilename;   // 0x8
    SubgraphIdentifier Identifier;        // 0x10
    bool bFirstPerson;                    // 0x18
};

class TESIdleForm;
class TESObjectREFR;
class IDLE_ANIM_ROOT;
class TESIdleManager;

// src: PC_PDB_2019 (CollectQualifyingIdlesHelperData)
struct CollectQualifyingIdlesHelperData
{
    CollectQualifyingIdlesHelperData(const TESIdleForm& arIdleForm, const BSFixedString& arGraph, const BSFixedString& arFilename, const SubgraphIdentifier& arIdentifier)
        : IdentifierC(arIdentifier), GraphForIdentifierC(arGraph), DynamicAnimationFilenameC(arFilename), rIdleFormC(arIdleForm)
    {
    }

    const SubgraphIdentifier IdentifierC;            // 0x0
    const BSFixedString GraphForIdentifierC;         // 0x8
    const BSFixedString DynamicAnimationFilenameC;   // 0x10
    const TESIdleForm& rIdleFormC;                   // 0x18
};

// src: PC_PDB_2019 (TESIdleForm)
class TESIdleForm
{
public:
    unsigned char pad_000[0x10];
    unsigned int iFormFlags;        // 0x10
    unsigned char pad_014[0x44];
    BSFixedString AnimFileName;     // 0x58
};

// src: PC_PDB_2019 (EVENT_COLLECT_FILTER)
struct EVENT_COLLECT_FILTER
{
    unsigned int AnimationFilter;    // 0x0
    bool bDefaultCheckConditions;    // 0x4
};

enum DEFAULT_OBJECT
{
    DEFAULT_OBJECT_NONE = 0
};

extern TESIdleManager* DAT_1458d0aa0;

// src: PC_PDB_2019 (TESIdleManager)
class TESIdleManager
{
public:
    IDLE_ANIM_ROOT* GetIdleAnimRoot(const char* apName) const;
    static bool CollectActionIdlesForRoot(unsigned int aeAction, const IDLE_ANIM_ROOT& arRoot, const TESObjectREFR* apActionRef, const TESObjectREFR* apActivatedRef, BSScrapArray<const TESIdleForm*>& arIdleA, const EVENT_COLLECT_FILTER* apFilter, bool abIgnoreConditions);
};

namespace BSSubBehaviorUtils {
bool IDValidForSubGraphData(const SubgraphIdentifier& arIdentifier);
}

namespace AnimationSystemUtils {
bool GetDynamicAnimationFilenameForSubgraphOnly(const BSFixedString& arFilename, const unsigned int& arRaceID, const SubgraphIdentifier& arIdentifier, BSFixedString& arOut);
}

// Makes room for a number of further entries.  src: PC_PDB_2019 AllocateSufficient
template <class T, class Allocator>
inline void AllocateSufficient(BSTArray<T, Allocator>& arArray, unsigned int auiNumToAdd)
{
    if (arArray.size + auiNumToAdd > arArray.capacity)
        arArray.SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(&arArray), arArray.capacity, arArray.size + auiNumToAdd, sizeof(T));
}

namespace {

// src: PC_PDB_2019 0x14019c530
bool CollectQualifyingIdlesForBehaviors(const BSScrapArray<BGSBehaviorRootData>& arRootA, const unsigned int& arRaceIDC, DEFAULT_OBJECT eAction, const TESObjectREFR* apActionRef, const TESObjectREFR* apActivatedRef, const EVENT_COLLECT_FILTER* apFilter, bool abIgnoreConditionsC, BSScrapArray<CollectQualifyingIdlesHelperData>& arIdleA)
{
    BSScrapArray<BSTTuple<IDLE_ANIM_ROOT*, unsigned int> > idleRootA(arRootA.size);
    for (unsigned int i = 0; i < arRootA.size; ++i)
        idleRootA.Add(DAT_1458d0aa0->GetIdleAnimRoot(arRootA[i].IdleManagerRootToUse.QString()), i);

    bool bResult = idleRootA.size != 0;
    if (idleRootA.size) {
        BSScrapArray<const TESIdleForm*> collectedRootIdleA(8);
        bResult = idleRootA[0].first && TESIdleManager::CollectActionIdlesForRoot(eAction, *idleRootA[0].first, apActionRef, apActivatedRef, collectedRootIdleA, apFilter, abIgnoreConditionsC);
        AllocateSufficient(arIdleA, 32);
        BSScrapArray<const TESIdleForm*> collectedIdleA(32);
        for (unsigned int j = 0; j < idleRootA.size; ++j) {
            collectedRootIdleA.CopyTo(collectedIdleA);
            if (j) {
                IDLE_ANIM_ROOT* pRoot = idleRootA[j].first;
                if (pRoot)
                    bResult = TESIdleManager::CollectActionIdlesForRoot(eAction, *pRoot, apActionRef, apActivatedRef, collectedIdleA, apFilter, abIgnoreConditionsC) || bResult;
            }
            for (unsigned int k = 0; k < collectedIdleA.size; ++k) {
                const TESIdleForm* pIdle = collectedIdleA[k];
                // Q14: the deleted flag (bit 5) is spelled as a shifted bit test; the game tests it with shr/test.
                if (pIdle && !static_cast<bool>((pIdle->iFormFlags >> 5) & 1)) {
                    BSFixedString matchedFilename(pIdle->AnimFileName);
                    if (!matchedFilename.QLength() || !BSSubBehaviorUtils::IDValidForSubGraphData(arRootA[idleRootA[j].second].Identifier) ||
                        AnimationSystemUtils::GetDynamicAnimationFilenameForSubgraphOnly(collectedIdleA[k]->AnimFileName, arRaceIDC, arRootA[idleRootA[j].second].Identifier, matchedFilename)) {
                        // Q14: Add is given reference argument types so the helper data is built in place from the
                        // originals, as the game does (no BSFixedString copies before the call).
                        arIdleA.Add<const TESIdleForm&, const BSFixedString&, const BSFixedString&, const SubgraphIdentifier&>(*collectedIdleA[k], arRootA[idleRootA[j].second].BehaviorRootFilename, matchedFilename, arRootA[idleRootA[j].second].Identifier);
                    }
                }
            }
            collectedIdleA.Clear(false);
        }
    }
    return bResult;
}

}  // namespace
}   // namespace f4m_14019c530
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
