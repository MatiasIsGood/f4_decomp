// src/f4staging/f4blk_141460000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdlib.h>

// @f4 0x14146f030
namespace f4m_14146f030 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// The engine's spin-lock acquire, written out where the compiler inlined it.
template <class T>
struct BSAutoLockInlinePolicy
{
    static __forceinline void Lock(T& arLock)
    {
        uint32_t uiThreadID = GetCurrentThreadId();
        if (arLock.owningThread == uiThreadID) {
            _InterlockedIncrement((long*)&arLock.lockCount);
        } else {
            uint32_t uiSpins = 0;
            if (_InterlockedCompareExchange((long*)&arLock.lockCount, 1, 0) != 0) {
                do {
                    if (uiSpins < 10000) {
                        ++uiSpins;
                        Sleep(0);
                    } else {
                        Sleep(1);
                    }
                } while (_InterlockedCompareExchange((long*)&arLock.lockCount, 1, 0) != 0);
            }
            arLock.owningThread = uiThreadID;
            _mm_mfence();
        }
    }
    static void Unlock(T& arLock) { arLock.Unlock(); }
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::Variable, 0x10 bytes)
    class Variable
    {
    public:
        Variable() : uiRawType(0) { uiType = 0; pValue = 0; }
        ~Variable() { Cleanup(); }

    private:
        void Cleanup();

        union {
            uint64_t uiRawType;   // 00
            uint32_t uiType;
        };
        void* pValue;             // 08
    };
}

// the timer's script receiver (intrusively ref-counted)
class TimerTarget
{
public:
    virtual ~TimerTarget();
    virtual void VirtualSlot01(); virtual void VirtualSlot02(); virtual void VirtualSlot03(); virtual void VirtualSlot04();
    virtual void VirtualSlot05(); virtual void VirtualSlot06(); virtual void VirtualSlot07(); virtual void VirtualSlot08();
    virtual void VirtualSlot09(); virtual void VirtualSlot10(); virtual void VirtualSlot11(); virtual void VirtualSlot12();
    virtual void VirtualSlot13(); virtual void VirtualSlot14(); virtual void VirtualSlot15(); virtual void VirtualSlot16();
    virtual void VirtualSlot17(); virtual void VirtualSlot18(); virtual void VirtualSlot19(); virtual void VirtualSlot20();
    virtual void VirtualSlot21(); virtual void VirtualSlot22(); virtual void VirtualSlot23(); virtual void VirtualSlot24();
    virtual void VirtualSlot25(); virtual void VirtualSlot26(); virtual void VirtualSlot27(); virtual void VirtualSlot28();
    virtual void VirtualSlot29(); virtual void VirtualSlot30(); virtual void VirtualSlot31(); virtual void VirtualSlot32();
    virtual void VirtualSlot33(); virtual void VirtualSlot34(); virtual void VirtualSlot35(); virtual void VirtualSlot36();
    virtual void VirtualSlot37(); virtual void VirtualSlot38(); virtual void VirtualSlot39(); virtual void VirtualSlot40();
    virtual void VirtualSlot41(); virtual void VirtualSlot42(); virtual void VirtualSlot43(); virtual void VirtualSlot44();
    virtual void VirtualSlot45(); virtual void VirtualSlot46(); virtual void VirtualSlot47(); virtual void VirtualSlot48();
    virtual void FireTimer(uint32_t auiTimerID, BSScript::Variable& arResult);   // 49

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    void DecRef() { if (_InterlockedDecrement(&iRefCount) == 0) delete this; }

    long iRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() { if (pObject) pObject->DecRef(); }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pObject;
        T* pOld = pObject;
        if (pNew != pOld) {
            if (pNew) pNew->IncRef();
            pObject = pNew;
            if (pOld) pOld->DecRef();
        }
        return *this;
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace GameScript
{
    namespace TimerEventHandler
    {
        // src: PC_PDB_2019 (GameScript::TimerEventHandler::WaitingTimer, 0x10 bytes)
        struct WaitingTimer
        {
            WaitingTimer() : uiTimerID(0) {}

            uint32_t uiFireTime;                  // 00
            uint32_t uiTimerID;                   // 04
            BSTSmartPointer<TimerTarget> spTarget;   // 08
        };
    }
}

// src: PC_PDB_2019 (BSTBinaryHeap<WaitingTimer, GreaterThanOperator<WaitingTimer>, BSTArrayHeapAllocator>, reduced)
class WaitingTimerHeap : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool FUN_141474300();   // PopImpl

