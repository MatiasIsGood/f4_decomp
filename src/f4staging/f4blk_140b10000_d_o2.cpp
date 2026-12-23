// src/f4staging/f4blk_140b10000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140b1d0c0
namespace f4m_140b1d0c0 {
extern "C" void FUN_140b1d110(void* self, int flag);
extern "C" void FUN_1412be320(const char* name);

extern "C" void FUN_140b1d0c0(void* self)
{
    void** vtable = *reinterpret_cast<void***>(self);
    void* result = reinterpret_cast<void* (*)(void*)>(vtable[0x1E])(self);
    if (result != nullptr) {
        uint8_t value = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 0x1A);
        if (value == 0x2B || value == 0x1D) {
            FUN_140b1d110(self, 1);
        }
    }
    FUN_1412be320("UIMenuOKSDC");
}
}   // namespace f4m_140b1d0c0

// @f4 0x140b1d110
namespace f4m_140b1d110 {
struct MovieObjectInterface;
struct MovieValue;
struct FixedString;

bool FUN_1420af6f0(MovieObjectInterface* interface, void* object, const char* name, bool enabled);
uint32_t FUN_1420a1e60(MovieObjectInterface* interface, void* object);
bool FUN_1420a5b50(MovieObjectInterface* interface, void* object, uint32_t index, MovieValue* result);
bool FUN_1420a8060(MovieObjectInterface* interface, void* object, const char* name,
                   MovieValue* result, bool displayObject);
bool FUN_1420b1d20(MovieObjectInterface* interface, void* object, MovieValue* result,
                   const char* name, const MovieValue* arguments, size_t count, bool displayObject);
void FUN_1420b9c80(MovieObjectInterface* interface, MovieValue* value, void* object);
bool FUN_1420d05e0(MovieObjectInterface* interface, void* object, const char* name,
                   const MovieValue* value, bool displayObject);

struct MovieValue {
    enum Type {
        Undefined = 0,
        Integer = 3,
        Array = 9,
        DisplayObject = 10,
        TypeMask = 0x8f
    };

    MovieObjectInterface* interface;
    uint32_t type;
    union {
        int32_t integer;
        bool boolean;
        void* object;
    } data;
    uintptr_t managedState;

    MovieValue() : interface(0), type(Undefined) {}
    explicit MovieValue(int32_t value) : interface(0), type(Integer) { data.integer = value; }

    bool IsDisplayObject() const { return (type & TypeMask) == DisplayObject; }
    bool IsArray() const { return (type & TypeMask) == Array; }
    bool IsManaged() const { return (static_cast<uint8_t>(type >> 6) & 1) != 0; }

    bool GetMember(const char* name, MovieValue& result) const
    {
        return FUN_1420a8060(interface, data.object, name, &result, IsDisplayObject());
    }

    void SetMember(const char* name, const MovieValue& value) const
    {
        FUN_1420d05e0(interface, data.object, name, &value, IsDisplayObject());
    }

    void Invoke(const char* name) const
    {
        FUN_1420b1d20(interface, data.object, 0, name, 0, 0, IsDisplayObject());
    }

    void SetMovieState(const char* name, bool enabled) const
    {
        FUN_1420af6f0(interface, data.object, name, enabled);
    }

    uint32_t ArraySize() const
    {
        return FUN_1420a1e60(interface, data.object);
    }

    void GetElement(uint32_t index, MovieValue& value) const
    {
        FUN_1420a5b50(interface, data.object, index, &value);
    }

    void Release()
    {
        if (IsManaged())
            FUN_1420b9c80(interface, this, data.object);
    }

    void Clear()
    {
        if (IsManaged()) {
            FUN_1420b9c80(interface, this, data.object);
            interface = 0;
        }
        type = Undefined;
    }
};

enum MenuMode {
    Inspect,
    ModSelect,
    ItemSelect,
    FilterSelect
};

struct WorkshopModMenu {
    const void* methods;

    template <class Field>
    Field& FieldAt(size_t offset)
    {
        return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(this) + offset);
    }

    void RefreshPreview()
    {
        typedef void (*Method)(WorkshopModMenu*);
        static_cast<const Method*>(methods)[0x150 / sizeof(Method)](this);
    }

    void SetSelectionMode(bool selecting)
    {
        typedef void (*Method)(WorkshopModMenu*, bool);
        static_cast<const Method*>(methods)[0x170 / sizeof(Method)](this, selecting);
    }

    void FUN_140b1d110(MenuMode mode);
};

