// src/f4staging/f4blk_140510000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"

// @f4 0x140514700
namespace f4m_140514700 {
namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

struct FORM;
class BaseFormComponent;
class TESFile;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BSFixedString;
template <class Key, class Value, class Table> class BSTHashMap;
struct BSTDefaultScatterTable;
class TESForm {
public:
    // unidentified TESForm virtuals; only the slot index matters here
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual01();
    virtual void UnknownVirtual02();
    virtual void UnknownVirtual03();
    virtual void UnknownVirtual04();
    virtual void UnknownVirtual05();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void UnknownVirtual07();
    virtual void ClearData();
    virtual void UnknownVirtual09();
    virtual void UnknownVirtual0A();
    virtual bool LoadEdit(TESFile* file);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* map);
    virtual bool AddChange(int flags);
    virtual void UnknownVirtual0E();
    virtual void UnknownVirtual0F();
    virtual void UnknownVirtual10();
    virtual void SaveGame(BGSSaveFormBuffer* buf);
    virtual void LoadGame(BGSLoadFormBuffer* buf);
    virtual void UnknownVirtual13();
    virtual void FinishLoadGame(BGSLoadFormBuffer* buf);
    virtual void UnknownVirtual15();
    virtual void UnknownVirtual16();
    virtual void UnknownVirtual17();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual19();
    virtual void UnknownVirtual1A();
    virtual void UnknownVirtual1B();
    virtual void UnknownVirtual1C();
    virtual void UnknownVirtual1D();
    virtual void UnknownVirtual1E();
    virtual void UnknownVirtual1F();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual21();
    virtual void UnknownVirtual22();
    virtual void UnknownVirtual23();
    virtual void UnknownVirtual24();
    virtual void UnknownVirtual25();
    virtual void UnknownVirtual26();
    virtual void UnknownVirtual27();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void UnknownVirtual2A();
    virtual void UnknownVirtual2B();
    virtual void UnknownVirtual2C();
    virtual void UnknownVirtual2D();
    virtual void UnknownVirtual2E();
    virtual void UnknownVirtual2F();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual31();
    virtual void UnknownVirtual32();
    virtual void UnknownVirtual33();
    virtual void UnknownVirtual34();
    virtual const char* GetTextForParsedSubTag(const BSFixedString& tag) const;
    virtual void Copy(TESForm* src);
    virtual bool BelongsInGroup(FORM* group, bool a, bool b);
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual39();
    virtual const char* GetFormEditorID() const;   // slot 0x3A (0x1D0)
};

class TESBoundObject : public TESForm {};
class BGSEquipSlot : public TESForm {};

class BSIntrusiveRefCounted {
public:
    volatile long uiRefCount;
};

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        Stack* spNextStack;
        ExtraDataList* spExtra;
    };

    TESBoundObject* pObject;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = spInstanceData;
        if (data && _InterlockedDecrement(&data->uiRefCount) == 0)
            delete data;
    }

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

class BGSEquipType {
public:
    static const BGSEquipSlot* GetEquipSlot(const BGSObjectInstance&, unsigned int);
};

struct lambda_37e8730314e8c53474384e35292a2573 {
    // Capture names inferred from their uses.
    const BGSInventoryItem& item;
    const BGSInventoryItem::Stack& stack;
    char (&description)[260];

    BSContainer::ForEachResult operator()(unsigned int index) const
    {
        ExtraDataList* extra = stack.spExtra;
        TESForm* form = item.pObject;
        const BGSEquipSlot* slot = BGSEquipType::GetEquipSlot(
            BGSObjectInstance(form, extra->GetInstanceData()), index);
        if (slot) {
            strcat_s(description, " - Worn: ");
            strcat_s(description, slot->GetFormEditorID());
        } else {
            strcat_s(description, " - Worn");
        }
        return BSContainer::kContinue;
    }
};

class BGSInventoryEquipSlots {
public:
    unsigned int uiSlots;

    template <class Functor>
    BSContainer::ForEachResult ForEachEquipSlotIndex(const Functor& arFunctor) const;
};

