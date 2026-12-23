// src/f4staging/f4blk_140b80000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <type_traits>

// @f4 0x140b8e390
namespace f4m_140b8e390 {
// addr: 0x140b8e390
// src: public symbol name, PC_PDB_2019 0x140b8e390
// PipboyInventoryMenu::UpdateItem3D

struct PipboyObject_140b8e390;
struct BSFixedString_140b8e390;
struct BGSInventoryInterface_140b8e390;
struct Inventory3DManager_140b8e390;

// scatter table lookup on the pipboy object
extern "C" void* FUN_140b8ad80(PipboyObject_140b8e390* owner, const uint64_t& key);

struct Iter_140b8e390
{
    PipboyObject_140b8e390** p;
    Iter_140b8e390(PipboyObject_140b8e390** q) : p(q) {}
    Iter_140b8e390(uint32_t n, PipboyObject_140b8e390** q) : p(!n ? 0 : q + n) {}
    ~Iter_140b8e390() {}
    bool operator!=(const Iter_140b8e390& o) const { return p != o.p; }
    Iter_140b8e390& operator++() { ++p; return *this; }
    PipboyObject_140b8e390* operator*() const { return *p; }
};

struct ObjectArray_140b8e390 {
    PipboyObject_140b8e390** data;
    uint64_t capacity;
    uint32_t size;
};

struct PipboyDataManager_140b8e390 {
    uint8_t pad000[0x4a8];
    ObjectArray_140b8e390 inventoryObjects;
};

struct TESForm_140b8e390 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct BGSInventoryItem_140b8e390 {
    TESForm_140b8e390* object;
};

struct InterfaceOwner_140b8e390 {
    uint8_t pad00[0x40];
    uint8_t inventory3D[1];
};

struct PipboyInventoryMenu_140b8e390 {
    uint8_t pad00[0x18];
    void FUN_140b8e390(uint32_t aSelectedIndex);
};

// BGSInventoryInterface::RequestInventoryItem
extern "C" const BGSInventoryItem_140b8e390* FUN_1401a3650(BGSInventoryInterface_140b8e390* self, const uint32_t& handle);
// PipboyInventoryMenu::LoadCurrentItem3D
extern "C" void FUN_140b90c80(PipboyInventoryMenu_140b8e390* self, const PipboyObject_140b8e390* item);
// InterfaceStrings::QInventoryMenu
extern "C" const BSFixedString_140b8e390& FUN_14204b550();
// Inventory3DManager::DisableRendering
extern "C" void FUN_14128b720(Inventory3DManager_140b8e390* self, const BSFixedString_140b8e390& reason);

extern PipboyDataManager_140b8e390* DAT_1458d0af0;
extern BGSInventoryInterface_140b8e390* DAT_1458d4980;
extern InterfaceOwner_140b8e390* DAT_1459d9dd0;
extern uint64_t DAT_145a69378;

void PipboyInventoryMenu_140b8e390::FUN_140b8e390(uint32_t aSelectedIndex)
{
    PipboyObject_140b8e390* obj = 0;
    uint32_t index = 0;
    PipboyDataManager_140b8e390* mgr = DAT_1458d0af0;
    for (Iter_140b8e390 it(!mgr->inventoryObjects.size ? 0 : mgr->inventoryObjects.data); it != Iter_140b8e390(mgr->inventoryObjects.size, mgr->inventoryObjects.data); ++it) {
        if (index == aSelectedIndex) {
            obj = *it;
            break;
        }
        ++index;
    }
    const BGSInventoryItem_140b8e390* item = 0;
    if (obj) {
        uint32_t handle = *(uint32_t*)((uint8_t*)FUN_140b8ad80(obj, DAT_145a69378) + 0x18);
        item = FUN_1401a3650(DAT_1458d4980, handle);
    }
    if (item && item->object->formType != 0x1d)
        FUN_140b90c80(this, obj);
    else {
        Inventory3DManager_140b8e390* manager = (Inventory3DManager_140b8e390*)DAT_1459d9dd0->inventory3D;
        FUN_14128b720(manager, FUN_14204b550());
    }
}
}   // namespace f4m_140b8e390

// @f4 0x140b8e470
namespace f4m_140b8e470 {
extern void* DAT_1459da218;

uint32_t FUN_140b907d0();
void FUN_140f42fe0(void*, int, int);
void FUN_1412be2b0(const char*);

void FUN_140b8e470()
{
    if (FUN_140b907d0() != 0) {
        FUN_140f42fe0(DAT_1459da218, 132, 2);
        FUN_1412be2b0("UIPipBoyOKPress");
    }
}
}   // namespace f4m_140b8e470

