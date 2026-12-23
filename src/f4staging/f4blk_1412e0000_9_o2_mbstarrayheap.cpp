// src/f4staging/f4blk_1412e0000_9_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1412e9030
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1412e9030 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    uint32_t QLength() const;

    void* pData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T* begin() const { const T* p = 0; if (size) p = (const T*)QBuffer(); return p; }
    const T* end() const { if (!size) return 0; return (const T*)QBuffer() + size; }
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

// vftable of the CachedErrorMessageImpl holding the dump lambda
extern const void* const DAT_142d8e708[];

// the dump lambda: captures the registered object and the line's texts
struct DumpEventLambda
{
    DumpEventLambda(const BSTSmartPointer<BSScript::Object>& arspObject, const char* apLinePrefix, const char* apEventName) : rspObject(arspObject), pLinePrefix(apLinePrefix), pEventName(apEventName) {}

    const BSTSmartPointer<BSScript::Object>& rspObject;
    const char* pLinePrefix;
    const char* pEventName;
};

namespace BSScript
{
    namespace Internal
    {
        // the ICachedErrorMessage whose vftable is set by hand
        class __declspec(novtable) CachedErrorMessageBase : public ICachedErrorMessage
        {
        protected:
            explicit CachedErrorMessageBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
        };

        // CachedErrorMessageImpl<lambda>: builds the message with the lambda
        class __declspec(novtable) DumpEventMessage : public CachedErrorMessageBase
        {
        public:
            explicit DumpEventMessage(const DumpEventLambda& arFunctor) : CachedErrorMessageBase(DAT_142d8e708), rFunctor(arFunctor) {}

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const DumpEventLambda& rFunctor;    // +0x08
            BSFixedString sMessage;             // +0x10
        };
    }
}

namespace GameScript
{
    namespace Internal
    {
        class BroadcastEventManager
        {
        public:
            void DumpEventInformationToLog(const char* apLinePrefix, const char* apEventName, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const throw();

            mutable BSSpinLock EventLock;                                                                    // +0x00
            BSTArray<BSTSmartPointer<BSScript::Object>, BSTArrayHeapAllocator> WantsEvents;                  // +0x08
        };
    }
}

// src: PC_PDB_2019 0x1412e9030
void GameScript::Internal::BroadcastEventManager::DumpEventInformationToLog(const char* apLinePrefix, const char* apEventName, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const throw()
{
    BSAutoLock<BSSpinLock> kLock(EventLock);
    for (const BSTSmartPointer<BSScript::Object>& spObject : WantsEvents)
    {
        if (spObject.pObject && spObject->GetHandle() == aObject && (aScriptName.QLength() == 0 || BSScript::IsTypeOrParentType(aScriptName, *spObject)))
            arLogger.PostError(BSScript::Internal::DumpEventMessage(DumpEventLambda(spObject, apLinePrefix, apEventName)), BSScript::ErrorLogger::kInfo);
    }
}
}   // namespace f4m_1412e9030
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
