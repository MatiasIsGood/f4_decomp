// src/f4staging/f4blk_140700000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <type_traits>
#include "BSFixedString.h"

// @f4 0x140706260
namespace f4m_140706260 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140706260Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The id of a record chunk.  src: PC_PDB_2019 0x140706260 (callee TESFile::GetTESChunk)
enum CHUNK_ID {
    CHUNK_ID_PRCB = 0x42435250
};

// A plugin file being read.  src: PC_PDB_2019 0x140706260 (callee names)
class TESFile {
public:
    bool NextChunk();
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);
};

class TESConditionItem;

// A list of conditions.  src: PC_PDB_2019 0x140706260 (callee TESCondition::LoadCompact)
class TESCondition {
public:
    void LoadCompact(TESFile* apFile);

    TESConditionItem* pHead;
};

class IProcedureTreeItem;

// src: PC_PDB_2019 0x140706260 (callee name)
IProcedureTreeItem* LoadProcedureTreeItem(TESFile* apFile);

// The engine's dynamic array.  src: PC_PDB_2019 0x140706260 (field type)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Add(const T& item)
    {
        Unknown140706260Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), this->capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(this->data) + index) T(item);
        }
    }
};

// A procedure tree item with conditions.  src: PC_PDB_2019 0x140706260 (base class)
class BGSProcedureTreeConditionalItem {
public:
    virtual ~BGSProcedureTreeConditionalItem();

    TESCondition Conditions;
};

// A procedure tree item with children.  src: PC_PDB_2019 0x140706260
class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    virtual void Load(TESFile* apFile);

    BSTArray<IProcedureTreeItem*, BSTArrayHeapAllocator> ChildrenA;
    uint32_t uiFlags;
};

// The PRCB chunk: how many children follow and the branch flags.
struct Unknown140706260Data {
    uint32_t uiCount;
    uint32_t uiFlags;
};

// src: PC_PDB_2019 0x140706260
void BGSProcedureTreeBranch::Load(TESFile* apFile)
{
    Conditions.LoadCompact(apFile);
    apFile->NextChunk();
    if (apFile->GetTESChunk() == CHUNK_ID_PRCB) {
        Unknown140706260Data dataStruct = {};
        apFile->GetChunkData(&dataStruct, sizeof(dataStruct));
        apFile->NextChunk();
        uiFlags = dataStruct.uiFlags;
        for (uint32_t i = 0; i < dataStruct.uiCount; ++i) {
            IProcedureTreeItem* pItem = LoadProcedureTreeItem(apFile);
            if (pItem) {
                ChildrenA.Add(pItem);
            }
        }
    }
}
}   // namespace f4m_140706260

// @f4 0x140706370
namespace f4m_140706370 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
void FUN_14072aae0(uint64_t);

void FUN_140706370(int64_t argument1,uint64_t argument2)



{

  int64_t *value1;

  int64_t value2;

  uint64_t value3;

  

  FUN_14072aae0((uint64_t)(argument1 + 8));

  if (*(uint32_t *)(argument1 + 0x20) != 0) {

    value3 = (uint64_t)*(uint32_t *)(argument1 + 0x20);

    value2 = 0;

    do {

      value1 = *(int64_t **)(value2 + *(int64_t *)(argument1 + 0x10));

      (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x10)))((uint64_t)(value1), (uint64_t)(argument2));

      value2 = value2 + 8;

      value3 = value3 - 1;

    } while (value3 != 0);

  }

  return;

}
}   // namespace f4m_140706370

// @f4 0x1407063e0
namespace f4m_1407063e0 {
struct Entry
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028(void* value, uint8_t flag) = 0;
};

struct Object
{
    uint8_t unknown000[0x10];
    Entry** entries;
    uint8_t unknown018[0x8];
    uint32_t count;
};

void FUN_1407063e0(Object* object, void* value, uint8_t flag)
{
    uint32_t count = object->count;
    if (count == 0)
        return;
    uint64_t index = 0;
    uint64_t remaining = count;
    do
    {
        Entry* entry = object->entries[index];
        entry->unknown028(value, flag);
        ++index;
    } while (--remaining != 0);
}
}   // namespace f4m_1407063e0

// @f4 0x140706450
namespace f4m_140706450 {
class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual bool unknown058();
};

struct Container
{
    uint8_t unknown000[0x10];
    Element** elements;
    uint8_t unknown018[0x8];
    uint32_t count;
};

void FUN_140706450(Container* container)
{
    uint32_t count = container->count;
    bool done = false;
    for (uint32_t index = 0; index < count && !done; ++index)
        done = container->elements[index]->unknown058();
}
}   // namespace f4m_140706450

