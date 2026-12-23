// src/f4staging/f4blk_140b80000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <new>

// @f4 0x140b8e200
namespace f4m_140b8e200 {
// src: PC_PDB_2019 0x140b8e200 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x141b42900 (class BSFixedStringCS and QString); src: PDB 1.10.155 (its member)
class BSFixedStringCS
{
public:
    const char* QString() const;

    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019 (BSTArrayConstIterator and BSTArray's const begin() / end(), the shared map's names for other element types); src: PDB 1.10.155 (the member)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }

    const T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    bool empty() const { return size == 0; }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(empty() ? 0 : static_cast<const T*>(data)); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(empty() ? 0 : static_cast<const T*>(data) + size); }
};

namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value; the destructor releases an object value)
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                bool SetMember(void*, const char*, const Value&, bool);
                bool Invoke(void*, Value*, const char*, const Value*, unsigned __int64, bool);
                void ObjectRelease(Value*, void*);
            };

            enum ValueTypeControl
            {
                VTC_ConvertBit = 0x80,
                VTC_ManagedBit = 0x40,
                VTC_OrphanedBit = 0x20,
                VTC_TypeMask = 0x8f
            };

            enum ValueType
            {
                VT_Undefined = 0,
                VT_Number = 5,
                VT_DisplayObject = 10
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(double adValue) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = adValue; }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = VT_Undefined;
            }

            ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

            bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 auiArgCount)
            {
                return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiArgCount, IsDisplayObject());
            }

            bool Invoke(const char* apName, Value* apResult = 0)
            {
                return Invoke(apName, apResult, 0, 0);
            }

        protected:
            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }

        public:
            ObjectInterface* pObjectInterface;
            ValueType Type;
            union ValueUnion
            {
                double NValue;
                void* pData;
            } mValue;
            unsigned __int64 DataAux;
        };
    }
}

// src: PDB 1.10.155 (class PipboyValue and PipboyPrimitiveValue<T>: the value node and its typed payload)
class PipboyValue
{
public:
    virtual ~PipboyValue();

    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    virtual ~PipboyPrimitiveValue();

    T Value;
};

// src: PC_PDB_2019 0x1409fc280 (class PipboyObject and its member template GetPrimitiveMember<float>, the only member the code calls)
class PipboyObject
{
public:
    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arKey) const;
};

// src: PDB 1.10.155 (class PipboyInventoryData: the sorted item list and its inline lookup by index QItemDataEntryByIndex, which has no out-of-line copy in the game; the other members are gaps named by offset)
class PipboyInventoryData
{
public:
    const PipboyObject* QItemDataEntryByIndex(unsigned int auiIndex) const
    {
        unsigned int uiPosition = 0;
        for (BSTArrayConstIterator<PipboyObject*> it = SortedItems.begin(); it != SortedItems.end(); ++it)
        {
            if (uiPosition == auiIndex)
                return *it;
            ++uiPosition;
        }
        return 0;
    }

    unsigned char unknown000[0x150];
    BSTArray<PipboyObject*, BSTArrayHeapAllocator> SortedItems;
    unsigned char unknown168[0x30];
};

// src: PDB 1.10.155 (class PipboyDataManager: the inventory data group; the other members are gaps named by offset)
class PipboyDataManager
{
public:
    unsigned char unknown000[0x358];
    PipboyInventoryData InventoryData;
    unsigned char unknown4f0[0x858];
};

struct PipboyValueChangedEvent;

// src: PDB 1.10.155 (class BSTEventSink<T>: the event sink interface; only its virtual destructor is written)
template <class EventT>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

// src: PDB 1.10.155 (class PipboySubMenu: the menu's data and movie objects; its virtual functions are not written)
class PipboySubMenu : public BSTEventSink<PipboyValueChangedEvent>
{
public:
    Scaleform::GFx::Value& rDataObj;
    Scaleform::GFx::Value& rMenuObj;
};

class PipboyInventoryMenu : public PipboySubMenu
{
public:
    void UpdateSelectionData(int aSelectedIndex, Scaleform::GFx::Value& arItemInfoObj, Scaleform::GFx::Value& arPaperDollInfoObj, Scaleform::GFx::Value& arInventoryPage);

private:
    void PopulateItemcard(const PipboyObject* apItem, Scaleform::GFx::Value& arItemInfoObj);
    void PopulatePaperdollInfo(const PipboyObject* apItem, Scaleform::GFx::Value& arPaperDollInfoObj);
};

