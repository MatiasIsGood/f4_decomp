// src/f4staging/f4blk_141290000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <math.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141295090
namespace f4m_141295090 {
// addr: 0x1402e6b20
// src: public symbol PC_PDB_2019 0x1402e6b20
// BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,1>::DoGetBusyHandleCount()

struct QueuedEntry_1402e6b20 {
    char pad00[0xC];
    volatile uint32_t uiFlags;
};

struct QueuedElement_1402e6b20 {
    QueuedEntry_1402e6b20* pEntry;
    void* pData;
    uint32_t uiNext;
    uint32_t pad14;
};

struct QueuedElementArray_1402e6b20 {
    uint32_t uiCapacity;
    uint32_t pad04;
    union {
        QueuedElement_1402e6b20* pHeap;
        char kLocal[sizeof(QueuedElement_1402e6b20)];
    };
};

struct BSQueuedResourceCollection_1402e6b20 {
    void* vtable;
    char pad08[0x70];
    uint32_t uiBusyCount;
    char pad7C[0xC];
    QueuedElementArray_1402e6b20 kElements;
    char padA8[0x8];
    uint32_t BusyList;
};

unsigned int FUN_141295090(BSQueuedResourceCollection_1402e6b20* self)
{
    uint32_t* pLink = &self->BusyList;
    uint32_t index;
    while ((index = *pLink) != 0xFFFFFFFFu) {
        QueuedElement_1402e6b20* pData = (self->kElements.uiCapacity & 0x80000000u) ? (QueuedElement_1402e6b20*)self->kElements.kLocal : self->kElements.pHeap;
        QueuedEntry_1402e6b20* pEntry = pData[index].pEntry;
        bool bBusy = false;
        if (pEntry) {
            uint32_t state = pEntry->uiFlags & 0x70000000u;
            bBusy = state == 0x10000000u || state == 0x20000000u;
        }
        if (bBusy) {
            pData = (self->kElements.uiCapacity & 0x80000000u) ? (QueuedElement_1402e6b20*)self->kElements.kLocal : self->kElements.pHeap;
            pLink = &pData[index].uiNext;
        } else {
            pData = (self->kElements.uiCapacity & 0x80000000u) ? (QueuedElement_1402e6b20*)self->kElements.kLocal : self->kElements.pHeap;
            *pLink = pData[index].uiNext;
            --self->uiBusyCount;
        }
    }
    return self->uiBusyCount;
}
}   // namespace f4m_141295090

// @f4 0x141295130
namespace f4m_141295130 {
void FUN_1412921e0(void* apThis, int* apValue);

void FUN_141295130(void* apThis, void* apUnused, int aiValue)
{
	int iValue = aiValue;
	FUN_1412921e0(apThis, &iValue);
}
}   // namespace f4m_141295130

// @f4 0x141295150
namespace f4m_141295150 {
struct Value_141295150
{
    Value_141295150(uint32_t v) : value(v) {}
    Value_141295150(const Value_141295150& o) : value(o.value) {}
    uint32_t value;
};

void FUN_141291d30(void* self, Value_141295150 value);

void FUN_141295150(void* self, void* unused, uint32_t value)
{
    FUN_141291d30(self, Value_141295150(value));
}
}   // namespace f4m_141295150

// @f4 0x141295170
namespace f4m_141295170 {
struct Object
{
    uint8_t unknown000[0xf];
    uint8_t unknown00f;
    uint8_t unknown010[0x50];
    uint8_t unknown060;
};

extern void* DAT_1458cf070;

void FUN_141b6d1c0(void* manager, void* field, uint8_t flag);

void FUN_141295170(Object* object)
{
    void* field = object ? &object->unknown060 : nullptr;
    FUN_141b6d1c0(DAT_1458cf070, field, object->unknown00f);
}
}   // namespace f4m_141295170

// @f4 0x141295190
namespace f4m_141295190 {
struct Object
{
    uint8_t unknown000[0xf];
    uint8_t unknown00f;
    uint8_t unknown010[0x50];
    uint8_t unknown060;
};

extern void* DAT_1458d0800;

void FUN_141b6d1c0(void* manager, void* field, uint8_t flag);

void FUN_141295190(Object* object)
{
    void* field = object ? &object->unknown060 : nullptr;
    FUN_141b6d1c0(DAT_1458d0800, field, object->unknown00f);
}
}   // namespace f4m_141295190