void FUN_140b195d0(WorkshopModMenu* menu);
void FUN_140b1db00(WorkshopModMenu* menu);
const FixedString* FUN_14204c330();
const char* FUN_141b41fe0(const FixedString* name);
void FUN_1412be320(const char* soundName);

static inline void PlayCancelSound()
{
    FUN_1412be320(FUN_141b41fe0(FUN_14204c330()));
}

void WorkshopModMenu::FUN_140b1d110(MenuMode mode)
{
    const size_t menuMovieOffset = 0x20;
    const size_t itemCountOffset = 0x2e0;
    const size_t modeOffset = 0x368;
    const size_t selectionMovieOffset = 0x468;
    const size_t itemListOffset = 0x5a0;
    const size_t filterListOffset = 0x5c0;
    const size_t transitionOffset = 0x5e8;
    const size_t inspectOffset = 0x5e9;

    if (mode == Inspect) {
        FieldAt<bool>(inspectOffset) = true;
        FieldAt<MovieValue>(selectionMovieOffset).SetMovieState("InspectMode", true);
        FieldAt<bool>(transitionOffset) = true;
        SetSelectionMode(false);
    } else if (mode == ModSelect) {
        if (FieldAt<uint32_t>(itemCountOffset) > 0) {
            const MenuMode previousMode = FieldAt<MenuMode>(modeOffset);
            FieldAt<bool>(inspectOffset) = false;
            if (previousMode != ItemSelect) {
                RefreshPreview();
                FieldAt<MovieValue>(menuMovieOffset).Invoke("StartModSelect");
            } else {
                FUN_140b195d0(this);
                MovieValue unselected(-1);
                FieldAt<MovieValue>(itemListOffset).SetMember("selectedIndex", unselected);
                unselected.Release();
            }
            FieldAt<bool>(transitionOffset) = true;
        } else {
            mode = FieldAt<MenuMode>(modeOffset);
            PlayCancelSound();
        }
        SetSelectionMode(true);
    } else if (mode == ItemSelect) {
        MovieValue modLists;
        FieldAt<MovieValue>(selectionMovieOffset).GetMember("ModLists", modLists);
        if (modLists.IsDisplayObject())
            modLists.SetMovieState("StartItemSelect", false);

        FieldAt<MovieValue>(itemListOffset).Invoke("GrabFocus");
        MovieValue first(0);
        FieldAt<MovieValue>(itemListOffset).SetMember("selectedIndex", first);
        FUN_140b1db00(this);

        MovieValue entries;
        if (FieldAt<MovieValue>(itemListOffset).GetMember("entryList", entries) && entries.IsArray()) {
            for (uint32_t index = 0; index < entries.ArraySize(); ++index) {
                MovieValue entry;
                MovieValue reset;
                MovieValue accounted;
                reset.type = MovieValue::Integer;
                reset.data.integer = 0;
                entries.GetElement(index, entry);
                if (entry.GetMember("accountedFor", accounted))
                    entry.SetMember("accountedFor", reset);
                accounted.Clear();
                reset.Clear();
                entry.Release();
            }
        }
        entries.Clear();
        first.Clear();
        modLists.Release();
    } else if (mode == FilterSelect) {
        MovieValue& filters = FieldAt<MovieValue>(filterListOffset);
        const bool isDisplay = filters.IsDisplayObject();
        MovieValue empty;
        if (isDisplay && FieldAt<MovieValue>(filterListOffset).GetMember("filterEmpty", empty) && !empty.data.boolean)
            filters.Invoke("GrabFocus");
        else
            PlayCancelSound();
        empty.Release();
    }

    FieldAt<MenuMode>(modeOffset) = mode;
}
}   // namespace f4m_140b1d110

// @f4 0x140b1d840
namespace f4m_140b1d840 {
void FUN_14128be30(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140b1d840(char* p0)
{
    FUN_14128be30((p0 + 0x110));
    char* v2 = *reinterpret_cast<char**>(p0);
    (*reinterpret_cast<void (***)(char*)>(p0))[42](p0);
    char* v4 = *reinterpret_cast<char**>(p0);
    (*reinterpret_cast<void (***)(char*)>(p0))[29](p0);
    char* v6 = *reinterpret_cast<char**>(p0);
    (*reinterpret_cast<void (***)(char*, uint32_t)>(p0))[46](p0, 0);
}
}   // namespace f4m_140b1d840

// @f4 0x140b1d890
namespace f4m_140b1d890 {
char* FUN_1401a6510(char*, uint32_t);
extern char DAT_142c4bb83[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140b1d890(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x548));
    if (value1 == 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        (*reinterpret_cast<void (***)(char*)>(arg0))[42](arg0);
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x548));
        if (value4 != 0) {
            if ((arg0 + 0x548) != 0) {
                return FUN_1401a6510((arg0 + 0x548), 0);
            }
            return DAT_142c4bb83;
        }
        return DAT_142c4bb83;
    }
    if ((arg0 + 0x548) != 0) {
        return FUN_1401a6510((arg0 + 0x548), 0);
    }
    return DAT_142c4bb83;
}
}   // namespace f4m_140b1d890

