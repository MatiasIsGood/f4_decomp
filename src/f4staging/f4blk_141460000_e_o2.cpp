// src/f4staging/f4blk_141460000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include <new>
#include <stdlib.h>
#include <functional>
#include <stdio.h>
#include <wchar.h>
#include <math.h>

// @f4 0x14146e290
namespace f4m_14146e290 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_14146e290
{
	explicit ScopedMemoryContext_14146e290(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
	~ScopedMemoryContext_14146e290() throw() { DAT_146a8c9c0 = saved; }

	uint32_t saved;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_14146e290
{
	explicit BSAutoLock_14146e290(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
	~BSAutoLock_14146e290() throw()
	{
		if (lock)
		{
			uint32_t expected = lock->lockCount;
			uint32_t count = expected - 1;
			if (count == 0)
			{
				lock->owningThread = 0;
				_mm_mfence();
				_InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
			}
			else
			{
				_InterlockedDecrement((long*)&lock->lockCount);
			}
		}
	}

	BSSpinLock* lock;
};

struct Request_14146e290
{
	void* source;
	uint32_t value;
	uint8_t flag;
};

struct Handle_14146e290
{
	void* object;
};

struct Owner_14146e290
{
	char pad[0x70];
	BSSpinLock lock;        // 0x70
	char pad78[0x90 - 0x78];
	char table[1];          // 0x90

	void FUN_14146e290(uint32_t value, Handle_14146e290* source);
};

void FUN_141471b80(void* table, Request_14146e290* request) throw();

void Owner_14146e290::FUN_14146e290(uint32_t value, Handle_14146e290* source)
{
	if (source->object) {
		ScopedMemoryContext_14146e290 memoryContext(0x12);
		BSAutoLock_14146e290 guard(&lock);
		Request_14146e290 request;
		request.source = source->object;
		request.value = value;
		request.flag = 0;
		FUN_141471b80(table, &request);
	}
}
}   // namespace f4m_14146e290

// @f4 0x14146e990
namespace f4m_14146e990 {
class BSStorage {
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual int Seek(size_t, int) const;
    virtual int Read(size_t, void*) const;
    template<class T> int Read(T& value) const {
        __declspec(align(8)) T stored;
        int result = Read(sizeof(T), &stored);
        if (!result) value = stored;
        return result;
    }
};

struct TimerErrorContext {
    unsigned& stackID;
    int& timeOffset;
    unsigned& currentTime;
};
struct CachedErrorMessage {
    const void* vftable;
    const TimerErrorContext* Functor;
    BSFixedString sCachedValue;
};
extern void FUN_14270a120(CachedErrorMessage*);
extern void FUN_14270a140(CachedErrorMessage*);
extern void FUN_141b41ca0(BSFixedString*);
extern void FUN_141b41e60(BSFixedString*);
extern const void* DAT_142db59c8;
extern const void* DAT_142db59e0;
namespace BSScript {
    class IVirtualMachine;
    struct VMOps {
        void (*destroy)(IVirtualMachine*, unsigned);
        void* otherMethods[60];
        void (*PostCachedErrorToLogger)(IVirtualMachine*, const CachedErrorMessage&, unsigned);
    };
    class IVirtualMachine {
    public:
        const VMOps* vtable;
        long refCount;
        void post(const TimerErrorContext& context, const void* type) {
            CachedErrorMessage message;
            FUN_14270a120(&message);
            message.vftable = type;
            message.Functor = &context;
            FUN_141b41ca0(&message.sCachedValue);
            vtable->PostCachedErrorToLogger(this, message, 1);
            FUN_141b41e60(&message.sCachedValue);
            FUN_14270a140(&message);
        }
    };
}
class VMPointer {
public:
    BSScript::IVirtualMachine* pData;
    VMPointer(BSScript::IVirtualMachine* p) : pData(p) {
        if (p) _InterlockedIncrement(&p->refCount);
    }
    VMPointer(const VMPointer& rhs) : pData(rhs.pData) {
        if (pData) _InterlockedIncrement(&pData->refCount);
    }
};
template<class T> class GreaterThanOperator {};
class BSTDefaultBinaryHeap;
extern unsigned FUN_141473ff0(void*, unsigned);
extern const void* DAT_142c4a948;
extern const void* DAT_142c496c8;
template<class T, class C, class H> class BSTPriorityQueue : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Push(const T& timer) {
        struct ArrayFunctor {
            const void* vftable;
            BSTArrayHeapAllocator* allocator;
        } functor = {&DAT_142c4a948, this};
        unsigned index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vftable = &DAT_142c496c8;
        if (index != ~0u) {
            new (static_cast<T*>(data) + index) T(timer);
            FUN_141473ff0(this, index);
        }
    }
};

namespace GameScript {
class TimerEventHandler {
    void* eventHandlerVtable;
    void* singletonBase;
    class GameVM* rGameVM;
    VMPointer pVM;
    struct WaitingTimer {
        unsigned uiTargetTime;
        unsigned uiStackID;
        VMPointer pVM;
    };
    typedef BSTPriorityQueue<WaitingTimer, GreaterThanOperator<WaitingTimer>, BSTDefaultBinaryHeap> WaitingQueue;
    bool LoadWaitingTimer(const BSStorage&, unsigned, unsigned, WaitingQueue&);
};

// src: PC_PDB_2019 0x14146e990
bool TimerEventHandler::LoadWaitingTimer(const BSStorage& aStorage, unsigned auiCurTime, unsigned auiMaxTime, WaitingQueue& arTargetQueue)
{
    int itimeOffset = 0;
    unsigned uistackID = 0;
    bool loaded = aStorage.Read(itimeOffset) == 0 && aStorage.Read(uistackID) == 0;
    if (loaded) {
        if (auiMaxTime && static_cast<unsigned>(abs(itimeOffset)) > auiMaxTime) {
            TimerErrorContext context = {uistackID, itimeOffset, auiCurTime};
            pVM.pData->post(context, &DAT_142db59c8);
            itimeOffset = 1000;
        } else if (itimeOffset < 0 && static_cast<unsigned>(-itimeOffset) > auiCurTime) {
            TimerErrorContext context = {uistackID, itimeOffset, auiCurTime};
            pVM.pData->post(context, &DAT_142db59e0);
            itimeOffset = 1000;
        }
        BSScript::IVirtualMachine* vm = pVM.pData;
        WaitingTimer timer = {auiCurTime + itimeOffset, uistackID, vm};
        arTargetQueue.Push(timer);
        if (vm && !_InterlockedDecrement(&vm->refCount))
            vm->vtable->destroy(vm, 1);
    }
    return loaded;
}
}
}   // namespace f4m_14146e990

// @f4 0x14146ebf0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14146ebf0 {
#define BSTARRAY_SPECIAL_MEMBERS

// MemoryManager's shared buffer and its initialisation fence.
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// The four class vtables the code stores.
extern const unsigned char DAT_142c496c8[];
extern const unsigned char DAT_142c4a948[];
extern const unsigned char DAT_142db59f8[];
extern const unsigned char DAT_142db5a10[];
extern const unsigned char DAT_142db5a28[];

extern void FUN_141b0f450(void * apBuffer, unsigned int * apFence);          // MemoryManager::UpdateInitState  src: PDB 1.10.155
extern void * FUN_141b0efd0(void * apPool, size_t auiSize, unsigned int auiAlign, bool abAligned);  // MemoryManager::Allocate  src: PDB 1.10.155
extern void FUN_141b0f2e0(void * apPool, void * apMemory, bool abAligned);   // MemoryManager::Deallocate  src: PDB 1.10.155
extern void FUN_14270a120(void * apError);                                  // BSScript::ICachedErrorMessage::ICachedErrorMessage  src: PDB 1.10.155
extern void FUN_14270a140(void * apError);                                  // BSScript::ICachedErrorMessage::~ICachedErrorMessage  src: PDB 1.10.155
extern void FUN_141b41ca0(void * apString);                                 // BSFixedString::BSFixedString  src: PDB 1.10.155
extern void FUN_141b41e60(void * apString);                                 // BSFixedString::~BSFixedString  src: PDB 1.10.155
extern void * FUN_141473080(void * apTimer, unsigned int auiFlags);         // GameScript::Internal::ScriptTimer::`scalar deleting destructor'  src: PDB 1.10.155
extern void FUN_1414740b0(void * apHeap, unsigned int auiIndex);            // BSTBinaryHeap<...ScriptTimer...>::MoveUp  src: PDB 1.10.155

// Reference-count policy tag of the engine's smart pointer.  src: PDB 1.10.155
struct BSTSmartPointerIntrusiveRefCount
{
};

// BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>: one raw pointer, reference counted.  src: PDB 1.10.155
template <class T, class TRefCountPolicy>
class BSTSmartPointer
{
public:
    T * pPtr;
};

// BSTArray<T,BSTArrayHeapAllocator>: the heap block, the element count, then the size.  src: PDB 1.10.155
template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
};

