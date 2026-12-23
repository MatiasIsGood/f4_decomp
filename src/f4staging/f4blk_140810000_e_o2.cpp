// src/f4staging/f4blk_140810000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x14081e050
namespace f4m_14081e050 {
// Does nothing (an empty override or callback).
void FUN_14081e050()
{
}
}   // namespace f4m_14081e050

// @f4 0x14081e060
namespace f4m_14081e060 {
// Does nothing (an empty override or callback).
void FUN_14081e060()
{
}
}   // namespace f4m_14081e060

// @f4 0x14081e070
namespace f4m_14081e070 {
class BShkbAnimationGraph;
class BSAnimationGraphManager;
class BSFixedString;
class NiAVObject;
template<class T> class BSScrapArray;
struct BSTSmartPointerIntrusiveRefCount;

template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

template<unsigned int Capacity>
class BSStaticStringT
{
public:
    const char* c_str() const { return data ? data : ""; }

private:
    char buffer[Capacity];
    const char* data;
};

class BShkbAnimationGraph
{
    friend class IAnimationGraphManagerHolder;
    bool InitImpl(const char* projectName);
};

class IAnimationGraphManagerHolder
{
    typedef BSTSmartPointer<BShkbAnimationGraph> GraphPtr;
    typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPtr;

protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& eventName);
    virtual void EventSuccessfullyProcessed();
    virtual void EventNotProcessed();
    virtual bool GetAnimationGraphManagerImpl(ManagerPtr& manager) const = 0;
    virtual bool SetAnimationGraphManagerImpl(const ManagerPtr& manager) = 0;
    virtual bool PopulateGraphNodesToTarget(BSScrapArray<NiAVObject*>& nodes) const;
    virtual bool ConstructAnimationGraph(GraphPtr& graph) = 0;
    virtual void PostCreateAnimationGraphManager(ManagerPtr& manager);
    virtual bool SetupAnimEventSinks(const GraphPtr& graph);
    virtual void OnAnimationGraphCreationFailed();

private:
    bool CreateAnimationGraph(const BSStaticStringT<260>& projectName, GraphPtr& graph);
};

// src: PC_PDB_2019 0x14081e070
bool IAnimationGraphManagerHolder::CreateAnimationGraph(const BSStaticStringT<260>& projectName, GraphPtr& graph)
{
    const bool initialized = ConstructAnimationGraph(graph) && graph->InitImpl(projectName.c_str());
    if (!initialized)
        OnAnimationGraphCreationFailed();
    return initialized;
}
}   // namespace f4m_14081e070

// @f4 0x14081e0f0
namespace f4m_14081e0f0 {
class ExtraAnimGraphPreload;

bool FUN_14081e0f0(const ExtraAnimGraphPreload*)
{
    return false;
}
}   // namespace f4m_14081e0f0

// @f4 0x14081e100
namespace f4m_14081e100 {
class ExtraAnimGraphPreload;

bool FUN_14081e100(const ExtraAnimGraphPreload*)
{
    return true;
}
}   // namespace f4m_14081e100

// @f4 0x14081e110
namespace f4m_14081e110 {
class ExtraAnimGraphPreload;

bool FUN_14081e110(const ExtraAnimGraphPreload*)
{
    return true;
}
}   // namespace f4m_14081e110

// @f4 0x14081e120
namespace f4m_14081e120 {
// Does nothing (an empty override or callback).
void FUN_14081e120()
{
}
}   // namespace f4m_14081e120

// @f4 0x14081e130
namespace f4m_14081e130 {
class ExtraAnimGraphPreload;

bool FUN_14081e130(const ExtraAnimGraphPreload*)
{
    return false;
}
}   // namespace f4m_14081e130

// @f4 0x14081e140
namespace f4m_14081e140 {
class HeldTarget;

// src: reasoned name. A holder of a target object.
struct TargetHolder {
    HeldTarget* target;  // 00
};

bool FUN_141608550(HeldTarget* target, void* argument);  // the test on the target

// src: reasoned name (one instance of a functor template; the first parameter is unused). Runs the test on the held
// target with the argument; false without one.
bool FUN_14081e140(void* owner, TargetHolder* holder, void* argument)
{
    if (holder->target) {
        return FUN_141608550(holder->target, argument);
    }
    return false;
}
}   // namespace f4m_14081e140

// @f4 0x14081e160
namespace f4m_14081e160 {
// Does nothing (an empty override or callback).
void FUN_14081e160()
{
}
}   // namespace f4m_14081e160

