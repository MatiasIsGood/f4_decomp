// src/f4staging/f4blk_140700000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "BSFixedString.h"
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1407072d0
namespace f4m_1407072d0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_1406c0870_Struct
{
    uint64_t unk00[6];
    void* unk30;
};

extern "C" void FUN_1407072d0(FUN_1406c0870_Struct* self, void* newPtr)
{
    void* oldPtr = self->unk30;
    if (oldPtr != nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, oldPtr, false);
    }
    self->unk30 = newPtr;
}
}   // namespace f4m_1407072d0

// @f4 0x140707350
namespace f4m_140707350 {
void FUN_141b0f450(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                                   // the memory manager singleton
extern uint32_t DAT_1438cce00;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

// src: PC_PDB_2019
enum CHUNK_ID
{
    CHUNK_PFO2 = 0x324F4650,
    CHUNK_PFOR = 0x524F4650,
};

// src: PC_PDB_2019
class TESFile
{
public:
    CHUNK_ID GetTESChunk();
};

// src: PC_PDB_2019
class BGSPackageFlagOverrides
{
public:
    BGSPackageFlagOverrides()
        : uiSetFlags(0), uiClearFlags(0), sSetInterruptFlags(0), sClearInterruptFlags(0), cPreferredSpeed(0)
    {
    }

    void Load(TESFile* apFile);
    void Load_DEPRECATED(TESFile* apFile);

    uint32_t uiSetFlags;                // 00
    uint32_t uiClearFlags;              // 04
    uint16_t sSetInterruptFlags;        // 08
    uint16_t sClearInterruptFlags;      // 0a
    uint8_t cPreferredSpeed;            // 0c
};

// src: PC_PDB_2019
class BGSProcedureTreeBranch
{
public:
    virtual ~BGSProcedureTreeBranch();
    virtual void Load(TESFile* apFile);

    uint8_t pad08[0x30 - 0x08];
};

// src: PC_PDB_2019
class BGSProcedureTreeSimultaneous : public BGSProcedureTreeBranch
{
public:
    virtual void Load(TESFile* apFile);

    BGSPackageFlagOverrides* pFlagOverrides;    // 30
    bool bRequireAllChildrenToComplete;         // 38
};

// src: PC_PDB_2019 0x140707350
void BGSProcedureTreeSimultaneous::Load(TESFile* apFile)
{
    FormTypeScope scope(0x70);
    BGSProcedureTreeBranch::Load(apFile);
    const CHUNK_ID chunk = apFile->GetTESChunk();
    if (chunk == CHUNK_PFO2) {
        void* pMemory = GetMemoryManager().Allocate(sizeof(BGSPackageFlagOverrides), 0, false);
        pFlagOverrides = pMemory ? new (pMemory) BGSPackageFlagOverrides : 0;
        pFlagOverrides->Load(apFile);
    } else if (chunk == CHUNK_PFOR) {
        void* pMemory = GetMemoryManager().Allocate(sizeof(BGSPackageFlagOverrides), 0, false);
        pFlagOverrides = pMemory ? new (pMemory) BGSPackageFlagOverrides : 0;
        pFlagOverrides->Load_DEPRECATED(apFile);
    }
    scope.Restore();
}
}   // namespace f4m_140707350

// @f4 0x140707490
namespace f4m_140707490 {
// BGSProcedureTreeSimultaneous::ValidateExecState  // src: PDB 1.10.155

struct IProcedureTreeExecState;  // src: PDB 1.10.155

struct ProcedureChildInfo  // src: PDB 1.10.155 (BGSProcedureTreeSimultaneousExecState::ChildInfo)
{
    unsigned int iIndex;                  // +0
    IProcedureTreeExecState* pExecState;  // +8
};

struct IProcedureTreeExecState  // src: PDB 1.10.155
{
    virtual void vtbl0() = 0;
    virtual void vtbl1() = 0;
    virtual void vtbl2() = 0;
    virtual void vtbl3() = 0;
    virtual void vtbl4() = 0;
    virtual const BSFixedString* QType() const = 0;  // slot 5, +0x28
    virtual void vtbl6() = 0;

