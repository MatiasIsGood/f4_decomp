// src/f4staging/f4blk_1403f0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "TESForm.h"

// @f4 0x1403f4050
namespace f4m_1403f4050 {
// src: slot order of the TESForm vtable (IsBoundObject, IsObject, IsMagicItem, IsWater, IsReference x2);
// only the slots this file needs are named, the earlier ones keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual bool IsBoundObject() const;  // 46
    virtual bool IsObject() const;       // 47
    virtual bool IsMagicItem() const;    // 48
    virtual bool IsWater() const;        // 49
};

class TESObjectREFR
{
public:
    bool IsWater() const;

    char m_pad[0xe0];
    TESBoundObject* objectReference;  // E0 (data.objectReference)
};

// src: TESForm vtable slot order; TESObjectACTI's override tests its water type.
// A reference counts as water when its base object does.
bool TESObjectREFR::IsWater() const
{
    if (objectReference)
        return objectReference->IsWater();
    return false;
}
}   // namespace f4m_1403f4050

// @f4 0x1403f4070
namespace f4m_1403f4070 {
struct TargetStruct
{
    uint8_t unk00[0xe0];
    void* target;
};

struct SubTargetStruct
{
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

extern "C" bool FUN_1403f4070(TargetStruct* self)
{
    SubTargetStruct* target = (SubTargetStruct*)self->target;
    if (target != nullptr)
    {
        if (target->unk1a == 0x35)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_1403f4070

// @f4 0x1403f4090
namespace f4m_1403f4090 {
typedef uint64_t (*MemberCallback1403f4090_c)();
class DispatchInterface1403f4090_39 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_1403f4090(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult121 = (*reinterpret_cast<const MemberCallback1403f4090_c*>(value61 + 0x188))();
    if (!(static_cast<uint8_t>(callResult121) != 0)) {
        const uint64_t value221 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
        if (!(value221 == 0)) {
            const uint8_t value341 = *reinterpret_cast<const uint8_t*>(value221 + 0x1a);
            if (!(((static_cast<uint32_t>(value341) + 0xffffffdcu) & 0xfffffffdu) != 0)) {
                const uint64_t value491 = *reinterpret_cast<const uint64_t*>(value221);
                return reinterpret_cast<DispatchInterface1403f4090_39*>(value221)->Invoke((static_cast<uint32_t>(value341) + 0xffffffdcu));
            } else {
                return callResult121;
            }
        } else {
            return callResult121;
        }
    } else {
        return callResult121;
    }
}
}   // namespace f4m_1403f4090

// @f4 0x1403f40e0
namespace f4m_1403f40e0 {
class Object;
struct Type1_e0;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual unsigned char V49();
	char pad08[0xd8];
	Type1_e0* pe0;
};

struct Type1_e0
{
	char pad00[0x140];
	unsigned short u140;
};



unsigned char FUN_1403f40e0(Object* apThis)
{
	unsigned char r0 = apThis->V49();
	if ((unsigned char)r0)
	{
	return (unsigned char)((apThis->pe0->u140 >> 2) & 1);
	}
	return 0;
}
}   // namespace f4m_1403f40e0

// @f4 0x1403f4120
namespace f4m_1403f4120 {
class Object;
struct Type1_e0;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual unsigned char V49();
	char pad08[0xd8];
	Type1_e0* pe0;
};

struct Type1_e0
{
	char pad00[0x140];
	unsigned short u140;
};



unsigned char FUN_1403f4120(Object* apThis)
{
	unsigned char r0 = apThis->V49();
	if ((unsigned char)r0)
	{
	return (unsigned char)((apThis->pe0->u140 >> 3) & 1);
	}
	return 0;
}
}   // namespace f4m_1403f4120

// @f4 0x1403f4160
namespace f4m_1403f4160 {
class TESForm
{
public:
	uint8_t unk00[0x1A];
	uint8_t formType;  // 1A
};

class BGSTextureSet : public TESForm
{
};

class BGSProjectile : public TESForm
{
public:
	uint8_t unk1B[0x130 - 0x1B];
	void* decalData;  // 130
};

template <class T, uint8_t TYPE>
inline const T* FormCast(const TESForm* a_form)
{
	return (a_form && a_form->formType == TYPE) ? static_cast<const T*>(a_form) : 0;
}

class TESObjectREFR
{
public:
	bool IsDecalRef() const;