// @f4 0x14081e170
namespace f4m_14081e170 {
// Does nothing (an empty override or callback).
void FUN_14081e170()
{
}
}   // namespace f4m_14081e170

// @f4 0x14081e180
namespace f4m_14081e180 {
class ExtraAnimGraphPreload;

bool FUN_14081e180(const ExtraAnimGraphPreload*)
{
    return true;
}
}   // namespace f4m_14081e180

// @f4 0x14081e190
namespace f4m_14081e190 {
class TESObjectREFR;

int FUN_14081e190(const TESObjectREFR*)
{
    return 0;
}
}   // namespace f4m_14081e190

// @f4 0x14081e1a0
namespace f4m_14081e1a0 {
void FUN_14081f5c0();

void FUN_14081e1a0(void)
{
    FUN_14081f5c0();
    return;
}
}   // namespace f4m_14081e1a0

// @f4 0x14081e1b0
namespace f4m_14081e1b0 {
void FUN_14081f440();

void FUN_14081e1b0(void)
{
    FUN_14081f440();
    return;
}
}   // namespace f4m_14081e1b0

// @f4 0x14081e1c0
namespace f4m_14081e1c0 {
void FUN_14081f4c0();

void FUN_14081e1c0(void)
{
    FUN_14081f4c0();
    return;
}
}   // namespace f4m_14081e1c0

// @f4 0x14081e1d0
namespace f4m_14081e1d0 {
class ExtraAnimGraphPreload;

bool FUN_14081e1d0(const ExtraAnimGraphPreload*)
{
    return false;
}
}   // namespace f4m_14081e1d0

// @f4 0x14081e1e0
namespace f4m_14081e1e0 {
class ExtraAnimGraphPreload;

bool FUN_14081e1e0(const ExtraAnimGraphPreload*)
{
    return false;
}
}   // namespace f4m_14081e1e0

// @f4 0x14081e1f0
namespace f4m_14081e1f0 {
class ExtraAnimGraphPreload;

bool FUN_14081e1f0(const ExtraAnimGraphPreload*)
{
    return false;
}
}   // namespace f4m_14081e1f0

// @f4 0x14081e200
namespace f4m_14081e200 {
// Does nothing (an empty override or callback).
void FUN_14081e200()
{
}
}   // namespace f4m_14081e200

// @f4 0x14081e210
namespace f4m_14081e210 {
// Does nothing (an empty override or callback).
void FUN_14081e210()
{
}
}   // namespace f4m_14081e210

// @f4 0x14081e220
namespace f4m_14081e220 {
// Does nothing (an empty override or callback).
void FUN_14081e220()
{
}
}   // namespace f4m_14081e220

// @f4 0x14081e230
namespace f4m_14081e230 {
// Does nothing (an empty override or callback).
void FUN_14081e230()
{
}
}   // namespace f4m_14081e230

// @f4 0x14081e240
namespace f4m_14081e240 {
// addr: 0x14081e240
// src: reasoned from disassembly; PC_PDB_2019 0x14081e240 (IAnimationGraphManagerHolder::RevertAnimationGraphManager)

class IAnimationGraphManagerHolder_14081e240;

// ResetVariableFunctor
struct ResetVariableFunctor_14081e240
{
    IAnimationGraphManagerHolder_14081e240* pHolder;
    bool bSuccess;
};

class BSAnimationGraphManager_14081e240
{
public:
    // BSAnimationGraphManager::RevertManager
    bool FUN_141609160();
    // BSAnimationGraphManager::ForEachAnimationGraph<ResetVariableFunctor>
    void FUN_14081f220(ResetVariableFunctor_14081e240& arFunctor);
    // BSAnimationGraphManager::Activate
    bool FUN_141607e40();
};

template <class T> class BSTSmartPointer_14081e240
{
public:
    T* pPtr;
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
};

class IAnimationGraphManagerHolder_14081e240
{
public:
    virtual ~IAnimationGraphManagerHolder_14081e240();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void SetAnimationGraphManagerActive(bool abActive);
    virtual void Unk_04(); virtual void Unk_05(); virtual void Unk_06(); virtual void Unk_07(); virtual void Unk_08();
    virtual void Unk_09(); virtual void Unk_10(); virtual void Unk_11(); virtual void Unk_12(); virtual void Unk_13();
    virtual void Unk_14(); virtual void Unk_15(); virtual void Unk_16(); virtual void Unk_17(); virtual void Unk_18();
    virtual void Unk_19(); virtual void Unk_20(); virtual void Unk_21(); virtual void Unk_22(); virtual void Unk_23();
    virtual void ModifyInitialAnimationState(BSTSmartPointer_14081e240<BSAnimationGraphManager_14081e240>& aspAnimGraphMgr);