// @f4 0x140b8e920
namespace f4m_140b8e920 {
extern uint32_t DAT_145a6809c;

void FUN_140b8e890(void*);
void FUN_140b8e9e0(void*);
void FUN_140b8eda0(void*);

void FUN_140b8e920(void* object, uint32_t value)
{
    DAT_145a6809c = value;
    FUN_140b8e890(object);
    FUN_140b8eda0(object);
    FUN_140b8e9e0(object);
}
}   // namespace f4m_140b8e920

// @f4 0x140b8e950
namespace f4m_140b8e950 {
struct EventSink;

// Singleton whose event source sits at 0x40.
struct EventHub
{
    uint8_t header[0x40];
    uint8_t source[0x8];  // 0x40
};

extern EventHub* DAT_1459d9dd0;

EventSink* FUN_14204b550();
void FUN_14128b720(void* source, EventSink* sink);

// Registers the sink with the hub's event source.
void FUN_140b8e950()
{
    EventHub* hub = DAT_1459d9dd0;
    FUN_14128b720(hub->source, FUN_14204b550());
}
}   // namespace f4m_140b8e950

// @f4 0x140b8e980
namespace f4m_140b8e980 {
char* FUN_14204b550();
void FUN_14128b670(char*, char*);
extern char* DAT_1459d9dd0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b8e980()
{
    char* value1 = DAT_1459d9dd0;
    char* result2 = FUN_14204b550();
    FUN_14128b670((value1 + 0x40), result2);
}
}   // namespace f4m_140b8e980

// @f4 0x140b8e9b0
namespace f4m_140b8e9b0 {
extern uint32_t DAT_142d22640[7];

int FUN_140b8e9b0(void* self, uint32_t key)
{
    int found = -1;
    uint32_t i = 0;
    do
    {
        if (i >= 7) break;
        if (DAT_142d22640[i] == key) found = i;
        ++i;
    } while (found == -1);
    return found;
}
}   // namespace f4m_140b8e9b0

// @f4 0x140b8eb00
namespace f4m_140b8eb00 {
extern uint64_t DAT_143781470;
extern uint64_t DAT_143781478;
extern uint64_t DAT_143781480;
extern uint32_t DAT_143781488;
extern uint32_t DAT_145a6809c;

void FUN_140b8eb00()
{
    DAT_143781470 = 0xffffffffffffffffull;
    DAT_143781478 = 0xffffffffffffffffull;
    DAT_143781480 = 0xffffffffffffffffull;
    DAT_143781488 = 0xffffffff;
    DAT_145a6809c = 0;
}
}   // namespace f4m_140b8eb00

// @f4 0x140b8eed0
namespace f4m_140b8eed0 {
// The engine's global object; the member at +0x300 is the one this code drives.
// src: reasoned name
struct EngineObject
{
    uint8_t m_unknown000[0x300];
    void* m_pSubsystem;     // +0x300
};

extern "C" EngineObject* DAT_145aa4388;

extern "C" uint16_t FUN_140e749a0(void* subsystem);
extern "C" void FUN_140e74920(void* subsystem, uint32_t mode);
extern "C" void FUN_140e3c9c0(void* subsystem, EngineObject* owner, bool flag);

// Flushes the subsystem when it still has pending work.  src: reasoned name
void FUN_140b8eed0()
{
    void* subsystem = DAT_145aa4388->m_pSubsystem;
    if (FUN_140e749a0(subsystem) == 0)
        return;

    FUN_140e74920(DAT_145aa4388->m_pSubsystem, 0x10);
    FUN_140e3c9c0(DAT_145aa4388->m_pSubsystem, DAT_145aa4388, true);
}
}   // namespace f4m_140b8eed0

// @f4 0x140b8ef30
namespace f4m_140b8ef30 {
// src: reasoned names for the inventory data and primitive values
template <class T>
class PipboyPrimitiveValue {
public:
    std::aligned_storage<0x18, 8>::type valueMetadata;
    T value;
};

class BSFixedString;

class PipboyObject {
public:
    template <class T>
    const T* GetMember(const BSFixedString& key) const;

    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& key) const;
};

class PipboyArray {
public:
    uint32_t GetSize() const;

    std::aligned_storage<0x18, 8>::type valueMetadata;
    PipboyPrimitiveValue<uint32_t>** elements;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        explicit const_iterator(const T* entry) : entry(entry) {}
        bool operator!=(const const_iterator& other) const { return entry != other.entry; }
        const_iterator& operator++() { ++entry; return *this; }
        const T& operator*() const { return *entry; }

