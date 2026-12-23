// src/f4staging/f4blk_140ba0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140ba35b0
namespace f4m_140ba35b0 {
void FUN_141b10d00(BSTArrayBase* apArray);     // BSTArrayBase::BSTArrayBase
void FUN_141b10fc0(BSTArrayBase* apArray);     // BSTArrayBase::~BSTArrayBase

class BSScrapArrayAllocator {
public:
    void Deallocate();

    void* pHeap;
    void* pData;
    uint32_t uiCapacity;
};

// BSScrapArray<BGSMod::Attachment::Mod*>
struct ObjectModArray {
    ObjectModArray()
    {
        allocator.pHeap = 0;
        allocator.pData = 0;
        allocator.uiCapacity = 0;
        FUN_141b10d00(&base);
    }
    ~ObjectModArray()
    {
        if (allocator.pData) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Captures the array that collects the possible object mods.
struct CollectModsFunctor {
    ObjectModArray* pArray;
};

class TemplateItem {
public:
    void FUN_140ba70d0(CollectModsFunctor& arFunctor);   // ForEachUniqueAttachmentInHierarchy
};

struct TemplateItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    TemplateItem** begin() { return size == 0 ? 0 : static_cast<TemplateItem**>(data); }
    TemplateItem** end() { return size == 0 ? 0 : static_cast<TemplateItem**>(data) + size; }
};

class TemplateItems {
public:
    virtual ~TemplateItems();

    TemplateItemArray Items;    // 0x08
};

class TESBoundObject {
public:
    virtual ~TESBoundObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual TemplateItems* GetObjectTemplate();
};

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
};

class NiNode {
public:
    void FUN_140ba6530(CollectModsFunctor& arFunctor);   // ForEachChild
};

class PreviewModel {
public:
    virtual ~PreviewModel();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode* GetRootNode();
};

class PreviewHolder {
public:
    virtual ~PreviewHolder();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual PreviewModel* GetPreviewModel();
};

class ExamineMenu {
public:
    virtual ~ExamineMenu();

protected:
    BGSInventoryItem* GetModdedInventoryItem();

public:
    uint8_t unk008[0x2f0];
    PreviewHolder* pPreview;                // 0x2f8
    uint8_t unk300[0x258];
    bool bHighlightDirty;                   // 0x558
};

class PowerArmorModMenu : public ExamineMenu {
protected:
    virtual void HighlightWeaponPart();
};

// src: PC_PDB_2019 0x140ba35b0
void PowerArmorModMenu::HighlightWeaponPart()
{
    ObjectModArray possibleObjectModsA;
    TemplateItems* items = GetModdedInventoryItem()->pObject->GetObjectTemplate();
    for (TemplateItem* item : items->Items) {
        CollectModsFunctor functor = { &possibleObjectModsA };
        item->FUN_140ba70d0(functor);
    }
    PreviewModel* model = pPreview->GetPreviewModel();
    if (model) {
        NiNode* root = model->GetRootNode();
        if (root) {
            CollectModsFunctor functor = { &possibleObjectModsA };
            root->FUN_140ba6530(functor);
        }
    }
    bHighlightDirty = true;
}
}   // namespace f4m_140ba35b0

// @f4 0x140ba3920
namespace f4m_140ba3920 {
namespace Scaleform {
namespace GFx {
class Movie;
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        bool BValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        void ObjectAddRef(Value* value, void* data);
        void ObjectRelease(Value* value, void* data);
    };

    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

// The movie's calls into the game.  src: PC_PDB_2019 (class name)
class FunctionHandler {
public:
    // The arguments of one call.  src: PC_PDB_2019 (class name)
    struct Params;
};
}  // namespace GFx
}  // namespace Scaleform

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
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
    // src: PC_PDB_2019 (vtable entry name)
    virtual void UpdateItemList(int aiIndex);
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

    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;                    // +20
    uint8_t pad40[0x2b0];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public IMenu {
public:
    bool bRepairing;                                  // +2F0
    bool bQueueHide;                                  // +2F1
    bool bHiding;                                     // +2F2
    uint8_t pad2F3[0x4d];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
protected:
    // src: PC_PDB_2019 (vtable entry name)
    virtual void RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& params);

public:
    uint8_t pad340[0x4d0];
};

// The power armor station menu.  src: PC_PDB_2019 (class name)
class PowerArmorModMenu : public ExamineMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    virtual void RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& params);
    void AddTemporaryItemsToPlayer();
};