// @f4 0x140b1d8e0
namespace f4m_140b1d8e0 {
class TESBoundObject;

// An item in an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 (class name)
    class Stack;

    // A test that picks a stack.  src: PC_PDB_2019 (class name and virtual order)
    class StackDataCompareFunctor {
    public:
        virtual bool CompareData(const Stack& arStack) = 0;
        // src: PC_PDB_2019 (bound name)
        virtual bool UseDefaultStackIfNoMatch() const;
    };
    // The test that picks the stack with an ID.  src: PC_PDB_2019 (class name); layout src: modding community
    // (CommonLibF4)
    class CheckStackIDFunctor : public StackDataCompareFunctor {
    public:
        explicit CheckStackIDFunctor(unsigned int auiStackID) : stackID(auiStackID) {}
        // src: PC_PDB_2019 (bound name)
        virtual bool CompareData(const Stack& arStack);
        unsigned int stackID;
    };
    // A change written to a stack.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
    class StackDataWriteFunctor {
    public:
        StackDataWriteFunctor() : shouldSplitStacks(true), transferEquippedToSplitStack(false) {}
        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack) = 0;
        bool shouldSplitStacks;
        bool transferEquippedToSplitStack;
    };
    // The change that sets a stack's name.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
    class WriteTextExtra : public StackDataWriteFunctor {
    public:
        explicit WriteTextExtra(const char* apText) : textExtra(apText) {}
        // src: PC_PDB_2019 (bound name)
        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack);
        const char* textExtra;
    };
};

// The items of a reference.  src: PC_PDB_2019 (class name)
class BGSInventoryList {
public:
    // src: PC_PDB_2019 (bound name)
    static bool StandardObjectCompareCallbackFn(TESBoundObject* apObject1, TESBoundObject* apObject2);
};

// A placed object.  src: PC_PDB_2019 (class name)
class TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound name)
    void FindAndWriteStackDataForInventoryItem(TESBoundObject* apObject, BGSInventoryItem::StackDataCompareFunctor& arCompare,
        BGSInventoryItem::StackDataWriteFunctor& arWrite, bool (*apObjCompFn)(TESBoundObject*, TESBoundObject*),
        bool abAlwaysContinue);
};
// The player.  src: PC_PDB_2019 (class name)
class PlayerCharacter : public TESObjectREFR {
public:
    // The player.  src: modding community (CommonLibF4 PlayerCharacter::GetSingleton)
    static PlayerCharacter* GetSingleton() { return DAT_145aa4388; }

    // The player singleton.  src: reasoned
    static PlayerCharacter* DAT_145aa4388;
};

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// handle +0, the stack indexes as a small array +8)
class InventoryUserUIInterfaceEntry {
public:
    // The entry's first stack.  src: reasoned
    unsigned int GetFirstStack() const
    {
        const uint16_t* stacks = (stackCapacity & 0x80000000) ? localStacks : heapStacks;
        return stacks[0];
    }
    unsigned int handle;                     // +00
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t stackCount;                     // +0C
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10
    uint8_t pad18[8];
};
// The entry used for an index out of range.  src: reasoned
extern InventoryUserUIInterfaceEntry DAT_145a66bb0;

// The entries of one inventory as a menu lists them.  src: PC_PDB_2019 (class name); layout src: reasoned (the
// entries at +60, a flag at +78)
class InventoryUserUIInterface {
public:
    // The entry at an index, or the empty one.  src: reasoned
    const InventoryUserUIInterfaceEntry& GetEntry(int index) const
    {
        return !updating && index >= 0 && unsigned int(index) < entryCount ? entries[unsigned int(index)]
                                                                            : DAT_145a66bb0;
    }