    private:
        const T* entry;
    };

    const_iterator begin() const
    {
        return const_iterator(this->size == 0 ? nullptr : static_cast<const T*>(this->data));
    }

    const_iterator end() const
    {
        return const_iterator(this->size == 0 ? nullptr : static_cast<const T*>(this->data) + this->size);
    }
};

class PipboyDataManager {
public:
    std::aligned_storage<0x4a8, 8>::type precedingData;
    BSTArray<PipboyObject*, BSTArrayHeapAllocator> inventoryItems;
};

class InventoryInterface {
public:
    class Handle {
    public:
        uint32_t id;
    };
};

class FavoritesManager {
public:
    void SetQuickkeyItem(const InventoryInterface::Handle& item,
                         const BSTArray<uint32_t, BSTArrayHeapAllocator>& stacks, int quickkey);
    void QueueBufferedGeometry(int quickkey);
};

namespace UIUtils {
void PlayPipboySound(const char* eventName);
}

extern PipboyDataManager* DAT_1458d0af0;
extern FavoritesManager* DAT_145a5fc90;
extern const BSFixedString DAT_145a69378;
extern const BSFixedString DAT_145a69380;
extern const BSFixedString DAT_145a69358;

void FUN_1401a34b0(InventoryInterface::Handle* handle, const uint32_t& id);
void FUN_1401a3530(InventoryInterface::Handle* handle);
void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);
bool FUN_141b10ff0(BSTArrayHeapAllocator*, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator*, uint32_t count, uint32_t frontCount,
                  uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void FUN_141b10fc0(BSTArrayBase*);
void FUN_141b11250(BSTArrayHeapAllocator*);

class PipboyInventoryMenu {
public:
    void SetQuickkey(int aSelectedIndex, int aQuickkeyIndex);
};

// src: PC_PDB_2019 0x140b8ef30
void PipboyInventoryMenu::SetQuickkey(int aSelectedIndex, int aQuickkeyIndex)
{
    const auto& items = DAT_1458d0af0->inventoryItems;
    int index = 0;
    for (auto entry = items.begin();
         entry != items.end();
         ++index, ++entry) {
        if (index != aSelectedIndex)
            continue;

        const PipboyObject* item = *entry;
        if (!item)
            return;

        uint32_t handleID = item->GetPrimitiveMember<uint32_t>(DAT_145a69378)->value;
        const PipboyArray* stacks = item->GetMember<PipboyArray>(DAT_145a69380);
        BSTArray<uint32_t, BSTArrayHeapAllocator> stackArray;
        FUN_141b10fd0(&stackArray);
        FUN_141b10d00(&stackArray);
        if (stackArray.data) {
            stackArray.Deallocate();
            stackArray.size = 0;
        }

        const uint32_t count = stacks->GetSize();
        if (count == 0 || count == stackArray.size || count <= stackArray.capacity ||
            (stackArray.capacity == 0 ? FUN_141b10ff0(&stackArray, count, sizeof(uint32_t))
                                      : FUN_141b11070(&stackArray, count, stackArray.size, 0, 0,
                                                     sizeof(uint32_t)))) {
            stackArray.size = count;
        }

        for (uint32_t stackIndex = 0; stackIndex < stacks->GetSize(); ++stackIndex) {
            const PipboyPrimitiveValue<uint32_t>* stack = stacks->elements[stackIndex];
            if (stack)
                static_cast<uint32_t*>(stackArray.data)[stackIndex] = stack->value;
        }

        const PipboyPrimitiveValue<int>* quickkey = item->GetPrimitiveMember<int>(DAT_145a69358);
        int newQuickkey = aQuickkeyIndex;
        if (quickkey)
            newQuickkey = quickkey->value == aQuickkeyIndex ? -2 : aQuickkeyIndex;

        InventoryInterface::Handle handle;
        FUN_1401a34b0(&handle, handleID);
        DAT_145a5fc90->SetQuickkeyItem(handle, stackArray, newQuickkey);
        FUN_1401a3530(&handle);
        DAT_145a5fc90->QueueBufferedGeometry(aQuickkeyIndex);
        UIUtils::PlayPipboySound("UIPipBoyFavoriteMenuAssign");

        if (stackArray.data) {
            stackArray.Deallocate();
            stackArray.size = 0;
        }
        FUN_141b10fc0(&stackArray);
        FUN_141b11250(&stackArray);
        return;
    }
}
}   // namespace f4m_140b8ef30