// .data globals of the game with no name in the shared map.
extern PipboyDataManager* DAT_1458d0af0;   // the Pip-Boy data manager
extern unsigned int DAT_145a6809c;         // the index into the selection array below
extern int DAT_143781470[];                // the remembered selection per index
extern BSFixedString DAT_145a693b8;        // the key of the item's float value read here
extern BSFixedStringCS DAT_145a681e8;      // the name of the member set on the data object

// src: PC_PDB_2019 0x140b8e200
void PipboyInventoryMenu::UpdateSelectionData(int aSelectedIndex, Scaleform::GFx::Value& arItemInfoObj, Scaleform::GFx::Value& arPaperDollInfoObj, Scaleform::GFx::Value& arInventoryPage)
{
    const PipboyObject* pSelected = DAT_1458d0af0->InventoryData.QItemDataEntryByIndex(aSelectedIndex);

    DAT_143781470[DAT_145a6809c] = aSelectedIndex;

    PopulateItemcard(pSelected, arItemInfoObj);
    PopulatePaperdollInfo(pSelected, arPaperDollInfoObj);

    if (pSelected)
    {
        const PipboyPrimitiveValue<float>* pValue = pSelected->GetPrimitiveMember<float>(DAT_145a693b8);
        if (pValue)
            rDataObj.SetMember(DAT_145a681e8.QString(), pValue->Value);
        else
            rDataObj.SetMember(DAT_145a681e8.QString(), 0.0);
    }

    arInventoryPage.Invoke("onListSelectionChangeCallback");
}
}   // namespace f4m_140b8e200

// @f4 0x140b8e4b0
namespace f4m_140b8e4b0 {
class BSFixedString;
class PipboyValue {
public:
    virtual ~PipboyValue();

private:
    unsigned char valueState[0x10];
};

class PipboyObject;

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T value;
};

class PipboyArray : public PipboyValue {
    const PipboyValue* const* values;

public:
    const PipboyValue* operator[](unsigned index) const { return values[index]; }
};

class PipboyObject : public PipboyValue {
public:
    template <class T>
    const T* GetMember(const BSFixedString& name) const;
    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& name) const;
};

template <class T>
class BSTArray : private BSTArrayHeapAllocator, private BSTArrayBase {
public:
    class const_iterator {
        const T* position;

    public:
        const_iterator() : position(nullptr) {}
        explicit const_iterator(const T* position) : position(position) {}
        bool operator!=(const const_iterator& rhs) const { return position != rhs.position; }
        const T& operator*() const { return *position; }
        void operator++() { ++position; }
    };

    const_iterator begin() const
    {
        if (!size)
            return const_iterator();
        return const_iterator(static_cast<const T*>(data));
    }
    const_iterator end() const
    {
        if (!size)
            return const_iterator();
        return const_iterator(static_cast<const T*>(data) + size);
    }
};

class PipboyInventoryData {
    unsigned char groupState[0x150];
    BSTArray<const PipboyObject*> items;

public:
    const PipboyObject* GetItemAt(int index) const
    {
        int current = 0;
        for (auto it = items.begin(); it != items.end(); ++it) {
            if (current == index)
                return *it;
            ++current;
        }
        return nullptr;
    }
};

class PipboyDataManager {
    unsigned char dataGroups[0x358];

public:
    PipboyInventoryData inventoryData;
};

extern "C" const PipboyDataManager* DAT_1458d0af0;
extern "C" unsigned DAT_145a6809c;
extern "C" const int DAT_143781470[];
extern "C" const BSFixedString DAT_145a69378;
extern "C" const BSFixedString DAT_145a69380;

class TESObjectREFR;

template <unsigned IndexBits, unsigned AgeShift>
class BSUntypedPointerHandle {
protected:
    unsigned handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();
};

class PlayerCharacter : public TESObjectREFR {};
extern "C" PlayerCharacter* DAT_145aa4388;

namespace InventoryInterface {
class Handle {
    unsigned handle;

public:
    explicit Handle(const unsigned& id);
    ~Handle();
};
}