    // IAnimationGraphManagerHolder::RevertAnimationGraphManager
    bool FUN_14081e240(BSTSmartPointer_14081e240<BSAnimationGraphManager_14081e240>& aspAnimGraphMgr, bool abPerformModifyInitialAnimationStateC);
};

bool IAnimationGraphManagerHolder_14081e240::FUN_14081e240(BSTSmartPointer_14081e240<BSAnimationGraphManager_14081e240>& aspAnimGraphMgr, bool abPerformModifyInitialAnimationStateC)
{
    bool bResult = aspAnimGraphMgr && aspAnimGraphMgr->FUN_141609160();
    if (bResult)
    {
        ResetVariableFunctor_14081e240 myresetFunctor = { this, true };
        aspAnimGraphMgr->FUN_14081f220(myresetFunctor);
        bResult = myresetFunctor.bSuccess && aspAnimGraphMgr->FUN_141607e40();
        if (bResult && abPerformModifyInitialAnimationStateC)
        {
            ModifyInitialAnimationState(aspAnimGraphMgr);
            SetAnimationGraphManagerActive(true);
        }
    }
    return bResult;
}
}   // namespace f4m_14081e240

// @f4 0x14081e2e0
namespace f4m_14081e2e0 {
extern "C" void* DAT_142d05e48;
extern "C" void* DAT_142d05f10;
extern "C" void FUN_1414a6fa0(void* self);

extern "C" void FUN_14081e2e0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142d05e48;
    *reinterpret_cast<void**>(p + 0x60) = &DAT_142d05f10;
    int32_t count = 1;
    uint8_t* q = p + 0x418;
    do {
        q -= 0x118;
        if (*reinterpret_cast<void**>(q) != nullptr) {
            *reinterpret_cast<void**>(q) = nullptr;
        }
        --count;
    } while (count >= 0);
    FUN_1414a6fa0(self);
}
}   // namespace f4m_14081e2e0

// @f4 0x14081e770
namespace f4m_14081e770 {
extern "C" void* DAT_145fff088;
extern "C" void FUN_141ca3420(void* self, void* obj, uint32_t flags);

struct FUN_14081e770_Struct {
    uint8_t unk000[0x310];
    long unk310;
};

extern "C" void FUN_14081e770(FUN_14081e770_Struct* self)
{
    if (self->unk310 == 0) {
        if (_InterlockedCompareExchange(&self->unk310, 4, 0) == 0) {
            FUN_141ca3420(DAT_145fff088, self, 0);
            return;
        }
    }
    if (self->unk310 == 1) {
        _InterlockedCompareExchange(&self->unk310, 4, 1);
    }
}
}   // namespace f4m_14081e770

