// src/f4staging/f4blk_141030000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>
#include <intrin.h>
#include <string.h>

// @f4 0x14103d030
namespace f4m_14103d030 {
struct Record
{
    uint8_t unknown000[0x20];
};

void FUN_141b11260(void* object, void* source, Record* record, uint32_t size);

void FUN_14103d030(void* object, void* source)
{
    Record record;
    FUN_141b11260(object, source, &record, sizeof(record));
}
}   // namespace f4m_14103d030

// @f4 0x14103d050
namespace f4m_14103d050 {
template <class T>
class BSScrapArray {
public:
    void* m_allocator;
    T* m_data;
    unsigned int m_pad10;
    unsigned int m_allocSize;
    unsigned int m_size;
    unsigned int m_pad1c;

    const T* begin() const { const T* p = 0; if (m_size) p = m_data; return p; }
    const T* end() const { const T* p = 0; if (m_size) p = m_data + m_size; return p; }
};

class Actor {
public:
    float GetDamagePerSecond(Actor* apTarget);
};

class CombatActor {
public:
    int m_pad0;
    float m_fDPS;
    float m_fStrength;
    unsigned int m_flags;

    void SetFlag(unsigned int flag, bool set) {
        if (set) m_flags |= flag;
        else m_flags &= ~flag;
    }
};

struct CombatStrengthActorData {
    CombatActor* pCombatActor;
    Actor* pActor;
    float fHealth;

    bool UpdateCombatStrength(const BSScrapArray<CombatStrengthActorData>& arTargetArray, float afTotalHealth, bool abQueueUpdate) const;
};

// src: PC_PDB_2019 0x14103d050
bool CombatStrengthActorData::UpdateCombatStrength(const BSScrapArray<CombatStrengthActorData>& arTargetArray, float afTotalHealth, bool abQueueUpdate) const
{
    pCombatActor->SetFlag(1, abQueueUpdate && !(pCombatActor->m_fDPS < 0.0f));

    if ((pCombatActor->m_flags & 1) == 0) {
        pCombatActor->m_fDPS = 0.0f;
        const CombatStrengthActorData* it = arTargetArray.begin();
        const CombatStrengthActorData* end = arTargetArray.end();
        for (; it != end; ++it) {
            float fDamage = pActor->GetDamagePerSecond(it->pActor) * it->fHealth;
            pCombatActor->m_fDPS += fDamage;
        }
        pCombatActor->m_fDPS /= afTotalHealth;
        pCombatActor->m_fStrength = pCombatActor->m_fDPS * fHealth;
    }

    return (pCombatActor->m_flags & 1) != 0;
}
}   // namespace f4m_14103d050

// @f4 0x14103d260
namespace f4m_14103d260 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary600_14103d260(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x600) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x600);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_14103d260

// @f4 0x14103d2d0
namespace f4m_14103d2d0 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair FUN_14103d2d0();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::FUN_14103d2d0() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_14103d2d0

// @f4 0x14103d5e0
namespace f4m_14103d5e0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14103d5e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14103d5e0

