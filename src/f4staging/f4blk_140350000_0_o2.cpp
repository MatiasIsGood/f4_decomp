// src/f4staging/f4blk_140350000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140350010
namespace f4m_140350010 {
extern bool FUN_1402fbdb0(void* stream, bool value, unsigned int mode, void* context);

void FUN_140350010(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 10;
    if (FUN_1402fbdb0(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_140350010

// @f4 0x140350060
namespace f4m_140350060 {
// A game object whose state word at offset 0x110 encodes a boolean flag in bit 10.
struct FlagSource {
    uint32_t unk000;
    uint32_t unk004;
    uint32_t unk008;
    uint32_t unk00c;
    uint32_t unk010;
    uint32_t unk014;
    uint32_t unk018;
    uint32_t unk01c;
    uint32_t unk020;
    uint32_t unk024;
    uint32_t unk028;
    uint32_t unk02c;
    uint32_t unk030;
    uint32_t unk034;
    uint32_t unk038;
    uint32_t unk03c;
    uint32_t unk040;
    uint32_t unk044;
    uint32_t unk048;
    uint32_t unk04c;
    uint32_t unk050;
    uint32_t unk054;
    uint32_t unk058;
    uint32_t unk05c;
    uint32_t unk060;
    uint32_t unk064;
    uint32_t unk068;
    uint32_t unk06c;
    uint32_t unk070;
    uint32_t unk074;
    uint32_t unk078;
    uint32_t unk07c;
    uint32_t unk080;
    uint32_t unk084;
    uint32_t unk088;
    uint32_t unk08c;
    uint32_t unk090;
    uint32_t unk094;
    uint32_t unk098;
    uint32_t unk09c;
    uint32_t unk0a0;
    uint32_t unk0a4;
    uint32_t unk0a8;
    uint32_t unk0ac;
    uint32_t unk0b0;
    uint32_t unk0b4;
    uint32_t unk0b8;
    uint32_t unk0bc;
    uint32_t unk0c0;
    uint32_t unk0c4;
    uint32_t unk0c8;
    uint32_t unk0cc;
    uint32_t unk0d0;
    uint32_t unk0d4;
    uint32_t unk0d8;
    uint32_t unk0dc;
    uint32_t unk0e0;
    uint32_t unk0e4;
    uint32_t unk0e8;
    uint32_t unk0ec;
    uint32_t unk0f0;
    uint32_t unk0f4;
    uint32_t unk0f8;
    uint32_t unk0fc;
    uint32_t unk100;
    uint32_t unk104;
    uint32_t unk108;
    uint32_t unk10c;
    uint32_t unk110; // bit 10 is the flag extracted below
};

// Output block written by the target.
struct FlagResult {
    int unk00;
    int unk04;
    int unk08;
};

bool FUN_140350060(FlagSource* self, FlagResult* out) {
    uint32_t state = self->unk110;
    out->unk00 = 1;
    out->unk08 = (int)((state >> 10) & 1u);
    return true;
}
}   // namespace f4m_140350060

// @f4 0x140350080
namespace f4m_140350080 {
struct ConditionState;
struct ConditionalRecord;

bool FUN_1402fbdb0(const ConditionState* condition, bool currentValue, bool defaultValue, const void* context);

struct ConditionalRecord
{
    uint32_t& StateFlags()
    {
        const size_t stateFlagsOffset = 0x110;
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(this) + stateFlagsOffset);
    }

    void FUN_140350080(const ConditionState* condition, bool defaultValue, const void* context);
};

void ConditionalRecord::FUN_140350080(const ConditionState* condition, bool defaultValue, const void* context)
{
    const uint32_t conditionPassed = 1u << 11;
    if (FUN_1402fbdb0(condition, (StateFlags() >> 11) & 1, false, context))
        StateFlags() |= conditionPassed;
    else
        StateFlags() &= ~conditionPassed;
}
}   // namespace f4m_140350080

// @f4 0x1403500d0
namespace f4m_1403500d0 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 11 = hold-input-to-power
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bHoldInputToPower" weapon instance property (the string sits next to it in the property table).
bool GetWeaponHoldInputToPowerProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x800) != 0);
    return true;
}
}   // namespace f4m_1403500d0

