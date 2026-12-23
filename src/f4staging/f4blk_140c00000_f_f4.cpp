// src/f4staging/f4blk_140c00000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x140c0f690
namespace f4m_140c0f690 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

extern char DAT_145a693a8;
extern char DAT_145a69460;

class PipboyValue {
public:
    PipboyValue(uint64_t parent);
    virtual ~PipboyValue();

    uint64_t unk08[2];
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue(uint64_t parent, T v) : PipboyValue(parent), value(v) {}
    virtual ~PipboyPrimitiveValue();

    T value;
};

void* FUN_141b42770(void* out);
void FUN_141b427e0(void* name);
uint64_t FUN_140c0f7c0(void* self, void* name, void* arg);
void FUN_140c31a60(uint64_t object, void* name, PipboyValue* value);

uint64_t FUN_140c0f690(void* self, void* unused, int amount, void* arg)
{
    void* storage[1];
    uint64_t object = FUN_140c0f7c0(self, FUN_141b42770(storage), arg);
    FUN_141b427e0(storage);
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
        PipboyPrimitiveValue<int>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<int>(object, amount);
        else
            value = 0;
        FUN_140c31a60(object, &DAT_145a693a8, value);
    }
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
        PipboyPrimitiveValue<uint32_t>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<uint32_t>(object, 0);
        else
            value = 0;
        FUN_140c31a60(object, &DAT_145a69460, value);
    }
    return object;
}
}   // namespace f4m_140c0f690

// @f4 0x140c0f7c0
namespace f4m_140c0f7c0 {
class MemoryManager;
MemoryManager& GetMemoryManager();
class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
    friend MemoryManager& GetMemoryManager();
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
};
extern char DAT_1438cc980[];       // MemoryManager singleton buffer
extern uint32_t DAT_1438cce00;     // MemoryManager init fence
inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS& arOther);
    ~BSFixedStringCS();
    void* pData;
};

extern const BSFixedString DAT_145a69390;   // item card entry key (float value)
extern const BSFixedString DAT_145a69398;   // item card entry key (int value)
extern const BSFixedString DAT_145a69338;   // item card entry key (text)

class PipboyValue {
public:
    PipboyValue(uint64_t auiParent);
    virtual ~PipboyValue();
    static void* operator new(size_t auiSize) throw() { return GetMemoryManager().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory);
    uint64_t unk08;
    uint64_t unk10;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue(PipboyValue* apParent, T aValue) : PipboyValue(reinterpret_cast<uint64_t>(apParent)), Value(aValue) {}
    virtual ~PipboyPrimitiveValue();
    T Value;   // 18
};

class PipboyInventoryData;

class PipboyObject : public PipboyValue {
public:
    template <class T>
    PipboyPrimitiveValue<T>& CreateMember(const BSFixedString& arName, const T& arValue);
private:
    friend class PipboyInventoryData;
    void AddMember(const BSFixedString& arName, PipboyValue* apValue);
};

class PipboyArray : public PipboyValue {
public:
    template <class T>
    T& CreateElement();
};

class PipboyInventoryData {
public:
    PipboyObject& BaseAddItemCardInfoEntry(const BSFixedStringCS& apString, PipboyArray& arItemCardSection);
};

// src: PC_PDB_2019 0x140c0f7c0
PipboyObject& PipboyInventoryData::BaseAddItemCardInfoEntry(const BSFixedStringCS& apString, PipboyArray& arItemCardSection) {
    PipboyObject& rEntry = arItemCardSection.CreateElement<PipboyObject>();
    rEntry.AddMember(DAT_145a69390, new PipboyPrimitiveValue<float>(&rEntry, 0.0f));
    rEntry.AddMember(DAT_145a69398, new PipboyPrimitiveValue<int>(&rEntry, 0));
    rEntry.CreateMember<BSFixedStringCS>(DAT_145a69338, BSFixedStringCS(apString));
    return rEntry;
}
}   // namespace f4m_140c0f7c0