// @f4 0x1407064b0
namespace f4m_1407064b0 {
// addr: 0x1407064b0
// src: public symbol name, PC_PDB_2019 0x1407064b0

template <class T>
class BSTArray_1407064b0 {
public:
    T& operator[](uint32_t auiIndex) const { return data[auiIndex]; }

    T* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
};

// Type key of a procedure tree item or exec state; two keys are equal when they hold the same pointer.
class ProcedureTreeTypeKey_1407064b0 {
public:
    bool operator==(const ProcedureTreeTypeKey_1407064b0& arKey) const { return pData == arKey.pData; }

    void* pData;
};

class IProcedureTreeExecState_1407064b0 {
public:
    virtual ~IProcedureTreeExecState_1407064b0();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual const ProcedureTreeTypeKey_1407064b0& GetType() const;
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
};

class BGSProcedureTreeOneChildExecState_1407064b0 : public IProcedureTreeExecState_1407064b0 {
public:
    virtual uint32_t GetCurrentChildIndex() const = 0;

    IProcedureTreeExecState_1407064b0* pChildState;
    uint32_t uiCurrentChild;
};

class IProcedureTreeItem_1407064b0 {
public:
    virtual ~IProcedureTreeItem_1407064b0();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual const ProcedureTreeTypeKey_1407064b0& GetExecStateType() const = 0;
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual bool ValidateExecState(const IProcedureTreeExecState_1407064b0& arState) const;
};

class BGSProcedureTreeConditionalItem_1407064b0 : public IProcedureTreeItem_1407064b0 {
public:
    void* pConditionsUnknown08;
};

class BGSProcedureTreeBranch_1407064b0 : public BGSProcedureTreeConditionalItem_1407064b0 {
public:
    bool FUN_1407064b0(const IProcedureTreeExecState_1407064b0& arState) const;

    BSTArray_1407064b0<IProcedureTreeItem_1407064b0*> ChildrenA;
    uint32_t uiFlags;
};

bool BGSProcedureTreeBranch_1407064b0::FUN_1407064b0(const IProcedureTreeExecState_1407064b0& arState) const {
    bool bSameType = GetExecStateType() == arState.GetType();
    if (bSameType) {
        const BGSProcedureTreeOneChildExecState_1407064b0& rState = static_cast<const BGSProcedureTreeOneChildExecState_1407064b0&>(arState);
        IProcedureTreeExecState_1407064b0* pChildState = rState.pChildState;
        const uint32_t uiChild = rState.GetCurrentChildIndex();
        if (ChildrenA.size != 0 && uiChild >= ChildrenA.size) {
            return false;
        }
        if (pChildState) {
            return ChildrenA[uiChild]->ValidateExecState(*pChildState);
        }
        bSameType = true;
    }
    return bSameType;
}
}   // namespace f4m_1407064b0

// @f4 0x140706560
namespace f4m_140706560 {
struct BehaviorGroup;
struct BehaviorVisitor;
struct BehaviorNode;

struct BehaviorNodeDispatch
{
    std::aligned_storage<0x68, 8>::type nodeMethods;
    void (*visit)(BehaviorNode* node, BehaviorVisitor* visitor);
};

struct BehaviorNode
{
    const BehaviorNodeDispatch* dispatch;
};

struct BehaviorVisitorDispatch
{
    void (*enterGroup)(BehaviorVisitor* visitor, BehaviorGroup* group);
    void (*leaveGroup)(BehaviorVisitor* visitor, BehaviorGroup* group);
    void (*visitNode)(BehaviorVisitor* visitor, BehaviorNode* node);
    bool (*shouldStop)(BehaviorVisitor* visitor);
};

struct BehaviorVisitor
{
    const BehaviorVisitorDispatch* dispatch;
};

struct BehaviorGroup : BehaviorNode
{
    void* groupState;
    BehaviorNode** children;
    size_t capacity;
    uint32_t childCount;

    void FUN_140706560(BehaviorVisitor* visitor);
};

void BehaviorGroup::FUN_140706560(BehaviorVisitor* visitor)
{
    visitor->dispatch->enterGroup(visitor, this);
    const uint32_t count = childCount;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (visitor->dispatch->shouldStop(visitor))
            break;

        BehaviorNode* child = children[index];
        child->dispatch->visit(child, visitor);
    }
    visitor->dispatch->leaveGroup(visitor, this);
}
}   // namespace f4m_140706560

// @f4 0x140706600
namespace f4m_140706600 {
struct Context_140706600
{
    void* first;                // 0x00
    char pad08[0x18 - 0x8];
    void* second;               // 0x18
};

struct DetachInfo_140706600
{
    void* first;
    void* second;
};

class Listener_140706600;

class Registry_140706600
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Remove(Listener_140706600* listener);     // 0x10
};

class Listener_140706600
{
public:
    virtual void Unk00();
    virtual void Detach(DetachInfo_140706600* info);       // 0x08
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void* GetKey();                                // 0x28
};