// Registers the menu's parts: the examine menu's, then gives the player the station's armor pieces for the list,
// fills the item list, and lets the movie offer equip and repair but not rename.  src: PC_PDB_2019 0x140ba3920
void PowerArmorModMenu::RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& arParams)
{
    ExamineMenu::RegisterMenuComponents(arParams);
    AddTemporaryItemsToPlayer();
    UpdateItemList(0);
    Scaleform::GFx::Value allowEquip(true);
    menuObj.SetMember("allowEquip", allowEquip);
    Scaleform::GFx::Value allowRepair(true);
    menuObj.SetMember("allowRepair", allowRepair);
    Scaleform::GFx::Value allowRename(false);
    menuObj.SetMember("allowRename", allowRename);
}
}   // namespace f4m_140ba3920

// @f4 0x140ba3b40
namespace f4m_140ba3b40 {
// src: PC_PDB_2019 0x140ba3b40

namespace Scaleform { namespace GFx {

class Value
{
public:
    enum ValueTypeControl
    {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask   = VTC_ConvertBit | 0x0F
    };

    enum ValueType
    {
        VT_Undefined     = 0x00,
        VT_Null          = 0x01,
        VT_Boolean       = 0x02,
        VT_Int           = 0x03,
        VT_UInt          = 0x04,
        VT_Number        = 0x05,
        VT_String        = 0x06,
        VT_StringW       = 0x07,
        VT_Object        = 0x08,
        VT_Array         = 0x09,
        VT_DisplayObject = 0x0A
    };

    union ValueUnion
    {
        int          IValue;
        unsigned int UIValue;
        double       NValue;
        bool         BValue;
        void*        pData;
    };

    class ObjectInterface
    {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    Value(int v) : pObjectInterface(nullptr), Type(VT_Int) { mValue.IValue = v; }
    ~Value() { if (IsManagedValue()) ReleaseManagedValue(); }

