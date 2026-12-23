// src/f4staging/f4blk_141340000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x141344010
namespace f4m_141344010 {
namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& aRHS);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

class BSLog {
public:
    ~BSLog();
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiInitial = 0);
}

template <class Key, class Value>
struct BSTScatterTableEntry {
    Key first;
    Value second;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTDefaultScatterTable {
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    static uint32_t HashKey(const Key& aKey) {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        return uiHash;
    }

    bool GetAt(const Key& aKey, Value& aValue) const {
        uint32_t uiHash = HashKey(aKey);
        const Entry* pFound = 0;
        const Entry* pEntry = pTable ? &pTable[uiHash & (uiSize - 1)] : 0;
        if (pEntry && pEntry->pNext) {
            do {
                if (pEntry->first == aKey) {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != pSentinel);
        }
        bool bFound = pFound != 0;
        if (bFound) {
            aValue = pFound->second;
        }
        return bFound;
    }

    __forceinline bool RemoveAt(const Key& aKey) {
        uint32_t uiHash = HashKey(aKey);
        bool bRemoved = false;
        if (pTable) {
            Entry* pEntry = &pTable[uiHash & (uiSize - 1)];
            if (pEntry->pNext) {
                Entry* pPrev = 0;
                do {
                    if (pEntry->first == aKey) {
                        bRemoved = true;
                        Entry* pNext = pEntry->pNext;
                        if (pNext == pSentinel) {
                            if (pPrev) {
                                pPrev->pNext = pSentinel;
                            }
                            pEntry->pNext = 0;
                        } else {
                            pEntry->pNext = 0;
                            memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
                            pNext->pNext = 0;
                        }
                        ++uiFreeCount;
                        break;
                    }
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                } while (pEntry != pSentinel);
            }
        }
        return bRemoved;
    }

    uint32_t uiTableFlags;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    Entry* pSentinel;
    void* pAllocatorState;
    Entry* pTable;
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap {
public:
    bool GetAt(const Key& aKey, Value& aValue) const {
        return kTable.GetAt(aKey, aValue);
    }

    __forceinline bool RemoveAt(const Key& aKey) {
        return kTable.RemoveAt(aKey);
    }

    void* pTraits;
    Table<Key, Value> kTable;
};

namespace BSScript {

class TypeInfo {
public:
    enum RawType {
        kNone = 0
    };

    TypeInfo() : data(0) {
        rawType = kNone;
    }

    union {
        uint64_t data;
        uint32_t rawType;
    };
};

class Variable {
public:
    Variable() : VarType(), uiValue(0) {}
    Variable(const Variable& aRHS) : VarType(), uiValue(0) {
        Assign(aRHS);
    }
    ~Variable() {
        Cleanup();
    }

    Variable& operator=(const Variable& aRHS) {
        Assign(aRHS);
        return *this;
    }

    TypeInfo VarType;
    uint64_t uiValue;

private:
    void Assign(const Variable& aRHS);
    void Cleanup();
};

class IProfilePolicy {
public:
    virtual ~IProfilePolicy();
    virtual void StackFramePushQueued(unsigned int auiStackID, unsigned int auiFrameNumber, const void* akQuery) = 0;
    virtual void StackFramePushed(unsigned int auiStackID, unsigned int auiFrameNumber, const void* akQuery) = 0;
    virtual void StackFramePopQueued(
        unsigned int auiStackID,
        unsigned int auiFrameNumber,
        const Variable& akSelf,
        const BSFixedString& asScriptName,
        const BSFixedString& asStateName,
        const BSFixedString& asFunctionName) = 0;
    virtual void StackFramePopped(
        unsigned int auiStackID,
        unsigned int auiFrameNumber,
        const Variable& akSelf,
        const BSFixedString& asScriptName,
        const BSFixedString& asStateName,
        const BSFixedString& asFunctionName) = 0;
};

}  // namespace BSScript

namespace GameScript {

namespace Internal {

class IProfileCallQuery {
public:
    virtual void GetSelf(BSScript::Variable& arSelf) const = 0;
    virtual const BSFixedString& GetScriptName() const = 0;
    virtual const BSFixedString& GetStateName() const = 0;
    virtual const BSFixedString& GetFunctionName() const = 0;
};

}  // namespace Internal

namespace {

class RawProfileCallQuery : public Internal::IProfileCallQuery {
public:
    RawProfileCallQuery(
        const BSScript::Variable& akSelf,
        const BSFixedString& asScriptName,
        const BSFixedString& asStateName,
        const BSFixedString& asFunctionName)
        : kSelf(akSelf)
        , sScriptName(asScriptName)
        , sStateName(asStateName)
        , sFunctionName(asFunctionName) {}

    virtual void GetSelf(BSScript::Variable& arSelf) const {
        arSelf = kSelf;
    }

    virtual const BSFixedString& GetScriptName() const {
        return sScriptName;
    }

    virtual const BSFixedString& GetStateName() const {
        return sStateName;
    }

    virtual const BSFixedString& GetFunctionName() const {
        return sFunctionName;
    }

    BSScript::Variable kSelf;
    BSFixedString sScriptName;
    BSFixedString sStateName;
    BSFixedString sFunctionName;
};

}  // namespace

class Profiler : public BSScript::IProfilePolicy {
private:
    void EvaluateStackMessage(
        const char* apMessageType,
        unsigned int auiStackID,
        unsigned int auiFrameNumber,
        Internal::IProfileCallQuery* apQuery);

protected:
    virtual void StackFramePopped(
        unsigned int auiStackID,
        unsigned int auiFrameNumber,
        const BSScript::Variable& akSelf,
        const BSFixedString& asScriptName,
        const BSFixedString& asStateName,
        const BSFixedString& asFunctionName);

    BSSpinLock kDataLock;
    BSLog* pGlobalProfilingLog;
    BSTHashMap<unsigned int, BSLog*, BSTDefaultScatterTable> kWatchedStacks;
};

// src: PC_PDB_2019 0x141344010
void Profiler::StackFramePopped(
    unsigned int auiStackID,
    unsigned int auiFrameNumber,
    const BSScript::Variable& akSelf,
    const BSFixedString& asScriptName,
    const BSFixedString& asStateName,
    const BSFixedString& asFunctionName)
{
    RawProfileCallQuery kquery(akSelf, asScriptName, asStateName, asFunctionName);
    BSAutoLock<BSSpinLock> kLock(kDataLock);

    EvaluateStackMessage("POP", auiStackID, auiFrameNumber, &kquery);

    if (auiFrameNumber == 0) {
        BSLog* pLog = 0;
        if (kWatchedStacks.GetAt(auiStackID, pLog)) {
            kWatchedStacks.RemoveAt(auiStackID);
            if (pLog) {
                pLog->~BSLog();
                MemoryManager::Instance().Deallocate(pLog, false);
            }
        }
    }
}

}  // namespace GameScript
}   // namespace f4m_141344010

// @f4 0x141344270
namespace f4m_141344270 {
// BSFixedString construction and destruction through the engine's string pool.
class BSFixedStringRef : public BSFixedString
{
public:
    BSFixedStringRef(const BSFixedString& arString) { FUN_141b41d70(arString); }
    BSFixedStringRef(const BSFixedStringRef& arString) { FUN_141b41d70(arString); }
    ~BSFixedStringRef() { FUN_141b41e60(); }
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    // BSFixedString::BSFixedString(const BSFixedString&) and BSFixedString::~BSFixedString (pdb names)
    void FUN_141b41d70(const BSFixedString& arString);
    void FUN_141b41e60();
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

namespace BSScript
{
    class Object
    {
    public:
        ~Object();
        void IncRef();
        unsigned int DecRef();
        unsigned __int64 GetHandle() const;
    };

    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const;
        virtual bool GetHandleType(unsigned __int64 auiHandle, unsigned int& auiType) const;
        virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const;
        virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 auiHandle) const;
        virtual unsigned __int64 EmptyHandle() const;
    };

    class IVirtualMachine
    {
    public:
        virtual void DeleteThis(unsigned int auiFlags);
        virtual void Unknown01();
        virtual void Unknown02();
        virtual void Unknown03();
        virtual void Unknown04();
        virtual void Unknown05();
        virtual void Unknown06();
        virtual void Unknown07();
        virtual void Unknown08();
        virtual void Unknown09();
        virtual void Unknown10();
        virtual void Unknown11();
        virtual void Unknown12();
        virtual void Unknown13();
        virtual void Unknown14();
        virtual void Unknown15();
        virtual void Unknown16();
        virtual void Unknown17();
        virtual void Unknown18();
        virtual void Unknown19();
        virtual void Unknown20();
        virtual void Unknown21();
        virtual void Unknown22();
        virtual void Unknown23();
        virtual void Unknown24();
        virtual void Unknown25();
        virtual void Unknown26();
        virtual void Unknown27();
        virtual void Unknown28();
        virtual void Unknown29();
        virtual void Unknown30();
        virtual void Unknown31();
        virtual void Unknown32();
        virtual void Unknown33();
        virtual void Unknown34();
        virtual void Unknown35();
        virtual void Unknown36();
        virtual void Unknown37();
        virtual void Unknown38();
        virtual void Unknown39();
        virtual void Unknown40();
        virtual void Unknown41();
        virtual void Unknown42();
        virtual void Unknown43();
        virtual void Unknown44();
        virtual void Unknown45();
        virtual void Unknown46();
        virtual void Unknown47();
        virtual void Unknown48();
        virtual void Unknown49();
        virtual void Unknown50();
        virtual IObjectHandlePolicy& GetObjectHandlePolicy();

        volatile long uiRefCount;
    };

    class VMPointer
    {
    public:
        VMPointer(IVirtualMachine* apVM) : pObject(0)
        {
            if (apVM)
            {
                pObject = apVM;
                _InterlockedIncrement(&apVM->uiRefCount);
            }
        }
        ~VMPointer()
        {
            if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
                pObject->DeleteThis(1);
        }
        IVirtualMachine* operator->() const { return pObject; }

        IVirtualMachine* pObject;
    };
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arPointer)
        {
            T* p = arPointer.pObject; pObject = p; if (arPointer.pObject) p->IncRef();
        }
        ~BSTSmartPointer()
        {
            T* p = pObject;
            if (p && p->DecRef() == 0)
            {
                p->~T();
                MemoryManager::Instance().Deallocate(p, false);
            }
        }

        T* pObject;
};

namespace BSScript
{

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) {}
        union
        {
            unsigned __int64 uiData;
            unsigned int uiRawType;
        };
    };

    class Variable
    {
    public:
        Variable() { kType.uiRawType = 0; uiValue = 0; }
        ~Variable() { Cleanup(); }
        const BSTSmartPointer<Object>& AsObjectReference() const;

    private:
        void Cleanup();

    public:
        TypeInfo kType;
        unsigned __int64 uiValue;
    };

    class IProfilePolicy
    {
    public:
        virtual ~IProfilePolicy();
    };
}

