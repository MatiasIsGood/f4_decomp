// src/f4staging/f4blk_141cf0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiObject.h"
#include <new>

// @f4 0x141cf9110
namespace f4m_141cf9110 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141cf9110Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::InsertUninitialized.  src: f4decomp_symbols.json
bool FUN_141b10e10(BSTArrayBase* base, Unknown141cf9110Functor& functor, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// A pooled string.  src: modding community (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& aString);
    ~BSFixedString();

    void* pString;
};

// A bone and the distance from which it is used.  src: PC_PDB_2019 (BSBoneLODTuple layout)
class BSBoneLODTuple {
public:
    BSBoneLODTuple(uint32_t auiDistance, const BSFixedString& aBoneName) : uiDistance(auiDistance), BoneName(aBoneName) {}
    BSBoneLODTuple(const BSBoneLODTuple& arTuple) : uiDistance(arTuple.uiDistance), BoneName(arTuple.BoneName) {}

    static int32_t Compare(const BSBoneLODTuple& arA, const BSBoneLODTuple& arB)
    {
        int32_t result = 0;
        if (arB.uiDistance > arA.uiDistance) {
            result = -1;
        } else if (arA.uiDistance > arB.uiDistance) {
            result = 1;
        }
        return result;
    }

    uint32_t uiDistance;
    BSFixedString BoneName;
};

// A BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator> kept sorted by distance.
class Unknown141cf9110Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t GetInsertIndex(const BSBoneLODTuple& arItem) const
    {
        uint32_t index = 0xffffffff;
        int32_t low = 0;
        if (size == 0) {
            index = 0;
        } else {
            int32_t high = size - 1;
            while (low <= high && index == 0xffffffff) {
                int32_t mid = low + ((high - low) >> 1);
                int32_t cmp = BSBoneLODTuple::Compare(static_cast<BSBoneLODTuple*>(data)[static_cast<uint32_t>(mid)], arItem);
                if (cmp < 0) {
                    low = mid + 1;
                } else if (cmp > 0) {
                    high = mid - 1;
                } else {
                    index = mid;
                }
            }
            if (index == 0xffffffff) {
                index = low;
            }
        }
        return index;
    }

    void Insert(uint32_t auiIndex, const BSBoneLODTuple& arItem)
    {
        Unknown141cf9110Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        bool inserted = FUN_141b10e10(this, functor, data, capacity, auiIndex, sizeof(BSBoneLODTuple));
        functor.vtable = DAT_142c496c8;
        if (inserted) {
            new (static_cast<BSBoneLODTuple*>(data) + auiIndex) BSBoneLODTuple(arItem);
        }
    }

    void InsertSorted(const BSBoneLODTuple& arItem)
    {
        uint32_t index = GetInsertIndex(arItem);
        if (index != 0xffffffff) {
            Insert(index, arItem);
        }
    }
};

// An extra data that lists the bones to use at each distance.  src: PC_PDB_2019 (BSBoneLODExtraData layout)
class BSBoneLODExtraData {
public:
    void AddBoneLODData(uint32_t auiDistance, const BSFixedString& aBoneName);

    void* vtable;
    uint32_t refCount;
    void* name;
    Unknown141cf9110Array BoneLODA;
};

// Adds a bone at its distance, keeping the list sorted.  src: PC_PDB_2019 0x141cf9110
void BSBoneLODExtraData::AddBoneLODData(uint32_t auiDistance, const BSFixedString& aBoneName)
{
    BSBoneLODTuple tuple(auiDistance, aBoneName);
    BoneLODA.InsertSorted(tuple);
}
}   // namespace f4m_141cf9110

// @f4 0x141cf9fe0
namespace f4m_141cf9fe0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects.  src: RTTI
// src: RTTI
class BSMasterParticleSystem : public NiObject {
public:
    // BSMasterParticleSystem::BSMasterParticleSystem  // src: modding community (Buffout 4 PDB)
    BSMasterParticleSystem* FUN_141cfa070();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* BSMasterParticleSystem::CreateObject()
{
    MemoryContextScope context(59);
    void* memory = GetMemoryManager().FUN_141b0efd0(0x180, 0x10, true);  // sizeof(BSMasterParticleSystem)
    if (memory) {
        return static_cast<BSMasterParticleSystem*>(memory)->FUN_141cfa070();
    }
    return 0;
}
}   // namespace f4m_141cf9fe0