    ProcedureChildInfo* children;  // +8
    char pad0[8];                  // +0x10
    unsigned int childCount;       // +0x18
};

struct IProcedureTreeItem  // src: PDB 1.10.155
{
    virtual void vtbl0() = 0;
    virtual void vtbl1() = 0;
    virtual void vtbl2() = 0;
    virtual void vtbl3() = 0;
    virtual void vtbl4() = 0;
    virtual void vtbl5() = 0;
    virtual void vtbl6() = 0;
    virtual void vtbl7() = 0;
    virtual void vtbl8() = 0;
    virtual void vtbl9() = 0;
    virtual void vtbl10() = 0;
    virtual void vtbl11() = 0;
    virtual void vtbl12() = 0;
    virtual void vtbl13() = 0;
    virtual void vtbl14() = 0;
    virtual void vtbl15() = 0;
    virtual void vtbl16() = 0;
    virtual bool ValidateExecState(const IProcedureTreeExecState* state) = 0;  // slot 17, +0x88
};

struct BGSProcedureTreeSimultaneous  // src: PDB 1.10.155
{
    virtual void vtbl0() = 0;
    virtual void vtbl1() = 0;
    virtual void vtbl2() = 0;
    virtual void vtbl3() = 0;
    virtual void vtbl4() = 0;
    virtual void vtbl5() = 0;
    virtual const BSFixedString* QType() = 0;  // slot 6, +0x30

    char pad0[8];                  // +8
    IProcedureTreeItem** children; // +0x10
    char pad1[8];                  // +0x18
    unsigned int childCount;       // +0x20

    bool ValidateExecState(const IProcedureTreeExecState* arState);  // src: PDB 1.10.155
};

bool BGSProcedureTreeSimultaneous::ValidateExecState(const IProcedureTreeExecState* arState)
{
    const BSFixedString* stateType = arState->QType();
    bool valid = QType()->pData == stateType->pData;
    if (valid)
    {
        unsigned int count = arState->childCount;
        unsigned int index = 0;
        if (count != 0)
        {
            do
            {
                if (!valid)
                    break;
                const ProcedureChildInfo* info = &arState->children[index];
                IProcedureTreeExecState* childState = info->pExecState;
                if (childState != nullptr)
                {
                    unsigned int childIndex = info->iIndex;
                    valid = childIndex < childCount;
                    if (valid)
                        valid = children[childIndex]->ValidateExecState(childState);
                }
                ++index;
            } while (index < count);
        }
    }
    return valid;
}
}   // namespace f4m_140707490

// @f4 0x140707540
namespace f4m_140707540 {
class Child_140707540
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual bool Process();     // slot 11
};

class BGSProcedureTreeSimultaneous
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual bool FUN_140707540();   // slot 11

    uint8_t pad08[8];
    Child_140707540** children;     // 0x10
    uint32_t pad18[2];
    uint32_t count;                 // 0x20
};

bool BGSProcedureTreeSimultaneous::FUN_140707540()
{
    bool result = false;
    uint32_t n = count;
    for (uint32_t i = 0; i < n; ++i)
    {
        if (result)
            break;
        result = children[i]->Process();
    }
    return result;
}
}   // namespace f4m_140707540

// @f4 0x1407075a0
namespace f4m_1407075a0 {
extern const char DAT_142c4bb83[];

struct Object2_1407075a0 {
    uint8_t unk00[8];
    uint8_t* data;       
    uint32_t capacity;   
    uint32_t size;       
};

struct Source_1407075a0 {
    uint32_t value;      
    uint8_t unk04[4];
    void* object;        
};

struct Object_1407075a0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void* unk28();
    virtual void unk30(Object2_1407075a0* buffer, void* arg);
};

void FUN_140d0a110(Object2_1407075a0* buffer, uint32_t capacity);
void FUN_140d09b30(Object2_1407075a0* buffer, const void* data, uint32_t size);
void* FUN_141b41fe0(void* something);

void FUN_1407075a0(Source_1407075a0* source, Object2_1407075a0* buffer, void* arg)
{
    uint32_t value = source->value;
    uint32_t newSize = buffer->size + 4;

    if (newSize > buffer->capacity)
        FUN_140d0a110(buffer, newSize);

    *(uint32_t*)(buffer->data + buffer->size) = value;
    buffer->size = newSize;

    Object_1407075a0* object = (Object_1407075a0*)source->object;
    if (object)
    {
        void* something = object->unk28();
        void* result = FUN_141b41fe0(something);
        FUN_140d09b30(buffer, result, 0);
        object = (Object_1407075a0*)source->object;
        object->unk30(buffer, arg);
    }
    else
    {
        FUN_140d09b30(buffer, DAT_142c4bb83, 0);
    }
}
}   // namespace f4m_1407075a0

// @f4 0x140707780
namespace f4m_140707780 {
struct FixedString;
struct ProcedureSaveContext;
struct ProcedureState;
struct SaveBuffer;

struct ProcedureDispatch
{
    void (*stateOperations[5])();
    const FixedString* (*getTypeName)(ProcedureState*);
    void (*save)(ProcedureState*, SaveBuffer*, ProcedureSaveContext*);
};

struct ProcedureState
{
    ProcedureDispatch* dispatch;
};

struct ChildState
{
    uint32_t procedureIndex;
    ProcedureState* state;
};

struct ChildStates
{
    ChildState* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct BGSProcedureTreeSimultaneousExecState
{
    const void* dispatch;
    ChildStates children;
};

void FUN_140d09c70(SaveBuffer* buffer, uint32_t value);
void FUN_140d0a110(SaveBuffer* buffer, uint32_t minimumCapacity);
void FUN_140d09b30(SaveBuffer* buffer, const char* text, uint32_t flags);
const char* FUN_141b41fe0(const FixedString* text);

struct SaveBuffer
{
    void* context;
    char* data;
    uint32_t capacity;
    uint32_t position;

