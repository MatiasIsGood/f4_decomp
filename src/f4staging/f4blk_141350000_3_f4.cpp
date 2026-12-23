// src/f4staging/f4blk_141350000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141353d80
namespace f4m_141353d80 {
// src: PC_PDB_2019 0x141353e70
// GameScript::SleepEventHandler::ProcessEvent (Game/Script/EventHandlers/BGSGameScriptSleepEventHandler.cpp): sends
// the sleep-stop event to every script registered for it, with a functor that fills in the event's arguments.

class ScrapHeap
{
public:
    void* Allocate(size_t size, size_t alignment);
};

// src: PC_PDB_2019 (MemoryManager, only what the scrap allocator uses)
class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);

    template <class T> friend struct BSTThreadScrapSTLAllocator;
};

extern unsigned int DAT_1438cce00;   // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;  // MemoryManager singleton

// src: RTTI (BSTThreadScrapSTLAllocator<T>: STL allocator over the thread's scrap heap)
template <class T>
struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    template <class Other>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<Other>&) : state(0) {}
    ~BSTThreadScrapSTLAllocator() {}
    T* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        return static_cast<T*>(DAT_1438cc980.GetThreadScrapHeap()->Allocate(count * sizeof(T), 8));
    }
    int state;   // set by the default constructor; copies leave it unset
};

class TESObjectREFR;

// src: PC_PDB_2019
struct TESSleepStartEvent
{
    bool bInterrupted;   // 00
};

template <class Event> class BSTEventSource;

// src: PC_PDB_2019
enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

// src: PC_PDB_2019 (BSTEventSink<Event>)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& arEvent, BSTEventSource<Event>* apSource) = 0;
};

struct TESSleepStartEvent;
struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript
{
    class Variable;
    class IVirtualMachine;

    // src: PC_PDB_2019 (reference counted callback; the count is at +8)
    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor();

        volatile long uiRefCount;   // 08
    };
}

template <class T> class BSScrapArray;
class BSFixedString;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    T& operator*() const { return *pPtr; }

    T* pPtr;
};

// The functor the event handler passes along: it captures the event and the handler.  src: RTTI (lambda_54a6f70c...)
struct SleepStartArgumentsFunctor
{
    const TESSleepStartEvent* pEvent;
    void* pHandler;
};

extern const void* DAT_142d91198;   // the _Func_impl vtable of that lambda

// std::_Callable_base / _Callable_obj: hold the stored functor.
struct CallableBase
{
    template <class T> CallableBase(T&& aVal) : object(aVal) {}
    SleepStartArgumentsFunctor object;
};
struct Callable : CallableBase
{
    template <class T> Callable(T&& aVal) : CallableBase(aVal) {}
};

// std::_Func_base: the implementation's vtable.
struct FuncImplBase
{
    FuncImplBase(const void* apVtable) : vftable(apVtable) {}

    const void* vftable;
};

// std::_Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<Variable>&>
struct SleepStartArgumentsFuncImpl : FuncImplBase
{
    SleepStartArgumentsFuncImpl(const SleepStartArgumentsFunctor& func,
        const BSTThreadScrapSTLAllocator<SleepStartArgumentsFuncImpl>& al = BSTThreadScrapSTLAllocator<SleepStartArgumentsFuncImpl>())
        : FuncImplBase(&DAT_142d91198), callee(func), allocator(al)
    {
    }

    Callable callee;
    BSTThreadScrapSTLAllocator<SleepStartArgumentsFuncImpl> allocator;
};

// std::function over the thread scrap heap.  src: PC_PDB_2019
template <class Sig>
class BSTThreadScrapFunction
{
public:
    struct Impl
    {
        virtual void* Copy(void* apWhere) const = 0;
        virtual void* Move(void* apWhere) = 0;
        virtual bool Do_call(BSScrapArray<BSScript::Variable>& arArgs) = 0;
        virtual const void* Target_type() const = 0;
        virtual void Delete_this(bool abDeallocate) = 0;
    };

