// src/f4staging/f4blk_140af0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include <stdint.h>

// @f4 0x140afc050
namespace f4m_140afc050 {
class TESBoundObject;
class HandleManager;

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

struct HandleEntry {
    uint32_t uiFlags;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arOut) throw();
};

// @f4-second-body 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
    NiPointer<T>& arOut) throw() {
    uint32_t handle = arHandle.iBits;
    if (handle != 0) {
        uint32_t index = handle & 0x1FFFFF;
        uint32_t age = handle & 0x3E00000;
        HandleEntry& entry = DAT_1438cd030[index];
        T* obj = entry.pObject ? static_cast<T*>(static_cast<TESObjectREFR*>(entry.pObject)) : 0;
        arOut = obj;
        if ((entry.uiFlags & (1u << 26)) && (entry.uiFlags & 0x3E00000) == age &&
            (arOut.m_pObject->m_uiRefCount >> 11) == index) {
            return arOut.m_pObject != 0;
        }
        arHandle.iBits = 0;
        arOut = 0;
    } else {
        arOut = 0;
    }
    return arOut.m_pObject != 0;
}

namespace GamePlayFormulas {
    void SetBarterSelling(bool abSelling) throw();
}

namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const throw();
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj) throw();
        void ObjectRelease(Value* pval, void* pdata) throw();
    };

    enum ValueTypeControl {
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8F
    };

    enum ValueType {
        VT_Undefined = 0x00,
        VT_DisplayObject = 0x0A
    };

    Value() throw() : pObjectInterface(0), Type(VT_Undefined) {}

    ~Value() throw() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }

    bool GetMember(const char* name, Value* pval) const throw() {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }

    bool Invoke(const char* name, Value* presult, const Value* pargs, size_t nargs) throw() {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union {
        void* pData;
        uint64_t raw;
    } mValue;
    uint64_t DataAux;
};

}
}

namespace InventoryInterface {
    class Handle {
    public:
        uint32_t uiID;
    };
}

struct InventoryUserUIInterfaceEntry {
    uint64_t fields[4];
};

class InventoryUserUIInterface {
public:
    uint64_t baseFields[12];
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;
    bool bEntriesInvalid;
    uint8_t tailFlags[7];
};

struct BarterMenuTentativeInventoryUIInterface : public InventoryUserUIInterface {
    const InventoryUserUIInterfaceEntry* begin() const {
        const InventoryUserUIInterfaceEntry* p = 0;
        if (StackedEntriesA.size) {
            p = static_cast<const InventoryUserUIInterfaceEntry*>(StackedEntriesA.data);
        }
        return p;
    }

    const InventoryUserUIInterfaceEntry* end() const {
        return !StackedEntriesA.size ? 0 : static_cast<const InventoryUserUIInterfaceEntry*>(StackedEntriesA.data) + StackedEntriesA.size;
    }

    struct Iterator {
        Iterator() : pCur(0) {}
        explicit Iterator(const InventoryUserUIInterfaceEntry* apCur) : pCur(apCur) {}
        Iterator& operator=(const Iterator& arOther)
        {
            if (this != &arOther)
                pCur = arOther.pCur;
            return *this;
        }
        Iterator& operator++() { ++pCur; return *this; }
        bool operator!=(const Iterator& arOther) const { return pCur != arOther.pCur; }
        const InventoryUserUIInterfaceEntry& operator*() const { return *pCur; }
        const InventoryUserUIInterfaceEntry* pCur;
    };
    Iterator Begin() const { return Iterator(begin()); }
    Iterator End() const { return Iterator(end()); }
    template <class Func>
    void ForEachEntry(Func& aFunc) const {
        Iterator it;
        it = Begin();
        Iterator last;
        last = End();
        for (; it != last; ++it) {
            if (bEntriesInvalid) {
                break;
            }
            if (!aFunc(*it)) {
                break;
            }
        }
    }
};

struct BGSInventoryItem;

class ContainerMenuBase {
public:
    class IValidFunc {
    public:
        IValidFunc(
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwnerRef,
            ContainerMenuBase& arMenu)
            : hOwnerRef(ahOwnerRef), pMenu(&arMenu) {}

        virtual bool operator()(const BGSInventoryItem& arItem, uint32_t auiStackIndex) const = 0;

        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwnerRef;
        ContainerMenuBase* pMenu;
    };

    virtual ~ContainerMenuBase();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void UpdateEncumbranceAndCaps(bool abInContainer, int aiCapsDelta) throw();
    virtual void Slot31();
    virtual void UpdateList(bool abInContainer);

protected:
    void UpdateList_Helper(
        InventoryUserUIInterface& arInv,
        BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& arBoundObjs,
        Scaleform::GFx::Value& arListArray,
        IValidFunc& arValidFunc,
        bool abInContainer) throw();

