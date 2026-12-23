// src/f4staging/f4blk_1413d0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1413d7080
namespace f4m_1413d7080 {
// Checks an object's type, then looks up an entry keyed by a form and a name with an object reference; reports a script error on failure.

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

struct CachedErrorMessageBase_1413d7080;

void FUN_14270a120(CachedErrorMessageBase_1413d7080* message);
void FUN_14270a140(CachedErrorMessageBase_1413d7080* message);
// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da08a0[];

struct CachedErrorMessageBase_1413d7080
{
    CachedErrorMessageBase_1413d7080(const void* const* table)
    {
        FUN_14270a120(this);
        vtable = table;
    }
    ~CachedErrorMessageBase_1413d7080() { FUN_14270a140(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d7080 : CachedErrorMessageBase_1413d7080
{
    CachedErrorMessageString_1413d7080(const char* text) : CachedErrorMessageBase_1413d7080(DAT_142d8dce0), message(text) {}

    const char* message;
    BSFixedString cachedText;
};


class VirtualMachine_1413d7080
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
    virtual void ReportError(CachedErrorMessageBase_1413d7080* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d7080* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d7080Object;
class Unknown1413d7080Type;

void FUN_1426ed160(Unknown1413d7080Object* object);
int FUN_1426ed210(Unknown1413d7080Object* object);
void FUN_1426ebfa0(Unknown1413d7080Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d7080Object.
class Unknown1413d7080Ref {
public:
    explicit Unknown1413d7080Ref(Unknown1413d7080Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413d7080Ref()
    {
        Unknown1413d7080Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d7080Object* object;
};

// A form; only its identifier is used here.
class Unknown1413d7080Form
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

// Lookup key: a form identifier and a name.
struct Unknown1413d7080Key
{
    Unknown1413d7080Key(uint32_t formID, const BSFixedString& name) : formID(formID), name(name) {}

    uint32_t formID;
    BSFixedString name;
};

class Unknown145adc8f8;
extern Unknown145adc8f8* DAT_145adc8f8;
bool FUN_1412cb290(Unknown145adc8f8* handler, const Unknown1413d7080Key& key, Unknown1413d7080Ref& ref);

class Unknown1413d7080TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d7080Type* GetType() = 0;
};

extern Unknown1413d7080TypeSource* DAT_14671e578;
Unknown1413d7080Type* FUN_1426ec110(Unknown1413d7080Object* object);
extern const char DAT_142da0860[];
void FUN_141385760(VirtualMachine_1413d7080* vm, const char* text, uint32_t stackID, uint32_t severity);

bool FUN_1413d7080(VirtualMachine_1413d7080* vm, uint32_t stackID, Unknown1413d7080Object* object, Unknown1413d7080Form* form, const BSFixedString& name)
{
    bool result = false;
    Unknown1413d7080Type* expected = DAT_14671e578->GetType();
    if (FUN_1426ec110(object) != expected) {
        if (form) {
            Unknown1413d7080Ref ref(object);
            result = FUN_1412cb290(DAT_145adc8f8, Unknown1413d7080Key(form->formID, name), ref);
        } else {
            FUN_141385760(vm, DAT_142da0860, stackID, 2);
        }
    } else {
        CachedErrorMessageString_1413d7080 message(DAT_142da08a0);
        vm->ReportError(&message, stackID, 2);
    }
    return result;
}
}   // namespace f4m_1413d7080

// @f4 0x1413d7210
namespace f4m_1413d7210 {
// Checks an object's type, then hands it and a second object to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d7210;

void FUN_14270a120(CachedErrorMessageBase_1413d7210* message);
void FUN_14270a140(CachedErrorMessageBase_1413d7210* message);
void FUN_141b41ca0(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> and CachedErrorMessageImpl<char*> vtables)
extern const void* DAT_142d8dce0[];
extern const void* DAT_142d8dfc8[];
extern const char DAT_142da0958[];
extern const char DAT_142da0920[];
extern const char DAT_142da08e0[];

struct CachedErrorMessageBase_1413d7210
{
    CachedErrorMessageBase_1413d7210() { FUN_14270a120(this); }
    ~CachedErrorMessageBase_1413d7210() { FUN_14270a140(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d7210 : CachedErrorMessageBase_1413d7210
{
    CachedErrorMessageString_1413d7210(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        FUN_141b41ca0(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

struct CachedErrorMessageBuffer_1413d7210 : CachedErrorMessageBase_1413d7210
{
    CachedErrorMessageBuffer_1413d7210(char* text)
    {
        vtable = DAT_142d8dfc8;
        message = text;
        FUN_141b41ca0(&cachedText);
    }

    char* message;
    BSFixedString cachedText;
};

class Unknown1413d7210Arg;

class VirtualMachine_1413d7210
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
    virtual void ReportError(CachedErrorMessageBase_1413d7210* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d7210* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d7210Object;
class Unknown1413d7210Type;

void FUN_1426ed160(Unknown1413d7210Object* object);
int FUN_1426ed210(Unknown1413d7210Object* object);
void FUN_1426ebfa0(Unknown1413d7210Object* object);
Unknown1413d7210Type* FUN_1426ec110(Unknown1413d7210Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d7210Object.
class Unknown1413d7210Ref {
public:
    explicit Unknown1413d7210Ref(Unknown1413d7210Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413d7210Ref()
    {
        Unknown1413d7210Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d7210Object* object;
};

class Unknown1413d7210TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d7210Type* GetType() = 0;
};

extern Unknown1413d7210TypeSource* DAT_14671e578;

class Unknown145adccc0;
extern Unknown145adccc0* DAT_145adccc0;
bool FUN_1413131a0(Unknown145adccc0* handler, Unknown1413d7210Ref* ref, Unknown1413d7210Arg* argument);
void FUN_141313320(Unknown145adccc0* handler, Unknown1413d7210Ref* other, Unknown1413d7210Arg* argument, Unknown1413d7210Ref* ref);
void FUN_1426ec040(Unknown1413d7210Object* object, char* buffer, uint32_t size, uint32_t flags);
const char* FUN_141b41fe0(Unknown1413d7210Arg* argument);
void FUN_141394c20(VirtualMachine_1413d7210* vm, const char* text, uint32_t stackID, uint32_t severity);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

void FUN_1413d7210(VirtualMachine_1413d7210* vm, uint32_t stackID, Unknown1413d7210Object* object, Unknown1413d7210Object* other, Unknown1413d7210Arg* argument)
{
    Unknown1413d7210Type* expected = DAT_14671e578->GetType();
    if (FUN_1426ec110(object) != expected) {
        if (other) {
            Unknown1413d7210Ref ref(object);
            if (FUN_1413131a0(DAT_145adccc0, &ref, argument)) {
                Unknown1413d7210Ref otherRef(other);
                FUN_141313320(DAT_145adccc0, &otherRef, argument, &ref);
            } else {
                char name[0x100];
                FUN_1426ec040(ref.object, name, sizeof(name), 0);
                char text[0x400];
                FormatTextBuffer(text, sizeof(text), DAT_142da08e0, name, FUN_141b41fe0(argument));
                CachedErrorMessageBuffer_1413d7210 message(text);
                vm->ReportError(&message, stackID, 2);
            }
        } else {
            FUN_141394c20(vm, DAT_142da0920, stackID, 2);
        }
    } else {
        CachedErrorMessageString_1413d7210 message(DAT_142da0958);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d7210

// @f4 0x1413d74a0
namespace f4m_1413d74a0 {
struct FormObject {
    char pad_00[0x1a];
    uint8_t formType;
};

struct HandlePolicy {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual uint64_t GetHandle(uint32_t type, const FormObject* object);
};

struct HandleSource {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual uint64_t GetCurrentHandle();
};

struct ErrorMessage {
    void* vtable;
    const char* text;
    char name[8];
};

struct VirtualMachine {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void slot_0c();
    virtual void slot_0d();
    virtual void slot_0e();
    virtual void slot_0f();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_1a();
    virtual void slot_1b();
    virtual void slot_1c();
    virtual void slot_1d();
    virtual void slot_1e();
    virtual void slot_1f();
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_2a();
    virtual void slot_2b();
    virtual void slot_2c();
    virtual void slot_2d();
    virtual void slot_2e();
    virtual void slot_2f();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual HandlePolicy* GetHandlePolicy();
    virtual void later_00();
    virtual void later_01();
    virtual void later_02();
    virtual void later_03();
    virtual void later_04();
    virtual void later_05();
    virtual void later_06();
    virtual void later_07();
    virtual void ReportError(ErrorMessage* message, uint32_t stackId, int severity);
};

struct ScriptObject {
    char pad_00[8];
    int refCount;
};

extern HandleSource* DAT_14671e578;
extern void* DAT_1459da228;
extern char DAT_142d8dce0;
extern char DAT_142da0990;
extern int DAT_1438cce00;
extern char DAT_1438cc980;

uint64_t FUN_1426ec110(ScriptObject* object);
bool FUN_14135b850(FormObject* viewer, FormObject* target, VirtualMachine* vm, uint32_t stackId);
void FUN_141330690(void* singleton, ScriptObject** object, uint64_t viewerHandle, uint64_t targetHandle);
void FUN_1426ed160(ScriptObject* object);
int FUN_1426ed210(ScriptObject* object);
void FUN_1426ebfa0(ScriptObject* object);
void FUN_141b0f450(void* manager, void* flags);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_14270a120(ErrorMessage* message);
void FUN_14270a140(ErrorMessage* message);
void FUN_141b41ca0(char* name);
void FUN_141b41e60(char* name);

struct ScriptObjectRef {
    ScriptObject* object;
    explicit ScriptObjectRef(ScriptObject* source) : object(source)
    {
        if (object)
            FUN_1426ed160(object);
    }
    ~ScriptObjectRef()
    {
        ScriptObject* held = object;
        if (held) {
            if (FUN_1426ed210(held) == 0) {
                FUN_1426ebfa0(held);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, held, false);
            }
        }
    }
};

void FUN_1413d74a0(VirtualMachine* vm, uint32_t stackId, ScriptObject* self, FormObject* viewer, FormObject* target)
{
    if (FUN_1426ec110(self) != DAT_14671e578->GetCurrentHandle()) {
        if (FUN_14135b850(viewer, target, vm, stackId)) {
            HandlePolicy* policy = vm->GetHandlePolicy();
            uint64_t viewerHandle = policy->GetHandle(viewer->formType, viewer);
            uint64_t targetHandle = policy->GetHandle(target->formType, target);
            ScriptObjectRef reference(self);
            FUN_141330690(DAT_1459da228, &reference.object, viewerHandle, targetHandle);
        }
    } else {
        ErrorMessage message;
        FUN_14270a120(&message);
        message.vtable = &DAT_142d8dce0;
        message.text = &DAT_142da0990;
        FUN_141b41ca0(message.name);
        vm->ReportError(&message, stackId, 2);
        FUN_141b41e60(message.name);
        FUN_14270a140(&message);
    }
}
}   // namespace f4m_1413d74a0

// @f4 0x1413d7640
namespace f4m_1413d7640 {
struct FormObject {
    char pad_00[0x1a];
    uint8_t formType;
};

struct HandlePolicy {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual uint64_t GetHandle(uint32_t type, const FormObject* object);
};

struct HandleSource {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual uint64_t GetCurrentHandle();
};

struct ErrorMessage {
    void* vtable;
    const char* text;
    char name[8];
};

struct VirtualMachine {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void slot_0c();
    virtual void slot_0d();
    virtual void slot_0e();
    virtual void slot_0f();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_1a();
    virtual void slot_1b();
    virtual void slot_1c();
    virtual void slot_1d();
    virtual void slot_1e();
    virtual void slot_1f();
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_2a();
    virtual void slot_2b();
    virtual void slot_2c();
    virtual void slot_2d();
    virtual void slot_2e();
    virtual void slot_2f();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual HandlePolicy* GetHandlePolicy();
    virtual void later_00();
    virtual void later_01();
    virtual void later_02();
    virtual void later_03();
    virtual void later_04();
    virtual void later_05();
    virtual void later_06();
    virtual void later_07();
    virtual void ReportError(ErrorMessage* message, uint32_t stackId, int severity);
};

struct ScriptObject {
    char pad_00[8];
    int refCount;
};

extern HandleSource* DAT_14671e578;
extern void* DAT_1459da228;
extern char DAT_142d8dce0;
extern char DAT_142da0990;
extern int DAT_1438cce00;
extern char DAT_1438cc980;

uint64_t FUN_1426ec110(ScriptObject* object);
bool FUN_14135b850(FormObject* viewer, FormObject* target, VirtualMachine* vm, uint32_t stackId);
void FUN_141330750(void* singleton, ScriptObject** object, uint64_t viewerHandle, uint64_t targetHandle);
void FUN_1426ed160(ScriptObject* object);
int FUN_1426ed210(ScriptObject* object);
void FUN_1426ebfa0(ScriptObject* object);
void FUN_141b0f450(void* manager, void* flags);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_14270a120(ErrorMessage* message);
void FUN_14270a140(ErrorMessage* message);
void FUN_141b41ca0(char* name);
void FUN_141b41e60(char* name);

struct ScriptObjectRef {
    ScriptObject* object;
    explicit ScriptObjectRef(ScriptObject* source) : object(source)
    {
        if (object)
            FUN_1426ed160(object);
    }
    ~ScriptObjectRef()
    {
        ScriptObject* held = object;
        if (held) {
            if (FUN_1426ed210(held) == 0) {
                FUN_1426ebfa0(held);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, held, false);
            }
        }
    }
};

void FUN_1413d7640(VirtualMachine* vm, uint32_t stackId, ScriptObject* self, FormObject* viewer, FormObject* target)
{
    if (FUN_1426ec110(self) != DAT_14671e578->GetCurrentHandle()) {
        if (FUN_14135b850(viewer, target, vm, stackId)) {
            HandlePolicy* policy = vm->GetHandlePolicy();
            uint64_t viewerHandle = policy->GetHandle(viewer->formType, viewer);
            uint64_t targetHandle = policy->GetHandle(target->formType, target);
            ScriptObjectRef reference(self);
            FUN_141330750(DAT_1459da228, &reference.object, viewerHandle, targetHandle);
        }
    } else {
        ErrorMessage message;
        FUN_14270a120(&message);
        message.vtable = &DAT_142d8dce0;
        message.text = &DAT_142da0990;
        FUN_141b41ca0(message.name);
        vm->ReportError(&message, stackId, 2);
        FUN_141b41e60(message.name);
        FUN_14270a140(&message);
    }
}
}   // namespace f4m_1413d7640

// @f4 0x1413d77e0
namespace f4m_1413d77e0 {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d77e0;

void FUN_14270a120(CachedErrorMessageBase_1413d77e0* message);
void FUN_14270a140(CachedErrorMessageBase_1413d77e0* message);
void FUN_141b41ca0(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];

struct CachedErrorMessageBase_1413d77e0
{
    CachedErrorMessageBase_1413d77e0() { FUN_14270a120(this); }
    ~CachedErrorMessageBase_1413d77e0() { FUN_14270a140(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d77e0 : CachedErrorMessageBase_1413d77e0
{
    CachedErrorMessageString_1413d77e0(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        FUN_141b41ca0(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

// A form; only its type code is used here.
class Unknown1413d77e0Form
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

class Unknown1413d77e0Handle;
class Unknown1413d77e0Param;

class Unknown1413d77e0TypeTable
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual Unknown1413d77e0Handle* GetHandle(uint32_t formType, const Unknown1413d77e0Form* form) = 0;
};

class VirtualMachine_1413d77e0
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
    virtual Unknown1413d77e0TypeTable* GetTypeTable() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d77e0* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d77e0* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d77e0Object;
class Unknown1413d77e0Type;

void FUN_1426ed160(Unknown1413d77e0Object* object);
int FUN_1426ed210(Unknown1413d77e0Object* object);
void FUN_1426ebfa0(Unknown1413d77e0Object* object);
Unknown1413d77e0Type* FUN_1426ec110(Unknown1413d77e0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d77e0Object.
class Unknown1413d77e0Ref {
public:
    explicit Unknown1413d77e0Ref(Unknown1413d77e0Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413d77e0Ref()
    {
        Unknown1413d77e0Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d77e0Object* object;
};

class Unknown1413d77e0TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d77e0Type* GetType() = 0;
};

extern Unknown1413d77e0TypeSource* DAT_14671e578;

extern const char DAT_142da0990[];
extern const char DAT_142da09c8[];
extern const char DAT_142da0a00[];

class Unknown1459da228;
extern Unknown1459da228* DAT_1459da228;
void FUN_141330810(Unknown1459da228* handler, Unknown1413d77e0Ref* ref, Unknown1413d77e0Handle* first, Unknown1413d77e0Param* firstParam, Unknown1413d77e0Handle* second, Unknown1413d77e0Param* secondParam);
void FUN_1413ddff0(VirtualMachine_1413d77e0* vm, const char* text, uint32_t stackID, uint32_t severity);

void FUN_1413d77e0(VirtualMachine_1413d77e0* vm, uint32_t stackID, Unknown1413d77e0Object* object, Unknown1413d77e0Form* first, Unknown1413d77e0Form* second, Unknown1413d77e0Param* firstParam, Unknown1413d77e0Param* secondParam)
{
    Unknown1413d77e0Type* expected = DAT_14671e578->GetType();
    if (FUN_1426ec110(object) != expected) {
        if (first) {
            if (second) {
                Unknown1413d77e0TypeTable* table = vm->GetTypeTable();
                Unknown1413d77e0Handle* firstHandle = table->GetHandle(first->formType, first);
                Unknown1413d77e0Handle* secondHandle = table->GetHandle(second->formType, second);
                Unknown1413d77e0Ref ref(object);
                FUN_141330810(DAT_1459da228, &ref, firstHandle, firstParam, secondHandle, secondParam);
            } else {
                FUN_1413ddff0(vm, DAT_142da09c8, stackID, 2);
            }
        } else {
            FUN_1413ddff0(vm, DAT_142da0a00, stackID, 2);
        }
    } else {
        CachedErrorMessageString_1413d77e0 message(DAT_142da0990);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d77e0

// @f4 0x1413d79c0
namespace f4m_1413d79c0 {
// Checks an object's type and hands it, with two forms, to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d79c0;

void FUN_14270a120(CachedErrorMessageBase_1413d79c0* message);
void FUN_14270a140(CachedErrorMessageBase_1413d79c0* message);
void FUN_141b41ca0(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da0990[];

struct CachedErrorMessageBase_1413d79c0
{
    CachedErrorMessageBase_1413d79c0() { FUN_14270a120(this); }
    ~CachedErrorMessageBase_1413d79c0() { FUN_14270a140(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d79c0 : CachedErrorMessageBase_1413d79c0
{
    CachedErrorMessageString_1413d79c0(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        FUN_141b41ca0(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class Unknown1413d79c0Info;
class Unknown1413d79c0Extra;

// A game form; only the type byte is used here.
struct Unknown1413d79c0Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

class Unknown1413d79c0Registry
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual Unknown1413d79c0Info* GetInfo(uint32_t formType, Unknown1413d79c0Form* form) = 0;
};

class VirtualMachine_1413d79c0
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
    virtual Unknown1413d79c0Registry* GetObjectRegistry() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d79c0* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d79c0* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d79c0Object;
class Unknown1413d79c0Type;

void FUN_1426ed160(Unknown1413d79c0Object* object);
int FUN_1426ed210(Unknown1413d79c0Object* object);
void FUN_1426ebfa0(Unknown1413d79c0Object* object);
Unknown1413d79c0Type* FUN_1426ec110(Unknown1413d79c0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d79c0Object.
class Unknown1413d79c0Ref {
public:
    explicit Unknown1413d79c0Ref(Unknown1413d79c0Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413d79c0Ref()
    {
        Unknown1413d79c0Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d79c0Object* object;
};

class Unknown1413d79c0TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d79c0Type* GetType() = 0;
};

extern Unknown1413d79c0TypeSource* DAT_14671e578;

class Unknown1413d79c0Handler;
extern Unknown1413d79c0Handler* DAT_1459da228;
extern const char DAT_142da0a38[];
extern const char DAT_142da0a70[];
void FUN_1413ddff0(VirtualMachine_1413d79c0* vm, const char* text, uint32_t stackID, uint32_t severity);
void FUN_1413308f0(Unknown1413d79c0Handler* handler, Unknown1413d79c0Ref* ref, Unknown1413d79c0Info* first, Unknown1413d79c0Extra* firstExtra, Unknown1413d79c0Info* second, Unknown1413d79c0Extra* secondExtra);

void FUN_1413d79c0(VirtualMachine_1413d79c0* vm, uint32_t stackID, Unknown1413d79c0Object* object, Unknown1413d79c0Form* first, Unknown1413d79c0Form* second, Unknown1413d79c0Extra* firstExtra, Unknown1413d79c0Extra* secondExtra)
{
    Unknown1413d79c0Type* expected = DAT_14671e578->GetType();
    if (FUN_1426ec110(object) != expected) {
        if (first) {
            if (second) {
                Unknown1413d79c0Registry* registry = vm->GetObjectRegistry();
                Unknown1413d79c0Info* firstInfo = registry->GetInfo(first->formType, first);
                Unknown1413d79c0Info* secondInfo = registry->GetInfo(second->formType, second);
                Unknown1413d79c0Ref ref(object);
                FUN_1413308f0(DAT_1459da228, &ref, firstInfo, firstExtra, secondInfo, secondExtra);
            } else {
                FUN_1413ddff0(vm, DAT_142da0a38, stackID, 2);
            }
        } else {
            FUN_1413ddff0(vm, DAT_142da0a70, stackID, 2);
        }
    } else {
        CachedErrorMessageString_1413d79c0 message(DAT_142da0990);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d79c0

// @f4 0x1413d7ba0
namespace f4m_1413d7ba0 {
// Checks two objects and a distance, then hands them to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d7ba0;

void FUN_14270a120(CachedErrorMessageBase_1413d7ba0* message);
void FUN_14270a140(CachedErrorMessageBase_1413d7ba0* message);
void FUN_141b41ca0(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da0b28[];

struct CachedErrorMessageBase_1413d7ba0
{
    CachedErrorMessageBase_1413d7ba0() { FUN_14270a120(this); }
    ~CachedErrorMessageBase_1413d7ba0() { FUN_14270a140(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d7ba0 : CachedErrorMessageBase_1413d7ba0
{
    CachedErrorMessageString_1413d7ba0(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        FUN_141b41ca0(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class Unknown1413d7ba0TypeSource;

class VirtualMachine_1413d7ba0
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
    virtual Unknown1413d7ba0TypeSource* Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d7ba0* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d7ba0* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d7ba0Object;
class Unknown1413d7ba0Type;

void FUN_1426ed160(Unknown1413d7ba0Object* object);
int FUN_1426ed210(Unknown1413d7ba0Object* object);
void FUN_1426ebfa0(Unknown1413d7ba0Object* object);
Unknown1413d7ba0Type* FUN_1426ec110(Unknown1413d7ba0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d7ba0Object.
class Unknown1413d7ba0Ref {
public:
    explicit Unknown1413d7ba0Ref(Unknown1413d7ba0Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413d7ba0Ref()
    {
        Unknown1413d7ba0Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d7ba0Object* object;
};

class Unknown1413d7ba0TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d7ba0Type* GetType() = 0;
};

extern Unknown1413d7ba0TypeSource* DAT_14671e578;

class Unknown1459da220;
extern Unknown1459da220* DAT_1459da220;
extern const char DAT_142da0ab0[];
bool FUN_14147acf0(Unknown1459da220* handler, Unknown1413d7ba0Type* type);
void FUN_14147a9f0(Unknown1459da220* handler, Unknown1413d7ba0Ref* ref, Unknown1413d7ba0Type* first, Unknown1413d7ba0Type* second, float distance);
void FUN_1413593e0(Unknown1413d7ba0Type* type, const char* text, VirtualMachine_1413d7ba0* vm, uint32_t stackID, uint32_t severity);
void FUN_1413c73a0(VirtualMachine_1413d7ba0* vm, const char* text, uint32_t stackID, uint32_t severity);

void FUN_1413d7ba0(VirtualMachine_1413d7ba0* vm, uint32_t stackID, Unknown1413d7ba0Object* object, Unknown1413d7ba0Object* first, Unknown1413d7ba0Object* second, float distance)
{
    Unknown1413d7ba0Type* expected = DAT_14671e578->GetType();
    if (FUN_1426ec110(object) != expected) {
        Unknown1413d7ba0Type* fallback = vm->Unk33()->GetType();
        Unknown1413d7ba0Type* firstType = first ? FUN_1426ec110(first) : fallback;
        Unknown1413d7ba0Type* secondType = second ? FUN_1426ec110(second) : fallback;
        Unknown1459da220* handler = DAT_1459da220;
        if (FUN_14147acf0(handler, firstType)) {
            if (FUN_14147acf0(handler, secondType)) {
                if (distance >= 0.0f) {
                    Unknown1413d7ba0Ref ref(object);
                    FUN_14147a9f0(DAT_1459da220, &ref, firstType, secondType, distance);
                } else {
                    FUN_1413c73a0(vm, DAT_142da0ab0, stackID, 2);
                }
            } else {
                FUN_1413593e0(secondType, "is not a valid object to check distance with", vm, stackID, 2);
            }
        } else {
            FUN_1413593e0(firstType, "is not a valid object to check distance with", vm, stackID, 2);
        }
    } else {
        CachedErrorMessageString_1413d7ba0 message(DAT_142da0b28);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d7ba0

// @f4 0x1413d7dd0
namespace f4m_1413d7dd0 {
// Checks two objects against a global handler and passes them with a distance, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d7dd0;

void FUN_14270a120(CachedErrorMessageBase_1413d7dd0* message);
void FUN_14270a140(CachedErrorMessageBase_1413d7dd0* message);
void FUN_141b41ca0(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da08a0[];
extern const char DAT_142da0b70[];

struct CachedErrorMessageBase_1413d7dd0
{
    CachedErrorMessageBase_1413d7dd0() { FUN_14270a120(this); }
    ~CachedErrorMessageBase_1413d7dd0() { FUN_14270a140(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d7dd0 : CachedErrorMessageBase_1413d7dd0
{
    CachedErrorMessageString_1413d7dd0(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        FUN_141b41ca0(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};


class Unknown1413d7dd0TypeSource;
class VirtualMachine_1413d7dd0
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
    virtual Unknown1413d7dd0TypeSource* Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d7dd0* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d7dd0* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d7dd0Object;
class Unknown1413d7dd0Type;

void FUN_1426ed160(Unknown1413d7dd0Object* object);
int FUN_1426ed210(Unknown1413d7dd0Object* object);
void FUN_1426ebfa0(Unknown1413d7dd0Object* object);
Unknown1413d7dd0Type* FUN_1426ec110(Unknown1413d7dd0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d7dd0Object.
class Unknown1413d7dd0Ref {
public:
    explicit Unknown1413d7dd0Ref(Unknown1413d7dd0Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413d7dd0Ref()
    {
        Unknown1413d7dd0Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d7dd0Object* object;
};

class Unknown1413d7dd0TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d7dd0Type* GetType() = 0;
};

extern Unknown1413d7dd0TypeSource* DAT_14671e578;


class Unknown1459da220;
extern Unknown1459da220* DAT_1459da220;
bool FUN_14147acf0(Unknown1459da220* handler, Unknown1413d7dd0Type* type);
void FUN_14147aac0(Unknown1459da220* handler, Unknown1413d7dd0Ref* ref, Unknown1413d7dd0Type* first, Unknown1413d7dd0Type* second, float distance);
void FUN_1413593e0(Unknown1413d7dd0Type* type, const char* text, VirtualMachine_1413d7dd0* vm, uint32_t stackID, uint32_t severity);
void FUN_1413de3e0(VirtualMachine_1413d7dd0* vm, const char* text, uint32_t stackID, uint32_t severity);

void FUN_1413d7dd0(VirtualMachine_1413d7dd0* vm, uint32_t stackID, Unknown1413d7dd0Object* object, Unknown1413d7dd0Object* firstObject, Unknown1413d7dd0Object* secondObject, float distance)
{
    Unknown1413d7dd0Type* expected = DAT_14671e578->GetType();
    if (FUN_1426ec110(object) != expected) {
        Unknown1413d7dd0Type* fallback = vm->Unk33()->GetType();
        Unknown1413d7dd0Type* first = firstObject ? FUN_1426ec110(firstObject) : fallback;
        Unknown1413d7dd0Type* second = secondObject ? FUN_1426ec110(secondObject) : fallback;
        Unknown1459da220* handler = DAT_1459da220;
        if (FUN_14147acf0(handler, first)) {
            if (FUN_14147acf0(handler, second)) {
                if (distance >= 0.0f) {
                    Unknown1413d7dd0Ref ref(object);
                    FUN_14147aac0(DAT_1459da220, &ref, first, second, distance);
                } else {
                    FUN_1413de3e0(vm, DAT_142da0b70, stackID, 2);
                }
            } else {
                FUN_1413593e0(second, "is not a valid object to check distance with", vm, stackID, 2);
            }
        } else {
            FUN_1413593e0(first, "is not a valid object to check distance with", vm, stackID, 2);
        }
    } else {
        CachedErrorMessageString_1413d7dd0 message(DAT_142da08a0);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d7dd0
