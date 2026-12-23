// src/f4staging/f4blk_142740000_9_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x142749820
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142749820 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142749820

enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* pData;
};

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void V08();
    virtual void V10();
    virtual void V18();
    virtual int Read(uint64_t auiNumBytes, void* apBuffer) const;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    void Add(const T& arItem)
    {
        uint32_t uiIndex;
        {
            BSTArrayAllocatorFunctor<A> kFunctor(this);
            uiIndex = AddUninitialized(kFunctor, A::capacity, sizeof(T));
        }
        if (uiIndex != (uint32_t)-1)
            new (&((T*)A::data)[uiIndex]) T(arItem);
    }
};

namespace BSScript {
class Stack {
public:
    ~Stack();
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    uint32_t uiRefCount;
};

class IFunction {
public:
    virtual ~IFunction();
    uint32_t uiRefCount;   // 08
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
};

class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void V008();
    virtual void V010();
    virtual void V018();
    virtual void V020();
    virtual void V028();
    virtual void V030();
    virtual void V038();
    virtual void V040();
    virtual void V048();
    virtual void V050();
    virtual void V058();
    virtual void V060();
    virtual void V068();
    virtual void V070();
    virtual void V078();
    virtual void V080();
    virtual void V088();
    virtual void V090();
    virtual void V098();
    virtual void V0A0();
    virtual void V0A8();
    virtual void V0B0();
    virtual void V0B8();
    virtual void V0C0();
    virtual void V0C8();
    virtual void V0D0();
    virtual void V0D8();
    virtual void V0E0();
    virtual void V0E8();
    virtual void V0F0();
    virtual void V0F8();
    virtual void V100();
    virtual void V108();
    virtual void V110();
    virtual void V118();
    virtual void V120();
    virtual void V128();
    virtual void V130();
    virtual void V138();
    virtual void V140();
    virtual void V148();
    virtual void V150();
    virtual void V158();
    virtual void V160();
    virtual void V168();
    virtual void V170();
    virtual void V178();
    virtual void V180();
    virtual void V188();
    virtual void V190();
    virtual void V198();
    virtual void V1A0();
    virtual void V1A8();
    virtual void V1B0();
    virtual void V1B8();
    virtual void V1C0();
    virtual void V1C8();
    virtual void V1D0();
    virtual void V1D8();
    virtual void V1E0();
    virtual void TraceErrorSlot(const ICachedErrorMessage& akMsg, int aiSeverity);   // 1E8, name guessed  src: reasoned
    char pad08[0x10];
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T aMessage) : kMessage(aMessage) {}
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    T kMessage;
    BSFixedString kCached;
};

class FunctionMessage {
public:
    FunctionMessage() : eType(0), pStack(0), pFunction(0) {}
    FunctionMessage(const FunctionMessage& arOther) : eType(arOther.eType)
    {
        pStack = arOther.pStack;
        if (pStack)
            _InterlockedIncrement((long*)&pStack->uiRefCount);
        pFunction = arOther.pFunction;
        if (pFunction)
            _InterlockedIncrement((long*)&pFunction->uiRefCount);
    }
    ~FunctionMessage()
    {
        IFunction* pF = pFunction;
        if (pF && _InterlockedExchangeAdd((long*)&pF->uiRefCount, -1) - 1 == 0)
            delete pF;
        Stack* pS = pStack;
        if (pS && !_InterlockedDecrement((long*)&pS->uiRefCount))
            delete pS;
    }

    bool ReadMessage(const BSStorage& akStorage, const IVMSaveLoadInterface& akSaveLoad, IVirtualMachine& arVM,
                     bool& arbValid);

    uint32_t eType;
    Stack* pStack;
    IFunction* pFunction;
};

template <class T>
class BSTCommonLLMessageQueue {
public:
    virtual ~BSTCommonLLMessageQueue();
    virtual bool TryPush(const T& akMessage);   // slot name guessed  src: reasoned
};

class VirtualMachine : public IVirtualMachine, public IVMSaveLoadInterface {
public:
    bool LoadFuncMsgQueue(const BSStorage& akStorage, bool& arbDataValid);

    char pad020[0x8260 - 0x20];
    BSTCommonLLMessageQueue<FunctionMessage> kFuncMsgQueue;                                   // 8260
    char pad8268[0x8288 - 0x8268];
    BSTArray<FunctionMessage, BSTArrayHeapAllocator> kOverflowFuncMsgArray;  // 8288
    char pad82A0[0x82b8 - 0x82a0];
    uint32_t uiWaitingFunctionMessages;                                       // 82B8
};
}
}

extern const char DAT_14307f668[];

bool BSScript::Internal::VirtualMachine::LoadFuncMsgQueue(const BSStorage& akStorage, bool& arbDataValid)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(18), false, 0, 0);
    uint32_t uiNumMsgs = 0;
    __declspec(align(8)) uint32_t uiValue;
    int iError = akStorage.Read(sizeof(uiValue), &uiValue);
    if (iError == 0)
        uiNumMsgs = uiValue;
    bool bResult = iError == 0;
    FunctionMessage kcurMsg;
    for (uint32_t i = 0; i < uiNumMsgs && bResult; ++i) {
        bool bmsgValid = true;
        bResult = kcurMsg.ReadMessage(akStorage, *static_cast<IVMSaveLoadInterface*>(this), *this, bmsgValid);
        if (bResult && bmsgValid) {
            if (!kFuncMsgQueue.TryPush(kcurMsg))
                kOverflowFuncMsgArray.Add(kcurMsg);
            ++uiWaitingFunctionMessages;
        } else {
            TraceErrorSlot(CachedErrorMessageImpl<const char*>(DAT_14307f668), 2);
            arbDataValid = false;
        }
    }
    return bResult;
}
}   // namespace f4m_142749820
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
