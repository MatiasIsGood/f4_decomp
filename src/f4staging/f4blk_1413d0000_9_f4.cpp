// src/f4staging/f4blk_1413d0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1413d9340
namespace f4m_1413d9340 {
// A reference-counted object handed to the global owner; the class is not identified yet.
class Unknown1413d9340Object;

void FUN_1426ed160(Unknown1413d9340Object* object);
int FUN_1426ed210(Unknown1413d9340Object* object);
void FUN_1426ebfa0(Unknown1413d9340Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d9340Object.
class Unknown1413d9340Ref {
public:
    explicit Unknown1413d9340Ref(Unknown1413d9340Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413d9340Ref()
    {
        Unknown1413d9340Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d9340Object* object;
};

class Unknown145adcde0;
extern Unknown145adcde0* DAT_145adcde0;
void FUN_141327540(Unknown145adcde0* owner, Unknown1413d9340Ref* ref);

// Passes a new reference to the object on to the global owner.
void FUN_1413d9340(void* unused1, void* unused2, Unknown1413d9340Object* object)
{
    Unknown1413d9340Ref ref(object);
    FUN_141327540(DAT_145adcde0, &ref);
}
}   // namespace f4m_1413d9340

// @f4 0x1413d9460
namespace f4m_1413d9460 {
// Collects the values held by a script variable and hands them, with an object, to a global handler.

// A 16-byte script value; the class is not identified yet.
struct Unknown1413d9460Value;
void FUN_1426f0960(Unknown1413d9460Value* value);

struct Unknown1413d9460Value
{
    ~Unknown1413d9460Value() { FUN_1426f0960(this); }

    uint64_t type;
    uint64_t data;
};

void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);

// A scratch-heap array of values.
struct Unknown1413d9460ValueArray
{
    Unknown1413d9460ValueArray()
    {
        allocator.heap = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        FUN_141b10d00(&base);
    }
    ~Unknown1413d9460ValueArray()
    {
        Unknown1413d9460Value* items = static_cast<Unknown1413d9460Value*>(allocator.data);
        if (items) {
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~Unknown1413d9460Value();
            }
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

class VirtualMachine_1413d9460;

// A reference-counted object; the class is not identified yet.
class Unknown1413d9460Object;

void FUN_1426ed160(Unknown1413d9460Object* object);
int FUN_1426ed210(Unknown1413d9460Object* object);
void FUN_1426ebfa0(Unknown1413d9460Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d9460Object.
class Unknown1413d9460Ref {
public:
    explicit Unknown1413d9460Ref(Unknown1413d9460Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413d9460Ref()
    {
        Unknown1413d9460Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d9460Object* object;
};

class Unknown1413d9460Arg;
class Unknown145adccc0;
extern Unknown145adccc0* DAT_145adccc0;

void FUN_1413dde40(const Unknown1413d9460Value& value, Unknown1413d9460ValueArray* values, VirtualMachine_1413d9460* vm);
void FUN_141313770(Unknown145adccc0* handler, Unknown1413d9460Ref* ref, Unknown1413d9460Arg* argument, Unknown1413d9460ValueArray* values);

void FUN_1413d9460(VirtualMachine_1413d9460* vm, uint32_t stackID, Unknown1413d9460Object* object, Unknown1413d9460Arg* argument, Unknown1413d9460Value value)
{
    Unknown1413d9460ValueArray values;
    FUN_1413dde40(value, &values, vm);
    Unknown1413d9460Ref ref(object);
    FUN_141313770(DAT_145adccc0, &ref, argument, &values);
}
}   // namespace f4m_1413d9460

// @f4 0x1413d9660
#pragma push_macro("VSLOT")
namespace f4m_1413d9660 {
// GameScript::(anonymous namespace)::mem_ScriptObject_SetPropertyValueNoWait: asks the VM to set the named property
// on the script object without waiting (no callback); on failure posts an error through the VM's stack trace
// (severity kError).
// No exception frame in the game: builds without /EHsc.
// Q14: CachedErrorMessageImpl<lambda_ef55d7a0aba434f7f25bdb3b01ce777b>'s vtable cannot bind by name (VC2012 lambda
// hashes depend on the source path), so a novtable stand-in installs extern DAT_142da2f48 as the vptr (user OK 2026-12-03).

#define VSLOT(n) virtual void VirtualSlot##n();

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    operator const char*() const { return QString(); }

    BSStringPool::Entry* pData;
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript {
class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class __declspec(novtable) CachedErrorMessageVtable : public ICachedErrorMessage {
protected:
    // Q14: stand-in vptr store for the lambda-named vtable (see file header)
    CachedErrorMessageVtable() { *reinterpret_cast<const void* const**>(this) = T::Vtable(); }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public CachedErrorMessageVtable<T> {
public:
    CachedErrorMessageImpl(const T& arFunctor) : rFunctor(arFunctor) {}
    virtual void GetErrorMessage(BSFixedString& arMessage) const;

    const T& rFunctor;                     // 08
    mutable BSFixedString sCachedMessage;  // 10
};
}

class Object {
public:
    ~Object();
    void IncRef();
    unsigned int DecRef();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    unsigned int uiFlags;           // 00
    void* pType;                    // 08
    BSFixedString sCurrentState;    // 10
    void* pLockStructure;           // 18
    unsigned __int64 hHandle;       // 20
    unsigned int uiRefCountAndHandleLock;   // 28
};

class IStackCallbackFunctor {
public:
    virtual ~IStackCallbackFunctor();
    volatile long uiRefCount;   // 08
};

class TypeInfo {
public:
    unsigned __int64 uiData;
};

class Variable {
public:
    ~Variable() { Cleanup(); }
private:
    void Cleanup();
    TypeInfo VarType;           // 00
    unsigned __int64 uiValue;   // 08
};
}

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

template <>
class BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> {
public:
    BSTSmartPointer(BSScript::Object* apObject) : ptr(apObject) {
        if (ptr)
            ptr->IncRef();
    }
    ~BSTSmartPointer() {
        BSScript::Object* p = ptr;
        if (p && p->DecRef() == 0)
            delete p;
    }
private:
    BSScript::Object* ptr;
};

template <>
class BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        BSScript::IStackCallbackFunctor* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
private:
    BSScript::IStackCallbackFunctor* ptr;
};

namespace BSScript {
class IVirtualMachine {
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34)
    virtual bool SetPropertyValue(const BSTSmartPointer<Object>& arObject, const char* apPropertyName, const Variable& arNewValue,
                                  const BSTSmartPointer<IStackCallbackFunctor>& arCallback);   // +0x118
    VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    virtual void TraceStack(const ICachedErrorMessage& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);   // +0x1e0

    template <class T>
    void PostErrorToLogger(const T& arFunctor, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) {
        TraceStack(Internal::CachedErrorMessageImpl<T>(arFunctor), auiStackID, aeSeverity);
    }
};
}

extern const void* const DAT_142da2f48[];   // vtable of CachedErrorMessageImpl<lambda_ef55d7a0aba434f7f25bdb3b01ce777b>

namespace GameScript {
namespace {
// the error lambda's closure: [apSelf, &arg1]
struct SetPropertyErrorClosure_1413d9660 {
    SetPropertyErrorClosure_1413d9660(BSScript::Object* apObject, const BSFixedString& arName) : apSelf(apObject), arg1(arName) {}
    static const void* const* Vtable() { return DAT_142da2f48; }

    BSScript::Object* apSelf;
    const BSFixedString& arg1;
};

// src: PC_PDB_2019 0x1413d9660
void mem_ScriptObject_SetPropertyValueNoWait(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::Object* apSelf,
                                             const BSFixedString& arg1, BSScript::Variable arg2) {
    if (!apVM->SetPropertyValue(BSTSmartPointer<BSScript::Object>(apSelf), arg1, arg2, BSTSmartPointer<BSScript::IStackCallbackFunctor>()))
        apVM->PostErrorToLogger(SetPropertyErrorClosure_1413d9660(apSelf, arg1), auiStackID, BSScript::ErrorLogger::kError);
}
}
}
}   // namespace f4m_1413d9660
#pragma pop_macro("VSLOT")

// @f4 0x1413d98a0
namespace f4m_1413d98a0 {
// Starts a script timer for a bound object, reporting a script error for unbound scripts.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d98a0;

void FUN_14270a120(CachedErrorMessageBase_1413d98a0* message);
void FUN_14270a140(CachedErrorMessageBase_1413d98a0* message);
void FUN_141b41ca0(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];

struct CachedErrorMessageBase_1413d98a0
{
    CachedErrorMessageBase_1413d98a0() { FUN_14270a120(this); }
    ~CachedErrorMessageBase_1413d98a0() { FUN_14270a140(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d98a0 : CachedErrorMessageBase_1413d98a0
{
    CachedErrorMessageString_1413d98a0(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        FUN_141b41ca0(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class Unknown1413d98a0Arg;

class VirtualMachine_1413d98a0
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
    virtual void ReportError(CachedErrorMessageBase_1413d98a0* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d98a0* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d98a0Object;
class Unknown1413d98a0Type;

void FUN_1426ed160(Unknown1413d98a0Object* object);
int FUN_1426ed210(Unknown1413d98a0Object* object);
void FUN_1426ebfa0(Unknown1413d98a0Object* object);
Unknown1413d98a0Type* FUN_1426ec110(Unknown1413d98a0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d98a0Object.
class Unknown1413d98a0Ref {
public:
    explicit Unknown1413d98a0Ref(Unknown1413d98a0Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413d98a0Ref()
    {
        Unknown1413d98a0Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d98a0Object* object;
};

class Unknown1413d98a0TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d98a0Type* GetType() = 0;
};

extern Unknown1413d98a0TypeSource* DAT_14671e578;

class Unknown1459da230;
extern Unknown1459da230* DAT_1459da230;
void FUN_14146db90(Unknown1459da230* timers, float interval, uint32_t timerID, Unknown1413d98a0Ref* ref);

void FUN_1413d98a0(VirtualMachine_1413d98a0* vm, uint32_t stackID, Unknown1413d98a0Object* object, float interval, uint32_t timerID)
{
    Unknown1413d98a0Type* expected = DAT_14671e578->GetType();
    if (FUN_1426ec110(object) != expected) {
        Unknown1413d98a0Ref ref(object);
        FUN_14146db90(DAT_1459da230, interval, timerID, &ref);
    } else {
        CachedErrorMessageString_1413d98a0 message("Unbound scripts cannot start timers");
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d98a0

// @f4 0x1413d9bd0
namespace f4m_1413d9bd0 {
// A reference-counted object handed to the global owner; the class is not identified yet.
class Unknown1413d9340Object;

void FUN_1426ed160(Unknown1413d9340Object* object);
int FUN_1426ed210(Unknown1413d9340Object* object);
void FUN_1426ebfa0(Unknown1413d9340Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d9340Object.
class Unknown1413d9340Ref_1413d9bd0 {
public:
    explicit Unknown1413d9340Ref_1413d9bd0(Unknown1413d9340Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413d9340Ref_1413d9bd0()
    {
        Unknown1413d9340Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d9340Object* object;
};

class Unknown145adcde0;
extern Unknown145adcde0* DAT_145adccc0;
void FUN_1413136f0(Unknown145adcde0* owner, Unknown1413d9340Ref_1413d9bd0* ref);

// Passes a new reference to the object on to the global owner.
void FUN_1413d9bd0(void* unused1, void* unused2, Unknown1413d9340Object* object)
{
    Unknown1413d9340Ref_1413d9bd0 ref(object);
    FUN_1413136f0(DAT_145adccc0, &ref);
}
}   // namespace f4m_1413d9bd0

// @f4 0x1413d9de0
namespace f4m_1413d9de0 {
// A reference-counted object handed to the global owner; the class is not identified yet.
class Unknown1413d9340Object;

void FUN_1426ed160(Unknown1413d9340Object* object);
int FUN_1426ed210(Unknown1413d9340Object* object);
void FUN_1426ebfa0(Unknown1413d9340Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d9340Object.
class Unknown1413d9340Ref_1413d9de0 {
public:
    explicit Unknown1413d9340Ref_1413d9de0(Unknown1413d9340Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413d9340Ref_1413d9de0()
    {
        Unknown1413d9340Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d9340Object* object;
};

class Unknown145adcde0;
extern Unknown145adcde0* DAT_145adcf00;
void FUN_1413370d0(Unknown145adcde0* owner, Unknown1413d9340Ref_1413d9de0* ref);

// Passes a new reference to the object on to the global owner.
void FUN_1413d9de0(void* unused1, void* unused2, Unknown1413d9340Object* object)
{
    Unknown1413d9340Ref_1413d9de0 ref(object);
    FUN_1413370d0(DAT_145adcf00, &ref);
}
}   // namespace f4m_1413d9de0

// @f4 0x1413d9e70
namespace f4m_1413d9e70 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct CountedObject;
void FUN_1426ed160(CountedObject* object);
uint32_t FUN_1426ed210(CountedObject* object);
void FUN_1426ebfa0(CountedObject* object);

// A counted pointer that destroys and frees its object on the last release.
class CountedPointer {
public:
    CountedPointer(CountedObject* object) : object(object) {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~CountedPointer() {
        CountedObject* held = object;
        if (held && FUN_1426ed210(held) == 0) {
            FUN_1426ebfa0(held);
            GetMemoryManager().Deallocate(held, false);
        }
    }

    CountedObject* object;
};

struct ObjectQueue;
extern ObjectQueue* DAT_145adcbb0;
void FUN_1412eb630(ObjectQueue* queue, CountedPointer& object);

// Hands object to the global queue, holding a reference for the duration.
void FUN_1413d9e70(void* unused1, void* unused2, CountedObject* object) {
    CountedPointer pointer(object);
    FUN_1412eb630(DAT_145adcbb0, pointer);
}
}   // namespace f4m_1413d9e70

// @f4 0x1413d9f90
namespace f4m_1413d9f90 {
// A reference-counted object handed to the global owner; the class is not identified yet.
class Unknown1413d9340Object;

void FUN_1426ed160(Unknown1413d9340Object* object);
int FUN_1426ed210(Unknown1413d9340Object* object);
void FUN_1426ebfa0(Unknown1413d9340Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d9340Object.
class Unknown1413d9340Ref_1413d9f90 {
public:
    explicit Unknown1413d9340Ref_1413d9f90(Unknown1413d9340Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413d9340Ref_1413d9f90()
    {
        Unknown1413d9340Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d9340Object* object;
};

class Unknown145adcde0;
extern Unknown145adcde0* DAT_145add3c8;
void FUN_141474e00(Unknown145adcde0* owner, Unknown1413d9340Ref_1413d9f90* ref);

// Passes a new reference to the object on to the global owner.
void FUN_1413d9f90(void* unused1, void* unused2, Unknown1413d9340Object* object)
{
    Unknown1413d9340Ref_1413d9f90 ref(object);
    FUN_141474e00(DAT_145add3c8, &ref);
}
}   // namespace f4m_1413d9f90
