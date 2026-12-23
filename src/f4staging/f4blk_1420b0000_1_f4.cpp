// src/f4staging/f4blk_1420b0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420b16c0
namespace f4m_1420b16c0 {

// src: PC_PDB_2019 0x1420b16c0
// src: Scaleform GFx 4.3.28 Src\GFx\AS3\AS3_IntervalTimer.cpp:54 (IntervalTimer::Invoke)

namespace Scaleform {

// src: Scaleform GFx 4.3.28 Src\Kernel\SF_MemoryHeap.h:301 (MemoryHeap virtual order)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(unsigned __int64 arena, void* sysAlloc) = 0;
    virtual void DestroyArena(unsigned __int64 arena) = 0;
    virtual bool ArenaIsEmpty(unsigned __int64 arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
    virtual void SetLimitHandler(void* handler) = 0;
    virtual void SetLimit(unsigned __int64 newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(unsigned __int64 size, const void* info) = 0;
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info) = 0;
    virtual void* Realloc(void* oldPtr, unsigned __int64 newSize) = 0;
    virtual void Free(void* ptr) = 0;
};

}  // namespace Scaleform

// src: Scaleform GFx 4.3.28 Src\Kernel\SF_Memory.h (Memory::pGlobalHeap)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace GFx {

class MovieImpl;
class MovieDefImpl;

namespace AS3 {

class VM;

namespace Instances { namespace fl_utils {
class Timer
{
public:
    void ExecuteEvent();
};
} }

// src: Scaleform GFx 4.3.28 Src\GFx\AS3\AS3_GC.h:1378
class WeakProxy
{
public:
    // src: Scaleform GFx 4.3.28 Src\GFx\AS3\AS3_GC.h:1397
    void Release() const
    {
        if (--RefCount == 0)
            delete this;
    }

    // src: Scaleform GFx 4.3.28 Src\Kernel\SF_Memory.h (SF_MEMORY_REDEFINE_NEW: delete goes to the global heap)
    void operator delete(void* p)
    {
        f4m_1420b16c0::DAT_146577eb0->Free(p);
    }

private:
    mutable int RefCount;
    void* pObject;
};

// src: Scaleform GFx 4.3.28 Src\GFx\AS3\AS3_Value.h:250
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kClassTraits = 9
    };
    enum { kindMask = 0x1F, weakRefMask = 0x200 };

    Value() : Flags(kUndefined)
    {
    }
    ~Value()
    {
        Release();
    }

    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }

    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    // src: Scaleform GFx 4.3.28 Src\GFx\AS3\AS3_Object.cpp:160 (inlined in the game's unity build)
    void ReleaseWeakRef()
    {
        Bonus.pWeakProxy->Release();

        // Clean up for the safety sake.
        Bonus.pWeakProxy = 0;
        value.VS._1.VObj = 0;
        value.VS._2.VObj = 0;

        SetWeakRef(false);
        SetKind(kUndefined);
    }

    void SetWeakRef(bool v)
    {
        Flags = (Flags & ~weakRefMask) | (-static_cast<int>(v) & weakRefMask);
    }
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<unsigned>(v));
    }

private:
    void ReleaseInternal();

    union Extra
    {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        void* VObj;
    };
    struct VStruct
    {
        V1U _1;
        V1U _2;
    };
    union VU
    {
        VU() {}
        VStruct VS;
    };

    unsigned Flags;
    Extra Bonus;
    VU value;
};

// src: Scaleform GFx 4.3.28 Src\GFx\AS3\AS3_VM.h
class VM
{
public:
    void ExecuteUnsafe(const Value& func, const Value& _this,
                       Value& result, unsigned argc, const Value* argv)
    {
        ExecuteInternalUnsafe(func, _this, result, argc, argv);
    }

    // src: Scaleform GFx 4.3.28 Src\GFx\AS3\AS3_VM.cpp:4617 (inlined in the game's unity build)
    void Execute_IgnoreExceptionUnsafe(const Value& func, const Value& _this,
                                       Value& result, unsigned argc, const Value* argv)
    {
        ExecuteUnsafe(func, _this, result, argc, argv);
        if (IsException())
            OutputAndIgnoreException();
    }

    bool IsException() const
    {
        return HandleException;
    }