class GameVM
{
public:
    char cPad[0xb0];
    BSScript::IVirtualMachine* pImpl;
};

extern GameVM* DAT_1458d3308;

namespace GameScript
{
    namespace Internal
    {
        class IProfileCallQuery
        {
        public:
            virtual void GetSelf(BSScript::Variable& arSelf) const = 0;
            virtual const BSFixedString& GetScriptName() const = 0;
        };
    }

    class Profiler : public BSScript::IProfilePolicy
    {
    private:
        bool MatchesStackRoots(const Internal::IProfileCallQuery& aQuery) const;

    public:

        BSSpinLock kDataLock;
        void* pGlobalProfilingLog;
        char kWatchedStacks[0x30];
        char kWatchedScripts[0x30];
        char kWatchedObjects[0x30];
        struct RootArray : BSTArrayHeapAllocator, BSTArrayBase
        {
            typedef BSTTuple<BSFixedString, unsigned __int64> Elem;
            class const_iterator
            {
            public:
                const_iterator(const Elem* p) { pItem = p; }
                const Elem& operator*() const { return *pItem; }
                const_iterator& operator++() { ++pItem; return *this; }
                bool operator!=(const const_iterator& r) const { return pItem != r.pItem; }
                const Elem* pItem;
            };
            const_iterator begin() const
            {
                return !size ? 0 : (const Elem*)data;
            }
            const_iterator end() const
            {
                return !size ? 0 : (const Elem*)data + size;
            }
            template <class F>
            void ForEach(F& arFunctor) const
            {
                for (const_iterator pIt = begin(), pEnd = end(); pIt != pEnd; ++pIt) { if (arFunctor(*pIt)) break; }
            }
        } WatchedStackRoots;
        char ktimer[0x40];
    };