// @f4 0x14103d630
namespace f4m_14103d630 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14103d630 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14103d630 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14103d630* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry14103d630* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_14103d630(void* context, Entry14103d630** item)
{
    EntryManager14103d630* manager = DAT_1458cd0a0;
    Entry14103d630* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14103d630

// @f4 0x14103d680
namespace f4m_14103d680 {
uint64_t FUN_141b10fd0(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_141b10d00(uint64_t);
uint64_t FUN_141b10d50(uint64_t, uint64_t, uint32_t, uint32_t);

extern uint32_t DAT_1437b8830;
extern unsigned char DAT_142c4a948[];
extern float DAT_14371cc40;

uint64_t FUN_14103d680(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = DAT_1437b8830;
    FUN_141b10fd0(arg1, arg2, arg3, arg4);
    FUN_141b10d00(arg1 + 0x10);
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c4a948);
    localState1.value2 = arg1;
    FUN_141b10d50(arg1 + 0x10, reinterpret_cast<uintptr_t>(&localState1), value1, 8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 0;
    const float value8 = DAT_14371cc40;
    *reinterpret_cast<float*>(arg1 + 0x1c) = value8;
    const float value10 = DAT_14371cc40;
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = 0;
    *reinterpret_cast<uint16_t*>(arg1 + 0x28) = static_cast<uint16_t>(0);
    *reinterpret_cast<float*>(arg1 + 0x20) = value10;
    return arg1;
}
}   // namespace f4m_14103d680

// @f4 0x14103d780
namespace f4m_14103d780 {
extern const float DAT_143722b80; // src: equipment score threshold factor.

// src: PC_PDB_2019 CombatEquipment item array element type.
template <class T>
class NiPointer
{
public:
    NiPointer(T* object);
    ~NiPointer();

private:
    T* m_pObject;
};

// src: PC_PDB_2019 CombatEquipment item array type.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U>
    uint32_t Add(const U& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this),
                                          Allocator::capacity, sizeof(T));
        if (index != UINT32_MAX)
            new (static_cast<T*>(Allocator::data) + index) T(item);
        return index;
    }
};

class BGSEquipSlot;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class TESForm;
class TBO_InstanceData;

// src: PC_PDB_2019 CombatInventoryItem base.
class CombatFormObject : public NiRefObject
{
public:
    virtual uint32_t GetClassType() const; // src: combat object class type registry.
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

// src: PC_PDB_2019 CombatInventoryItem item type and object instance constructor.
class BGSObjectInstance
{
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

// src: PC_PDB_2019 CombatInventoryItem slot type.
class CombatInventoryItemSlot
{
public:
    const BGSEquipSlot* equipSlot; // src: combat inventory looks up slots by equipment slot.
    uint16_t usSlots; // src: mask of occupied equipment slots.

    uint16_t GetSlotMask() const { return usSlots; } // src: returns the occupied slots.
};

// src: PC_PDB_2019 CombatInventoryItem flags type.
template <class T>
class CombatFlagsT
{
public:
    bool HasAny(T flags) const { return (value & flags) != 0; } // src: tests a group of combat flags.

private:
    T value;
};

// src: PC_PDB_2019 CombatEquipment parameter type and item layout.
class CombatInventoryItem : public CombatFormObject
{
public:
    virtual uint32_t GetType() const; // src: CombatEquipment::GetItemType.
    virtual float GetMaxRange() const; // src: used to limit the equipment maximum range.
    virtual float GetOptimalRange() const; // src: used to limit the equipment optimal range.

    const CombatInventoryItemSlot& GetSlot() const { return Slot; } // src: returns the item slot.

