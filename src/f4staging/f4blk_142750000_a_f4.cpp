// src/f4staging/f4blk_142750000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include <intrin.h>

// @f4 0x14275a510
namespace f4m_14275a510 {
class BSFixedString {
public:
    const char* pData;
    BSFixedString(const char*);
    BSFixedString(const BSFixedString&);
};
extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern "C" void FUN_142b57d10();
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern "C" void FUN_141b10d00(BSTArrayBase*);
inline const BSFixedString& EmptyString() {
    if(!(DAT_1458d4178&1)) {
        DAT_1458d4178|=1;
        new(&DAT_1458d4170) BSFixedString("");
        atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}
class ArrayAllocatorConstructor : public BSTArrayHeapAllocator {
public:ArrayAllocatorConstructor() { FUN_141b10fd0(this); }
};
class ArrayBaseConstructor : public BSTArrayBase {
public:ArrayBaseConstructor() { FUN_141b10d00(this); }
};
template<class T> class BSTArray : public ArrayAllocatorConstructor,public ArrayBaseConstructor {};
class BSIntrusiveRefCounted {
public:unsigned int uiRefCount;
    BSIntrusiveRefCounted():uiRefCount(0){}
};
namespace BSScript {
class IComplexType : public BSIntrusiveRefCounted {
public:virtual ~IComplexType();
};
class PropertyGroupInfo;
class ObjectTypeInfo : public IComplexType {
    BSFixedString sName;
    ObjectTypeInfo* pParentTypeInfo;
    BSFixedString sDocString;
    BSTArray<PropertyGroupInfo*> kPropertyGroups;
    unsigned int eLinkedValid:2;
    unsigned int bConst:1;
    unsigned int uiUserFlagCount:5;
    unsigned int uiVariableCount:10;
    unsigned int uiVariableUserFlagCount:6;
    unsigned int uiInitialValueCount:10;
    unsigned int uiPropertyCount:10;
    unsigned int uiStaticFunctionCount:9;
    unsigned int uiEmptyStateMemberFunctionCount:11;
    unsigned int uiNamedStateCount:7;
    unsigned int uiInitialState:7;
    void* pData;
    ObjectTypeInfo(const BSFixedString& asName);
public:
    virtual ~ObjectTypeInfo();
};

// src: PC_PDB_2019 0x14275a510
ObjectTypeInfo::ObjectTypeInfo(const BSFixedString& asName)
    :sName(asName),pParentTypeInfo(0),sDocString(EmptyString()) {
    eLinkedValid=0;bConst=0;uiUserFlagCount=0;uiVariableCount=0;uiVariableUserFlagCount=0;
    uiInitialValueCount=0;uiPropertyCount=0;uiStaticFunctionCount=0;
    uiEmptyStateMemberFunctionCount=0;uiNamedStateCount=0;uiInitialState=0;
    pData=0;
}
}





}   // namespace f4m_14275a510

// @f4 0x14275aef0
namespace f4m_14275aef0 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* memory, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript {
    // src: PC_PDB_2019 (class name; intrusive count at +0x00, heap from the memory manager)
    class Stack {
    public:
        ~Stack();
        static void operator delete(void* memory) { MemoryManager::GetSingleton().Deallocate(memory, false); }

        long uiRefCount;
    };

    namespace Internal {
        // src: PC_PDB_2019 (class name; intrusive count at +0x08)
        class IFuncCallQuery {
        public:
            virtual ~IFuncCallQuery();

            long uiRefCount;
        };
    }
}

// Intrusive smart pointer.  src: PC_PDB_2019
template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0) {
            delete object;
        }
    }

    T* pPtr;
};

namespace BSScript {
    namespace Internal {
        // src: PC_PDB_2019
        struct FunctionMessage {
            FunctionMessage() : eType(0) {}

            unsigned int eType;
            BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> pStack;
            BSTSmartPointer<IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> pFuncQuery;
        };
    }
}

typedef BSScript::Internal::FunctionMessage FunctionMessage;

template <class T>
struct BSTFreeListElem;
template <class T>
class BSTFreeList;

// src: PC_PDB_2019 (class name)
template <class T>
class BSTMessageQueue {
public:
    virtual ~BSTMessageQueue() {}
    virtual bool Push(const T& aMessage) = 0;
    virtual bool TryPush(const T& aMessage) = 0;
    virtual bool Pop(T& aMessage) = 0;
    virtual bool TryPop(T& aMessage) = 0;
};

// src: PC_PDB_2019
template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T> {
public:
    virtual bool TryPop(T& aMessage)
    {
        bool popped = false;
        const bool locked = _InterlockedCompareExchange(&lock, 1, 0) == 0;
        if (locked) {
            _mm_mfence();
            popped = DoTryPop(aMessage);
            _mm_mfence();
            _InterlockedCompareExchange(&lock, 0, 1);
        } else {
            return false;
        }
        return popped;
    }

    bool TryLock() { return _InterlockedCompareExchange(&lock, 1, 0) == 0; }
    bool TryLock2()
    {
        if (_InterlockedCompareExchange(&lock, 1, 0) == 0) {
            return true;
        }
        return false;
    }

protected:
    virtual bool DoTryPush(const T& aMessage) = 0;
    virtual bool DoTryPop(T& aMessage) = 0;

    long lock;
};

// src: PC_PDB_2019
template <class T>
class BSTCommonLLMessageQueue : public BSTCommonMessageQueue<T> {
public:
    virtual ~BSTCommonLLMessageQueue();

    BSTFreeList<T>* pFreeList;
    BSTFreeListElem<T>* pHead;
    BSTFreeListElem<T>** ppTail;
};

// src: PC_PDB_2019 0x14275aef0
template <>
BSTCommonLLMessageQueue<FunctionMessage>::~BSTCommonLLMessageQueue()
{
    // Drain what is left, releasing each message's references.
    FunctionMessage message;
    while (TryPop(message)) {
    }
}
}   // namespace f4m_14275aef0