	uint8_t unk00[0xE0];
	TESForm* baseObject;  // E0
};

// src: PC_PDB_2019 0x1403f4160
bool TESObjectREFR::IsDecalRef() const
{
	const void* decal = FormCast<BGSTextureSet, 9>(baseObject);
	if (!decal) {
		const BGSProjectile* projectile = FormCast<BGSProjectile, 0x33>(baseObject);
		decal = projectile ? projectile->decalData : 0;
	}
	return decal != 0;
}
}   // namespace f4m_1403f4160

// @f4 0x1403f41a0
namespace f4m_1403f41a0 {
struct Target
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
    uint8_t unknown01b[0x115];
    void* unknown130;
};

struct Object
{
    uint8_t unknown000[0xe0];
    Target* unknown0e0;
};

void* FUN_1403f41a0(Object* object)
{
    if (object->unknown0e0 != NULL && object->unknown0e0->unknown01a == 9)
        return object->unknown0e0;
    if (object->unknown0e0 != NULL && object->unknown0e0->unknown01a == 0x33)
        return object->unknown0e0->unknown130;
    return NULL;
}
}   // namespace f4m_1403f41a0

// @f4 0x1403f41d0
namespace f4m_1403f41d0 {
extern "C" void FUN_140183860(void* self);
extern "C" void FUN_14008d460(void* self, int value);
extern "C" void FUN_1403f4250(void* self);

struct Cls_1403f41d0 {
    void** vtable;
    uint8_t unk08[0xf8];
    void* ptr100;
};

extern "C" void FUN_1403f41d0(Cls_1403f41d0* self)
{
    void* result = reinterpret_cast<void*(*)(Cls_1403f41d0*)>(self->vtable[0x618 / 8])(self);
    if (result != nullptr) {
        FUN_140183860(result);
        FUN_14008d460(self->ptr100, 0);
    }
    FUN_1403f4250(self);
}
}   // namespace f4m_1403f41d0

// @f4 0x1403f4210
namespace f4m_1403f4210 {
extern "C" void FUN_140183860(void* self);
extern "C" void FUN_14008d460(void* self, uint32_t value);

struct Vtbl_1403f4210 {
    uint8_t unk00[0x618];
    void* (__fastcall* fn618)(void* self);
};

struct Cls_1403f4210 {
    Vtbl_1403f4210* vtable;
    uint8_t unk08[0xF8];
    void* unk100;
};

extern "C" void FUN_1403f4210(Cls_1403f4210* self)
{
    void* result = self->vtable->fn618(self);
    if (result != nullptr) {
        FUN_140183860(result);
        FUN_14008d460(self->unk100, 0);
    }
}
}   // namespace f4m_1403f4210

// @f4 0x1403f4a10
namespace f4m_1403f4a10 {
class Target_1403f4a10
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual bool Check();
};

class Ref_1403f4a10
{
public:
    bool FUN_1403f4a10();

    char pad[0x10];
    uint32_t flags;             // 0x10
    char pad14[0xe0 - 0x14];
    Target_1403f4a10* target;   // 0xe0
};

bool Ref_1403f4a10::FUN_1403f4a10()
{
    if ((uint8_t)(~(flags >> 9) & 1)) {
        if (target->Check())
            return true;
    }
    return false;
}
}   // namespace f4m_1403f4a10

// @f4 0x1403f4a50
namespace f4m_1403f4a50 {
// Shows or hides the reference on the local map, through TESForm's version, for activators, statics, static
// collections and trees only.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 TESForms.h (ENUM_FORM_ID values)
enum ENUM_FORM_ID
{
    kACTI = 0x1B,
    kSTAT = 0x24,
    kSCOL = 0x25,
    kTREE = 0x28
};

// src: RTTI (TESForm), members after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(formType); }   // src: CommonLibF4 TESForms.h
    void FUN_140153c10(bool value);   // TESForm::SetOnLocalMap (src: CommonLibF4 TESForms.h, TESForm slot 26)

    void* sourceFiles;          // 08 (TESFileContainer)
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1A (ENUM_FORM_ID)
};

class TESBoundObject : public TESForm
{
};