    uint64_t menuHeader[3];
    Scaleform::GFx::Value MenuObj;
    uint64_t menuState[44];
    InventoryUserUIInterface PlayerInv;
    InventoryUserUIInterface ContainerInv;
    uint64_t containerState[40];
    BSTArray<const TESBoundObject*, BSTArrayHeapAllocator> PlayerInvBoundObjs;
    BSTArray<const TESBoundObject*, BSTArrayHeapAllocator> ContainerInvBoundObjs;
    uint64_t refState[3];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hContainerRef;
    uint32_t containerTail;
};

template <class Key, class Value>
class BarterItemMap {
public:
    struct Entry {
        Key first;
        Value second;
        Entry* pNext;
    };

    struct Iterator {
        Entry* pCur;
        Entry* pEnd;

        static bool IsEmptySlot(const Entry* apCur, const Entry* apEnd) { return apCur < apEnd && apCur->pNext == 0; }

        void Seek() {
            do {
                ++pCur;
            } while (pCur < pEnd && pCur->pNext == 0);
        }

        Iterator& operator++() {
            Seek();
            return *this;
        }

        bool operator!=(const Iterator& rhs) const { return pCur != rhs.pCur; }
        Entry* operator->() const { return pCur; }
    };

    Iterator Begin() {
        Entry* pFirst = 0;
        Entry* pLast = 0;
        if (pEntries) {
            pFirst = pEntries;
            pLast = pEntries + uiSize;
            while (Iterator::IsEmptySlot(pFirst, pLast))
                ++pFirst;
        }
        Iterator it;
        it.pCur = pFirst;
        it.pEnd = pLast;
        return it;
    }

    Iterator End() {
        Iterator it;
        it.pCur = pEntries ? pEntries + uiSize : 0;
        it.pEnd = it.pCur;
        return it;
    }

    uint32_t mapHeader[3];
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    const Entry* pSentinel;
    uint64_t allocatorState;
    Entry* pEntries;
};

class BarterMenu : public ContainerMenuBase {
public:
    struct ItemBarterData;

private:
    void UpdateBarterPropertiesOnList(const InventoryInterface::Handle& arHandle, const ItemBarterData* apData) throw();
    virtual void UpdateList(bool abInContainer) throw();

    BarterItemMap<const InventoryInterface::Handle, ItemBarterData*> BarteredItems;
    void* pCapsTransferInfo_mc;
    void* pCapsTransferBackground_mc;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hVendorChestRef;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hVendorActor;
    BarterMenuTentativeInventoryUIInterface PlayerTentativeInv;
    BarterMenuTentativeInventoryUIInterface ContainerTentativeInv;
    bool ConfirmingTrade;
};

namespace nsBarterMenu {

class ValidFunc : public ContainerMenuBase::IValidFunc {
public:
    ValidFunc(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwnerRef,
        BarterMenu& arMenu,
        Actor* apVendorActor)
        : IValidFunc(ahOwnerRef, arMenu), pVendorActor(apVendorActor) {}

    virtual bool operator()(const BGSInventoryItem& arItem, uint32_t auiStackIndex) const;

    Actor* pVendorActor;
};

}

extern TESObjectREFR* DAT_145aa4388;
extern "C" BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* FUN_140411410(
    TESObjectREFR* apThis,
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* apOut) throw();
extern "C" int FUN_140afe630(const void* apClosure, const InventoryUserUIInterfaceEntry* apEntry) throw();
extern "C" int FUN_140afe940(const void* apClosure, const InventoryUserUIInterfaceEntry* apEntry) throw();

struct ContainerTentativeVisitor {
    BarterMenu* pMenu;
    uint32_t* pIndex;
    Scaleform::GFx::Value* pListArray;

    int operator()(const InventoryUserUIInterfaceEntry& arEntry) const throw() {
        return FUN_140afe630(this, &arEntry);
    }
};

struct PlayerTentativeVisitor {
    BarterMenu* pMenu;
    uint32_t* pIndex;
    Scaleform::GFx::Value* pListArray;

    int operator()(const InventoryUserUIInterfaceEntry& arEntry) const throw() {
        return FUN_140afe940(this, &arEntry);
    }
};

