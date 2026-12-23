// src/f4staging/f4blk_141030000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14103f160
namespace f4m_14103f160 {
extern "C" void* FUN_14103f210(void* arg1, int32_t arg2);

// src: reasoned name
struct Object
{
    void** m_pVtable;  // 0x00
};

// src: reasoned name
typedef float (*VFunc)(void* self);

// src: reasoned name — reads the value from the looked-up object, or zero.
float FUN_14103f160(void* arg1, int32_t arg2)
{
    Object* object = (Object*)FUN_14103f210(arg1, arg2);
    if (object)
        return ((VFunc*)object->m_pVtable)[6](object);

    return 0.0f;
}
}   // namespace f4m_14103f160

// @f4 0x14103f190
namespace f4m_14103f190 {
struct TimingSource
{
    typedef float (*ReadTime)(TimingSource*);
    static const size_t CurrentTimeSlot = 0x30 / sizeof(ReadTime);
    const ReadTime* vtable;

    float GetCurrentTime()
    {
        return vtable[CurrentTimeSlot](this);
    }
};

struct TimingManager
{
    void FUN_14103f190(int32_t trackIndex, float* currentTime, float* limit);
};

TimingSource* FUN_14103f210(TimingManager* manager, int32_t trackIndex);
float FUN_141044770(TimingManager* manager, TimingSource* source);

void TimingManager::FUN_14103f190(int32_t trackIndex, float* currentTime, float* limit)
{
    TimingSource* source = FUN_14103f210(this, trackIndex);
    const float fallbackTime = 0.0f;
    *currentTime = source ? source->GetCurrentTime() : fallbackTime;
    *limit = source ? FUN_141044770(this, source) : fallbackTime;
}
}   // namespace f4m_14103f190

// @f4 0x14103f730
namespace f4m_14103f730 {
// src: reasoned layout from this function: the found object (a float at +0x20)
struct FoundFloatObject {
    uint8_t unk00[0x20];
    float value;   // 20
};

class FoundFloatKey;
FoundFloatObject* FUN_14103f5c0(FoundFloatKey* key);   // finds the object

// src: the function's name is not known. Returns the found object's +0x20 float, or 0 when there is none.
float FUN_14103f730(FoundFloatKey* key)
{
    FoundFloatObject* object = FUN_14103f5c0(key);
    return object ? object->value : 0.0f;
}
}   // namespace f4m_14103f730

// @f4 0x14103f8d0
namespace f4m_14103f8d0 {
uint64_t FUN_14103da00(uint64_t, uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface14103f8d0_47 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_14103f8d0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    FUN_14103da00((arg1 + 0x160), arg2, arg3, arg4);
    const uint64_t value251 = *reinterpret_cast<const uint64_t*>(arg1 + 0x190);
    if (value251 == 0) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x1ac) = 0xbf800000u;
        return;
    } else {
        const uint32_t value371 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1a0);
        if (value371 == 0) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x1a0) = 0;
            *reinterpret_cast<uint32_t*>(arg1 + 0x1ac) = 0xbf800000u;
            return;
        } else {
            uint64_t loopValue1 = static_cast<uint64_t>(value371);
            uint64_t loopValue2 = value251;
            uint64_t loopValue3 = static_cast<uint64_t>(value371);
            for (;;) {
                const uint64_t value541 = *reinterpret_cast<const uint64_t*>(loopValue2);
                if (!(value541 == 0)) {
                    const uint32_t atomicValue621 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value541)->value));
                    if (!(atomicValue621 != 0)) {
                        const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value541);
                        loopValue1 = value681;
                        const uint64_t callResult711 = reinterpret_cast<DispatchInterface14103f8d0_47*>(value541)->Invoke();
                        loopValue1 = callResult711;
                    }
                }
                loopValue2 = (loopValue2 + 16);
                loopValue3 = (loopValue3 - 1);
                if (loopValue3 != 0) {
                    continue;
                } else {
                    *reinterpret_cast<uint32_t*>(arg1 + 0x1a0) = 0;
                    *reinterpret_cast<uint32_t*>(arg1 + 0x1ac) = 0xbf800000u;
                    return;
                }
            }
        }
    }
}
}   // namespace f4m_14103f8d0