    void WriteIndex(uint32_t index)
    {
        uint32_t nextPosition = position + sizeof(index);
        if (nextPosition > capacity)
            FUN_140d0a110(this, nextPosition);
        memcpy(data + position, &index, sizeof(index));
        position = nextPosition;
    }
};

void FUN_140707780(BGSProcedureTreeSimultaneousExecState* state, SaveBuffer* buffer,
                   ProcedureSaveContext* context)
{
    ChildStates* children = &state->children;
    size_t offset = 0;
    const uint32_t count = children ? state->children.count : 0;
    FUN_140d09c70(buffer, count);
    if (count) {
        size_t remaining = count;
        do {
            ChildState* child = reinterpret_cast<ChildState*>(
                reinterpret_cast<char*>(children->entries) + offset);
            buffer->WriteIndex(child->procedureIndex);
            if (ProcedureState* procedure = child->state) {
                FUN_140d09b30(buffer, FUN_141b41fe0(procedure->dispatch->getTypeName(procedure)), 0);
                child->state->dispatch->save(child->state, buffer, context);
            } else {
                FUN_140d09b30(buffer, "", 0);
            }
            offset += sizeof(*child);
        } while (--remaining);
    }
}
}   // namespace f4m_140707780

// @f4 0x140707870
namespace f4m_140707870 {
struct Entry_140707870 {
    uint8_t unk00[0x10];
};

struct Owner_140707870 {
    uint8_t unk00[8];
    Entry_140707870* entries;
};

uint32_t FUN_140d06dc0(void* stream);
void FUN_1407092a0(Entry_140707870** array, uint32_t count);
void FUN_140707660(Entry_140707870* entry, void* stream, void* context);

void FUN_140707870(Owner_140707870* owner, void* stream, void* context)
{
    uint32_t count = FUN_140d06dc0(stream);
    FUN_1407092a0(&owner->entries, count);
    for (uint32_t i = 0; i < count; i++)
    {
        Entry_140707870* entry = &owner->entries[i];
        FUN_140707660(entry, stream, context);
    }
}
}   // namespace f4m_140707870

// @f4 0x1407078f0
namespace f4m_1407078f0 {
// The virtual interface of a running procedure.  src: reasoned name
struct ProcedureTreeExecStateVtable {
    void* unused00[8];                          // +0x00..+0x3f
    void (*run)(void* self, void* argument);    // +0x40 (slot 8)
};

// A running child procedure.  src: reasoned name
struct IProcedureTreeExecState {
    ProcedureTreeExecStateVtable* vtable;  // +0x00
};

// One child entry of a simultaneous tree (0x10 bytes).  src: reasoned name
struct ChildInfo {
    void* pad00;                     // +0x00
    IProcedureTreeExecState* state;  // +0x08
};

// The exec state's child array: data at +0, capacity at +8, count at +0x10.
// src: RTTI (?Clear@BGSProcedureTreeSimultaneousExecState_ChildInfoArray)
struct ChildInfoArray {
    ChildInfo* data;    // +0x00
    uint32_t capacity;  // +0x08
    uint32_t pad0c;     // +0x0c
    uint32_t size;      // +0x10

    // First child, or null when the array is empty.  src: reasoned name
    ChildInfo* begin() const { return size == 0 ? 0 : data; }

