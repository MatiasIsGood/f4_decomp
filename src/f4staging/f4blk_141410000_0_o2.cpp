// src/f4staging/f4blk_141410000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1414104e0
namespace f4m_1414104e0 {
struct Localm38;

struct Localm38
{
	char pad00[0x30];
};

extern unsigned __int64 DAT_145aa4388;
extern char DAT_142da9750[];
unsigned char FUN_1401f2ce0(unsigned __int64);
unsigned char FUN_1401ef270();
void FUN_1401f8830(void*, unsigned __int64);
void FUN_1401ef1d0(void*, unsigned __int64);
void FUN_141359110(unsigned __int64, void*, unsigned __int64, unsigned int, unsigned int);

void FUN_1414104e0(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3)
{
	Localm38 kLocalm38;
	unsigned char r0 = FUN_1401f2ce0(auiArg2);
	if ((unsigned char)r0)
	{
	unsigned char r1 = FUN_1401ef270();
	if ((unsigned char)((unsigned char)auiArg3) != (unsigned char)r1)
	{
	FUN_1401f8830(&kLocalm38, DAT_145aa4388);
	FUN_1401ef1d0(&kLocalm38, auiArg2);
	}
	}
	else
	{
	FUN_141359110(auiArg2, DAT_142da9750, auiArg0, (unsigned int)auiArg1, 1);
	}
}
}   // namespace f4m_1414104e0

// @f4 0x1414106f0
namespace f4m_1414106f0 {
// src: PC_PDB_2019 0x1414106f0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142da97c0[];
extern uint8_t DAT_142da9800[];
extern uint8_t DAT_142da9848[];
extern uint8_t DAT_142da9878[];
bool FUN_1401f2ce0(uint8_t*);
uint8_t* FUN_1401f5be0(uint32_t);
void FUN_1401f6720(uint8_t*, uint8_t*, uint32_t);
void FUN_141359110(uint8_t*, uint8_t*, uint8_t*, uint32_t, int32_t);

void FUN_1414106f0(uint64_t a0, uint32_t a1, uint64_t a2, uint64_t a3, uint32_t a4)
{
    uint64_t v0;
    uint64_t v1;
    bool r0;
    uint32_t t1;
    uint8_t* r2;
    r0 = FUN_1401f2ce0((uint8_t*)a2);
    if (((uint8_t)r0 != (uint8_t)0x0)) {
        if ((a3 != (uint64_t)0)) {
            if ((a4 > 0)) {
                t1 = *(uint32_t*)((uint8_t*)(uint8_t*)a3 + 0x14);
                r2 = FUN_1401f5be0(t1);
                if (((uint64_t)r2 == (uint64_t)0)) {
                    FUN_141359110((uint8_t*)a2, DAT_142da97c0, (uint8_t*)a0, a1, 1);
                } else {
                    FUN_1401f6720((uint8_t*)a2, (uint8_t*)a3, a4);
                }
            } else {
                FUN_141359110((uint8_t*)a2, DAT_142da9800, (uint8_t*)a0, a1, 1);
            }
            v0 = a3;
        } else {
            FUN_141359110((uint8_t*)a2, DAT_142da9848, (uint8_t*)a0, a1, 1);
            v0 = (uint64_t)0;
        }
        v1 = v0;
    } else {
        FUN_141359110((uint8_t*)a2, DAT_142da9878, (uint8_t*)a0, a1, 1);
        v1 = a3;
    }
}
}   // namespace f4m_1414106f0

// @f4 0x141410a30
namespace f4m_141410a30 {
struct BSFixedString;
struct AnimEvent;
struct AnimCallbackMgr;
struct IVirtualMachine;
struct TESForm;
struct TypeInfo;
struct Variable;

extern AnimCallbackMgr* DAT_145adc8f8;

BSFixedString* FUN_141b41d70(BSFixedString* self, const BSFixedString& other) throw();
void FUN_141b41e60(BSFixedString* self) throw();
bool FUN_1412caf30(AnimCallbackMgr* __restrict mgr, const AnimEvent& ev, IVirtualMachine* vm, uint32_t stackID) throw();
void FUN_141359110(const TESForm* form, const char* msg, IVirtualMachine* vm, uint32_t stackID, int32_t severity) throw();
uint32_t FUN_1404de1a0(const TypeInfo* self) throw();
void FUN_1426f0960(Variable* self) throw();

struct BSFixedString {
    const char* data;

    BSFixedString(const BSFixedString& other) throw() {
        FUN_141b41d70(this, other);
    }
    ~BSFixedString() throw() {
        FUN_141b41e60(this);
    }
};

struct AnimEvent {
    uint32_t formID;
    BSFixedString eventName;

    AnimEvent(uint32_t id, const BSFixedString& name) throw()
        : formID(id), eventName(name) {}
};

struct TypeInfo {
    union {
        uint64_t raw;
        uint32_t rawType;
    };

    TypeInfo(uint32_t t) throw() {
        raw = 0;
        rawType = t;
    }

    uint32_t GetRawType() const throw() {
        return FUN_1404de1a0(this);
    }
};

struct Variable {
    TypeInfo type;
    uint64_t value;

    Variable(TypeInfo t) throw()
        : type(t), value(0) {}