// BSTBinaryHeap<T,TCompare,TAllocator>: a comparer and the heap's array.  src: PDB 1.10.155
template <class T, class TCompare, class TAllocator>
class BSTBinaryHeap : public TCompare
{
public:
    BSTArray<T, TAllocator> HeapArray;
};

// BSTDefaultBinaryHeap<T,TCompare>  src: PDB 1.10.155
template <class T, class TCompare>
class BSTDefaultBinaryHeap : public BSTBinaryHeap<T, TCompare, BSTArrayHeapAllocator>
{
};

// BSTPriorityQueue<T,TCompare,THheap>  src: PDB 1.10.155
template <class T, class TCompare, template <class, class> class THeap>
class BSTPriorityQueue : public THeap<T, TCompare>
{
};

namespace BSScript
{
    class Object;

    // BSScript::Object: a Papyrus object. Only the reference counting is needed here.  src: PDB 1.10.155
    class Object
    {
    public:
        void IncRef();              // src: PDB 1.10.155
        unsigned int DecRef();      // src: PDB 1.10.155
        ~Object();                  // src: PDB 1.10.155
    };

    // A cached error message: the vtable, then the captured values its message is built from.  src: PDB 1.10.155
    class ICachedErrorMessage
    {
    public:
        void * __vftable;
        void * pCaptures;
    };

