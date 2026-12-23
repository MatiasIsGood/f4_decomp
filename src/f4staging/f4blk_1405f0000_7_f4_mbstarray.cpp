// src/f4staging/f4blk_1405f0000_7_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1405f71d0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1405f71d0 {
#define BSTARRAY_SPECIAL_MEMBERS


enum MEM_CONTEXT { MC_QUEST = 0x64 };
class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT memContext) { iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0); DAT_146a8c9c0 = memContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = iOldMemContext; }
    MEM_CONTEXT iOldMemContext;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray() {
        if (Allocator::data) {
            Allocator::Deallocate();
            BSTArrayBase::size = 0;
        }
    }
    uint32_t Add(const T& item) {
        uint32_t uiIndex = BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (&static_cast<T*>(Allocator::data)[uiIndex]) T(item);
        return uiIndex;
    }
    T& operator[](uint32_t i) { return static_cast<T*>(Allocator::data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(Allocator::data)[i]; }
    uint32_t QSize() const { return BSTArrayBase::size; }
};

struct UnloadedRefData {
    uint32_t uiRefID;
    uint32_t uiCellID;
    uint32_t uiFlags;
};

class BGSLocation {
public:
    bool LoadPersistentRefChunk(BSTArray<UnloadedRefData, BSTArrayHeapAllocator>& arArray);
};

struct BGSLocationReferenceIDArray {
    BGSLocation* pLocation;
    BSTArray<uint32_t, BSTArrayHeapAllocator> kRefIDs;
};

class TESQuest {
public:
    void LoadAllChildData();
    char cPad[0xf4];
    uint16_t usFlags;
    bool QB() const { return ((usFlags >> 14) & 1) != 0; }
};

class QueuedPromoteReferencesTask {
public:
    virtual ~QueuedPromoteReferencesTask();
    virtual void Run();
    char cPad[0x38];
    BSTArray<UnloadedRefData, BSTArrayHeapAllocator> PromoteRefArray;
    char cPad2[0x78 - 0x58];
};

class QueuedPromoteQuestTask : public QueuedPromoteReferencesTask {
public:
    virtual void Run();
    TESQuest* pQuest;
    BSTArray<BGSLocationReferenceIDArray, BSTArrayHeapAllocator> LocationReferencesArray;
};

// src: PC_PDB_2019 0x1405f71d0
void QueuedPromoteQuestTask::Run()
{
    AutoMemContext kScope(MC_QUEST);
    for (uint32_t i = 0; i < LocationReferencesArray.QSize(); ++i) {
        BGSLocation* pLocation = LocationReferencesArray[i].pLocation;
        BSTArray<UnloadedRefData, BSTArrayHeapAllocator> unloadedDataArray;
        pLocation->LoadPersistentRefChunk(unloadedDataArray);
        uint32_t uiUnloaded = unloadedDataArray.QSize();
        uint32_t uiIDs = LocationReferencesArray[i].kRefIDs.QSize();
        for (uint32_t j = 0; j < uiIDs; ++j) {
            uint32_t uiID = LocationReferencesArray[i].kRefIDs[j];
            bool bFound = false;
            for (uint32_t k = 0; k < uiUnloaded && !bFound; ++k) {
                if (unloadedDataArray[k].uiRefID == uiID) {
                    UnloadedRefData* pD = (UnloadedRefData*)unloadedDataArray.data;
                    PromoteRefArray.Add(pD[k]);
                    bFound = true;
                }
            }
        }
    }
    QueuedPromoteReferencesTask::Run();
    if (!pQuest->QB()) pQuest->LoadAllChildData();
}
}   // namespace f4m_1405f71d0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1405f7ec0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1405f7ec0 {
#define BSTARRAY_SPECIAL_MEMBERS

class TESObjectREFR;
template<unsigned int, unsigned int> class BSUntypedPointerHandle;
template<class, class> class BSPointerHandle;
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t allocSize : 31;
    uint32_t internal : 1;
    void* heap;
    void Deallocate();
};

template<class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    ~BSTSmallArray() {
        if (internal ? static_cast<void*>(&heap) : heap) {
            Deallocate();
            size = 0;
        }
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);
private:
    void ConstructDefaultItems(unsigned int start, unsigned int count);
    void DestructItems(unsigned int start, unsigned int count);
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Handle;
typedef BSTSmallArray<Handle, 1> Item;

// src: PC_PDB_2019 0x1405f7ec0
template<>
bool BSTArray<Item, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        Item* item = static_cast<Item*>(data);
        if (item) {
            uint32_t count = size;
            if (count != 0) {
                for (size_t remaining = count; remaining; --remaining, ++item)
                    item->~Item();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0)
            result = Allocate(aiNewSize, sizeof(Item));
        else
            result = Reallocate(aiNewSize, size, 0, 0, sizeof(Item));
        if (result)
            ConstructDefaultItems(size, aiNewSize - size);
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result)
        size = aiNewSize;
    return result;
}
}   // namespace f4m_1405f7ec0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