    // One past the last child, or null when the array is empty.
    // src: reasoned name
    ChildInfo* end() const { return size == 0 ? 0 : data + size; }
};

// A running simultaneous tree.  src: RTTI
// (BGSProcedureTreeSimultaneousExecState, virtual function slot 8)
struct BGSProcedureTreeSimultaneousExecState {
    char pad00[8];            // +0x000
    ChildInfoArray children;  // +0x008
};

// Runs every valid child once.  src: reasoned name
void RunChildren(BGSProcedureTreeSimultaneousExecState* self, void* argument)
{
    ChildInfo* first = self->children.begin();
    ChildInfo* last = self->children.end();

    for (ChildInfo* child = first; child != last; ++child) {
        if (child->state != NULL)
            child->state->vtable->run(child->state, argument);
    }
}
}   // namespace f4m_1407078f0

// @f4 0x140707960
namespace f4m_140707960 {
// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }
};

class TESForm;
class TESPackage;
class IAIWorldLocation;

// src: symbol map (ActorPackage)
class ActorPackage
{
public:
    uint8_t pad00[0x08];
    TESPackage* pPackage;               // 08
};

// src: symbol map (AIProcess)
class AIProcess
{
public:
    ActorPackage* GetActorPackageThatIsRunning();
    void SetSandboxLocation(const IAIWorldLocation* apLocation);
};

// src: PC_PDB_2019 (Actor)
class Actor
{
public:
    uint8_t pad000[0x300];
    AIProcess* pCurrentProcess;         // 300
};

// stand-in: the parameters a procedure tree is processed with
struct BGSProcessParams
{
    Actor* pActor;                      // 00
    uint8_t pad08[0x10 - 0x08];
    void* pTarget;                      // 10
    ActorPackage* pActorPackage;        // 18
    uint8_t pad20[0x31 - 0x20];
    bool bReevaluate;                   // 31
};

// stand-in: what a condition is evaluated on
struct ConditionCheckParams
{
    // src: symbol map (ConditionCheckParams::ConditionCheckParams); out of line
    ConditionCheckParams* FUN_14072a720();
    void InitFromForm(const TESForm* apForm);

    Actor* pSubject;                    // 00
    uint8_t pad08[0x20 - 0x08];
    void* pActor;                       // 20
    void* pTarget;                      // 28
    uint8_t pad30[0x70 - 0x30];
};

// src: PC_PDB_2019 (TESCondition)
class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& arParams) const;

    void* pHead;
};

class BGSProcessContext;

// src: symbol map (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void ve01();
    virtual void ve02();
    virtual void ve03();
    virtual void ve04();
    virtual void ve05();
    virtual void ve06();
    virtual void ve07();
    virtual void ve08();
    // src: reasoned name (slot 9, the index of the child being run)
    virtual uint32_t GetCurrentChildIndex() const;
};

// src: symbol map (BGSProcedureTreeOneChildExecState)
class BGSProcedureTreeOneChildExecState : public IProcedureTreeExecState
{
public:
    void SetChildState(IProcedureTreeExecState* apChildState, BGSProcessContext& arContext);

    IProcedureTreeExecState* pChildState;   // 08
};

// src: symbol map (BGSProcedureTreeRandomExecState)
class BGSProcedureTreeRandomExecState : public BGSProcedureTreeOneChildExecState
{
public:
    void CreateNewPermutation();

    uint32_t uiIndex;                       // 10
    BSTArray<uint32_t> Permutation;         // 18
};

// src: PC_PDB_2019 (BGSProcessContext)
class BGSProcessContext
{
public:
    BGSProcessContext(BGSProcessParams& arParams, IProcedureTreeExecState& arExecState, bool abSuccessCompletesPackage)
        : rParams(arParams), rExecState(arExecState), bNodeDone(false), bNodeSucceeded(false), bSuccessCompletesPackage(abSuccessCompletesPackage) {}

    void SetNodeSucceeded();
    void SetNodeFailed();

    BGSProcessParams& rParams;              // 00
    IProcedureTreeExecState& rExecState;    // 08
    bool bNodeDone;                         // 10
    bool bNodeSucceeded;                    // 11
    bool bSuccessCompletesPackage;          // 12
};

// src: symbol map (IProcedureTreeItem)
class IProcedureTreeItem
{
public:
    virtual ~IProcedureTreeItem();
    virtual void vi01();
    virtual void vi02();
    virtual void vi03();
    virtual void Process(BGSProcessContext& arContext) const;          // slot 4
    virtual void vi05();
    virtual void vi06();
    virtual IProcedureTreeExecState* CreateExecState() const;          // slot 7
    // src: reasoned name (slot 8, whether the item succeeding completes the package)
    virtual bool GetSuccessCompletesPackage() const;
    virtual void vi09();
    // src: reasoned name (slot 10, whether the item can run in this context)
    virtual bool CanProcess(BGSProcessContext& arContext) const;

    TESCondition Conditions;                // 08
};

// src: symbol map (BGSProcedureTreeBranch)
class BGSProcedureTreeBranch : public IProcedureTreeItem
{
public:
    BSTArray<IProcedureTreeItem*> Children; // 10
    uint32_t uiFlags;                       // 28
};

// src: symbol map (BGSTypedItem<BGSProcedureTreeRandom, BGSProcedureTreeBranch>)
template <class T, class Base>
class BGSTypedItem : public Base
{
};

// src: symbol map (`anonymous namespace'::ApplyFlagOverrides)
void FUN_140707f40(BGSProcessContext& arContext, const IProcedureTreeItem* apItem);