    BGSObjectInstance Item;
    float fScore;
    CombatFlagsT<int> Flags;
    CombatInventoryItemSlot Slot;
};

// src: PC_PDB_2019 CombatEquipment layout.
class CombatEquipment
{
public:
    bool AddItem(CombatInventoryItem* apItem);

private:
    BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> ItemArray;
    float fEquipmentScore;
    float fEquipmentMaxRange;
    float fEquipmentOptimalRange;
    float fEquipmentMinimumRange;
    uint16_t usUsedSlots;
};

// src: PC_PDB_2019 0x14103d780
bool CombatEquipment::AddItem(CombatInventoryItem* apItem)
{
    const CombatInventoryItem& item = *apItem;
    const uint16_t itemSlots = item.GetSlot().GetSlotMask();
    if (!(itemSlots & usUsedSlots))
    {
        usUsedSlots |= itemSlots;
        ItemArray.Add(apItem);
        if (!item.Flags.HasAny(0xF) && !(apItem->fScore <= fEquipmentScore * DAT_143722b80))
        {
            float fMaxRange = item.GetMaxRange();
            if (fMaxRange >= fEquipmentMinimumRange)
            {
                    fEquipmentScore += item.fScore;
                if (fMaxRange > 0.0f)
                {
                    fEquipmentMaxRange = !(fEquipmentMaxRange >= fMaxRange) ? fEquipmentMaxRange : fMaxRange;
                    float fOptimalRange = item.GetOptimalRange();
                    fEquipmentOptimalRange =
                        !(fEquipmentOptimalRange >= fOptimalRange) ? fEquipmentOptimalRange : fOptimalRange;
                }
            }
        }
        return true;
    }
    return false;
}


// src: acquires a reference when a smart pointer is constructed from an item.
template <class T>
inline NiPointer<T>::NiPointer(T* object) : m_pObject(object)
{
    // Q14: An empty reference has a zero address.
    if (reinterpret_cast<uintptr_t>(m_pObject) > 0)
        m_pObject->IncRefCount();
}
}   // namespace f4m_14103d780

// @f4 0x14103d880
namespace f4m_14103d880 {
class CombatInventoryItem : public NiRefObject
{
public:
    uint64_t itemFields[4];
    uint16_t usSlots;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator
    {
        iterator(T* apPtr = 0) : pCurrent(apPtr) {}
        iterator(BSTArray* apArray, uint32_t auiIndex)
        {
            if (auiIndex == 0)
            {
                pCurrent = 0;
            }
            else
            {
                pCurrent = apArray->QData() + auiIndex;
            }
        }
        ~iterator() {}

        bool IsValid() const { return true; }
        T& operator*() const { return *pCurrent; }
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        iterator& operator++() { ++pCurrent; return *this; }

        T* pCurrent;
    };

    T* QData() { return static_cast<T*>(this->data); }

    T* begin()
    {
        if (this->size == 0)
            return 0;
        return QData();
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    T* erase(const iterator& aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pCurrent - QData());
        Remove(uiIndex, 1);
        if (this->size == 0)
            return 0;
        return QData() + uiIndex;
    }
};

class CombatEquipment
{
public:
    BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> ItemArray;
    float fEquipmentScore;
    float fEquipmentMaxRange;
    float fEquipmentOptimalRange;
    float fEquipmentMinimumRange;
    uint16_t usUsedSlots;

    void RemoveItems(unsigned short ausSlots);
};

// src: PC_PDB_2019 0x14103d880
void CombatEquipment::RemoveItems(unsigned short ausSlots)
{
    if ((usUsedSlots & ausSlots) == 0)
    {
        return;
    }

    for (BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::iterator it = ItemArray.begin();
         it.IsValid() && it != BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::iterator(&ItemArray, ItemArray.size); )
    {
        CombatInventoryItem* pItem = (*it).m_pObject;
        if ((pItem->usSlots & ausSlots) != 0)
        {
            usUsedSlots &= ~pItem->usSlots;
            it = ItemArray.erase(it);
        }
        else
        {
            ++it;
        }
    }
}
}   // namespace f4m_14103d880

// @f4 0x14103d950
namespace f4m_14103d950 {
class TESForm;
class TBO_InstanceData;

// src: modding community, stored pointer in a NiPointer.
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PC_PDB_2019, return type of BSTArray::begin() const.
template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* first) : element(first) {}

    const T& operator*() const { return *element; }
    bool operator!=(const BSTArrayConstIterator& other) const { return element != other.element; }
    BSTArrayConstIterator& operator++()
    {
        ++element;
        return *this;
    }

private:
    const T* element; // src: reasoned name, element at the current iterator position.
};

// src: PC_PDB_2019, ItemArray type in CombatEquipment.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(this->data));
    }

    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(this->data) + size);
    }
};

// src: modding community, form and instance data of an inventory object.
class BGSObjectInstance {
    TESForm* form;
    TBO_InstanceData* instanceData;
};

// src: PC_PDB_2019, CombatInventoryItem base. Reference-counted by NiPointer.
class CombatFormObject : public NiRefObject {};

