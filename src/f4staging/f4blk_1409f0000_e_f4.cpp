// src/f4staging/f4blk_1409f0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <string>
#include <new>
#include <intrin.h>
#include <cstdint>

// @f4 0x1409fe280
namespace f4m_1409fe280 {
class PipboyCompanionService;
extern PipboyCompanionService* DAT_145a5fe10;
// src: modding community, multiple-empty-base singleton hierarchy
 template<class T>class BSTSingletonSDMOpStaticBuffer {};
template<class T,class Buffer>class BSTSDMTraits {public:typedef T value_type;};
template<class Traits>class BSTSingletonSDMBase:public Traits,public BSTSingletonSDMOpStaticBuffer<typename Traits::value_type> {};
template<class T,template<class>class Op>class BSTSingletonSDM:public BSTSingletonSDMBase<BSTSDMTraits<T,Op<T> > > {
public:BSTSingletonSDM(){DAT_145a5fe10=static_cast<T*>(this);}
};namespace OnCompanionDisconnected {struct Event;}
template<class Event>class BSTEventSink {public:virtual ~BSTEventSink();};
class BSCompanionConnection;
class BSCompanionIListener {public:static BSCompanionIListener* Create();};
unsigned char* InitializeBSCompanionThread(unsigned char*);
class BSThread {
public:const void* vtable;unsigned char threadState[72];
};
class BSCompanionThread:public BSThread {
public:void* pThreadFuncCb;void* pThreadFuncArg;
    BSCompanionThread(){InitializeBSCompanionThread(reinterpret_cast<unsigned char*>(this));}
};
class BSSemaphore {
public:HANDLE handle;BSSemaphore(long initial=0,long maximum=1):handle(CreateSemaphoreA(0,initial,maximum,0)){}
};
class InitializedSpinLock:public BSSpinLock {public:InitializedSpinLock(){owningThread=0;lockCount=0;}};
template<class T>class BSCompanionService:public BSTSingletonSDM<T,BSTSingletonSDMOpStaticBuffer>,public BSTEventSink<OnCompanionDisconnected::Event> {
public:
    virtual ~BSCompanionService();
    InitializedSpinLock ConnectionLock;BSCompanionConnection* pConnection;std::string Settings;
    BSCompanionIListener* pListener;BSCompanionThread ServiceThread;bool bShouldRun;
    BSCompanionThread ReceiveThread;BSSemaphore ReceiveStartSemaphore,ReceiveEndSemaphore;
    BSCompanionThread SendThread;BSSemaphore SendStartSemaphore,SendEndSemaphore;volatile bool bShouldCleanConnection;
    BSCompanionService();
};
class PipboyCompanionService:public BSCompanionService<PipboyCompanionService> {};
// src: PC_PDB_2019 0x1409fe280
template<>BSCompanionService<PipboyCompanionService>::BSCompanionService():ConnectionLock(),pConnection(0),pListener(BSCompanionIListener::Create()),bShouldRun(false){}
}   // namespace f4m_1409fe280

// @f4 0x1409fea70
namespace f4m_1409fea70 {
// The memory context of the calling thread: allocations are tagged with it.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for the lifetime of the scope.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class PipboyCompanionService;

template <class T>
class BSCompanionService {
public:
    static void InitSDM();
    void Initialize();
};

class PipboyCompanionService : public BSCompanionService<PipboyCompanionService> {
public:
    PipboyCompanionService();
};

extern PipboyCompanionService* DAT_145a5fe10;
extern char DAT_145a5fe20[];

// src: PC_PDB_2019 0x1409fea70
template <>
void BSCompanionService<PipboyCompanionService>::InitSDM() {
    MemoryContextScope scope(0);
    if (!DAT_145a5fe10)
        DAT_145a5fe10 = new (DAT_145a5fe20) PipboyCompanionService();
    DAT_145a5fe10->Initialize();
}
}   // namespace f4m_1409fea70

// @f4 0x1409feca0
namespace f4m_1409feca0 {
extern "C" {
__declspec(dllimport) unsigned long WaitForSingleObject(void* aHandle, unsigned long aTimeout);
__declspec(dllimport) long ReleaseSemaphore(void* aHandle, long aReleaseCount, long* aPreviousCount);
}

extern "C" void FUN_1400244d0(BSSpinLock* apLock, const char* apName) throw(); // BSSpinLock::Lock  // src: PDB 1.10.155

struct BSCompanionConnection;

extern "C" void FUN_141b0b2d0(BSCompanionConnection* apConnection, const unsigned char* apData, size_t auiSize, char aResult) throw();

struct BSCompanionConnection // src: PDB 1.10.155
{
    void** vtable; // 0x00
};

struct GameString {
    union {
        char buffer[0x10];
        const char* ptr;
    } data;
    size_t length;   // 0x10
    size_t capacity; // 0x18