void* FUN_1406bf130();
Registry_140706600* FUN_1406beae0(void* manager, void* key);

struct Owner_140706600
{
    void FUN_140706600(Listener_140706600* listener, Context_140706600** context);

    void* vtable;                       // 0x00
    Listener_140706600* listener;       // 0x08
};

// Replaces the listener: the old one is detached with the context's info and removed from its registry.
void Owner_140706600::FUN_140706600(Listener_140706600* newListener, Context_140706600** context)
{
    if (listener == newListener)
        return;
    if (listener)
    {
        Context_140706600* source = *context;
        DetachInfo_140706600 info = { source->first, source->second };
        listener->Detach(&info);
        Listener_140706600* old = listener;
        if (old)
        {
            Registry_140706600* registry = FUN_1406beae0(FUN_1406bf130(), old->GetKey());
            if (registry)
                registry->Remove(old);
        }
    }
    listener = newListener;
}
}   // namespace f4m_140706600

// @f4 0x1407066a0
namespace f4m_1407066a0 {
uint64_t FUN_140d09b30(uint64_t, uint64_t, uint32_t);
class DispatchInterface1407066a0_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_141b41fe0(uint64_t);
class DispatchInterface1407066a0_59 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t) = 0;
};

extern unsigned char DAT_142c4bb83[];

uint64_t FUN_1407066a0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface1407066a0_24*>(value1)->Invoke();
        const uint64_t callResult2 = FUN_141b41fe0(callResult1);
        FUN_140d09b30(arg2, callResult2, 0);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6);
        return reinterpret_cast<DispatchInterface1407066a0_59*>(value6)->Invoke(arg2, arg3);
    }
    return FUN_140d09b30(arg2, reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
}
}   // namespace f4m_1407066a0

