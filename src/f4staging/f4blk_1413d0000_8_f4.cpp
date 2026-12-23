// src/f4staging/f4blk_1413d0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1413d8000
namespace f4m_1413d8000 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apBlock, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* pData;
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            pObject->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && pOld->DecRef() == 0)
            delete pOld;
    }

    T* pObject;
};

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::Object)
class Object
{
public:
    ~Object();
    static void operator delete(void* apBlock) { MemoryManager::GetSingleton().Deallocate(apBlock, false); }

    unsigned __int64 GetHandle() const;
    void IncRef();
    unsigned int DecRef();
    void CastToString(char* apBuffer, unsigned int auiBufferSize, bool abIncludeHandle) const;
};

// src: PC_PDB_2019 (BSScript::IObjectHandlePolicy)
class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual unsigned __int64 EmptyHandle() const;
};
} // namespace BSScript

namespace BSScript
{
class Object;
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

class ErrorLogger
{
public:
    enum Severity
    {
        kInfo,
        kWarning,
        kError,
        kFatal
    };
};

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void Slot8();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual const IObjectHandlePolicy& GetObjectHandlePolicy() const;
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);
};
} // namespace BSScript

class TESForm;

extern BSScript::IObjectHandlePolicy* DAT_14671e578;

namespace GameScript
{
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);
void LogHandleError(unsigned __int64 auiHandle, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

// src: PC_PDB_2019 (GameScript::CombatEventHandler)
class CombatEventHandler
{
public:
    enum BoolFilter
    {
        kIgnore = 0,
        kTrue = 1,
        kFalse = 2
    };

    static BoolFilter ToBoolFilter(int aiValue)
    {
        if (aiValue < 0)
            return kIgnore;
        return aiValue != 0 ? kTrue : kFalse;
    }

    bool ValidHitTarget(unsigned __int64 auiTarget);
    bool ValidHitCauseFilter(unsigned __int64 auiCause);
    bool ValidHitSourceFilter(const TESForm* apSource);
    bool ValidHitProjectileFilter(const TESForm* apProjectile);
    void RegisterForHitEvent(const BSTSmartPointer<BSScript::Object>& arspScript, unsigned __int64 auiTarget, unsigned __int64 auiCause, const TESForm* apSource,
                             const TESForm* apProjectile, BoolFilter aePowerAttack, BoolFilter aeSneakAttack, BoolFilter aeBashAttack, BoolFilter aeHitBlocked,
                             bool abMatch);
};
} // namespace GameScript

// GameScript::CombatEventHandler::pinstanceS.  src: PC_PDB_2019 (static member)
extern GameScript::CombatEventHandler* DAT_145adcbb0;

namespace GameScript
{
// GameScript::`anonymous namespace'::mem_ScriptObject_RegisterForHitEvent
// src: PC_PDB_2019 0x1413d8000
void FUN_1413d8000(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::Object* apSelf, BSScript::Object* arg1, BSScript::Object* arg2, TESForm* arg3,
                   TESForm* arg4, int arg5, int arg6, int arg7, int arg8, bool arg9)
{
    if (apSelf->GetHandle() != DAT_14671e578->EmptyHandle())
    {
        unsigned __int64 uiEmpty = apVM->GetObjectHandlePolicy().EmptyHandle();
        unsigned __int64 uiTarget = arg1 ? arg1->GetHandle() : uiEmpty;
        unsigned __int64 uiCause = arg2 ? arg2->GetHandle() : uiEmpty;
        CombatEventHandler* pHandler = DAT_145adcbb0;
        if (pHandler->ValidHitTarget(uiTarget))
        {
            if (pHandler->ValidHitCauseFilter(uiCause))
            {
                if (pHandler->ValidHitSourceFilter(arg3))
                {
                    if (pHandler->ValidHitProjectileFilter(arg4))
                    {
                        pHandler->RegisterForHitEvent(BSTSmartPointer<BSScript::Object>(apSelf), uiTarget, uiCause, arg3, arg4, CombatEventHandler::ToBoolFilter(arg5),
                                                      CombatEventHandler::ToBoolFilter(arg6), CombatEventHandler::ToBoolFilter(arg7),
                                                      CombatEventHandler::ToBoolFilter(arg8), arg9);
                    }
                    else
                    {
                        LogFormError(arg4, "is not a valid OnHit projectile filter", apVM, auiStackID, BSScript::ErrorLogger::kError);
                    }
                }
                else
                {
                    LogFormError(arg3, "is not a valid OnHit source filter", apVM, auiStackID, BSScript::ErrorLogger::kError);
                }
            }
            else
            {
                LogHandleError(uiCause, "is not a valid OnHit cause filter", apVM, auiStackID, BSScript::ErrorLogger::kError);
            }
        }
        else
        {
            LogHandleError(uiTarget, "is not a valid OnHit target", apVM, auiStackID, BSScript::ErrorLogger::kError);
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot register unbound script to receive hit events"), auiStackID,
                        BSScript::ErrorLogger::kError);
    }
}
} // namespace GameScript
}   // namespace f4m_1413d8000