extern "C" InventoryInterface::Handle* FUN_1401a34b0(InventoryInterface::Handle* handle, const unsigned& id);
inline InventoryInterface::Handle::Handle(const unsigned& id)
{
    FUN_1401a34b0(this, id);
}

class BGSInventoryInterface {
public:
    static bool IsValidHandle(const unsigned& handle);
};

class ExamineMenu {
public:
    static void ShowInspectMenu(ObjectRefHandle owner, const InventoryInterface::Handle& handle, unsigned stackIndex,
        bool crafting, bool transfer, bool fromPipboy);
};

class PipboyInventoryMenu {
public:
    bool ExamineCurrentItem(int itemIndex);
};

// src: PC_PDB_2019 0x140b8e4b0
bool PipboyInventoryMenu::ExamineCurrentItem(int itemIndex)
{
    if (itemIndex == -1)
        itemIndex = DAT_143781470[DAT_145a6809c];
    if (itemIndex >= 0) {
        const PipboyObject* item = DAT_1458d0af0->inventoryData.GetItemAt(itemIndex);
        const unsigned handle = item->GetPrimitiveMember<unsigned>(DAT_145a69378)->value;
        const PipboyArray* stacks = item->GetMember<PipboyArray>(DAT_145a69380);
        const unsigned stackIndex = static_cast<const PipboyPrimitiveValue<unsigned>*>((*stacks)[0])->value;
        if (BGSInventoryInterface::IsValidHandle(handle)) {
            InventoryInterface::Handle inventoryHandle(handle);
            ExamineMenu::ShowInspectMenu(DAT_145aa4388->GetHandle(), inventoryHandle, stackIndex, false, false, true);
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_140b8e4b0

// @f4 0x140b8e5e0
namespace f4m_140b8e5e0 {
// The engine's CRC-32.  src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

// The engine's pooled string handle.
class BSFixedString {
public:
    const char* pString;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b8e5e0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator and BSTArrayBase constructors and destructors.  src: f4decomp_symbols.json
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();

// A BSTArray<uint32_t> on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown140b8e5e0IDArray {
    Unknown140b8e5e0IDArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~Unknown140b8e5e0IDArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    void Add(const uint32_t& item)
    {
        Unknown140b8e5e0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            uint32_t* slot = static_cast<uint32_t*>(allocator.data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A value of the Pipboy data model.  src: PC_PDB_2019 PipboyValue
class PipboyValue {
public:
    virtual ~PipboyValue();

    uint32_t uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// src: PC_PDB_2019 PipboyPrimitiveValue<unsigned int>
class Unknown140b8e5e0UIntValue : public PipboyValue {
public:
    uint32_t Value;
};

// One slot of a member map: the name, the value and the next slot of the chain.
struct Unknown140b8e5e0Entry {
    const char* key;
    PipboyValue* value;
    Unknown140b8e5e0Entry* next;
};

// A position in the map, or nowhere.
struct Unknown140b8e5e0Iterator {
    explicit Unknown140b8e5e0Iterator(Unknown140b8e5e0Entry* entry) : entry(entry) {}

    Unknown140b8e5e0Entry* entry;
};

// A BSTHashMap<BSFixedString, PipboyValue*>.  src: PC_PDB_2019 (PipboyObject::MemberMap), modding community (BSTScatterTable layout)
struct Unknown140b8e5e0MemberMap {
    Unknown140b8e5e0Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool GetAt(const BSFixedString& key, PipboyValue*& value)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pString), 0);
        Unknown140b8e5e0Entry* found = nullptr;
        if (entries) {
            Unknown140b8e5e0Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key.pString) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Unknown140b8e5e0Iterator it(found);
        bool result = it.entry != nullptr;
        if (result) {
            value = it.entry->value;
        }
        return result;
    }

    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown140b8e5e0Entry* sentinel;
    void* unk20;
    Unknown140b8e5e0Entry* entries;
};

// src: PC_PDB_2019 PipboyObject
class PipboyObject : public PipboyValue {
public:
    template <class T>
    T* GetMember(const BSFixedString& arName)
    {
        PipboyValue* value = nullptr;
        MemberMap.GetAt(arName, value);
        return static_cast<T*>(value);
    }

    Unknown140b8e5e0MemberMap MemberMap;
};

// src: PC_PDB_2019 PipboyArray
class PipboyArray : public PipboyValue {
public:
    uint32_t GetSize() const;

    PipboyValue** Data() const { return static_cast<PipboyValue**>(Elements.allocator.data); }

    struct ElementArray {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
    } Elements;
};

// A position in the sorted items.
class Unknown140b8e5e0ItemIterator {
public:
    explicit Unknown140b8e5e0ItemIterator(PipboyObject** item) : item(item) {}
    PipboyObject*& operator*() const { return *item; }
    Unknown140b8e5e0ItemIterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140b8e5e0ItemIterator& other) const { return item != other.item; }

    PipboyObject** item;
};

// A BSTArray<PipboyObject*>.  src: PC_PDB_2019 (PipboyInventoryData::SortedItems)
class Unknown140b8e5e0ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    PipboyObject* GetItem(int aiIndex)
    {
        uint32_t uiIndex = 0;
        for (auto it = begin(); it != end(); ++it) {
            if (uiIndex == aiIndex) {
                return *it;
            }
            ++uiIndex;
        }
        return nullptr;
    }

    Unknown140b8e5e0ItemIterator begin() const    {
        PipboyObject** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<PipboyObject**>(data);
        }
        return Unknown140b8e5e0ItemIterator(first);
    }
    Unknown140b8e5e0ItemIterator end() const
    {
        PipboyObject** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<PipboyObject**>(data) + size;
        }
        return Unknown140b8e5e0ItemIterator(last);
    }
};

// The Pipboy's data model; the inventory's sorted items lie at 0x4a8.  src: PC_PDB_2019 (PipboyDataManager, PipboyInventoryData::SortedItems)
struct Unknown140b8e5e0DataManager {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    Unknown140b8e5e0ItemArray SortedItems;
};

extern Unknown140b8e5e0DataManager* DAT_1458d0af0;

// The keys of an inventory entry's handle id and stack ids.
extern BSFixedString DAT_145a69378;
extern BSFixedString DAT_145a69380;

// src: PC_PDB_2019 TESForm
class TESBoundObject {
public:
    virtual ~TESBoundObject();

    uint64_t unk08;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
};

// src: PC_PDB_2019 BGSInventoryItem
class BGSInventoryItem {
public:
    // src: PC_PDB_2019 BGSInventoryItem::Stack
    class Stack {
    public:
        virtual ~Stack();

        uint32_t refCount;
        Stack* spNextStack;
        void* spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    const Stack* GetStackAt(uint32_t auiIndex) const;

    TESBoundObject* pObject;
    Stack* spStackData;
};

// src: f4decomp_symbols.json (BGSInventoryInterface::RequestInventoryItem)
class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const uint32_t& arHandleID) const;
};