    GameScript::TimerEventHandler::WaitingTimer& Top() const { return *(GameScript::TimerEventHandler::WaitingTimer*)data; }
};

// the timer queue's shared data (its lock at 20)
struct TimerQueueData
{
    char kHeader[0x20];
    BSSpinLock kLock;   // 20
};

// Fires every waiting timer whose time has come, each outside the queue lock.
void FUN_14146f030(TimerQueueData* const& arpData, WaitingTimerHeap& arTimers, uint32_t auiNow) throw()
{
    BSScript::Variable kResult;
    GameScript::TimerEventHandler::WaitingTimer kTimer;
    bool bFire;
    do {
        BSSpinLock& kLock = arpData->kLock;
        BSAutoLockInlinePolicy<BSSpinLock>::Lock(kLock);
        bFire = arTimers.size != 0 && (kTimer = arTimers.Top(), kTimer.uiFireTime <= auiNow);
        if (bFire) {
            arTimers.FUN_141474300();
        }
        kLock.Unlock();
        if (bFire) {
            kTimer.spTarget->FireTimer(kTimer.uiTimerID, kResult);
        }
    } while (bFire);
}
}   // namespace f4m_14146f030

// @f4 0x14146f490
namespace f4m_14146f490 {
struct Source_14146f490 {
    uint32_t count;                          
    uint32_t secondary;                      
};

struct BSFixedString {
    ~BSFixedString();
    void* data;                              
};

struct Capture_14146f490 {
    Source_14146f490* source;                
    uint32_t* argument;                      
    int32_t* difference;                     
};

struct CachedErrorMessage_14146f490 {
    void** vtbl;                             
    Capture_14146f490* capture;              
    uint8_t textStorage[8];                  
};

struct MessageStream_14146f490 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8(CachedErrorMessage_14146f490* message, uint32_t code);
};

struct Provider_14146f490 {
    uint64_t unk00;                          
    uint64_t unk08;                          
    uint64_t unk10;                          
    MessageStream_14146f490* stream;         
};

struct Buffer_14146f490 {
    uint64_t unk00;                          
    uint64_t unk08;                          
    uint32_t* writePointer;                  
};

struct Storage_14146f490 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual uint32_t unk28(uint32_t size, uint32_t* value);

    uint64_t unk08Field;                     
    Buffer_14146f490* buffer;                
    uint8_t useBuffer;                       
};

struct State_14146f490 {
    uint8_t* valid;                          
    Provider_14146f490* provider;            
    Storage_14146f490* storage;              
    int32_t operator()(Source_14146f490* source, uint32_t argument, uint32_t maxDifference) const;
};

extern "C" {
extern void* DAT_142db5950[];
void FUN_14270a120(CachedErrorMessage_14146f490* message);
void FUN_141b41ca0(BSFixedString* text);
void FUN_14270a140(CachedErrorMessage_14146f490* message);
uint32_t FUN_140466520(Storage_14146f490* storage, uint32_t size);
uint32_t FUN_1404447e0(Storage_14146f490* storage, uint32_t value);
}