// @f4 0x1412951b0
namespace f4m_1412951b0 {
struct SourceContainer
{
    uint8_t unk00[0x20];
    uint64_t data_ptr;
};

struct ResultStruct
{
    uint64_t field_0x00;
    uint64_t field_0x08;
};

extern "C" ResultStruct* FUN_1412951b0(SourceContainer* self, ResultStruct* out_result)
{
    uint64_t base_ptr = self->data_ptr;

    if (base_ptr != 0)
    {
        uint32_t count = *(uint32_t*)&self->unk00[0x04];
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        uint64_t element_ptr = base_ptr + offset;

        out_result->field_0x00 = element_ptr;
        out_result->field_0x08 = element_ptr;
        return out_result;
    }

    out_result->field_0x00 = 0;
    out_result->field_0x08 = 0;
    return out_result;
}
}   // namespace f4m_1412951b0

// @f4 0x1412951e0
namespace f4m_1412951e0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterIterator
{
    ScatterEntry* entry;
    ScatterEntry* end;

    ScatterIterator(ScatterEntry* first, ScatterEntry* last) : entry(first), end(last) {}
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterEntry* sentinel;
    void* allocator;
    ScatterEntry* entries;

    ScatterIterator FUN_1412951e0();
};

// end(): an iterator positioned one past the last bucket.
ScatterIterator ScatterTable::FUN_1412951e0()
{
    ScatterEntry* last = entries ? entries + capacity : 0;
    return ScatterIterator(last, last);
}
}   // namespace f4m_1412951e0

// @f4 0x141295210
namespace f4m_141295210 {
struct ClearVisitor {
};

struct PendingQueue {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint32_t pendingCount;
    uint32_t FUN_141292060(ClearVisitor& visitor);
    void FUN_141295210();
};

// Drains every pending entry, then resets the pending count.
void PendingQueue::FUN_141295210()
{
    ClearVisitor visitor;
    FUN_141292060(visitor);
    pendingCount = 0;
}
}   // namespace f4m_141295210

