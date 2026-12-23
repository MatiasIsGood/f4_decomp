// src/f4staging/f4blk_141260000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x141267580
namespace f4m_141267580 {
struct GFxValue;
struct InventoryHandle;
struct InspectedForm;

extern uint32_t DAT_145aa4390;
extern void* DAT_1458d4980;
extern void* DAT_145aa4388;
extern void* DAT_1459d7070;

void** FUN_14204ab90();
void FUN_1401a33e0(InventoryHandle* handle, uint32_t* refHandle, void* form);
bool FUN_1401a3730(InventoryHandle* handle);
uint32_t FUN_1401a3a00(void* mgr, InventoryHandle* handle);
bool FUN_1420d05e0(void* objInterface, void* data, const char* name, const GFxValue* val, bool isDisplayObject);
void FUN_1420b9c80(void* objInterface, GFxValue* val, void* data);
void FUN_1420f1d10(void* target, bool visible);
void FUN_14128b720(void* component, void** menuName);
void* FUN_140411410(void* mgr, uint32_t* refHandle);
void FUN_140b19a90(void* mgr, InventoryHandle* handle, uint32_t index, bool arg4, bool arg5, bool arg6);
void FUN_1401a3a70(void* mgr, InventoryHandle* handle, uint32_t index);
InspectedForm* FUN_1401414d0(void* form);
void FUN_140e95b90();
void FUN_1401a3530(InventoryHandle* handle);

struct GFxValue {
    enum ValueTypeControl {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    void* pObjectInterface;
    uint32_t type;
    union {
        bool bValue;
        void* pData;
    } value;

    GFxValue(bool b) : pObjectInterface(0), type(2) {
        value.bValue = b;
    }

    ~GFxValue() {
        if (IsManagedValue()) {
            FUN_1420b9c80(pObjectInterface, this, value.pData);
        }
    }

    bool IsManagedValue() const {
        return (type & VTC_ManagedBit) != 0;
    }

    bool IsDisplayObject() const {
        return (type & VTC_TypeMask) == 0x0A;
    }

    bool SetMember(const char* name, const GFxValue& val) {
        return FUN_1420d05e0(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }
};

struct InventoryHandle {
    uint32_t handleData;

    InventoryHandle() {}

    ~InventoryHandle() {
        FUN_1401a3530(this);
    }
};

struct KeywordFormInterface {
    virtual ~KeywordFormInterface();
    virtual bool HasKeyword(void* keyword, uint32_t unused);
};

struct InspectedForm {
    void* primaryBase;
    KeywordFormInterface keywordForm;
};

struct FeaturedItemMenu {
    uint8_t pad00[0x20];
    GFxValue menuObj;
    uint8_t pad38[0x18];
    void* menuName;
    uint8_t pad58[0x110];
    void* subTargetA;
    void* subTargetB;
    uint8_t pad178[0x128];
    uint8_t extraComponent[8];

    bool IsCurrentMenu() const {
        return menuName == *FUN_14204ab90();
    }
};

struct InspectFeaturedItemContext {
    bool* flagA;
    bool* flagB;
    FeaturedItemMenu* menu;
    void** itemForm;
};

// src: STRING "inspectingFeaturedItem"
void InspectFeaturedItem(InspectFeaturedItemContext* ctx) {
    if (!*ctx->flagA || !*ctx->flagB) {
        return;
    }

    if (!ctx->menu->IsCurrentMenu()) {
        return;
    }

    InventoryHandle invHandle;
    uint32_t refHandle = DAT_145aa4390;
    FUN_1401a33e0(&invHandle, &refHandle, *ctx->itemForm);

    if (FUN_1401a3730(&invHandle)) {
        uint32_t index = FUN_1401a3a00(DAT_1458d4980, &invHandle);
        if (index < 0xFFFFFFFFu) {
            ctx->menu->menuObj.SetMember("visible", false);
            FUN_1420f1d10(ctx->menu->subTargetA, false);
            FUN_1420f1d10(ctx->menu->subTargetB, false);
            FUN_14128b720(ctx->menu->extraComponent, &ctx->menu->menuName);
            ctx->menu->menuObj.SetMember("inspectingFeaturedItem", true);

            void* target = FUN_140411410(DAT_145aa4388, &refHandle);
            FUN_140b19a90(target, &invHandle, index, true, true, true);
            FUN_1401a3a70(DAT_1458d4980, &invHandle, index);

            InspectedForm* form = FUN_1401414d0(*ctx->itemForm);
            if (form && form->keywordForm.HasKeyword(DAT_1459d7070, 0)) {
                FUN_140e95b90();
            }
        }
    }
}
}   // namespace f4m_141267580

// @f4 0x141267f60
namespace f4m_141267f60 {
struct EntryName;
struct EntryList;

void FUN_1401a3480(EntryName* name, const EntryName* other);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_140a97480(const EntryList* from, EntryList* to);

struct EntryName
{
    void* data;

    EntryName(const EntryName& other) { FUN_1401a3480(this, &other); }
};

struct EntryListAllocator
{
    uint32_t capacity;
    void* storage;
};

struct EntryList
{
    EntryListAllocator allocator;
    BSTArrayBase base;

    EntryList(const EntryList& other)
    {
        allocator.capacity = 0x80000000;
        FUN_141b10d00(&base);
        FUN_140a97480(&other, this);
    }
};

struct NamedEntry
{
    EntryName name;
    EntryList list;

    NamedEntry(const NamedEntry& other) : name(other.name), list(other.list) {}
};

struct NamedEntryArray
{
    void* unk00;
    NamedEntry* data;
    uint32_t capacity;
    uint32_t size;

    void FUN_141267f60(uint32_t index, uint32_t count, const NamedEntry& value);
};

void NamedEntryArray::FUN_141267f60(uint32_t index, uint32_t count, const NamedEntry& value)
{
    NamedEntry* entry = data + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        new (entry) NamedEntry(value);
        ++entry;
    }
}
}   // namespace f4m_141267f60