// @f4 0x14081e7c0
namespace f4m_14081e7c0 {
extern "C" {
extern uint8_t DAT_142d05e48;
extern uint8_t DAT_142d05f10;
void FUN_1414a6f20(void* object, uint32_t value, uint32_t flags);
void FUN_14003b0a0(void* sub, void* context, uint32_t flags);
}

struct Sub_14081e7c0
{
    uint64_t unk000;  
    uint64_t unk008;  
    uint64_t unk010;  
    uint64_t unk018;  
    uint64_t unk020;  
    uint64_t unk028;  
    uint64_t unk030;  
    uint64_t unk038;  
    uint64_t unk040;  
    uint64_t unk048;  
    uint64_t unk050;  
    uint64_t unk058;  
    uint64_t unk060;  
    uint64_t unk068;  
    uint64_t unk070;  
    uint64_t unk078;  
    uint64_t unk080;  
    uint64_t unk088;  
    uint64_t unk090;  
    uint64_t unk098;  
    uint64_t unk0a0;  
    uint64_t unk0a8;  
    uint64_t unk0b0;  
    uint64_t unk0b8;  
    uint64_t unk0c0;  
    uint64_t unk0c8;  
    uint64_t unk0d0;  
    uint64_t unk0d8;  
    uint64_t unk0e0;  
    uint64_t unk0e8;  
    uint64_t unk0f0;  
    uint64_t unk0f8;  
    uint64_t unk100;  
    void* unk108;     
    uint32_t unk110;  
    uint32_t unk114;  
    uint64_t unk118;  
    uint64_t unk120;  
    uint64_t unk128;  
    uint64_t unk130;  
    uint64_t unk138;  
    uint64_t unk140;  
    uint64_t unk148;  
    uint64_t unk150;  
    uint64_t unk158;  
    uint64_t unk160;  
    uint64_t unk168;  
    uint64_t unk170;  
    uint64_t unk178;  
    uint64_t unk180;  
    uint64_t unk188;  
    uint64_t unk190;  
    uint64_t unk198;  
    uint64_t unk1a0;  
    uint64_t unk1a8;  
    uint64_t unk1b0;  
    uint64_t unk1b8;  
    uint64_t unk1c0;  
    uint64_t unk1c8;  
    uint64_t unk1d0;  
    uint64_t unk1d8;  
    uint64_t unk1e0;  
    uint64_t unk1e8;  
    uint64_t unk1f0;  
    uint64_t unk1f8;  
    uint64_t unk200;  
    uint64_t unk208;  
    uint64_t unk210;  
    uint64_t unk218;  
    void* unk220;     
    uint32_t unk228;  
    uint32_t unk22c;  
};

struct Task_14081e7c0
{
    void* unk000;             
    uint64_t unk008;          
    uint64_t unk010;          
    uint64_t unk018;          
    uint64_t unk020;          
    uint64_t unk028;          
    uint64_t unk030;          
    uint64_t unk038;          
    uint64_t unk040;          
    uint64_t unk048;          
    uint64_t unk050;          
    uint64_t unk058;          
    void* unk060;             
    uint64_t unk068;          
    uint64_t unk070;          
    uint64_t unk078;          
    uint64_t unk080;          
    uint64_t unk088;          
    uint64_t unk090;          
    uint64_t unk098;          
    uint64_t unk0a0;          
    uint64_t unk0a8;          
    uint64_t unk0b0;          
    uint64_t unk0b8;          
    uint64_t unk0c0;          
    uint64_t unk0c8;          
    uint64_t unk0d0;          
    uint64_t unk0d8;          
    Sub_14081e7c0 sub;        
    uint32_t unk310;          
};

Task_14081e7c0* FUN_14081e7c0(Task_14081e7c0* task, void* context, uint32_t value)
{
    FUN_1414a6f20(task, value, 0);
    Sub_14081e7c0* sub = &task->sub;
    task->unk000 = &DAT_142d05e48;
    task->unk060 = &DAT_142d05f10;
    sub->unk108 = 0;
    sub->unk110 = 0;
    sub->unk220 = 0;
    sub->unk228 = 0;
    task->unk310 = 0;
    FUN_14003b0a0(sub, context, 0);
    return task;
}
}   // namespace f4m_14081e7c0

// @f4 0x14081e840
namespace f4m_14081e840 {
// addr: 0x14081e840
// src: RTTI, PC_PDB_2019 0x14081e840

extern const char DAT_142c4bb83[];
extern void* DAT_142d05e48[];
extern void* DAT_142d05f10[];

enum IO_TASK_PRIORITY_14081e840 {
    IO_TASK_PRIORITY_LOW = 0,
    IO_TASK_PRIORITY_NORMAL = 1,
    IO_TASK_PRIORITY_HIGH = 2
};

struct QueuedFile_14081e840;

struct BSStaticStringT260_14081e840 {
    char buffer[264];
    char* pString;
    uint32_t usLen;
    uint32_t pad;

    BSStaticStringT260_14081e840() throw() : pString(0), usLen(0) {}
    const char* c_str() const throw() { return pString ? pString : ""; }
};

bool FUN_14003b0a0(BSStaticStringT260_14081e840* apThis, const char* apText, size_t aLength) throw();

struct BSScrapArrayString_14081e840 {
    void* pAllocator;
    BSStaticStringT260_14081e840* pData;
    uint32_t uiCapacity;
    uint32_t pad14;
    uint32_t uiSize;

    uint32_t GetSize() const throw() { return uiSize; }
    const BSStaticStringT260_14081e840& operator[](uint32_t i) const throw() { return pData[i]; }
};

struct QueuedHandles_14081e840;
QueuedHandles_14081e840* FUN_1414a6f20(QueuedHandles_14081e840* apThis, IO_TASK_PRIORITY_14081e840 aePriority, QueuedFile_14081e840* apFile) throw();

struct QueuedHandles_14081e840 {
    void** vftable;
    char pad08[0x58];
    void** vftablePostFlushNotify;
    char pad68[0x78];