// src: RTTI (TESObjectREFR; TESForm first), objectReference after CommonLibF4 TESObjectREFRs.h (OBJ_REFR at +C0)
class TESObjectREFR : public TESForm
{
public:
    void SetOnLocalMap(bool value);   // src: CommonLibF4 TESForms.h (TESForm slot 26; vtable from the f4decomp symbol map)

    unsigned char unknown020[0xC0];
    TESBoundObject* objectReference;   // 0E0
};

void TESObjectREFR::SetOnLocalMap(bool value)
{
    switch (objectReference->GetFormType())
    {
    case kACTI:
    case kSTAT:
    case kSCOL:
    case kTREE:
        FUN_140153c10(value);
        break;
    }
}
}   // namespace f4m_1403f4a50

// @f4 0x1403f4a80
namespace f4m_1403f4a80 {
// Stand-in for the object this->info points at; only the byte at +0x1A is read.
// src: reasoned (staging file, no RTTI available)
struct SlotInfo {
    uint8_t  unknown_00[0x1A];
    uint8_t  kind;   // +0x1A, compared against 0x20
};

// Stand-in owner of FUN_1403f4a80.  src: reasoned (staging file, no RTTI available)
class ContainedThing {
public:
    uint8_t   unknown_00[0x10];
    uint32_t  stateFlags10;      // +0x10, bit 0x100 tested
    uint8_t   unknown_14[0xCC];
    SlotInfo* info;              // +0xE0

    bool FUN_1403f4a80();
};

bool ContainedThing::FUN_1403f4a80()
{
    SlotInfo* p = info;
    bool result = false;
    if (p->kind == 0x20) {
        if ((stateFlags10 & 0x100u) != 0) {
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_1403f4a80

// @f4 0x1403f4ab0
namespace f4m_1403f4ab0 {
// src: reasoned
struct Form_1403f4ab0
{
    uint8_t unk00[0x1A];
    uint8_t formType; // 0x1A
};

// src: reasoned
struct Object_1403f4ab0
{
    void FUN_1403f4ab0(bool set);

    uint8_t         unk000[0x10];
    uint32_t        flags; // 0x10
    uint8_t         unk014[0xCC];
    Form_1403f4ab0* form;  // 0xE0
};

// For form type 0x20, sets or clears flag 0x100.
void Object_1403f4ab0::FUN_1403f4ab0(bool set)
{
    if (form->formType == 0x20)
    {
        if (set)
            flags |= 0x100;
        else
            flags &= ~0x100;
    }
}
}   // namespace f4m_1403f4ab0

// @f4 0x1403f4ae0
namespace f4m_1403f4ae0 {
struct FUN_1403f4ae0_Form
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

// Reasoned: whether the base form is of type 0x20 and flag 0x40 (0x10) is set.
struct FUN_1403f4ae0_Ref
{
    bool FUN_1403f4ae0() const;

    uint8_t             unk00[0x10];
    uint32_t            flags; // 0x10
    uint8_t             unk14[0xcc];
    FUN_1403f4ae0_Form* form;  // 0xe0
};

bool FUN_1403f4ae0_Ref::FUN_1403f4ae0() const
{
    bool result = false;
    if (form->formType == 0x20)
    {
        if (flags & 0x40)
            result = true;
    }
    return result;
}
}   // namespace f4m_1403f4ae0

// @f4 0x1403f4b10
namespace f4m_1403f4b10 {
uint64_t FUN_1403f4b10(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
    if (!(value2 != 0x20)) {
        if (!(static_cast<uint8_t>(arg2) == 0)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) | 0x40);
            return value1;
        }
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) & 0xffffffbfu);
        return value1;
    }
    return value1;
}
}   // namespace f4m_1403f4b10

// @f4 0x1403f4b40
namespace f4m_1403f4b40 {
// FUN_1403f4b40: TESObjectREFR, virtual function slot 39 (IgnoredBySandbox): true when the
// base object is ignored by sandboxing or the reference carries the ignored-by-sandbox extra
// data.

class ExtraDataList;

bool ContainsIgnoredBySandboxExtraData(const ExtraDataList* a_list);

class SandboxBaseObject
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual bool IsIgnoredBySandbox();
};

class SandboxReference
{
public:
    bool FUN_1403f4b40();

    unsigned char pad000[0xe0];
    SandboxBaseObject* baseObject;
    unsigned char pad0e8[0x18];
    ExtraDataList* extraList;
};