// @f4 0x140706820
namespace f4m_140706820 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x40
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140706820(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::FUN_140706820(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_140706820

// @f4 0x140706840
namespace f4m_140706840 {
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
class BSFixedString;

// src: symbol map (BGSProcedureCleanUpContext)
struct BGSProcedureCleanUpContext
{
    Actor* pActor;                      // 00
    ActorPackage* pActorPackage;        // 08
};

// src: symbol map (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void CleanUp(BGSProcedureCleanUpContext& arContext);       // slot 1
    virtual void ve02();
    virtual void ve03();
    virtual void ve04();
    // src: reasoned name (slot 5, the registered type name of the exec state)
    virtual const BSFixedString& GetTypeName() const;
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

// src: symbol map (BGSProcedureTreeSequenceExecState)
class BGSProcedureTreeSequenceExecState : public BGSProcedureTreeOneChildExecState
{
public:
    uint32_t uiIndex;                       // 10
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

// src: symbol map (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;              // slot 1
    virtual void Destroy(T* apObject) const;    // slot 2
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, N, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    const Creator* GetFactory(const Key& key);
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: symbol map (BGSProcedureTreeExecStateFactory)
class BGSProcedureTreeExecStateFactory
{
public:
    typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> Factory;

    static void DestroySafe(IProcedureTreeExecState* apState)
    {
        if (apState) {
            const IBSTCreator<IProcedureTreeExecState>* pCreator = BSTSingletonImplicit<Factory>::QInstance().GetFactory(apState->GetTypeName());
            if (pCreator)
                pCreator->Destroy(apState);
        }
    }
};

// src: PC_PDB_2019 (BGSProcedureTreeSequence)
class BGSProcedureTreeSequence : public BGSTypedItem<BGSProcedureTreeSequence, BGSProcedureTreeBranch>
{
public:
    virtual void Process(BGSProcessContext& arContext) const;
};

// src: PC_PDB_2019 0x140706840
void BGSProcedureTreeSequence::Process(BGSProcessContext& arContext) const
{
    const uint32_t uiCount = Children.size;
    BGSProcedureTreeSequenceExecState& rExecState = static_cast<BGSProcedureTreeSequenceExecState&>(arContext.rExecState);
    Actor* pActor = arContext.rParams.pActor;
    IProcedureTreeItem* pChild = 0;
    ActorPackage* pPackage = pActor->pCurrentProcess->GetActorPackageThatIsRunning();
    TESPackage* pPackageForm = pPackage ? pPackage->pPackage : 0;
    if (rExecState.pChildState && !arContext.rParams.bReevaluate) {
        pChild = Children[rExecState.GetCurrentChildIndex()];
    } else {
        ConditionCheckParams conditionParams;
        conditionParams.FUN_14072a720();
        conditionParams.pSubject = pActor;
        conditionParams.InitFromForm(reinterpret_cast<const TESForm*>(arContext.rParams.pActorPackage->pPackage));
        conditionParams.pTarget = arContext.rParams.pTarget;
        conditionParams.pActor = arContext.rParams.pActor;
        uint32_t uiRemaining = uiCount;
        uint32_t uiIndex = rExecState.GetCurrentChildIndex();
        while (uiRemaining) {
            IProcedureTreeItem* pItem = Children[uiIndex];
            if (pItem->CanProcess(arContext) && pItem->Conditions.IsTrue(conditionParams)) {
                pChild = pItem;
                rExecState.uiIndex = uiIndex;
                break;
            }
            if (rExecState.pChildState) {
                BGSProcedureCleanUpContext cleanUpContext;
                cleanUpContext.pActor = arContext.rParams.pActor;
                cleanUpContext.pActorPackage = arContext.rParams.pActorPackage;
                rExecState.pChildState->CleanUp(cleanUpContext);
                BGSProcedureTreeExecStateFactory::DestroySafe(rExecState.pChildState);
                rExecState.pChildState = 0;
            }
            ++uiIndex;
            --uiRemaining;
            if (uiIndex >= uiCount) {
                if (!(uiFlags & 1))
                    break;
                uiIndex = 0;
            }
        }
    }

    bool bReset = false;
    if (pChild) {
        bool bApplyOverrides = arContext.rParams.bReevaluate;
        if (!rExecState.pChildState) {
            rExecState.SetChildState(pChild->CreateExecState(), arContext);
            bApplyOverrides = true;
        }
        if (bApplyOverrides)
            FUN_140707f40(arContext, pChild);
        IProcedureTreeExecState& rChildState = *rExecState.pChildState;
        BGSProcessContext childContext(arContext.rParams, rChildState, pChild->GetSuccessCompletesPackage());
        pChild->Process(childContext);
        ActorPackage* pNewPackage = arContext.rParams.pActor->pCurrentProcess->GetActorPackageThatIsRunning();
        TESPackage* pNewPackageForm = pNewPackage ? pNewPackage->pPackage : 0;
        if (pNewPackage != pPackage || pNewPackageForm != pPackageForm)
            return;
        if (!childContext.bNodeDone)
            return;
        uint32_t uiNext = rExecState.GetCurrentChildIndex() + 1;
        const bool bHasNext = uiNext < uiCount;
        if (!bHasNext) {
            bReset = (uiFlags & 1) != 0;
            uiNext = 0;
        }
        if (bHasNext || bReset) {
            arContext.rParams.pActor->pCurrentProcess->SetSandboxLocation(0);
            rExecState.SetChildState(0, arContext);
            rExecState.uiIndex = uiNext;
        } else
            arContext.SetNodeSucceeded();
    } else {
        rExecState.SetChildState(0, arContext);
        if (!(uiFlags & 1))
            arContext.SetNodeFailed();
        bReset = true;
    }
    if (bReset)
        rExecState.uiIndex = 0;
}
}   // namespace f4m_140706840

// @f4 0x140706b40
namespace f4m_140706b40 {
extern "C" void FUN_1407066a0(void* self);
extern "C" void FUN_140d0a110(void* self, uint32_t newSize);

struct BSWriter_140706b40 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

struct Source_140706b40 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" void FUN_140706b40(Source_140706b40* self, BSWriter_140706b40* writer)
{
    FUN_1407066a0(self);
    uint32_t value = self->unk10;
    uint32_t newSize = writer->unk14 + 4;
    if (newSize > writer->unk10) {
        FUN_140d0a110(writer, newSize);
    }
    uint32_t pos = writer->unk14;
    uint8_t* data = reinterpret_cast<uint8_t*>(writer->unk08);
    *reinterpret_cast<uint32_t*>(data + pos) = value;
    writer->unk14 = newSize;
}
}   // namespace f4m_140706b40

// @f4 0x140706ba0
namespace f4m_140706ba0 {
// Loads a sequence procedure state from a save: its base state, then the index of its active child.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class BGSLoadGameBuffer
{
public:
    void FUN_140d06e20(void* data, uint32_t size, uint32_t elementSize);
};

// src: RTTI (BGSProcedureTreeOneChildExecState)
class BGSProcedureTreeOneChildExecState
{
public:
    void FUN_140706730(BGSLoadGameBuffer* buffer);   // the base class's own LoadGame

    unsigned char unknown000[0x10];
};

// src: RTTI (BGSProcedureTreeSequenceExecState)
class BGSProcedureTreeSequenceExecState : public BGSProcedureTreeOneChildExecState
{
public:
    void FUN_140706ba0(BGSLoadGameBuffer* buffer);

    uint32_t activeChildIndex;
};

void BGSProcedureTreeSequenceExecState::FUN_140706ba0(BGSLoadGameBuffer* buffer)
{
    BGSProcedureTreeOneChildExecState::FUN_140706730(buffer);
    buffer->FUN_140d06e20(&activeChildIndex, sizeof(activeChildIndex), sizeof(activeChildIndex));
}
}   // namespace f4m_140706ba0

// @f4 0x140706be0
namespace f4m_140706be0 {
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

extern "C" void FUN_140706be0(FUN_140706be0_Object* rcx)
{
    void* obj = rcx->unk08;

    if (obj != nullptr)
    {
        FUN_140706be0_VirtualTable* vtable = (FUN_140706be0_VirtualTable*)*(void**)obj;
        void* method_ptr = vtable->unk40;
        ((void (*)(void*))method_ptr)(obj);
    }
}
}   // namespace f4m_140706be0

// @f4 0x140706c00
namespace f4m_140706c00 {
class TESForm;
class TESPackage;
class BGSProcessContext;

class ActorPackage
{
public:
    void* owner;
    TESPackage* package;
};

class AIProcess
{
public:
    ActorPackage* GetActorPackageThatIsRunning();
};

class Actor
{
public:
    uint8_t referenceData[0x300];
    AIProcess* currentProcess;
};

class BGSProcedure
{
public:
    void* owner;
    TESForm* form;
};

class BGSProcessParams
{
public:
    Actor* actor;
    void* package;
    void* target;
    BGSProcedure* procedure;
    void* procedureData;
    void* reserved;
    bool succeeded;
    bool reevaluate;
};

struct ConditionCheckParams
{
    void InitFromForm(const TESForm* form);

    void* actionRef;
    void* targetRef;
    void* quest;
    void* form;
    void* subject;
    void* target;
    void* extraData[6];
    uint32_t flags;
    bool ignoreConditions;
};

void FUN_14072a720(ConditionCheckParams* params);

class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& params) const;

    void* head;
};

class IProcedureTreeExecState
{
public:
    virtual void Reserved00();
    virtual void Reserved08();
    virtual void Reserved10();
    virtual void Reserved18();
    virtual void Reserved20();
    virtual void Reserved28();
    virtual void Reserved30();
    virtual void Reserved38();
    virtual void Reserved40();
    virtual uint32_t GetChildIndex() const;
};

class BGSProcedureTreeOneChildExecState : public IProcedureTreeExecState
{
public:
    void SetChildState(IProcedureTreeExecState* childState, BGSProcessContext& context);

    IProcedureTreeExecState* childState;
    uint32_t childIndex;
};

class BGSProcessContext
{
public:
    BGSProcessContext(BGSProcessParams& params, IProcedureTreeExecState& execState, bool successCompletesPackage)
        : rParams(params), rExecState(execState), bNodeDone(false), bNodeSucceeded(false),
          bSuccessCompletesPackage(successCompletesPackage)
    {
    }

    void SetNodeFailed();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

void FUN_1407170e0(BGSProcessContext* context);

class BGSProcedureTreeNode
{
public:
    virtual void Reserved00();
    virtual void Reserved08();
    virtual void Reserved10();
    virtual void Reserved18();
    virtual void Process(BGSProcessContext& context) const;
    virtual void Reserved28();
    virtual void Reserved30();
    virtual IProcedureTreeExecState* CreateExecState() const;
    virtual bool GetSuccessCompletesPackage() const;
    virtual void Reserved48();
    virtual bool CanRun(BGSProcessContext& context) const;

    TESCondition conditions;
};

void FUN_140707f40(BGSProcessContext& context, const BGSProcedureTreeNode* child);

struct ProcedureTreeChildren : BSTArrayHeapAllocator, BSTArrayBase
{
    BGSProcedureTreeNode* operator[](uint32_t index) const
    {
        return static_cast<BGSProcedureTreeNode**>(data)[index];
    }
};

class BGSProcedureTreeStacked : public BGSProcedureTreeNode
{
    // src: PC_PDB_2019 0x140706c00
    virtual void Process(BGSProcessContext& arContext) const;

    ProcedureTreeChildren children;
    uint32_t flags;
};

// Runs the first child whose conditions pass (or keeps running the current one), and finishes this node
// when the child finishes without the actor's running package changing.
void BGSProcedureTreeStacked::Process(BGSProcessContext& arContext) const
{
    BGSProcedureTreeOneChildExecState& execState =
        static_cast<BGSProcedureTreeOneChildExecState&>(arContext.rExecState);
    AIProcess* process = arContext.rParams.actor->currentProcess;
    const uint32_t childCount = children.size;
    const BGSProcedureTreeNode* child = 0;
    ActorPackage* startPackage = process->GetActorPackageThatIsRunning();
    TESPackage* startPackageForm = startPackage ? startPackage->package : 0;
    if (execState.childState && !arContext.rParams.reevaluate) {
        child = children[execState.GetChildIndex()];
    } else {
        ConditionCheckParams conditionParams;
        FUN_14072a720(&conditionParams);
        conditionParams.actionRef = arContext.rParams.actor;
        conditionParams.InitFromForm(arContext.rParams.procedure->form);
        conditionParams.subject = arContext.rParams.actor;
        conditionParams.target = arContext.rParams.target;
        const uint32_t previousIndex = execState.GetChildIndex();
        for (uint32_t index = 0; index < childCount && !child; ++index) {
            const BGSProcedureTreeNode* branch = children[index];
            if (branch && branch->CanRun(arContext) && branch->conditions.IsTrue(conditionParams)) {
                child = branch;
                execState.childIndex = index;
            }
        }
        if (execState.childState && (previousIndex != execState.GetChildIndex() || !child))
            execState.SetChildState(0, arContext);
    }

    if (child) {
        bool applyOverrides = arContext.rParams.reevaluate;
        if (!execState.childState) {
            execState.SetChildState(child->CreateExecState(), arContext);
            applyOverrides = true;
        }
        if (applyOverrides)
            FUN_140707f40(arContext, child);
        IProcedureTreeExecState& childState = *execState.childState;
        BGSProcessContext childContext(arContext.rParams, childState, child->GetSuccessCompletesPackage());
        child->Process(childContext);
        ActorPackage* endPackage = arContext.rParams.actor->currentProcess->GetActorPackageThatIsRunning();
        TESPackage* endPackageForm = endPackage ? endPackage->package : 0;
        if (endPackage == startPackage && endPackageForm == startPackageForm && childContext.bNodeDone) {
            if (flags & 1) {
                execState.SetChildState(0, arContext);
                execState.childIndex = 0;
            } else {
                FUN_1407170e0(&arContext);
            }
        }
    } else {
        execState.SetChildState(0, arContext);
        if (!(flags & 1))
            arContext.SetNodeFailed();
    }
}
}   // namespace f4m_140706c00

// @f4 0x140706e80
namespace f4m_140706e80 {
struct ByteWriter_140706e80
{
    char pad00[8];
    uint8_t* data;              // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
};

void FUN_140d0a110(ByteWriter_140706e80* writer, uint32_t newCapacity);

class BGSProcedureTreeStackedExecState
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void FUN_140706e80(ByteWriter_140706e80* writer);

    void FUN_1407066a0(ByteWriter_140706e80* writer);

    char pad08[8];
    uint32_t value10;
};

void BGSProcedureTreeStackedExecState::FUN_140706e80(ByteWriter_140706e80* writer)
{
    FUN_1407066a0(writer);
    uint32_t value = value10;
    uint32_t newSize = writer->size + 4;
    if (newSize > writer->capacity)
        FUN_140d0a110(writer, newSize);
    *(uint32_t*)(writer->data + writer->size) = value;
    writer->size = newSize;
}
}   // namespace f4m_140706e80

// @f4 0x140706ee0
namespace f4m_140706ee0 {
extern "C" void FUN_140706730(void* self);
extern "C" void FUN_140d06e20(void* dst, void* src, uint32_t size, uint32_t count);

extern "C" void FUN_140706ee0(void* self, void* dst)
{
    FUN_140706730(self);
    FUN_140d06e20(dst, reinterpret_cast<uint8_t*>(self) + 0x10, 4, 4);
}
}   // namespace f4m_140706ee0

// @f4 0x140706f20
namespace f4m_140706f20 {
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

extern "C" void FUN_140706f20(FUN_140706be0_Object* rcx)
{
    void* obj = rcx->unk08;

    if (obj != nullptr)
    {
        FUN_140706be0_VirtualTable* vtable = (FUN_140706be0_VirtualTable*)*(void**)obj;
        void* method_ptr = vtable->unk40;
        ((void (*)(void*))method_ptr)(obj);
    }
}
}   // namespace f4m_140706f20

// @f4 0x140706f40
namespace f4m_140706f40 {
class TESForm;
class TESPackage;
class BGSPackageFlagOverrides;
class IProcedureTreeExecState;
class BGSProcessContext;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// BSTArrayBase::InsertUninitialized (not declared in the shared header yet).  src: f4decomp_symbols.json
bool FUN_141b10e10(BSTArrayBase* apBase, const BSTArrayBase::IAllocatorFunctor& arFunctor, void* apData, uint32_t auiCapacity, uint32_t auiIndex, uint32_t auiItemSize);

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct HeapAllocatorFunctor
{
    const void* const* vtable;
    BSTArrayHeapAllocator* pAllocator;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}

    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }

    T* pItem;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(this->data)[auiIndex]; }

    iterator begin() { return iterator(!this->size ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(!this->size ? 0 : static_cast<T*>(this->data) + this->size); }

    // Inserts a copy of the item before the index.
    bool InsertAt(uint32_t auiIndex, const T& arItem)
    {
        HeapAllocatorFunctor kFunctor;
        kFunctor.vtable = DAT_142c4a948;
        kFunctor.pAllocator = this;
        bool bResult = FUN_141b10e10(this, reinterpret_cast<const BSTArrayBase::IAllocatorFunctor&>(kFunctor), this->data, this->capacity, auiIndex, sizeof(T));
        kFunctor.vtable = DAT_142c496c8;
        if (bResult) {
            new (&static_cast<T*>(this->data)[auiIndex]) T(arItem);
        }
        return bResult;
    }

    // Index of the first item equal to the given one, or -1.
    template <class Key>
    uint32_t Find(const Key& arKey) const
    {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < this->size && uiFound == 0xFFFFFFFF; ++i) {
            if ((*this)[i] == arKey) {
                uiFound = i;
            }
        }
        return uiFound;
    }

    // Drops all items but keeps the block.
    void Clear()
    {
        if (this->data) {
            this->size = 0;
        }
    }

    // Removes the item at the index, keeping the order of the rest.
    void RemoveAt(uint32_t auiIndex)
    {
        if (this->size == 1) {
            Clear();
        } else {
            MoveItems(this->data, auiIndex, auiIndex + 1, this->size - auiIndex - 1, sizeof(T));
            --this->size;
        }
    }
};

