// src/f4staging/f4blk_140430000_0_o2_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <new>
#include <type_traits>

// @f4 0x140430800
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140430800 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class NiAVObject;

extern "C" void FUN_141b41d40(BSFixedString*, const char*);
extern "C" void FUN_141b41d70(BSFixedString*, const BSFixedString&);
extern "C" void FUN_141b41e60(BSFixedString*);

// src: reasoned name for the scoped interned filename
class InternedBehaviorFilename
{
public:
    explicit InternedBehaviorFilename(const char* filename) throw()
    {
        FUN_141b41d40(&value, filename);
    }

    explicit InternedBehaviorFilename(const BSFixedString& filename) throw()
    {
        FUN_141b41d70(&value, filename);
    }

    ~InternedBehaviorFilename()
    {
        FUN_141b41e60(&value);
    }

    BSFixedString value;
};

// src: PC_PDB_2019 string type in the path utility declarations
template <uint32_t uiMaxLen>
class BSStaticStringT
{
public:
    BSStaticStringT() throw()
        : pString(0)
        , sLen(0)
        , sMaxLen(0)
    {
    }

    ~BSStaticStringT() throw()
    {
        if (pString)
        {
            pString = 0;
        }
    }

    const char* c_str() const
    {
        return pString ? pString : "";
    }

    char cBuffer[uiMaxLen];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// src: PC_PDB_2019 array template and allocator base layout
template <class T, class AllocatorT = BSTArrayHeapAllocator>
class BSTArray : public AllocatorT, public BSTArrayBase
{
public:
    BSTArray() throw() {}

    void Destroy(uint32_t auiStart, uint32_t auiCount)
    {
        T* pItem = static_cast<T*>(this->data) + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
            pItem->~T();
    }

    ~BSTArray() throw()
    {
        if (this->data)
        {
            Destroy(0, this->size);
            this->Deallocate();
            this->size = 0;
        }
    }

    struct Iterator
    {
        T* pCur;
        Iterator(T* p) : pCur(p) {}
        bool operator!=(const Iterator& o) const { return pCur != o.pCur; }
        Iterator& operator++() { ++pCur; return *this; }
        T* operator->() const { return pCur; }
        T& operator*() const { return *pCur; }
    };

    Iterator begin()
    {
        return Iterator(this->size == 0 ? 0 : static_cast<T*>(this->data));
    }

    Iterator end()
    {
        return Iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size);
    }

    uint32_t AddUninitialized() throw()
    {
        return BSTArrayBase::AddUninitialized(
            BSTArrayAllocatorFunctor<AllocatorT>(this), this->QAllocSize(), sizeof(T));
    }

    template <class A0, class A1, class A2, class A3>
    uint32_t Add(const A0& ar0, const A1& ar1, const A2& ar2, A3 a3) throw()
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFFu)
        {
            T* pElem = static_cast<T*>(this->data) + uiIndex;
            if (pElem)
            {
                new (pElem) T(ar0, ar1, ar2, a3);
            }
        }
        return uiIndex;
    }
};

// src: PC_PDB_2019 array specialization
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() throw() {}
};

struct SubgraphIdentifier;
extern "C" SubgraphIdentifier* FUN_1414a5bd0(SubgraphIdentifier* apThis);

// src: PC_PDB_2019 type in CreateID
struct SubgraphIdentifier
{
    SubgraphIdentifier() throw()
    {
        FUN_1414a5bd0(this);
    }

    uint64_t uiIdentifier;
};

// src: PC_PDB_2019 element type and constructor
struct BGSBehaviorRootData
{
    BGSBehaviorRootData(
        const BSFixedString& arBehaviorFilename,
        const BSFixedString& arRootBehaviorFilename,
        const SubgraphIdentifier& arIdentifier,
        bool abSubgraph) throw()
        : kBehaviorFilename(arBehaviorFilename)
        , kRootBehaviorFilename(arRootBehaviorFilename)
        , kIdentifier(arIdentifier)
        , bSubgraph(abSubgraph)
    {
    }

    InternedBehaviorFilename kBehaviorFilename;
    InternedBehaviorFilename kRootBehaviorFilename;
    SubgraphIdentifier kIdentifier;
    bool bSubgraph;
};

namespace BSSubBehaviorUtils
{
    bool CreateID(const char* apProjectFilename, SubgraphIdentifier& arIdentifier) throw(); // Q14: Nonthrowing path lookup.
}

namespace FilePathUtilities
{
    bool SplitPath(
        const char* apFullPath,
        BSStaticStringT<260>& arPath,
        BSStaticStringT<260>& arFilename) throw(); // Q14: Nonthrowing path lookup.
}

namespace AnimationSystemUtils
{
    bool GetRootBehaviorFilenameFromProject(
        const char* apProjectPath,
        const char* apProjectFilename,
        BSStaticStringT<260>& arBehaviorFilename) throw(); // Q14: Nonthrowing path lookup.
}