bool SandboxReference::FUN_1403f4b40()
{
    return baseObject->IsIgnoredBySandbox() || ContainsIgnoredBySandboxExtraData(extraList);
}
}   // namespace f4m_1403f4b40

// @f4 0x1403f4bb0
namespace f4m_1403f4bb0 {
// src: PC_PDB_2019 0x1403f4bb0 (declaration types; members are read and written at byte offsets)

class TESForm1403f4bb0 {
public:
    enum FormType {
        kTXST = 0x09,    // texture set (decal)
        kDOOR = 0x20,
        kTREE = 0x28,
    };

    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A

    FormType GetFormType() const { return static_cast<FormType>(formType); }
};

class TESBoundObject1403f4bb0 : public TESForm1403f4bb0 {
};

class TESObjectDOOR : public TESBoundObject1403f4bb0 {
public:
    bool IsRandomDoor();
};

class TESObjectREFR {
public:
    bool GetCanHaveOwner() const;

    uint8_t unk000[0xe0];
    TESBoundObject1403f4bb0* objectReference;  // E0: base object

    TESBoundObject1403f4bb0* GetObjectReference() const { return objectReference; }
};

bool TESObjectREFR::GetCanHaveOwner() const
{
    bool result = true;
    TESBoundObject1403f4bb0* base = GetObjectReference();
    switch (base->GetFormType()) {
    case TESForm1403f4bb0::kTXST:
    case TESForm1403f4bb0::kTREE:
        result = false;
        break;
    case TESForm1403f4bb0::kDOOR:
        result = !static_cast<TESObjectDOOR*>(base)->IsRandomDoor();
        break;
    }
    return result;
}
}   // namespace f4m_1403f4bb0

// @f4 0x1403f4c10
namespace f4m_1403f4c10 {
class TESFileArray;
void FUN_1403f4c10(TESForm* form, bool enabled)
{
    const uint32_t mask = 1u << 18;
    if (enabled)
        form->iFormFlags |= mask;
    else
        form->iFormFlags &= ~mask;
}
}   // namespace f4m_1403f4c10

// @f4 0x1403f4c30
namespace f4m_1403f4c30 {
struct Object_1403f4c30
{
    uint32_t FUN_1403f4c30() const;

    uint8_t unk00[0x10];
    uint32_t unkBits : 29; // 0x10
    uint32_t flag : 1;    // bit 29
};

// Returns flag bit 29.
uint32_t Object_1403f4c30::FUN_1403f4c30() const
{
    return flag;
}
}   // namespace f4m_1403f4c30

// @f4 0x1403f4c40
namespace f4m_1403f4c40 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt10Mask20000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[4] |= 0x20000000;
    } else {
        fields[4] &= ~0x20000000;
    }
}
}   // namespace f4m_1403f4c40

// @f4 0x1403f4c60
namespace f4m_1403f4c60 {
struct FUN_1403f4c60_Form
{
    bool IsFlag() const { return flag ? true : false; }
    uint8_t  unk00[0x10];
    uint32_t unkLow : 15;
    uint32_t flag   : 1;
    uint32_t unkHigh : 16;
};

// Reasoned: whether the base form (0xe0) has flag bit 15 (0x10).
struct FUN_1403f4c60_Ref
{
    bool FUN_1403f4c60() const;

    uint8_t             unk00[0xe0];
    FUN_1403f4c60_Form* form; // 0xe0
};

bool FUN_1403f4c60_Ref::FUN_1403f4c60() const
{
    bool result = false;
    if (form)
    {
        if (form->IsFlag())
            result = true;
    }
    return result;
}
}   // namespace f4m_1403f4c60

// @f4 0x1403f4c90
namespace f4m_1403f4c90 {
struct Object;
struct Type1_e0;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0xcc];
	Type1_e0* pe0;
};

struct Type1_e0
{
	char pad00[0x10];
	unsigned int u10;
};



unsigned char FUN_1403f4c90(Object* apThis)
{
	if ((apThis->u10 & 0x8000))
	{
	return 1;
	}
	Type1_e0* v0 = apThis->pe0;
	if (v0)
	{
	unsigned int v1 = v0->u10 >> 0xf;
	if (((unsigned char)(v1) & 1))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1403f4c90

// @f4 0x1403f4cc0
namespace f4m_1403f4cc0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt10Mask8000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[4] |= 0x8000;
    } else {
        fields[4] &= ~0x8000;
    }
}
}   // namespace f4m_1403f4cc0