    BSTThreadScrapFunction(const SleepStartArgumentsFunctor& func)
    {
        BSTThreadScrapSTLAllocator<SleepStartArgumentsFuncImpl> al;
        void* pWhere = al.allocate(1);
        SleepStartArgumentsFuncImpl* ptr = ::new (pWhere) SleepStartArgumentsFuncImpl(func);
        pImpl = reinterpret_cast<Impl*>(ptr);
    }
    ~BSTThreadScrapFunction()
    {
        if (pImpl)
            pImpl->Delete_this(pImpl != reinterpret_cast<Impl*>(this));
    }

    void* space[3];   // small-object storage
    Impl* pImpl;      // 18
};

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019
        class BroadcastEventManager
        {
        public:
            void Broadcast(BSScript::IVirtualMachine& arVM, const BSFixedString& arEventName,
                const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& arArgFunctor,
                const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& arCallback) const;

            void* pData;
        };
    }

    struct TESSleepStopEvent;

    // src: PC_PDB_2019 (layout: two sinks, then the singleton base at +0x10)
    class SleepEventHandler : public BSTEventSink<TESSleepStartEvent>, public BSTEventSink<TESSleepStopEvent>
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const TESSleepStartEvent& arEvt, BSTEventSource<TESSleepStartEvent>*);

        void* pSingletonBase;                                       // 10
        BSTSmartPointer<BSScript::IVirtualMachine> spVM;            // 18
        Internal::BroadcastEventManager EventManager;               // 20
    };
}

extern BSFixedString DAT_145add058;   // the script event's name

BSEventNotifyControl GameScript::SleepEventHandler::ProcessEvent(const TESSleepStartEvent& arEvt, BSTEventSource<TESSleepStartEvent>*)
{
    SleepStartArgumentsFunctor functor = { &arEvt, this };
    BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)> argFunctor(functor);
    EventManager.Broadcast(*spVM, DAT_145add058, argFunctor, BSTSmartPointer<BSScript::IStackCallbackFunctor>());
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_141353d80

// @f4 0x141353e70
namespace f4m_141353e70 {
// src: PC_PDB_2019 0x141353e70
// GameScript::SleepEventHandler::ProcessEvent (Game/Script/EventHandlers/BGSGameScriptSleepEventHandler.cpp): sends
// the sleep-stop event to every script registered for it, with a functor that fills in the event's arguments.

class ScrapHeap
{
public:
    void* Allocate(size_t size, size_t alignment);
};

// src: PC_PDB_2019 (MemoryManager, only what the scrap allocator uses)
class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);

    template <class T> friend struct BSTThreadScrapSTLAllocator;
};

extern unsigned int DAT_1438cce00;   // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;  // MemoryManager singleton

// src: RTTI (BSTThreadScrapSTLAllocator<T>: STL allocator over the thread's scrap heap)
template <class T>
struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    template <class Other>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<Other>&) : state(0) {}
    ~BSTThreadScrapSTLAllocator() {}
    T* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        return static_cast<T*>(DAT_1438cc980.GetThreadScrapHeap()->Allocate(count * sizeof(T), 8));
    }
    int state;   // set by the default constructor; copies leave it unset
};

class TESObjectREFR;

// src: PC_PDB_2019
struct TESSleepStopEvent
{
    bool bInterrupted;   // 00
};

template <class Event> class BSTEventSource;

// src: PC_PDB_2019
enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

// src: PC_PDB_2019 (BSTEventSink<Event>)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& arEvent, BSTEventSource<Event>* apSource) = 0;
};

struct TESSleepStartEvent;
struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript
{
    class Variable;
    class IVirtualMachine;

    // src: PC_PDB_2019 (reference counted callback; the count is at +8)
    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor();

        volatile long uiRefCount;   // 08
    };
}

template <class T> class BSScrapArray;
class BSFixedString;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    T& operator*() const { return *pPtr; }

    T* pPtr;
};

