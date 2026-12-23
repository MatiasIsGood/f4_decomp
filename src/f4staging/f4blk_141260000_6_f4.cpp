// src/f4staging/f4blk_141260000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x141266150
namespace f4m_141266150 {
// BSTArrayBase::BSTArrayBase  // src: PC_PDB_2019 0x141b10d00 (called by placeholder: BSTArray.h does not declare it)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::~BSTArrayBase  // src: PC_PDB_2019 0x141b10fc0 (called by placeholder: BSTArray.h does not declare it)
void FUN_141b10fc0(BSTArrayBase* array);

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

class ScrapHeap;

// A BSTArray in scrap memory.  src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        heap = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(this);
    }
    __forceinline ~BSScrapArray()
    {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    __forceinline void DestructItems(uint32_t start, uint32_t count)
    {
        T* item = static_cast<T*>(data) + start;
        for (uint32_t i = 0; i < count; ++i, ++item) {
            item->~T();
        }
    }
    T* GetData() const { return static_cast<T*>(data); }
    T* begin() const { return size == 0 ? 0 : GetData(); }
    T* end() const { return size == 0 ? 0 : GetData() + size; }

    // Visits each element while the functor goes on.  src: PC_PDB_2019 (template name)
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        T* it = begin();
        T* last = end();
        for (; it != last; ++it) {
            BSContainer::ForEachResult result = functor(*it);
            if (result != BSContainer::kContinue) {
                return result;
            }
        }
        return BSContainer::kContinue;
    }
};

// The inline-storage allocator of BSTSmallArray: N bytes of items live inside the object until it outgrows them.
// src: RTTI (class key, template argument)
class BSTSmallArrayHeapAllocatorCore {
public:
    // src: PC_PDB_2019 (bound name)
    void Deallocate();
};
template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    void* GetData() const { return local ? (void*)buffer : heap; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        char buffer[N];
    };
};
// A BSTArray that keeps up to N items inside the object.  src: modding community (Buffout 4 PDB)
template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;
    __forceinline ~BSTSmallArray()
    {
        if (Allocator::GetData()) {
            Allocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

// The game's inventory lists.  src: PC_PDB_2019 (namespace name)
namespace InventoryInterface {
    // An item in the inventory lists.  src: PC_PDB_2019 (class name); layout src: reasoned (4 bytes)
    class Handle {
    public:
        // src: PC_PDB_2019 (bound name)
        ~Handle();
        unsigned int id;
    };
}

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name and field names)
class InventoryUserUIInterfaceEntry {
public:
    InventoryInterface::Handle hInvHandle;           // +00
    BSTSmallArray<uint16_t, 4> usStackIndexA;        // +08
};

// The entries of one inventory as a menu lists them.  src: PC_PDB_2019 (class name); layout src: reasoned (the
// entries at +60, a flag at +78)
class InventoryUserUIInterface {
public:
    // Visits each entry while the functor goes on and the list has not changed.  src: reasoned
    template <class F>
    void ForEachEntry(const F& functor) const
    {
        InventoryUserUIInterfaceEntry* it = entryCount == 0 ? 0 : entries;
        InventoryUserUIInterfaceEntry* last = entryCount == 0 ? 0 : entries + entryCount;
        for (; it != last && !listChanged; ++it) {
            if (functor(*it) == BSContainer::kStop) {
                break;
            }
        }
    }

    uint8_t pad00[0x60];
    InventoryUserUIInterfaceEntry* entries;   // +60
    uint32_t entryCapacity;
    uint32_t pad6C;
    uint32_t entryCount;                      // +70
    uint32_t pad74;
    bool listChanged;                         // +78
    uint8_t pad79[7];
};

// A string the engine shares by pointer.  src: PC_PDB_2019 (class name)
class BSFixedString;
// The interface's menu names.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QContainerMenu();
}
// The kinds of menu messages.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kHide = 3,
};
// The queue of menu messages.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
    // The queue.  src: modding community (CommonLibF4 UIMessageQueue::GetSingleton)
    static UIMessageQueue* GetSingleton();
};
// The menu message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* DAT_1458d0ac8;
inline UIMessageQueue* UIMessageQueue::GetSingleton() { return DAT_1458d0ac8; }