// src: PC_PDB_2019 (BGSProcedureTreeRandom)
class BGSProcedureTreeRandom : public BGSTypedItem<BGSProcedureTreeRandom, BGSProcedureTreeBranch>
{
public:
    virtual void Process(BGSProcessContext& arContext) const;

    bool bTryEachBeforeRepeating;           // 30
};

// src: PC_PDB_2019 0x140707960
void BGSProcedureTreeRandom::Process(BGSProcessContext& arContext) const
{
    BGSProcedureTreeRandomExecState& rExecState = static_cast<BGSProcedureTreeRandomExecState&>(arContext.rExecState);
    Actor* pActor = arContext.rParams.pActor;
    IProcedureTreeExecState* pChildState = rExecState.pChildState;
    bool bAdvanced = false;
    ActorPackage* pPackage = pActor->pCurrentProcess->GetActorPackageThatIsRunning();
    TESPackage* pPackageForm = pPackage ? pPackage->pPackage : 0;
    IProcedureTreeItem* pChild;
    if (pChildState && !arContext.rParams.bReevaluate) {
        pChild = Children[rExecState.GetCurrentChildIndex()];
    } else {
        ConditionCheckParams conditionParams;
        conditionParams.FUN_14072a720();
        conditionParams.pSubject = pActor;
        conditionParams.InitFromForm(reinterpret_cast<const TESForm*>(arContext.rParams.pActorPackage->pPackage));
        conditionParams.pActor = arContext.rParams.pActor;
        conditionParams.pTarget = arContext.rParams.pTarget;
        pChild = 0;
        while (rExecState.uiIndex < rExecState.Permutation.size) {
            IProcedureTreeItem* pItem = Children[rExecState.GetCurrentChildIndex()];
            if (pItem->CanProcess(arContext) && pItem->Conditions.IsTrue(conditionParams)) {
                pChild = pItem;
                break;
            }
            ++rExecState.uiIndex;
            bAdvanced = true;
        }
        if (bAdvanced) {
            rExecState.SetChildState(0, arContext);
            pChildState = 0;
        }
    }

    const bool bFailed = pChild == 0;
    bool bDone = false;
    if (pChild) {
        bool bApplyOverrides = arContext.rParams.bReevaluate;
        if (!pChildState) {
            pChildState = pChild->CreateExecState();
            rExecState.SetChildState(pChildState, arContext);
            bApplyOverrides = true;
        }
        if (bApplyOverrides)
            FUN_140707f40(arContext, pChild);
        BGSProcessContext childContext(arContext.rParams, *pChildState, pChild->GetSuccessCompletesPackage());
        pChild->Process(childContext);
        ActorPackage* pNewPackage = arContext.rParams.pActor->pCurrentProcess->GetActorPackageThatIsRunning();
        TESPackage* pNewPackageForm = pNewPackage ? pNewPackage->pPackage : 0;
        if (pNewPackage != pPackage || pNewPackageForm != pPackageForm)
            return;
        if (childContext.bNodeDone) {
            if (uiFlags & 1) {
                arContext.rParams.pActor->pCurrentProcess->SetSandboxLocation(0);
                rExecState.SetChildState(0, arContext);
                if (bTryEachBeforeRepeating)
                    ++rExecState.uiIndex;
                else
                    rExecState.CreateNewPermutation();
            } else {
                bDone = true;
            }
        }
    }
    if (rExecState.uiIndex >= rExecState.Permutation.size || bFailed || bDone) {
        if (uiFlags & 1)
            rExecState.CreateNewPermutation();
        if (bFailed)
            arContext.SetNodeFailed();
        else
            arContext.SetNodeSucceeded();
    }
}
}   // namespace f4m_140707960

// @f4 0x140707be0
namespace f4m_140707be0 {
class BSFixedString;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};
template <class T> inline void SwapElements(BSTArray<T>& arA, unsigned int a, unsigned int b) { T tmp = arA[a]; arA[a] = arA[b]; arA[b] = tmp; }
typedef BSTArray<unsigned int> UIntArray;

bool FUN_1400dd160(UIntArray* apArray, unsigned int auiSize);

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

class ProcedureTreeRandomExecState : public IProcedureTreeExecState {
public:
    uint8_t unk08[0x10 - 0x08];
    unsigned int uiCurrent;
    UIntArray kOrder;
};

class IBSTCreatorExecState {
public:
    virtual ~IBSTCreatorExecState();
    virtual ProcedureTreeRandomExecState* CreateObject();
};

void* FUN_1406bf130();
IBSTCreatorExecState* FUN_1406beae0(void* apManager, const BSFixedString& arName);

namespace BSRandom {
    int Int(int aiMin, int aiMax);
}

class BGSProcedureTreeRandom {
public:
    virtual ~BGSProcedureTreeRandom();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual const BSFixedString& GetExecStateType() const;
    virtual IProcedureTreeExecState* CreateExecState() const;

