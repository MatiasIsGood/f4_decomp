// src/f4staging/f4blk_140bb0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140bb9260
namespace f4m_140bb9260 {
// src: PC_PDB_2019 0x140bb9260 (SPECIALMenu::OnVirtualKeyboardCancel, Game/Interface/Menus/SPECIALMenu.cpp)
// Tells the menu movie to cancel the name edit, passing the player's current name.

namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 (Scaleform::GFx::Value, reduced)
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // src: PC_PDB_2019 (Scaleform::GFx::Value::ObjectInterface)
    class ObjectInterface
    {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs,
                    bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    Value& operator=(const char* ps)
    {
        SetString(ps);
        return *this;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    void SetString(const char* ps)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_String;
        mValue.pString = ps;
    }
    bool Invoke(const char* name, const Value* pargs, unsigned __int64 nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, 0, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;   // 00
    unsigned Type;                       // 08
    union
    {
        const char* pString;
        void* pData;
    } mValue;                            // 10
    unsigned __int64 DataAux;            // 18
};

}   // namespace GFx
}   // namespace Scaleform

// src: PC_PDB_2019 (TESFullName)
class TESFullName
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual const char* GetFullName() const;   // slot 8
};

// src: PC_PDB_2019 (TESNPC, reduced to its TESFullName part)
class TESNPC
{
public:
    TESFullName* AsFullName() { return reinterpret_cast<TESFullName*>(reinterpret_cast<char*>(this) + 0x120); }
};

// src: PC_PDB_2019 (Actor)
class Actor
{
public:
    TESNPC* GetNPC() const;
};

extern Actor* DAT_145aa4388;   // PlayerCharacter singleton

// src: PC_PDB_2019 (IMenu / GameMenuBase, reduced)
class GameMenuBase
{
public:
    void* vtable;                         // 00
    char unk08[0x18];                     // 08
    Scaleform::GFx::Value menuObj;        // 20
};

// src: PC_PDB_2019 (SPECIALMenu)
class SPECIALMenu : public GameMenuBase
{
public:
    void OnVirtualKeyboardCancel();
};

void SPECIALMenu::OnVirtualKeyboardCancel()
{
    if (DAT_145aa4388->GetNPC()->AsFullName()->GetFullName())
    {
        Scaleform::GFx::Value argsA;
        argsA = DAT_145aa4388->GetNPC()->AsFullName()->GetFullName();
        menuObj.Invoke("CancelVirtualKeyboardNameEdit", &argsA, 1);
    }
}
}   // namespace f4m_140bb9260

// @f4 0x140bb9360
namespace f4m_140bb9360 {
struct GFxValue;
struct TESForm;
struct BSString;

extern "C" const char DAT_142c4bb83[];
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_140a01aa0(void* target);
void FUN_1420ff480(void* movie, GFxValue* result, const char* className, const GFxValue* args, uint32_t argCount);
void FUN_1420b9c80(void* objInterface, GFxValue* val, void* data);
bool FUN_1420d05e0(void* objInterface, void* data, const char* name, const GFxValue* val, bool isDisplayObject);
bool FUN_1420c2970(void* objInterface, void* data, const GFxValue* val);
const char* FUN_14069f620(TESForm* form);
void FUN_14014faf0(void* description, BSString* out, TESForm* parent);

static inline void HeapFree(void* mem) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(mem, false);
}

struct ActorValueList {
    TESForm* values[0x4A];
};

ActorValueList* FUN_14006b1f0();

struct BSString {
    char* data;
    uint16_t length;
    uint16_t capacity;

    BSString() : data(0), length(0), capacity(0) {}

    ~BSString() {
        if (data) {
            HeapFree(data);
            data = 0;
        }
    }

    const char* c_str() const {
        return data ? data : DAT_142c4bb83;
    }
};

struct GFxValue {
    void* pObjectInterface;
    uint32_t type;
    union {
        const char* pString;
        void* pData;
    } value;
    void* dataAux;

    GFxValue() : pObjectInterface(0), type(0) {}