// @f4 0x1403500f0
namespace f4m_1403500f0 {
extern bool FUN_1402fbdb0(void* stream, bool value, unsigned int mode, void* context);

void FUN_1403500f0(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 16;
    if (FUN_1402fbdb0(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_1403500f0

// @f4 0x140350140
namespace f4m_140350140 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 16 = repeatable-single-fire
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bRepeatableSingleFire" weapon instance property (the string sits next to it in the property table).
bool GetWeaponRepeatableSingleFireProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((bool)((data->flags >> 16) & 1));
    return true;
}
}   // namespace f4m_140350140

// @f4 0x140350160
namespace f4m_140350160 {
extern bool FUN_1402fbdb0(void* stream, bool value, unsigned int mode, void* context);

void FUN_140350160(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 12;
    if (FUN_1402fbdb0(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_140350160

// @f4 0x1403501b0
namespace f4m_1403501b0 {
// src: reasoned — exports object flag 12 into a tagged output value.
bool ExportObjectFlag12(const void *object, uint32_t *output) {
  uint32_t flags = *reinterpret_cast<const uint32_t *>(
      static_cast<const uint8_t *>(object) + 0x110);
  output[0] = 1;
  output[2] = (flags >> 12) & 1;
  return true;
}
}   // namespace f4m_1403501b0

// @f4 0x1403501d0
namespace f4m_1403501d0 {
extern bool FUN_1402fbdb0(void* stream, bool value, unsigned int mode, void* context);

void FUN_1403501d0(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 13;
    if (FUN_1402fbdb0(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_1403501d0

// @f4 0x140350240
namespace f4m_140350240 {
extern bool FUN_1402fbdb0(void* stream, bool value, unsigned int mode, void* context);

void FUN_140350240(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 14;
    if (FUN_1402fbdb0(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_140350240

// @f4 0x140350290
namespace f4m_140350290 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 14 = ignore resistance
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bignoreresist" weapon instance property (the string sits next to it in the property table).
bool GetWeaponIgnoreResistProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x4000) != 0);
    return true;
}
}   // namespace f4m_140350290

// @f4 0x1403502b0
namespace f4m_1403502b0 {
extern bool FUN_1402fbdb0(void* stream, bool value, unsigned int mode, void* context);

void FUN_1403502b0(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 15;
    if (FUN_1402fbdb0(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_1403502b0

// @f4 0x140350300
namespace f4m_140350300 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 15 = automatic
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bautomatic" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAutomaticProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x8000) != 0);
    return true;
}
}   // namespace f4m_140350300

// @f4 0x140350320
namespace f4m_140350320 {
extern bool FUN_1402fbdb0(void* stream, bool value, unsigned int mode, void* context);

void FUN_140350320(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 17;
    if (FUN_1402fbdb0(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_140350320

// @f4 0x140350370
namespace f4m_140350370 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 17 = can't drop
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bcantdrop" weapon instance property (the string sits next to it in the property table).
bool GetWeaponCantDropProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x20000) != 0);
    return true;
}
}   // namespace f4m_140350370

// @f4 0x140350390
namespace f4m_140350390 {
extern bool FUN_1402fbdb0(void* stream, bool value, unsigned int mode, void* context);

void FUN_140350390(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 18;
    if (FUN_1402fbdb0(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_140350390

// @f4 0x140350400
namespace f4m_140350400 {
extern bool FUN_1402fbdb0(void* stream, bool value, unsigned int mode, void* context);

void FUN_140350400(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 20;
    if (FUN_1402fbdb0(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_140350400

// @f4 0x140350450
namespace f4m_140350450 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 20 = non-playable
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bnonplayable" weapon instance property (the string sits next to it in the property table).
bool GetWeaponNonPlayableProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x100000) != 0);
    return true;
}
}   // namespace f4m_140350450

// @f4 0x140350470
namespace f4m_140350470 {
struct FieldHolder_140350470 {
    uint8_t unk000[0x132]; 
    uint16_t value;        
};

struct VirtualSource_140350470 {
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
    virtual FieldHolder_140350470* unk2b8(); 
};

uint16_t FUN_1402fbcc0(void* target, uint16_t first, uint32_t second, uint8_t flag);

void FUN_140350470(FieldHolder_140350470* holder, void* target, VirtualSource_140350470* source, uint8_t flag)
{
    uint32_t sourceValue;
    if (source && source->unk2b8())
        sourceValue = source->unk2b8()->value;
    else
        sourceValue = 0;

    holder->value = FUN_1402fbcc0(target, holder->value, sourceValue, flag);
}
}   // namespace f4m_140350470

// @f4 0x140350500
namespace f4m_140350500 {
class TBO_InstanceData
{
public:
    char m_pad[0x132];
    unsigned short attackDamage;  // +0x132
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "iattackdamage" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackDamageProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->attackDamage);
    return true;
}
}   // namespace f4m_140350500

// @f4 0x140350520
namespace f4m_140350520 {
extern "C" uint32_t FUN_1402fbcc0(void* a, uint32_t b, uint32_t c, uint8_t d);

struct Cls_140350520 {
    uint8_t unk00[0x10c];
    uint32_t unk10c;
};

extern "C" void FUN_140350520(Cls_140350520* self, void* a2, void* a3, uint8_t a4)
{
    uint32_t r8d;
    if (a3 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(a3);
        void* rax = reinterpret_cast<void*(*)(void*)>(vtbl[0x2b8 / 8])(a3);
        if (rax != nullptr) {
            void** vtbl2 = *reinterpret_cast<void***>(a3);
            void* rax2 = reinterpret_cast<void*(*)(void*)>(vtbl2[0x2b8 / 8])(a3);
            r8d = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax2) + 0x10c);
        } else {
            r8d = 0;
        }
    } else {
        r8d = 0;
    }
    uint32_t edx = self->unk10c;
    uint32_t eax = FUN_1402fbcc0(a2, edx, r8d, a4);
    self->unk10c = eax;
}
}   // namespace f4m_140350520

// @f4 0x1403505b0
namespace f4m_1403505b0 {
class TBO_InstanceData
{
public:
    char m_pad[0x10c];
    int value;  // +0x10c
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "ivalue" weapon instance property (the string sits next to it in the property table).
bool GetWeaponValueProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->value);
    return true;
}
}   // namespace f4m_1403505b0

// @f4 0x1403505d0
namespace f4m_1403505d0 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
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
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xec];
    float weight;  // +0xec
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fweight" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponWeightProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->weight;
    else
        baseObjectValue = 0.0f;
    data->weight = FUN_1402fbc50(mod, data->weight, baseObjectValue, rank);
}
}   // namespace f4m_1403505d0

// @f4 0x140350660
namespace f4m_140350660 {
class TBO_InstanceData
{
public:
    char m_pad[0xec];
    float weight;  // +0xec
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fweight" weapon instance property (the string sits next to it in the property table).
bool GetWeaponWeightProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->weight);
    return true;
}
}   // namespace f4m_140350660

// @f4 0x140350680
namespace f4m_140350680 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    TESForm* aimModel;  // +0x88
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "paAimModel" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAimModelProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->aimModel ? data->aimModel->formID : 0);
    return true;
}
}   // namespace f4m_140350680

// @f4 0x1403506b0
namespace f4m_1403506b0 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* FUN_14034f070(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelMinConeDegrees" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelMinConeDegreesProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    FUN_1402e4dd0(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        FUN_1402e4ec0(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = FUN_14034f070(data);
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    FUN_1402e4ec0(&aimData, &aimModel->data);
    aimData.minConeDegrees = FUN_1402fbc50(mod, aimData.minConeDegrees, baseData.minConeDegrees, rank);
    FUN_1402e4ec0(&aimModel->data, &aimData);
}
}   // namespace f4m_1403506b0

// @f4 0x140350770
namespace f4m_140350770 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelMinConeDegrees" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelMinConeDegreesProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    if (data->aimModel)
        FUN_1402e4ec0(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.minConeDegrees);
    return true;
}
}   // namespace f4m_140350770

// @f4 0x1403507d0
namespace f4m_1403507d0 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* FUN_14034f070(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelMaxConeDegrees" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelMaxConeDegreesProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    FUN_1402e4dd0(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        FUN_1402e4ec0(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = FUN_14034f070(data);
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    FUN_1402e4ec0(&aimData, &aimModel->data);
    aimData.maxConeDegrees = FUN_1402fbc50(mod, aimData.maxConeDegrees, baseData.maxConeDegrees, rank);
    FUN_1402e4ec0(&aimModel->data, &aimData);
}
}   // namespace f4m_1403507d0

// @f4 0x140350890
namespace f4m_140350890 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelMaxConeDegrees" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelMaxConeDegreesProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    if (data->aimModel)
        FUN_1402e4ec0(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.maxConeDegrees);
    return true;
}
}   // namespace f4m_140350890

