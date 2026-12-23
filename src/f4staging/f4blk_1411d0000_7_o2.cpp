// src/f4staging/f4blk_1411d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "BSTArray.h"

// @f4 0x1411d7030
namespace f4m_1411d7030 {
// FUN_1411d7030: a filter's test of an object: true when both FUN_1410bf200 and FUN_1410c3b60 accept it (both are
// always asked). The filter's own fields are not used. The filter and the object are private stand-ins in own words.

struct TestedObject;

bool FUN_1410bf200(TestedObject* object);
bool FUN_1410c3b60(TestedObject* object);

struct ObjectFilter
{
    bool FUN_1411d7030(TestedObject* object);
};

bool ObjectFilter::FUN_1411d7030(TestedObject* object)
{
    bool accepted = FUN_1410bf200(object);
    if (!FUN_1410c3b60(object))
        accepted = false;
    return accepted;
}
}   // namespace f4m_1411d7030

// @f4 0x1411d7070
namespace f4m_1411d7070 {
class CombatBehaviorAttackFromCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1411d7070(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1411d7070

// @f4 0x1411d7080
namespace f4m_1411d7080 {
class CombatBehaviorBlindFireFromCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1411d7080(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1411d7080

// @f4 0x1411d7090
namespace f4m_1411d7090 {
class CombatBehaviorChangeCoverDirection;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1411d7090(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1411d7090

// @f4 0x1411d70a0
namespace f4m_1411d70a0 {
class CombatBehaviorChangeCoverPosition;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1411d70a0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1411d70a0

// @f4 0x1411d70b0
namespace f4m_1411d70b0 {
class CombatBehaviorChangeCoverStance;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1411d70b0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1411d70b0

// @f4 0x1411d70c0
namespace f4m_1411d70c0 {
class CombatBehaviorCoverAdvance;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1411d70c0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1411d70c0

// @f4 0x1411d70d0
namespace f4m_1411d70d0 {
class CombatBehaviorCoverFlank;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1411d70d0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1411d70d0

// @f4 0x1411d70e0
namespace f4m_1411d70e0 {
class CombatBehaviorCoverPairedRush;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1411d70e0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1411d70e0

// @f4 0x1411d70f0
namespace f4m_1411d70f0 {
class CombatBehaviorCoverRush;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1411d70f0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1411d70f0

// @f4 0x1411d7100
namespace f4m_1411d7100 {
class CombatBehaviorFindCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1411d7100(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1411d7100

// @f4 0x1411d7110
namespace f4m_1411d7110 {
class CombatBehaviorIgnoreFailure;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf210(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool FUN_1411d7110(CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf210(thread);
}
}   // namespace f4m_1411d7110

// @f4 0x1411d7120
namespace f4m_1411d7120 {
class CombatBehaviorLoop;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf200(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is above 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is above 0.
bool FUN_1411d7120(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf200(thread);
}
}   // namespace f4m_1411d7120

// @f4 0x1411d7130
namespace f4m_1411d7130 {
class CombatBehaviorWaitBehindCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1411d7130(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1411d7130

// @f4 0x1411d7140
namespace f4m_1411d7140 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1411d7140(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1411d7140

// @f4 0x1411d7160
namespace f4m_1411d7160 {
void FUN_141b45660();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &FUN_141b45660;
}

bool FUN_1411d7160(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace f4m_1411d7160

// @f4 0x1411d71a0
namespace f4m_1411d71a0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1411d71a0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1411d71a0

// @f4 0x1411d71b0
namespace f4m_1411d71b0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1411d71b0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1411d71b0

// @f4 0x1411d7200
namespace f4m_1411d7200 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1411d7200(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1411d7200

// @f4 0x1411d7250
namespace f4m_1411d7250 {
extern "C" void FUN_14115e800(void* self);
extern "C" void FUN_1402f7bf0(void* result, void* src);

struct Cls_1411d7250 {
    uint8_t unk00[0x20];
    void* ptr20;
};

struct Ref_1411d7250 {
    void** vtable;
    volatile long refCount;
};

extern "C" Cls_1411d7250* FUN_1411d7250(Cls_1411d7250* self, uint8_t* src)
{
    FUN_14115e800(self);
    void* result[2];
    FUN_1402f7bf0(result, src + 0x10);
    Ref_1411d7250* ref = static_cast<Ref_1411d7250*>(result[1]);
    self->ptr20 = result[0];
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vt = ref->vtable;
            typedef void (*Fn)(Ref_1411d7250*, int);
            reinterpret_cast<Fn>(vt[0])(ref, 1);
        }
    }
    return self;
}
}   // namespace f4m_1411d7250

// @f4 0x1411d7400
namespace f4m_1411d7400 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (Actor: its BSHandleRefObject at 0x20)
class Actor
{
public:
    bool IsStartingAction() throw();
    bool IsMovementAnimationDriven() const throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

extern const BSPointerHandle<Actor> DAT_1438cce04;   // the invalid actor handle

// A combat actor given either directly or by its handle (the handle only when there is no pointer).
struct CombatTargetPtrProxy
{
    CombatTargetPtrProxy(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? DAT_1438cce04 : ahActor) {}

    Actor* pActor;
    BSPointerHandle<Actor> hActor;
};

// The actor of a proxy, held for the scope.
class CombatTargetPtr
{
public:
    explicit CombatTargetPtr(const CombatTargetPtrProxy& arProxy)
    {
        if (arProxy.hActor.kHandle.uiBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.hActor, spActor);
            pActor = spActor;
        }
        else
            pActor = arProxy.pActor;
    }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatController: the attacker handle at 0x68, the cached attacker at 0x178)
class CombatController
{
public:
    CombatTargetPtrProxy GetAttacker() const { return CombatTargetPtrProxy(pCachedAttacker, hAttacker); }

    char cControllerData[0x68];
    BSPointerHandle<Actor> hAttacker;       // 0x68
    char cControllerData2[0x178 - 0x6c];
    Actor* pCachedAttacker;                 // 0x178
};

// src: PC_PDB_2019 (the behavior tree's current context; its controller at 0x68)
struct CombatBehaviorTreeContext
{
    char cData[0x68];
    CombatController* pController;          // 0x68
};

// src: PC_PDB_2019 (CombatBehaviorThread: the tree context at 0x158)
struct CombatBehaviorThread
{
    char cData[0x158];
    CombatBehaviorTreeContext* pContext;    // 0x158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;   // the thread's current combat behavior thread

class AlchemyItem;

// src: PC_PDB_2019 (CombatBehaviorContextUsePotion, 40 bytes: pPotion at 0x20)
class CombatBehaviorContextUsePotion
{
public:
    bool CheckUsePotion() const;

    char cContextData[0x20];
    AlchemyItem* pPotion;   // 0x20
};

// Whether the actor can drink a potion now: not starting an action and not driven by its movement animation.
// src: PC_PDB_2019 0x1411d7400
bool CombatBehaviorContextUsePotion::CheckUsePotion() const
{
    CombatTargetPtr spattacker(DAT_146a8c8f0->pContext->pController->GetAttacker());
    return !spattacker->IsStartingAction() && !spattacker->IsMovementAnimationDriven();
}
}   // namespace f4m_1411d7400

// @f4 0x1411d74e0
namespace f4m_1411d74e0 {
struct Object;

struct Object
{
	char pad00[0x20];
	unsigned __int64 u20;
};

void FUN_14115f890();
void FUN_140d09aa0(unsigned __int64, unsigned __int64, unsigned int);

void FUN_1411d74e0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14115f890();
	FUN_140d09aa0(auiArg1, apThis->u20, 0);
}
}   // namespace f4m_1411d74e0

// @f4 0x1411d7520
namespace f4m_1411d7520 {
// The object whose +0x20 slot receives the cast form.  src: reasoned name
struct Owner {
    char pad00[0x20];
    void* item;          // +0x20
};

// RTTI descriptors for the cast.  src: RTTI
extern "C" char DAT_1436cec70[];   // AlchemyItem
extern "C" char DAT_1436cb140[];   // TESForm

extern "C" void FUN_14115f910(Owner* self);
extern "C" void FUN_140d06bc0(void* reader, uint32_t* id);
extern "C" void* FUN_140152c90(uint32_t id);
extern "C" void* FUN_142936c62(void* object, int32_t offset, void* sourceType, void* targetType, int32_t isReference);

// Reads the form id, resolves it and stores the alchemy item cast.
// src: RTTI
void FUN_1411d7520(Owner* self, void* reader)
{
    FUN_14115f910(self);

    uint32_t id = 0;
    FUN_140d06bc0(reader, &id);
    void* form = FUN_140152c90(id);
    void* item = FUN_142936c62(form, 0, DAT_1436cb140, DAT_1436cec70, 0);

    self->item = item;
}
}   // namespace f4m_1411d7520

// @f4 0x1411d7590
namespace f4m_1411d7590 {
// One frame of a behaviour thread's stack: where the frame's context lives in the stack buffer.
struct CombatBehaviorStackFrame {
    void* node;
    uint32_t contextOffset;
};

// The stack of a behaviour thread: a byte buffer for the contexts and the frames, kept inline while they fit.
struct CombatBehaviorStack {
    char* buffer;
    uint64_t bufferSize;
    uint32_t frameCapacity;
    uint32_t frameCount;

    CombatBehaviorStackFrame* GetFrames()
    {
        return (frameCapacity & 0x80000000) ? reinterpret_cast<CombatBehaviorStackFrame*>(&frames) : frames;
    }

    CombatBehaviorStackFrame* frames;
};

struct CombatBehaviorThread {
    void SetFailed(bool failed);
    void Ascend();

    char unknown000[0x128];
    CombatBehaviorStack* stack;
    uint32_t frameIndex;

    void* GetContext()
    {
        return stack->buffer + stack->GetFrames()[frameIndex].contextOffset;
    }
};

// The thread the behaviour tree is running on this thread.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorContextUsePotion {
public:
    bool CheckUsePotion() const;
    bool UsePotion() const;
};

template <class Context>
class CombatBehaviorContextAction {
public:
    static Context* GetContext() { return static_cast<Context*>(DAT_146a8c8f0->GetContext()); }
};

class CombatBehaviorUsePotion : public CombatBehaviorContextAction<CombatBehaviorContextUsePotion> {
public:
    void Enter();
};

// src: PC_PDB_2019 0x1411d7590
void CombatBehaviorUsePotion::Enter()
{
    bool used = false;
    CombatBehaviorContextUsePotion* context = GetContext();
    if (context->CheckUsePotion() && context->UsePotion())
        used = true;
    CombatBehaviorThread* thread = DAT_146a8c8f0;
    thread->SetFailed(!used);
    thread->Ascend();
}
}   // namespace f4m_1411d7590

// @f4 0x1411d7650
namespace f4m_1411d7650 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1411d7650(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1411d7650

// @f4 0x1411d7680
namespace f4m_1411d7680 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1411d7680(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1411d7680

// @f4 0x1411d76a0
namespace f4m_1411d76a0 {
struct BehaviorTree;
struct MemoryManager;
struct FixedString { const char* text; };
struct TreeNode {
    const void* dispatch;
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
struct TreeBranch : BSTArrayHeapAllocator, BSTArrayBase {
    void Release();
};
void FUN_141b11250(BSTArrayHeapAllocator*);
void FUN_141b10fc0(BSTArrayBase*);
inline void TreeBranch::Release() {
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int32_t*);
void* FUN_141b0efd0(MemoryManager*, size_t, uint32_t, bool);
void FUN_1410cb900(TreeNode*);
TreeBranch* FUN_1410c95a0(TreeBranch*, const char*, TreeNode*);
TreeBranch* FUN_1410c9430(TreeBranch*, TreeBranch*);
TreeBranch* FUN_1410c94c0(TreeBranch*, TreeBranch*);
TreeNode* FUN_1410c94f0(TreeBranch*);
void FUN_1410cb9e0(TreeNode*, TreeNode*);
void FUN_1410c96b0(BehaviorTree*, TreeNode*);
FixedString* FUN_141b41d40(FixedString*, const char*);
void FUN_141b41fc0(FixedString*, const FixedString*);
void FUN_141b41e60(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<T*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(T), 0, false));
}


struct IdleNode : TreeNode { float duration; };
struct EquipContext;
struct InventoryItem;
struct ContextNode : TreeNode { const InventoryItem* (*item)(EquipContext*); };
const InventoryItem* FUN_14088d8b0(EquipContext*);
extern float DAT_1437222b0;
extern const char DAT_142d0b948;
extern const char DAT_142d79888;
extern const char DAT_142d0ad98;
extern const char DAT_142d0acd8;
extern const char DAT_142d0ac18;
extern const char DAT_142d797c8;

void FUN_1411d76a0(BehaviorTree* tree)
{
    float waitDuration = DAT_1437222b0;
    IdleNode* idle;
    if (IdleNode* storage = AllocateNode<IdleNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0b948;
        storage->duration = 0.25f;
        idle = storage;
    } else {
        idle = 0;
    }
    IdleNode* wait;
    if (IdleNode* storage = AllocateNode<IdleNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0b948;
        storage->duration = waitDuration;
        wait = storage;
    } else {
        wait = 0;
    }
    TreeNode* usePotion;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d79888;
        usePotion = storage;
    } else {
        usePotion = 0;
    }
    TreeNode* sequence;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0ad98;
        sequence = storage;
    } else {
        sequence = 0;
    }
    TreeNode* selector;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0acd8;
        selector = storage;
    } else {
        selector = 0;
    }
    TreeNode* repeat;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0ac18;
        repeat = storage;
    } else {
        repeat = 0;
    }
    ContextNode* context;
    if (ContextNode* storage = AllocateNode<ContextNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d797c8;
        storage->item = FUN_14088d8b0;
        context = storage;
    } else {
        context = 0;
    }
    TreeBranch idleBranch;
    TreeBranch* idleResult = FUN_1410c95a0(&idleBranch, "Use Potion Idle", idle);
    TreeBranch waitBranch;
    TreeBranch* waitResult = FUN_1410c95a0(&waitBranch, "Use Potion Wait", wait);
    TreeBranch usePotionBranch;
    TreeBranch* usePotionResult = FUN_1410c95a0(&usePotionBranch, "Use Potion", usePotion);
    TreeBranch* children1 = FUN_1410c9430(usePotionResult, waitResult);
    TreeBranch sequenceBranch;
    TreeBranch* sequenceResult = FUN_1410c95a0(&sequenceBranch, "Use Potion Sequence", sequence);
    TreeBranch* subtree2 = FUN_1410c94c0(sequenceResult, children1);
    TreeBranch* children3 = FUN_1410c9430(subtree2, idleResult);
    TreeBranch selectorBranch;
    TreeBranch* selectorResult = FUN_1410c95a0(&selectorBranch, "Use Potion Selector", selector);
    TreeBranch* subtree4 = FUN_1410c94c0(selectorResult, children3);
    TreeBranch repeatBranch;
    TreeBranch* repeatResult = FUN_1410c95a0(&repeatBranch, "Use Potion Repeat", repeat);
    TreeBranch* subtree5 = FUN_1410c94c0(repeatResult, subtree4);
    TreeBranch contextBranch;
    TreeBranch* contextResult = FUN_1410c95a0(&contextBranch, "Use Potion Context", context);
    TreeBranch* subtree6 = FUN_1410c94c0(contextResult, subtree5);
    TreeNode* root = FUN_1410c94f0(subtree6);
    FUN_1410c96b0(tree, root);
    contextBranch.Release();
    repeatBranch.Release();
    selectorBranch.Release();
    sequenceBranch.Release();
    usePotionBranch.Release();
    waitBranch.Release();
    idleBranch.Release();
}
}   // namespace f4m_1411d76a0

// @f4 0x1411d7b50
namespace f4m_1411d7b50 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1411d7b50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411d7b50

// @f4 0x1411d7bd0
namespace f4m_1411d7bd0 {
struct Manager_1411d7bd0
{
    uint8_t unk000[0x200];
    uint8_t queue[1]; // 0x200
};

extern Manager_1411d7bd0* DAT_1438ccfd0;

void FUN_140006a20(void* queue, void* item, uint32_t id);

struct Visitor_1411d7bd0
{
    bool FUN_1411d7bd0(void* const& item);

    uint32_t id; // 0x00
};

// Queues the item under this visitor's id, when there is one; always asks to continue.
bool Visitor_1411d7bd0::FUN_1411d7bd0(void* const& item)
{
    if (item)
    {
        FUN_140006a20(DAT_1438ccfd0->queue, item, id);
    }
    return false;
}
}   // namespace f4m_1411d7bd0

// @f4 0x1411d7c50
namespace f4m_1411d7c50 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1411d7c50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411d7c50

// @f4 0x1411d7ce0
namespace f4m_1411d7ce0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1411d7ce0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1411d7ce0

// @f4 0x1411d7d00
namespace f4m_1411d7d00 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1411d7d00(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1411d7d00

// @f4 0x1411d7d50
namespace f4m_1411d7d50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1411d7d50(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1411d7d50

// @f4 0x1411d7da0
namespace f4m_1411d7da0 {
struct FormRecord
{
    void* dispatch;
    uint32_t formId;
    volatile uint32_t stateFlags;
};

struct FormUpdates;
struct FormRegistry
{
    unsigned char registryState[0x100];

    FormUpdates* GetUpdates()
    {
        return reinterpret_cast<FormUpdates*>(this + 1);
    }
};
struct FormEvent
{
    FormRecord* form;
};

extern FormRegistry* DAT_1438ccfd0;
void FUN_1400041b0(FormUpdates* updates, FormRecord* form);

inline void ProcessFormState(FormRecord* form, FormRegistry* registry)
{
    const uint32_t state = form->stateFlags & 0x70000000u;
    if (state == 0x10000000u || state == 0x20000000u)
    {
        FUN_1400041b0(registry->GetUpdates(), form);
        (void)form->stateFlags;
    }
}

bool FUN_1411d7da0(const FormEvent& event)
{
    ProcessFormState(event.form, DAT_1438ccfd0);
    return true;
}
}   // namespace f4m_1411d7da0

// @f4 0x1411d7e20
namespace f4m_1411d7e20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1411d7e20(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1411d7e20

// @f4 0x1411d7e70
namespace f4m_1411d7e70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1411d7e70(ManagedObject* const& object)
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
}   // namespace f4m_1411d7e70

// @f4 0x1411d7ef0
namespace f4m_1411d7ef0 {
struct EntryFilter1411d7ef0 { const uint8_t* acceptedType; void** receiver; };
void FUN_140011500(void* receiver, const void* const* entry);

int FUN_1411d7ef0(const EntryFilter1411d7ef0* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        FUN_140011500(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_1411d7ef0

// @f4 0x1411d7f30
namespace f4m_1411d7f30 {
void FUN_1400115b0(void* apArg1);

int FUN_1411d7f30(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1411d7f30

// @f4 0x1411d7f70
namespace f4m_1411d7f70 {
struct Form_1411d7f70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1411d7f70
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_1411d7f70** form);

struct Functor_1411d7f70
{
    const uint8_t* formType;
    Collector_1411d7f70** collector;

    uint32_t operator()(Form_1411d7f70** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_1411d7f70(Functor_1411d7f70* self, Form_1411d7f70** form)
{
    return (*self)(form);
}
}   // namespace f4m_1411d7f70
