// src/f4staging/f4blk_140b20000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140b200e0
namespace f4m_140b200e0 {
// The part at 0x110 with its two modes.
struct FUN_140b200e0_Part
{
    void FUN_14128b820();
    void FUN_14128b830();
    uint8_t data[8];
};

// Reasoned: switches the part at 0x110 on or off.
struct FUN_140b200e0_Owner
{
    void FUN_140b200e0(bool on);

    uint8_t            unk000[0x110];
    FUN_140b200e0_Part part; // 0x110
};

void FUN_140b200e0_Owner::FUN_140b200e0(bool on)
{
    if (on)
        part.FUN_14128b820();
    else
        part.FUN_14128b830();
}
}   // namespace f4m_140b200e0

// @f4 0x140b20100
namespace f4m_140b20100 {
class CookingMenu;

// src: RTTI (slot 61 of CookingMenu's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140b20100(CookingMenu* object)
{
}
}   // namespace f4m_140b20100

// @f4 0x140b20a60
namespace f4m_140b20a60 {
extern void FUN_1402f2ca0(unsigned int value);
void FUN_140b20a60(const void* context, unsigned int value)
{
    FUN_1402f2ca0(value);
}
}   // namespace f4m_140b20a60

// @f4 0x140b20a70
namespace f4m_140b20a70 {
struct Key_140b20a70
{
    uint64_t unused;            // 0x00
    uint32_t flags;             // 0x08
    uint32_t pad0c;
    char* heapName;             // 0x10

    const uint16_t* Name() const
    {
        return (flags & 0x80000000) ? (const uint16_t*)&heapName : (const uint16_t*)heapName;
    }
};

struct Entry_140b20a70
{
    Key_140b20a70 key;
    uint64_t pad18;
};

void* FUN_1401a3650(void* owner, const Key_140b20a70* key) throw();
void* FUN_14008a430(void* node) throw();
void* GetIndexedStackNodeValue(const void* stack, unsigned int index);

extern void* DAT_1458d4980;
extern Key_140b20a70 DAT_145a66bb0;
extern void* DAT_145adc630;
extern void* DAT_145adc638;

class CookingMenu_140b20a70
{
public:
    void FUN_140b20a70();

    char pad00[0x3d0];
    Entry_140b20a70* entries;           // 0x3d0
    char pad3d8[8];
    uint32_t entryCount;                // 0x3e0
    char pad3e4[4];
    bool filterDisabled;                // 0x3e8
};

int FUN_140b1b280(CookingMenu_140b20a70* menu) throw();

void CookingMenu_140b20a70::FUN_140b20a70()
{
    int index = FUN_140b1b280(this);
    const Key_140b20a70* key;
    if (!filterDisabled && index >= 0 && (uint32_t)index < entryCount)
        key = &entries[(uint32_t)index].key;
    else
        key = &DAT_145a66bb0;

    void* owner = FUN_1401a3650(DAT_1458d4980, key);
    void* node = owner;
    void* first;
    if (owner)
    {
        node = GetIndexedStackNodeValue(owner, *key->Name());
        first = *(void**)owner;
    }
    else
        first = 0;
    DAT_145adc630 = first;
    if (node)
        DAT_145adc638 = FUN_14008a430(node);
    else
        DAT_145adc638 = 0;
}
}   // namespace f4m_140b20a70

// @f4 0x140b20b40
namespace f4m_140b20b40 {
struct List_140b20b40
{
    void FUN_140b29920(uint32_t unk, void* item, uint32_t flag);
};

// src: RTTI
class CookingMenu
{
public:
    bool FUN_140b20b40(void* item, bool flag);

    uint8_t        unk000[0x2D0];
    List_140b20b40 list; // 0x2D0
};

// Passes the item on to the menu's list; always reports success.
bool CookingMenu::FUN_140b20b40(void* item, bool flag)
{
    list.FUN_140b29920(0, item, flag);
    return true;
}
}   // namespace f4m_140b20b40