// src: PC_PDB_2019 0x14146f490 (<lambda_a06b4dd02a6c87285d33125163d95084>::operator(); closure type modeled as State_14146f490)
int32_t State_14146f490::operator()(Source_14146f490* source, uint32_t argument, uint32_t maxDifference) const
{
    const State_14146f490* state = this;
    if (*state->valid != 0) {
        int32_t difference = (int32_t)(source->count - argument);
        int32_t success = 1;

        if (maxDifference != 0) {
            if ((uint32_t)(difference < 0 ? -difference : difference) > maxDifference) {
                CachedErrorMessage_14146f490 message;
                Capture_14146f490 capture;

                capture.source = source;
                capture.argument = &argument;
                capture.difference = &difference;

                MessageStream_14146f490* stream = state->provider->stream;

                FUN_14270a120(&message);
                message.vtbl = DAT_142db5950;
                message.capture = &capture;
                FUN_141b41ca0(reinterpret_cast<BSFixedString*>(message.textStorage));
                stream->unk1e8(&message, success);
                reinterpret_cast<BSFixedString*>(message.textStorage)->~BSFixedString();
                FUN_14270a140(&message);

                difference = 1000;
            }
        }

        Storage_14146f490* storage = state->storage;
        uint32_t valueToWrite = (uint32_t)difference;

        uint32_t result;
        if (storage->useBuffer != 0 && storage->buffer != 0) {
            result = FUN_140466520(storage, 4);
            if (result == 0) {
                Buffer_14146f490* buffer = storage->buffer;
                uint32_t value = valueToWrite;
                uint32_t* write = buffer->writePointer;
                *write = value;
                ++buffer->writePointer;
            }
        } else {
            result = storage->unk28(4, &valueToWrite);
        }

        *state->valid = (result == 0);

        if (*state->valid != 0) {
            if (FUN_1404447e0(state->storage, source->secondary) != 0)
                success = 0;
        } else {
            success = 0;
        }
        *state->valid = success;
    }
    return *state->valid != 0;
}
}   // namespace f4m_14146f490

// @f4 0x14146f6e0
namespace f4m_14146f6e0 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };
}

class BSStorage
{
public:
    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue);
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace BSScript
{
    // an error message built only when it is shown
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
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
        virtual void Unk16();
        virtual void Unk17();
        virtual void Unk18();
        virtual void Unk19();
        virtual void Unk1A();
        virtual void Unk1B();
        virtual void Unk1C();
        virtual void Unk1D();
        virtual void Unk1E();
        virtual void Unk1F();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual void Unk23();
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk2A();
        virtual void Unk2B();
        virtual void Unk2C();
        virtual void Unk2D();
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual void Unk33();
        virtual void Unk34();
        virtual void Unk35();
        virtual void Unk36();
        virtual void Unk37();
        virtual void Unk38();
        virtual void Unk39();
        virtual void Unk3A();
        virtual void Unk3B();
        virtual void Unk3C();
        virtual void PostError(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity);    // 0x3d
    };

    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual uint64_t GetSaveHandle(uint64_t aHandle) const;    // 0x08
    };
}

namespace GameScript
{
    namespace Internal
    {
        // a script timer waiting to fire
        class ScriptTimer
        {
        public:
            uint32_t uiRefCount;        // +0x00
            uint32_t uiExpireTime;      // +0x04
            uint32_t uiTimerID;         // +0x08
            uint64_t hObject;           // +0x10

            uint64_t QHandle() const { return hObject; }
        };
    }

    typedef BSTSmartPointer<Internal::ScriptTimer> ScriptTimerPtr;

    class TimerEventHandler
    {
    public:
        uint64_t uiUnk00[3];                                    // +0x00
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;         // +0x18
    };
}

// the warning about a timer too far from the current time: captures the timer, the time and the difference
struct TimerDeltaLambda
{
    TimerDeltaLambda(const GameScript::ScriptTimerPtr& arspTimer, const uint32_t& aruiTime, const int32_t& ariDelta) : rspTimer(arspTimer), ruiTime(aruiTime), riDelta(ariDelta) {}

    const GameScript::ScriptTimerPtr& rspTimer;
    const uint32_t& ruiTime;
    const int32_t& riDelta;
};

// vftable of the CachedErrorMessageImpl holding the timer delta lambda
extern const void* const DAT_142db5968[];

namespace BSScript
{
    namespace Internal
    {
        class __declspec(novtable) CachedErrorMessageBase : public ICachedErrorMessage
        {
        protected:
            explicit CachedErrorMessageBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
        };

        class __declspec(novtable) TimerDeltaMessage : public CachedErrorMessageBase
        {
        public:
            explicit TimerDeltaMessage(const TimerDeltaLambda& arFunctor) : CachedErrorMessageBase(DAT_142db5968), rFunctor(arFunctor) {}

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const TimerDeltaLambda& rFunctor;   // +0x08
            BSFixedString sMessage;             // +0x10
        };
    }
}

