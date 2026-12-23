// src/f4staging/f4blk_1420f0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420f8090
namespace f4m_1420f8090 {
extern const void* const DAT_142eb4840[];   // Scaleform::GFx::StateBagImpl vtable
extern const void* const DAT_142eb4848[];   // Scaleform::GFx::StateBagImpl vtable for StateBag
extern const void* const DAT_142eb4870[];   // Scaleform::GFx::StateBagImpl vtable for LogBase

namespace Scaleform
{
    // src: Scaleform GFx SDK (Kernel/SF_RefCount.h)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;   // 08
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: Scaleform GFx SDK (Kernel/SF_RefCount.h)
    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr& operator=(C* pobj)
        {
            if (pobj)
                pobj->AddRef();
            if (pObject)
                pObject->Release();
            pObject = pobj;
            return *this;
        }

        C* pObject;
    };

    // src: Scaleform GFx SDK (Kernel/SF_Atomic.h)
    class Lock
    {
    public:
        Lock(unsigned spinCount = 0);

        struct CriticalSection
        {
            void* DebugInfo;
            long LockCount;
            long RecursionCount;
            void* OwningThread;
            void* LockSemaphore;
            unsigned __int64 SpinCount;
        };
        CriticalSection cs;
    };

namespace GFx
{
    class Log;

    template <class C, int Stat>
    class __declspec(novtable) RefCountBase : public RefCountVImpl
    {
    public:
        RefCountBase() { *reinterpret_cast<const void* const**>(this) = DAT_142eb4840; }
    };

    // src: Scaleform GFx SDK (GFx/GFx_Loader.h)
    class __declspec(novtable) StateBag
    {
    public:
        StateBag() { *reinterpret_cast<const void* const**>(this) = DAT_142eb4848; }
        virtual StateBag* GetStateBagImpl() const;
    };

    // src: Scaleform GFx SDK (GFx/GFx_Log.h)
    template <class C>
    class __declspec(novtable) LogBase
    {
    public:
        LogBase() { *reinterpret_cast<const void* const**>(this) = DAT_142eb4870; }
        virtual Log* GetLog() const;
    };

    // src: PC_PDB_2019 0x1420f8090 (Scaleform/GFx/GFx_PlayerImpl.cpp)
    class __declspec(novtable) StateBagImpl : public RefCountBase<StateBagImpl, 2>, public StateBag, public LogBase<StateBagImpl>
    {
    public:
        StateBagImpl(StateBagImpl* pdelegate);

        struct StatePtrHashSet
        {
            StatePtrHashSet() : pTable(0) {}
            void* pTable;
        };

        Ptr<StateBagImpl> pDelegate;   // 20
        StatePtrHashSet States;        // 28
        Lock StateLock;                // 30
    };

    // src: PC_PDB_2019 0x1420f8090
    StateBagImpl::StateBagImpl(StateBagImpl* pdelegate)
    {
        pDelegate = pdelegate;
    }
}
}
}   // namespace f4m_1420f8090