    QueuedHandles_14081e840(IO_TASK_PRIORITY_14081e840 aePriority, QueuedFile_14081e840* apFile) throw() { FUN_1414a6f20(this, aePriority, apFile); }
};

struct IAnimationGraphManagerLoadingTaskBase_14081e840 : QueuedHandles_14081e840 {
    IAnimationGraphManagerLoadingTaskBase_14081e840(IO_TASK_PRIORITY_14081e840 aePriority) throw() : QueuedHandles_14081e840(aePriority, 0)
    {
        vftable = DAT_142d05e48;
        vftablePostFlushNotify = DAT_142d05f10;
    }
};

struct IAnimationGraphManagerLoadingTask_14081e840 : IAnimationGraphManagerLoadingTaskBase_14081e840 {
    BSStaticStringT260_14081e840 ProjectFilenameA[2];
    uint32_t uiState;
    uint32_t pad314;

    IAnimationGraphManagerLoadingTask_14081e840(const BSScrapArrayString_14081e840& arProjectFilenameA, IO_TASK_PRIORITY_14081e840 aePriority) throw();
};

IAnimationGraphManagerLoadingTask_14081e840::IAnimationGraphManagerLoadingTask_14081e840(const BSScrapArrayString_14081e840& arProjectFilenameA, IO_TASK_PRIORITY_14081e840 aePriority) throw()
    : IAnimationGraphManagerLoadingTaskBase_14081e840(aePriority), uiState(0)
{
    uint32_t uiCount = 2;
    if (arProjectFilenameA.GetSize() < uiCount)
        uiCount = arProjectFilenameA.GetSize();
    for (uint32_t i = 0; i < uiCount; ++i)
        FUN_14003b0a0(&ProjectFilenameA[i], arProjectFilenameA[i].c_str(), 0);
}
}   // namespace f4m_14081e840

// @f4 0x14081e920
namespace f4m_14081e920 {
// One graph name slot: a 0x118-byte record whose last fields are a name and a count.
struct GraphSlot_14081e920 {
    uint64_t unk00[33];
    const char* name;      // 0x108
    uint32_t count;        // 0x110
};

struct GraphLoadingTask_14081e920 {
    void* vtable;                  // 0x00
    uint8_t unk08[0x58];
    void* flushVtable;             // 0x60
    uint8_t unk68[0x78];
    GraphSlot_14081e920 slots[2];  // 0xe0
    uint32_t unk310;               // 0x310
};

extern void* DAT_142d05e48[];
extern void* DAT_142d05f10[];

void FUN_1414a6f20(GraphLoadingTask_14081e920* task, uint32_t arg, uint32_t zero);
void FUN_14003b0a0(GraphSlot_14081e920* slot, const char* name, uint32_t zero);

// IAnimationGraphManagerLoadingTask constructor.  src: RTTI
GraphLoadingTask_14081e920* FUN_14081e920(GraphLoadingTask_14081e920* task, GraphSlot_14081e920* source,
                                         uint32_t count, uint32_t arg)
{
    FUN_1414a6f20(task, arg, 0);
    GraphSlot_14081e920* slot = task->slots;
    task->vtable = DAT_142d05e48;
    task->flushVtable = DAT_142d05f10;
    slot[0].name = 0;
    slot[0].count = 0;
    slot[1].name = 0;
    slot[1].count = 0;
    task->unk310 = 0;
    uint32_t n = count < 2 ? count : 2;
    for (uint32_t i = 0; i < n; ++i) {
        const char* name = source->name;
        FUN_14003b0a0(slot, name ? name : "", 0);
        ++slot;
        ++source;
    }
    return task;
}
}   // namespace f4m_14081e920

// @f4 0x14081e9f0
namespace f4m_14081e9f0 {
void FUN_14081daa0(void* object, bool flag);  // the follow-up

// src: reasoned name. Gives virtual slot 22's answer.
class Slot22Source {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void* Get();  // 16 (reasoned name)
};

// src: reasoned name. Passes what virtual slot 22 gives to 0x14081daa0 with true.
void FUN_14081e9f0(Slot22Source* source)
{
    FUN_14081daa0(source->Get(), true);
}
}   // namespace f4m_14081e9f0