// @f4 0x140c0fcb0
namespace f4m_140c0fcb0 {
// The block of a BSScrapArray (scrap-heap backed).  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() throw() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    void* heap;             // 0x00
    void* data;             // 0x08
    uint32_t capacity;      // 0x10
};

class SizeBase_FUN_141b10fc0
{
public:
    ~SizeBase_FUN_141b10fc0() throw();

    uint32_t size;
};

void FUN_141b10d00(void* base) throw();

class ScrapArray_140c0fcb0 : public BSScrapArrayAllocator
{
public:
    ScrapArray_140c0fcb0() throw() { FUN_141b10d00(&base); }

    SizeBase_FUN_141b10fc0 base;    // 0x18
};

class Owner_140c0fcb0
{
public:
    void FUN_140c0fcb0(uint32_t index, void* value);
    void FUN_140c0fd40(uint32_t index, ScrapArray_140c0fcb0* array);
    void FUN_140c0fef0(uint32_t index, void* value, ScrapArray_140c0fcb0* array);
};

void Owner_140c0fcb0::FUN_140c0fcb0(uint32_t index, void* value)
{
    ScrapArray_140c0fcb0 array;
    FUN_140c0fd40(index, &array);
    FUN_140c0fef0(index, value, &array);
    if (array.data)
    {
        array.Deallocate();
        array.base.size = 0;
    }
}
}   // namespace f4m_140c0fcb0

// @f4 0x140c0fd40
namespace f4m_140c0fd40 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    void Deallocate();

    void* pAllocator;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140c0fd40Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x140c0fd40 (parameter type)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }

    void Add(const T& item)
    {
        Unknown140c0fd40Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(item);
        }
    }
};

// A read/write lock.  src: f4decomp_symbols.json (BSReadWriteLock members)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t owningThread;
    uint32_t lockCount;
};

// Holds a read lock for its scope.
class Unknown140c0fd40ReadLock {
public:
    explicit Unknown140c0fd40ReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~Unknown140c0fd40ReadLock()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

enum ENUM_FORM_ID {
};

// A form that has bounds; the TESForm header is all this function reads.  src: RTTI
class TESBoundObject {
public:
    virtual ~TESBoundObject();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};


// One item of an inventory and its stacks.  src: PC_PDB_2019 BGSInventoryItem
class BGSInventoryItem {
public:
    // A stack of the item.  src: PC_PDB_2019 BGSInventoryItem::Stack
    class Stack;

    uint32_t GetEquippedStackID() const;
    const Stack* GetStackAt(uint32_t index) const;
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    Stack* spStackData;
};

bool HasIndexedStackActivity(const void* item, uint32_t index);

// A position in the item array.
class Unknown140c0fd40Iterator {
public:
    explicit Unknown140c0fd40Iterator(BGSInventoryItem* item) : item(item) {}
    BGSInventoryItem& operator*() const { return *item; }
    Unknown140c0fd40Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140c0fd40Iterator& other) const { return item != other.item; }

    BGSInventoryItem* item;
};

// The items of an inventory.  src: PC_PDB_2019 BGSInventoryList (DataA)
class Unknown140c0fd40ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140c0fd40Iterator begin()
    {
        BGSInventoryItem* first = nullptr;
        if (size) {
            first = static_cast<BGSInventoryItem*>(data);
        }
        return Unknown140c0fd40Iterator(first);
    }
    Unknown140c0fd40Iterator end()
    {
        BGSInventoryItem* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BGSInventoryItem*>(data) + size;
        }
        return Unknown140c0fd40Iterator(last);
    }
};

// The inventory of a reference.  src: PC_PDB_2019 BGSInventoryList
class BGSInventoryList {
public:
    // BSTEventSource<BGSInventoryListEvent::Event>: its lock, sink arrays and notify depth.
    uint32_t sourceLockThread;
    uint32_t sourceLockCount;
    Unknown140c0fd40ItemArray sinks;
    Unknown140c0fd40ItemArray pendingRegisters;
    Unknown140c0fd40ItemArray pendingUnregisters;
    int8_t notifying;
    Unknown140c0fd40ItemArray DataA;
    float fCachedWeight;
    uint32_t hOwner;
    BSReadWriteLock RWLock;
};