// @f4 0x14103f950
namespace f4m_14103f950 {
// src: PC_PDB_2019 0x14103f950 (Game/AI/Combat/CombatInventory.cpp)

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

// src: PC_PDB_2019 (BGSEquipSlot)
class BGSEquipSlot
{
public:
    enum
    {
        kRequireAllParents = 1   // reasoned: the slot needs every parent slot, not just one
    };

    char m_cForm[0x20];                     // 00 TESForm
    BSTArray<BGSEquipSlot*> ParentSlotA;    // 20
    unsigned int uiFlags;                   // 38
};

// src: PC_PDB_2019 (EquipSlotData, 16 bytes)
struct EquipSlotData
{
    const BGSEquipSlot* pSlot;      // 00
    void* pItem;                    // 08
};

// src: PC_PDB_2019 (CombatInventory)
class CombatInventory
{
public:
    bool CheckSlot(const BGSEquipSlot* apSlot) const;

    char m_pad000[0xE0];
    const BSTArray<EquipSlotData>* pEquipSlotArray;   // E0
};

bool CombatInventory::CheckSlot(const BGSEquipSlot* apSlot) const
{
    bool bResult = false;
    if (apSlot)
    {
        if (apSlot->ParentSlotA.GetSize())
        {
            bool bRequireAll = (apSlot->uiFlags & BGSEquipSlot::kRequireAllParents) != 0;
            bResult = bRequireAll;
            for (uint32_t i = 0; i < apSlot->ParentSlotA.GetSize(); ++i)
            {
                if (CheckSlot(apSlot->ParentSlotA[i]) != bRequireAll)
                {
                    bResult = !bRequireAll;
                    break;
                }
            }
        }
        else
        {
            const BSTArray<EquipSlotData>& kSlots = *pEquipSlotArray;
            uint32_t uiIndex = (uint32_t)-1;
            for (uint32_t i = 0; i < kSlots.GetSize() && uiIndex == (uint32_t)-1; ++i)
            {
                if (kSlots[i].pSlot == apSlot)
                    uiIndex = i;
            }
            bResult = uiIndex != (uint32_t)-1;
        }
    }
    return bResult;
}
}   // namespace f4m_14103f950

// @f4 0x14103fa30
namespace f4m_14103fa30 {
struct Result
{
    uint32_t value;
};

struct Flags
{
    uint32_t value;
    uint32_t unknown004;
};

struct Entry
{
    uint64_t unknown000;
    Flags flags;
};

struct Output
{
    void* pointer;
    Flags flags;
};

void FUN_14103fa80(void* object, Result* result, void* source);

bool FUN_14103fa30(void* object, void* source, Output* destination)
{
    Result result;
    FUN_14103fa80(object, &result, source);
    Entry entry;
    entry.flags.value = result.value;
    destination->pointer = source;
    destination->flags = entry.flags;
    return (uint16_t)destination->flags.value != 0;
}
}   // namespace f4m_14103fa30

// @f4 0x14103fa80
namespace f4m_14103fa80 {
struct MaskNode
{
	bool IsExclusive() const { return ((flags >> 1) & 1) != 0; }

	uint8_t    unk00[0x20];
	MaskNode** children;    // 20
	uint8_t    unk28[8];
	uint32_t   childCount;  // 30
	uint32_t   pad34;       // 34
	uint32_t   flags;       // 38
};

struct MaskEntry
{
	MaskNode* node;   // 00
	uint64_t  unk08;  // 08
};

struct MaskEntryArray
{
	MaskEntry* data;      // 00
	uint64_t   capacity;  // 08
	uint32_t   size;      // 10
};

struct NodeMask
{
	uint16_t primary;    // 00
	uint16_t secondary;  // 02
};

class MaskBuilder
{
public:
	NodeMask FUN_14103fa80(MaskNode* a_node);

	static int32_t FindEntry(const MaskEntryArray& array, MaskNode* a_node)
	{
		int32_t index = -1;
		for (uint32_t i = 0; i < array.size; ++i) {
			if (index != -1)
				break;
			if (array.data[i].node == a_node)
				index = i;
		}
		return index;
	}