    uint8_t unk08[0x20 - 0x08];
    unsigned int uiChildCount;
    uint8_t unk24[0x30 - 0x24];
    bool bTryEachBeforeRepeating;
};

// src: PC_PDB_2019 0x140707be0
IProcedureTreeExecState* BGSProcedureTreeRandom::CreateExecState() const
{
    const BSFixedString& kType = GetExecStateType();
    ProcedureTreeRandomExecState* pState = nullptr;
    IBSTCreatorExecState* pCreator = FUN_1406beae0(FUN_1406bf130(), kType);
    if (pCreator) {
        pState = pCreator->CreateObject();
    }

    FUN_1400dd160(&pState->kOrder, uiChildCount);
    pState->uiCurrent = 0;
    const unsigned int uiSize = pState->kOrder.size;
    for (unsigned int i = 0; i < uiSize; ++i) {
        pState->kOrder[i] = i;
    }
    for (unsigned int i = uiSize - 1; i > 0; --i) {
        const unsigned int j = static_cast<unsigned int>(BSRandom::Int(0, i));
        SwapElements(pState->kOrder, i, j);
    }
    return pState;
}
}   // namespace f4m_140707be0

// @f4 0x140707cc0
namespace f4m_140707cc0 {
uint32_t FUN_141b12de0(void *rng, uint32_t n) throw();

template <class T> inline void std_swap(T& a, T& b) { T t = a; a = b; b = t; }
struct IndexArray_140707cc0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
    uint32_t& operator[](uint32_t i) { return ((uint32_t*)data)[i]; }
};

struct Deck_140707cc0 {
    char pad[0x10];
    uint32_t position;      // 0x10
    char pad14[4];
    IndexArray_140707cc0 order;        // 0x18
    void FUN_140707cc0();
};

void Deck_140707cc0::FUN_140707cc0() {
    position = 0;
    uint32_t count = order.size;
    for (uint32_t i = 0; i < count; ++i)
        order[i] = i;
    for (uint32_t n = count - 1; n > 0; --n) {
        uint32_t j = FUN_141b12de0(0, n);
        uint32_t* p = &order[n];
        uint32_t tmp = *p;
        *p = order[j];
        order[j] = tmp;
    }
}
}   // namespace f4m_140707cc0

// @f4 0x140707d50
namespace f4m_140707d50 {
struct BGSSaveFormBuffer;
struct BGSProcedureTreeRandomExecState;
struct Object3;

struct BGSSaveFormBuffer
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned int m10; // +0x10
    int m14; // +0x14
};

struct BGSProcedureTreeRandomExecState
{
    uint8_t pad0[0x10];
    unsigned int iPermutationArrayIndex; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    int m28; // +0x28
};

struct Object3
{
    void* m0; // +0x0
};

void* FUN_1407066a0(void*, void*);
void* FUN_140d09c70(void*, int);
void* FUN_140d0a110(void*, int);

void FUN_140707d50(BGSProcedureTreeRandomExecState* apThis, BGSSaveFormBuffer* apSaveGameBuffer)
{
    FUN_1407066a0(apThis, apSaveGameBuffer);
    int value5 = apSaveGameBuffer->m14 + 4;
    int value6 = apThis->iPermutationArrayIndex;
    if (((unsigned int)(apSaveGameBuffer->m14 + 4)) > apSaveGameBuffer->m10)
    {
        int value2 = apSaveGameBuffer->m14 + 4;
        int value3 = apThis->iPermutationArrayIndex;
        FUN_140d0a110(apSaveGameBuffer, apSaveGameBuffer->m14 + 4);
        value5 = value2;
        value6 = value3;
    }
    (*(int*)((uint8_t*)apSaveGameBuffer->m8 + ((unsigned int)apSaveGameBuffer->m14))) = value6;
    apSaveGameBuffer->m14 = value5;
    int value9;
    if (&apThis->m18 != 0)
    {
        value9 = apThis->m28;
    }
    else
    {
        value9 = 0;
    }
    FUN_140d09c70(apSaveGameBuffer, value9);
    unsigned __int64 value19 = (unsigned __int64)apThis;
    int value20 = value9;
    __int64 value21 = 0;
    if (value9 != 0)
    {
        unsigned __int64 cur = (unsigned int)value9;
        __int64 cur2 = 0;
        int value17;
        int value18;
        do
        {
            Object3* sub = (Object3*)&apThis->m18;
            value17 = apSaveGameBuffer->m14 + 4;
            value18 = (*(int*)((uint8_t*)sub->m0 + cur2));
            if (((unsigned int)(apSaveGameBuffer->m14 + 4)) > apSaveGameBuffer->m10)
            {
                int value14 = apSaveGameBuffer->m14 + 4;
                int value15 = (*(int*)((uint8_t*)sub->m0 + cur2));
                FUN_140d0a110(apSaveGameBuffer, apSaveGameBuffer->m14 + 4);
                value17 = value14;
                value18 = value15;
            }
            (*(int*)((uint8_t*)apSaveGameBuffer->m8 + ((unsigned int)apSaveGameBuffer->m14))) = value18;
            apSaveGameBuffer->m14 = value17;
            cur = cur - 1;
            cur2 = cur2 + 4;
        } while ((cur) != 0);
        value19 = cur;
        value20 = value17;
        value21 = cur2;
    }
}
}   // namespace f4m_140707d50