template <class T>
struct ArrayQuickSortFunctor
{
    static int Compare(const T& arA, const T& arB)
    {
        if (arA > arB) {
            return 1;
        }
        if (arB > arA) {
            return -1;
        }
        return 0;
    }
};

// Index of the item in a sorted array, or of the first greater one when it is not there.
template <class T, class Functor, class Allocator>
uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const T& arItem)
{
    uint32_t uiFound = 0xFFFFFFFF;
    if (!arArray.size) {
        uiFound = 0;
    } else {
        int32_t iLow = 0;
        int32_t iHigh = arArray.size - 1;
        while (iLow <= iHigh && uiFound == 0xFFFFFFFF) {
            int32_t iMid = iLow + ((iHigh - iLow) >> 1);
            int iCompare = Functor::Compare(arItem, arArray[iMid]);
            if (iCompare < 0) {
                iHigh = iMid - 1;
            } else if (iCompare == 0) {
                uiFound = iMid;
            } else {
                iLow = iMid + 1;
            }
        }
        if (uiFound == 0xFFFFFFFF) {
            uiFound = iLow;
        }
    }
    return uiFound;
}

// Inserts the item into a sorted array and returns its index.
template <class T, class Allocator>
uint32_t SortedInsert(BSTArray<T, Allocator>& arArray, const T& arItem)
{
    uint32_t uiIndex = FindFirstGreaterEqualSorted<T, ArrayQuickSortFunctor<T> >(arArray, arItem);
    if (uiIndex != 0xFFFFFFFF) {
        arArray.InsertAt(uiIndex, arItem);
    }
    return uiIndex;
}