	uint8_t         unk00[0xE0];
	MaskEntryArray* entries;  // E0
};

NodeMask MaskBuilder::FUN_14103fa80(MaskNode* a_node)
{
	NodeMask result;
	result.primary = 0;
	result.secondary = 0;
	if (a_node->childCount) {
		for (uint32_t i = 0; i < a_node->childCount; ++i) {
			NodeMask child = FUN_14103fa80(a_node->children[i]);
			result.primary |= child.primary;
			if (!a_node->IsExclusive())
				result.secondary |= child.secondary;
		}
	} else {
		int32_t index = FindEntry(*entries, a_node);
		if (index != -1) {
			uint16_t bit = static_cast<uint16_t>(1 << index);
			result.primary = bit;
			result.secondary = bit;
		}
	}
	return result;
}
}   // namespace f4m_14103fa80

// @f4 0x14103fb50
namespace f4m_14103fb50 {
// CombatInventory::CanChangeEquipment: the combat inventory may switch equipment only once every equipped item has
// been held for its minimum time and is still the current item for its slots.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ap) : p(ap) {}
        const T& operator*() const { return *p; }
        const T* operator->() const { return p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const const_iterator& r) const { return p != r.p; }
    };
    const T* QBegin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const T* QEnd() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }
    const_iterator begin() const { return const_iterator(QBegin()); }
    const_iterator end() const { return const_iterator(QEnd()); }
    const T& operator[](unsigned int i) const { return static_cast<const T*>(data)[i]; }
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class CombatInventoryItem
{
public:
    float GetMinEquipTime() const;

    unsigned short QEquipSlots() const { return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x30); }
};

class CombatEquipment
{
public:
    CombatInventoryItem* GetItem(unsigned short ausEquipSlots) const
    {
        CombatInventoryItem* pFound = 0;
        if (QEquipSlots() & ausEquipSlots)
        {
            for (BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::const_iterator it = ItemArray.begin(), itEnd = ItemArray.end(); it != itEnd; ++it)
            {
                if ((*it)->QEquipSlots() & ausEquipSlots)
                {
                    pFound = *it;
                    break;
                }
            }
        }
        return pFound;
    }

    unsigned short QEquipSlots() const { return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x28); }

    BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> ItemArray;  // 00
};

struct CombatEquippedItem
{
    NiPointer<CombatInventoryItem> spItem;  // 00
    float fEquipTime;                       // 08
};

extern float DAT_145ac7a08;   // the current combat time

class CombatInventory
{
public:
    bool CanChangeEquipment() const;

    const CombatEquipment& QCurrentEquipment() const { return *reinterpret_cast<const CombatEquipment*>(reinterpret_cast<const char*>(this) + 0x160); }
    const BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>& QEquippedItems() const { return *reinterpret_cast<const BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>*>(reinterpret_cast<const char*>(this) + 0x190); }
};