    // BSScript::ErrorLogger::Severity  src: PDB 1.10.155
    enum ErrorSeverity
    {
        ERR_WARNING = 1,
        ERR_ERROR = 2
    };
}

// BSStorage: the save-game byte stream.  src: PDB 1.10.155
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize();
    virtual unsigned __int64 GetPosition();
    virtual int Seek(__int64 aiOffset, int aeSeekMode);
    virtual int Read(unsigned __int64 auiSize, unsigned __int8 * apBuffer) const;
    virtual int Write(unsigned __int64 auiSize, const unsigned __int8 * apBuffer);
};

// BSScript::IVirtualMachine: the Papyrus virtual machine.  src: PDB 1.10.155
namespace BSScript
{
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void SetLoader(void * apLoader);
        virtual void SetLinkedCallback(void * apCallback);
        virtual void Update(float afInterval);
        virtual void UpdateTasklets(float afInterval);
        virtual void SetOverstressed(bool abOverstressed);
        virtual bool IsCompletelyFrozen();
        virtual bool RegisterObjectType(unsigned int auiType, const char * apName);
        virtual bool GetScriptObjectType(const void * apName, void * apResult);
        virtual bool GetScriptObjectType_2(unsigned int auiType, void * apResult);
        virtual bool GetScriptObjectTypeNoLoad(const void * apName, void * apResult);
        virtual bool GetScriptObjectTypeNoLoad_2(unsigned int auiType, void * apResult);
        virtual bool GetTypeIDForScriptObject(const void * apName, unsigned int * apuiType);
        virtual void GetScriptObjectsWithATypeID(void * apTypes);
        virtual bool GetParentNativeType(const void * apName, void * apResult);
        virtual bool TypeIsValid(const void * apName);
        virtual bool ReloadType(const char * apName);
        virtual void TasksToJobs(void * apJobs);
        virtual void CalculateFullReloadList(const void * apTypes, void * apReloadList);
        virtual bool GetScriptStructType(const void * apName, void * apResult);
        virtual bool GetScriptStructTypeNoLoad(const void * apName, void * apResult);
        virtual bool GetChildStructTypes(const void * apName, void * apTypes);
        virtual bool CreateObject(const void * apName, const void * apInitialValues, void * apResult);
        virtual bool CreateObject_2(const void * apName, void * apResult);
        virtual bool CreateStruct(const void * apName, void * apResult);
        virtual bool CreateArray(const void * apElementType, unsigned int auiSize, void * apResult);
        virtual bool CreateArray_2(int aeElementType, const void * apStructName, unsigned int auiSize, void * apResult);
        virtual bool BindNativeMethod(void * apFunction);
        virtual void SetCallableFromTasklets(const char * apClass, const char * apFunction, const char * apParams, bool abAllowed);
        virtual void SetCallableFromTasklets_2(const char * apClass, const char * apFunction, bool abAllowed);
        virtual void ForEachBoundObject(unsigned __int64 auiHandle, const void * apFunction);
        virtual bool FindBoundObject(unsigned __int64 auiHandle, const char * apName, bool abExpected, void * apResult, bool abWait);
        virtual void MoveBoundObjects(unsigned __int64 auiFrom, unsigned __int64 auiTo);
        virtual void ResetAllBoundObjects(unsigned __int64 auiHandle);
        virtual bool CastObject(const void * apObject, const void * apTargetType, void * apResult);
        virtual void SetPropertyValue(const void * apObject, const char * apName, const void * apValue, const void * apCallback);
        virtual void GetPropertyValue(const void * apObject, const char * apName, const void * apCallback);
        virtual bool GetVariableValue(const void * apObject, unsigned int auiIndex, void * apValue);
        virtual bool GetVariableValue_2(unsigned __int64 auiHandle, const void * apName, unsigned int auiIndex, void * apValue);
        virtual bool HandleImplementsEvent(unsigned __int64 auiHandle, const void * apName);
        virtual void AddEventRelay(unsigned __int64 auiHandle, const void * apName, const void * apCallback);
        virtual void RemoveEventRelay(unsigned __int64 auiHandle, const void * apName, const void * apCallback);
        virtual void RemoveAllEventRelays(const void * apCallback);
        virtual void SendEvent(unsigned __int64 auiHandle, const void * apName, const void * apGetArgs, const void * apGetResult, const void * apCallback);
        virtual void DispatchStaticCall(const void * apClass, const void * apFunction, const void * apGetArgs, const void * apCallback);
        virtual void DispatchMethodCall(const void * apObject, const void * apFunction, const void * apGetArgs, const void * apCallback);
        virtual void DispatchMethodCall_2(unsigned __int64 auiHandle, const void * apClass, const void * apFunction, const void * apGetArgs, const void * apCallback);
        virtual void DispatchUnboundMethodCall(unsigned __int64 auiHandle, const void * apBound, const void * apFunction, const void * apGetArgs, const void * apCallback);
        virtual bool IsWaitingOnLatent(unsigned int auiTasklet);
        virtual void ReturnFromLatent(unsigned int auiTasklet, const void * apValue);
        virtual void * GetErrorLogger();
        virtual void * GetObjectHandlePolicy();
        virtual const void * GetObjectHandlePolicy_2();
        virtual void * GetObjectBindPolicy();
        virtual const void * GetObjectBindPolicy_2();
        virtual void * GetSavePatcherInterface();
        virtual void RegisterForLogEvent(void * apSink);
        virtual void UnregisterForLogEvent(void * apSink);
        virtual void RegisterForStatsEvent(void * apSink);
        virtual void UnregisterForStatsEvent(void * apSink);
        virtual void PostCachedErrorToLogger(ICachedErrorMessage * apError, unsigned int auiType, unsigned int auiSeverity);
        virtual void PostCachedErrorToLogger_2(ICachedErrorMessage * apError, unsigned int auiSeverity);
    };

    // BSScript::IVMSaveLoadInterface: object save handles.  src: PDB 1.10.155
    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual bool SaveGame(BSStorage * apStorage, const void * apReaderWriter, bool abClean);
        virtual bool LoadGame(const BSStorage * apStorage, const void * apReaderWriter, bool * apbValid, bool * apbDataValid);
        virtual void MarkSaveInvalid(BSStorage * apStorage);
        virtual unsigned short GetSaveGameVersion();
        virtual void CleanupSave();
        virtual void CleanupLoad();
        virtual void DropAllRunningData();
        virtual unsigned __int64 GetSaveHandleForObject(const Object * apObject);
        virtual void SetSaveHandleForObject(const Object * apObject, unsigned __int64 auiHandle);
        virtual bool GetObjectBySaveHandle(unsigned __int64 auiHandle, const void * apType, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> * apResult);
        virtual bool GetObjectBySaveHandle_2(unsigned __int64 auiHandle, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> * apResult) const;
    };
}