class ActorPackage
{
public:
    uint64_t unk00;
    TESPackage* pPackage;  // 08
};

class AIProcess
{
public:
    ActorPackage* GetActorPackageThatIsRunning();
};

class Actor
{
public:
    char pad000[0x300];
    AIProcess* currentProcess;  // 300
};

// What a procedure tree evaluates its conditions with.
struct ConditionCheckParams
{
    ConditionCheckParams();
    void InitFromForm(const TESForm* apForm);

    Actor* pActionRef;     // 00
    char pad08[0x18];
    Actor* pActor;         // 20
    void* unk28;           // 28
    char pad30[0x70 - 0x30];
};

class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& arParams) const;

    void* pHead;
};

// The data a package run shares with every procedure in its tree.
struct ProcedureContextData
{
    Actor* pActor;               // 00
    void* unk08;                 // 08
    void* unk10;                 // 10
    ActorPackage* pActorPackage; // 18
    char pad20[0x10];
    bool unk30;                  // 30
    bool unk31;                  // 31
};

class BGSProcessContext
{
public:
    BGSProcessContext(ProcedureContextData* apData, IProcedureTreeExecState* apExecState, bool abUnk12) :
        pData(apData), pExecState(apExecState), bNodeComplete(false), bNodeSucceeded(false), bUnk12(abUnk12)
    {
    }