    uint8_t pad00[0x60];
    InventoryUserUIInterfaceEntry* entries;   // +60
    uint32_t entryCapacity;
    uint32_t pad6C;
    uint32_t entryCount;                      // +70
    uint32_t pad74;
    bool updating;                            // +78
    uint8_t pad79[7];
};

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
    // src: PC_PDB_2019 (vtable entry name)
    virtual TESBoundObject* GetCurrentObj();
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and field names)
class ExamineMenu : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    int GetSelectedIndex() const;
    virtual void RenameCurrent(const char* apNewName);

public:
    uint8_t pad08[0x368];
    InventoryUserUIInterface InvInterface;            // +370
};

// Gives the selected stack of the player's item a new name.  src: PC_PDB_2019 0x140b1d8e0
void ExamineMenu::RenameCurrent(const char* apNewName)
{
    BGSInventoryItem::CheckStackIDFunctor comparefunc(InvInterface.GetEntry(GetSelectedIndex()).GetFirstStack());
    BGSInventoryItem::WriteTextExtra writefunc(apNewName);
    PlayerCharacter::GetSingleton()->FindAndWriteStackDataForInventoryItem(GetCurrentObj(), comparefunc, writefunc,
        BGSInventoryList::StandardObjectCompareCallbackFn, false);
}
}   // namespace f4m_140b1d8e0

// @f4 0x140b1d9b0
namespace f4m_140b1d9b0 {
class RefCounted {
public:
    virtual ~RefCounted();

    volatile long refCount;
};

template<class T> struct BSTSmartPointer {
    __forceinline BSTSmartPointer& operator=(T* rhs) {
        T* old = object;
        if (rhs != old) {
            if (rhs) {
                _InterlockedIncrement(&rhs->refCount);
            }
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    T* object;
};

struct KeyEntry {
    __forceinline uint16_t* GetData() { return (capacityAndFlags & 0x80000000) ? reinterpret_cast<uint16_t*>(local) : heap; }

    uint64_t size;
    uint32_t capacityAndFlags;
    uint32_t unk0c;
    union {
        uint16_t* heap;
        uint8_t local[0x10];
    };
};

extern KeyEntry DAT_145a66bb0;
extern void* DAT_1458d4980;
void* FUN_1401a3650(void* manager, KeyEntry* entry);
void* FUN_1401a6e50(void* table, uint16_t key);
RefCounted* FUN_14008a430(void* record);

struct KeyList {
    void FUN_140b1d9b0(BSTSmartPointer<RefCounted>* result);
    int32_t FUN_140b1b280();

    uint8_t unk00[0x3d0];
    KeyEntry* entries;
    uint64_t unk3d8;
    uint32_t count;
    uint32_t unk3e4;
    bool disabled;
};

// Looks up the record for the current entry.
void KeyList::FUN_140b1d9b0(BSTSmartPointer<RefCounted>* result) {
    int32_t index = FUN_140b1b280();
    KeyEntry* entry = !disabled && index >= 0 && static_cast<uint32_t>(index) < count ? &entries[static_cast<uint32_t>(index)] : &DAT_145a66bb0;
    RefCounted* found;
    void* table = FUN_1401a3650(DAT_1458d4980, entry);
    void* record;
    if (table && (record = FUN_1401a6e50(table, *entry->GetData())) != 0) {
        found = FUN_14008a430(record);
    } else {
        found = 0;
    }
    *result = found;
}
}   // namespace f4m_140b1d9b0

// @f4 0x140b1da80
namespace f4m_140b1da80 {
extern "C" void FUN_14003dba0(void* self, void* a, void* b);

struct Cls_140b1da80 {
    uint8_t unk00[0x548];
    void* unk548;
};

extern "C" void FUN_140b1da80(Cls_140b1da80* self, void* arg)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    void* rsi = reinterpret_cast<void*(*)(Cls_140b1da80*)>(vtbl[0x130 / 8])(self);
    void** rdi = &self->unk548;
    if (*rdi == nullptr) {
        void** vtbl2 = *reinterpret_cast<void***>(self);
        reinterpret_cast<void(*)(Cls_140b1da80*)>(vtbl2[0x150 / 8])(self);
    }
    void* rdx = nullptr;
    if (*rdi != nullptr) {
        rdx = rdi;
    }
    if (rsi != nullptr && rdx != nullptr) {
        void* rdx2 = *reinterpret_cast<void**>(rdx);
        FUN_14003dba0(rsi, rdx2, arg);
    }
}
}   // namespace f4m_140b1da80