// The player.  src: PC_PDB_2019 (class name)
class PlayerCharacter {
public:
    // Groups the inventory-change messages sent while it lives.  src: PC_PDB_2019 (class name)
    class ScopedInventoryChangeMessageContext {
    public:
        // src: PC_PDB_2019 (bound names)
        ScopedInventoryChangeMessageContext(bool groupMessages, bool silent);
        ~ScopedInventoryChangeMessageContext();
        uint8_t pad00[1];
    };
};

// Whether the container menu is taking every item.  src: reasoned
extern bool DAT_145adc590;

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
};

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and layout)
class ContainerMenuBase : public IMenu {
public:
    uint8_t pad08[0x198];
    InventoryUserUIInterface PlayerInv;      // +1A0
    InventoryUserUIInterface ContainerInv;   // +220
    uint8_t pad2A0[0x190];
};

class ContainerMenu;

// The lambda that collects the entries to take, written as a class named after its type (lambda types cannot be
// named); its body is out of line.  src: PC_PDB_2019 (class name)
struct _lambda_7c9e9eadacbf389f7d71a481e8312eb9_ {
    explicit _lambda_7c9e9eadacbf389f7d71a481e8312eb9_(BSScrapArray<InventoryUserUIInterfaceEntry>& tempInv) : tempInv(tempInv) {}
    BSScrapArray<InventoryUserUIInterfaceEntry>& tempInv;
    BSContainer::ForEachResult operator()(const InventoryUserUIInterfaceEntry& entry) const { return FUN_141266ec0(entry); }
    // _lambda_7c9e9eadacbf389f7d71a481e8312eb9_::operator()  // src: PC_PDB_2019 0x141266ec0
    BSContainer::ForEachResult FUN_141266ec0(const InventoryUserUIInterfaceEntry& entry) const;
};
// The lambda that takes one collected entry, written as a class named after its type.  src: PC_PDB_2019 (class name)
struct _lambda_22f1914c3f3dfb16fe491be57ef60eec_ {
    explicit _lambda_22f1914c3f3dfb16fe491be57ef60eec_(ContainerMenu* menu) : menu(menu) {}
    ContainerMenu* menu;
    BSContainer::ForEachResult operator()(const InventoryUserUIInterfaceEntry& entry) const { return FUN_141266fb0(entry); }
    // _lambda_22f1914c3f3dfb16fe491be57ef60eec_::operator()  // src: PC_PDB_2019 0x141266fb0
    BSContainer::ForEachResult FUN_141266fb0(const InventoryUserUIInterfaceEntry& entry) const;
};

// The menu that shows a container's items next to the player's.  src: PC_PDB_2019 (class name)
class ContainerMenu : public ContainerMenuBase {
protected:
    // src: PC_PDB_2019 (bound name)
    void TakeAllItems();
};

// Takes every item of the container: collects its entries first (the list changes while items move), takes each one
// and closes the menu.
// src: PC_PDB_2019 0x141266150
void ContainerMenu::TakeAllItems()
{
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
    DAT_145adc590 = true;
    BSScrapArray<InventoryUserUIInterfaceEntry> tempInv;
    ContainerInv.ForEachEntry(_lambda_7c9e9eadacbf389f7d71a481e8312eb9_(tempInv));
    tempInv.ForEach(_lambda_22f1914c3f3dfb16fe491be57ef60eec_(this));
    DAT_145adc590 = false;
    UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QContainerMenu(), kHide);
}
}   // namespace f4m_141266150

// @f4 0x1412662f0
namespace f4m_1412662f0 {
void FUN_141b10d00(BSTArrayBase* apBase);
void FUN_141b10fc0(BSTArrayBase* apBase);

namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value(bool v) : pObjectInterface(0), Type(2) { mValue.BValue = v; }
    ~Value()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, mValue.pData);
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsDisplayObject() const { return (Type & 0x8F) == 0xA; }

    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* presult = 0, const Value* pargs = 0, unsigned __int64 nargs = 0)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        bool BValue;
    } mValue;
    unsigned __int64 DataAux;
};

}
}

class PlayerCharacter {
public:
    class ScopedInventoryChangeMessageContext {
    public:
        ScopedInventoryChangeMessageContext(bool abSendMessages, bool abForceSend);
        ~ScopedInventoryChangeMessageContext();