    void SetNodeSucceeded();

    ProcedureContextData* pData;          // 00
    IProcedureTreeExecState* pExecState;  // 08
    bool bNodeComplete;                   // 10
    bool bNodeSucceeded;                  // 11
    bool bUnk12;                          // 12
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

class TESFile;

class IProcedureTreeItem
{
public:
    virtual ~IProcedureTreeItem();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Load(TESFile* apFile);
    virtual void Process(BGSProcessContext& arContext) const;
    virtual void Unk05();
    virtual void Unk06();
    virtual IProcedureTreeExecState* CreateExecState() const;
    virtual bool Unk08() const;  // passed to the child context
    virtual void Unk09();
    virtual bool Unk10(BGSProcessContext& arContext) const;

    TESCondition kConditions;  // 08
};

class BGSProcedureTreeBranch : public IProcedureTreeItem
{
public:
    BSTArray<IProcedureTreeItem*, BSTArrayHeapAllocator> children;  // 10
    bool IsFlagSet(uint32_t auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }

    uint32_t uiFlags;                                               // 28
};

class BGSProcedureTreeSimultaneousExecState : public IProcedureTreeExecState
{
public:
    // One running child: its index in the tree and its state.
    struct ChildInfo
    {
        bool operator==(uint32_t auiChildIndex) const { return uiChildIndex == auiChildIndex; }
        bool operator>(const ChildInfo& arOther) const { return uiChildIndex > arOther.uiChildIndex; }