// TimerEventHandler::SaveGame's lambda: writes one timer
struct SaveTimerLambda
{
    BSContainer::ForEachResult FUN_14146f6e0(const GameScript::ScriptTimerPtr& arspTimer, uint32_t auiCurrentTime, uint32_t auiMaxDelta) const throw();

    bool& rbResult;
    const GameScript::TimerEventHandler* pThis;
    BSStorage& rStorage;
    const BSScript::IVMSaveLoadInterface& rSaveLoad;
};

// src: PC_PDB_2019 0x14146f6e0
BSContainer::ForEachResult SaveTimerLambda::FUN_14146f6e0(const GameScript::ScriptTimerPtr& arspTimer, uint32_t auiCurrentTime, uint32_t auiMaxDelta) const throw()
{
    rbResult = rbResult && arspTimer.pObject != 0;
    if (rbResult)
    {
        int32_t iDelta = arspTimer->uiExpireTime - auiCurrentTime;
        if (auiMaxDelta && (uint32_t)abs(iDelta) > auiMaxDelta)
        {
            TimerDeltaLambda kLambda(arspTimer, auiCurrentTime, iDelta);
            pThis->pVM->PostError(BSScript::Internal::TimerDeltaMessage(kLambda), BSScript::ErrorLogger::kWarning);
            iDelta = 1000;
        }
        rbResult = rbResult && rStorage.Write(iDelta) == BSStorageDefs::kSuccess;
        rbResult = rbResult && rStorage.Write(arspTimer->uiTimerID) == BSStorageDefs::kSuccess;
        rbResult = rbResult && rStorage.Write(rSaveLoad.GetSaveHandle(arspTimer->QHandle())) == BSStorageDefs::kSuccess;
    }
    return rbResult ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace f4m_14146f6e0

// @f4 0x14146f910
namespace f4m_14146f910 {
// A pooled, shared string.  src: shared symbol map (class name and assignment), modding community
class BSFixedString {
public:
    BSFixedString& operator=(const char* text);

    void* data;
};

// A string that formats into a buffer of its own.
struct FormattedText {
    FormattedText() : text(0), length(0) {}

    void FUN_140550b00(const char* format, ...);
    const char* c_str() const { return text ? text : ""; }

    char buffer[0x400];
    char* text;
    uint32_t length;
};

// The stack a wait offset was computed for.
struct StackWaitTarget {
    uint32_t target;
    uint32_t stackID;
};

// What the warning needs, each by reference.
struct WaitOffsetWarning {
    void FUN_14146f910(BSFixedString& message) const;

    const StackWaitTarget* stack;
    const uint32_t* current;
    const int32_t* offset;
};

// Writes the warning about a wait offset that is over the maximum.
void WaitOffsetWarning::FUN_14146f910(BSFixedString& message) const
{
    FormattedText text;
    text.FUN_140550b00("Wait offset for stack ID %u is over the maximum - forcing to 1 second before save. (Target: %u, "
                       "Current: %u, Offset: %d)",
                       stack->stackID, stack->target, *current, *offset);
    message = text.c_str();
}
}   // namespace f4m_14146f910

// @f4 0x14146f9b0
namespace f4m_14146f9b0 {
extern const char DAT_142db55f0[];
extern const char DAT_142c4bb83[];

namespace BSScript {
class Object {
public:
    void CastToString(char* apBuffer, uint32_t auiSize, bool abIncludeType) const;
};
}

class BSFixedString {
public:
    BSFixedString& operator=(const char* apData);
    const char* data;
};

template <class T>
class FixedLengthMemoryManagementPol {
public:
    T m_cBuffer[1024];
};

template <class T, int N, template <class> class AllocPol>
class BSStringT : public AllocPol<T> {
public:
    BSStringT() : pData(0), sLen(0), sMaxLen(0) {}

    int32_t SPrintF(const char* apFormat, ...);

    const char* c_str() const {
        return pData ? pData : DAT_142c4bb83;
    }

    char* pData;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint32_t pad40C;
};

struct TimerEvent {
    uint32_t unk00;
    uint32_t timerId;
    uint64_t unk08;
    BSScript::Object* object;
};

struct TimerErrorFunctor {
    TimerEvent** ppEvent;
    uint32_t* pArg1;
    uint32_t* pArg2;

    void FUN_14146f9b0(BSFixedString& arsError) const;
};

// src: PC_PDB_2019 0x14146f9b0
void TimerErrorFunctor::FUN_14146f9b0(BSFixedString& arsError) const {
    char sobjectName[1024];
    (*ppEvent)->object->CastToString(sobjectName, 1024, false);

    BSStringT<char, 1024, FixedLengthMemoryManagementPol> serrorBuffer;
    serrorBuffer.SPrintF(DAT_142db55f0, sobjectName, (*ppEvent)->timerId, *pArg1, *pArg2);
    arsError = serrorBuffer.c_str();
}
}   // namespace f4m_14146f9b0

// @f4 0x14146fa70
namespace f4m_14146fa70 {
struct Object_46fa70;
struct Object2_46fa70;
struct Object3_46fa70;
struct Object4_46fa70;

struct Object_46fa70
{
    void* m0;
};

struct Object2_46fa70
{
    Object3_46fa70* m0;
};

struct Object3_46fa70
{
    uint8_t pad0[0x18];
    Object4_46fa70* m18;
};

struct Object4_46fa70
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61(void*, int);
};

struct StackObj20_46fa70
{
    void* m0;
    void* m8;
};

extern "C" unsigned char DAT_142db5980[1];
extern "C" void FUN_141b41ca0(void*);
extern "C" void FUN_141b41e60(void*);
extern "C" void FUN_14270a120(void*, Object_46fa70*);
extern "C" void FUN_14270a140(void*);

// src: PC_PDB_2019 0x14146fa70
int FUN_14146fa70(Object2_46fa70* apArg1, Object_46fa70* apArg2)
{
    void* tmp;
    StackObj20_46fa70 tmp2;
    unsigned char tmp3[16];
    if (apArg2->m0 != 0)
    {
        Object3_46fa70* value = apArg1->m0;
        tmp = apArg2;
        Object4_46fa70* value2 = value->m18;
        FUN_14270a120(&tmp2, apArg2);
        tmp2.m0 = DAT_142db5980;
        tmp2.m8 = &tmp;
        FUN_141b41ca0(tmp3);
        value2->vf61(&tmp2, 0);
        FUN_141b41e60(tmp3);
        FUN_14270a140(&tmp2);
    }
    return 1;
}
}   // namespace f4m_14146fa70