// @f4 0x140707e20
namespace f4m_140707e20 {
struct Owner_140707e20 {
    uint8_t unk00[0x10];
    uint32_t value;
    uint32_t* array;
};

void FUN_140706730(Owner_140707e20* owner);
uint32_t FUN_140d06dc0(void* stream);
void FUN_140d06e20(void* stream, void* destination, uint32_t size, uint32_t count);
void FUN_1400dd160(uint32_t** array, uint32_t count);

void FUN_140707e20(Owner_140707e20* owner, void* stream)
{
    FUN_140706730(owner);
    FUN_140d06e20(stream, &owner->value, 4, 4);
    uint32_t count = FUN_140d06dc0(stream);
    FUN_1400dd160(&owner->array, count);
    for (uint32_t i = 0; i < count; i++)
        FUN_140d06e20(stream, &owner->array[i], 4, 4);
}
}   // namespace f4m_140707e20

// @f4 0x140707ec0
namespace f4m_140707ec0 {
struct FUN_140706be0_Object
{
    uint64_t unk00;
    void* unk08;
};

struct FUN_140706be0_VirtualTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};

extern "C" void FUN_140706be0_VirtualMethod(void* rdx);

extern "C" void FUN_140707ec0(FUN_140706be0_Object* rcx)
{
    void* obj = rcx->unk08;

    if (obj != nullptr)
    {
        FUN_140706be0_VirtualTable* vtable = (FUN_140706be0_VirtualTable*)*(void**)obj;
        void* method_ptr = vtable->unk40;
        ((void (*)(void*))method_ptr)(obj);
    }
}
}   // namespace f4m_140707ec0