// @f4 0x1403508f0
namespace f4m_1403508f0 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* FUN_14034f070(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelConeIncreasePerShot" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelConeIncreasePerShotProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    FUN_1402e4dd0(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        FUN_1402e4ec0(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = FUN_14034f070(data);
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    FUN_1402e4ec0(&aimData, &aimModel->data);
    aimData.coneIncreasePerShot = FUN_1402fbc50(mod, aimData.coneIncreasePerShot, baseData.coneIncreasePerShot, rank);
    FUN_1402e4ec0(&aimModel->data, &aimData);
}
}   // namespace f4m_1403508f0

// @f4 0x1403509b0
namespace f4m_1403509b0 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelConeIncreasePerShot" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelConeIncreasePerShotProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    if (data->aimModel)
        FUN_1402e4ec0(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.coneIncreasePerShot);
    return true;
}
}   // namespace f4m_1403509b0

// @f4 0x140350a10
namespace f4m_140350a10 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* FUN_14034f070(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelConeDecreasePerSec" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelConeDecreasePerSecProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    FUN_1402e4dd0(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        FUN_1402e4ec0(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = FUN_14034f070(data);
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    FUN_1402e4ec0(&aimData, &aimModel->data);
    aimData.coneDecreasePerSec = FUN_1402fbc50(mod, aimData.coneDecreasePerSec, baseData.coneDecreasePerSec, rank);
    FUN_1402e4ec0(&aimModel->data, &aimData);
}
}   // namespace f4m_140350a10