namespace GameScript
{
    namespace Internal
    {
        // GameScript::Internal::ScriptTimer: one queued timer.  src: PC_PDB_2019 0x14146ebf0
        class ScriptTimer
        {
        public:
            ~ScriptTimer();

            volatile long uiRefCount;
            unsigned int uiTargetTime;
            unsigned int uiTimerID;
            BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> pObject;
        };
    }
}

// GameScript::TimerEventHandler  src: PC_PDB_2019 0x14146ebf0
namespace GameScript
{
    class GameVM;

    class TimerEventHandler
    {
    public:
        // Orders the queued timers by their target time.  src: PC_PDB_2019 0x14146ebf0
        struct ScriptTimerCompare
        {
        };

        typedef BSTPriorityQueue<BSTSmartPointer<Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>,
                                 ScriptTimerCompare, BSTDefaultBinaryHeap> ScriptTimerQueue;

        void * __vftable;                                                       // 0x00
        void * pUnk08;                                                          // 0x08
        GameVM * rGameVM;                                                       // 0x10
        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;   // 0x18

    private:
        bool LoadTimer(BSStorage const & aStorage, BSScript::IVMSaveLoadInterface const & aSaveLoadInterface,
                       unsigned int auiCurTime, unsigned int auiMaxTime, ScriptTimerQueue & arTargetQueue,
                       bool & arDataValid);
    };
}