    ~GFxValue() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        type = 0;
    }

    bool IsManagedValue() const {
        return (bool)((type >> 6) & 1);
    }

    void ReleaseManagedValue() {
        FUN_1420b9c80(pObjectInterface, this, value.pData);
        pObjectInterface = 0;
    }

    bool IsArray() const {
        return (type & 0x8F) == 9;
    }

    bool IsDisplayObject() const {
        return (type & 0x8F) == 0x0A;
    }

    GFxValue& operator=(const char* str) {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        type = 6;
        value.pString = str;
        return *this;
    }

    bool SetMember(const char* name, const GFxValue& val) {
        return FUN_1420d05e0(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }

    bool PushBack(const GFxValue& val) {
        return FUN_1420c2970(pObjectInterface, value.pData, &val);
    }
};

struct SpecialMenu {
    uint8_t pad00[0x40];
    void* movie;
    uint8_t pad48[0xA0];
    uint8_t intro[8];
};

// src: STRING "$SpecialIntroText"
void FUN_140bb9360(SpecialMenu* menu, GFxValue* list) {
    if (list->IsArray()) {
        GFxValue entry;
        GFxValue text;
        BSString description;

        FUN_140a01aa0(menu->intro);

        FUN_1420ff480(menu->movie, &entry, 0, 0, 0);
        text = "$SpecialIntroText";
        entry.SetMember("description", text);
        list->PushBack(entry);

        FUN_1420ff480(menu->movie, &entry, 0, 0, 0);
        text = FUN_14069f620(FUN_14006b1f0()->values[0x49]);
        entry.SetMember("text", text);
        FUN_14014faf0((uint8_t*)FUN_14006b1f0()->values[0x49] + 0x30, &description, 0);
        text = description.c_str();
        entry.SetMember("description", text);
        list->PushBack(entry);

        FUN_1420ff480(menu->movie, &entry, 0, 0, 0);
        text = FUN_14069f620(FUN_14006b1f0()->values[0x2E]);
        entry.SetMember("text", text);
        FUN_14014faf0((uint8_t*)FUN_14006b1f0()->values[0x2E] + 0x30, &description, 0);
        text = description.c_str();
        entry.SetMember("description", text);
        list->PushBack(entry);

        FUN_1420ff480(menu->movie, &entry, 0, 0, 0);
        text = FUN_14069f620(FUN_14006b1f0()->values[0x18]);
        entry.SetMember("text", text);
        FUN_14014faf0((uint8_t*)FUN_14006b1f0()->values[0x18] + 0x30, &description, 0);
        text = description.c_str();
        entry.SetMember("description", text);
        list->PushBack(entry);

        FUN_1420ff480(menu->movie, &entry, 0, 0, 0);
        text = FUN_14069f620(FUN_14006b1f0()->values[0x11]);
        entry.SetMember("text", text);
        FUN_14014faf0((uint8_t*)FUN_14006b1f0()->values[0x11] + 0x30, &description, 0);
        text = description.c_str();
        entry.SetMember("description", text);
        list->PushBack(entry);

        FUN_1420ff480(menu->movie, &entry, 0, 0, 0);
        text = FUN_14069f620(FUN_14006b1f0()->values[0x20]);
        entry.SetMember("text", text);
        FUN_14014faf0((uint8_t*)FUN_14006b1f0()->values[0x20] + 0x30, &description, 0);
        text = description.c_str();
        entry.SetMember("description", text);
        list->PushBack(entry);

        FUN_1420ff480(menu->movie, &entry, 0, 0, 0);
        text = FUN_14069f620(FUN_14006b1f0()->values[0x03]);
        entry.SetMember("text", text);
        FUN_14014faf0((uint8_t*)FUN_14006b1f0()->values[0x03] + 0x30, &description, 0);
        text = description.c_str();
        entry.SetMember("description", text);
        list->PushBack(entry);

        FUN_1420ff480(menu->movie, &entry, 0, 0, 0);
        text = FUN_14069f620(FUN_14006b1f0()->values[0x28]);
        entry.SetMember("text", text);
        FUN_14014faf0((uint8_t*)FUN_14006b1f0()->values[0x28] + 0x30, &description, 0);
        text = description.c_str();
        entry.SetMember("description", text);
        list->PushBack(entry);
    }
}
}   // namespace f4m_140bb9360