// @f4 0x14146fb10
namespace f4m_14146fb10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x18];
    Object4* m18; // +0x18
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61(void*, int);
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142db5998[];
void FUN_141b41ca0(void*);
void FUN_141b41e60(void*);
void FUN_14270a120(void*, Object*);
void FUN_14270a140(void*);

int FUN_14146fb10(Object2* apArg1, Object* apArg2)
{
    void* tmp;
    StackObj20 tmp2;
    unsigned char tmp3[16];
    if (apArg2->m0 != 0)
    {
        Object3* value = apArg1->m0;
        tmp = apArg2;
        Object4* value2 = value->m18;
        FUN_14270a120(&tmp2, apArg2);
        tmp2.m0 = DAT_142db5998;
        tmp2.m8 = &tmp;
        FUN_141b41ca0(tmp3);
        value2->vf61(&tmp2, 0);
        FUN_141b41e60(tmp3);
        FUN_14270a140(&tmp2);
    }
    return 1;
}
}   // namespace f4m_14146fb10

// @f4 0x14146fbb0
namespace f4m_14146fbb0 {
struct String_14146fbb0 {
    const char* data;
};

void FUN_141b41e70(String_14146fbb0* string, const char* str);

struct Node_14146fbb0 {
    uint32_t unk00;                   
    uint32_t unk04;                   
    uint32_t unk08;                   
    uint32_t unk0c;                   
    void* unk10;                      
};

struct Holder_14146fbb0 {
    Node_14146fbb0* node;             
};

struct Context_14146fbb0 {
    Holder_14146fbb0* holder;         
};

struct FormatState_14146fbb0 {
    char unk00[0x400];                
    const char* text;                 
    uint32_t unk404;                  
};

extern void* DAT_1458d3308;
extern float DAT_142c4b194;
extern const char DAT_142db56a0[];
extern const char DAT_142c4bb83[];

uint32_t FUN_141374e60(void* value);
void FUN_1426ec040(void* object, char* buffer, uint32_t size, uint32_t flags);
void FUN_140550b00(FormatState_14146fbb0* state, const char* format, char* buffer, uint32_t count, ...);

void FUN_14146fbb0(Context_14146fbb0* context, String_14146fbb0* out)
{
    FormatState_14146fbb0 state;
    char buffer[0x400];

    Node_14146fbb0* node = context->holder->node;
    int64_t delta = node->unk04 - FUN_141374e60(DAT_1458d3308);
    float elapsed = (float)delta * DAT_142c4b194;

    FUN_1426ec040(context->holder->node->unk10, buffer, 0x400, 0);

    state.text = 0;
    state.unk404 = 0;

    FUN_140550b00(&state, DAT_142db56a0, buffer, context->holder->node->unk08, (double)elapsed);

    FUN_141b41e70(out, state.text != 0 ? state.text : DAT_142c4bb83);
}
}   // namespace f4m_14146fbb0

