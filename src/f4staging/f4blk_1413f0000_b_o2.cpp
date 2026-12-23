// src/f4staging/f4blk_1413f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include <type_traits>

// @f4 0x1413fb050
namespace f4m_1413fb050 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413fb050(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413fb050

// @f4 0x1413fb170
namespace f4m_1413fb170 {
struct ScriptObjectRef_1413fb170 {
    void* obj;
};

struct HandlePolicy_1413fb170 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_1413fb170* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_1413fb170* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_1413fb170(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x8)
void* UnpackScriptForm_1413fb170(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1413fb170(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x8u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x8u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413fb170

// @f4 0x1413fb230
namespace f4m_1413fb230 {
struct ScriptObjectRef_1413fb230 {
    void* obj;
};

struct HandlePolicy_1413fb230 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_1413fb230* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_1413fb230* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_1413fb230(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x23)
void* UnpackScriptForm_1413fb230(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1413fb230(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x23u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x23u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413fb230

// @f4 0x1413fb2f0
namespace f4m_1413fb2f0 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_1413fb170(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_1413fb2f0(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_1413fb170(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_1413fb2f0

// @f4 0x1413fb330
namespace f4m_1413fb330 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413fb330(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413fb330

// @f4 0x1413fb340
namespace f4m_1413fb340 {
class NiObject {
public:
    bool FUN_1413fb340();

    void* vtable;
};

bool NiObject::FUN_1413fb340()
{
    return vtable != 0;
}
}   // namespace f4m_1413fb340

// @f4 0x1413fb350
namespace f4m_1413fb350 {
class BGSComponent;
class TESObjectMISC;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSComponent* FUN_1413fb170(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool FUN_1413fb0b0(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectMISC, unsigned int, BGSComponent*>::Callback callback, BGSComponent* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_1413fb170(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_1413fb0b0(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESObjectMISC, unsigned int, BGSComponent*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413fb350

// @f4 0x1413fb3f0
namespace f4m_1413fb3f0 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1413fb3f0(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 8, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1413fb3f0

// @f4 0x1413fb470
namespace f4m_1413fb470 {
struct ScriptValue;
struct ScriptObject;
struct ScriptObjectType;
struct ScriptRegistry;

struct ScriptRegistryDispatch
{
    void (*destroy)(ScriptRegistry*);
    bool (*hasType)(ScriptRegistry*, uint32_t type, ScriptObjectType* objectType);
};

struct ScriptRegistry
{
    const ScriptRegistryDispatch* dispatch;
};

extern ScriptRegistry* DAT_14671e578;
uint32_t FUN_1404de1a0(const ScriptValue* value);
ScriptObject* const* FUN_1426ef0f0(const ScriptValue* value);
ScriptObjectType* FUN_1426ec110(ScriptObject* object);

inline bool IsObject(const ScriptValue* value)
{
    return FUN_1404de1a0(value) == 1 ? true : false;
}

bool FUN_1413fb470(const ScriptValue* value)
{
    const bool isObject = IsObject(value);
    if (!isObject)
        return isObject;

    ScriptObject* object = *FUN_1426ef0f0(value);
    if (object)
    {
        const ScriptRegistryDispatch* dispatch = DAT_14671e578->dispatch;
        ScriptObjectType* type = FUN_1426ec110(object);
        if (dispatch->hasType(DAT_14671e578, 8, type))
            return true;
    }
    return false;
}
}   // namespace f4m_1413fb470

// @f4 0x1413fb4d0
namespace f4m_1413fb4d0 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413fb4d0_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413fb4d0_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413fb4d0(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x23, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413fb4d0

// @f4 0x1413fb5d0
namespace f4m_1413fb5d0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413fb5d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413fb5d0

// @f4 0x1413fb620
namespace f4m_1413fb620 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413fb620(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413fb620

// @f4 0x1413fb6b0
namespace f4m_1413fb6b0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1413fb6b0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1413fb6b0

// @f4 0x1413fb6e0
namespace f4m_1413fb6e0 {
// Appends one element to a BSTArray-like container. src: callee's use of BSTArrayBase::AddUninitialized
void FUN_1400115b0(void* array, const void* element);

// Appends an element to the container held by the wrapper. src: reasoned name
uint32_t ScrapArrayOwnerAppend(void** owner, const void* element)
{
    FUN_1400115b0(*owner, element);
    return true;
}
}   // namespace f4m_1413fb6e0

// @f4 0x1413fb700
namespace f4m_1413fb700 {
struct Inventory;
struct ScriptVM;

struct Form {};
struct ObjectReference : Form {};

Inventory* FUN_1404011f0(ObjectReference* reference);
bool FUN_140400080(ObjectReference* reference, int32_t* count, Form* item, bool countOptions);
void FUN_141359110(Form* form, const char* message, ScriptVM* vm, uint32_t stackId, uint32_t severity);

int32_t FUN_1413fb700(ObjectReference* container, Form* item, bool countOptions,
                    ScriptVM* vm, uint32_t stackId)
{
    int32_t count = 0;
    if (!FUN_1404011f0(container))
        FUN_141359110(container, "is not a container", vm, stackId, 2);
    else if (!FUN_140400080(container, &count, item, countOptions))
        FUN_141359110(item, "is not a valid inventory item", vm, stackId, 2);
    return count;
}
}   // namespace f4m_1413fb700

// @f4 0x1413fb7a0
namespace f4m_1413fb7a0 {
uint8_t FUN_1403f4da0();
char* FUN_140411410(char*, uint64_t*);
void FUN_140d241c0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1413fb7a0(char* arg0)
{
    uint64_t out1;
    if (arg0 != 0) {
        uint8_t result1 = FUN_1403f4da0();
        if (result1 == 0) {
            char* result2 = FUN_140411410(arg0, &out1);
            FUN_140d241c0(result2);
        }
    }
}
}   // namespace f4m_1413fb7a0

// @f4 0x1413fb7e0
namespace f4m_1413fb7e0 {
class TESContainer {
public:
    void FUN_14141d560(const void* visitor);
};
class TESObjectCELL;
struct LOADED_REF_DATA;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;

namespace BGSInventoryListEvent {
    struct Event;
}

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}

// src: PC_PDB_2019 and the inventory traversal
class ExtraDataList {
public:
    void GetUniqueID(unsigned short& uniqueID, unsigned int& baseID) const throw();  // Q14: The lookup runs without an exception frame.
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return ptr; }

private:
    T* ptr;
};

// src: PC_PDB_2019 iterator return type
namespace BSContainer {
    enum ForEachResult {
        kContinue,
        kStop
    };
}

// src: PC_PDB_2019 iterator type
template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* position) : position(position) {}

    const T& operator*() const { return *position; }
    bool operator!=(const BSTArrayConstIterator& other) const { return position != other.position; }

    BSTArrayConstIterator& operator++() {
        ++position;
        return *this;
    }

private:
    const T* position;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(data));
    }

    BSTArrayConstIterator<T> end() const {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(data) + size);
    }

    template <class Visitor>
    void ForEach(const Visitor& visit) const {
        for (const T& item : *this) {
            if (visit(item) == BSContainer::kStop) {
                break;
            }
        }
    }
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource {
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    BSSpinLock lock;
    bool notifying;
};

class BSHandleRefObject : public NiRefObject {};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    unsigned int owningThread;
    unsigned int lockCount;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BGSInventoryItem {
public:
    class Stack : public NiRefObject {
    public:
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtraData;
    };

    static BGSInventoryItem& GetScratchItem();

    template <class Visitor>
    void ForEachStack(const Visitor& visit) const {
        const Stack* stack = spStackData.get();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (result == BSContainer::kContinue) {
            if (!stack) {
                break;
            }
            result = visit(*stack);
            stack = stack->spNextStack.get();
        }
    }

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    BSTArray<BGSInventoryItem> items;
    float cachedWeight;
    unsigned int ownerHandle;
    mutable BSReadWriteLock rwLock;

    template <class Visitor>
    void ForEach(const Visitor& visit) const {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(rwLock);
        items.ForEach(visit);
    }
};

// src: PC_PDB_2019 layout
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    std::aligned_storage<48, 8>::type data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;

    TESContainer* FUN_1404011f0() const;

    template <class Visitor>
    void ForEachInventoryItem(const Visitor& visit) const {
        if (BGSInventoryList* inventory = pInventoryList) {
            inventory->ForEach(visit);
        } else if (TESContainer* container = FUN_1404011f0()) {
            struct ContainerObjectSearch {
                BGSInventoryItem& scratchItem;
                const Visitor& search;
            };
            const ContainerObjectSearch fallback = {BGSInventoryItem::GetScratchItem(), visit};
            container->FUN_14141d560(&fallback);
        }
    }
};

namespace GameScript {
namespace {

// src: reasoned from the unique ID search
struct InventoryObjectSearch {
    unsigned short uniqueID;
    TESBoundObject*& object;
    unsigned int& stackID;
    bool& found;

    InventoryObjectSearch(unsigned short uniqueID, TESBoundObject*& object, unsigned int& stackID, bool& found)
        : uniqueID(uniqueID), object(object), stackID(stackID), found(found) {}

    struct StackSearch {
        unsigned short targetID;
        bool& matched;
        unsigned int& index;

        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) const {
            const ExtraDataList* extraData = stack.spExtraData.get();
            unsigned short stackUniqueID = 0;
            unsigned int baseID = 0;
            extraData->GetUniqueID(stackUniqueID, baseID);
            if (stackUniqueID == targetID) {
                matched = true;
            } else {
                ++index;
            }
            return matched ? BSContainer::kStop : BSContainer::kContinue;
        }
    };

    BSContainer::ForEachResult operator()(const BGSInventoryItem& item) const {
        unsigned int stackIDInItem = 0;
        const StackSearch visit = {uniqueID, found, stackIDInItem};
        item.ForEachStack(visit);
        if (found) {
            object = item.pObject;
            stackID = stackIDInItem;
        }
        return object ? BSContainer::kStop : BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1413fb7e0
bool FindInventoryObj(const TESObjectREFR& arContainer, unsigned short ausUniqueID,
                      TESBoundObject*& arpBoundObj, unsigned int& aruiStackID) {
    bool bretVal = false;
    arContainer.ForEachInventoryItem(InventoryObjectSearch(ausUniqueID, arpBoundObj, aruiStackID, bretVal));
    return bretVal;
}

}  // namespace
}  // namespace GameScript
}   // namespace f4m_1413fb7e0

// @f4 0x1413fb990
namespace f4m_1413fb990 {
class ExtraDataList
{
public:
    void GetUniqueID(uint16_t& id, uint32_t& flags) const;
};

struct UniqueId { uint16_t id; uint32_t flags; };

struct Node
{
    char pad00[0x10];
    Node* next;             // 0x10
    ExtraDataList* extra;   // 0x18
};

struct Container
{
    void* first;            // 0x00
    Node* head;             // 0x08
};

struct FindFunctor
{
    int FUN_1413fb990(Container* container);

    uint16_t id;            // 0x00
    void** outFirst;        // 0x08
    int* outIndex;          // 0x10
    bool* found;            // 0x18
};

int FindFunctor::FUN_1413fb990(Container* container)
{
    uint16_t wanted = id;
    bool* flag = found;
    int index = 0;
    Node* node = container->head;
    do
    {
        if (!node)
            break;
        ExtraDataList* extra = node->extra;
        uint16_t uid = 0;
        uint32_t flags = 0;
        extra->GetUniqueID(uid, flags);
        if (uid == wanted)
            *flag = true;
        else
            ++index;
        node = node->next;
    } while (!*flag);
    if (*found)
    {
        *outFirst = container->first;
        *outIndex = index;
    }
    return *outFirst == 0;
}
}   // namespace f4m_1413fb990

// @f4 0x1413fba60
namespace f4m_1413fba60 {
void FUN_140097c20(char*, uint16_t*, uint32_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1413fba60(char* arg0, char* arg1)
{
    uint16_t out1;
    uint32_t out2;
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x18));
    out1 = 0;
    out2 = 0;
    FUN_140097c20(value1, &out1, &out2);
    uint16_t value3 = *reinterpret_cast<uint16_t*>(arg0);
    uint16_t value4 = out1;
    if (value4 == value3) {
        char* value6 = *reinterpret_cast<char**>((arg0 + 0x10));
        *reinterpret_cast<uint8_t*>(value6) = 1;
    } else {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        *reinterpret_cast<uint32_t*>(value5) += 1;
    }
    char* value8 = *reinterpret_cast<char**>((arg0 + 0x10));
    uint8_t value9 = *reinterpret_cast<uint8_t*>(value8);
    bool value10 = value9 == 0;
    return value10;
}
}   // namespace f4m_1413fba60

// @f4 0x1413fbf20
namespace f4m_1413fbf20 {
void FUN_14015c940(char*, char*, uint32_t, uint32_t, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1413fbf20(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg1);
        uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg1))[46](arg1);
        if (result2 != 0) {
            char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
            uint32_t value4 = *reinterpret_cast<uint32_t*>(value3);
            char* value5 = *reinterpret_cast<char**>(arg0);
            FUN_14015c940(value5, arg1, value4, 0, 0, 0);
        }
    }
    return 1;
}
}   // namespace f4m_1413fbf20

// @f4 0x1413fbf90
namespace f4m_1413fbf90 {
struct FUN_1413fbf90_A;
struct FUN_1413fbf90_B;
bool FUN_140ca6d90(FUN_1413fbf90_A* a, FUN_1413fbf90_B* b);

// Reasoned: predicate; true when the two do not match.
int32_t FUN_1413fbf90(FUN_1413fbf90_A*** a, FUN_1413fbf90_B** b)
{
    return !FUN_140ca6d90(**a, *b);
}
}   // namespace f4m_1413fbf90