class TESContainer;

// A reference in the world.  src: RTTI
class TESObjectREFR {
public:
    // TESForm
    const void* const* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    // BSHandleRefObject
    const void* const* handleRefVtable;
    uint32_t handleRefCount;
    // event sinks and interfaces
    const void* const* activeGraphSinkVtable;
    const void* const* animationGraphSinkVtable;
    const void* const* inventoryListSinkVtable;
    const void* const* animationGraphHolderVtable;
    const void* const* keywordFormBaseVtable;
    const void* const* actorValueOwnerVtable;
    // BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
    uint32_t actorValueSourceLockThread;
    uint32_t actorValueSourceLockCount;
    Unknown140c0fd40ItemArray actorValueSinks;
    Unknown140c0fd40ItemArray actorValuePendingRegisters;
    Unknown140c0fd40ItemArray actorValuePendingUnregisters;
    int8_t actorValueNotifying;
    void* pParentCell;
    // OBJ_REFR
    float angleX;
    float angleY;
    float angleZ;
    float locationX;
    float locationY;
    float locationZ;
    void* objectReference;
    void* dataUnk20;
    void* dataUnk28;
    void* pLoadedData;
    BGSInventoryList* pInventoryList;
};

// TESObjectREFR::HasContainer.  src: PC_PDB_2019 0x1404011f0
TESContainer* FUN_1404011f0(TESObjectREFR* reference);

// The player.
extern TESObjectREFR* DAT_145aa4388;

// The data of the Pipboy's inventory pages.  src: PC_PDB_2019 PipboyInventoryData
class PipboyInventoryData {
public:
    struct StackEntry;

private:
    void GetComparisonItems(ENUM_FORM_ID aItemTypeID, BSScrapArray<StackEntry*>& aComparisonItems);
    StackEntry* GetMergeableStackEntry(const BGSInventoryItem* apItem, const BGSInventoryItem::Stack* apStack);

    friend struct Unknown140c0fd40Func;
};

// Adds the equipped stack of an item of the wanted type to the comparison items.
struct Unknown140c0fd40Func {
    void operator()(const BGSInventoryItem& item) const
    {
        if (item.pObject->formType == *itemTypeID && HasIndexedStackActivity(&item, 0)) {
            PipboyInventoryData::StackEntry* entry = owner->GetMergeableStackEntry(&item, item.GetStackAt(item.GetEquippedStackID()));
            if (entry) {
                comparisonItems->Add(entry);
            }
        }
    }

    ENUM_FORM_ID* itemTypeID;
    PipboyInventoryData* owner;
    BSScrapArray<PipboyInventoryData::StackEntry*>* comparisonItems;
};

// Hands each container object to the function as the scratch item.
struct Unknown140c0fd40Adapter {
    BGSInventoryItem* item;
    Unknown140c0fd40Func* func;
};

// TESContainer::ForEachContainerObject for the adapter.  src: PC_PDB_2019 0x140c16420
void FUN_140c16420(TESContainer* container, Unknown140c0fd40Adapter& arFunc);

// Collects the player's equipped stacks of the item type, for the comparison display.
// src: PC_PDB_2019 0x140c0fd40
void PipboyInventoryData::GetComparisonItems(ENUM_FORM_ID aItemTypeID, BSScrapArray<StackEntry*>& aComparisonItems)
{
    aComparisonItems.Clear();
    Unknown140c0fd40Func func;
    func.itemTypeID = &aItemTypeID;
    func.owner = this;
    func.comparisonItems = &aComparisonItems;
    BGSInventoryList* list = DAT_145aa4388->pInventoryList;
    if (list) {
        Unknown140c0fd40ReadLock lock(&list->RWLock);
        for (auto& item : list->DataA) {
            func(item);
        }
    } else {
        TESContainer* container = FUN_1404011f0(DAT_145aa4388);
        if (container) {
            Unknown140c0fd40Adapter adapter;
            adapter.item = &BGSInventoryItem::GetScratchItem();
            adapter.func = &func;
            FUN_140c16420(container, adapter);
        }
    }
}
}   // namespace f4m_140c0fd40
