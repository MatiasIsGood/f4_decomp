// src/f4staging/f4blk_1410f0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include <type_traits>

// @f4 0x1410f7010
namespace f4m_1410f7010 {
void FUN_140e8f060(void* apThis, void* apArg);

void FUN_1410f7010(void* apThis, char* apStack, void* apArg)
{
	char* pValue = *reinterpret_cast<char**>(apStack) + *reinterpret_cast<unsigned int*>(apStack + 0x120);
	FUN_140e8f060(pValue, apArg);
	FUN_140e8f060(pValue + 8, apArg);
}
}   // namespace f4m_1410f7010

// @f4 0x1410f7050
namespace f4m_1410f7050 {
void FUN_140e8f060(void* apThis, void* apArg);

void FUN_1410f7050(void* apThis, char* apStack, void* apArg)
{
	char* pValue = *reinterpret_cast<char**>(apStack) + *reinterpret_cast<unsigned int*>(apStack + 0x120);
	FUN_140e8f060(pValue, apArg);
	FUN_140e8f060(pValue + 8, apArg);
}
}   // namespace f4m_1410f7050

// @f4 0x1410f7090
namespace f4m_1410f7090 {
// Does nothing (an empty override or callback).
void FUN_1410f7090()
{
}
}   // namespace f4m_1410f7090

// @f4 0x1410f70a0
namespace f4m_1410f70a0 {
// Does nothing (an empty override or callback).
void FUN_1410f70a0()
{
}
}   // namespace f4m_1410f70a0

