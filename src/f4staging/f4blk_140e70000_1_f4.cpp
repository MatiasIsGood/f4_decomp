// src/f4staging/f4blk_140e70000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x140e71920
namespace f4m_140e71920 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();

    const char* data;
};

namespace BehaviorNameRemappingSingleton {
    bool GetRemappedBehaviorName(BSFixedString& arRootBehaviorName) throw();
}

struct SubgraphIdentifier {
    unsigned __int64 identifier;
};

struct SubGraphIdleRootData {
    SubgraphIdentifier subGraphID;
    BSFixedString idleRootName;
    unsigned char count;
    unsigned char activeCount;
    bool forFirstPerson;
};

extern bool FUN_141b10f40(BSTArrayBase* self, void* arFunctor, unsigned int auiAllocSize,
                          unsigned int auiNewAllocSize, unsigned int auiElemSize) throw();

class ScrapHeap;

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

struct ScrapArrayFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T* Data() { return static_cast<T*>(data); }
    void Push(const T& aItem) {
        ScrapArrayFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        unsigned int index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff)
            new (&Data()[index]) T(aItem);
    }
    void ReserveExtra(unsigned int auiCount) {
        if (size + auiCount > capacity) {
            ScrapArrayFunctor functor;
            functor.vtable = DAT_142c49db8;
            functor.allocator = this;
            FUN_141b10f40(this, &functor, capacity, size + auiCount, sizeof(T));
        }
    }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](unsigned int i) { return static_cast<T*>(data)[i]; }
};

struct MiddleHighProcessData {
    char pad000[0x268];
    BSTArray<SubGraphIdleRootData> subGraphIdleManagerRoots;
};

class AIProcess {
public:
    bool GetSubGraphIdleManagerRoots(bool abForFirst, BSScrapArray<BSFixedString>& arBehaviorRootA) const;

    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e71920
bool AIProcess::GetSubGraphIdleManagerRoots(bool abForFirst, BSScrapArray<BSFixedString>& arBehaviorRootA) const
{
    bool result = false;
    if (pMiddleHigh) {
        arBehaviorRootA.ReserveExtra(pMiddleHigh->subGraphIdleManagerRoots.size);

        for (int i = pMiddleHigh->subGraphIdleManagerRoots.size - 1; i >= 0; --i) {
            if (pMiddleHigh->subGraphIdleManagerRoots[i].forFirstPerson == abForFirst
                && pMiddleHigh->subGraphIdleManagerRoots[i].count > 0) {
                BSFixedString idleRootName(pMiddleHigh->subGraphIdleManagerRoots[i].idleRootName);
                BehaviorNameRemappingSingleton::GetRemappedBehaviorName(idleRootName);
                arBehaviorRootA.Push(idleRootName);
                result = true;
            }
        }
    }
    return result;
}
}   // namespace f4m_140e71920

// @f4 0x140e71aa0
namespace f4m_140e71aa0 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();

    const char* data;
};

namespace BehaviorNameRemappingSingleton {
    bool GetRemappedBehaviorName(BSFixedString& arRootBehaviorName) throw();
}

struct SubgraphIdentifier {
    unsigned __int64 identifier;
};

struct SubGraphIdleRootData {
    SubgraphIdentifier subGraphID;
    BSFixedString idleRootName;
    unsigned char count;
    unsigned char activeCount;
    bool forFirstPerson;
};

struct BGSBehaviorRootData {
    BGSBehaviorRootData(const BSFixedString& idleManagerRoot, const BSFixedString& behaviorRoot,
                        const SubgraphIdentifier& id, bool firstPerson) throw();

    BSFixedString idleManagerRootToUse;
    BSFixedString behaviorRootFilename;
    SubgraphIdentifier identifier;
    bool firstPerson;
};

extern bool FUN_141b10f40(BSTArrayBase* self, void* arFunctor, unsigned int auiAllocSize,
                          unsigned int auiNewAllocSize, unsigned int auiElemSize) throw();

class ScrapHeap;


// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

struct ScrapArrayFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T* Data() { return static_cast<T*>(data); }
    void Emplace(const BSFixedString& aP0, const BSFixedString& aP1, const SubgraphIdentifier& aP2, bool aP3) {
        ScrapArrayFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        unsigned int index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff)
            new (&Data()[index]) T(aP0, aP1, aP2, aP3);
    }
    void ReserveExtra(unsigned int auiCount) {
        if (size + auiCount > capacity) {
            ScrapArrayFunctor functor;
            functor.vtable = DAT_142c49db8;
            functor.allocator = this;
            FUN_141b10f40(this, &functor, capacity, size + auiCount, sizeof(T));
        }
    }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](unsigned int i) { return static_cast<T*>(data)[i]; }
};

