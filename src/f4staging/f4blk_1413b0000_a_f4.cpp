// src/f4staging/f4blk_1413b0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>

// @f4 0x1413ba460
namespace f4m_1413ba460 {
namespace BSStringPool { class Entry; }

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;

private:
    BSStringPool::Entry* pData;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BSTThreadScrapFunction;
template <class T, class Policy> class BSTSet;
template <class T, class Allocator, int N> class BSTObjectArena;
struct BSTScatterTableDefaultHashPolicy;
struct BSTObjectArenaScrapAlloc;
namespace BSContainer { enum ForEachResult : int; }
namespace BSJobs { class JobList; }

namespace BSScript {
class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError, kFatal };
};

class ObjectTypeInfo;
class StructTypeInfo;
class TypeInfo { public: enum RawType : int; };
class Struct;
class Array;
class IFunction;
class Object;
class Variable;
class IStackCallbackFunctor;
class BoundScript;

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString&) const = 0;
};

namespace Internal {
template <class T> class CachedErrorMessageImpl;

template <>
class CachedErrorMessageImpl<char*> : public ICachedErrorMessage {
public:
    explicit CachedErrorMessageImpl(const char* aMessage) : message(aMessage) {}
    virtual void GetErrorMessage(BSFixedString&) const;

private:
    const char* message;
    mutable BSFixedString cachedMessage;
};
}