extern BGSInventoryInterface* DAT_1458d4980;

// src: PC_PDB_2019 PipboyInventoryMenu
class PipboyInventoryMenu {
public:
    virtual ~PipboyInventoryMenu();

    // PipboyInventoryMenu::DropItem.  src: PC_PDB_2019 0x140b8f370
    static void FUN_140b8f370(uint32_t auiHandleID, Unknown140b8e5e0IDArray& arStackIDs, uint32_t auiCount);
    void UpdateItem3D(int aiSelectedIndex);
    void DropCurrentItem(int aiSelectedIndex, uint32_t auiCount);

    uint64_t unk08;
    uint64_t unk10;
};

// Drops auiCount of the selected inventory entry, from all of its stacks, and updates the shown model when the
// entry is gone or a single weapon is left.
// src: PC_PDB_2019 0x140b8e5e0
void PipboyInventoryMenu::DropCurrentItem(int aiSelectedIndex, uint32_t auiCount)
{
    PipboyObject* pItem = DAT_1458d0af0->SortedItems.GetItem(aiSelectedIndex);
    uint32_t handleID = pItem->GetMember<Unknown140b8e5e0UIntValue>(DAT_145a69378)->Value;
    PipboyArray* pStacks = pItem->GetMember<PipboyArray>(DAT_145a69380);
    const BGSInventoryItem* pInvItem = DAT_1458d4980->RequestInventoryItem(handleID);
    uint32_t uiTotal = 0;
    Unknown140b8e5e0IDArray stackIDs;
    for (uint32_t i = 0; i < pStacks->GetSize(); ++i) {
        uint32_t uiStackID = static_cast<Unknown140b8e5e0UIntValue*>(pStacks->Data()[i])->Value;
        const BGSInventoryItem::Stack* pStack = pInvItem->GetStackAt(uiStackID);
        if (pStack) {
            uiTotal += pStack->uiCount;
            stackIDs.Add(uiStackID);
        }
    }
    FUN_140b8f370(handleID, stackIDs, auiCount);
    uint32_t uiRemaining = uiTotal - auiCount;
    if (uiRemaining == 0 || (pInvItem->pObject && pInvItem->pObject->formType == 0x2c && uiRemaining == 1)) {
        UpdateItem3D(aiSelectedIndex);
    }
}
}   // namespace f4m_140b8e5e0

