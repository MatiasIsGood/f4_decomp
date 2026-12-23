#include "f4_common.h"
#include "MemoryManager.h"

extern char DAT_1438cc980[];                                  // MemoryManager::cbuffer (PC_PDB_2019 data name)
extern unsigned int DAT_1438cce00;                            // MemoryManager::uiinitFence
void FUN_141b0f450(char* apBuffer, unsigned int* apInitFence); // MemoryManager::UpdateInitState

inline MemoryManager& QMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

inline void __cdecl operator delete(void* apMemory) throw() { QMemoryManager().Deallocate(apMemory, false); }

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pString;
};

namespace bnet
{
    enum BNetError
    {
        BNET_ERROR_NONE
    };

    namespace _impl
    {
        class AsyncOperation;

        template <class T, class E>
        class Observable;

        template <class T_Observable>
        class Observer
        {
        public:
            ~Observer() { Release(); }
            void Release();

            T_Observable* pObservable;
        };
    }

    class AsyncOperationProxy
    {
    public:
        _impl::Observer<_impl::Observable<_impl::AsyncOperation, BNetError> > kObserver;  // 00
        uint64_t uiUnk08;
        uint64_t uiUnk10;
        uint64_t uiUnk18;
    };
}

namespace BSPlatform
{
    class BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequestBase() {}

        void* FUN_142593e80(unsigned int auiFlags);

        bnet::AsyncOperationProxy asyncProxy;  // 08
        __int64 iCreateTime;                   // 28
        BSFixedString sName;                   // 30
        unsigned int uNameCrc32;               // 38
    };
}

// src: PC_PDB_2019 0x142593e80
// Q14: BSPlatform::BSAsyncRequestBase::`scalar deleting destructor' (compiler-generated), written by hand
void* BSPlatform::BSAsyncRequestBase::FUN_142593e80(unsigned int auiFlags)
{
    this->BSAsyncRequestBase::~BSAsyncRequestBase();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