// src: RTTI class and PC_PDB_2019 virtual declarations
// The intervening declarations preserve the virtual slots used here.
class TESObjectREFR : public TESForm
{
public:
    virtual void Predestroy();
    virtual void RefSlot75();
    virtual void RefSlot76();
    virtual void RefSlot77();
    virtual void RefSlot78();
    virtual void RefSlot79();
    virtual void RefSlot80();
    virtual void RefSlot81();
    virtual void RefSlot82();
    virtual void RefSlot83();
    virtual void RefSlot84();
    virtual void RefSlot85();
    virtual void RefSlot86();
    virtual void RefSlot87();
    virtual void RefSlot88();
    virtual void RefSlot89();
    virtual void RefSlot90();
    virtual void RefSlot91();
    virtual void RefSlot92();
    virtual void RefSlot93();
    virtual void RefSlot94();
    virtual void RefSlot95();
    virtual void RefSlot96();
    virtual void RefSlot97();
    virtual void RefSlot98();
    virtual void RefSlot99();
    virtual void RefSlot100();
    virtual void RefSlot101();
    virtual void RefSlot102();
    virtual void RefSlot103();
    virtual void RefSlot104();
    virtual void RefSlot105();
    virtual void RefSlot106();
    virtual void RefSlot107();
    virtual void RefSlot108();
    virtual void RefSlot109();
    virtual void RefSlot110();
    virtual void RefSlot111();
    virtual void RefSlot112();
    virtual void RefSlot113();
    virtual void RefSlot114();
    virtual void RefSlot115();
    virtual void RefSlot116();
    virtual void RefSlot117();
    virtual void RefSlot118();
    virtual void RefSlot119();
    virtual void RefSlot120();
    virtual void RefSlot121();
    virtual void RefSlot122();
    virtual void RefSlot123();
    virtual void RefSlot124();
    virtual void RefSlot125();
    virtual void RefSlot126();
    virtual void RefSlot127();
    virtual void RefSlot128();
    virtual void RefSlot129();
    virtual void RefSlot130();
    virtual void RefSlot131();
    virtual void RefSlot132();
    virtual void RefSlot133();
    virtual void RefSlot134();
    virtual void RefSlot135();
    virtual void RefSlot136();
    virtual void RefSlot137();
    virtual void RefSlot138();
    virtual void RefSlot139();
    virtual NiAVObject* Get3D() const throw(); // Q14: Nonthrowing graph lookup.
    virtual void RefSlot141();
    virtual void RefSlot142();
    virtual bool PopulateGraphProjectsToLoad(
        const NiAVObject* apRoot3D,
        BSScrapArray<BSStaticStringT<260> >& arProjects) const throw(); // Q14: Nonthrowing graph lookup.
    virtual void RefSlot144();
    virtual void RefSlot145();
    virtual void RefSlot146();
    virtual void RefSlot147();
    virtual void RefSlot148();
    virtual void RefSlot149();
    virtual void RefSlot150();
    virtual bool GetBehaviorRootData(bool, BSScrapArray<BGSBehaviorRootData>& arBehaviorRootA) const;
};

// src: PC_PDB_2019 0x140430800
bool TESObjectREFR::GetBehaviorRootData(bool, BSScrapArray<BGSBehaviorRootData>& arBehaviorRootA) const
{
    bool bResult = false;
    typedef BSScrapArray<BSStaticStringT<260> > ProjectArray;
    // Q14: Manage the project array lifetime explicitly.
    std::aligned_storage<sizeof(ProjectArray), __alignof(ProjectArray)>::type projectStorage;
    ProjectArray& projectFilenameA = *new (&projectStorage) ProjectArray;
    if (PopulateGraphProjectsToLoad(Get3D(), projectFilenameA))
    {
        bool bSubgraph = false;
        BSScrapArray<BSStaticStringT<260> >::Iterator pIter = projectFilenameA.begin();
        BSScrapArray<BSStaticStringT<260> >::Iterator pEnd = projectFilenameA.end();
        for (; pIter != pEnd; ++pIter)
        {
            SubgraphIdentifier identifier;
            BSStaticStringT<260> projectPath;
            BSStaticStringT<260> projectFilename;
            BSStaticStringT<260> behaviorFilename;
            if (BSSubBehaviorUtils::CreateID(pIter->c_str(), identifier) &&
                FilePathUtilities::SplitPath(pIter->c_str(), projectPath, projectFilename) &&
                AnimationSystemUtils::GetRootBehaviorFilenameFromProject(
                    projectPath.c_str(),
                    projectFilename.c_str(),
                    behaviorFilename))
            {
                InternedBehaviorFilename behaviorFilenameFixedString(behaviorFilename.c_str());
                arBehaviorRootA.Add(
                    behaviorFilenameFixedString.value,
                    behaviorFilenameFixedString.value,
                    identifier,
                    bSubgraph);
            }
            bSubgraph = true;
        }
        bResult = true;
    }
    projectFilenameA.~ProjectArray();
    return bResult;
}
}   // namespace f4m_140430800
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