// @f4 0x1403f4ce0
namespace f4m_1403f4ce0 {
struct Object;
struct Type1_e0;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0xcc];
	Type1_e0* pe0;
};

struct Type1_e0
{
	char pad00[0x1a];
	unsigned char u1a;
	char pad1b[0x115];
	unsigned char u130;
};



unsigned char FUN_1403f4ce0(Object* apThis)
{
	Type1_e0* v0 = apThis->pe0;
	if (v0->u1a == 0x20)
	{
	unsigned int v1 = apThis->u10 >> 2;
	if (((unsigned char)(v1) & 1) || (v0->u130 & 8))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1403f4ce0

// @f4 0x1403f4d10
namespace f4m_1403f4d10 {
// src: RTTI
class TESObjectREFR {
public:
    bool HasTemp3D();

    uint8_t pad00[0x10];
    uint32_t flags;
};

// Bit 19 of the flags at +0x10.  src: modding community (Buffout 4 PDB)
bool TESObjectREFR::HasTemp3D()
{
    return ((flags >> 19) & 1) ? true : false;
}
}   // namespace f4m_1403f4d10

// @f4 0x1403f4d20
namespace f4m_1403f4d20 {
extern "C" void FUN_1403f4d20(void* rcx, uint8_t r8)
{
    uint32_t* target = (uint32_t*)((uint8_t*)rcx + 0x10);

    if (r8 != 0)
    {
        *target |= 0x80000;
    }
    else
    {
        *target &= 0xfff7ffff;
    }
}
}   // namespace f4m_1403f4d20

// @f4 0x1403f4d40
namespace f4m_1403f4d40 {
// name: callers: inventory item / fire weapon natives

extern void* DAT_145aa4288;

bool FUN_1400f73a0(void* manager, void* object, bool flag);

// src: reasoned name (forwards an object to the manager when present)
bool ForwardObjectToGlobalManager_1403f4d40(void* self)
{
    void* object = *(void**)((char*)self + 0xb8);
    if (!object)
        return false;
    return FUN_1400f73a0(DAT_145aa4288, object, false);
}
}   // namespace f4m_1403f4d40

// @f4 0x1403f4d70
namespace f4m_1403f4d70 {
struct FUN_1403f4d70_Manager;
struct FUN_1403f4d70_Item;
extern FUN_1403f4d70_Manager* DAT_145aa4288;
bool FUN_1400f73a0(FUN_1403f4d70_Manager* manager, FUN_1403f4d70_Item* item, bool flag);

// Reasoned: asks the manager about the item at 0xb8, false without one.
struct FUN_1403f4d70_Object
{
    bool FUN_1403f4d70() const;

    uint8_t             unk00[0xb8];
    FUN_1403f4d70_Item* item; // 0xb8
};

bool FUN_1403f4d70_Object::FUN_1403f4d70() const
{
    if (!item)
        return false;
    return FUN_1400f73a0(DAT_145aa4288, item, true);
}
}   // namespace f4m_1403f4d70

// @f4 0x1403f4da0
namespace f4m_1403f4da0 {
class BGSMovableStatic {
public:
    const void* virtualTable;
    void* sourceFiles;
    uint32_t formFlags;
};

uint8_t FUN_1403f4da0(const BGSMovableStatic* object)
{
    return (static_cast<uint8_t>(object->formFlags >> 10) & 1) != 0;
}
}   // namespace f4m_1403f4da0

// @f4 0x1403f4db0
namespace f4m_1403f4db0 {
class BGSMovableStatic {
public:
    const void* virtualTable;
    void* sourceFiles;
    uint32_t formFlags;
};

uint8_t FUN_1403f4db0(const BGSMovableStatic* object)
{
    return (static_cast<uint8_t>(object->formFlags >> 10) & 1) != 0;
}
}   // namespace f4m_1403f4db0

// @f4 0x1403f4dc0
namespace f4m_1403f4dc0 {
struct Object {
    uint8_t pad0[0x10];
    uint32_t flags1;
    uint32_t unk14;
    int8_t flags2;
};

static inline bool TestBit32(uint32_t val)
{
    return 1 & (val >> 10);
}

static inline bool TestBit8(uint64_t val)
{
    return (val >> 6) & 1;
}

bool FUN_1403f4dc0(const Object* __restrict obj)
{
    auto t1 = obj->flags2;
    return TestBit32((&obj->flags1)[0]) && !TestBit8((t1));
}
}   // namespace f4m_1403f4dc0

// @f4 0x1403f4df0
namespace f4m_1403f4df0 {
struct Flags
{
	char pad00[0x18];
	unsigned char ucLow : 6;
	unsigned char ucField : 1;
};

bool FUN_1403f4df0(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1403f4df0

// @f4 0x1403f4e00
namespace f4m_1403f4e00 {
struct TESWorldSpace;
struct TESObjectLAND;
struct TESObjectREFR;
struct TESObjectCELL;

typedef void (*VirtualFunction)();

struct TESObjectREFR
{
    const VirtualFunction* vtable;

    TESObjectCELL* GetSaveParentCell() const
    {
        const size_t slot = 0xbe;
        typedef TESObjectCELL* (*GetCell)(const TESObjectREFR*);
        return reinterpret_cast<GetCell>(vtable[slot])(this);
    }

    void SetAltered(bool altered)
    {
        const size_t slot = 0x29;
        typedef void (*SetFlag)(TESObjectREFR*, bool);
        reinterpret_cast<SetFlag>(vtable[slot])(this, altered);
    }
};

struct CellLock
{
    uint32_t ownerThread;
    uint32_t recursionCount;
};

struct CellReferenceStorage
{
    TESObjectREFR** entries;
    uint32_t capacity;
};

struct CellReferenceArray
{
    CellReferenceStorage storage;
    uint32_t count;
};

struct CellWaterSet
{
    const VirtualFunction* allocatorVtable;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    const void* sentinel;
    void* entries;
    uint64_t allocatorState;
};

struct TESObjectCELL
{
    const VirtualFunction* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    const VirtualFunction* fullNameVtable;
    const char* fullName;
    CellLock grassCreateLock;
    CellLock grassTaskLock;
    uint16_t cellFlags;
    uint16_t cellGameFlags;
    uint8_t cellState;
    bool autoWaterLoaded;
    bool cellDetached;
    void* extraData;
    void* cellData;
    TESObjectLAND* land;
    float waterHeight;
    void* navMeshes;
    CellReferenceArray references;
    void* autoWater;
    CellWaterSet waterUpdates;
    CellLock cellLock;
    TESWorldSpace* worldSpace;

    bool IsInterior() const { return (cellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? nullptr : worldSpace; }
};

void FUN_140154060(TESObjectREFR* reference, bool disabled);
bool FUN_1403af4a0(const TESObjectCELL* cell);
void FUN_140495980(TESWorldSpace* world, TESObjectREFR* reference);
void FUN_1404959e0(TESWorldSpace* world, TESObjectREFR* reference);

void FUN_1403f4e00(TESObjectREFR* reference, bool disabled)
{
    const TESObjectCELL* cell = reference->GetSaveParentCell();
    FUN_140154060(reference, disabled);
    if (disabled)
    {
        if (cell && !cell->IsInterior() && !FUN_1403af4a0(cell))
        {
            return FUN_140495980(cell->GetWorldSpace(), reference);
        }
    }
    else if (cell && FUN_1403af4a0(cell))
    {
        FUN_1404959e0(cell->GetWorldSpace(), reference);
        reference->SetAltered(true);
    }
}
}   // namespace f4m_1403f4e00

// @f4 0x1403f4ee0
namespace f4m_1403f4ee0 {
class BGSLocation;
class DoorTeleportData;
struct TESObjectCELL;
struct TESForm {
  virtual ~TESForm();
  virtual void VFunc1();
  virtual void VFunc2();
  virtual void VFunc3();
  virtual void VFunc4();
  virtual void VFunc5();
  virtual void VFunc6();
  virtual void VFunc7();
  virtual void VFunc8();
  virtual void VFunc9();
  virtual void VFunc10();
  virtual void VFunc11();
  virtual void VFunc12();
  virtual void VFunc13();
  virtual void VFunc14();
  virtual void VFunc15();
  virtual void VFunc16();
  virtual void VFunc17();
  virtual void VFunc18();
  virtual void VFunc19();
  virtual void VFunc20();
  virtual void VFunc21();
  virtual void VFunc22();
  virtual void VFunc23();
  virtual void VFunc24();
  virtual void VFunc25();
  virtual void VFunc26();
  virtual void VFunc27();
  virtual void VFunc28();
  virtual void VFunc29();
  virtual void VFunc30();
  virtual void VFunc31();
  virtual void VFunc32();
  virtual void VFunc33();
  virtual void VFunc34();
  virtual void VFunc35();
  virtual void VFunc36();
  virtual void VFunc37();
  virtual void VFunc38();
  virtual void VFunc39();
  virtual void VFunc40();
  virtual void VFunc41();
  virtual void VFunc42();
  virtual void VFunc43();
  virtual void VFunc44();
  virtual void VFunc45();
  virtual void VFunc46();
  virtual void VFunc47();
  virtual void VFunc48();
  virtual bool IsPersistentVirtual();
  virtual void VFunc50();
  virtual void VFunc51();
  virtual void VFunc52();
  virtual void VFunc53();
  virtual void VFunc54();
  virtual void VFunc55();
  virtual void VFunc56();
  virtual void VFunc57();
  virtual void VFunc58();
  virtual void VFunc59();
  virtual void VFunc60();
  virtual void VFunc61();
  virtual void VFunc62();
  virtual void VFunc63();
  virtual void VFunc64();
  virtual void VFunc65();
  virtual void VFunc66();
  virtual void VFunc67();
  virtual void VFunc68();
  virtual void VFunc69();
  virtual void VFunc70();
  virtual void VFunc71();
  virtual void VFunc72();
  virtual void VFunc73();
  virtual void VFunc74();
  virtual void VFunc75();
  virtual void VFunc76();
  virtual void VFunc77();
  virtual void VFunc78();
  virtual void VFunc79();
  virtual void VFunc80();
  virtual void VFunc81();
  virtual void VFunc82();
  virtual void VFunc83();
  virtual void VFunc84();
  virtual bool VFunc85();
  void* sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  unsigned char formTypePad;
  unsigned int formReserved;
};
struct BGSDefaultObjectManager {
  char reserved[0xd8];
  TESForm* defaultA;
  TESForm* defaultB;
};
struct ExtraDataList {
  BGSLocation* GetLocation() const;
};
struct TESObjectREFR : TESForm {
  bool MustRefPersist(bool abCheckUserList);
  bool IsPersistent() const { return (formFlags >> 8) & 1; }
  DoorTeleportData* GetTeleport() const;
  void* reservedBases[19];
  TESObjectCELL* pParentCell;
  void* dataHeader[4];
  TESForm* baseForm;
  void* dataTail[1];
  void* pLoadedData;
  void* pInventoryList;
  ExtraDataList* spExtraList;
};

BGSDefaultObjectManager* FUN_14006b2a0();
bool FUN_14033ef30(const TESForm*);
extern TESForm* DAT_1459d70a8;
extern BGSLocation* DAT_1459d7120;

// src: PC_PDB_2019 0x1403f4ee0
bool TESObjectREFR::MustRefPersist(bool abCheckUserList) {
  TESForm* base = baseForm;
  if (base) {
    switch (base->formID) {
      default: {
        unsigned int type = base->formType;
        switch (type) {
          case 0x24:
            if (base == FUN_14006b2a0()->defaultA || base == FUN_14006b2a0()->defaultB) return true;
            break;
          case 0x20:
            if (FUN_14033ef30(base)) return true;
            if (GetTeleport()) return true;
            break;
          case 0x1b:
            if (base->IsPersistentVirtual()) return true;
            break;
          case 9:
            return true;
        }
        break;
      }
      case 4:
      case 5:
      case 6:
      case 0x10:
      case 0x12:
      case 0x15:
      case 0x1f:
      case 0x34:
      case 0x3b:
        return true;
    }
    if (spExtraList->GetLocation()) {
      BGSLocation* persistLoc = DAT_1459d7120;
      if (spExtraList->GetLocation() == persistLoc) return true;
    }
  }
  if (VFunc85()) return true;
  if (DAT_1459d70a8 == baseForm) return true;
  if (baseForm && baseForm->formType == 0x24 && IsPersistent()) return true;
  return false;
}
}   // namespace f4m_1403f4ee0