// src: PC_PDB_2019 0x140514700
template <>
BSContainer::ForEachResult BGSInventoryEquipSlots::ForEachEquipSlotIndex(
    const lambda_37e8730314e8c53474384e35292a2573& arFunctor) const
{
    for (unsigned int index = 0; index < 3; ++index) {
        if ((uiSlots & (1u << index)) && arFunctor(index) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140514700

// @f4 0x1405147f0
namespace f4m_1405147f0 {
class BSFixedString;
class Actor;

extern unsigned int DAT_1458d4178;      // guard of sEmpty
extern BSFixedString DAT_1458d4170;     // sEmpty
extern void FUN_142b57d10();            // destructor of sEmpty

// Interned string handle; its constructor and its accessors are the game's.
class BSFixedString
{
public:
    BSFixedString(const char* a_cstr);
    const char* QString() const;

    // The empty interned string, made once.
    static const BSFixedString& QEmptyString()
    {
        // Q14: initialisation of the function-local static sEmpty, written out.
        unsigned int flags = DAT_1458d4178;
        if ((flags & 1) == 0)
        {
            flags |= 1;
            DAT_1458d4178 = flags;
            new (&DAT_1458d4170) BSFixedString("");
            atexit(FUN_142b57d10);
        }
        return DAT_1458d4170;
    }

    const void* pData;              // 0x00
};

// A string that keeps its own buffer.
class DynamicMemoryManagementPol;

template <class Char, int Size, class Policy>
class BSStringT
{
public:
    bool Set(const Char* a_text, size_t a_length);
    int SPrintF(const Char* a_format, ...);
};

// The outfit an item belongs to, as extra data: its form ID.
class ExtraOutfitItem
{
public:
    virtual void Slot000();

    void* unk08;                    // 0x08
    void* unk10;                    // 0x10
    unsigned int formID;            // 0x18
};

class ExtraDataList
{
public:
    // src: PC_PDB_2019 0x14008b230
    ExtraOutfitItem* GetOutfitItem() const;
};

// src: PC_PDB_2019 0x140152c90 (TESForm::GetFormByNumericID)
extern TESForm* FUN_140152c90(unsigned int a_formId);

// Reference-count policy of BSTSmartPointer: the object carries the count itself.
class BSTSmartPointerIntrusiveRefCount {};

// A smart pointer whose pointee holds the reference count.
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pData;                       // 0x00
};

// What ForEachExtraList applies to every stack of the item.
class DisplayInventoryFunctor
{
public:
    BSStringT<char, -1, DynamicMemoryManagementPol> OutfitString;   // 0x00
    Actor* pActor;                                                  // 0x10
    int iFlags;                                                     // 0x18
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// An item in a container or an inventory.
class BGSInventoryItem
{
public:
    // One stack of the item.
    class Stack
    {
    public:
        void* unk00;                // 0x00
        void* unk08;                // 0x08
        Stack* pNext;               // 0x10
        ExtraDataList* pExtraList;  // 0x18
    };

    TESBoundObject* pObject;        // 0x00
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;   // 0x08

    template <class Functor>
    BSContainer::ForEachResult ForEachExtraList(Functor& arFunctor) const;
};

// src: PC_PDB_2019 0x1405147f0
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<DisplayInventoryFunctor>(DisplayInventoryFunctor& arFunctor) const
{
    const Stack* pStack = spStackData.pData;
    // Q14: a loop-carried end flag keeps the loop head-tested, as in the game's code.
    bool bDone = false;
    while (!bDone)
    {
        if (!pStack)
        {
            bDone = true;
            break;
        }
        ExtraOutfitItem* pOutfit = pStack->pExtraList->GetOutfitItem();
        arFunctor.OutfitString.Set(BSFixedString::QEmptyString().QString(), 0);
        if (pOutfit)
        {
            TESForm* pForm = FUN_140152c90(pOutfit->formID);
            if (pForm)
            {
                unsigned int formID = pForm->iFormID;
                arFunctor.OutfitString.SPrintF(" - Outfit '%s (%08X)'", pForm->GetFormEditorID(), formID);
            }
            else
            {
                arFunctor.OutfitString.SPrintF(" - Outfit 'MISSING (%08X)'", pOutfit->formID);
            }
        }
        pStack = pStack->pNext;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1405147f0

// @f4 0x140514b90
namespace f4m_140514b90 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_140514170(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_140514670(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_140514b90(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_140514170(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_140514670(manager, &pair);
        }
    }
}
}   // namespace f4m_140514b90

// @f4 0x140514c20
namespace f4m_140514c20 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_140514230(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_140514510(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_140514c20(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_140514230(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_140514510(manager, &pair);
        }
    }
}
}   // namespace f4m_140514c20