    struct MatchRootFunctor
    {
        BSFixedStringRef scriptName;
        unsigned __int64 uiEmptyHandle;
        unsigned __int64 uiSelfHandle;
        bool& rRetVal;

        bool operator()(const BSTTuple<BSFixedString, unsigned __int64>& arRoot)
        {
            if (arRoot.first.pData == scriptName.pData)
                rRetVal = arRoot.second == uiEmptyHandle || arRoot.second == uiSelfHandle;
            return rRetVal;
        }
    };

    // src: PC_PDB_2019 (name, parameter and local names)
    bool Profiler::MatchesStackRoots(const Internal::IProfileCallQuery& aQuery) const
    {
        bool retVal = false;
        if (WatchedStackRoots.size > 0)
        {
            BSFixedStringRef scriptName(aQuery.GetScriptName());
            BSScript::VMPointer spvm(DAT_1458d3308->pImpl);
            unsigned __int64 uiEmptyHandle = spvm->GetObjectHandlePolicy().EmptyHandle();
            BSScript::Variable kSelfVar;
            aQuery.GetSelf(kSelfVar);
            BSTSmartPointer<BSScript::Object> self(kSelfVar.AsObjectReference());
            unsigned __int64 uiSelfHandle = self.pObject ? self.pObject->GetHandle() : uiEmptyHandle;
            MatchRootFunctor kFunctor = { scriptName, uiEmptyHandle, uiSelfHandle, retVal };
            WatchedStackRoots.ForEach(kFunctor);
        }
        return retVal;
    }
}
}   // namespace f4m_141344270
