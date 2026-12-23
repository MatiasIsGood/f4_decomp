// src/f4staging/f4blk_1401e0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1401e1130
namespace f4m_1401e1130 {
// src: PC_PDB_2019 0x1401e1130

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class BSFixedString {
public:
    ~BSFixedString();

    const char* pData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

namespace MiscStatManager {
    // One tracked statistic: two interned strings followed by its value data.
    struct MiscStat {
        BSFixedString kName;
        BSFixedString kCategory;
        uint64_t uiUnknown10;
        uint64_t uiUnknown18;
    };

    void KillSDM();
}

extern bool DAT_1458de820;  // bMiscStatsInitialized
extern BSTArray<MiscStatManager::MiscStat, BSTArrayHeapAllocator> DAT_1458de838;  // MiscStatsA

// Destroys every statistic and frees the array (in memory context 0x57), then marks the stats uninitialized.
void MiscStatManager::KillSDM() {
    {
        ScopedMemoryContext kContext(0x57);
        if (DAT_1458de838.data) {
            const uint32_t uiCount = DAT_1458de838.size;
            if (uiCount) {
                MiscStat* pStat = static_cast<MiscStat*>(DAT_1458de838.data);
                for (uint64_t i = uiCount; i != 0; --i) {
                    pStat->~MiscStat();
                    ++pStat;
                }
            }
            DAT_1458de838.Deallocate();
            DAT_1458de838.size = 0;
        }
    }
    DAT_1458de820 = false;
}
}   // namespace f4m_1401e1130

// @f4 0x1401e1660
namespace f4m_1401e1660 {
// The allocation context of this thread.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's allocation context for its scope.
struct Unknown1401e1660ContextScope {
    explicit Unknown1401e1660ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown1401e1660ContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1401e1660Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A pooled string.  src: PC_PDB_2019 BSFixedString
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* apString);
    BSFixedString& operator=(const BSFixedString& other);

    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

    const char* pData;
};

// One statistic.  src: PC_PDB_2019 `anonymous-namespace'::MiscStat
struct MiscStat {
    BSFixedString strID;
    BSFixedString strDisplayName;
    int iValue;
    uint32_t eType;
    bool bShowIfZero;
};

// A BSTArray of statistics on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown1401e1660Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    MiscStat& operator[](uint32_t index) { return static_cast<MiscStat*>(data)[index]; }

    void Add(const MiscStat& item)
    {
        Unknown1401e1660Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(MiscStat));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<MiscStat*>(data) + index) MiscStat(item);
        }
    }
};

// The statistics.  src: PC_PDB_2019 (MiscStats.cpp)
extern Unknown1401e1660Array DAT_1458de838;

static const uint32_t kUnknown1401e1660StatContext = 0x57;

// Adds a statistic unless one with the same ID exists, whose value is then set when asked.  True when it existed.
// src: PC_PDB_2019 0x1401e1660
bool AddStatPriv(uint32_t aeType, const BSFixedString& astrID, const char* apDisplayName, int aiValue, bool abShowIfZero, bool abSetIfPresent)
{
    bool notFound = true;
    for (uint32_t i = 0; i < DAT_1458de838.size && notFound; ++i) {
        if (DAT_1458de838[i].strID == astrID) {
            notFound = false;
            if (abSetIfPresent) {
                DAT_1458de838[i].iValue = aiValue;
            }
        }
    }
    if (notFound) {
        Unknown1401e1660ContextScope scope(kUnknown1401e1660StatContext);
        MiscStat stat;
        stat.eType = aeType;
        stat.iValue = aiValue;
        stat.strDisplayName = apDisplayName;
        stat.strID = astrID;
        stat.bShowIfZero = abShowIfZero;
        DAT_1458de838.Add(stat);
    }
    return !notFound;
}
}   // namespace f4m_1401e1660
