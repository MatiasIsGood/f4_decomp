// src/f4staging/f4blk_140190000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14019c380
namespace f4m_14019c380 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString constructors and destructor)
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// src: f4decomp_symbols.json (BehaviorNameRemappingSingleton::GetRemappedBehaviorName)
namespace BehaviorNameRemappingSingleton {
bool GetRemappedBehaviorName(BSFixedString& arName);
}

// The id of an animation subgraph.  src: PC_PDB_2019 SubgraphIdentifier
struct SubgraphIdentifier {
    uint64_t ulIdentifier;
};

// One behavior root to load.  src: PC_PDB_2019 BGSBehaviorRootData
class BGSBehaviorRootData {
public:
    BGSBehaviorRootData(const BSFixedString& arIdleManagerRoot, const BSFixedString& arBehaviorRoot, const SubgraphIdentifier& arIdentifier, bool abFirstPerson);

    BSFixedString IdleManagerRootToUse;
    BSFixedString BehaviorRootFilename;
    SubgraphIdentifier Identifier;
    bool bFirstPerson;
};

class ScrapHeap;

// The scrap-heap allocator of an object arena.  src: PC_PDB_2019 BSTObjectArenaScrapAllocBase
class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();

    ScrapHeap* pScrapHeap;
};

// src: PC_PDB_2019 BSTObjectArenaScrapAlloc
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
};

// Objects kept in pages of PageSize.  src: PC_PDB_2019 BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32>
template <class T, class Allocator, uint32_t PageSize>
class BSTObjectArena : public Allocator {
public:
    struct Page;

    BSTObjectArena() : pHead(nullptr), ppTail(&pHead), pCurr(nullptr), pAvail(nullptr), pCurrAddPos(nullptr), pCurrHeadPos(nullptr), Size(0) {}
    ~BSTObjectArena();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};

// The animation subgraph data of every race.  src: f4decomp_symbols.json (BGSAnimationSubGraphDataSingleton::RetrieveSubGraphData)
class BGSAnimationSubGraphDataSingleton {
public:
    bool RetrieveSubGraphData(uint32_t auiRaceID, const SubgraphIdentifier& arIdentifier, BSFixedString& arBehaviorRoot, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arAnimationPaths) const;
};

extern BGSAnimationSubGraphDataSingleton* DAT_1458ced70;

// A race.  src: PC_PDB_2019 TESForm (iFormID at 0x14)
class TESRace {
public:
    void* vtable;
    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
};

enum SEX {
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14019c380Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray<SubgraphIdentifier>.
struct Unknown14019c380SubGraphArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// A BSScrapArray<BGSBehaviorRootData>.
struct Unknown14019c380RootArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

bool FUN_14019c110(const TESRace& arRace, SEX aeSex, Unknown14019c380RootArray& arRootA);

// Adds the idle roots of the race's base graph and of each subgraph to arRootA; true when any was added.
// src: PC_PDB_2019 0x14019c380
bool CreateIdleRootArray(const TESRace& arRace, SEX aeSex, const Unknown14019c380SubGraphArray& arSubGraphA, Unknown14019c380RootArray& arRootA)
{
    bool result = FUN_14019c110(arRace, aeSex, arRootA);
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> animationPathA;
    for (uint32_t i = 0; i < arSubGraphA.base.size; ++i) {
        BSFixedString subBehaviorRoot;
        const SubgraphIdentifier* subGraphs = static_cast<const SubgraphIdentifier*>(arSubGraphA.allocator.data);
        if (DAT_1458ced70->RetrieveSubGraphData(arRace.iFormID, subGraphs[i], subBehaviorRoot, animationPathA)) {
            BSFixedString idleRootName(subBehaviorRoot);
            BehaviorNameRemappingSingleton::GetRemappedBehaviorName(idleRootName);
            const SubgraphIdentifier* subGraphIds = static_cast<const SubgraphIdentifier*>(arSubGraphA.allocator.data);
            Unknown14019c380Functor functor;
            functor.vtable = DAT_142c49db8;
            functor.allocator = &arRootA.allocator;
            uint32_t index = arRootA.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), arRootA.allocator.capacity, sizeof(BGSBehaviorRootData));
            functor.vtable = DAT_142c496c8;
            if (index != 0xffffffff) {
                new (static_cast<BGSBehaviorRootData*>(arRootA.allocator.data) + index) BGSBehaviorRootData(idleRootName, subBehaviorRoot, subGraphIds[i], false);
            }
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_14019c380

// @f4 0x14019cba0
namespace f4m_14019cba0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14019cba0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

namespace BSStringPool {
struct Entry;
}

// A pooled string.  src: PC_PDB_2019 (layout), f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

// Names a behavior subgraph.  src: PC_PDB_2019 (layout)
struct SubgraphIdentifier {
    uint64_t ulIdentifier;
};

// A behavior root to load.  src: PC_PDB_2019 (layout), f4decomp_symbols.json
class BGSBehaviorRootData {
public:
    BGSBehaviorRootData(const BSFixedString& arIdleManagerRoot, const BSFixedString& arBehaviorRoot, const SubgraphIdentifier& arIdentifier, bool abFirstPerson);

    BSFixedString IdleManagerRootToUse;
    BSFixedString BehaviorRootFilename;
    SubgraphIdentifier Identifier;
    bool bFirstPerson;
};

// A BSScrapArray of behavior roots.  src: PC_PDB_2019 (BSScrapArray<BGSBehaviorRootData>)
class Unknown14019cba0Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void AddRoot(const BSFixedString& arRoot, SubgraphIdentifier aIdentifier, bool abFirstPerson)
    {
        Unknown14019cba0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BGSBehaviorRootData));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            SubgraphIdentifier identifier = aIdentifier;
            new (static_cast<BGSBehaviorRootData*>(pBuffer) + index) BGSBehaviorRootData(arRoot, arRoot, identifier, abFirstPerson);
        }
    }
};

// CreateRootIdleArray (anonymous namespace): adds the project's behavior root, when there is one, and then the idle
// manager root.  src: PC_PDB_2019 0x14019cba0
void FUN_14019cba0(const char* apIdleManagerRootNameC, const char* apProjectBehaviorRootC, const SubgraphIdentifier& arIdentifierC, bool abFirstPersonC, Unknown14019cba0Array& arCreatedRootDataA)
{
    if (apProjectBehaviorRootC) {
        BSFixedString projectRoot(apProjectBehaviorRootC);
        arCreatedRootDataA.AddRoot(projectRoot, arIdentifierC, abFirstPersonC);
    }
    BSFixedString idleManagerRoot(apIdleManagerRootNameC);
    arCreatedRootDataA.AddRoot(idleManagerRoot, arIdentifierC, abFirstPersonC);
}
}   // namespace f4m_14019cba0