// @f4 0x140707ee0
namespace f4m_140707ee0 {
void* FUN_140707ee0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140707ee0

// @f4 0x140707ef0
namespace f4m_140707ef0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140707ef0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140707ef0

// @f4 0x140707f20
namespace f4m_140707f20 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140707f20(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140707f20

// @f4 0x140707f40
namespace f4m_140707f40 {
// src: PC_PDB_2019 0x140707f40

struct Actor_140707f40;
struct ActorPackage_140707f40;
struct FlagOverrides_140707f40;
struct AIProcess_140707f40;
struct TaskQueue_140707f40;
struct HandleManager_140707f40;

struct FlagOverrides_140707f40
{
    uint32_t unk00;              
    uint8_t flags;               
};

struct RefObj_140707f40
{
    virtual void unk00();
    virtual void unk08();
    long refCount;               
};

struct Package_140707f40
{
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual bool unk048();
    virtual void unk050();
    virtual void unk058();
    virtual bool unk060();
    virtual void unk068();
    virtual FlagOverrides_140707f40* unk070();
    virtual void unk078();
    virtual bool unk080();
};

struct ActorPackage_140707f40
{
    uint64_t unk00;              
    void* unk08;                 
    uint64_t unk10;              
    uint64_t unk18;              
    uint32_t unk20;              
    uint32_t flags;              
};

struct AIProcess_140707f40
{
};

struct HandleManager_140707f40
{
    uint32_t unk00;              
};

struct TaskQueue_140707f40
{
};

struct Actor_140707f40
{
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void unk460();
    virtual void unk468();
    virtual void unk470();
    virtual void unk478();
    virtual void unk480();
    virtual void unk488();
    virtual void unk490();
    virtual void unk498();
    virtual void unk4a0();
    virtual void unk4a8();
    virtual void unk4b0();
    virtual void unk4b8();
    virtual void unk4c0();
    virtual void unk4c8();
    virtual void unk4d0();
    virtual void unk4d8();
    virtual void unk4e0();
    virtual void unk4e8();
    virtual void unk4f0();
    virtual void unk4f8();
    virtual void unk500();
    virtual void unk508();
    virtual void unk510();
    virtual void unk518();
    virtual void unk520();
    virtual void unk528();
    virtual void unk530();
    virtual void unk538();
    virtual void unk540();
    virtual void unk548();
    virtual void unk550();
    virtual void unk558();
    virtual void unk560();
    virtual void unk568();
    virtual void unk570();
    virtual void unk578();
    virtual void unk580();
    virtual void unk588();
    virtual void unk590();
    virtual void unk598();
    virtual void unk5a0();
    virtual void unk5a8();
    virtual void unk5b0();
    virtual void unk5b8();
    virtual void unk5c0();
    virtual void unk5c8();
    virtual void unk5d0();
    virtual void unk5d8();
    virtual void unk5e0();
    virtual void unk5e8();
    virtual void unk5f0();
    virtual void unk5f8();
    virtual void unk600();
    virtual void unk608();
    virtual void unk610();
    virtual void unk618();
    virtual void unk620();
    virtual void unk628();
    virtual void unk630();
    virtual void unk638();
    virtual void unk640();
    virtual void unk648(int arg);
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    RefObj_140707f40 refObj;     
    uint8_t unk30[0x104];        
    uint32_t unk134;             
    uint8_t unknown138[0x1c8];   
    AIProcess_140707f40* aiProcess; 
};

struct SmartPointer_140707f40
{
    Actor_140707f40* actor;      
};

struct Inner_140707f40
{
    Actor_140707f40* actor;              
    uint64_t unk08;                      
    uint64_t unk10;                      
    ActorPackage_140707f40* package;     
};

struct Holder_140707f40
{
    Inner_140707f40* inner;              
};

extern HandleManager_140707f40 DAT_145aa4390;
extern TaskQueue_140707f40* DAT_145ac64f0;
extern float DAT_142c4b7a8;
extern uint32_t DAT_1438cce04;

void FUN_140e223f0(ActorPackage_140707f40* package, FlagOverrides_140707f40* overrides);
int FUN_140718fa0(void* obj);
void FUN_140e2b950(AIProcess_140707f40* ai, Actor_140707f40* actor, void* package);
bool FUN_140dff2b0(Actor_140707f40* actor);
void FUN_140e3bc40(AIProcess_140707f40* ai, Actor_140707f40* actor, int anim, bool flag);
bool __declspec(noalias) FUN_140023740(HandleManager_140707f40* manager, SmartPointer_140707f40* out);
uint64_t FUN_140d89690(Actor_140707f40* actor, uint32_t* out);
void FUN_140d5ea30(TaskQueue_140707f40* queue, uint32_t* first, uint64_t second, float scale);
bool FUN_140da6f10(Actor_140707f40* actor, Actor_140707f40* other);
void FUN_140e2a2f0(AIProcess_140707f40* ai, uint32_t* value);

void FUN_140707f40(Holder_140707f40* holder, Package_140707f40* package)
{
    Inner_140707f40* inner = holder->inner;
    ActorPackage_140707f40* actorPackage = inner->package;
    Actor_140707f40* actor = inner->actor;
    AIProcess_140707f40* aiProcess = actor->aiProcess;

    FUN_140e223f0(actorPackage, package->unk070());

    if (aiProcess)
    {
        if (FUN_140718fa0(actorPackage->unk08) == 4)
        {
            if (package->unk080() && !package->unk048())
                actorPackage->flags |= 0x100000;
        }

        FUN_140e2b950(aiProcess, actor, 0);

        if (!FUN_140dff2b0(actor))
        {
            if (((uint8_t)(actorPackage->flags >> 13) & 1) && package->unk060())
                FUN_140e3bc40(aiProcess, actor, 0x41, true);
            if (((uint8_t)(actorPackage->flags >> 21) & 1) && (actor->unk134 & 0xe) == 6)
                actor->unk648(0);
        }

        SmartPointer_140707f40 smartPtr;
        smartPtr.actor = 0;
        FUN_140023740(&DAT_145aa4390, &smartPtr);
        Actor_140707f40* followed = smartPtr.actor;

        if ((uint8_t)(actorPackage->flags >> 4) & 1)
        {
            uint32_t handle1 = DAT_145aa4390.unk00;
            TaskQueue_140707f40* queue = DAT_145ac64f0;
            uint32_t handle2;
            uint64_t returned = FUN_140d89690(actor, &handle2);
            FUN_140d5ea30(queue, &handle1, returned, DAT_142c4b7a8);
            uint32_t value = DAT_145aa4390.unk00;
            FUN_140e2a2f0(aiProcess, &value);
        }
        else if (package->unk070() && (package->unk070()->flags & 0x10))
        {
            if (FUN_140da6f10(actor, followed))
            {
                uint32_t value = DAT_1438cce04;
                FUN_140e2a2f0(aiProcess, &value);
            }
        }

        if (followed)
        {
            RefObj_140707f40* ref = &followed->refObj;
            if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
                ref->unk08();
        }
    }
}
}   // namespace f4m_140707f40