    ValueType GetType() const      { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const   { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const    { return (Type & VTC_ManagedBit) != 0; }

    bool GetMember(const char* name, Value* pval) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

private:
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = nullptr;
    }

    ObjectInterface* pObjectInterface;  // 0x00
    ValueType        Type;              // 0x08
    ValueUnion       mValue;            // 0x10
    void*            DataAux;           // 0x18
};

}} // namespace Scaleform::GFx

// Base menus: only the members this function touches are named.
class WorkbenchMenuBase
{
public:
    virtual ~WorkbenchMenuBase();
    unsigned int GetInventoryFilterFlag();

protected:
    virtual void SetFilter();

public:
    void* pUnknown008;  // 0x008
    void* pUnknown010;  // 0x010
    void* pUnknown018;  // 0x018
    void* pUnknown020;  // 0x020
    void* pUnknown028;  // 0x028
    void* pUnknown030;  // 0x030
    void* pUnknown038;  // 0x038
    void* pUnknown040;  // 0x040
    void* pUnknown048;  // 0x048
    void* pUnknown050;  // 0x050
    void* pUnknown058;  // 0x058
    void* pUnknown060;  // 0x060
    void* pUnknown068;  // 0x068
    void* pUnknown070;  // 0x070
    void* pUnknown078;  // 0x078
    void* pUnknown080;  // 0x080
    void* pUnknown088;  // 0x088
    void* pUnknown090;  // 0x090
    void* pUnknown098;  // 0x098
    void* pUnknown0A0;  // 0x0A0
    void* pUnknown0A8;  // 0x0A8
    void* pUnknown0B0;  // 0x0B0
    void* pUnknown0B8;  // 0x0B8
    void* pUnknown0C0;  // 0x0C0
    void* pUnknown0C8;  // 0x0C8
    void* pUnknown0D0;  // 0x0D0
    void* pUnknown0D8;  // 0x0D8
    void* pUnknown0E0;  // 0x0E0
    void* pUnknown0E8;  // 0x0E8
    void* pUnknown0F0;  // 0x0F0
    void* pUnknown0F8;  // 0x0F8
    void* pUnknown100;  // 0x100
    void* pUnknown108;  // 0x108
    void* pUnknown110;  // 0x110
    void* pUnknown118;  // 0x118
    void* pUnknown120;  // 0x120
    void* pUnknown128;  // 0x128
    void* pUnknown130;  // 0x130
    void* pUnknown138;  // 0x138
    void* pUnknown140;  // 0x140
    void* pUnknown148;  // 0x148
    void* pUnknown150;  // 0x150
    void* pUnknown158;  // 0x158
    void* pUnknown160;  // 0x160
    void* pUnknown168;  // 0x168
    void* pUnknown170;  // 0x170
    void* pUnknown178;  // 0x178
    void* pUnknown180;  // 0x180
    void* pUnknown188;  // 0x188
    void* pUnknown190;  // 0x190
    void* pUnknown198;  // 0x198
    void* pUnknown1A0;  // 0x1A0
    void* pUnknown1A8;  // 0x1A8
    void* pUnknown1B0;  // 0x1B0
    void* pUnknown1B8;  // 0x1B8
    void* pUnknown1C0;  // 0x1C0
    void* pUnknown1C8;  // 0x1C8
    void* pUnknown1D0;  // 0x1D0
    void* pUnknown1D8;  // 0x1D8
    void* pUnknown1E0;  // 0x1E0
    void* pUnknown1E8;  // 0x1E8
    void* pUnknown1F0;  // 0x1F0
    void* pUnknown1F8;  // 0x1F8
    void* pUnknown200;  // 0x200
    void* pUnknown208;  // 0x208
    void* pUnknown210;  // 0x210
    void* pUnknown218;  // 0x218
    void* pUnknown220;  // 0x220
    void* pUnknown228;  // 0x228
    void* pUnknown230;  // 0x230
    void* pUnknown238;  // 0x238
    void* pUnknown240;  // 0x240
    void* pUnknown248;  // 0x248
    void* pUnknown250;  // 0x250
    void* pUnknown258;  // 0x258
    void* pUnknown260;  // 0x260
    void* pUnknown268;  // 0x268
    void* pUnknown270;  // 0x270
    void* pUnknown278;  // 0x278
    void* pUnknown280;  // 0x280
    void* pUnknown288;  // 0x288
    void* pUnknown290;  // 0x290
    void* pUnknown298;  // 0x298
    void* pUnknown2A0;  // 0x2A0
    void* pUnknown2A8;  // 0x2A8
    void* pUnknown2B0;  // 0x2B0
    void* pUnknown2B8;  // 0x2B8
    void* pUnknown2C0;  // 0x2C0
    void* pUnknown2C8;  // 0x2C8
    void* pUnknown2D0;  // 0x2D0
    void* pUnknown2D8;  // 0x2D8
    void* pUnknown2E0;  // 0x2E0
    void* pUnknown2E8;  // 0x2E8
    void* pUnknown2F0;  // 0x2F0
    void* pUnknown2F8;  // 0x2F8
    void* pUnknown300;  // 0x300
    void* pUnknown308;  // 0x308
    void* pUnknown310;  // 0x310
    void* pUnknown318;  // 0x318
    void* pUnknown320;  // 0x320
    void* pUnknown328;  // 0x328
    void* pUnknown330;  // 0x330
    void* pUnknown338;  // 0x338
    void* pUnknown340;  // 0x340
    void* pUnknown348;  // 0x348
    void* pUnknown350;  // 0x350
    void* pUnknown358;  // 0x358
    void* pUnknown360;  // 0x360
    void* pUnknown368;  // 0x368
    void* pUnknown370;  // 0x370
    void* pUnknown378;  // 0x378
    void* pUnknown380;  // 0x380
    void* pUnknown388;  // 0x388
    void* pUnknown390;  // 0x390
    void* pUnknown398;  // 0x398
    void* pUnknown3A0;  // 0x3A0
    void* pUnknown3A8;  // 0x3A8
    void* pUnknown3B0;  // 0x3B0
    void* pUnknown3B8;  // 0x3B8
    void* pUnknown3C0;  // 0x3C0
    void* pUnknown3C8;  // 0x3C8
    void* pUnknown3D0;  // 0x3D0
    void* pUnknown3D8;  // 0x3D8
    void* pUnknown3E0;  // 0x3E0
    void* pUnknown3E8;  // 0x3E8
    void* pUnknown3F0;  // 0x3F0
    void* pUnknown3F8;  // 0x3F8
    void* pUnknown400;  // 0x400
    void* pUnknown408;  // 0x408
    void* pUnknown410;  // 0x410
    void* pUnknown418;  // 0x418
    void* pUnknown420;  // 0x420
    void* pUnknown428;  // 0x428
    void* pUnknown430;  // 0x430
    void* pUnknown438;  // 0x438
    void* pUnknown440;  // 0x440
    void* pUnknown448;  // 0x448
    void* pUnknown450;  // 0x450
    void* pUnknown458;  // 0x458
    void* pUnknown460;  // 0x460
    void* pUnknown468;  // 0x468
    void* pUnknown470;  // 0x470
    void* pUnknown478;  // 0x478
    void* pUnknown480;  // 0x480
    Scaleform::GFx::Value kUnknownValue488;  // 0x488
};

class ExamineMenu : public WorkbenchMenuBase
{
};

class PowerArmorModMenu : public ExamineMenu
{
protected:
    virtual void SetFilter();
};

void PowerArmorModMenu::SetFilter()
{
    Scaleform::GFx::Value filterer;
    kUnknownValue488.GetMember("filterer", &filterer);
    GetInventoryFilterFlag();
    filterer.SetMember("itemFilter", Scaleform::GFx::Value(4));
}
}   // namespace f4m_140ba3b40