// The stack image the function builds: the read buffers and the three cached error messages it posts.
struct LoadTimerLocals
{
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> pscriptObject;  // +0x00
    unsigned int uiTimerID;                                                            // +0x08
    int iPad0c;                                                                        // +0x0c
    int iTimeOffsetRead;                                                               // +0x10
    unsigned __int64 uiobjectSaveID;                                                   // +0x18
    BSScript::ICachedErrorMessage maxTimeError;                                        // +0x20
    BSFixedString maxTimeErrorText;                                                    // +0x30
    BSScript::ICachedErrorMessage lookupError;                                         // +0x38
    BSFixedString lookupErrorText;                                                     // +0x48
    BSScript::ICachedErrorMessage expiredError;                                        // +0x50
    BSFixedString expiredErrorText;                                                    // +0x60
    void * apLookupCaptures[1];                                                        // +0x68
    unsigned __int64 uiSaveIDRead;                                                     // +0x70
    // The allocator functor handed to BSTArrayBase::AddUninitialized, as the array builds it.
    struct
    {
        const void * pVftable;                                                         // +0x78
        void * pAllocator;                                                             // +0x80
    } arrayFunctor;
    void * apMaxTimeCaptures[3];                                                       // +0x88
    void * apExpiredCaptures[3];                                                       // +0xa0
};