// src: PC_PDB_2019, CombatInventoryItem::Flags type.
template <class T>
class CombatFlagsT {
    T flags; // src: reasoned name, underlying flag bits.
};

// src: PC_PDB_2019, CombatInventoryItem::Slot type.
class CombatInventoryItemSlot {
public:
    uint64_t slotData; // src: reasoned name, Slots value returned by GetSlots.
    unsigned short slotMask; // src: reasoned name, bits tested against the requested slots.
};

// src: PC_PDB_2019, CombatInventoryItem layout.
class CombatInventoryItem : public CombatFormObject {
public:
    BGSObjectInstance Item;
    float fScore;
    CombatFlagsT<int> Flags;
    CombatInventoryItemSlot Slot;
};

// src: PC_PDB_2019, CombatEquipment layout.
class CombatEquipment {
public:
    CombatInventoryItem* GetItem(unsigned short ausSlots) const;

private:
    BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> ItemArray;
    float fEquipmentScore;
    float fEquipmentMaxRange;
    float fEquipmentOptimalRange;
    float fEquipmentMinimumRange;
    unsigned short usUsedSlots;
};

// src: PC_PDB_2019 0x14103d950
CombatInventoryItem* CombatEquipment::GetItem(unsigned short ausSlots) const
{
    CombatInventoryItem* result = nullptr;
    if (usUsedSlots & ausSlots) {
        auto item = ItemArray.begin();
        const auto end = ItemArray.end();
        if (item != end) {
            do {
                CombatInventoryItem* inventoryItem = *item;
                if (inventoryItem->Slot.slotMask & ausSlots) {
                    result = inventoryItem;
                    break;
                }
                ++item;
            } while (item != end);
        }
    }
    return result;
}
}   // namespace f4m_14103d950

// @f4 0x14103d9a0
namespace f4m_14103d9a0 {
class CombatInventoryItem {
public:
    enum TYPE { TYPE_NONE };
    char unknown00[0x24];
    int flags;
    char unknown28[8];
    unsigned short slots;
};

template<class T> struct NiPointer { T* ptr; };
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const {
        if (!size) return 0;
        return static_cast<const T*>(data);
    }
    const T* end() const {
        if (!size) return 0;
        return static_cast<const T*>(data) + size;
    }
};

class CombatEquipment {
public:
    BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> ItemArray;
    float fEquipmentScore, fEquipmentMaxRange, fEquipmentOptimalRange, fEquipmentMinimumRange;
    unsigned short usUsedSlots;
    CombatInventoryItem::TYPE GetItemType(unsigned short ausSlots) const;
};

// src: PC_PDB_2019 0x14103d9a0
CombatInventoryItem::TYPE CombatEquipment::GetItemType(unsigned short ausSlots) const {
    CombatInventoryItem* found = 0;
    if (usUsedSlots & ausSlots) {
        for (const auto& item : ItemArray) {
            if (item.ptr->slots & ausSlots) {
                found = item.ptr;
                break;
            }
        }
    }
    return found ? static_cast<CombatInventoryItem::TYPE>((found->flags >> 4) & 15) : CombatInventoryItem::TYPE_NONE;
}
}   // namespace f4m_14103d9a0

// @f4 0x14103da00
namespace f4m_14103da00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    int32_t m10;
    uint8_t pad14[0x4];
    int m18;
    float m1c;
    float m20;
    int m24;
    uint16_t m28;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    virtual void vf0() throw();
    virtual void vf1();
    int m8;
};

extern float DAT_14371cc40;