// @f4 0x14146fcb0
namespace f4m_14146fcb0 {
class ScriptObject;

class BSFixedString {
public:
    BSFixedString& operator=(const char* text);
    const char* data;
};

// Game-side script virtual machine; FUN_141374f40 reads its current timer clock.
class GameScriptVM {
public:
    uint32_t FUN_141374f40();
};

extern GameScriptVM* DAT_1458d3308;
extern const char DAT_142c4bb83[];  // ""

// Writes the object's display name into buffer.
void FUN_1426ec040(ScriptObject* object, char* buffer, uint32_t bufferSize, uint32_t flags);

// String with 1024 characters of inline storage.
struct FixedString1024 {
    char buffer[1024];
    char* data;      // +0x400
    uint16_t size;   // +0x408
    uint16_t maxSize;

    FixedString1024() : data(0), size(0), maxSize(0) {}
    int FUN_140550b00(const char* format, ...);
    const char* c_str() const { return data ? data : DAT_142c4bb83; }
};

// Registered script timer.
struct ScriptTimer {
    uint32_t unk00;
    uint32_t expireTime;  // +0x04
    uint32_t timerID;     // +0x08
    uint32_t unk0C;
    ScriptObject* object;  // +0x10
};

// Describes one timer for a listing: object name, id and hours left.
struct TimerDescriber {
    ScriptTimer* const* timer;

    void FUN_14146fcb0(BSFixedString& text);
};

void TimerDescriber::FUN_14146fcb0(BSFixedString& text) {
    ScriptTimer* current = *timer;
    float hoursLeft = static_cast<float>(current->expireTime - DAT_1458d3308->FUN_141374f40()) * 0.001f * 24.0f;
    char name[1024];
    FUN_1426ec040((*timer)->object, name, sizeof(name), 0);
    FixedString1024 line;
    line.FUN_140550b00("\t%s ID: %u - %.2f hours left", name, (*timer)->timerID, static_cast<double>(hoursLeft));
    text = line.c_str();
}
}   // namespace f4m_14146fcb0