// @f4 0x140350ad0
namespace f4m_140350ad0 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelConeDecreasePerSec" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelConeDecreasePerSecProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    if (data->aimModel)
        FUN_1402e4ec0(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.coneDecreasePerSec);
    return true;
}
}   // namespace f4m_140350ad0

// @f4 0x140350b30
namespace f4m_140350b30 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* FUN_14034f070(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to an integer value (set, multiply-add or add, scaled by rank).
unsigned int FUN_1402fbcc0(const BGSModPropertyMod* mod, unsigned int value, unsigned int baseValue, unsigned char rank);

// src: reasoned name. Setter of the "uAimModelConeDecreaseDelayMs" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelConeDecreaseDelayMsProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    FUN_1402e4dd0(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        FUN_1402e4ec0(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = FUN_14034f070(data);
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    FUN_1402e4ec0(&aimData, &aimModel->data);
    aimData.coneDecreaseDelayMs = FUN_1402fbcc0(mod, aimData.coneDecreaseDelayMs, baseData.coneDecreaseDelayMs, rank);
    FUN_1402e4ec0(&aimModel->data, &aimData);
}
}   // namespace f4m_140350b30

// @f4 0x140350bf0
namespace f4m_140350bf0 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "uAimModelConeDecreaseDelayMs" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelConeDecreaseDelayMsProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    if (data->aimModel)
        FUN_1402e4ec0(&aimData, &data->aimModel->data);
    value->SetInt(aimData.coneDecreaseDelayMs);
    return true;
}
}   // namespace f4m_140350bf0

// @f4 0x140350c50
namespace f4m_140350c50 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* FUN_14034f070(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelConeSneakMultiplier" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelConeSneakMultiplierProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    FUN_1402e4dd0(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        FUN_1402e4ec0(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = FUN_14034f070(data);
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    FUN_1402e4ec0(&aimData, &aimModel->data);
    aimData.coneSneakMultiplier = FUN_1402fbc50(mod, aimData.coneSneakMultiplier, baseData.coneSneakMultiplier, rank);
    FUN_1402e4ec0(&aimModel->data, &aimData);
}
}   // namespace f4m_140350c50

// @f4 0x140350d10
namespace f4m_140350d10 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelConeSneakMultiplier" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelConeSneakMultiplierProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    if (data->aimModel)
        FUN_1402e4ec0(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.coneSneakMultiplier);
    return true;
}
}   // namespace f4m_140350d10