// src: PC_PDB_2019 0x14103fb50
bool CombatInventory::CanChangeEquipment() const
{
    bool bResult = true;
    for (unsigned int i = 0; i < QEquippedItems().size; ++i)
    {
        const CombatEquippedItem* pEquipped = static_cast<const CombatEquippedItem*>(QEquippedItems().data);
        if (pEquipped[i].spItem)
        {
            float fElapsed = DAT_145ac7a08 - pEquipped[i].fEquipTime;
            if (pEquipped[i].spItem->GetMinEquipTime() > fElapsed
                || QCurrentEquipment().GetItem(pEquipped[i].spItem->QEquipSlots()) != pEquipped[i].spItem)
            {
                bResult = false;
                break;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_14103fb50

// @f4 0x14103fc60
namespace f4m_14103fc60 {
struct Writer;
void FUN_140d0a110(Writer*, unsigned);
struct Writer {
    void* dispatch;
    unsigned char* buffer;
    unsigned capacity, cursor;
    template<class T> void Write(T value) {
        unsigned end = cursor + sizeof(T);
        if (end > capacity) FUN_140d0a110(this,end);
        *reinterpret_cast<T*>(buffer + cursor) = value;
        cursor = end;
    }
};
struct InventoryItem;
struct Form;
struct Record { void* reference; unsigned flags, value; };
struct TimedItem { InventoryItem* item; float timestamp; };
template<class T> struct ArrayStorage {
    T* entries;
    unsigned capacity;
};
template<class T> struct Array : ArrayStorage<T> { unsigned size; };
struct Interval { float start, end; };
struct ItemMap {
    unsigned policy, capacity, freeSlots, lastFree;
    void* sentinel;
    void* allocator;
    void* entries;
};
struct SavedGroup { Array<InventoryItem*> items; Array<Record> records; };
struct Inventory {
    void* dispatch;
    Array<InventoryItem*> equipment[7];
    Array<Record> records;
    Array<Form*> forms;
    void* formLookup;
    void* itemLookup;
    ItemMap map;
    Array<Record> pending;
    SavedGroup groups[2];
    Array<TimedItem> timed;
    Interval interval;
    float weights[12];
    unsigned flags;
    unsigned short selected, previous, category;
};
struct WriteContext { Writer* writer; };
struct MapVisitor {
    WriteContext* context;
    explicit MapVisitor(WriteContext* value) : context(value) {}
    MapVisitor(const MapVisitor& other) : context(other.context) {}
};
void FUN_140e8f060(Interval*, Writer*);
void FUN_1408ab0b0(unsigned short*, Writer*);
void FUN_140d09c70(Writer*, unsigned);
void FUN_14108bad0(Writer*, InventoryItem*);
void FUN_14103db00(SavedGroup*, Writer*);
void FUN_140e8f180(float*, Writer*);
void FUN_1402f80c0(Record*, Writer*);
void FUN_140d09aa0(Writer*, Form*, bool);
void FUN_1410481b0(ItemMap*, MapVisitor);

void FUN_14103fc60(Inventory* inventory, Writer* writer) {
    writer->Write(inventory->weights[0]);
    writer->Write(inventory->weights[1]);
    writer->Write(inventory->weights[2]);
    writer->Write(inventory->weights[3]);
    writer->Write(inventory->weights[4]);
    writer->Write(inventory->weights[5]);
    writer->Write(inventory->weights[6]);
    writer->Write(inventory->weights[7]);
    writer->Write(inventory->weights[8]);
    writer->Write(inventory->weights[9]);
    writer->Write(inventory->weights[10]);
    writer->Write(inventory->weights[11]);
    writer->Write(inventory->flags);
    writer->Write(inventory->selected);
    writer->Write(inventory->previous);
    FUN_140e8f060(&inventory->interval,writer);
    FUN_1408ab0b0(&inventory->category,writer);
    for (unsigned group=0; group<7; ++group) {
        Array<InventoryItem*>* current = &inventory->equipment[group];
        unsigned count = current ? inventory->equipment[group].size : 0;
        FUN_140d09c70(writer, count);
        for (unsigned index=0; index<count; ++index)
            FUN_14108bad0(writer, inventory->equipment[group].entries[index]);
    }
    FUN_14103db00(&inventory->groups[0],writer);
    FUN_14103db00(&inventory->groups[1],writer);
    Array<TimedItem>* timedArray = &inventory->timed;
    unsigned count = timedArray ? inventory->timed.size : 0;
    FUN_140d09c70(writer,count);
    for (unsigned index = 0; index < count; ++index) {
        TimedItem& item = inventory->timed.entries[index];
        FUN_14108bad0(writer,item.item);
        FUN_140e8f180(&item.timestamp,writer);
    }
    Array<Record>* recordsArray = &inventory->records;
    count = recordsArray ? inventory->records.size : 0;
    FUN_140d09c70(writer,count);
    for (unsigned index = 0; index < count; ++index)
        FUN_1402f80c0(&inventory->records.entries[index],writer);
    Array<Form*>* formsArray = &inventory->forms;
    count = formsArray ? inventory->forms.size : 0;
    FUN_140d09c70(writer,count);
    for (unsigned index = 0; index < count; ++index)
        FUN_140d09aa0(writer,inventory->forms.entries[index],false);
    WriteContext context = { writer };
    ItemMap& itemMap = inventory->map;
    FUN_140d09c70(writer,itemMap.capacity - itemMap.freeSlots);
    FUN_1410481b0(&itemMap, MapVisitor(&context));
    Array<Record>* pendingArray = &inventory->pending;
    count = pendingArray ? inventory->pending.size : 0;
    FUN_140d09c70(writer,count);
    for (unsigned index = 0; index < count; ++index)
        FUN_1402f80c0(&inventory->pending.entries[index],writer);
}
}   // namespace f4m_14103fc60