// src: PC_PDB_2019 0x140afc050
void BarterMenu::UpdateList(bool abInContainer) throw() {
    Scaleform::GFx::Value listArray;
    NiPointer<Actor> spvendorActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hVendorActor, spvendorActor);

    if (abInContainer) {
        nsBarterMenu::ValidFunc containerValidFunc(hContainerRef, *this, spvendorActor);
        GamePlayFormulas::SetBarterSelling(false);
        MenuObj.GetMember("containerListArray", &listArray);
        UpdateList_Helper(ContainerInv, ContainerInvBoundObjs, listArray, containerValidFunc, true);

        uint32_t i = 0;
        ContainerTentativeVisitor visitor = { this, &i, &listArray };
        ContainerTentativeInv.ForEachEntry(visitor);
    } else {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hplayerRef;
        FUN_140411410(DAT_145aa4388, &hplayerRef);
        nsBarterMenu::ValidFunc playerValidFunc(hplayerRef, *this, spvendorActor);
        GamePlayFormulas::SetBarterSelling(true);
        MenuObj.GetMember("playerListArray", &listArray);
        UpdateList_Helper(PlayerInv, PlayerInvBoundObjs, listArray, playerValidFunc, false);

        uint32_t i = 0;
        PlayerTentativeVisitor visitor = { this, &i, &listArray };
        PlayerTentativeInv.ForEachEntry(visitor);
    }

    BarterItemMap<const InventoryInterface::Handle, ItemBarterData*>::Iterator it = BarteredItems.Begin();
    BarterItemMap<const InventoryInterface::Handle, ItemBarterData*>::Iterator end = BarteredItems.End();
    for (; it != end; ++it) {
        UpdateBarterPropertiesOnList(it->first, it->second);
    }

    MenuObj.Invoke("InvalidateLists", 0, 0, 0);
    UpdateEncumbranceAndCaps(abInContainer, 0);
}
}   // namespace f4m_140afc050

// @f4 0x140afc3c0
namespace f4m_140afc3c0 {
struct InventoryHandle
{
    unsigned __int64 value;
};

struct ItemBarterData
{
    char pad0[0x30];
    unsigned int CapsOwedByPlayer;
};

struct BarterEntry
{
    InventoryHandle key;
    ItemBarterData* value;
    BarterEntry* pNext;
};

struct BarterMenu
{
    char pad0[0x43c];
    unsigned int uiSize;
    char pad1[0x18];
    BarterEntry* pTable;
};

static bool IsEmptyEntry(const BarterEntry* cur, const BarterEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

unsigned int FUN_140afc3c0(BarterMenu* self)
{
    unsigned int caps = 0;
    BarterEntry* entry = nullptr;
    BarterEntry* end = nullptr;

    if (self->pTable != nullptr)
    {
        end = &self->pTable[self->uiSize];
        entry = self->pTable;
        while (IsEmptyEntry(entry, end))
            ++entry;
    }

    BarterEntry* stop = (self->pTable != nullptr) ? &self->pTable[self->uiSize] : nullptr;

    while (entry != stop)
    {
        caps += entry->value->CapsOwedByPlayer;
        do
            ++entry;
        while (entry < end && entry->pNext == nullptr);
    }

    return caps;
}
}   // namespace f4m_140afc3c0

// @f4 0x140afce20
namespace f4m_140afce20 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140afce20(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140afce20

// @f4 0x140afce50
namespace f4m_140afce50 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140afce50(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140afce50

// @f4 0x140afce90
namespace f4m_140afce90 {
// addr: 0x140afce90
// src: PC_PDB_2019 0x140afce90
// src: reasoned from disassembly
class TESForm;
struct ExtraDataListBase_140afce90 { char pad[8]; };
class ExtraDataList : public ExtraDataListBase_140afce90 { public: TESForm* GetOwner() const; };
struct Stack_140afce90 { char pad[0x10]; Stack_140afce90* next; ExtraDataList* extra; };
struct PlayerBase_140afce90 { char pad[8]; };
class PlayerCharacter : public PlayerBase_140afce90 { public: bool IsFriendAnOwner(TESForm* f, int v) const; };
struct InvBase_140afce90 { void* a; void* b; };
class BGSInventoryItem : public InvBase_140afce90 { public: int GetInventoryValue(unsigned int a, bool b) const; };
extern PlayerCharacter* DAT_145aa4388;
struct Functor_140afce90 { bool* result; BGSInventoryItem* item; unsigned int* count; };
int FUN_140afce90(Functor_140afce90* f, Stack_140afce90* s)
{
    TESForm* owner = s->extra->GetOwner();
    unsigned int n;
    PlayerCharacter* p;
    int v;
    *f->result = owner && (n = (*f->count)++, p = DAT_145aa4388, v = f->item->GetInventoryValue(n, false), !p->IsFriendAnOwner(owner, v));
    return *f->result == false;
}
}   // namespace f4m_140afce90

// @f4 0x140afcf40
namespace f4m_140afcf40 {
uint64_t FUN_1401a3650(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_140b045c0(uint64_t, uint32_t);

extern uint64_t DAT_1458d4980;

uint32_t FUN_140afcf40(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = DAT_1458d4980;
    const uint64_t callResult1 = FUN_1401a3650(value1, arg2, arg3, arg4);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    if (callResult1 != value3) {
        return 1;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value4);
    FUN_140b045c0(arg2, value5);
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint8_t*>(arg3) = static_cast<uint8_t>(value7 == 0);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    *reinterpret_cast<uint8_t*>(value9) = 1;
    return 1;
}
}   // namespace f4m_140afcf40
