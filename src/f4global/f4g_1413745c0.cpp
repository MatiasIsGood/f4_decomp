#include "f4_common.h"
#include <new>

class GameVM;

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    const char* pString;
};

namespace BSScript
{
class IVirtualMachine;

// The log a script VM reports its errors to.
class ErrorLogger
{
    friend class ::GameVM;

public:
    enum Severity
    {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };

private:
    void PostCachedError(const class ICachedErrorMessage& arMessage, Severity aeSeverity);
};

// An error message that is only formatted when the log asks for it.
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
};

class IVMDebugInterface
{
public:
    virtual ~IVMDebugInterface();
    virtual void DumpRunningStacksToLog();
    virtual void DumpStackFrameToLog(uint32_t auiStackID, uint32_t auiFrame, bool abVariables);
    virtual void GetStackFrame(uint32_t auiStackID, uint32_t auiFrame, bool abVariables, BSFixedString& arResult);
    virtual void DumpPersistenceInformationToLog(const char* apPrefix, uint64_t aObject) const;
    virtual void DumpEventRelayInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName) const;
};

class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t auiType, uint64_t aHandle) const;
    virtual bool GetHandleType(uint64_t aHandle, uint32_t& auiType) const;
    virtual bool IsHandleLoaded(uint64_t aHandle) const;
    virtual bool IsHandleObjectAvailable(uint64_t aHandle) const;
    virtual bool ShouldAttemptToCleanHandle(uint64_t aHandle) const;
    virtual uint64_t EmptyHandle() const;
};
}

namespace GameScript
{
class AnimCallbackMgr
{
public:
    void DumpEventInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
};
class CombatEventHandler
{
public:
    void DumpEventInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName, const BSScript::IVirtualMachine& arVM) const;
};
class CustomEventHandler
{
public:
    void DumpEventInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
};
class DistanceEventHandler
{
public:
    void DumpEventInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
};
class InventoryEventHandler
{
public:
    void DumpEventInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
};
class LOSEventHandler
{
public:
    void DumpEventInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
};
class MenuEventHandler
{
public:
    void DumpEventInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
};
class SleepEventHandler
{
public:
    void DumpEventInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
};
class TeleportEventHandler
{
public:
    void DumpEventInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
};
class TimerEventHandler
{
public:
    void DumpEventInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
};
class TrackedStatsEventHandler
{
public:
    void DumpEventInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
};
class WaitEventHandler
{
public:
    void DumpEventInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
};
}

// The event handler singletons.
extern GameScript::AnimCallbackMgr* DAT_145adc8f8;
extern GameScript::CombatEventHandler* DAT_145adcbb0;
extern GameScript::CustomEventHandler* DAT_145adccc0;
extern GameScript::DistanceEventHandler* DAT_1459da220;
extern GameScript::InventoryEventHandler* DAT_145adcde0;
extern GameScript::LOSEventHandler* DAT_1459da228;
extern GameScript::MenuEventHandler* DAT_145adcf00;
extern GameScript::SleepEventHandler* DAT_145add090;
extern GameScript::TeleportEventHandler* DAT_145add3c0;
extern GameScript::TimerEventHandler* DAT_1459da230;
extern GameScript::TrackedStatsEventHandler* DAT_145add3c8;
extern GameScript::WaitEventHandler* DAT_145add3d0;

// BSScript::Internal::CachedErrorMessageImpl<lambda> vtable (the closure type is unnamed).  src: RTTI
extern const void* DAT_142d933f8[];

// Captures of the message lambda: the object, the script name and the VM.
struct EventRegistrationsMessageFunctor
{
    EventRegistrationsMessageFunctor(uint64_t aObjectHandle, const BSFixedString& arScriptName, GameVM* apVM) :
        aObject(aObjectHandle), aScriptName(arScriptName), pVM(apVM)
    {
    }

    uint64_t aObject;
    BSFixedString aScriptName;
    GameVM* pVM;
};

// The CachedErrorMessageImpl<lambda> base part: sets the lambda's vtable after ICachedErrorMessage's constructor.
class __declspec(novtable) EventRegistrationsMessageBase : public BSScript::ICachedErrorMessage
{
protected:
    EventRegistrationsMessageBase() { *reinterpret_cast<const void* const**>(this) = DAT_142d933f8; }
};

// CachedErrorMessageImpl<lambda>: the functor and the formatted text.
class __declspec(novtable) EventRegistrationsMessage : public EventRegistrationsMessageBase
{
public:
    explicit EventRegistrationsMessage(const EventRegistrationsMessageFunctor& arFunctor) : pFunctor(&arFunctor) {}
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

private:
    const EventRegistrationsMessageFunctor* pFunctor;
    BSFixedString kCachedMessage;
};

template <class T>
class BSTSmartPointer
{
public:
    T& operator*() const { return *pObject; }

    T* pObject;
};

class GameVM
{
public:
    void DumpEventRegistrationsToLog(uint64_t aObject, const BSFixedString& aScriptName);

    char pad000[0xB0];
    BSTSmartPointer<BSScript::IVirtualMachine> impl;  // B0
    void* pSaveLoadInterface;                         // B8
    BSScript::IVMDebugInterface* pDebugInterface;     // C0
    char pad0C8[0x130 - 0xC8];
    BSScript::ErrorLogger kLogger;                    // 130
    char pad131[0x1E0 - 0x131];
    BSScript::IObjectHandlePolicy kHandlePolicy;      // 1E0
};

// src: PC_PDB_2019 0x1413745c0
void GameVM::DumpEventRegistrationsToLog(uint64_t aObject, const BSFixedString& aScriptName)
{
    const BSScript::IObjectHandlePolicy& rHandlePolicy = kHandlePolicy;
    if (aObject != rHandlePolicy.EmptyHandle() && pDebugInterface) {
        kLogger.PostCachedError(EventRegistrationsMessage(EventRegistrationsMessageFunctor(aObject, aScriptName, this)), BSScript::ErrorLogger::kInfo);
        pDebugInterface->DumpEventRelayInformationToLog("\t", aObject, aScriptName);
        DAT_145adc8f8->DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        DAT_145adcbb0->DumpEventInformationToLog("\t", aObject, aScriptName, *impl);
        DAT_145adccc0->DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        DAT_1459da220->DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        DAT_145adcde0->DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        DAT_1459da228->DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        DAT_145adcf00->DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        DAT_145add090->DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        DAT_145add3c0->DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        DAT_1459da230->DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        DAT_145add3c8->DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        DAT_145add3d0->DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
    }
}
