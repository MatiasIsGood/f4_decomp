// src/f4staging/f4blk_140b10000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b1ff00
namespace f4m_140b1ff00 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Int = 3,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        int IValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    operator T*() const { return ptr; }
    T* ptr;
};
class TESObjectREFR;

// An item in an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem;

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// handle +0, the stack indexes as a small array +8)
class InventoryUserUIInterfaceEntry {
public:
    // src: PC_PDB_2019 (bound name)
    int GetFilterFlag() const;
    // The entry's stack at an index.  src: reasoned
    unsigned int GetStack(unsigned int index) const
    {
        const uint16_t* stacks = (stackCapacity & 0x80000000) ? localStacks : heapStacks;
        return stacks[index];
    }

    unsigned int handle;                     // +00
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t pad0C;
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10
    uint32_t stackCount;                     // +18
    uint32_t pad1C;
};

// The entries of one inventory as a menu lists them.  src: PC_PDB_2019 (class name); layout src: reasoned (the
// entries at +60, a flag at +78)
class InventoryUserUIInterface {
public:
    const InventoryUserUIInterfaceEntry* begin() const { return entryCount == 0 ? 0 : entries; }
    const InventoryUserUIInterfaceEntry* end() const { return entryCount == 0 ? 0 : entries + entryCount; }

    uint8_t pad00[0x60];
    InventoryUserUIInterfaceEntry* entries;   // +60
    uint32_t entryCapacity;
    uint32_t pad6C;
    uint32_t entryCount;                      // +70
    uint32_t pad74;
    bool updating;                            // +78
    uint8_t pad79[7];
};

// The inventories of all objects.  src: PC_PDB_2019 (class name)
class BGSInventoryInterface {
public:
    // src: PC_PDB_2019 (bound name)
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};
// The inventory interface singleton.  src: PC_PDB_2019 (BGSInventoryInterface* pinstanceS)
extern BGSInventoryInterface* DAT_1458d4980;

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x2f0];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public IMenu {
public:
    // src: PC_PDB_2019 (bound name)
    unsigned int GetInventoryFilterFlag();

    NiPointer<TESObjectREFR> spWorkbenchRef;          // +2F8
    uint8_t pad300[0x40];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
protected:
    // src: PC_PDB_2019 (bound name)
    virtual void SetFilter();

public:
    uint8_t pad340[0x30];
    InventoryUserUIInterface InvInterface;            // +370  src: PC_PDB_2019 (field names)
    unsigned int hModItem;                            // +3F0
    unsigned int ModStack;                            // +3F4
    uint8_t pad3F8[0x90];
    Scaleform::GFx::Value ItemList;                   // +488
};

// Sets the item list's filter: the workbench's filter, or, away from a workbench, the filter of the entry that holds
// the item being modified.
// src: PC_PDB_2019 0x140b1ff00
void ExamineMenu::SetFilter()
{
    Scaleform::GFx::Value filterer;
    ItemList.GetMember("filterer", &filterer);
    int filterFlag = GetInventoryFilterFlag();
    const InventoryUserUIInterfaceEntry* it = InvInterface.begin();
    const InventoryUserUIInterfaceEntry* end = InvInterface.end();
    for (; it != end; ++it) {
        if (InvInterface.updating) {
            break;
        }
        if (DAT_1458d4980->RequestInventoryItem(it->handle) && it->handle == hModItem) {
            int found = -1;
            for (unsigned int i = 0; i < it->stackCount && found == -1; ++i) {
                if (it->GetStack(i) == ModStack) {
                    found = i;
                }
            }
            if (found != -1 && !spWorkbenchRef) {
                filterFlag = it->GetFilterFlag();
            }
        }
        if (filterFlag) {
            break;
        }
    }
    if (filterFlag) {
        filterer.SetMember("itemFilter", Scaleform::GFx::Value(filterFlag));
    }
}
}   // namespace f4m_140b1ff00