struct MiddleHighProcessData {
    char pad000[0x268];
    BSTArray<SubGraphIdleRootData> subGraphIdleManagerRoots;
};

class AIProcess {
public:
    bool GetSubGraphRootData(bool abOnlyCollectActiveRoots, BSScrapArray<BGSBehaviorRootData>& arBehaviorRootA,
                             bool abAllowReleasedRoots) const;

    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e71aa0
bool AIProcess::GetSubGraphRootData(bool abOnlyCollectActiveRoots, BSScrapArray<BGSBehaviorRootData>& arBehaviorRootA,
                                    bool abAllowReleasedRoots) const
{
    if (pMiddleHigh) {
        arBehaviorRootA.ReserveExtra(pMiddleHigh->subGraphIdleManagerRoots.size);

        for (unsigned int i = 0; i < pMiddleHigh->subGraphIdleManagerRoots.size; ++i) {
            if (abOnlyCollectActiveRoots && pMiddleHigh->subGraphIdleManagerRoots[i].activeCount <= 0)
                continue;
            if (!abAllowReleasedRoots && pMiddleHigh->subGraphIdleManagerRoots[i].count <= 0)
                continue;

            BSFixedString idleRootName(pMiddleHigh->subGraphIdleManagerRoots[i].idleRootName);
            BehaviorNameRemappingSingleton::GetRemappedBehaviorName(idleRootName);

            SubGraphIdleRootData& root = pMiddleHigh->subGraphIdleManagerRoots[i];
            arBehaviorRootA.Emplace(idleRootName, root.idleRootName, root.subGraphID, root.forFirstPerson);
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140e71aa0

// @f4 0x140e71c50
namespace f4m_140e71c50 {
class BSFixedString {
public:
    uint64_t value;

    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
};

struct SubgraphIdentifier {
    uint64_t value;
};

namespace BehaviorNameRemappingSingleton {
bool GetRemappedBehaviorName(BSFixedString& name);
}

struct BSTObjectArenaScrapAlloc {
};

struct BGSBehaviorRootData {
    BGSBehaviorRootData(const BSFixedString& rootName, const BSFixedString& behaviorName,
                        const SubgraphIdentifier& identifier, bool isIdle);
};

class AIProcess;

template <class T, class Allocator, uint32_t PageSize>
class BSTObjectArena {
private:
    void* Reserve();
    friend class AIProcess;
};

// One animation-graph root recorded by the middle-high process.
struct BehaviorRootRecord {
    SubgraphIdentifier identifier;  // +0x00
    BSFixedString behaviorName;     // +0x08
    uint8_t released;               // +0x10
    uint8_t active;                 // +0x11
    bool idle;                      // +0x12
};

struct MiddleHighProcessData {
    unsigned char reserved[0x268];
    BehaviorRootRecord* rootData;  // +0x268
    uint64_t reserved270;          // +0x270
    uint32_t rootDataCount;        // +0x278
};

class AIProcess {
public:
    bool GetActiveButReleasedRootData(
        BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>& arBehaviorRootA) const;

    void* pMiddleLow;                   // +0x00
    MiddleHighProcessData* pMiddleHigh;  // +0x08
};

// src: PC_PDB_2019 0x140e71c50
bool AIProcess::GetActiveButReleasedRootData(
    BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>& arBehaviorRootA) const
{
    bool found = false;
    if (pMiddleHigh)
    {
        for (uint32_t i = 0; i < pMiddleHigh->rootDataCount; ++i)
        {
            BehaviorRootRecord& record = pMiddleHigh->rootData[i];
            if (record.active > 0 && record.released == 0)
            {
                BSFixedString idleRootName(pMiddleHigh->rootData[i].behaviorName);
                BehaviorNameRemappingSingleton::GetRemappedBehaviorName(idleRootName);

                BehaviorRootRecord& remappedRecord = pMiddleHigh->rootData[i];
                const bool isIdle = pMiddleHigh->rootData[i].idle;
                void* storage = arBehaviorRootA.Reserve();
                if (storage)
                {
                    new (storage) BGSBehaviorRootData(idleRootName, remappedRecord.behaviorName,
                                                      remappedRecord.identifier, isIdle);
                }
                found = true;
            }
        }
    }
    return found;
}
}   // namespace f4m_140e71c50