// @f4 0x141295230
namespace f4m_141295230 {
void FUN_141291b30(void* apThis, void* apOut);

void FUN_141295230(char* apThis)
{
	char acBuffer[8];
	FUN_141291b30(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace f4m_141295230

// @f4 0x141295250
namespace f4m_141295250 {
extern volatile long DAT_145fff094;
extern volatile long DAT_145fff098;

union QueueKey {
    uint64_t value;
    struct {
        uint16_t sequence;
        uint16_t serialLow;
        uint16_t serialHigh;
        uint8_t type;
        uint8_t priority;
    } parts;
};

class QueuedFile {
protected:
    virtual void GenerateKey();
    QueueKey key;
};

class BSQueuedResourceCollectionBase : public QueuedFile {};
namespace BSResource { template <class Traits> class EntryDB; }
namespace BSMaterialDB { struct DBTraits; }

template <class Database, unsigned Capacity>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase {
public:
    virtual void GenerateKey();
};

// src: PC_PDB_2019 0x141295250
template <>
void BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::GenerateKey()
{
    const unsigned int sequence = _InterlockedIncrement(&DAT_145fff094);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&DAT_145fff098);
    key.value = static_cast<unsigned short>(sequence) +
                ((uint64_t(1) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace f4m_141295250

// @f4 0x1412952a0
namespace f4m_1412952a0 {
extern volatile long DAT_145fff094;
extern volatile long DAT_145fff098;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

namespace BSResource { template<class Traits> class EntryDB; }
namespace BSTextureDB { struct DBTraits; }
template<class Database, unsigned Capacity>
class BSQueuedResourceCollection {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x1412952a0
template<>
void BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&DAT_145fff094);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&DAT_145fff098);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(1) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace f4m_1412952a0

// @f4 0x1412953e0
namespace f4m_1412953e0 {
extern uint64_t DAT_145b5b6d8;

struct RotationPositionInfo {
    float rotation[4];
    NiPoint3 position;
};
class GetCurrentRotationPositionFunctor {};
class EaseInEaseOutInterpolator {
public:
    float operator()(float fraction) const {
        const float pi = 3.14159265358979323846f;
        return (1.0f - sinf(fraction * pi + pi / 2)) * 0.5f;
    }
};

template<class T, class Ease, class ReadCurrent>
class BSTInterpolator {
protected:
    float GetInterpolationValue();
    Ease Interpolate;
    ReadCurrent GetCurr;
    T Start, Finish;
    float fDuration, fStartTime;
    bool bFinished;
};

// src: PC_PDB_2019 0x1412953e0
template<>
float BSTInterpolator<RotationPositionInfo, EaseInEaseOutInterpolator, GetCurrentRotationPositionFunctor>::GetInterpolationValue()
{
    if (bFinished)
        return 1.0f;
    float fraction = 1.0f;
    float current = static_cast<float>(DAT_145b5b6d8);
    float end = fStartTime + fDuration;
    if (!(current >= end))
        fraction = (current - fStartTime) / (end - fStartTime);
    bFinished = current >= end;
    float value = Interpolate(fraction);
    if (value > 1.0f)
        value = 1.0f;
    else if (!(value >= 0.0f))
        value = 0.0f;
    return value;
}
}   // namespace f4m_1412953e0

// @f4 0x1412954c0
namespace f4m_1412954c0 {
struct HashEntry_1412954c0
{
    uint64_t value;     // 00
    HashEntry_1412954c0* next;    // 08
};

struct HashTable_1412954c0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1412954c0* FUN_1412954c0(HashTable_1412954c0* table, HashEntry_1412954c0* entries)
{
    HashEntry_1412954c0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1412954c0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1412954c0

// @f4 0x141295510
namespace f4m_141295510 {
// BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode*>: one slot of the hash table.
struct NiPointerNiAVObjectNiNodeEntry {
    void* key;
    void* value;
    NiPointerNiAVObjectNiNodeEntry* next;
};

// BSTScatterTableKernel for keys NiPointer<NiAVObject> and values NiNode*: the counts of a hash table.
struct NiPointerNiAVObjectNiNodeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    NiPointerNiAVObjectNiNodeEntry* GetNewEntry(NiPointerNiAVObjectNiNodeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
NiPointerNiAVObjectNiNodeEntry* NiPointerNiAVObjectNiNodeEntryKernel::GetNewEntry(NiPointerNiAVObjectNiNodeEntry* entries)
{
    NiPointerNiAVObjectNiNodeEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141295510

// @f4 0x141295620
namespace f4m_141295620 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_141295620(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_141295620

// @f4 0x1412956a0
namespace f4m_1412956a0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_1412956a0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1412956a0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 160);
}
}   // namespace f4m_1412956a0

// @f4 0x141295740
namespace f4m_141295740 {
struct LoadedInventoryModel;  // LoadedInventoryModel

// BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>
struct LoadedInventoryModelArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void LoadedInventoryModelArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 160  /* sizeof(LoadedInventoryModel) */);
}
}   // namespace f4m_141295740

// @f4 0x141295770
namespace f4m_141295770 {
// Does nothing (an empty override or callback).
void FUN_141295770()
{
}
}   // namespace f4m_141295770

// @f4 0x141295780
namespace f4m_141295780 {
// Does nothing (an empty override or callback).
void FUN_141295780()
{
}
}   // namespace f4m_141295780

// @f4 0x141295790
namespace f4m_141295790 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    unsigned char unk4c;
    unsigned char unk4d;
};
void FUN_141295790(UnknownRecord* record, unsigned char value)
{
    record->unk4d = value;
}
}   // namespace f4m_141295790

// @f4 0x1412957a0
namespace f4m_1412957a0 {
// Does nothing (an empty override or callback).
void FUN_1412957a0()
{
}
}   // namespace f4m_1412957a0

// @f4 0x1412957b0
namespace f4m_1412957b0 {
// Does nothing (an empty override or callback).
void FUN_1412957b0()
{
}
}   // namespace f4m_1412957b0

// @f4 0x1412957c0
namespace f4m_1412957c0 {
struct Obj {
    char m_pad_0x0[0xb0];
    void* m_value;
};

bool FUN_1412957c0(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_1412957c0

// @f4 0x1412957d0
namespace f4m_1412957d0 {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* FUN_1412957d0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1412957d0

// @f4 0x1412957e0
namespace f4m_1412957e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* FUN_1412957e0(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_1412957e0

// @f4 0x1412957f0
namespace f4m_1412957f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint8_t unk44;
};

unsigned int FUN_1412957f0(UnkObject* self) {
    return self->unk44;
}
}   // namespace f4m_1412957f0

// @f4 0x141295800
namespace f4m_141295800 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_141295800(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0xE8));
    bool value2 = value1 == 0;
    return value2;
}
}   // namespace f4m_141295800

// @f4 0x141295810
namespace f4m_141295810 {
void* FUN_141295810(void* value)
{
    return value;
}
}   // namespace f4m_141295810

// @f4 0x141295820
namespace f4m_141295820 {
void* FUN_141295820(void* value)
{
    return value;
}
}   // namespace f4m_141295820

// @f4 0x141295830
namespace f4m_141295830 {
void* FUN_141295830(void* value)
{
    return value;
}
}   // namespace f4m_141295830

// @f4 0x141295840
namespace f4m_141295840 {
// Returns the pointer it is given (an identity accessor).
void* FUN_141295840(void* object)
{
    return object;
}
}   // namespace f4m_141295840

// @f4 0x141295850
namespace f4m_141295850 {
struct Obj { char m_pad[1]; };
Obj* FUN_141295850(Obj* self) { return (Obj*)((char*)self + 0x88); }
}   // namespace f4m_141295850

// @f4 0x141295860
namespace f4m_141295860 {
struct Obj { char m_pad[1]; };
Obj* FUN_141295860(Obj* self) { return (Obj*)((char*)self + 0x88); }
}   // namespace f4m_141295860

// @f4 0x141295870
namespace f4m_141295870 {
struct Obj { char m_pad[1]; };
Obj* FUN_141295870(Obj* self) { return (Obj*)((char*)self + 0x88); }
}   // namespace f4m_141295870

// @f4 0x141295880
namespace f4m_141295880 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_141295880(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141295880

// @f4 0x141295890
namespace f4m_141295890 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_141295890(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141295890

// @f4 0x1412958a0
namespace f4m_1412958a0 {
struct UnkObject_1412958a0 {
    int unk00;
    int unk04;
    int unk08;
};

// Difference between the two counters held by the object.
int FUN_1412958a0(UnkObject_1412958a0* obj)
{
    return obj->unk04 - obj->unk08;
}
}   // namespace f4m_1412958a0

// @f4 0x1412958b0
namespace f4m_1412958b0 {
struct Record_1412958b0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_1412958b0(const Record_1412958b0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1412958b0

// @f4 0x1412958c0
namespace f4m_1412958c0 {
extern char DAT_143808000;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1412958c0() const;
};

const void* BGSProcedureRangeExecState::FUN_1412958c0() const
{
    return &DAT_143808000;
}
}   // namespace f4m_1412958c0

// @f4 0x1412958d0
namespace f4m_1412958d0 {
extern char DAT_143808004;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1412958d0() const;
};

const void* BGSProcedureRangeExecState::FUN_1412958d0() const
{
    return &DAT_143808004;
}
}   // namespace f4m_1412958d0

// @f4 0x1412958e0
namespace f4m_1412958e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1412958e0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412958e0

// @f4 0x1412958f0
namespace f4m_1412958f0 {
void* FUN_1412958f0(void* value)
{
    return value;
}
}   // namespace f4m_1412958f0

// @f4 0x141295900
namespace f4m_141295900 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141295900(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141295900

// @f4 0x141295910
namespace f4m_141295910 {
void* FUN_141295910(void* value)
{
    return value;
}
}   // namespace f4m_141295910

// @f4 0x141295920
namespace f4m_141295920 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	unsigned int u10;
};

struct Arg1
{
	unsigned __int64 u0;
};



Arg1* FUN_141295920(Object* apThis, Arg1* apArg1)
{
	if (!apThis->u10)
	{
	apArg1->u0 = 0;
	return apArg1;
	}
	apArg1->u0 = (((unsigned __int64)(apThis->u10 - 1) * 5) << 5) + apThis->u0;
	return apArg1;
}
}   // namespace f4m_141295920

// @f4 0x141295950
namespace f4m_141295950 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10830(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_141295950
{
    unsigned __int64 key;
    Entry_FUN_141295950* next;
};

struct Table_FUN_141295950
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141295950* entries;
};

void FUN_141295d50(Table_FUN_141295950* table, Entry_FUN_141295950* entries, unsigned int hash, Entry_FUN_141295950* source);

void FUN_141295950(Table_FUN_141295950* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141295950* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141295950* entries = (Entry_FUN_141295950*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141295950), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_141295950* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10830(&hash, e->key, 0);
                FUN_141295d50(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141295950

// @f4 0x141295a60
namespace f4m_141295a60 {
// Element of the hashed array (0x18 bytes).
struct Node141295a60 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls141295a60 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node141295a60* f20;     // +0x20 data

    void FUN_141295a60();
};

extern void* FUN_141b13f70(void*, uint64_t, int);
extern void FUN_141b10830(int*, void*, int);
extern void FUN_141295ef0(Cls141295a60*, Node141295a60*, int, Node141295a60*);
extern void FUN_141b14580(void*, void*);

void Cls141295a60::FUN_141295a60()
{
    uint32_t count = f04;
    Node141295a60* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node141295a60* data = (Node141295a60*)FUN_141b13f70(f18, (uint64_t)cap * sizeof(Node141295a60), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node141295a60* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node141295a60* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                FUN_141b10830(&h, p->key, 0);
                FUN_141295ef0(this, f20, h, p);
            }
            ++p;
        }
        FUN_141b14580(f18, old);
    }
}
}   // namespace f4m_141295a60

// @f4 0x141295b30
namespace f4m_141295b30 {
extern void FUN_141294ee0(uint8_t*, uint32_t, uint32_t);

// src: REASONED destroys the selected elements before moving the survivors and updating the count.
void DestroyAndEraseRangeOfItemSizeA0(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    if (count == entries->size) {
        if (heap->data) {
            FUN_141294ee0(fields, 0, entries->size);
            entries->size = 0;
        }
        return;
    }
    FUN_141294ee0(fields, first, count);
    uint32_t remaining = entries->size - first - count;
    entries->MoveItems(heap->data, first, first + count, remaining, 0xa0);
    entries->size -= count;
}
}   // namespace f4m_141295b30

// @f4 0x141295bc0
namespace f4m_141295bc0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_141290d50(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_141295bc0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_141290d50(table, entries, count, key, &removed);
}
}   // namespace f4m_141295bc0

// @f4 0x141295be0
namespace f4m_141295be0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_141290e10(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_141295be0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_141290e10(table, entries, count, key, &removed);
}
}   // namespace f4m_141295be0

// @f4 0x141295c00
namespace f4m_141295c00 {
struct UnkTable_141295c00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141295c00
{
    uint64_t unk00;
    UnkTable_141295c00 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141290d50(UnkTable_141295c00* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_141295c00(UnkOwner_141295c00* owner, uint64_t* key)
{
    UnkTable_141295c00* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_141290d50(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141295c00

// @f4 0x141295c50
namespace f4m_141295c50 {
struct UnkTable_141295c50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141295c50
{
    uint64_t unk00;
    UnkTable_141295c50 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141290e10(UnkTable_141295c50* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_141295c50(UnkOwner_141295c50* owner, uint64_t* key)
{
    UnkTable_141295c50* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_141290e10(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141295c50

// @f4 0x141295ca0
namespace f4m_141295ca0 {
struct HashMap_141295ca0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_141290d50(HashMap_141295ca0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_141295ca0(HashMap_141295ca0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_141290d50(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141295ca0

// @f4 0x141295cf0
namespace f4m_141295cf0 {
struct HashMap_141295cf0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_141290e10(HashMap_141295cf0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_141295cf0(HashMap_141295cf0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_141290e10(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141295cf0

// @f4 0x141295d50
namespace f4m_141295d50 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_141295d50(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b10830(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_141295d50

// @f4 0x141295ef0
namespace f4m_141295ef0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_141295510(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141295ef0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_141295510(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141295ef0