void FUN_14103da00(Object* apArg1)
{
    Object2* value8 = (Object2*)apArg1->m0;
    if (0 != apArg1->m0)
    {
        Object2* value7 = (Object2*)apArg1->m0;
        if (apArg1->m10)
        {
            Object2* cur;
            cur = (Object2*)(apArg1->m0);
            unsigned __int64 cur2 = (unsigned int)((&apArg1->m10)[0]);
            do
            {
                if (cur->m0 != 0)
                {
                    Object3* value5 = (&cur->m0)[0];
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (0 == count0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object2*)(0x8 + (uint8_t*)cur);
                cur2 = cur2 - 1;
            } while (0 != (cur2));
            value7 = cur;
        }
        apArg1->m10 = 0;
        value8 = value7;
    }
    apArg1->m28 = 0;
    apArg1->m18 = 0;
    apArg1->m1c = DAT_14371cc40;
    float value = DAT_14371cc40;
    apArg1->m24 = 0;
    apArg1->m20 = value;
}
}   // namespace f4m_14103da00

// @f4 0x14103db00
namespace f4m_14103db00 {
struct Writer_14103db00
{
    uint32_t unk00;
    uint32_t unk04;
    uint8_t* data;      
    uint32_t capacity;  
    uint32_t used;      
};

struct List_14103db00
{
    void** items;       
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t count;     
};

struct Data_14103db00
{
    List_14103db00 list;   
    float unk18;           
    float unk1c;           
    float unk20;           
    float unk24;           
    uint16_t unk28;        
};

void FUN_140d09c70(Writer_14103db00* writer, uint32_t count);
void FUN_14108bad0(Writer_14103db00* writer, void* item);
void FUN_140d0a110(Writer_14103db00* writer, uint32_t size);

inline void WriterU16_14103db00(Writer_14103db00* writer, uint16_t value)
{
    uint32_t end = writer->used + 2;
    if (end > writer->capacity)
        FUN_140d0a110(writer, end);
    *(uint16_t*)&writer->data[writer->used] = value;
    writer->used = end;
}

inline void WriterFloat_14103db00(Writer_14103db00* writer, float value)
{
    uint32_t end = writer->used + 4;
    if (end > writer->capacity)
        FUN_140d0a110(writer, end);
    *(float*)&writer->data[writer->used] = value;
    writer->used = end;
}

void FUN_14103db00(Data_14103db00* data, Writer_14103db00* writer)
{
    uint32_t count = data ? data->list.count : 0;
    FUN_140d09c70(writer, count);

    for (uint32_t i = 0; i < count; ++i)
        FUN_14108bad0(writer, data->list.items[i]);

    WriterU16_14103db00(writer, data->unk28);
    WriterFloat_14103db00(writer, data->unk18);
    WriterFloat_14103db00(writer, data->unk1c);
    WriterFloat_14103db00(writer, data->unk20);
    WriterFloat_14103db00(writer, data->unk24);
}
}   // namespace f4m_14103db00

// @f4 0x14103dc40
namespace f4m_14103dc40 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0x10];
    unsigned char m18;
    uint8_t pad19[0x3];
    unsigned char m1c;
    uint8_t pad1d[0x3];
    unsigned char m20;
    uint8_t pad21[0x3];
    unsigned char m24;
    uint8_t pad25[0x3];
    unsigned char m28;
};

struct Object2
{
    Object4* m0;
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual unsigned char vf16();
    int m8;
};

extern "C" int FUN_140d06dc0(void*);
extern "C" void FUN_140d06e20(void*, void*, int, int);
extern "C" void FUN_14104c890(void*, int, int);
extern "C" void FUN_14104d3d0(void*, int);
extern "C" Object3* FUN_14108b010(void*);