// @f4 0x140b20b70
namespace f4m_140b20b70 {
// src: PC_PDB_2019 0x140b20b70

class NiAVObject;
class BGSKeyword;

// One entry of ExamineMenu::SlotObjects: the object showing the keyword, and the keyword itself.
struct SlotObject
{
    NiAVObject*       pObject;
    BGSKeyword const* pKeyword;
};

// The engine's dynamic array: the allocator's block first, then the element count of BSTArrayBase.
template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase
{
public:
    T const& operator[](unsigned int index) const
    {
        return static_cast<T const*>(data)[index];
    }
};

namespace Scaleform {
namespace GFx {

class Value;

// Value::ObjectInterface::ObjectRelease (0x1420b9c80): lets go of the object a value holds.
void FUN_1420b9c80(void* pInterface, Value* pval, void* pdata);

class Value
{
public:
    enum ValueType
    {
        VT_Undefined     = 0x00,
        VT_Null          = 0x01,
        VT_Boolean       = 0x02,
        VT_Number        = 0x03,
        VT_String        = 0x04,
        VT_StringW       = 0x05,
        VT_Object        = 0x06,
        VT_Array         = 0x07,
        VT_Movie         = 0x08,
        VT_Sprite        = 0x09,
        VT_DisplayObject = 0x0a
    };

    // Type bits: a value can be marked for conversion and for managed release.
    enum
    {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask   = VTC_ConvertBit | 0x0f
    };

    union ValueUnion
    {
        double      NValue;
        int         i;
        void*       pData;
    };

    // The interface a Value that holds an object reaches the object's members through.
    class ObjectInterface
    {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isStrict) const;
    };

    Value()
    {
        pObjectInterface = 0;
        Type = VT_Undefined;
    }

    // Lets go of the managed object the value refers to.
    void ReleaseManagedValue()
    {
        if (IsManaged())
            FUN_1420b9c80(pObjectInterface, this, mValue.pData);
    }

    bool IsManaged() const
    {
        return ((Type >> 6) & 1) != 0;
    }

    bool IsDisplayObject() const
    {
        return (Type & VTC_TypeMask) == VT_DisplayObject;
    }

    bool IsNumber() const
    {
        return (Type & VTC_TypeMask) == VT_Number;
    }

    // Reads a member of the object; display objects take the strict member path.
    bool GetMember(const char* name, Value* pval) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }

    // The value as an unsigned integer; a negative number counts as zero.
    unsigned int GetUInt() const
    {
        const int value = mValue.i;
        return (value >= 0) ? static_cast<unsigned int>(value) : 0;
    }

private:
    ObjectInterface* pObjectInterface;   // 0x00
    unsigned int     Type;               // 0x08
    unsigned int     Pad;                // 0x0c
    ValueUnion       mValue;             // 0x10
};

} // namespace GFx
} // namespace Scaleform

class ExamineMenu
{
public:
    BGSKeyword const* GetCurrentSlotKeyword();

private:
    unsigned char                     MenuBase[0x440];   // the menu bases
    BSTArray<SlotObject, BSTArrayHeapAllocator> SlotObjects;   // 0x440
    unsigned char                     spExtraDataList[8];     // 0x458
    unsigned int                      uiSlotObjectIndex;      // 0x460
    unsigned char                     Pad0[0x508 - 0x464];
    Scaleform::GFx::Value             ModSlotList;             // 0x508
};

// src: PC_PDB_2019 0x140b20b70
BGSKeyword const* ExamineMenu::GetCurrentSlotKeyword()
{
    Scaleform::GFx::Value selectedIndex;
    if (ModSlotList.GetMember("selectedIndex", &selectedIndex) && selectedIndex.IsNumber())
        uiSlotObjectIndex = selectedIndex.GetUInt();

    const unsigned int currentSlotObjectIndex = uiSlotObjectIndex;
    BGSKeyword const* pKeyword = nullptr;
    if (currentSlotObjectIndex < SlotObjects.size)
        pKeyword = SlotObjects[currentSlotObjectIndex].pKeyword;

    selectedIndex.ReleaseManagedValue();
    return pKeyword;
}
}   // namespace f4m_140b20b70
