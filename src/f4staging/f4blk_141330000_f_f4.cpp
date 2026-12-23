// src/f4staging/f4blk_141330000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x14133fb80
namespace f4m_14133fb80 {
namespace BSScript
{
class TypeInfo
{
public:
    enum RawType
    {
        kNone,
        kObject,
        kString,
        kInt,
        kFloat,
        kBool
    };

    TypeInfo(RawType aeType) : uiData(0) { eRawType = aeType; }
    RawType GetRawType() const;

    union
    {
        RawType eRawType;
        uintptr_t uiData;
    };
};

class Variable
{
public:
    Variable(const TypeInfo& arType) : kType(arType) { kValue.u = 0; }
    ~Variable() { Cleanup(); }
    void SetBool(bool abValue)
    {
        if (kType.GetRawType() == TypeInfo::kBool)
            kValue.u = abValue ? 1 : 0;
    }

private:
    void Cleanup();

    TypeInfo kType;
    union
    {
        uint64_t u;
        int32_t i;
        float f;
        bool b;
    } kValue;
};

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void ReturnFromLatent(uint32_t auiStackID, const Variable& arValue);   // slot 49
};
}

template <class T>
class BSTSmartPointer
{
public:
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace GameScript
{
namespace Internal
{
class LatentPathingCallback
{
public:
    void ResumeLatent(bool abResult) const;

    unsigned int uiStackID;
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
};

// src: PC_PDB_2019 0x14133fb80
void LatentPathingCallback::ResumeLatent(bool abResult) const
{
    BSScript::IVirtualMachine* pVM = spVM;
    if (pVM)
    {
        BSScript::TypeInfo kType(BSScript::TypeInfo::kBool);
        BSScript::Variable kResult(kType);
        kResult.SetBool(abResult);
        pVM->ReturnFromLatent(uiStackID, kResult);
    }
}
}
}
}   // namespace f4m_14133fb80

// @f4 0x14133fd50
namespace f4m_14133fd50 {
// The game builds its lock members with BSSpinLock() : owningThread(0), lockCount(0) {}, a constructor the shared
// header does not declare yet; this member type does the same.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// Sets the thread's memory context for the allocations made while it is in scope.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

struct BSPathEvent;

template <class Event>
class BSTEventSource;

template <class Event>
class __declspec(novtable) BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& arEvent, BSTEventSource<Event>* apSource) = 0;
};

template <class Event>
class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<Event>* apSink);
};

struct BSTScatterTableSentinel
{
};

extern const BSTScatterTableSentinel DAT_1438102b8;   // the end marker every empty scatter table points at

// An empty hash map (the scatter table's fields as the modding community names them).
class PathingCallbackMap
{
public:
    PathingCallbackMap() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(&DAT_1438102b8), pEntries(0) {}
    unsigned __int64 uiPad00;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const BSTScatterTableSentinel* pSentinel;
    unsigned __int64 uiAllocator;
    void* pEntries;
};

namespace GameScript
{
class PathingCallbackMgr;
}

extern GameScript::PathingCallbackMgr* DAT_145adcf30;   // BSTSingletonSDM<PathingCallbackMgr>::spInstance

class PathingCallbackMgrSingleton
{
public:
    PathingCallbackMgrSingleton();
    char cUnk00;
};

class PathingEventOwner
{
public:
    char cUnk00[0x10];
    BSTEventSource<BSPathEvent> kPathEventSource;
};

extern PathingEventOwner* DAT_145aa4700;

namespace GameScript
{
class PathingCallbackMgr : public BSTEventSink<BSPathEvent>, public PathingCallbackMgrSingleton
{
public:
    PathingCallbackMgr();
    virtual int ProcessEvent(const BSPathEvent& arEvent, BSTEventSource<BSPathEvent>* apSource);

    InitializedSpinLock kLock;      // +0x0C
    PathingCallbackMap kCallbacks;  // +0x18
};
}

inline PathingCallbackMgrSingleton::PathingCallbackMgrSingleton()
{
    DAT_145adcf30 = static_cast<GameScript::PathingCallbackMgr*>(this);
}

namespace GameScript
{
// src: PC_PDB_2019 0x14133fd50
PathingCallbackMgr::PathingCallbackMgr()
{
    MemoryContextScope kContext(0x12);
    if (DAT_145aa4700)
        DAT_145aa4700->kPathEventSource.RegisterSink(this);
}
}
}   // namespace f4m_14133fd50

// @f4 0x14133fe70
namespace f4m_14133fe70 {
struct IVirtualMachine {
    virtual void* Release(unsigned int flags);
    long refCount;
};

struct LatentCallback {
    unsigned int stackID;
    unsigned int pad;
    IVirtualMachine* vm;
    LatentCallback(unsigned int id, IVirtualMachine* m) : stackID(id), vm(m) { _InterlockedIncrement(&vm->refCount); }
    ~LatentCallback() {
        if (vm) {
            if (_InterlockedDecrement(&vm->refCount) == 0) vm->Release(1);
        }
    }
};

struct ScatterTable {
    char pad[0x20];
    void* storage;
};
struct NoOpFunctor {};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

extern __declspec(thread) int DAT_146a8c9c0;
struct ContextScope {
    ContextScope() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x12; }
    ~ContextScope() { DAT_146a8c9c0 = saved; }
    int saved;
};

extern void FUN_141b107a0(unsigned int* out, unsigned int value, unsigned int seed);
extern bool FUN_141340c20(ScatterTable* t, void* storage, unsigned int hash, const unsigned int* key, LatentCallback* value, NoOpFunctor* fn);
extern void FUN_141341c60(ScatterTable* t);

struct PathingCallbackMgr {
    char pad0[0xc];
    BSSpinLock lock;
    char pad14[0xc];
    ScatterTable table;
    bool AddLatent(unsigned int uniqueID, IVirtualMachine* vm, unsigned int stackID);
};

bool PathingCallbackMgr::AddLatent(unsigned int uniqueID, IVirtualMachine* vm, unsigned int stackID)
{
    LockGuard guard(&lock);
    bool ok = false;
    if (vm) {
        ContextScope scope;
        LatentCallback value(stackID, vm);
        ScatterTable* t = &table;
        unsigned int hash;
        FUN_141b107a0(&hash, uniqueID, 0);
        const unsigned int h = hash;
        NoOpFunctor fn;
        ok = FUN_141340c20(t, t->storage, h, &uniqueID, &value, &fn);
        while (!ok) {
            FUN_141341c60(t);
            ok = FUN_141340c20(t, t->storage, h, &uniqueID, &value, &fn);
        }
    }
    return ok;
}
}   // namespace f4m_14133fe70