// @f4 0x14081ead0
namespace f4m_14081ead0 {
struct LockedObject_14081ead0
{
    uint8_t unk000[0x310];
    uint32_t lock;                  
};

extern void* DAT_1458cee90;

void FUN_1400e37a0(void* manager, LockedObject_14081ead0* object);

void FUN_14081ead0(LockedObject_14081ead0* object)
{
    if (object->lock == 0 &&
        _InterlockedCompareExchange((long*)&object->lock, 1, 0) == 0)
    {
        void* manager = *(void**)((uint8_t*)DAT_1458cee90 + 0x1300);
        FUN_1400e37a0(manager, object);
    }
}
}   // namespace f4m_14081ead0

// @f4 0x14081eb10
namespace f4m_14081eb10 {
// Does nothing (an empty override or callback).
void FUN_14081eb10()
{
}
}   // namespace f4m_14081eb10

// @f4 0x14081eb20
namespace f4m_14081eb20 {
void* FUN_14081eb20(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_14081eb20

// @f4 0x14081eb30
namespace f4m_14081eb30 {
class Target_14081eb30
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void Begin();
    virtual void Apply(void* arg);
};

struct Wrapper_14081eb30
{
    Target_14081eb30* target;   // 0x00
};

int FUN_14081eb30(Wrapper_14081eb30* self, void* arg)
{
    Target_14081eb30* t = self->target;
    t->Begin();
    t->Apply(arg);
    return 1;
}
}   // namespace f4m_14081eb30

// @f4 0x14081eb80
namespace f4m_14081eb80 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_14081eb80(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14081eb80

// @f4 0x14081ec10
namespace f4m_14081ec10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14081ec10(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14081ec10

// @f4 0x14081ec60
namespace f4m_14081ec60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14081ec60(ManagedObject* const& object)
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
}   // namespace f4m_14081ec60

// @f4 0x14081eef0
namespace f4m_14081eef0 {
// The thread's memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Takes the lock for the current thread (re-entrant).
void FUN_1400244d0(BSSpinLock* lock, const char* owner);

struct Point3 {
    float x;
    float y;
    float z;
};

// What each element is tested against, and whether any element passed.
struct ElementQuery {
    void* unk00;   // 00
    Point3 point;  // 08
    bool found;    // 14
};

struct Element;
// Tests one element against the query at the point.
bool FUN_141626a30(Element* element, ElementQuery* query, Point3* point);

struct ElementOwner {
    void* unk00;       // 00
    void* unk08;       // 08
    void* unk10;       // 10
    void* unk18;       // 18
    void* unk20;       // 20
    void* unk28;       // 28
    void* unk30;       // 30
    void* unk38;       // 38
    uint32_t elementCapacity;  // 40: the top bit is set while the elements are stored inline
    union {
        Element** heapElements;
        Element* localElements[1];
    } elementStorage;          // 48
    uint32_t elementCount;     // 50
    uint32_t unk54;            // 54
    void* unk58;       // 58
    void* unk60;       // 60
    void* unk68;       // 68
    void* unk70;       // 70
    void* unk78;       // 78
    void* unk80;       // 80
    void* unk88;       // 88
    void* unk90;       // 90
    void* unk98;       // 98
    void* unkA0;       // A0
    void* unkA8;       // A8
    void* unkB0;       // B0
    void* unkB8;       // B8
    void* unkC0;       // C0
    BSSpinLock elementLock;    // C8

    void FUN_14081eef0(ElementQuery* query);
};

// The memory context saved on entry, put back on exit.
struct MemoryContextScope {
    uint32_t savedContext;
};

// The lock held for the whole walk, released on exit.
struct SpinLockScope {
    BSSpinLock* lock;
};

// Tests every element against the query under the owner's lock; query->found becomes true if any element passes.
void ElementOwner::FUN_14081eef0(ElementQuery* query)
{
    MemoryContextScope contextScope = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x73;
    SpinLockScope locker = { &elementLock };
    FUN_1400244d0(locker.lock, NULL);
    for (uint32_t i = 0; i < elementCount; ++i) {
        Element** elements =
            (elementCapacity & 0x80000000) ? elementStorage.localElements : elementStorage.heapElements;
        Element* element = elements[i];
        if (element) {
            query->found = FUN_141626a30(element, query, &query->point) || query->found;
        }
    }
    // Releases the lock: the last release clears the owner before dropping the count.
    BSSpinLock* lock = locker.lock;
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    DAT_146a8c9c0 = contextScope.savedContext;
}
}   // namespace f4m_14081eef0