// @f4 0x1410f70b0
namespace f4m_1410f70b0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f70b0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410f2e50(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f70b0 {
    void FUN_1410f70b0(BehaviorThread1410f70b0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f70b0::FUN_1410f70b0(BehaviorThread1410f70b0* thread)
{
    FUN_1410f2e50(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f70b0

// @f4 0x1410f70c0
namespace f4m_1410f70c0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f70c0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410f2840(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f70c0 {
    void FUN_1410f70c0(BehaviorThread1410f70c0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f70c0::FUN_1410f70c0(BehaviorThread1410f70c0* thread)
{
    FUN_1410f2840(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f70c0

// @f4 0x1410f70d0
namespace f4m_1410f70d0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f70d0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410f1ea0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f70d0 {
    void FUN_1410f70d0(BehaviorThread1410f70d0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f70d0::FUN_1410f70d0(BehaviorThread1410f70d0* thread)
{
    FUN_1410f1ea0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f70d0

// @f4 0x1410f70e0
namespace f4m_1410f70e0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f70e0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410f22e0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f70e0 {
    void FUN_1410f70e0(BehaviorThread1410f70e0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f70e0::FUN_1410f70e0(BehaviorThread1410f70e0* thread)
{
    FUN_1410f22e0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f70e0

// @f4 0x1410f70f0
namespace f4m_1410f70f0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f70f0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410f3110(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f70f0 {
    void FUN_1410f70f0(BehaviorThread1410f70f0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f70f0::FUN_1410f70f0(BehaviorThread1410f70f0* thread)
{
    FUN_1410f3110(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f70f0

// @f4 0x1410f7100
namespace f4m_1410f7100 {
extern __declspec(thread) void* volatile DAT_146a8c8f0;
void CreateContextNode_Block_SyncThreadSlot() { DAT_146a8c8f0 = DAT_146a8c8f0; }
}   // namespace f4m_1410f7100

// @f4 0x1410f7130
namespace f4m_1410f7130 {
// FUN_1410f7130: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool FUN_1410f7130(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_1410f7130

// @f4 0x1410f7140
namespace f4m_1410f7140 {
// FUN_1410f7140: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool FUN_1410f7140(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_1410f7140

// @f4 0x1410f7150
namespace f4m_1410f7150 {
class CombatBehaviorBash;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1410f7150(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1410f7150

// @f4 0x1410f7160
namespace f4m_1410f7160 {
class CombatBehaviorBlock;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf210(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool FUN_1410f7160(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf210(thread);
}
}   // namespace f4m_1410f7160

// @f4 0x1410f7170
namespace f4m_1410f7170 {
class CombatBehaviorBlockAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf210(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool FUN_1410f7170(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf210(thread);
}
}   // namespace f4m_1410f7170

// @f4 0x1410f7180
namespace f4m_1410f7180 {
class CombatBehaviorBlockThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1410f7180(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1410f7180

// @f4 0x1410f7190
namespace f4m_1410f7190 {
class CombatBehaviorParry;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1410f7190(CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1410f7190

// @f4 0x1410f71a0
namespace f4m_1410f71a0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1410f71a0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1410f71a0

// @f4 0x1410f71c0
namespace f4m_1410f71c0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1410f71c0(void **item);
};

bool HolderStub::FUN_1410f71c0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1410f71c0

// @f4 0x1410f7200
namespace f4m_1410f7200 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1410f7200(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1410f7200

// @f4 0x1410f7210
namespace f4m_1410f7210 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410f7210(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410f7210

// @f4 0x1410f7260
namespace f4m_1410f7260 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410f7260(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410f7260

// @f4 0x1410f72b0
namespace f4m_1410f72b0 {
// Called by the game's shared object-initialisation helper.
void FUN_1410ff430(void* object);

struct Object {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
};

// Initialises a game object: runs the shared setup routine, then clears
// the two leading pointer-sized fields and returns the object.
Object* FUN_1410f72b0(Object* self) {
    FUN_1410ff430(self);
    self->field00 = 0;
    self->field08 = 0;
    return self;
}
}   // namespace f4m_1410f72b0

// @f4 0x1410f72e0
namespace f4m_1410f72e0 {
struct RefObj_1410f72e0
{
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;
};

struct FieldHandler_1410f72e0
{
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Apply(void* field);
    char pad08[0x8];
    uint32_t offset;
};

struct HandlerList_1410f72e0
{
    FieldHandler_1410f72e0** data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
};

HandlerList_1410f72e0* FUN_140879730();

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Holder_1410f72e0
{
    RefObj_1410f72e0* first;
    RefObj_1410f72e0* second;
};

void FUN_1410f72e0(Holder_1410f72e0* self)
{
    RefObj_1410f72e0* b = self->second;
    if (b && AtomicDecrement(&b->refCount) == 0) b->DeleteThis();
    RefObj_1410f72e0* a = self->first;
    if (a && AtomicDecrement(&a->refCount) == 0) a->DeleteThis();
    HandlerList_1410f72e0* handlers = FUN_140879730();
    if (handlers->size)
    {
        for (uint32_t i = 0; i < handlers->size; ++i)
        {
            FieldHandler_1410f72e0* handler = handlers->data[i];
            handler->Apply((char*)self + handler->offset);
        }
    }
}
}   // namespace f4m_1410f72e0

// @f4 0x1410f7360
namespace f4m_1410f7360 {
struct TimerSource;
struct RuntimeManager
{
    std::aligned_storage<0x68, 8>::type managerData;
    TimerSource* source;

    TimerSource* GetSource() const { return source; }
};

struct RuntimeContext
{
    std::aligned_storage<0x158, 8>::type contextData;
    RuntimeManager* manager;
};

extern __declspec(thread) RuntimeContext* DAT_146a8c8f0;

struct TimedTask
{
    virtual void Unknown0();
    virtual void DeleteThis();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4();
    virtual void Unknown5();
    virtual void Unknown6();
    virtual void Unknown7();
    virtual void Unknown8();
    virtual void Unknown9();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Advance();

    long referenceCount;
    uint32_t unknown0c;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uint32_t unknown30;
    uint32_t flags;
    float startedAt;
    float interval;
    uintptr_t unknown40;

    bool IsReady(float time) const
    {
        return time - startedAt >= interval &&
            (static_cast<uint8_t>(~(flags >> 1)) & 1);
    }
};

struct TaskPointer
{
    TimedTask* task;

    void Reset(TimedTask* replacement)
    {
        TimedTask* previous = task;
        if (previous != replacement)
        {
            if (replacement)
                _InterlockedIncrement(&replacement->referenceCount);
            task = replacement;
            if (previous && _InterlockedDecrement(&previous->referenceCount) == 0)
                previous->DeleteThis();
        }
    }
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern float DAT_145ac7a08;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
TimedTask* FUN_140ff0e40(void* memory, TimerSource* source, uint32_t mode, float interval, bool enabled);

void FUN_1410f7360(TaskPointer* pointer)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(TimedTask), 0, false);
    TimedTask* task = memory ? FUN_140ff0e40(memory, DAT_146a8c8f0->manager->GetSource(),
                                           2, FLT_MAX, true) : 0;
    pointer->Reset(task);

    TimedTask* active = pointer->task;
    if (active->IsReady(DAT_145ac7a08))
        active->Advance();
}
}   // namespace f4m_1410f7360

// @f4 0x1410f7b10
namespace f4m_1410f7b10 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void FUN_141105340();
void FUN_14108bbf0(unsigned __int64, unsigned __int64);

void FUN_1410f7b10(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141105340();
	FUN_14108bbf0(auiArg1, apThis->u0);
	FUN_14108bbf0(auiArg1, apThis->u8);
}
}   // namespace f4m_1410f7b10

// @f4 0x1410f7b50
namespace f4m_1410f7b50 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatTrackTargetAimController)
class CombatTrackTargetAimController : public CombatObject {
};

// src: PC_PDB_2019 (CombatTargetLocation)
class CombatTargetLocation : public CombatObject {
};

// src: PC_PDB_2019 (CombatBehaviorContextBase)
class CombatBehaviorContextBase {
};

// The static blackboard data of a behavior context.  src: PC_PDB_2019 CombatBehaviorStaticBlackboardBase
template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase : public Base {
};

// A blackboard of static members.  src: PC_PDB_2019 CombatStaticBlackboard
template <class Base>
class CombatStaticBlackboard : public Base {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 CombatBehaviorStaticBlackboard
template <class Context, class Base>
class CombatBehaviorStaticBlackboard : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<Context, Base> > {
};

// The base of a behavior context.  src: PC_PDB_2019 CombatBehaviorContext
template <class Context>
class CombatBehaviorContext : public CombatBehaviorStaticBlackboard<Context, CombatBehaviorContextBase> {
};

// The context of the close-movement behaviors.  src: PC_PDB_2019 CombatBehaviorContextCloseMovement
class CombatBehaviorContextCloseMovement : public CombatBehaviorContext<CombatBehaviorContextCloseMovement> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatTrackTargetAimController> spAimController;
    NiPointer<CombatTargetLocation> spTargetLocation;
};

// Reads the blackboard, the aim controller and the target location from a save game.  src: PC_PDB_2019 0x1410f7b50
void CombatBehaviorContextCloseMovement::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatBehaviorContext<CombatBehaviorContextCloseMovement>::LoadGame(apLoadGameBuffer);
    spAimController = static_cast<CombatTrackTargetAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spTargetLocation = static_cast<CombatTargetLocation*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
}
}   // namespace f4m_1410f7b50