// @f4 0x1413d8310
namespace f4m_1413d8310 {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d8310;

void FUN_14270a120(CachedErrorMessageBase_1413d8310* message);
void FUN_14270a140(CachedErrorMessageBase_1413d8310* message);
void FUN_141b41ca0(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da0c90[];

struct CachedErrorMessageBase_1413d8310
{
    CachedErrorMessageBase_1413d8310() { FUN_14270a120(this); }
    ~CachedErrorMessageBase_1413d8310() { FUN_14270a140(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d8310 : CachedErrorMessageBase_1413d8310
{
    CachedErrorMessageString_1413d8310(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        FUN_141b41ca0(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class VirtualMachine_1413d8310
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d8310* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d8310* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d8310Object;
class Unknown1413d8310Type;

void FUN_1426ed160(Unknown1413d8310Object* object);
int FUN_1426ed210(Unknown1413d8310Object* object);
void FUN_1426ebfa0(Unknown1413d8310Object* object);
Unknown1413d8310Type* FUN_1426ec110(Unknown1413d8310Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d8310Object.
class Unknown1413d8310Ref {
public:
    explicit Unknown1413d8310Ref(Unknown1413d8310Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413d8310Ref()
    {
        Unknown1413d8310Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d8310Object* object;
};

class Unknown1413d8310TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d8310Type* GetType() = 0;
};

extern Unknown1413d8310TypeSource* DAT_14671e578;

class Unknown145adcf00;
extern Unknown145adcf00* DAT_145adcf00;
void FUN_1413371c0(Unknown145adcf00* handler, Unknown1413d8310Ref* ref);

void FUN_1413d8310(VirtualMachine_1413d8310* vm, uint32_t stackID, Unknown1413d8310Object* object)
{
    Unknown1413d8310Type* expected = DAT_14671e578->GetType();
    if (FUN_1426ec110(object) != expected) {
        Unknown1413d8310Ref ref(object);
        FUN_1413371c0(DAT_145adcf00, &ref);
    } else {
        CachedErrorMessageString_1413d8310 message(DAT_142da0c90);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d8310

// @f4 0x1413d8680
namespace f4m_1413d8680 {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d8680;

void FUN_14270a120(CachedErrorMessageBase_1413d8680* message);
void FUN_14270a140(CachedErrorMessageBase_1413d8680* message);
void FUN_141b41ca0(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> and CachedErrorMessageImpl<char*> vtables)
extern const void* DAT_142d8dce0[];
extern const void* DAT_142d8dfc8[];
extern const char DAT_142da0c90[];

struct CachedErrorMessageBase_1413d8680
{
    CachedErrorMessageBase_1413d8680() { FUN_14270a120(this); }
    ~CachedErrorMessageBase_1413d8680() { FUN_14270a140(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d8680 : CachedErrorMessageBase_1413d8680
{
    CachedErrorMessageString_1413d8680(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        FUN_141b41ca0(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

struct CachedErrorMessageText_1413d8680 : CachedErrorMessageBase_1413d8680
{
    CachedErrorMessageText_1413d8680(char* text)
    {
        vtable = DAT_142d8dfc8;
        message = text;
        FUN_141b41ca0(&cachedText);
    }

    char* message;
    BSFixedString cachedText;
};

class Unknown1413d8680Arg;

class VirtualMachine_1413d8680
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d8680* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d8680* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d8680Object;
class Unknown1413d8680Type;

void FUN_1426ed160(Unknown1413d8680Object* object);
int FUN_1426ed210(Unknown1413d8680Object* object);
void FUN_1426ebfa0(Unknown1413d8680Object* object);
Unknown1413d8680Type* FUN_1426ec110(Unknown1413d8680Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d8680Object.
class Unknown1413d8680Ref {
public:
    explicit Unknown1413d8680Ref(Unknown1413d8680Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413d8680Ref()
    {
        Unknown1413d8680Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d8680Object* object;
};

class Unknown1413d8680TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d8680Type* GetType() = 0;
};

extern Unknown1413d8680TypeSource* DAT_14671e578;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

class Unknown145adcf00;
extern Unknown145adcf00* DAT_145adcf00;
bool FUN_1413375d0(Unknown145adcf00* handler, Unknown1413d8680Arg* menuName);
void FUN_141336f50(Unknown145adcf00* handler, Unknown1413d8680Ref* ref, Unknown1413d8680Arg* menuName);
const char* FUN_141b41fe0(Unknown1413d8680Arg* menuName);

void FUN_1413d8680(VirtualMachine_1413d8680* vm, uint32_t stackID, Unknown1413d8680Object* object, Unknown1413d8680Arg* menuName)
{
    Unknown1413d8680Type* expected = DAT_14671e578->GetType();
    if (FUN_1426ec110(object) != expected) {
        Unknown145adcf00* handler = DAT_145adcf00;
        if (FUN_1413375d0(handler, menuName)) {
            Unknown1413d8680Ref ref(object);
            FUN_141336f50(handler, &ref, menuName);
        } else {
            char text[1024];
            FormatTextBuffer(text, sizeof(text), "\"%s\" is not a valid menu name.", FUN_141b41fe0(menuName));
            CachedErrorMessageText_1413d8680 message(text);
            vm->ReportError(&message, stackID, 2);
        }
    } else {
        CachedErrorMessageString_1413d8680 message(DAT_142da0c90);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d8680

// @f4 0x1413d8820
namespace f4m_1413d8820 {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d8820;

void FUN_14270a120(CachedErrorMessageBase_1413d8820* message);
void FUN_14270a140(CachedErrorMessageBase_1413d8820* message);
void FUN_141b41ca0(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da0dc8[];

struct CachedErrorMessageBase_1413d8820
{
    CachedErrorMessageBase_1413d8820() { FUN_14270a120(this); }
    ~CachedErrorMessageBase_1413d8820() { FUN_14270a140(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d8820 : CachedErrorMessageBase_1413d8820
{
    CachedErrorMessageString_1413d8820(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        FUN_141b41ca0(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};


class VirtualMachine_1413d8820
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d8820* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d8820* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d8820Object;
class Unknown1413d8820Type;

void FUN_1426ed160(Unknown1413d8820Object* object);
int FUN_1426ed210(Unknown1413d8820Object* object);
void FUN_1426ebfa0(Unknown1413d8820Object* object);
Unknown1413d8820Type* FUN_1426ec110(Unknown1413d8820Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d8820Object.
class Unknown1413d8820Ref {
public:
    explicit Unknown1413d8820Ref(Unknown1413d8820Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413d8820Ref()
    {
        Unknown1413d8820Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d8820Object* object;
};

class Unknown1413d8820TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d8820Type* GetType() = 0;
};

extern Unknown1413d8820TypeSource* DAT_14671e578;

class Unknown145add090;
extern Unknown145add090* DAT_145add090;
void FUN_141353d60(Unknown145add090* handler, Unknown1413d8820Ref* ref);

void FUN_1413d8820(VirtualMachine_1413d8820* vm, uint32_t stackID, Unknown1413d8820Object* object)
{
    Unknown1413d8820Type* expected = DAT_14671e578->GetType();
    if (FUN_1426ec110(object) != expected) {
        Unknown1413d8820Ref ref(object);
        FUN_141353d60(DAT_145add090, &ref);
    } else {
        CachedErrorMessageString_1413d8820 message(DAT_142da0dc8);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d8820

// @f4 0x1413d8950
namespace f4m_1413d8950 {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d8950;

void FUN_14270a120(CachedErrorMessageBase_1413d8950* message);
void FUN_14270a140(CachedErrorMessageBase_1413d8950* message);
void FUN_141b41ca0(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da0e10[];

struct CachedErrorMessageBase_1413d8950
{
    CachedErrorMessageBase_1413d8950() { FUN_14270a120(this); }
    ~CachedErrorMessageBase_1413d8950() { FUN_14270a140(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d8950 : CachedErrorMessageBase_1413d8950
{
    CachedErrorMessageString_1413d8950(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        FUN_141b41ca0(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class Unknown1413d8950Arg;

class VirtualMachine_1413d8950
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d8950* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d8950* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d8950Object;
class Unknown1413d8950Type;

void FUN_1426ed160(Unknown1413d8950Object* object);
int FUN_1426ed210(Unknown1413d8950Object* object);
void FUN_1426ebfa0(Unknown1413d8950Object* object);
Unknown1413d8950Type* FUN_1426ec110(Unknown1413d8950Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d8950Object.
class Unknown1413d8950Ref {
public:
    explicit Unknown1413d8950Ref(Unknown1413d8950Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413d8950Ref()
    {
        Unknown1413d8950Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d8950Object* object;
};

class Unknown1413d8950TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d8950Type* GetType() = 0;
};

extern Unknown1413d8950TypeSource* DAT_14671e578;

class Unknown145add3c0;
extern Unknown145add3c0* DAT_145add3c0;
void FUN_14146c160(Unknown145add3c0* handler, Unknown1413d8950Ref* ref);

void FUN_1413d8950(VirtualMachine_1413d8950* vm, uint32_t stackID, Unknown1413d8950Object* object)
{
    Unknown1413d8950Type* expected = DAT_14671e578->GetType();
    if (FUN_1426ec110(object) != expected) {
        Unknown1413d8950Ref ref(object);
        FUN_14146c160(DAT_145add3c0, &ref);
    } else {
        CachedErrorMessageString_1413d8950 message(DAT_142da0e10);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d8950

// @f4 0x1413d8a80
namespace f4m_1413d8a80 {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d8a80;

void FUN_14270a120(CachedErrorMessageBase_1413d8a80* message);
void FUN_14270a140(CachedErrorMessageBase_1413d8a80* message);
void FUN_141b41ca0(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da0e58[];

struct CachedErrorMessageBase_1413d8a80
{
    CachedErrorMessageBase_1413d8a80() { FUN_14270a120(this); }
    ~CachedErrorMessageBase_1413d8a80() { FUN_14270a140(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d8a80 : CachedErrorMessageBase_1413d8a80
{
    CachedErrorMessageString_1413d8a80(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        FUN_141b41ca0(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};


class VirtualMachine_1413d8a80
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d8a80* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d8a80* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d8a80Object;
class Unknown1413d8a80Type;

void FUN_1426ed160(Unknown1413d8a80Object* object);
int FUN_1426ed210(Unknown1413d8a80Object* object);
void FUN_1426ebfa0(Unknown1413d8a80Object* object);
Unknown1413d8a80Type* FUN_1426ec110(Unknown1413d8a80Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d8a80Object.
class Unknown1413d8a80Ref {
public:
    explicit Unknown1413d8a80Ref(Unknown1413d8a80Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413d8a80Ref()
    {
        Unknown1413d8a80Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d8a80Object* object;
};

class Unknown1413d8a80TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d8a80Type* GetType() = 0;
};

extern Unknown1413d8a80TypeSource* DAT_14671e578;

class Unknown145add3d0;
extern Unknown145add3d0* DAT_145add3d0;
void FUN_14147fa40(Unknown145add3d0* handler, Unknown1413d8a80Ref* ref);

void FUN_1413d8a80(VirtualMachine_1413d8a80* vm, uint32_t stackID, Unknown1413d8a80Object* object)
{
    Unknown1413d8a80Type* expected = DAT_14671e578->GetType();
    if (FUN_1426ec110(object) != expected) {
        Unknown1413d8a80Ref ref(object);
        FUN_14147fa40(DAT_145add3d0, &ref);
    } else {
        CachedErrorMessageString_1413d8a80 message(DAT_142da0e58);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d8a80

// @f4 0x1413d8d50
namespace f4m_1413d8d50 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apBlock, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* pData;
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T> class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            pObject->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && pOld->DecRef() == 0)
            delete pOld;
    }

    T* pObject;
};

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::Object)
class Object
{
public:
    ~Object();
    static void operator delete(void* apBlock) { MemoryManager::GetSingleton().Deallocate(apBlock, false); }

    unsigned __int64 GetHandle() const;
    void IncRef();
    unsigned int DecRef();
    void CastToString(char* apBuffer, unsigned int auiBufferSize, bool abIncludeHandle) const;
};

// src: PC_PDB_2019 (BSScript::IObjectHandlePolicy)
class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual unsigned __int64 EmptyHandle() const;
};
} // namespace BSScript

namespace BSScript
{
class Object;
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

class ErrorLogger
{
public:
    enum Severity
    {
        kInfo,
        kWarning,
        kError,
        kFatal
    };
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual bool CanRegisterForRemoteEvent(unsigned __int64 auiSourceHandle, const BSFixedString& arEventName);
    virtual bool RegisterForRemoteEvent(unsigned __int64 auiSourceHandle, const BSFixedString& arEventName, const BSTSmartPointer<Object>& arspTarget);
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);

    template <class T> void PostErrorToLogger(const T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;
};
} // namespace BSScript

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiBufferSize, const char* apFormat, ...);

extern BSScript::IObjectHandlePolicy* DAT_14671e578;
extern const char DAT_142da0f08[];
extern const char DAT_142da0f78[];

namespace GameScript
{
// src: PC_PDB_2019 0x1413d8d50
bool mem_ScriptObject_RegisterForRemoteEvent(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::Object* apSelf, BSScript::Object* arg1, const BSFixedString& arg2)
{
    bool bResult = false;
    if (apSelf->GetHandle() != DAT_14671e578->EmptyHandle())
    {
        if (arg1)
        {
            unsigned __int64 uiSourceHandle = arg1->GetHandle();
            if (apVM->CanRegisterForRemoteEvent(uiSourceHandle, arg2))
            {
                bResult = apVM->RegisterForRemoteEvent(uiSourceHandle, arg2, BSTSmartPointer<BSScript::Object>(apSelf));
            }
            else
            {
                char objBuffer[1024];
                arg1->CastToString(objBuffer, 1024, false);
                char errorBuffer[1024];
                FormatTextBuffer(errorBuffer, 1024, DAT_142da0f08, objBuffer, arg2.QString());
                apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<char*>(errorBuffer), auiStackID, BSScript::ErrorLogger::kError);
            }
        }
        else
        {
            apVM->PostErrorToLogger("Cannot register for an event from a None object", auiStackID, BSScript::ErrorLogger::kError);
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_142da0f78), auiStackID, BSScript::ErrorLogger::kError);
    }
    return bResult;
}
} // namespace GameScript
}   // namespace f4m_1413d8d50

// @f4 0x1413d8fa0
namespace f4m_1413d8fa0 {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d8fa0;

void FUN_14270a120(CachedErrorMessageBase_1413d8fa0* message);
void FUN_14270a140(CachedErrorMessageBase_1413d8fa0* message);
void FUN_141b41ca0(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> and CachedErrorMessageImpl<lambda> vtables)
extern const void* DAT_142d8dce0[];
extern const void* DAT_142da2f30[];
extern const char DAT_142da0fb0[];

struct CachedErrorMessageBase_1413d8fa0
{
    CachedErrorMessageBase_1413d8fa0() { FUN_14270a120(this); }
    ~CachedErrorMessageBase_1413d8fa0() { FUN_14270a140(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d8fa0 : CachedErrorMessageBase_1413d8fa0
{
    CachedErrorMessageString_1413d8fa0(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        FUN_141b41ca0(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class Unknown1413d8fa0Arg;

// Error message built lazily from a captured argument.
struct CachedErrorMessageLambda_1413d8fa0 : CachedErrorMessageBase_1413d8fa0
{
    CachedErrorMessageLambda_1413d8fa0(Unknown1413d8fa0Arg** captured)
    {
        vtable = DAT_142da2f30;
        argument = captured;
        FUN_141b41ca0(&cachedText);
    }

    Unknown1413d8fa0Arg** argument;
    BSFixedString cachedText;
};

class VirtualMachine_1413d8fa0
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d8fa0* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d8fa0* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d8fa0Object;
class Unknown1413d8fa0Type;

void FUN_1426ed160(Unknown1413d8fa0Object* object);
int FUN_1426ed210(Unknown1413d8fa0Object* object);
void FUN_1426ebfa0(Unknown1413d8fa0Object* object);
Unknown1413d8fa0Type* FUN_1426ec110(Unknown1413d8fa0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d8fa0Object.
class Unknown1413d8fa0Ref {
public:
    explicit Unknown1413d8fa0Ref(Unknown1413d8fa0Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413d8fa0Ref()
    {
        Unknown1413d8fa0Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d8fa0Object* object;
};

class Unknown1413d8fa0TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d8fa0Type* GetType() = 0;
};

extern Unknown1413d8fa0TypeSource* DAT_14671e578;

class Unknown145add3c8;
extern Unknown145add3c8* DAT_145add3c8;
bool FUN_141474c60(Unknown145add3c8* handler, Unknown1413d8fa0Ref* ref, Unknown1413d8fa0Arg* argument, uint32_t flags);

void FUN_1413d8fa0(VirtualMachine_1413d8fa0* vm, uint32_t stackID, Unknown1413d8fa0Object* object, Unknown1413d8fa0Arg* argument, uint32_t flags)
{
    Unknown1413d8fa0Type* expected = DAT_14671e578->GetType();
    if (FUN_1426ec110(object) != expected) {
        bool failed;
        {
            Unknown1413d8fa0Ref ref(object);
            failed = !FUN_141474c60(DAT_145add3c8, &ref, argument, flags);
        }
        if (failed) {
            Unknown1413d8fa0Arg* captured = argument;
            CachedErrorMessageLambda_1413d8fa0 message(&captured);
            vm->ReportErrorNoStack(&message, 2);
        }
    } else {
        CachedErrorMessageString_1413d8fa0 message(DAT_142da0fb0);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d8fa0