    void OutputAndIgnoreException();

private:
    void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack = false);

    char field_0[0xa8];
    bool HandleException;
};

class ASVM : public VM
{
};

class MovieRoot;

}  // namespace AS3

class ASMovieRootBase
{
};

class MovieImpl
{
public:
    unsigned __int64 GetTimeElapsedMks() const { return TimeElapsed; }

    char field_0[0x18];
    ASMovieRootBase* pASMovieRoot;
    char field_20[0x250 - 0x20];
    unsigned __int64 TimeElapsed;
};

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_PlayerImpl.h:211
class ASIntervalTimerIntf
{
public:
    virtual ~ASIntervalTimerIntf() {}

    virtual void Start(MovieImpl* proot) = 0;
    virtual bool Invoke(MovieImpl* proot, float frameTime) = 0;
    virtual bool IsActive() const = 0;
    virtual void Clear() = 0;
    virtual bool ClearFor(MovieImpl* proot, MovieDefImpl*) = 0;
    virtual unsigned __int64 GetNextInvokeTime() const = 0;
    virtual void SetId(int id) = 0;
    virtual int GetId() const = 0;

    int RefCount;
};

namespace AS3 {

// src: Scaleform GFx 4.3.28 Src\GFx\AS3\AS3_MovieRoot.h:411
class MovieRoot : public ASMovieRootBase
{
public:
    ASVM* GetAVM() const { return pAVM; }

    char field_0[0x48];
    ASVM* pAVM;
};

// src: Scaleform GFx 4.3.28 Src\GFx\AS3\AS3_MovieRoot.h:1109
inline MovieRoot* ToAS3Root(GFx::MovieImpl* pm)
{
    return static_cast<MovieRoot*>(pm->pASMovieRoot);
}

// src: Scaleform GFx 4.3.28 Src\GFx\AS3\AS3_IntervalTimer.h:28
class IntervalTimer : public ASIntervalTimerIntf
{
    Value Function;
    Instances::fl_utils::Timer* TimerObj;
    // Q14: ArrayLH<Value> Params is spelled as its three words (data, size, capacity); only GetSize and GetDataPtr are used.
    Value* ParamsData;
    unsigned __int64 ParamsSize;
    unsigned __int64 ParamsCapacity;
    unsigned CurrentCount;
    unsigned RepeatCount;
    unsigned long Interval;
    unsigned __int64 InvokeTime;
    int Id;
    bool Active;
    bool Timeout;

    unsigned long GetNextInterval(unsigned __int64 currentTime, unsigned __int64 frameTime) const;

public:
    virtual void Start(MovieImpl* proot);
    virtual bool Invoke(MovieImpl* proot, float frameTime);
    virtual bool IsActive() const { return Active; }
    virtual void Clear();
    virtual bool ClearFor(MovieImpl* proot, MovieDefImpl*);
    virtual unsigned __int64 GetNextInvokeTime() const { return InvokeTime; }
    virtual void SetId(int id) { Id = id; }
    virtual int GetId() const { return Id; }
};

bool IntervalTimer::Invoke(MovieImpl* proot, float frameTime)
{
    if (!Active) return false;
    MovieRoot* asroot = ToAS3Root(proot);

    unsigned __int64 currentTime = proot->GetTimeElapsedMks();
    bool retval = false;
    if (currentTime >= InvokeTime)
    {
        if (TimerObj)
        {
            // invoke Timer's listeners
            if (RepeatCount == 0 || CurrentCount < RepeatCount)
            {
                ++CurrentCount;
                TimerObj->ExecuteEvent();
            }
        }
        else
        {
            // invoke a function
            Value _this;
            Value result;
            asroot->GetAVM()->Execute_IgnoreExceptionUnsafe(
                Function, _this, result, static_cast<unsigned>(ParamsSize), ParamsData);
        }

        if (Timeout || (RepeatCount != 0 && CurrentCount >= RepeatCount))
        {
            // clear the timeout timer
            Active = false;
        }
        else
        {
            // set new invoke time
            unsigned long interval = GetNextInterval(currentTime, static_cast<unsigned __int64>(frameTime * 1000000.f));
            if (interval > 0)
                InvokeTime += interval;
            else
                InvokeTime = currentTime;
        }
        retval = true;
    }
    return retval;
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1420b16c0