void FUN_14103dc40(Object* apArg1, void* apArg2)
{
    int count = FUN_140d06dc0(apArg2);
    FUN_14104d3d0(apArg1, count);
    int remaining = count;
    int index = 0;
    if (remaining != 0)
    {
        do
        {
            Object2* item = (Object2*)((uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)index) * 8);
            Object3* loaded = FUN_14108b010(apArg2);
            if ((void*)item->m0 != (void*)loaded)
            {
                Object4* old = item->m0;
                if (loaded != 0)
                {
                    _InterlockedIncrement((long*)&loaded->m8);
                }
                item->m0 = (Object4*)loaded;
                if (old != 0)
                {
                    long count0 = _InterlockedDecrement((long*)&old->m8);
                    if (count0 == 0)
                    {
                        old->vf1();
                    }
                }
            }
            if (item->m0->vf16() == 0)
            {
                FUN_14104c890(apArg1, index, 1);
                remaining--;
                index--;
            }
            index++;
        } while ((unsigned int)index < (unsigned int)remaining);
    }
    FUN_140d06e20(apArg2, &apArg1->m28, 2, 2);
    FUN_140d06e20(apArg2, &apArg1->m18, 4, 4);
    FUN_140d06e20(apArg2, &apArg1->m1c, 4, 4);
    FUN_140d06e20(apArg2, &apArg1->m20, 4, 4);
    FUN_140d06e20(apArg2, &apArg1->m24, 4, 4);
}
}   // namespace f4m_14103dc40

// @f4 0x14103dd60
namespace f4m_14103dd60 {
void FUN_140e8f180(void*, void*);
void FUN_14108bad0(void*, void*);

void FUN_14103dd60(void* apArg1, void* apArg2)
{
    FUN_14108bad0(apArg2, *reinterpret_cast<void**>(apArg1));
    FUN_140e8f180(reinterpret_cast<uint8_t*>(apArg1) + 8, apArg2);
}
}   // namespace f4m_14103dd60

// @f4 0x14103dda0
namespace f4m_14103dda0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct Member08
{
	void* m_data;  // 00
};

NiRefObject* FUN_14108b010(void* a_source);
void FUN_140e8f200(Member08* a_member, void* a_source);

// A reference-counted pointer at +0 and a member at +8, both set from one source by FUN_14103dda0.
struct PointerAndMember_14103dda0
{
	NiPointer<NiRefObject> m_pointer;  // 00
	Member08               m_member;   // 08

	void FUN_14103dda0(void* a_source);
};

void PointerAndMember_14103dda0::FUN_14103dda0(void* a_source)
{
	NiRefObject* object = FUN_14108b010(a_source);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	FUN_140e8f200(&m_member, a_source);
}
}   // namespace f4m_14103dda0

// @f4 0x14103de00
namespace f4m_14103de00 {
extern "C" void FUN_140d09c70(void* self, uint32_t count);
extern "C" void FUN_1410481b0(void* self, void* out);

struct Cls_14103de00 {
    uint8_t unk00[8];
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" void FUN_14103de00(Cls_14103de00* self, void* arg)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 8;
    uint32_t count = *reinterpret_cast<uint32_t*>(rbx + 4) - *reinterpret_cast<uint32_t*>(rbx + 8);
    FUN_140d09c70(arg, count);
    void* local = &arg;
    FUN_1410481b0(rbx, &local);
}
}   // namespace f4m_14103de00

// @f4 0x14103de50
namespace f4m_14103de50 {
class TESForm;

// src: PC_PDB_2019 (BSIntrusiveRefCounted instance data)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long m_refCount;   // 08
};

class BGSLoadFormBuffer;

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, const void* __restrict apData, uint32_t auiSize, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance* FUN_1402f7bf0(const BGSObjectInstance& arOther);   // copy constructor
    void LoadGame(BGSLoadFormBuffer* apBuffer);

    bool operator==(const BGSObjectInstance& arOther) const
    {
        return pObject == arOther.pObject && spInstanceData == arOther.spInstanceData;
    }

    // The smart pointer's release, inlined.  src: reasoned name
    void ReleaseInstanceData()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->m_refCount) == 0)
            delete pData;
    }

    TESForm* pObject;                       // 00
    TBO_InstanceData* spInstanceData;       // 08
};

// src: PC_PDB_2019 (BSTScatterTableEntry<BGSObjectInstance, unsigned int, BSTScatterTableDefaultKVStorage>)
struct ItemDataEntry
{
    BGSObjectInstance key;      // 00
    uint32_t value;             // 10
    ItemDataEntry* next;        // 18
};

