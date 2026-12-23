// src/f4staging/f4blk_141460000_e_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14146e7c0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_14146e7c0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

// a string in a fixed buffer
template <uint32_t N>
class FixedLengthMemoryManagementPol
{
protected:
    char acBuffer[N];
};

template <class T, uint32_t N, template <uint32_t> class Pol>
class BSStringT : public Pol<N>
{
public:
    BSStringT() : pString(0), usLength(0), usMaxLength(0) {}

    int SPrintF(const char* apFormat, ...);

    T* pString;             // +0x40
    uint16_t usLength;      // +0x48
    uint16_t usMaxLength;   // +0x4a
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        T& operator*() const { return *pItem; }
        T* pItem;
    };

    iterator begin() { T* p = 0; if (size) p = (T*)QBuffer(); return iterator(p); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)QBuffer() + size); }

    template <class F>
    __forceinline void ForEach(F& arFunctor)
    {
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (arFunctor(*it) != BSContainer::kContinue)
                break;
        }
    }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }

    T* pObject;
};

namespace BSScript
{
    class Object
    {
    public:
        uint64_t GetHandle() const;
    };

    bool IsTypeOrParentType(const BSFixedString& arTypeName, const Object& arObject);

    // an error message built only when it is shown
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };

        void PostError(const ICachedErrorMessage& arMessage, Severity aeSeverity) { PostCachedError(arMessage, aeSeverity); }

    private:
        void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
    };
}

template <class T, class Compare, class Heap>
class BSTPriorityQueue : public BSTArray<T, BSTArrayHeapAllocator>
{
};

struct BSTDefaultBinaryHeap;

class GameVM
{
public:
    uint32_t GetCurrentVMTime() const;
    uint32_t GetCurrentVMGameTime() const;
};

// the game's VM
extern GameVM* DAT_1458d3308;

// the dump format
extern const char DAT_142d8e0e0[];

// vftable of the CachedErrorMessageImpl holding the header lambda
extern const void* const DAT_142db59b0[];

typedef BSStringT<char, 64, FixedLengthMemoryManagementPol> DumpString;

// the header lambda: captures the line's prefix
struct DumpHeaderLambda
{
    explicit DumpHeaderLambda(const char* apLinePrefix) : pLinePrefix(apLinePrefix) {}

    const char* pLinePrefix;
};

namespace BSScript
{
    namespace Internal
    {
        class __declspec(novtable) CachedErrorMessageBase : public ICachedErrorMessage
        {
        protected:
            explicit CachedErrorMessageBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
        };

        class __declspec(novtable) DumpHeaderMessage : public CachedErrorMessageBase
        {
        public:
            explicit DumpHeaderMessage(const DumpHeaderLambda& arFunctor) : CachedErrorMessageBase(DAT_142db59b0), rFunctor(arFunctor) {}

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const DumpHeaderLambda& rFunctor;   // +0x08
            BSFixedString sMessage;             // +0x10
        };
    }
}

namespace GameScript
{
    namespace Internal
    {
        class ScriptTimer;
    }

    typedef BSTSmartPointer<Internal::ScriptTimer> ScriptTimerPtr;

    // dumps one real-time timer
    struct DumpTimerLambda
    {
        DumpTimerLambda(uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger, DumpString& arPrefix, uint32_t auiTime)
            : uiObject(aObject), rScriptName(aScriptName), rLogger(arLogger), rPrefix(arPrefix), uiTime(auiTime) {}

        BSContainer::ForEachResult FUN_14146fe40(const ScriptTimerPtr& arspTimer) const;
        BSContainer::ForEachResult operator()(const ScriptTimerPtr& arspTimer) const { return FUN_14146fe40(arspTimer); }

        uint64_t uiObject;
        const BSFixedString& rScriptName;
        BSScript::ErrorLogger& rLogger;
        DumpString& rPrefix;
        uint32_t uiTime;
    };

    // dumps one game-time timer
    struct DumpGameTimerLambda
    {
        DumpGameTimerLambda(uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger, DumpString& arPrefix, uint32_t auiTime)
            : uiObject(aObject), rScriptName(aScriptName), rLogger(arLogger), rPrefix(arPrefix), uiTime(auiTime) {}

        BSContainer::ForEachResult FUN_14146ffb0(const ScriptTimerPtr& arspTimer) const;
        BSContainer::ForEachResult operator()(const ScriptTimerPtr& arspTimer) const { return FUN_14146ffb0(arspTimer); }

        uint64_t uiObject;
        const BSFixedString& rScriptName;
        BSScript::ErrorLogger& rLogger;
        DumpString& rPrefix;
        uint32_t uiTime;
    };

    class TimerEventHandler
    {
    public:
        struct ScriptTimerCompare;

        void DumpEventInformationToLog(const char* apLinePrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const throw();

        uint64_t uiUnk00[14];                                                                                       // +0x00
        mutable BSSpinLock TimerLock;                                                                               // +0x70
        mutable BSTPriorityQueue<ScriptTimerPtr, ScriptTimerCompare, BSTDefaultBinaryHeap> TimerQueue;              // +0x78
        mutable BSTPriorityQueue<ScriptTimerPtr, ScriptTimerCompare, BSTDefaultBinaryHeap> TimerGameTimeQueue;      // +0x90
    };
}

// src: PC_PDB_2019 0x14146e7c0
void GameScript::TimerEventHandler::DumpEventInformationToLog(const char* apLinePrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const throw()
{
    DumpString sPrefix;
    sPrefix.SPrintF(DAT_142d8e0e0, apLinePrefix);
    arLogger.PostError(BSScript::Internal::DumpHeaderMessage(DumpHeaderLambda(apLinePrefix)), BSScript::ErrorLogger::kInfo);
    uint32_t uiTime = DAT_1458d3308->GetCurrentVMTime();
    uint32_t uiGameTime = DAT_1458d3308->GetCurrentVMGameTime();
    BSAutoLock<BSSpinLock> kLock(TimerLock);
    DumpTimerLambda kTimerFunctor(aObject, aScriptName, arLogger, sPrefix, uiTime);
    TimerQueue.ForEach(kTimerFunctor);
    DumpGameTimerLambda kGameTimerFunctor(aObject, aScriptName, arLogger, sPrefix, uiGameTime);
    TimerGameTimeQueue.ForEach(kGameTimerFunctor);
}
}   // namespace f4m_14146e7c0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