// @f4 0x140350d70
namespace f4m_140350d70 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* FUN_14034f070(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelRecoilDiminishSpringForce" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilDiminishSpringForceProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    FUN_1402e4dd0(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        FUN_1402e4ec0(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = FUN_14034f070(data);
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    FUN_1402e4ec0(&aimData, &aimModel->data);
    aimData.recoilDiminishSpringForce = FUN_1402fbc50(mod, aimData.recoilDiminishSpringForce, baseData.recoilDiminishSpringForce, rank);
    FUN_1402e4ec0(&aimModel->data, &aimData);
}
}   // namespace f4m_140350d70

// @f4 0x140350e30
namespace f4m_140350e30 {
// Accumulated values; only the one read back here is named.
struct ValueSet
{
    uint8_t leadingValues[0x18];
    float result;  // 0x18
    uint8_t trailingValues[0x24];
};

// The part of the attached record that is merged into the set.
struct AttachedRecord
{
    uint8_t headerData[0x20];
    ValueSet values;  // 0x20
};

struct ValueOwner
{
    uint8_t headerData[0x88];
    AttachedRecord* record;  // 0x88
};

// Answer written back to the caller.
struct ValueAnswer
{
    uint32_t kind;
    uint32_t reserved;
    float value;  // 0x08
};

void FUN_1402e4dd0(ValueSet* values);
void FUN_1402e4ec0(ValueSet* values, const ValueSet* source);

// Builds the value set from the owner's record (if any) and reports its result.
bool FUN_140350e30(ValueOwner* owner, ValueAnswer* answer)
{
    ValueSet values;
    FUN_1402e4dd0(&values);
    if (owner->record)
        FUN_1402e4ec0(&values, &owner->record->values);
    answer->kind = 0;
    answer->value = values.result;
    return true;
}
}   // namespace f4m_140350e30

// @f4 0x140350e90
namespace f4m_140350e90 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* FUN_14034f070(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelRecoilDiminishSightsMult" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilDiminishSightsMultProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    FUN_1402e4dd0(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        FUN_1402e4ec0(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = FUN_14034f070(data);
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    FUN_1402e4ec0(&aimData, &aimModel->data);
    aimData.recoilDiminishSightsMult = FUN_1402fbc50(mod, aimData.recoilDiminishSightsMult, baseData.recoilDiminishSightsMult, rank);
    FUN_1402e4ec0(&aimModel->data, &aimData);
}
}   // namespace f4m_140350e90

// @f4 0x140350f50
namespace f4m_140350f50 {
struct Transform
{
    uint8_t unk00[0x1c];
    float height;
    uint8_t unk20[0x20];
};

struct Node
{
    uint8_t unk00[0x20];
    uint8_t bounds[1];
};

struct Vector3
{
    float x;
    float y;
    float z;
};

struct Actor
{
    uint8_t unk00[0x88];
    Node* node;

    bool FUN_140350f50(Vector3* result);
};

Transform* FUN_1402e4dd0(Transform* transform);
void FUN_1402e4ec0(Transform* transform, void* bounds);

// Writes the node transform's height into the result's third component (x is cleared) and reports success.
bool Actor::FUN_140350f50(Vector3* result)
{
    Transform transform;
    FUN_1402e4dd0(&transform);
    if (node)
    {
        FUN_1402e4ec0(&transform, node->bounds);
    }
    result->x = 0.0f;
    result->z = transform.height;
    return true;
}
}   // namespace f4m_140350f50

// @f4 0x140350fb0
namespace f4m_140350fb0 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* FUN_1402e4dd0(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* FUN_1402e4ec0(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* FUN_14034f070(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelRecoilMaxDegPerShot" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilMaxDegPerShotProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    FUN_1402e4dd0(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        FUN_1402e4ec0(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = FUN_14034f070(data);
    BGSAimModelData aimData;
    FUN_1402e4dd0(&aimData);
    FUN_1402e4ec0(&aimData, &aimModel->data);
    aimData.recoilMaxDegPerShot = FUN_1402fbc50(mod, aimData.recoilMaxDegPerShot, baseData.recoilMaxDegPerShot, rank);
    FUN_1402e4ec0(&aimModel->data, &aimData);
}
}   // namespace f4m_140350fb0