    const char* c_str() const
    {
        return capacity >= 0x10 ? data.ptr : data.buffer;
    }
};

struct CompanionService // src: PDB 1.10.155
{
    void** vtable;                        // 0x00
    char pad08[4];                        // 0x08
    BSSpinLock ConnectionLock;            // 0x0c
    char pad14[4];                        // 0x14
    BSCompanionConnection* pConnection;   // 0x18
    GameString Settings;                  // 0x20
    char pad40[0xD0];                     // 0x40
    void* ReceiveStartSemaphore;          // 0x110
    void* ReceiveEndSemaphore;            // 0x118
    char pad120[0x60];                    // 0x120
    void* SendStartSemaphore;             // 0x180
    void* SendEndSemaphore;               // 0x188
    volatile bool bShouldCleanConnection; // 0x190
};

// Holds the connection lock for the duration of a scope.
struct ConnectionLockGuard
{
    BSSpinLock* pLock;

    ConnectionLockGuard(CompanionService* apService) throw() : pLock(&apService->ConnectionLock)
    {
        FUN_1400244d0(pLock, nullptr);
    }

    ~ConnectionLockGuard() throw()
    {
        if (pLock != nullptr) {
            uint32_t uiLockCount = pLock->lockCount;
            uint32_t uiRemaining = uiLockCount - 1;
            if (uiRemaining == 0) {
                pLock->owningThread = uiRemaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&pLock->lockCount, uiRemaining, uiLockCount);
            } else {
                _InterlockedDecrement((long*)&pLock->lockCount);
            }
        }
    }
};

// BSCompanionService<PipboyCompanionService>::ProcessConnection  // src: PDB 1.10.155
char FUN_1409feca0(CompanionService* thisPtr, BSCompanionConnection* apConnection)
{
    if (thisPtr->bShouldCleanConnection) {
        WaitForSingleObject(thisPtr->ReceiveEndSemaphore, 0xFFFFFFFF);
        WaitForSingleObject(thisPtr->SendEndSemaphore, 0xFFFFFFFF);

        ConnectionLockGuard connectionGuard(thisPtr);

        BSCompanionConnection* oldConnection = thisPtr->pConnection;
        if (oldConnection != nullptr)
            ((void (**)(BSCompanionConnection*, int))oldConnection->vtable)[0](oldConnection, 1);

        thisPtr->pConnection = nullptr;
        thisPtr->bShouldCleanConnection = false;
    }

    if (thisPtr->pConnection != nullptr) {
        FUN_141b0b2d0(apConnection, nullptr, 0, 2);
        return 0;
    }

    {
        ConnectionLockGuard connectionGuard(thisPtr);

        const GameString* pSettings = &thisPtr->Settings;
        thisPtr->pConnection = apConnection;
        FUN_141b0b2d0(apConnection, (const unsigned char*)pSettings->c_str(), thisPtr->Settings.length, 1);
    }

    ((void (**)(CompanionService*))thisPtr->vtable)[2](thisPtr);
    BSCompanionConnection* connection = thisPtr->pConnection;
    ((void (**)(BSCompanionConnection*, CompanionService*))connection->vtable)[3](connection, thisPtr);

    ReleaseSemaphore(thisPtr->ReceiveStartSemaphore, 1, nullptr);
    ReleaseSemaphore(thisPtr->SendStartSemaphore, 1, nullptr);

    ((void (**)(CompanionService*))thisPtr->vtable)[4](thisPtr);
    return 1;
}
}   // namespace f4m_1409feca0

// @f4 0x1409fefc0
namespace f4m_1409fefc0 {
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long lReleaseCount, long* lpPreviousCount);

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

class BSCompanionThread {
public:
    uint64_t m_data[12];
    void Close();
};

struct Helper18 {
    virtual ~Helper18();
    virtual bool VF1();
    virtual void VF2();
};

struct Helper40 {
    virtual ~Helper40();
};

class Target_1409fefc0 {
public:
    uint64_t m_unk00;
    uint32_t m_unk08;
    BSSpinLock m_lock;
    uint32_t m_unk14;
    Helper18* m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    Helper40* m_unk40;
    BSCompanionThread m_thread48;
    bool m_unkA8;
    BSCompanionThread m_threadB0;
    void* m_sem110;
    uint64_t m_unk118;
    BSCompanionThread m_thread120;
    void* m_sem180;

    void Shutdown();
};

void Target_1409fefc0::Shutdown() {
    m_unkA8 = false;
    {
        LockGuard guard(&m_lock);
        if (m_unk18 && m_unk18->VF1()) {
            m_unk18->VF2();
        }
    }
    ReleaseSemaphore(m_sem110, 1, 0);
    ReleaseSemaphore(m_sem180, 1, 0);
    m_threadB0.Close();
    m_thread120.Close();
    m_thread48.Close();
    if (m_unk40) {
        delete m_unk40;
    }
}
}   // namespace f4m_1409fefc0
