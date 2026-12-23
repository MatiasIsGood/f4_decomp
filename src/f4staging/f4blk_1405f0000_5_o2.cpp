// src/f4staging/f4blk_1405f0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1405f5110
namespace f4m_1405f5110 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1405f5110Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown1405f5110Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent1405f5110;
class Unknown1405f5110;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1405f5110 {
public:
    virtual ~UnknownSink1405f5110();
    virtual int ProcessEvent(const UnknownEvent1405f5110* event, Unknown1405f5110* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1405f5110 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1405f5110*> sinks;
    BSTArray<UnknownSink1405f5110*> pendingRegisters;
    BSTArray<UnknownSink1405f5110*> pendingUnregisters;
    int8_t notifying;

    void FUN_1405f5110(const UnknownEvent1405f5110* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1405f5110::FUN_1405f5110(const UnknownEvent1405f5110* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_1405f5110

// @f4 0x1405f5410
namespace f4m_1405f5410 {
class BGSLocation
{
public:
    uint64_t unk00; 
    uint64_t unk08; 
    uint32_t unk10; 
    uint32_t formID; 
};

class BGSLocAlias
{
public:
    uint32_t unk00; 
    uint32_t unk04; 
    uint32_t unk08; 
    uint32_t unk0c; 
    uint32_t unk10; 
    uint32_t unk14; 
    uint32_t unk18; 
    uint32_t flags; 
};

struct Entry_1405f5410
{
    uint32_t key; 
    uint32_t value; 
    Entry_1405f5410* next; 
};

struct ScatterTable_1405f5410;

extern Entry_1405f5410* DAT_143715a48;

class TESQuest
{
private:
    // src: PC_PDB_2019 0x1405f5410
    void OnLocAliasRemoved(BGSLocation* apLoc, BGSLocAlias const& arAlias);
};

extern uint32_t DAT_143715a2c;
extern uint32_t DAT_143715a30;
extern Entry_1405f5410* DAT_143715a38;
extern ScatterTable_1405f5410 DAT_143715a28;

void FUN_141b107a0(uint32_t& crc, uint32_t value, uint32_t seed);
bool FUN_1400345a0(ScatterTable_1405f5410* table, Entry_1405f5410* entries,
                   uint32_t hash, uint32_t* key, uint32_t* value, uint32_t* crc);
void FUN_1400363d0(ScatterTable_1405f5410* table);
void FUN_1405f8580(BGSLocAlias* alias);


void TESQuest::OnLocAliasRemoved(BGSLocation* location,
                                 BGSLocAlias const& alias)
{
    if ((alias.flags & 1) != 0 && location != 0)
    {
        uint32_t formID = location->formID;
        uint32_t crcFirst;
        uint32_t count = 0;
        uint32_t adjusted;
        uint32_t key[1];
        uint32_t crcSecond[1];

        FUN_141b107a0(crcFirst, formID, 0);

        Entry_1405f5410* entries = DAT_143715a48;
        if (entries != 0)
        {
            Entry_1405f5410* entry = entries + ((DAT_143715a2c - 1) & crcFirst);
            if (entry != 0 && entry->next != 0)
            {
                Entry_1405f5410* sentinel = DAT_143715a38;
                while (entry->key != formID)
                {
                    entry = entry->next;
                    if (entry == 0)
                        break;
                    if (entry != sentinel)
                        continue;
                    entry = 0;
                    break;
                }
                Entry_1405f5410* matched = entry;
                if (matched != 0)
                    count = (&matched->value)[0];
            }
        }
        --count;
        adjusted = count;

        if (count == 0)
        {
            formID = location->formID;
            FUN_141b107a0(crcFirst, formID, 0);
            Entry_1405f5410* entries = DAT_143715a48;
            if (entries != 0)
            {
                Entry_1405f5410* entry = entries + ((DAT_143715a2c - 1) & crcFirst);
                if (entry->next != 0)
                {
                    Entry_1405f5410* sentinel = DAT_143715a38;
                    Entry_1405f5410* previous = 0;
                    while (entry->key != formID)
                    {
                        previous = entry;
                        entry = entry->next;
                        if (entry != sentinel)
                            continue;
                        goto done;
                    }
                    Entry_1405f5410* next = entry->next;
                    if (next == sentinel)
                    {
                        if (previous != 0)
                            (&previous->next)[0] = sentinel;
                        (&entry->next)[0] = 0;
                        ++DAT_143715a30;
                    }
                    else
                    {
                        (&entry->next)[0] = 0;
                        memcpy_s(entry, sizeof(Entry_1405f5410), next,
                                 sizeof(Entry_1405f5410));
                        (&next->next)[0] = 0;
                        ++DAT_143715a30;
                    }
                }
                done: ;
            }
        }
        else
        {
            key[0] = location->formID;
            FUN_141b107a0(crcSecond[0], key[0], 0);
            uint32_t hash = crcSecond[0];
            for (;;)
            {
                if (FUN_1400345a0(&DAT_143715a28, DAT_143715a48, hash, key, &adjusted, &crcFirst))
                    break;
                FUN_1400363d0(&DAT_143715a28);
            }
        }
    }
    FUN_1405f8580(const_cast<BGSLocAlias*>(&alias));
}
}   // namespace f4m_1405f5410

// @f4 0x1405f5630
namespace f4m_1405f5630 {
class TESQuest;

void FUN_1405de950(TESQuest* quest);  // promotes the quest's queued data

// src: RTTI .?AVQueuedPromoteQuestTask@@; slot 6 of its vtable runs the task. Its real name is not known yet.
class QueuedPromoteQuestTask {
public:
    virtual void FUN_1405f5630();  // vtable slot 6

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t state;  // 34
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    TESQuest* quest;  // 78
};

// Promotes the quest unless the task is in state 6.
void QueuedPromoteQuestTask::FUN_1405f5630()
{
    if (state != 6) {
        FUN_1405de950(quest);
    }
}
}   // namespace f4m_1405f5630

// @f4 0x1405f5650
namespace f4m_1405f5650 {
struct Object_1405f5650
{
    uint32_t FUN_1405f5650() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 18; // 0x1C
    uint32_t flag : 1;    // bit 18
};

// Returns flag bit 18.
uint32_t Object_1405f5650::FUN_1405f5650() const
{
    return flag;
}
}   // namespace f4m_1405f5650

// @f4 0x1405f5660
namespace f4m_1405f5660 {
// An object with packed flags at +0xf4.  src: reasoned name
struct Flags {
    char unknown000[0xf4];
    uint16_t bits;

    uint32_t FUN_1405f5660() const;
};

// The 1-bit field at bit 2.
uint32_t Flags::FUN_1405f5660() const
{
    return (bits >> 2) & 1;
}
}   // namespace f4m_1405f5660

// @f4 0x1405f5670
namespace f4m_1405f5670 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_1405f5670(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1405f5670

// @f4 0x1405f5680
namespace f4m_1405f5680 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1405f5680 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int FUN_1405f5680(Owner_1405f5680* p) { return p->value; }
}   // namespace f4m_1405f5680

// @f4 0x1405f5690
namespace f4m_1405f5690 {
unsigned int FUN_1405f5690(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace f4m_1405f5690

// @f4 0x1405f56a0
namespace f4m_1405f56a0 {
unsigned int FUN_1405f56a0(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace f4m_1405f56a0

// @f4 0x1405f56b0
namespace f4m_1405f56b0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskWordAt1EBy1(const uint16_t* fields) {
    return static_cast<uint32_t>(fields[15]) & 0x1;
}
}   // namespace f4m_1405f56b0

// @f4 0x1405f56c0
namespace f4m_1405f56c0 {
struct Object_1405f56c0
{
    uint32_t FUN_1405f56c0() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 4; // 0x1C
    uint32_t flag : 1;    // bit 4
};

// Returns flag bit 4.
uint32_t Object_1405f56c0::FUN_1405f56c0() const
{
    return flag;
}
}   // namespace f4m_1405f56c0

// @f4 0x1405f56d0
namespace f4m_1405f56d0 {
struct Object_1405f56d0
{
    uint32_t FUN_1405f56d0() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 12; // 0x1C
    uint32_t flag : 1;    // bit 12
};

// Returns flag bit 12.
uint32_t Object_1405f56d0::FUN_1405f56d0() const
{
    return flag;
}
}   // namespace f4m_1405f56d0

// @f4 0x1405f56e0
namespace f4m_1405f56e0 {
struct Object_1405f56e0
{
    uint32_t FUN_1405f56e0() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 7; // 0x1C
    uint32_t flag : 1;    // bit 7
};

// Returns flag bit 7.
uint32_t Object_1405f56e0::FUN_1405f56e0() const
{
    return flag;
}
}   // namespace f4m_1405f56e0

// @f4 0x1405f56f0
namespace f4m_1405f56f0 {
struct FlagHolder {
    uint8_t unk00[0x1c];
    uint32_t flags;  // 1C

    uint32_t FUN_1405f56f0() const;
};

// Returns bit 9 of the flags word.
uint32_t FlagHolder::FUN_1405f56f0() const
{
    return (flags >> 9) & 1;
}
}   // namespace f4m_1405f56f0

// @f4 0x1405f5700
namespace f4m_1405f5700 {
struct Object_1405f5700
{
    uint32_t FUN_1405f5700() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 3; // 0x1C
    uint32_t flag : 1;    // bit 3
};

// Returns flag bit 3.
uint32_t Object_1405f5700::FUN_1405f5700() const
{
    return flag;
}
}   // namespace f4m_1405f5700

// @f4 0x1405f5710
namespace f4m_1405f5710 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1405f5710 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* FUN_1405f5710();
};

void* Cls1405f5710::FUN_1405f5710()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace f4m_1405f5710

// @f4 0x1405f5730
namespace f4m_1405f5730 {
struct Object_1405f5730
{
    uint8_t unk00[0x58];
    uint32_t value; // 0x58
};

// Returns the 32-bit field at offset 0x58.
uint32_t FUN_1405f5730(const Object_1405f5730* object)
{
    return object->value;
}
}   // namespace f4m_1405f5730

// @f4 0x1405f5740
namespace f4m_1405f5740 {
// Reasoned: a typed value (16-bit type at 0x20); the payload at 0x28 for type 0, else -1.
struct FUN_1405f5740_Value
{
    int32_t FUN_1405f5740() const;

    uint8_t  unk00[0x20];
    uint16_t type;  // 0x20
    uint8_t  unk22[6];
    int32_t  value; // 0x28
};

int32_t FUN_1405f5740_Value::FUN_1405f5740() const
{
    return type == 0 ? value : -1;
}
}   // namespace f4m_1405f5740

// @f4 0x1405f5750
namespace f4m_1405f5750 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals0_1405f5750(uint16_t* fields) {
    if (fields[16] == 0x0) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace f4m_1405f5750

// @f4 0x1405f5760
namespace f4m_1405f5760 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_1405f5760(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1405f5760

// @f4 0x1405f5770
namespace f4m_1405f5770 {
struct Obj { char m_pad[1]; };
Obj* FUN_1405f5770(Obj* self) { return (Obj*)((char*)self + 0x190); }
}   // namespace f4m_1405f5770

// @f4 0x1405f5780
namespace f4m_1405f5780 {
struct KeyObject;

struct Entry
{
    const KeyObject* key;
    void* value;
    Entry* next;
};

struct ScatterTable
{
    const void* dispatch;
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool FUN_1405f5780(const KeyObject* const& key) const;
};

bool ScatterTable::FUN_1405f5780(const KeyObject* const& key) const
{
    Entry* result = 0;
    if (entries)
    {
        const KeyObject* wanted = key;
        const uint32_t hash = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(wanted) >> 3);
        const size_t bucket = static_cast<size_t>(capacity - 1) & static_cast<size_t>(hash);
        Entry* entry = entries + bucket;
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == wanted)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            }
            while (entry && entry != chainEnd);
        }
    }
    return result ? true : false;
}
}   // namespace f4m_1405f5780

// @f4 0x1405f57e0
namespace f4m_1405f57e0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_1405f57e0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_1405f57e0(HashTableHeader_1405f57e0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1405f57e0

// @f4 0x1405f58c0
namespace f4m_1405f58c0 {
struct TargetStruct_1405f58c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
    uint16_t unk22;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
};

extern "C" int32_t FUN_1405f58c0(TargetStruct_1405f58c0* self)
{
    if (self->unk20 == 4)
    {
        int32_t val = (int32_t)self->unk30;
        return val & 0x7FFFFFFF;
    }

    return -1;
}
}   // namespace f4m_1405f58c0

// @f4 0x1405f58e0
namespace f4m_1405f58e0 {
struct Obj {
    char m_pad_0x0[0x20];
    unsigned short m_type;
    char m_pad_0x22[0x16];
    int m_value;
};

int FUN_1405f58e0(Obj* self) { return self->m_type == 4 ? self->m_value : 0; }
}   // namespace f4m_1405f58e0

// @f4 0x1405f58f0
namespace f4m_1405f58f0 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1405f58f0 {
    int value;
};

// Returns the object's value field.
int FUN_1405f58f0(Owner_1405f58f0* self) { return self->value; }
}   // namespace f4m_1405f58f0

// @f4 0x1405f5900
namespace f4m_1405f5900 {
struct FUN_1405f5900_Info
{
    uint32_t value;
    uint8_t  unk04[0x24];
};

extern const FUN_1405f5900_Info DAT_143716438[]; // per-type information (40 bytes each)

// Reasoned: the value from the information of this object's type (0x32).
struct FUN_1405f5900_Object
{
    uint32_t FUN_1405f5900() const;

    uint8_t  unk00[0x32];
    uint16_t type; // 0x32
};

uint32_t FUN_1405f5900_Object::FUN_1405f5900() const
{
    return DAT_143716438[type].value;
}
}   // namespace f4m_1405f5900

// @f4 0x1405f5920
namespace f4m_1405f5920 {
class NiAVObject {
public:
    bool FUN_1405f5920();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::FUN_1405f5920()
{
    return flags == 0;
}
}   // namespace f4m_1405f5920

// @f4 0x1405f5930
namespace f4m_1405f5930 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1405f5930 {
    uint8_t unknown0[4];
    int value;
};

// Reads the value through argument 1.
int FUN_1405f5930(Owner_1405f5930* p) { return p->value; }
}   // namespace f4m_1405f5930

// @f4 0x1405f5940
namespace f4m_1405f5940 {
struct Object_1405f5940
{
    uint32_t FUN_1405f5940() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 20; // 0x1C
    uint32_t flag : 1;    // bit 20
};

// Returns flag bit 20.
uint32_t Object_1405f5940::FUN_1405f5940() const
{
    return flag;
}
}   // namespace f4m_1405f5940

// @f4 0x1405f5950
namespace f4m_1405f5950 {
struct Object_1405f5950
{
    uint32_t FUN_1405f5950() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 13; // 0x1C
    uint32_t flag : 1;    // bit 13
};

// Returns flag bit 13.
uint32_t Object_1405f5950::FUN_1405f5950() const
{
    return flag;
}
}   // namespace f4m_1405f5950

// @f4 0x1405f5960
namespace f4m_1405f5960 {
// src: RTTI (class key)
class BGSBaseAlias;


// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10830(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the force-to-alias hash table.  src: reasoned (key, value, next: 24 bytes)
struct ForceToAliasEntry {
    const BGSBaseAlias* key;
    uint32_t value;
    ForceToAliasEntry* next;
};

// A hash table from base alias to force to alias.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct ForceToAliasMap {
    ForceToAliasEntry* Find(const BGSBaseAlias* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        ForceToAliasEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ForceToAliasEntry* sentinel;
    uint64_t pad20;
    ForceToAliasEntry* entries;
};

// The force to alias of each base alias.  src: reasoned (read by QForceToAlias)
extern ForceToAliasMap DAT_143714130;

// src: RTTI
class BGSBaseAlias {
public:
    uint32_t QForceToAlias() const;
};

// The force to alias of this base alias, or 0xFFFFFFFF when it has none.  src: modding community (Buffout 4 PDB)
uint32_t BGSBaseAlias::QForceToAlias() const
{
    uint32_t result = 0xFFFFFFFF;
    ForceToAliasEntry* entry = DAT_143714130.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_1405f5960

// @f4 0x1405f5d90
namespace f4m_1405f5d90 {
struct HandleObject {
    virtual ~HandleObject();
    virtual void DeleteThis();
    long references;

    void Release()
    {
        const uint32_t remaining = _InterlockedExchangeAdd(&references, -1) - 1;
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};

struct Form;
struct ObjectReference;
struct FormMethods {
    void* baseMethods[51];
    ObjectReference* (*AsReference)(Form*);
};
struct Form {
    const FormMethods* methods;
};
struct ObjectReference : Form {
    unsigned char formState[0x18];
    HandleObject handle;
};
struct ReferencePointer {
    ObjectReference* reference;

    void Reset(ObjectReference* resolved)
    {
        ObjectReference* previous = reference;
        if (previous != resolved) {
            if (resolved)
                _InterlockedIncrement(&resolved->handle.references);
            reference = resolved;
            if (previous)
                previous->handle.Release();
        }
    }
};
struct ReferenceResolver {
    unsigned char resolverState[0x88];
    ObjectReference* cached;
    uint32_t formId;

    void FUN_1405f5d90(ReferencePointer& result);
};

Form* FUN_140152c90(uint32_t formId);

void ReferenceResolver::FUN_1405f5d90(ReferencePointer& result)
{
    Form* form = FUN_140152c90(formId);
    ObjectReference* resolved = form ? form->methods->AsReference(form) : 0;
    result.Reset(resolved);
    cached = result.reference;
}
}   // namespace f4m_1405f5d90

// @f4 0x1405f5e50
namespace f4m_1405f5e50 {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool FUN_141b11a60(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
};

// Moves the items into a block with room for minCount (local or on the heap).  src: modding community (Buffout 4 PDB)
template <>
bool BSTSmallArrayHeapAllocator<4>::Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
{
    return FUN_141b11a60(minCount, frontCount, shiftCount, backCount, itemSize, 4);
}
}   // namespace f4m_1405f5e50

// @f4 0x1405f5e80
namespace f4m_1405f5e80 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_1405f5e80(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_1405f5e80