// src: PC_PDB_2019 (BSTScatterTableBase of the BSTHashMap; layout from the code)
struct ItemDataTable
{
    void FUN_14104c630();                                         // Rehash (grows the table)

    static uint32_t CalcHash(const BGSObjectInstance& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, &arKey, sizeof(arKey), 0);
        return hash;
    }

    // BSTScatterTable::GetFreeEntry, inlined.  src: reasoned name
    ItemDataEntry* GetFreeEntry(ItemDataEntry* apEntries)
    {
        ItemDataEntry* free = 0;
        const uint32_t freeCount = m_freeCount;
        if (freeCount) {
            do {
                m_freeIndex = (m_freeIndex - 1) & (m_capacity - 1);
                ItemDataEntry* candidate = &apEntries[m_freeIndex];
                if (!candidate->next)
                    free = candidate;
            } while (!free);
            m_freeCount = freeCount - 1;
        }
        return free;
    }

    // BSTScatterTable insert (or assign), inlined.  src: reasoned name
    __forceinline void Insert(const BGSObjectInstance& arKey, const uint32_t& arValue)
    {
        const uint64_t hash = CalcHash(arKey);
        for (;;) {
            ItemDataEntry* entries = m_entries;
            if (entries) {
                const uint32_t mask = m_capacity - 1;
                ItemDataEntry* entry = &entries[hash & mask];
                if (!entry->next) {
                    ItemDataEntry* sentinel = m_sentinel;
                    entry->key.FUN_1402f7bf0(arKey);
                    entry->value = arValue;
                    entry->next = sentinel;
                    --m_freeCount;
                    return;
                }
                ItemDataEntry* iter = entry;
                do {
                    if (arKey == iter->key) {
                        iter->value = arValue;
                        return;
                    }
                    iter = iter->next;
                } while (iter != m_sentinel);
                ItemDataEntry* free = GetFreeEntry(entries);
                if (free) {
                    ItemDataEntry* home = &entries[CalcHash(entry->key) & (m_capacity - 1)];
                    if (entry == home) {
                        ItemDataEntry* next = entry->next;
                        free->key.FUN_1402f7bf0(arKey);
                        free->value = arValue;
                        free->next = next;
                        entry->next = free;
                    } else {
                        ItemDataEntry* prev = home;
                        while (prev->next != entry)
                            prev = prev->next;
                        memcpy_s(free, sizeof(ItemDataEntry), entry, sizeof(ItemDataEntry));
                        prev->next = free;
                        ItemDataEntry* sentinel = m_sentinel;
                        entry->key.FUN_1402f7bf0(arKey);
                        entry->value = arValue;
                        entry->next = sentinel;
                    }
                    return;
                }
            }
            FUN_14104c630();
        }
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;            // 04
    uint32_t m_freeCount;           // 08
    uint32_t m_freeIndex;           // 0c
    ItemDataEntry* m_sentinel;      // 10
    uint8_t pad18[0x20 - 0x18];
    ItemDataEntry* m_entries;       // 20
};

// src: PC_PDB_2019 (BSTHashMap<BGSObjectInstance, unsigned int, BSTDefaultScatterTable>)
struct ItemDataMap
{
    uint8_t pad00[0x08];
    ItemDataTable m_table;          // 08
};

// src: PC_PDB_2019
class CombatInventoryItemDataMap
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    ItemDataMap Map;                // 00
};

// src: PC_PDB_2019 0x14103de50
void CombatInventoryItemDataMap::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    const uint32_t uicount = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < uicount; ++i) {
        BGSObjectInstance objectInstance(0, 0);
        objectInstance.LoadGame(apLoadGameBuffer);
        uint32_t value;
        apLoadGameBuffer->LoadDataEndian(&value, sizeof(value), sizeof(value));
        Map.m_table.Insert(objectInstance, value);
        objectInstance.ReleaseInstanceData();
    }
}
}   // namespace f4m_14103de50