        bool bSendMessages;
        bool bForceSend;
    };
};

namespace InventoryInterface {
class Handle {
public:
    ~Handle();

    uint32_t uiHandleID;
};
}

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
};

template <uint32_t BufferSize>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiAllocSize;
    union {
        void* pHeap;
        char cBuffer[BufferSize];
    } Data;
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    ~BSTSmallArray()
    {
        if (data()) {
            reinterpret_cast<BSTSmallArrayHeapAllocatorCore*>(this)->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    T* data() { return (this->uiAllocSize & 0x80000000) ? (T*)this->Data.cBuffer : (T*)this->Data.pHeap; }
};

struct InventoryUserUIInterfaceEntry {
    InventoryInterface::Handle invHandle;
    BSTSmallArray<uint32_t, 2> stackIndex;
};

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), data(0), capacity(0) {}
    void Deallocate();

    void* pScrapHeap;
    void* data;
    uint32_t capacity;
};

struct BSTArrayBasePart : BSTArrayBase {
    BSTArrayBasePart() { FUN_141b10d00(this); }
    ~BSTArrayBasePart() { FUN_141b10fc0(this); }
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBasePart {
public:
    ~BSScrapArray()
    {
        T* pItems = (T*)this->data;
        if (pItems) {
            const uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i)
                pItems[i].~T();
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
    }

    T* begin() { T* p = (T*)this->data; return !size ? 0 : p; }
    T* end() { return !size ? 0 : (T*)this->data + size; }
};

extern bool DAT_145adc590;
extern const char DAT_142d86750[];
extern const char DAT_142d1aa30[];

struct ItemListPart {
    InventoryUserUIInterfaceEntry* pData;
    uint64_t uiCapacity;
    uint32_t uiSize;
    uint32_t unk14;
    bool bStop;
};

class ContainerMenu;

struct StoreAllMiscCollect {
    int FUN_141267140(const InventoryUserUIInterfaceEntry& arEntry);

    BSScrapArray<InventoryUserUIInterfaceEntry>* pTempInv;
};

struct StoreAllMiscTransfer {
    int FUN_141267230(InventoryUserUIInterfaceEntry& arEntry);

    ContainerMenu* pMenu;
};

class ContainerMenuBase {
public:
    virtual ~ContainerMenuBase();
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
    virtual void UpdateList(bool abPlayer, bool abReset);
    virtual void Unk1F();
    virtual void UpdateEncumbrance(bool abPlayer);

    char pad08[0x18];
    Scaleform::GFx::Value menuObj;
    char pad40[0x1c0];
    ItemListPart playerItems;
};

class ContainerMenu : public ContainerMenuBase {
protected:
    void StoreAllMiscItems();
};

// src: PC_PDB_2019 0x1412662f0
void ContainerMenu::StoreAllMiscItems()
{
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
    DAT_145adc590 = true;
    BSScrapArray<InventoryUserUIInterfaceEntry> tempInv;
    {
        StoreAllMiscCollect collect = { &tempInv };
        InventoryUserUIInterfaceEntry* it = !playerItems.uiSize ? 0 : playerItems.pData;
        InventoryUserUIInterfaceEntry* itEnd = !playerItems.uiSize ? 0 : playerItems.pData + playerItems.uiSize;
        for (; it != itEnd; ++it) {
            if (playerItems.bStop || !collect.FUN_141267140(*it))
                break;
        }
    }
    {
        StoreAllMiscTransfer transfer = { this };
        InventoryUserUIInterfaceEntry* it = tempInv.begin();
        InventoryUserUIInterfaceEntry* itEnd = tempInv.end();
        for (; it != itEnd; ++it) {
            if (transfer.FUN_141267230(*it) != 1)
                break;
        }
    }
    DAT_145adc590 = false;
    UpdateEncumbrance(false);
    UpdateEncumbrance(true);
    menuObj.SetMember(DAT_142d86750, Scaleform::GFx::Value(false));
    menuObj.Invoke(DAT_142d1aa30);
    UpdateList(false, false);
    UpdateList(true, false);
}
}   // namespace f4m_1412662f0