// @f4 0x14146fdb0
namespace f4m_14146fdb0 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void FUN_140550b00(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void FUN_14146fdb0(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    FUN_140550b00(&buffer, "%sTimers:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace f4m_14146fdb0

// @f4 0x14146fe40
namespace f4m_14146fe40 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142db56f0[];
extern unsigned char DAT_142db56f8[];
extern unsigned char DAT_142db5a68[];
void FUN_141b41ca0(__int64);
void FUN_141b41e60(__int64);
int FUN_141b42170(__int64);
__int64 FUN_1426ec110(__int64, __int64);
void FUN_14270a120(__int64);
void FUN_14270a140(__int64);
void FUN_14270a8f0(__int64, __int64, int);
unsigned char FUN_142710cc0(__int64, __int64);

int FUN_14146fe40(__int64 obj, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
    } locals;
    unsigned int value;
    __int64 value2;
    int value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    __int64 value9;
    __int64 value10;
    __int64 value11;
    unsigned int result;
    __int64 ptr = *(__int64*)obj2;
    if (ptr != 0) {
        value = *(int*)((char*)obj + 0x20);
        value2 = *(__int64*)obj;
        value3 = value;
        value4 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x18) + 0x40);
        value5 = *(__int64*)((char*)obj + 8);
        value6 = *(__int64*)((char*)obj + 0x10);
        value7 = *(__int64*)((char*)ptr + 0x10);
        value8 = value4 != 0 ? value4 : (__int64)DAT_142c4bb83;
        if (value7 != 0) {
            if (FUN_1426ec110(value7, value4) == value2) {
                if ((unsigned int)FUN_141b42170(value5) != 0) {
                    if (FUN_142710cc0(value5, *(__int64*)((char*)ptr + 0x10)) == 0) {
                        result = 1;
                        return result;
                    }
                }
                value9 = (__int64)&locals;
                locals.fourth = value8;
                locals.fifth = (__int64)DAT_142db56f8;
                locals.eighth = ptr;
                locals.sixth = (__int64)DAT_142db56f0;
                locals.seventh = (__int64)&value3;
                FUN_14270a120(value9);
                locals.first = (__int64)DAT_142db5a68;
                value10 = (__int64)&locals.fourth;
                value11 = (__int64)&locals.third;
                locals.second = value10;
                FUN_141b41ca0(value11);
                FUN_14270a8f0(value6, (__int64)&locals, 0);
                FUN_141b41e60((__int64)&locals.third);
                FUN_14270a140((__int64)&locals);
            }
        }
        result = 1;
        return result;
    }
    return 1;
}
}   // namespace f4m_14146fe40

// @f4 0x14146ffb0
namespace f4m_14146ffb0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142ce0258[];
extern unsigned char DAT_142db5708[];
extern unsigned char DAT_142db5a80[];
void FUN_141b41ca0(__int64);
void FUN_141b41e60(__int64);
int FUN_141b42170(__int64);
__int64 FUN_1426ec110(__int64, __int64);
void FUN_14270a120(__int64);
void FUN_14270a140(__int64);
void FUN_14270a8f0(__int64, __int64, int);
unsigned char FUN_142710cc0(__int64, __int64);

int FUN_14146ffb0(__int64 obj, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
    } locals;
    unsigned int value;
    __int64 value2;
    int value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    __int64 value9;
    __int64 value10;
    __int64 value11;
    unsigned int result;
    __int64 ptr = *(__int64*)obj2;
    if (ptr != 0) {
        value = *(int*)((char*)obj + 0x20);
        value2 = *(__int64*)obj;
        value3 = value;
        value4 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x18) + 0x40);
        value5 = *(__int64*)((char*)obj + 8);
        value6 = *(__int64*)((char*)obj + 0x10);
        value7 = *(__int64*)((char*)ptr + 0x10);
        value8 = value4 != 0 ? value4 : (__int64)DAT_142c4bb83;
        if (value7 != 0) {
            if (FUN_1426ec110(value7, value4) == value2) {
                if ((unsigned int)FUN_141b42170(value5) != 0) {
                    if (FUN_142710cc0(value5, *(__int64*)((char*)ptr + 0x10)) == 0) {
                        result = 1;
                        return result;
                    }
                }
                value9 = (__int64)&locals;
                locals.fourth = value8;
                locals.fifth = (__int64)DAT_142db5708;
                locals.eighth = ptr;
                locals.sixth = (__int64)DAT_142ce0258;
                locals.seventh = (__int64)&value3;
                FUN_14270a120(value9);
                locals.first = (__int64)DAT_142db5a80;
                value10 = (__int64)&locals.fourth;
                value11 = (__int64)&locals.third;
                locals.second = value10;
                FUN_141b41ca0(value11);
                FUN_14270a8f0(value6, (__int64)&locals, 0);
                FUN_141b41e60((__int64)&locals.third);
                FUN_14270a140((__int64)&locals);
            }
        }
        result = 1;
        return result;
    }
    return 1;
}
}   // namespace f4m_14146ffb0
