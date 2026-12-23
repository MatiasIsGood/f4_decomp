// src/f4staging/f4blk_1413d0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1413da020
namespace f4m_1413da020 {
// Looks up an entry keyed by a form and a name, passing it an object reference; reports a script error when the form is missing.

class BSFixedString;
void FUN_141b41ca0(BSFixedString* text);

class BSFixedString
{
public:
    BSFixedString() { FUN_141b41ca0(this); }
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413da020;

void FUN_14270a120(CachedErrorMessageBase_1413da020* message);
void FUN_14270a140(CachedErrorMessageBase_1413da020* message);
// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da10d0[];

struct CachedErrorMessageBase_1413da020
{
    CachedErrorMessageBase_1413da020(const void* const* table)
    {
        FUN_14270a120(this);
        vtable = table;
    }
    ~CachedErrorMessageBase_1413da020() { FUN_14270a140(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413da020 : CachedErrorMessageBase_1413da020
{
    CachedErrorMessageString_1413da020(const char* text) : CachedErrorMessageBase_1413da020(DAT_142d8dce0), message(text) {}

    const char* message;
    BSFixedString cachedText;
};


class VirtualMachine_1413da020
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
    virtual void ReportError(CachedErrorMessageBase_1413da020* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413da020* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413da020Object;

void FUN_1426ed160(Unknown1413da020Object* object);
int FUN_1426ed210(Unknown1413da020Object* object);
void FUN_1426ebfa0(Unknown1413da020Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413da020Object.
class Unknown1413da020Ref {
public:
    explicit Unknown1413da020Ref(Unknown1413da020Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413da020Ref()
    {
        Unknown1413da020Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413da020Object* object;
};

// A form; only its identifier is used here.
class Unknown1413da020Form
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

// Lookup key: a form identifier and a name.
struct Unknown1413da020Key
{
    Unknown1413da020Key(uint32_t formID, const BSFixedString& name) : formID(formID), name(name) {}

    uint32_t formID;
    BSFixedString name;
};

class Unknown145adc8f8;
extern Unknown145adc8f8* DAT_145adc8f8;
void FUN_1412cb380(Unknown145adc8f8* handler, const Unknown1413da020Key& key, Unknown1413da020Ref& ref);

void FUN_1413da020(VirtualMachine_1413da020* vm, uint32_t stackID, Unknown1413da020Object* object, Unknown1413da020Form* form, const BSFixedString& name)
{
    if (form) {
        Unknown1413da020Ref ref(object);
        FUN_1412cb380(DAT_145adc8f8, Unknown1413da020Key(form->formID, name), ref);
    } else {
        CachedErrorMessageString_1413da020 message(DAT_142da10d0);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413da020

// @f4 0x1413da160
namespace f4m_1413da160 {
// Passes two object references and an argument to a global handler; reports a script error when the second object is missing.

class BSFixedString;
void FUN_141b41ca0(BSFixedString* text);

class BSFixedString
{
public:
    BSFixedString() { FUN_141b41ca0(this); }
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413da160;

void FUN_14270a120(CachedErrorMessageBase_1413da160* message);
void FUN_14270a140(CachedErrorMessageBase_1413da160* message);
// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da1110[];

struct CachedErrorMessageBase_1413da160
{
    CachedErrorMessageBase_1413da160(const void* const* table)
    {
        FUN_14270a120(this);
        vtable = table;
    }
    ~CachedErrorMessageBase_1413da160() { FUN_14270a140(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413da160 : CachedErrorMessageBase_1413da160
{
    CachedErrorMessageString_1413da160(const char* text) : CachedErrorMessageBase_1413da160(DAT_142d8dce0), message(text) {}

    const char* message;
    BSFixedString cachedText;
};


class VirtualMachine_1413da160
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
    virtual void ReportError(CachedErrorMessageBase_1413da160* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413da160* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413da160Object;

void FUN_1426ed160(Unknown1413da160Object* object);
int FUN_1426ed210(Unknown1413da160Object* object);
void FUN_1426ebfa0(Unknown1413da160Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413da160Object.
class Unknown1413da160Ref {
public:
    explicit Unknown1413da160Ref(Unknown1413da160Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413da160Ref()
    {
        Unknown1413da160Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413da160Object* object;
};

class Unknown1413da160Arg;
class Unknown145adccc0;
extern Unknown145adccc0* DAT_145adccc0;
void FUN_141313570(Unknown145adccc0* handler, Unknown1413da160Ref* target, Unknown1413da160Arg* argument, Unknown1413da160Ref* source);

void FUN_1413da160(VirtualMachine_1413da160* vm, uint32_t stackID, Unknown1413da160Object* source, Unknown1413da160Object* target, Unknown1413da160Arg* argument)
{
    if (target) {
        Unknown1413da160Ref sourceRef(source);
        Unknown1413da160Ref targetRef(target);
        FUN_141313570(DAT_145adccc0, &targetRef, argument, &sourceRef);
    } else {
        CachedErrorMessageString_1413da160 message(DAT_142da1110);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413da160

// @f4 0x1413da440
namespace f4m_1413da440 {
// Passes an object reference, two forms and several tri-state values to a global handler; reports a script error when the first form is missing.

class BSFixedString;
void FUN_141b41ca0(BSFixedString* text);

class BSFixedString
{
public:
    BSFixedString() { FUN_141b41ca0(this); }
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413da440;

void FUN_14270a120(CachedErrorMessageBase_1413da440* message);
void FUN_14270a140(CachedErrorMessageBase_1413da440* message);
// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da11c0[];

struct CachedErrorMessageBase_1413da440
{
    CachedErrorMessageBase_1413da440(const void* const* table)
    {
        FUN_14270a120(this);
        vtable = table;
    }
    ~CachedErrorMessageBase_1413da440() { FUN_14270a140(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413da440 : CachedErrorMessageBase_1413da440
{
    CachedErrorMessageString_1413da440(const char* text) : CachedErrorMessageBase_1413da440(DAT_142d8dce0), message(text) {}

    const char* message;
    BSFixedString cachedText;
};


class Unknown1413da440Type;
class Unknown1413da440TypeSource;

class VirtualMachine_1413da440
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
    virtual Unknown1413da440TypeSource* GetTypeSource() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413da440* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413da440* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413da440Object;

void FUN_1426ed160(Unknown1413da440Object* object);
int FUN_1426ed210(Unknown1413da440Object* object);
void FUN_1426ebfa0(Unknown1413da440Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413da440Object.
class Unknown1413da440Ref {
public:
    explicit Unknown1413da440Ref(Unknown1413da440Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413da440Ref()
    {
        Unknown1413da440Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413da440Object* object;
};

class Unknown1413da440TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413da440Type* GetType() = 0;
};

class Unknown1413da440Form;
class Unknown1413da440Arg;
Unknown1413da440Type* FUN_1426ec110(Unknown1413da440Form* form);

class Unknown145adcbb0;
extern Unknown145adcbb0* DAT_145adcbb0;
void FUN_1412eac80(Unknown145adcbb0* handler, Unknown1413da440Ref* ref, Unknown1413da440Type* type, Unknown1413da440Type* otherType,
                   Unknown1413da440Arg* first, Unknown1413da440Arg* second, uint32_t state1, uint32_t state2, uint32_t state3, uint32_t state4, bool flag);

// Maps a script integer to a state: negative -> 0, zero -> 2, positive -> 1.
static uint32_t ToState_1413da440(int32_t value)
{
    if (value < 0) {
        return 0;
    }
    return value == 0 ? 2 : 1;
}

void FUN_1413da440(VirtualMachine_1413da440* vm, uint32_t stackID, Unknown1413da440Object* object, Unknown1413da440Form* form,
                   Unknown1413da440Form* otherForm, Unknown1413da440Arg* first, Unknown1413da440Arg* second,
                   int32_t value1, int32_t value2, int32_t value3, int32_t value4, bool flag)
{
    if (form) {
        Unknown1413da440Type* otherType = otherForm ? FUN_1426ec110(otherForm) : vm->GetTypeSource()->GetType();
        uint32_t state4 = ToState_1413da440(value4);
        uint32_t state3 = ToState_1413da440(value3);
        uint32_t state2 = ToState_1413da440(value2);
        uint32_t state1 = ToState_1413da440(value1);
        Unknown1413da440Ref ref(object);
        Unknown145adcbb0* handler = DAT_145adcbb0;
        FUN_1412eac80(handler, &ref, FUN_1426ec110(form), otherType, first, second, state1, state2, state3, state4, flag);
    } else {
        CachedErrorMessageString_1413da440 message(DAT_142da11c0);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413da440

// @f4 0x1413da870
namespace f4m_1413da870 {
// Hands an object and two types to a global handler; reports a script error when the first type source is missing.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413da870;

void FUN_14270a120(CachedErrorMessageBase_1413da870* message);
void FUN_14270a140(CachedErrorMessageBase_1413da870* message);
void FUN_141b41ca0(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da1270[];

struct CachedErrorMessageBase_1413da870
{
    CachedErrorMessageBase_1413da870() { FUN_14270a120(this); }
    ~CachedErrorMessageBase_1413da870() { FUN_14270a140(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413da870 : CachedErrorMessageBase_1413da870
{
    CachedErrorMessageString_1413da870(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        FUN_141b41ca0(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class Unknown1413da870Arg;
class Unknown1413da870TypeSource;

class VirtualMachine_1413da870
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
    virtual Unknown1413da870TypeSource* Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413da870* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413da870* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413da870Object;
class Unknown1413da870Type;

void FUN_1426ed160(Unknown1413da870Object* object);
int FUN_1426ed210(Unknown1413da870Object* object);
void FUN_1426ebfa0(Unknown1413da870Object* object);
Unknown1413da870Type* FUN_1426ec110(Unknown1413da870Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413da870Object.
class Unknown1413da870Ref {
public:
    explicit Unknown1413da870Ref(Unknown1413da870Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413da870Ref()
    {
        Unknown1413da870Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413da870Object* object;
};

class Unknown1413da870TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413da870Type* GetType() = 0;
};


class Unknown145adcbb0;
extern Unknown145adcbb0* DAT_145adcbb0;
void FUN_1412eb150(Unknown145adcbb0* handler, Unknown1413da870Ref* ref, Unknown1413da870Type* type, Unknown1413da870Type* baseType, Unknown1413da870Arg* argument, bool flag);

void FUN_1413da870(VirtualMachine_1413da870* vm, uint32_t stackID, Unknown1413da870Object* object, Unknown1413da870Object* typeObject, Unknown1413da870Object* baseObject, Unknown1413da870Arg* argument, bool flag)
{
    if (typeObject) {
        Unknown1413da870Type* baseType;
        if (baseObject) {
            baseType = FUN_1426ec110(baseObject);
        } else {
            baseType = vm->Unk33()->GetType();
        }
        Unknown1413da870Ref ref(object);
        Unknown145adcbb0* handler = DAT_145adcbb0;
        FUN_1412eb150(handler, &ref, FUN_1426ec110(typeObject), baseType, argument, flag);
    } else {
        CachedErrorMessageString_1413da870 message(DAT_142da1270);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413da870

// @f4 0x1413da9e0
namespace f4m_1413da9e0 {
// Hands an object to the menu handler, reporting a script error when the menu name is unknown.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413da9e0;

void FUN_14270a120(CachedErrorMessageBase_1413da9e0* message);
void FUN_14270a140(CachedErrorMessageBase_1413da9e0* message);
void FUN_141b41ca0(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<char*> vtable)
extern const void* DAT_142d8dfc8[];

struct CachedErrorMessageBase_1413da9e0
{
    CachedErrorMessageBase_1413da9e0() { FUN_14270a120(this); }
    ~CachedErrorMessageBase_1413da9e0() { FUN_14270a140(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413da9e0 : CachedErrorMessageBase_1413da9e0
{
    CachedErrorMessageString_1413da9e0(char* text)
    {
        vtable = DAT_142d8dfc8;
        message = text;
        FUN_141b41ca0(&cachedText);
    }

    char* message;
    BSFixedString cachedText;
};

class Unknown1413da9e0Arg;

class VirtualMachine_1413da9e0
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
    virtual void ReportError(CachedErrorMessageBase_1413da9e0* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413da9e0* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413da9e0Object;

void FUN_1426ed160(Unknown1413da9e0Object* object);
int FUN_1426ed210(Unknown1413da9e0Object* object);
void FUN_1426ebfa0(Unknown1413da9e0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413da9e0Object.
class Unknown1413da9e0Ref {
public:
    explicit Unknown1413da9e0Ref(Unknown1413da9e0Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413da9e0Ref()
    {
        Unknown1413da9e0Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413da9e0Object* object;
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

class Unknown145adcf00;
extern Unknown145adcf00* DAT_145adcf00;
bool FUN_1413375d0(Unknown145adcf00* handler, Unknown1413da9e0Arg* menuName);
void FUN_141337010(Unknown145adcf00* handler, Unknown1413da9e0Ref* ref, Unknown1413da9e0Arg* menuName);
const char* FUN_141b41fe0(Unknown1413da9e0Arg* menuName);

void FUN_1413da9e0(VirtualMachine_1413da9e0* vm, uint32_t stackID, Unknown1413da9e0Object* object, Unknown1413da9e0Arg* menuName)
{
    Unknown145adcf00* handler = DAT_145adcf00;
    if (FUN_1413375d0(handler, menuName)) {
        Unknown1413da9e0Ref ref(object);
        FUN_141337010(handler, &ref, menuName);
    } else {
        char text[1024];
        FormatTextBuffer(text, sizeof(text), "\"%s\" is not a valid menu name.", FUN_141b41fe0(menuName));
        CachedErrorMessageString_1413da9e0 message(text);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413da9e0

// @f4 0x1413dab40
namespace f4m_1413dab40 {
// A reference-counted object handed to the global owner; the class is not identified yet.
class Unknown1413d9340Object;

void FUN_1426ed160(Unknown1413d9340Object* object);
int FUN_1426ed210(Unknown1413d9340Object* object);
void FUN_1426ebfa0(Unknown1413d9340Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d9340Object.
class Unknown1413d9340Ref_1413dab40 {
public:
    explicit Unknown1413d9340Ref_1413dab40(Unknown1413d9340Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413d9340Ref_1413dab40()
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
extern Unknown145adcde0* DAT_145add090;
void FUN_141353d70(Unknown145adcde0* owner, Unknown1413d9340Ref_1413dab40* ref);

// Passes a new reference to the object on to the global owner.
void FUN_1413dab40(void* unused1, void* unused2, Unknown1413d9340Object* object)
{
    Unknown1413d9340Ref_1413dab40 ref(object);
    FUN_141353d70(DAT_145add090, &ref);
}
}   // namespace f4m_1413dab40

// @f4 0x1413dabd0
namespace f4m_1413dabd0 {
// A reference-counted object handed to the global owner; the class is not identified yet.
class Unknown1413d9340Object;

void FUN_1426ed160(Unknown1413d9340Object* object);
int FUN_1426ed210(Unknown1413d9340Object* object);
void FUN_1426ebfa0(Unknown1413d9340Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d9340Object.
class Unknown1413d9340Ref_1413dabd0 {
public:
    explicit Unknown1413d9340Ref_1413dabd0(Unknown1413d9340Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413d9340Ref_1413dabd0()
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
extern Unknown145adcde0* DAT_145add3c0;
void FUN_14146c170(Unknown145adcde0* owner, Unknown1413d9340Ref_1413dabd0* ref);

// Passes a new reference to the object on to the global owner.
void FUN_1413dabd0(void* unused1, void* unused2, Unknown1413d9340Object* object)
{
    Unknown1413d9340Ref_1413dabd0 ref(object);
    FUN_14146c170(DAT_145add3c0, &ref);
}
}   // namespace f4m_1413dabd0

// @f4 0x1413dac60
namespace f4m_1413dac60 {
// A reference-counted object handed to the global owner; the class is not identified yet.
class Unknown1413d9340Object;

void FUN_1426ed160(Unknown1413d9340Object* object);
int FUN_1426ed210(Unknown1413d9340Object* object);
void FUN_1426ebfa0(Unknown1413d9340Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d9340Object.
class Unknown1413d9340Ref_1413dac60 {
public:
    explicit Unknown1413d9340Ref_1413dac60(Unknown1413d9340Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413d9340Ref_1413dac60()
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
extern Unknown145adcde0* DAT_145add3d0;
void FUN_14147fa50(Unknown145adcde0* owner, Unknown1413d9340Ref_1413dac60* ref);

// Passes a new reference to the object on to the global owner.
void FUN_1413dac60(void* unused1, void* unused2, Unknown1413d9340Object* object)
{
    Unknown1413d9340Ref_1413dac60 ref(object);
    FUN_14147fa50(DAT_145add3d0, &ref);
}
}   // namespace f4m_1413dac60

// @f4 0x1413dacf0
namespace f4m_1413dacf0 {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413dacf0;

void FUN_14270a120(CachedErrorMessageBase_1413dacf0* message);
void FUN_14270a140(CachedErrorMessageBase_1413dacf0* message);
void FUN_141b41ca0(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];

struct CachedErrorMessageBase_1413dacf0
{
    CachedErrorMessageBase_1413dacf0() { FUN_14270a120(this); }
    ~CachedErrorMessageBase_1413dacf0() { FUN_14270a140(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413dacf0 : CachedErrorMessageBase_1413dacf0
{
    CachedErrorMessageString_1413dacf0(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        FUN_141b41ca0(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};


class VirtualMachine_1413dacf0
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
    virtual void ReportError(CachedErrorMessageBase_1413dacf0* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413dacf0* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413dacf0Object;
class Unknown1413dacf0Type;

void FUN_1426ed160(Unknown1413dacf0Object* object);
int FUN_1426ed210(Unknown1413dacf0Object* object);
void FUN_1426ebfa0(Unknown1413dacf0Object* object);
Unknown1413dacf0Type* FUN_1426ec110(Unknown1413dacf0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413dacf0Object.
class Unknown1413dacf0Ref {
public:
    explicit Unknown1413dacf0Ref(Unknown1413dacf0Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413dacf0Ref()
    {
        Unknown1413dacf0Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413dacf0Object* object;
};

class Unknown145adcbb0;
extern Unknown145adcbb0* DAT_145adcbb0;
extern const char DAT_142da12c0[];
void FUN_1412eb570(Unknown145adcbb0* handler, Unknown1413dacf0Ref* ref, Unknown1413dacf0Type* type);

void FUN_1413dacf0(VirtualMachine_1413dacf0* vm, uint32_t stackID, Unknown1413dacf0Object* object, Unknown1413dacf0Object* source)
{
    if (source) {
        Unknown1413dacf0Ref ref(object);
        Unknown145adcbb0* handler = DAT_145adcbb0;
        FUN_1412eb570(handler, &ref, FUN_1426ec110(source));
    } else {
        CachedErrorMessageString_1413dacf0 message(DAT_142da12c0);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413dacf0

// @f4 0x1413dae20
namespace f4m_1413dae20 {
// Passes an object, typed by a second object, to the virtual machine; reports a script error if the second object is missing.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413dae20;

void FUN_14270a120(CachedErrorMessageBase_1413dae20* message);
void FUN_14270a140(CachedErrorMessageBase_1413dae20* message);
void FUN_141b41ca0(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da1308[];

struct CachedErrorMessageBase_1413dae20
{
    CachedErrorMessageBase_1413dae20() { FUN_14270a120(this); }
    ~CachedErrorMessageBase_1413dae20() { FUN_14270a140(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413dae20 : CachedErrorMessageBase_1413dae20
{
    CachedErrorMessageString_1413dae20(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        FUN_141b41ca0(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class Unknown1413dae20Arg;
class Unknown1413dae20Type;
class Unknown1413dae20Ref;

class VirtualMachine_1413dae20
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
    virtual void Unk29(Unknown1413dae20Type* type, Unknown1413dae20Arg* argument, Unknown1413dae20Ref* ref) = 0;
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
    virtual void ReportError(CachedErrorMessageBase_1413dae20* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413dae20* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413dae20Object;
class Unknown1413dae20Type;

void FUN_1426ed160(Unknown1413dae20Object* object);
int FUN_1426ed210(Unknown1413dae20Object* object);
void FUN_1426ebfa0(Unknown1413dae20Object* object);
Unknown1413dae20Type* FUN_1426ec110(Unknown1413dae20Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413dae20Object.
class Unknown1413dae20Ref {
public:
    explicit Unknown1413dae20Ref(Unknown1413dae20Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413dae20Ref()
    {
        Unknown1413dae20Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413dae20Object* object;
};


void FUN_1413dae20(VirtualMachine_1413dae20* vm, uint32_t stackID, Unknown1413dae20Object* object, Unknown1413dae20Object* typeSource, Unknown1413dae20Arg* argument)
{
    if (typeSource) {
        Unknown1413dae20Type* type = FUN_1426ec110(typeSource);
        Unknown1413dae20Ref ref(object);
        vm->Unk29(type, argument, &ref);
    } else {
        CachedErrorMessageString_1413dae20 message(DAT_142da1308);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413dae20