// @f4 0x140b8e890
namespace f4m_140b8e890 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420d05e0(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420a8060(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool FUN_1420b1d20(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool FUN_1420a5b50(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c30(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c80(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->FUN_1420b9c30(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->FUN_1420b9c80(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->FUN_1420d05e0(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->FUN_1420b1d20(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->FUN_1420a5b50(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->FUN_1420a8060(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    // BSFixedStringCS::QString  // src: modding community (Buffout 4 PDB)
    const char* FUN_141b42900() const;

    void* data;
};

// The name of the filter member.  src: reasoned
extern BSFixedStringCS DAT_145a680d0;
// The inventory page shown.  src: reasoned
extern uint32_t DAT_145a6809c;
// The item filter of each inventory page.  src: reasoned
extern const int32_t DAT_142d22640[];

// The Pipboy inventory page.  src: RTTI
class PipboyInventoryMenu {
public:
    // PipboyInventoryMenu::UpdatePageFilter  // src: modding community (Buffout 4 PDB)
    void UpdatePageFilter();

    uint8_t pad000[0x8];  // src: reasoned (the data object pointer is at +0x8)
    Scaleform::GFx::Value* dataObj;
};

// Gives the movie the item filter of the page shown.
void PipboyInventoryMenu::UpdatePageFilter()
{
    Scaleform::GFx::Value filter(DAT_142d22640[DAT_145a6809c]);
    dataObj->SetMember(DAT_145a680d0.FUN_141b42900(), filter);
}
}   // namespace f4m_140b8e890

// @f4 0x140b8e9e0
namespace f4m_140b8e9e0 {
// Refills the Pip-Boy inventory's stored-selection array with the saved index of every tab.

namespace Scaleform {
    namespace GFx {
        // src: PC_PDB_2019
        class Value {
        public:
            // src: PC_PDB_2019
            class ObjectInterface {
            public:
                // src: PC_PDB_2019 0x1420a8060
                bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
                // src: PC_PDB_2019 0x1420c74f0
                bool RemoveElements(void* data, uint32_t index, int32_t count);
                // src: PC_PDB_2019 0x1420ce690
                bool SetArraySize(void* data, uint32_t size);
                // src: PC_PDB_2019 0x1420cfb60
                bool SetElement(void* data, uint32_t index, const Value& value);
                // src: PC_PDB_2019 0x1420b9c80
                void ObjectRelease(Value* value, void* data);
            };

            enum {
                kInt = 3,
                kManagedBit = 0x40,
                kTypeMask = 0x8F,
                kDisplayObject = 10
            };

            Value() : objectInterface(0), type(0) {}
            Value(int32_t number) : objectInterface(0), type(kInt) { value.int32 = number; }
            ~Value()
            {
                if (IsManaged()) {
                    objectInterface->ObjectRelease(this, value.data);
                    objectInterface = 0;
                }
                type = 0;
            }

            bool IsManaged() const { return (type & kManagedBit) != 0; }
            bool IsDisplayObject() const { return (type & kTypeMask) == kDisplayObject; }
            bool GetMember(const char* name, Value* member) const
            {
                return objectInterface->GetMember(value.data, name, member, IsDisplayObject());
            }
            bool RemoveElements(uint32_t index, int32_t count = -1)
            {
                return objectInterface->RemoveElements(value.data, index, count);
            }
            bool SetArraySize(uint32_t size) { return objectInterface->SetArraySize(value.data, size); }
            bool SetElement(uint32_t index, const Value& element)
            {
                return objectInterface->SetElement(value.data, index, element);
            }

            ObjectInterface* objectInterface;
            uint32_t type;
            union {
                double number;
                int32_t int32;
                uint32_t uint32;
                bool boolean;
                void* data;
            } value;
            uint64_t dataAux;
        };
    }
}

// A case-sensitive pooled string.  src: PC_PDB_2019
class BSFixedStringCS {
public:
    // src: PC_PDB_2019 0x141b42900
    const char* QString() const;

    const char* data;
};

// The name of the stored-selection array member.
extern BSFixedStringCS DAT_145a680d8;
// The saved list position of each inventory tab.
extern int32_t DAT_143781470[7];

// src: PC_PDB_2019
class PipboyInventoryMenu {
public:
    void UpdateStoredSelections();

    uint64_t unk00;
    Scaleform::GFx::Value* dataObj;
};

// src: PC_PDB_2019 0x140b8e9e0
void PipboyInventoryMenu::UpdateStoredSelections()
{
    Scaleform::GFx::Value selections;
    dataObj->GetMember(DAT_145a680d8.QString(), &selections);
    selections.RemoveElements(0);
    selections.SetArraySize(7);
    for (uint32_t i = 0; i < 7; ++i) {
        selections.SetElement(i, Scaleform::GFx::Value(DAT_143781470[i]));
    }
}
}   // namespace f4m_140b8e9e0

// @f4 0x140b8eb40
namespace f4m_140b8eb40 {
// src: PC_PDB_2019 0x140b8eb40

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class BSFixedStringCS
{
public:
    const char* QString() const;
    void* pData;
};

namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            enum ValueType { VT_Undefined = 0, VT_Int = 3 };

            class ObjectInterface
            {
            public:
                bool SetMember(void* apData, const char* apName, const Value& arValue, bool abIsDObj);
                bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs,
                    unsigned __int64 auiNumArgs, bool abIsDObj);
                void ObjectRelease(Value* apValue, void* apData);
            };

            Value(int aiValue) : pObjectInterface(0), Type(VT_Int) { mValue.iValue = aiValue; }
            Value(const Value& arOther);
            ~Value()
            {
                if (static_cast<bool>((Type >> 6) & 1)) {
                    pObjectInterface->ObjectRelease(this, mValue.pData);
                    pObjectInterface = 0;
                }
                Type = VT_Undefined;
            }

            bool IsDisplayObject() const { return (Type & 0x8f) == 0x0a; }
            bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }
            bool Invoke(const char* apName, const Value* apArgs, unsigned __int64 auiNumArgs)
            {
                return pObjectInterface->Invoke(mValue.pData, 0, apName, apArgs, auiNumArgs, IsDisplayObject());
            }

            ObjectInterface* pObjectInterface;
            unsigned int Type;
            union {
                int iValue;
                unsigned int uiValue;
                void* pData;
            } mValue;
            unsigned __int64 DataAux;
        };
    }
}

class PipboyValue
{
public:
    unsigned int GetId() const;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    char pad00[0x18];
    T Value;   // +0x18
};

struct PipboyMemberMap
{
    struct Entry
    {
        BSFixedString Key;
        PipboyValue* pValue;
        Entry* pNext;
    };

    Entry* Find(const BSFixedString& arName, unsigned int auiHash) const
    {
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arName.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    void GetAt(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        Entry* pEntry = Find(arName, uiHash);
        if (pEntry) {
            arpValue = pEntry->pValue;
        }
    }

    char pad00[0x0c];
    unsigned int uiCapacity;   // +0x0c
    char pad10[0x8];
    Entry* pSentinel;          // +0x18
    char pad20[0x8];
    Entry* pEntries;           // +0x28
};

class PipboyObject : public PipboyValue
{
public:
    void GetMember(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        Members.GetAt(arName, arpValue);
    }

    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName) const
    {
        PipboyValue* pValue = 0;
        GetMember(arName, pValue);
        return static_cast<const PipboyPrimitiveValue<T>*>(pValue);
    }

    char pad00[0x18];
    PipboyMemberMap Members;   // +0x18
};

template <class T>
class PipboyArrayElements
{
public:
    struct iterator
    {
        iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        T& operator*() const { return *pItem; }
        T* pItem;
    };
    iterator begin() const { T* p = 0; if (uiSize) p = pData; return iterator(p); }
    iterator end() const { return iterator(!uiSize ? 0 : pData + uiSize); }

    T* pData;
    unsigned int uiCapacity;
    unsigned int uiPad0c;
    unsigned int uiSize;
};

class PipboyInventoryData
{
public:
    unsigned int GetIndexFromObjectID(unsigned int auiID) const;
};

class PipboyDataManager
{
public:
    static PipboyDataManager* pinstanceS;

    char pad000[0x358];
    PipboyInventoryData InventoryData;          // +0x358
    char pad359[0x440 - 0x359];
    PipboyObject* pInventoryObject;             // +0x440
    char pad448[0x4a8 - 0x448];
    PipboyArrayElements<PipboyValue*> InventoryItems;   // +0x4a8
};

extern "C" PipboyDataManager* DAT_1458d0af0;
extern "C" unsigned int DAT_143781470[];   // StoredSelections
extern "C" unsigned int DAT_145a6809c;     // CurrFilterIndex
extern "C" BSFixedString DAT_145a694c8;    // sort-field member name
extern "C" BSFixedStringCS DAT_145a680e0;  // sort-field property name

class PipboySubMenu
{
public:
    void* pVtbl;
    Scaleform::GFx::Value* pMenuObj;   // +0x08
};

class PipboyInventoryMenu : public PipboySubMenu
{
public:
    static void SortItems(unsigned int auiFilter);
    void ToggleNextValidSort(Scaleform::GFx::Value aInvPage);
};

void PipboyInventoryMenu::ToggleNextValidSort(Scaleform::GFx::Value aInvPage)
{
    unsigned int uiSelection = DAT_143781470[DAT_145a6809c];
    PipboyValue* pSelected = 0;
    unsigned int uiIndex = 0;
    const PipboyArrayElements<PipboyValue*>& kItems = DAT_1458d0af0->InventoryItems;
    for (PipboyArrayElements<PipboyValue*>::iterator kIter = kItems.begin(); kIter != kItems.end(); ++uiIndex, ++kIter) {
        if (uiIndex == uiSelection) {
            pSelected = *kIter;
            break;
        }
    }
    unsigned int uiSelectedID;
    if (pSelected)
        uiSelectedID = pSelected->GetId();
    else
        uiSelectedID = 0xFFFFFFFF;

    SortItems(DAT_145a6809c);

    const PipboyObject* pInventory = DAT_1458d0af0->pInventoryObject;
    Scaleform::GFx::Value* pMenuObj = this->pMenuObj;
    {
        Scaleform::GFx::Value kSort(pInventory->GetPrimitiveMember<int>(DAT_145a694c8)->Value);
        pMenuObj->SetMember(DAT_145a680e0.QString(), kSort);
    }

    unsigned int uiNewIndex = DAT_1458d0af0->InventoryData.GetIndexFromObjectID(uiSelectedID);
    Scaleform::GFx::Value kArg(uiNewIndex != 0xFFFFFFFF ? static_cast<int>(uiNewIndex) : -1);
    aInvPage.Invoke("onSortComplete", &kArg, 1);
}
}   // namespace f4m_140b8eb40

// @f4 0x140b8eda0
namespace f4m_140b8eda0 {
// src: PC_PDB_2019 0x140b8eda0

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class BSFixedStringCS
{
public:
    const char* QString() const;
    void* pData;
};

namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            enum ValueType { VT_Undefined = 0, VT_Int = 3 };

            class ObjectInterface
            {
            public:
                bool SetMember(void* apData, const char* apName, const Value& arValue, bool abIsDObj);
                bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs,
                    unsigned __int64 auiNumArgs, bool abIsDObj);
                void ObjectRelease(Value* apValue, void* apData);
            };

            Value(int aiValue) : pObjectInterface(0), Type(VT_Int) { mValue.iValue = aiValue; }
            Value(const Value& arOther);
            ~Value()
            {
                if (static_cast<bool>((Type >> 6) & 1)) {
                    pObjectInterface->ObjectRelease(this, mValue.pData);
                    pObjectInterface = 0;
                }
                Type = VT_Undefined;
            }

            bool IsDisplayObject() const { return (Type & 0x8f) == 0x0a; }
            bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }
            bool Invoke(const char* apName, const Value* apArgs, unsigned __int64 auiNumArgs)
            {
                return pObjectInterface->Invoke(mValue.pData, 0, apName, apArgs, auiNumArgs, IsDisplayObject());
            }

            ObjectInterface* pObjectInterface;
            unsigned int Type;
            union {
                int iValue;
                unsigned int uiValue;
                void* pData;
            } mValue;
            unsigned __int64 DataAux;
        };
    }
}

class PipboyValue
{
public:
    unsigned int GetId() const;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    char pad00[0x18];
    T Value;   // +0x18
};

struct PipboyMemberMap
{
    struct Entry
    {
        BSFixedString Key;
        PipboyValue* pValue;
        Entry* pNext;
    };

    Entry* Find(const BSFixedString& arName, unsigned int auiHash) const
    {
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arName.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    void GetAt(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        Entry* pEntry = Find(arName, uiHash);
        if (pEntry) {
            arpValue = pEntry->pValue;
        }
    }

    char pad00[0x0c];
    unsigned int uiCapacity;   // +0x0c
    char pad10[0x8];
    Entry* pSentinel;          // +0x18
    char pad20[0x8];
    Entry* pEntries;           // +0x28
};

class PipboyObject : public PipboyValue
{
public:
    void GetMember(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        Members.GetAt(arName, arpValue);
    }

    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName) const
    {
        PipboyValue* pValue = 0;
        GetMember(arName, pValue);
        return static_cast<const PipboyPrimitiveValue<T>*>(pValue);
    }

    char pad00[0x18];
    PipboyMemberMap Members;   // +0x18
};

template <class T>
class PipboyArrayElements
{
public:
    struct iterator
    {
        iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        T& operator*() const { return *pItem; }
        T* pItem;
    };
    iterator begin() const { T* p = 0; if (uiSize) p = pData; return iterator(p); }
    iterator end() const { return iterator(!uiSize ? 0 : pData + uiSize); }

    T* pData;
    unsigned int uiCapacity;
    unsigned int uiPad0c;
    unsigned int uiSize;
};

class PipboyInventoryData
{
public:
    enum SORT_ON_FIELD {};
    void SortItems(SORT_ON_FIELD aeField);
};

class PipboyDataManager
{
public:
    static PipboyDataManager* pinstanceS;

    char pad000[0x358];
    PipboyInventoryData InventoryData;          // +0x358
    char pad359[0x440 - 0x359];
    PipboyObject* pInventoryObject;             // +0x440
    char pad448[0x4a8 - 0x448];
    PipboyArrayElements<PipboyValue*> InventoryItems;   // +0x4a8
};

extern "C" PipboyDataManager* DAT_1458d0af0;
extern "C" PipboyInventoryData::SORT_ON_FIELD DAT_145a68080[];   // StoredSortMethods
extern "C" unsigned int DAT_145a6809c;     // CurrFilterIndex
extern "C" BSFixedString DAT_145a694c8;    // sort-field member name
extern "C" BSFixedStringCS DAT_145a680e0;  // sort-field property name

class PipboySubMenu
{
public:
    void* pVtbl;
    Scaleform::GFx::Value* pMenuObj;   // +0x08
};

class PipboyInventoryMenu : public PipboySubMenu
{
public:
    void SetItemSortingForTab();
};

void PipboyInventoryMenu::SetItemSortingForTab()
{
    DAT_1458d0af0->InventoryData.SortItems(DAT_145a68080[DAT_145a6809c]);

    const PipboyObject* pInventory = DAT_1458d0af0->pInventoryObject;
    Scaleform::GFx::Value* pMenuObj = this->pMenuObj;
    Scaleform::GFx::Value kSort(pInventory->GetPrimitiveMember<int>(DAT_145a694c8)->Value);
    pMenuObj->SetMember(DAT_145a680e0.QString(), kSort);
}
}   // namespace f4m_140b8eda0