class IVirtualMachine {
public:
    template <class T>
    void PostErrorToLogger(const T& aMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const
    {
        Internal::CachedErrorMessageImpl<typename std::decay<T>::type> message(aMessage);
        PostCachedErrorToLogger(message, auiStackID, aeSeverity);
    }

private:
    // Earlier interface entries establish the position of PostCachedErrorToLogger.
    virtual ~IVirtualMachine() = 0;
    virtual void UnknownVirtual8() = 0;
    virtual void UnknownVirtual10() = 0;
    virtual void Update(float) = 0;
    virtual void UpdateTasklets(float) = 0;
    virtual void UnknownVirtual28() = 0;
    virtual void UnknownVirtual30() = 0;
    virtual bool RegisterObjectType(unsigned int, char const*) = 0;
    virtual bool GetScriptObjectType(unsigned int, BSTSmartPointer<ObjectTypeInfo>&) = 0;
    virtual bool GetScriptObjectType(BSFixedString const&, BSTSmartPointer<ObjectTypeInfo>&) = 0;
    virtual bool GetScriptObjectTypeNoLoad(unsigned int, BSTSmartPointer<ObjectTypeInfo>&) const = 0;
    virtual bool GetScriptObjectTypeNoLoad(BSFixedString const&, BSTSmartPointer<ObjectTypeInfo>&) const = 0;
    virtual void UnknownVirtual60() = 0;
    virtual void GetScriptObjectsWithATypeID(BSScrapArray<BSFixedString>&) const = 0;
    virtual bool GetParentNativeType(BSFixedString const&, BSTSmartPointer<ObjectTypeInfo>&) = 0;
    virtual bool TypeIsValid(BSFixedString const&) = 0;
    virtual bool ReloadType(char const*) = 0;
    virtual void TasksToJobs(BSJobs::JobList&) = 0;
    virtual void CalculateFullReloadList(BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> const&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
    virtual void UnknownVirtual98() = 0;
    virtual bool GetScriptStructTypeNoLoad(BSFixedString const&, BSTSmartPointer<StructTypeInfo>&) const = 0;
    virtual bool GetChildStructTypes(BSFixedString const&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
    virtual void UnknownVirtualB0() = 0;
    virtual void UnknownVirtualB8() = 0;
    virtual bool CreateStruct(BSFixedString const&, BSTSmartPointer<Struct>&) = 0;
    virtual void UnknownVirtualC8() = 0;
    virtual bool CreateArray(TypeInfo::RawType, BSFixedString const&, unsigned int, BSTSmartPointer<Array>&) = 0;
    virtual bool BindNativeMethod(IFunction*) = 0;
    virtual void SetCallableFromTasklets(char const*, char const*, char const*, bool) = 0;
    virtual void UnknownVirtualE8() = 0;
    virtual void ForEachBoundObject(uint64_t, BSTThreadScrapFunction<BSContainer::ForEachResult(Object*)> const&) = 0;
    virtual void UnknownVirtualF8() = 0;
    virtual void MoveBoundObjects(uint64_t, uint64_t) = 0;
    virtual void ResetAllBoundObjects(uint64_t) = 0;
    virtual bool CastObject(BSTSmartPointer<Object> const&, BSTSmartPointer<ObjectTypeInfo> const&, BSTSmartPointer<Object>&) = 0;
    virtual bool SetPropertyValue(BSTSmartPointer<Object> const&, char const*, Variable const&, BSTSmartPointer<IStackCallbackFunctor> const&) = 0;
    virtual bool GetPropertyValue(BSTSmartPointer<Object> const&, char const*, BSTSmartPointer<IStackCallbackFunctor> const&) = 0;
    virtual void UnknownVirtual128() = 0;
    virtual bool GetVariableValue(uint64_t, BSFixedString const&, unsigned int, Variable&) const = 0;
    virtual bool HandleImplementsEvent(uint64_t, BSFixedString const&) const = 0;
    virtual bool AddEventRelay(uint64_t, BSFixedString const&, BSTSmartPointer<Object> const&) = 0;
    virtual void RemoveEventRelay(uint64_t, BSFixedString const&, BSTSmartPointer<Object> const&) = 0;
    virtual void RemoveAllEventRelays(BSTSmartPointer<Object> const&) = 0;
    virtual void SendEvent(uint64_t, BSFixedString const&, BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)> const&, BSTThreadScrapFunction<bool(BSTSmartPointer<Object> const&)> const&, BSTSmartPointer<IStackCallbackFunctor> const&) = 0;
    virtual bool DispatchStaticCall(BSFixedString const&, BSFixedString const&, BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)> const&, BSTSmartPointer<IStackCallbackFunctor> const&) = 0;
    virtual void UnknownVirtual168() = 0;
    virtual bool DispatchMethodCall(uint64_t, BSFixedString const&, BSFixedString const&, BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)> const&, BSTSmartPointer<IStackCallbackFunctor> const&) = 0;
    virtual bool DispatchUnboundMethodCall(uint64_t, BSTSmartPointer<BoundScript> const&, BSFixedString const&, BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)> const&, BSTSmartPointer<IStackCallbackFunctor> const&) = 0;
    virtual void UnknownVirtual180() = 0;
    virtual void ReturnFromLatent(unsigned int, Variable const&) = 0;
    virtual void UnknownVirtual190() = 0;
    virtual void UnknownVirtual198() = 0;
    virtual void UnknownVirtual1A0() = 0;
    virtual void UnknownVirtual1A8() = 0;
    virtual void UnknownVirtual1B0() = 0;
    virtual void UnknownVirtual1B8() = 0;
    virtual void UnknownVirtual1C0() = 0;
    virtual void UnknownVirtual1C8() = 0;
    virtual void UnknownVirtual1D0() = 0;
    virtual void UnknownVirtual1D8() = 0;
    virtual void PostCachedErrorToLogger(ICachedErrorMessage const&, unsigned int, ErrorLogger::Severity) const = 0;
};
}

class GameVM {
public:
    bool LogToUserLog(const BSFixedString& aLog, const char* apText, BSScript::ErrorLogger::Severity aeSeverity);
};

extern GameVM* DAT_1458d3308;  // GameVM::pinstanceS
extern bool DAT_143818dc0;     // script tracing enabled (inferred)
int BSsprintf(char* apBuffer, size_t aSize, const char* apFormat, ...);

namespace GameScript {
namespace {
// src: PC_PDB_2019 0x1413ba460
bool st_Debug_TraceUser(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*,
                        const BSFixedString& arg1, const BSFixedString& arg2, unsigned int arg3)
{
    bool success = false;
    if (DAT_143818dc0) {
        if (arg3 >= BSScript::ErrorLogger::kFatal) {
            char sbuffer[128];  // formatted diagnostic text
            BSsprintf(sbuffer, sizeof(sbuffer), "Trace error severity is out of range: %u", arg3);
            apVM->PostErrorToLogger(sbuffer, auiStackID, BSScript::ErrorLogger::kError);
        } else {
            success = DAT_1458d3308->LogToUserLog(arg1, arg2.QString(), static_cast<BSScript::ErrorLogger::Severity>(arg3));
        }
    }
    return success;
}
}
}
}   // namespace f4m_1413ba460