        uint32_t uiChildIndex;
        IProcedureTreeExecState* pExecState;
    };

    BSTArray<ChildInfo, BSTArrayHeapAllocator> kChildren;  // 08
};

// Applies the child's package flag overrides to the running package (calls ActorPackage::ApplyFlagOverrides).
void FUN_140707f40(BGSProcessContext& arContext, const IProcedureTreeItem* apChild);

class BGSProcedureTreeSimultaneous : public BGSProcedureTreeBranch
{
public:
    virtual void Process(BGSProcessContext& arContext) const;

    BGSPackageFlagOverrides* pFlagOverrides;  // 30
    bool bRequireAllChildrenToComplete;       // 38
};

// src: PC_PDB_2019 0x140706f40
void BGSProcedureTreeSimultaneous::Process(BGSProcessContext& arContext) const
{
    BGSProcedureTreeSimultaneousExecState* pExecState = static_cast<BGSProcedureTreeSimultaneousExecState*>(arContext.pExecState);
    AIProcess* pProcess = arContext.pData->pActor->currentProcess;
    ActorPackage* pRunningPackage = pProcess->GetActorPackageThatIsRunning();
    TESPackage* pRunningTESPackage = pRunningPackage ? pRunningPackage->pPackage : 0;

    // Start the children whose conditions now pass and drop the ones whose conditions fail.
    if (!pExecState->kChildren.size || arContext.pData->unk31) {
        ConditionCheckParams conditionParams;
        conditionParams.pActionRef = arContext.pData->pActor;
        conditionParams.InitFromForm(reinterpret_cast<const TESForm*>(arContext.pData->pActorPackage->pPackage));
        conditionParams.pActor = arContext.pData->pActor;
        conditionParams.unk28 = arContext.pData->unk10;
        const uint32_t uiChildCount = children.size;
        for (uint32_t i = 0; i < uiChildCount; ++i) {
            IProcedureTreeItem* pChild = children[i];
            uint32_t uiInfoIndex = pExecState->kChildren.Find(i);
            if (pChild->Unk10(arContext) && pChild->kConditions.IsTrue(conditionParams)) {
                if (uiInfoIndex >= pExecState->kChildren.size) {
                    BGSProcedureTreeSimultaneousExecState::ChildInfo info;
                    info.uiChildIndex = i;
                    info.pExecState = pChild->CreateExecState();
                    SortedInsert(pExecState->kChildren, info);
                }
            } else if (uiInfoIndex < pExecState->kChildren.size) {
                pExecState->kChildren.RemoveAt(uiInfoIndex);
            }
        }
    }

    // Run the started children until enough of them complete or the package changes.
    int32_t iRemaining = pExecState->kChildren.size;
    if (!IsFlagSet(1)) {
        iRemaining = iRemaining > 0;
    }
    const bool bApplyOverrides = arContext.pData->unk31;
    for (BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::iterator it = pExecState->kChildren.begin(), itEnd = pExecState->kChildren.end(); it != itEnd; ++it) {
        BGSProcedureTreeSimultaneousExecState::ChildInfo info = *it;
        IProcedureTreeItem* pChild = children[info.uiChildIndex];
        BGSProcessContext childContext(arContext.pData, info.pExecState, pChild->Unk08());
        if (bApplyOverrides) {
            FUN_140707f40(arContext, pChild);
        }
        pChild->Process(childContext);
        if (childContext.bNodeComplete) {
            --iRemaining;
        }
        ActorPackage* pPackage = arContext.pData->pActor->currentProcess->GetActorPackageThatIsRunning();
        TESPackage* pTESPackage = pPackage ? pPackage->pPackage : 0;
        if (pPackage != pRunningPackage || pTESPackage != pRunningTESPackage) {
            break;
        }
        if (iRemaining <= 0) {
            break;
        }
    }
    if (iRemaining <= 0) {
        arContext.SetNodeSucceeded();
    }
}
}   // namespace f4m_140706f40