// The functor the event handler passes along: it captures the event and the handler.  src: RTTI (lambda_54a6f70c...)
struct SleepStopArgumentsFunctor
{
    const TESSleepStopEvent* pEvent;
    void* pHandler;
};

extern const void* DAT_142d911d8;   // the _Func_impl vtable of that lambda

// std::_Callable_base / _Callable_obj: hold the stored functor.
struct CallableBase
{
    template <class T> CallableBase(T&& aVal) : object(aVal) {}
    SleepStopArgumentsFunctor object;
};
struct Callable : CallableBase
{
    template <class T> Callable(T&& aVal) : CallableBase(aVal) {}
};

// std::_Func_base: the implementation's vtable.
struct FuncImplBase
{
    FuncImplBase(const void* apVtable) : vftable(apVtable) {}

    const void* vftable;
};

// std::_Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<Variable>&>
struct SleepStopArgumentsFuncImpl : FuncImplBase
{
    SleepStopArgumentsFuncImpl(const SleepStopArgumentsFunctor& func,
        const BSTThreadScrapSTLAllocator<SleepStopArgumentsFuncImpl>& al = BSTThreadScrapSTLAllocator<SleepStopArgumentsFuncImpl>())
        : FuncImplBase(&DAT_142d911d8), callee(func), allocator(al)
    {
    }

    Callable callee;
    BSTThreadScrapSTLAllocator<SleepStopArgumentsFuncImpl> allocator;
};

// std::function over the thread scrap heap.  src: PC_PDB_2019
template <class Sig>
class BSTThreadScrapFunction
{
public:
    struct Impl
    {
        virtual void* Copy(void* apWhere) const = 0;
        virtual void* Move(void* apWhere) = 0;
        virtual bool Do_call(BSScrapArray<BSScript::Variable>& arArgs) = 0;
        virtual const void* Target_type() const = 0;
        virtual void Delete_this(bool abDeallocate) = 0;
    };

    BSTThreadScrapFunction(const SleepStopArgumentsFunctor& func)
    {
        BSTThreadScrapSTLAllocator<SleepStopArgumentsFuncImpl> al;
        void* pWhere = al.allocate(1);
        SleepStopArgumentsFuncImpl* ptr = ::new (pWhere) SleepStopArgumentsFuncImpl(func);
        pImpl = reinterpret_cast<Impl*>(ptr);
    }
    ~BSTThreadScrapFunction()
    {
        if (pImpl)
            pImpl->Delete_this(pImpl != reinterpret_cast<Impl*>(this));
    }

    void* space[3];   // small-object storage
    Impl* pImpl;      // 18
};

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019
        class BroadcastEventManager
        {
        public:
            void Broadcast(BSScript::IVirtualMachine& arVM, const BSFixedString& arEventName,
                const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& arArgFunctor,
                const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& arCallback) const;

            void* pData;
        };
    }

    // src: PC_PDB_2019 (layout: two sinks, then the singleton base at +0x10)
    class SleepEventHandler : public BSTEventSink<TESSleepStartEvent>, public BSTEventSink<TESSleepStopEvent>
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const TESSleepStopEvent& arEvt, BSTEventSource<TESSleepStopEvent>*);

        void* pSingletonBase;                                       // 10
        BSTSmartPointer<BSScript::IVirtualMachine> spVM;            // 18
        Internal::BroadcastEventManager EventManager;               // 20
    };
}

extern BSFixedString DAT_145add060;   // the script event's name

BSEventNotifyControl GameScript::SleepEventHandler::ProcessEvent(const TESSleepStopEvent& arEvt, BSTEventSource<TESSleepStopEvent>*)
{
    SleepStopArgumentsFunctor functor = { &arEvt, this };
    BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)> argFunctor(functor);
    EventManager.Broadcast(*spVM, DAT_145add060, argFunctor, BSTSmartPointer<BSScript::IStackCallbackFunctor>());
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_141353e70
