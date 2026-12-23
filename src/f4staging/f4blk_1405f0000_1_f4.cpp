// src/f4staging/f4blk_1405f0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1405f1b00
namespace f4m_1405f1b00 {

extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's allocation context for the lifetime of the scope.
struct Unknown1405f1b00ContextScope {
    explicit Unknown1405f1b00ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown1405f1b00ContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class BGSLocation;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1405f1b00Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

struct Unknown1405f1b00IdArray;

// BSTArrayHeapAllocator and BSTArrayBase constructors and destructors, and the copy constructor of a
// BSTArray<unsigned int>.  src: f4decomp_symbols.json
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);
void FUN_140362210(Unknown1405f1b00IdArray* array, const Unknown1405f1b00IdArray& other);

// A BSTArray<unsigned int> on the heap allocator.
struct Unknown1405f1b00IdArray {
    Unknown1405f1b00IdArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    Unknown1405f1b00IdArray(const Unknown1405f1b00IdArray& other) { FUN_140362210(this, other); }
    ~Unknown1405f1b00IdArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    void Add(const uint32_t& item)
    {
        Unknown1405f1b00Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<uint32_t*>(allocator.data) + index) uint32_t(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The references of one location.  src: PC_PDB_2019 BGSLocationReferenceIDArray
struct BGSLocationReferenceIDArray {
    BGSLocation* pLocation;
    Unknown1405f1b00IdArray ReferenceIDArray;
};

// A BSTArray<BGSLocationReferenceIDArray> on the heap allocator.
struct Unknown1405f1b00LocationArray {
    uint32_t Add(const BGSLocationReferenceIDArray& item)
    {
        Unknown1405f1b00Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BGSLocationReferenceIDArray));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BGSLocationReferenceIDArray*>(allocator.data) + index) BGSLocationReferenceIDArray(item);
        }
        return index;
    }

    BGSLocationReferenceIDArray* Data() const { return static_cast<BGSLocationReferenceIDArray*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class TESForm;
class TESQuest;

// A queued I/O task.  src: PC_PDB_2019 IOTask
class IOTask {
public:
    virtual ~IOTask();

    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    int32_t iRefCount;
    uint32_t eState;
    bool bPausable;
};

// A BSTArray on the heap allocator whose items this function does not touch.
struct Unknown1405f1b00Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A task that promotes references.  src: PC_PDB_2019 QueuedPromoteReferencesTask
class QueuedPromoteReferencesTask : public IOTask {
public:
    Unknown1405f1b00Array RefDataArray;
    Unknown1405f1b00Array PromotedRefsArray;
    TESForm* pOwner;
};

// A task that promotes the references of a quest's locations.  src: PC_PDB_2019 QueuedPromoteQuestTask
class QueuedPromoteQuestTask : public QueuedPromoteReferencesTask {
public:
    void AddReference(uint32_t aiFormID, BGSLocation* apLocation);

    TESQuest* pQuest;
    Unknown1405f1b00LocationArray LocationReferencesArray;
};

// Adds a reference to the list of its location, starting a list for a location not seen yet.
// src: PC_PDB_2019 0x1405f1b00
void QueuedPromoteQuestTask::AddReference(uint32_t aiFormID, BGSLocation* apLocation)
{
    Unknown1405f1b00ContextScope scope(100);
    BGSLocationReferenceIDArray* refIDArray = nullptr;
    for (uint32_t i = 0; i < LocationReferencesArray.base.size; ++i) {
        if (LocationReferencesArray.Data()[i].pLocation == apLocation) {
            refIDArray = &LocationReferencesArray.Data()[i];
            break;
        }
    }
    if (!refIDArray) {
        BGSLocationReferenceIDArray newArray;
        newArray.pLocation = apLocation;
        uint32_t index = LocationReferencesArray.Add(newArray);
        refIDArray = &LocationReferencesArray.Data()[index];
    }
    refIDArray->ReferenceIDArray.Add(aiFormID);
}
}   // namespace f4m_1405f1b00