    void SetBool(bool b) throw() {
        if (type.GetRawType() == 5) {
            value = b ? 1 : 0;
        }
    }

    void Cleanup() throw() {
        FUN_1426f0960(this);
    }
};

struct TESForm {
    void** vtable;
    uint8_t pad8[0xc];
    uint32_t formID;

    void* Get3D() const {
        typedef void* (*Fn)(const TESForm*);
        return ((Fn)vtable[0x460 / 8])(this);
    }
};

struct IVirtualMachine {
    void** vtable;

    void ReturnFromLatent(uint32_t stackID, const Variable& val) {
        typedef void (*Fn)(IVirtualMachine*, uint32_t, const Variable&);
        ((Fn)vtable[0x188 / 8])(this, stackID, val);
    }
};

bool FUN_141410a30(IVirtualMachine* vm, uint32_t stackID, TESForm* obj, const BSFixedString& eventName) {
    bool added = FUN_1412caf30(DAT_145adc8f8, AnimEvent(obj->formID, eventName), vm, stackID);
    if (!added) {
        if (!(!obj->Get3D())) {
            FUN_141359110(obj, "failed to register for animation callbacks. Returning immediately.", vm, stackID, 1);
        } else {
            FUN_141359110(obj, "currently does not have 3d and cannot register for animation callbacks. Returning immediately.", vm, stackID, 1);
        }

        Variable result(TypeInfo(5));
        result.SetBool(true);
        vm->ReturnFromLatent(stackID, result);
        result.Cleanup();
    }
    return true;
}
}   // namespace f4m_141410a30

// @f4 0x141410b40
namespace f4m_141410b40 {
struct Variable;

union TypeInfo_141410b40
{
    uint64_t all; 
    struct RawType_141410b40
    {
        uint32_t rawType; 
        uint32_t unk04;   
    } fields;
};

struct Variable_141410b40
{
    TypeInfo_141410b40 type; 
    uint64_t value;          
};

struct Functor_141410b40
{
    virtual void unk00(uint32_t flags);

    long refCount; 
};

struct SmartRef_141410b40
{
    Functor_141410b40* object; 
};

struct Form_141410b40;

struct FormHandle_141410b40
{
    Form_141410b40* form; 
    uintptr_t unk08;      
};

struct Form_141410b40
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void* unk460();

    uint64_t unk08Slot;  
    uint32_t flags;      
    uint8_t unk14[0xA4]; 
    void* cell;          
};

struct ScriptObject_141410b40
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188(int value, Variable_141410b40* variable);
};

extern void* DAT_145aa4288;
extern void* DAT_1458d3308;

void* FUN_1400030d0(size_t size);
bool FUN_1400f73a0(void* tes, void* cell, bool flag);
Functor_141410b40* FUN_14142b490(void* memory, Form_141410b40* form, ScriptObject_141410b40* script, int value);
uint32_t FUN_1404de1a0(const TypeInfo_141410b40* info);
bool FUN_141373170(void* gameVM, const SmartRef_141410b40& ref);
void FUN_1426f0960(Variable*);

bool FUN_141410b40(ScriptObject_141410b40* script, int value, FormHandle_141410b40* handle)
{
    bool isOther = false;
    SmartRef_141410b40 ref;
    TypeInfo_141410b40 info;
    Variable_141410b40 var;
    void* memory;
    Functor_141410b40* functor;
    bool result;
    Functor_141410b40* held;
    bool failed;
    uint8_t bit;

    if (handle->unk08 != 0ull)
        goto assignment_141410b40;

    Form_141410b40* form = handle->form;
    if (form == 0)
        goto assignment_141410b40;

    if (form->unk460() == 0)
    {
        bit = (uint8_t)(form->flags >> 0xB);
        if ((bit & 1) != 0)
            goto assignment_141410b40;

        if (!FUN_1400f73a0(DAT_145aa4288, form->cell, false))
            goto assignment_141410b40;

        memory = FUN_1400030d0(0ull + 0x28);
        functor = memory ? FUN_14142b490(memory, form, script, value) : 0;

        ref.object = functor;
        if (ref.object)
            _InterlockedIncrement(&ref.object->refCount);

        result = FUN_141373170(DAT_1458d3308, ref);
        held = ref.object;
        failed = !result;

        if (held && _InterlockedDecrement(&held->refCount) == 0)
            held->unk00(1);

        if (failed != 0)
            goto assignment_141410b40;
        goto epilogue_141410b40;
    }
    else
    {
        isOther = true;
    }

assignment_141410b40:
    info.all = 0ull;
    info.fields.rawType = 5;

    (&var.value)[0] = 0ull;
    (&var.type)[0] = info;

    if (FUN_1404de1a0(&var.type) == 5)
        (&var.value)[0] = isOther ? 1 : 0ull;

    script->unk188(value, &var);
    FUN_1426f0960((Variable*)&var);

epilogue_141410b40:
    return true;
}
}   // namespace f4m_141410b40

// @f4 0x141410e20
namespace f4m_141410e20 {
// src: STRING "ObjectReference" (the script object type name it passes); reasoned name. It forwards the type id 0x40 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_141410e20(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x40, "ObjectReference");
}
}   // namespace f4m_141410e20