// src: PC_PDB_2019 0x14146ebf0
bool GameScript::TimerEventHandler::LoadTimer(BSStorage const & aStorage,
                                              BSScript::IVMSaveLoadInterface const & aSaveLoadInterface,
                                              unsigned int auiCurTime, unsigned int auiMaxTime,
                                              GameScript::TimerEventHandler::ScriptTimerQueue & arTargetQueue,
                                              bool & arDataValid)
{
    int itimeOffset = 0;
    LoadTimerLocals locals;

    locals.uiobjectSaveID = 0;
    if (aStorage.Read(4, (unsigned __int8 *)&locals.iTimeOffsetRead) == 0)
    {
        itimeOffset = locals.iTimeOffsetRead;
        if (aStorage.Read(4, (unsigned __int8 *)&locals.uiTimerID) == 0)
        {
            if (aStorage.Read(8, (unsigned __int8 *)&locals.uiSaveIDRead) == 0)
            {
                locals.uiobjectSaveID = locals.uiSaveIDRead;
                locals.pscriptObject.pPtr = nullptr;

                if (aSaveLoadInterface.GetObjectBySaveHandle_2(locals.uiobjectSaveID, &locals.pscriptObject))
                {
                    if (auiMaxTime != 0 && (unsigned int)abs(itimeOffset) > auiMaxTime)
                    {
                        BSScript::IVirtualMachine * pVM = this->pVM.pPtr;
                        locals.apMaxTimeCaptures[0] = &locals.pscriptObject;
                        locals.apMaxTimeCaptures[1] = &itimeOffset;
                        locals.apMaxTimeCaptures[2] = &auiCurTime;
                        FUN_14270a120(&locals.maxTimeError);
                        locals.maxTimeError.__vftable = (void *)DAT_142db59f8;
                        locals.maxTimeError.pCaptures = locals.apMaxTimeCaptures;
                        FUN_141b41ca0(&locals.maxTimeErrorText);
                        pVM->PostCachedErrorToLogger_2(&locals.maxTimeError, BSScript::ERR_WARNING);
                        FUN_141b41e60(&locals.maxTimeErrorText);
                        FUN_14270a140(&locals.maxTimeError);
                        itimeOffset = 1000;
                    }
                    else if (itimeOffset < 0 && (unsigned int)-itimeOffset > auiCurTime)
                    {
                        BSScript::IVirtualMachine * pVM = this->pVM.pPtr;
                        locals.apExpiredCaptures[0] = &locals.pscriptObject;
                        locals.apExpiredCaptures[1] = &itimeOffset;
                        locals.apExpiredCaptures[2] = &auiCurTime;
                        FUN_14270a120(&locals.expiredError);
                        locals.expiredError.__vftable = (void *)DAT_142db5a10;
                        locals.expiredError.pCaptures = locals.apExpiredCaptures;
                        FUN_141b41ca0(&locals.expiredErrorText);
                        pVM->PostCachedErrorToLogger_2(&locals.expiredError, BSScript::ERR_WARNING);
                        FUN_141b41e60(&locals.expiredErrorText);
                        FUN_14270a140(&locals.expiredError);
                        itimeOffset = 1000;
                    }

                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    GameScript::Internal::ScriptTimer * pNewTimer = (GameScript::Internal::ScriptTimer *)
                        FUN_141b0efd0(DAT_1438cc980, sizeof(GameScript::Internal::ScriptTimer), 0, false);
                    GameScript::Internal::ScriptTimer * pTimer;
                    if (pNewTimer != nullptr)
                    {
                        unsigned int uiTargetTime = itimeOffset + auiCurTime;
                        pNewTimer->uiRefCount = 0;
                        pNewTimer->uiTargetTime = uiTargetTime;
                        pNewTimer->uiTimerID = locals.uiTimerID;
                        pNewTimer->pObject.pPtr = locals.pscriptObject.pPtr;
                        if (locals.pscriptObject.pPtr != nullptr)
                            locals.pscriptObject.pPtr->IncRef();
                        _InterlockedIncrement(&pNewTimer->uiRefCount);
                        pTimer = pNewTimer;
                    }
                    else
                    {
                        pTimer = nullptr;
                    }

                    locals.arrayFunctor.pVftable = (const void *)DAT_142c4a948;
                    locals.arrayFunctor.pAllocator = &arTargetQueue.HeapArray;
                    unsigned int uiNewIndex = arTargetQueue.HeapArray.AddUninitialized(
                        *(BSTArrayBase::IAllocatorFunctor *)&locals.arrayFunctor,
                        arTargetQueue.HeapArray.capacity, 8);
                    locals.arrayFunctor.pVftable = (const void *)DAT_142c496c8;
                    if (uiNewIndex != 0xFFFFFFFF)
                    {
                        BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> * pSlot =
                            (BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> *)
                            arTargetQueue.HeapArray.data + uiNewIndex;
                        if (pSlot != nullptr)
                        {
                            pSlot->pPtr = pTimer;
                            if (pTimer != nullptr)
                                _InterlockedIncrement(&pTimer->uiRefCount);
                        }
                        FUN_1414740b0(&arTargetQueue, uiNewIndex);
                    }

                    if (pTimer != nullptr)
                    {
                        if (_InterlockedDecrement(&pTimer->uiRefCount) == 0)
                            FUN_141473080(pTimer, 1);   // ScriptTimer::`scalar deleting destructor'  src: PDB 1.10.155
                    }
                }
                else
                {
                    arDataValid = false;
                    BSScript::IVirtualMachine * pVM = this->pVM.pPtr;
                    locals.apLookupCaptures[0] = &locals.uiobjectSaveID;
                    FUN_14270a120(&locals.lookupError);
                    locals.lookupError.__vftable = (void *)DAT_142db5a28;
                    locals.lookupError.pCaptures = locals.apLookupCaptures;
                    FUN_141b41ca0(&locals.lookupErrorText);
                    pVM->PostCachedErrorToLogger_2(&locals.lookupError, BSScript::ERR_ERROR);
                    FUN_141b41e60(&locals.lookupErrorText);
                    FUN_14270a140(&locals.lookupError);
                }

                BSScript::Object * pScriptObject = locals.pscriptObject.pPtr;
                if (pScriptObject != nullptr)
                {
                    if (pScriptObject->DecRef() == 0)
                    {
                        pScriptObject->~Object();
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                        FUN_141b0f2e0(DAT_1438cc980, pScriptObject, false);
                    }
                }
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_14146ebf0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14146ef50
namespace f4m_14146ef50 {
class GameVM;
uint32_t FUN_14146ef50(int64_t *a1,int64_t *a2);
class GameVM {
public:
    unsigned int GetCurrentVMTime() const;
    unsigned int GetCurrentVMGameTime() const;
};

extern uint8_t * DAT_1458d3308;

uint32_t FUN_14146ef50(int64_t *a1,int64_t *a2)
{
    int64_t v1;
    int64_t *v2;
    uint32_t v3;
    uint32_t v4;
    float home_10;
    uint32_t home_18;

    v1 = *a2;
    v4 = 1;
    if ((v1 != 0) && (*(int64_t *)(v1 + 0x10) == *a1)) {
        if ((char)a1[2] != '\0') {
            v3 = ((GameVM *)(DAT_1458d3308))->GetCurrentVMGameTime();
            home_10 = (float)(*(int *)(v1 + 4) - v3) * 0.001f * 24.0f;
        }
        else {
            v3 = ((GameVM *)(DAT_1458d3308))->GetCurrentVMTime();
            home_10 = (float)(*(int *)(v1 + 4) - v3) * 0.001f;
        }
        home_18 = *(uint32_t *)(*a2 + 8);
        v2 = *(int64_t **)(a1[1] + 0x18);
        if (v2 == (int64_t *)0x0) {

            std::_Xbad_function_call();
        }
        v4 = (*(uint32_t (**)(int64_t *, uint32_t *, float *))(*v2 + 0x10))(v2,&home_18,&home_10);
    }
    return v4;
}
}   // namespace f4m_14146ef50
