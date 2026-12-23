// src/f4staging/f4blk_1406b0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x1406bd610
namespace f4m_1406bd610 {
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

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// The handle value that points at nothing.  src: reasoned (.data)
extern uint32_t DAT_1438cce04;

// A handle to a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ObjectRefHandle {
    ObjectRefHandle() : handle(DAT_1438cce04) {}

    uint32_t handle;
};

// Two values cleared by a helper.  src: reasoned
struct Record_1405a0e50 {
    uint32_t first;
    uint32_t second;
};

// Clears a record.  src: reasoned
Record_1405a0e50* ClearRecordFields_1405a0e50(Record_1405a0e50* record);

// The interface the creator returns.  src: modding community (Buffout 4 PDB, name)
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

// What the dialogue procedure keeps while it runs.  src: RTTI (vtable name); layout src: reasoned
class BGSProcedureDialogueExecState : public IProcedureTreeExecState {
public:
    BGSProcedureDialogueExecState() : state(0)
    {
        ClearRecordFields_1405a0e50(&topic);
        done = false;
    }
    ~BGSProcedureDialogueExecState();

    uint32_t state;
    ObjectRefHandle speaker;
    ObjectRefHandle target;
    Record_1405a0e50 topic;
    bool done;
};

// Allocates and constructs a new BGSProcedureDialogueExecState.  src: modding community (Buffout 4 PDB)
template <>
IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureDialogueExecState, IProcedureTreeExecState>::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x20, 0, false);  // sizeof(BGSProcedureDialogueExecState)
    return memory ? new (memory) BGSProcedureDialogueExecState : 0;
}
}   // namespace f4m_1406bd610

// @f4 0x1406bdfe0
namespace f4m_1406bdfe0 {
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

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// The interface the creator returns.  src: modding community (Buffout 4 PDB, name)
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

// Runs the procedures of a group at the same time.  src: RTTI (vtable name); layout src: reasoned
class BGSProcedureTreeSimultaneousExecState : public IProcedureTreeExecState {
public:
    BGSProcedureTreeSimultaneousExecState()
    {
    }
    ~BGSProcedureTreeSimultaneousExecState();

    BSTArray states;
};

// Allocates and constructs a new BGSProcedureTreeSimultaneousExecState.  src: modding community (Buffout 4 PDB)
template <>
IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureTreeSimultaneousExecState, IProcedureTreeExecState>::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x20, 0, false);  // sizeof(BGSProcedureTreeSimultaneousExecState)
    return memory ? new (memory) BGSProcedureTreeSimultaneousExecState : 0;
}
}   // namespace f4m_1406bdfe0
