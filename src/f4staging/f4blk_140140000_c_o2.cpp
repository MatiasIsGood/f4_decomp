// src/f4staging/f4blk_140140000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// @f4 0x14014c030
namespace f4m_14014c030 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_14014c030(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_14014c030(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 88);
}
}   // namespace f4m_14014c030

// @f4 0x14014c0a0
namespace f4m_14014c0a0 {
// The map's key type.  src: RTTI (NiTMapItem<TESForm*, bool>)
class TESForm;

// Stand-in for NiTMapBase<DFALL<NiTMapItem<TESForm*, bool>>, TESForm*, bool>,
// modelling only its key-equality virtual (vtable slot 2).  src: RTTI (class key)
class NiTMapBase_TESForm_bool {
public:
    // src: reasoned name (Gamebryo NiTMapBase key-equality virtual; RTTI owner)
    virtual bool CompareKeys(TESForm* lhs, TESForm* rhs);
};

// Reports whether two map keys are the same form.
bool NiTMapBase_TESForm_bool::CompareKeys(TESForm* lhs, TESForm* rhs) {
    return lhs == rhs;
}
}   // namespace f4m_14014c0a0

// @f4 0x14014c0b0
namespace f4m_14014c0b0 {
unsigned int FUN_14014c0b0(char* apThis, unsigned __int64 auiKey)
{
	return static_cast<unsigned int>(auiKey % *reinterpret_cast<unsigned int*>(apThis + 8));
}
}   // namespace f4m_14014c0b0

// @f4 0x14014c0c0
namespace f4m_14014c0c0 {
extern "C" void FUN_141b10d10(BSTArrayBase* self, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

struct Array_14014c0c0 {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    uint8_t unk10[0x3F8];
    BSTArrayBase base;
};

extern "C" void FUN_14014c0c0(Array_14014c0c0* self, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    void* items;
    if ((self->flags & 0x80000000U) != 0) {
        items = &self->data;
    } else {
        items = self->data;
    }
    FUN_141b10d10(&self->base, items, destIndex, srcIndex, count, 8);
}
}   // namespace f4m_14014c0c0

// @f4 0x14014c100
namespace f4m_14014c100 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

class TESForm;
template <class Key, class Value>
class NiTMap;

template <class Key, class Value>
class NiTMapItem {
public:
    NiTMapItem* next;
    Key first;
    Value second;
};

// src: RTTI and modding community, map item allocation.
NiTMapItem<TESForm*, bool>* FUN_14014c100(NiTMap<TESForm*, bool>*)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return static_cast<NiTMapItem<TESForm*, bool>*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(NiTMapItem<TESForm*, bool>), 0, false));
}
}   // namespace f4m_14014c100

// @f4 0x14014c140
namespace f4m_14014c140 {
void FUN_14014c140()
{
}
}   // namespace f4m_14014c140

// @f4 0x14014c150
namespace f4m_14014c150 {
int FUN_14014c150(int* record)
{
    return record[2];
}
}   // namespace f4m_14014c150

// @f4 0x14014c160
namespace f4m_14014c160 {
unsigned FUN_14014c160(unsigned* value) {
    return *value & 0x7FFFFFFFu;
}
}   // namespace f4m_14014c160

// @f4 0x14014c170
namespace f4m_14014c170 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14014c170 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* FUN_14014c170();
};

void* Cls14014c170::FUN_14014c170()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace f4m_14014c170

// @f4 0x14014c190
namespace f4m_14014c190 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14014c190 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* FUN_14014c190();
};

void* Cls14014c190::FUN_14014c190()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace f4m_14014c190

// @f4 0x14014c1b0
namespace f4m_14014c1b0 {
struct Record_14014c1b0
{
    unsigned __int64 unk00;
    unsigned int flags;
};
unsigned char FUN_14014c1b0(const Record_14014c1b0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 9);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14014c1b0

// @f4 0x14014c1c0
namespace f4m_14014c1c0 {
void* FUN_14014c1c0(void* owner)
{
    return owner;
}
}   // namespace f4m_14014c1c0

// @f4 0x14014c1d0
namespace f4m_14014c1d0 {
// Returns its argument unchanged.
void* FUN_14014c1d0(void* value)
{
    return value;
}
}   // namespace f4m_14014c1d0

// @f4 0x14014c1e0
namespace f4m_14014c1e0 {
// src: reasoned name

extern unsigned char DAT_1436d64f4[];

void* FUN_14014c1e0()
{
    return DAT_1436d64f4;
}
}   // namespace f4m_14014c1e0

// @f4 0x14014c1f0
namespace f4m_14014c1f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14014c1f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14014c1f0

// @f4 0x14014c200
namespace f4m_14014c200 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14014c200(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14014c200

// @f4 0x14014c210
namespace f4m_14014c210 {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint16_t unk0C;
};

unsigned int FUN_14014c210(UnkObject* self) {
    return self->unk0C;
}
}   // namespace f4m_14014c210

// @f4 0x14014c280
namespace f4m_14014c280 {
// Element of the hashed array (0x18 bytes).
struct Node14014c280 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls14014c280 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node14014c280* f20;     // +0x20 data

    void FUN_14014c280();
};

extern void* FUN_141b13f70(void*, uint64_t, int);
extern void FUN_141b10830(int*, void*, int);
extern void FUN_14014c4f0(Cls14014c280*, Node14014c280*, int, Node14014c280*);
extern void FUN_141b14580(void*, void*);

void Cls14014c280::FUN_14014c280()
{
    uint32_t count = f04;
    Node14014c280* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node14014c280* data = (Node14014c280*)FUN_141b13f70(f18, (uint64_t)cap * sizeof(Node14014c280), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node14014c280* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node14014c280* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                FUN_141b10830(&h, p->key, 0);
                FUN_14014c4f0(this, f20, h, p);
            }
            ++p;
        }
        FUN_141b14580(f18, old);
    }
}
}   // namespace f4m_14014c280

// @f4 0x14014c350
namespace f4m_14014c350 {
// src: New Vegas Hash-map clear; second address reference.
struct MapEntry
{
    MapEntry* next;
};
struct PointerMap
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10(MapEntry*);
    virtual void vf14();
    virtual void vf18(MapEntry*);

    unsigned int unk04;
    MapEntry** unk08;
    int unk0C;

    void __thiscall FUN_14014c350();
};
void __thiscall PointerMap::FUN_14014c350()
{
    unsigned int index;

    for (index = 0; index < this->unk04; ++index)
    {
        while (this->unk08[index] != 0)
        {
            MapEntry* item = this->unk08[index];
            this->unk08[index] = this->unk08[index]->next;
            this->vf10(item);
            this->vf18(item);
        }
    }

    this->unk0C = 0;
}
}   // namespace f4m_14014c350

// @f4 0x14014c400
namespace f4m_14014c400 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSize8_14014c400(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x408);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0x8);
    entries->size -= count;
}
}   // namespace f4m_14014c400

// @f4 0x14014c4a0
namespace f4m_14014c4a0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_14014c4a0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14014c4a0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_14014c4a0

// @f4 0x14014c4f0
namespace f4m_14014c4f0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_14014bf30(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14014c4f0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_14014bf30(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_14014c4f0

// @f4 0x14014c640
namespace f4m_14014c640 {
// Reference: FNV nitmapbase.cpp insertion; target key is 64-bit and value is one byte.
struct Node {Node* next;unsigned __int64 key;unsigned char value;};
struct Map {virtual void slot0();virtual unsigned int Hash(unsigned __int64);virtual bool Equals(unsigned __int64,unsigned __int64);virtual void Initialize(Node*,unsigned __int64,unsigned char);virtual void slot4();virtual Node* Allocate();unsigned int buckets;Node** table;unsigned int count;void FUN_14014c640(unsigned __int64,unsigned char);};
void Map::FUN_14014c640(unsigned __int64 key,unsigned char value){unsigned int index=Hash(key);Node* item=table[index];while(item){if(Equals(key,item->key)){item->value=value;return;}item=item->next;}item=Allocate();Initialize(item,key,value);item->next=table[index];table[index]=item;++count;}
}   // namespace f4m_14014c640

// @f4 0x14014c710
namespace f4m_14014c710 {
struct HashMap_14014c710
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14014ae40(HashMap_14014c710* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14014c280(HashMap_14014c710* map);

void FUN_14014c710(HashMap_14014c710* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14014ae40(map, map->entries, keyHash, key, value, &result))
        FUN_14014c280(map);
}
}   // namespace f4m_14014c710

// @f4 0x14014c800
namespace f4m_14014c800 {
// src: RTTI vtable NiTMapBase_VDFALL_VNiTMapItem_PEAVTESForm slot 3

struct NiTMapItemStore
{
    char pad[8];
    void* value;
    uint8_t flag;
};

void NiTMapBase_VDFALL_VNiTMapItem_PEAVTESForm_vf3(void* self, NiTMapItemStore* item, void* value, bool flag)
{
    item->value = value;
    item->flag = flag;
}
}   // namespace f4m_14014c800

// @f4 0x14014c810
namespace f4m_14014c810 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14014c810(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14014c810

// @f4 0x14014c830
namespace f4m_14014c830 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_14014c830(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_14014c830

// @f4 0x14014c890
namespace f4m_14014c890 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int FUN_14014c890(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_14014c890

// @f4 0x14014c8d0
namespace f4m_14014c8d0 {
// The sub-object initialiser.  src: reasoned name
extern "C" void FUN_1407253a0(void* aSub);

// The AI form.  src: RTTI (??_7TESAIForm@@6B@)
class TESAIForm
{
public:
    TESAIForm();
    virtual void Slot00();

    volatile unsigned int m_u8;     // 0x08
    unsigned int m_u0c;    // 0x0c
    unsigned short m_w10;  // 0x10
    char pad012[0x06];     // 0x12
    char m_sub18[0x08];    // 0x18
};

// Initialises the AI form.
// src: reasoned name
TESAIForm::TESAIForm()
{
    FUN_1407253a0(&m_sub18);
    m_u8 = (m_u8 & 0xffe06010) | 0x6010;
    m_u0c = 0;
    m_w10 = 0;
}
}   // namespace f4m_14014c8d0

// @f4 0x14014c920
namespace f4m_14014c920 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18_Object k18;
};

extern void* DAT_142c58bb8[];
extern void* DAT_142c4bf38[];
void FUN_140725950(void*);
void FUN_1407253c0(void*);

void FUN_14014c920(Object* apThis)
{
	apThis->pVtable = DAT_142c58bb8;
	FUN_140725950(&apThis->k18);
	FUN_1407253c0(&apThis->k18);
	apThis->pVtable = DAT_142c4bf38;
}
}   // namespace f4m_14014c920

// @f4 0x14014c970
namespace f4m_14014c970 {
// Gives a new AI form component its default AI data: confidence 4 and morality 3, everything else zero.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the AI data after CommonLibF4 FormComponents.h.
struct AIDATA_GAME
{
    uint32_t aggression : 2;
    uint32_t confidence : 3;
    uint32_t energy : 8;
    uint32_t morality : 2;
    uint32_t unused : 3;
    uint32_t assistance : 2;
    uint32_t useAggroRadius : 1;
    uint16_t aggroRadius[3];
    uint32_t noSlowApproach : 1;
};

// src: RTTI (TESAIForm)
class TESAIForm
{
public:
    virtual ~TESAIForm();
    void FUN_14014c970();   // InitializeDataComponent (src: CommonLibF4 FormComponents.h)

    AIDATA_GAME aiData;
};

void TESAIForm::FUN_14014c970()
{
    aiData.aggression = 0;
    aiData.confidence = 4;
    aiData.energy = 0;
    aiData.morality = 3;
    aiData.unused = 0;
    aiData.assistance = 0;
    aiData.useAggroRadius = 0;
    aiData.aggroRadius[0] = 0;
    aiData.aggroRadius[1] = 0;
    aiData.aggroRadius[2] = 0;
}
}   // namespace f4m_14014c970

// @f4 0x14014c990
namespace f4m_14014c990 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_140725950(void*);

void FUN_14014c990(Object* apArg1)
{
    FUN_140725950(&apArg1->m18);
}
}   // namespace f4m_14014c990

// @f4 0x14014c9a0
namespace f4m_14014c9a0 {
// Copies the AI data and the package list of another AI component.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

class TESForm;

// src: CommonLibF4 FormComponents.h (BaseFormComponent slots 00-06)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();                                                  // 00
    virtual uint32_t GetFormComponentType() const;                                 // 01
    virtual void InitializeDataComponent() = 0;                                    // 02
    virtual void ClearDataComponent() = 0;                                         // 03
    virtual void InitComponent();                                                  // 04
    virtual void CopyComponent(BaseFormComponent* copy);                           // 06
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);           // 05
};

// src: CommonLibF4 FormComponents.h (AIDATA_GAME is 0x10 bytes of bit-fields and values)
struct AIDATA_GAME
{
    unsigned char unknown000[0x10];
};

// src: CommonLibF4 FormComponents.h (PackageList, a list of packages)
class PackageList
{
public:
    void FUN_140725c90(const PackageList& other);   // copies another list

    unsigned char unknown000[0x10];
};

// src: RTTI (TESAIForm), members after CommonLibF4 FormComponents.h
class TESAIForm : public BaseFormComponent
{
public:
    void InitializeDataComponent();
    void ClearDataComponent();
    void CopyComponent(BaseFormComponent* copy);   // src: CommonLibF4 FormComponents.h (BaseFormComponent slot 06; vtable from the f4decomp symbol map)

    AIDATA_GAME aiData;      // 08
    PackageList aiPackList;  // 18
};

void TESAIForm::CopyComponent(BaseFormComponent* copy)
{
    TESAIForm* other = dynamic_cast<TESAIForm*>(copy);
    if (other)
    {
        memcpy_s(&aiData, sizeof(aiData), &other->aiData, sizeof(aiData));
        aiPackList.FUN_140725c90(other->aiPackList);
    }
}
}   // namespace f4m_14014c9a0

// @f4 0x14014ca10
namespace f4m_14014ca10 {
// Clears the AI form's package list unless the global switch at DAT_1436d6620 is set.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern bool DAT_1436d6620;

// src: CommonLibF4 FormComponents.h (PackageList, a list of packages)
class PackageList
{
public:
    void FUN_140725a00();

    unsigned char unknown000[0x10];
};

// src: RTTI (BaseFormComponent)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// src: RTTI (TESAIForm), members after CommonLibF4 FormComponents.h
class TESAIForm : public BaseFormComponent
{
public:
    void FUN_14014ca10();   // BaseFormComponent slot 04 of the symbol map's TESAIForm vtable

    unsigned char unknown008[0x10];   // aiData (AIDATA_GAME)
    PackageList aiPackList;           // 18
};

void TESAIForm::FUN_14014ca10()
{
    if (!DAT_1436d6620)
        aiPackList.FUN_140725a00();
}
}   // namespace f4m_14014ca10

// @f4 0x14014ca30
namespace f4m_14014ca30 {
extern "C" {
    extern void* DAT_142c18048;
}

typedef size_t (*memcpy_s_t)(void* dest, size_t destSize, const void* src, size_t count);

extern "C" void FUN_14014ca30(void* rcx, void* rdx, void* r8, uint32_t r9d)
{
    void* dest = (void*)((uintptr_t)rcx + 8);
    void* src = (void*)((uintptr_t)rdx + 8);
    uint32_t count = 0x10;
    uint32_t destSize = 0x10;

    memcpy_s_t memcpy_s = (memcpy_s_t)DAT_142c18048;
    memcpy_s(dest, destSize, src, count);
}
}   // namespace f4m_14014ca30

// @f4 0x14014ca50
namespace f4m_14014ca50 {
// src: reasoned name

void* FUN_140725c90(void*, void*);

void* FUN_14014ca50(char* rcx, char* rdx)
{
    return FUN_140725c90(rcx + 24, rdx + 24);
}
}   // namespace f4m_14014ca50

// @f4 0x14014ca70
namespace f4m_14014ca70 {
unsigned FUN_14014ca70(unsigned* values) {
    return values[2] & 3u;
}
}   // namespace f4m_14014ca70

// @f4 0x14014ca80
namespace f4m_14014ca80 {
class DispatchInterface14014ca80_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

void FUN_14014ca80(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) & 0xfffffffcu);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) | (static_cast<uint32_t>(static_cast<uint8_t>(arg2)) & 3));
    if (static_cast<uint8_t>(arg3) == 0) {
        return;
    }
    if ((arg1 + 0xffffffffffffff08ULL) == 0) {
        return;
    }
    reinterpret_cast<DispatchInterface14014ca80_23*>((arg1 + 0xffffffffffffff08ULL))->Invoke(8);
    return;
}
}   // namespace f4m_14014ca80

// @f4 0x14014cab0
namespace f4m_14014cab0 {
// An object with packed flags at +0x8.  src: reasoned name
struct Flags {
    char unknown000[0x8];
    uint32_t bits;

    uint32_t FUN_14014cab0() const;
};

// The 2-bit field at bit 18.
uint32_t Flags::FUN_14014cab0() const
{
    return (bits >> 18) & 3;
}
}   // namespace f4m_14014cab0

// @f4 0x14014cac0
namespace f4m_14014cac0 {
class DispatchInterface14014cac0_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_14014cac0(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) & 0xfff3ffffu);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) | ((static_cast<uint32_t>(static_cast<uint8_t>(arg2)) & 3) << 0x12));
    if ((arg1 + 0xffffffffffffff08ULL) == 0) {
        return static_cast<uint64_t>(((static_cast<uint32_t>(static_cast<uint8_t>(arg2)) & 3) << 0x12));
    }
    return reinterpret_cast<DispatchInterface14014cac0_24*>((arg1 + 0xffffffffffffff08ULL))->Invoke(8);
}
}   // namespace f4m_14014cac0

// @f4 0x14014caf0
namespace f4m_14014caf0 {
extern "C" {
    extern void* DAT_1436d65f0[];
}

float FUN_14014caf0(void* rcx) {
    struct Target {
        uint64_t unk00;
        float val;
    };
    struct Input {
        uint8_t unk00[8];
        uint32_t val08;
    };
    Input* input = (Input*)rcx;
    uint32_t val = input->val08;
    void* ptr = DAT_1436d65f0[(val >> 2) & 7];
    Target* target = (Target*)ptr;
    return target->val;
}
}   // namespace f4m_14014caf0

// @f4 0x14014cb20
namespace f4m_14014cb20 {
// The confidence setting's value for a level below 5 (the settings at DAT_1436d65f0); 0 for any other level.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 Settings.h (SETTING_VALUE)
union SETTING_VALUE
{
    int8_t c;
    bool b;
    float f;
    uint8_t h;
    int32_t i;
    char* s;
    uint32_t u;
    uint32_t r;
    uint32_t a;
};

// src: RTTI (Setting), members and getters after CommonLibF4 Settings.h
class Setting
{
public:
    virtual ~Setting();

    float GetFloat() const { return _value.f; }
    uint32_t GetUInt() const { return _value.u; }

    SETTING_VALUE _value;   // 08
    const char* _key;       // 10
};

extern Setting* DAT_1436d65f0[5];

// src: RTTI (BaseFormComponent)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// src: RTTI (TESAIForm; BaseFormComponent first)
class TESAIForm : public BaseFormComponent
{
public:
    static float FUN_14014cb20(uint8_t level);
};

float TESAIForm::FUN_14014cb20(uint8_t level)
{
    if (level >= 5)
        return 0.0f;
    return DAT_1436d65f0[level]->GetFloat();
}
}   // namespace f4m_14014cb20

// @f4 0x14014cb50
namespace f4m_14014cb50 {
extern const float DAT_142c4b1b4;  // maximum
extern const float DAT_142c48d60;  // 1.0

struct CurveKey
{
	uint64_t unk00;  // 00
	float    value;  // 08
};

extern CurveKey* DAT_1436d65f0[];

inline float FloorValue(float a_value)
{
	float truncated = static_cast<float>(static_cast<int32_t>(a_value));
	return a_value - truncated >= 0.0f ? truncated : truncated - DAT_142c48d60;
}

inline float CeilValue(float a_value)
{
	float result = static_cast<float>(static_cast<int32_t>(a_value));
	if (!(result - a_value >= 0.0f))
		result += DAT_142c48d60;
	return result;
}

float FUN_14014cb50(float a_time)
{
	if (a_time > DAT_142c4b1b4)
		a_time = DAT_142c4b1b4;
	else if (!(a_time >= 0.0f))
		a_time = 0.0f;
	uint32_t low = static_cast<uint32_t>(FloorValue(a_time));
	uint32_t high = static_cast<uint32_t>(CeilValue(a_time));
	float lowValue = DAT_1436d65f0[low]->value;
	float highValue = DAT_1436d65f0[high]->value;
	return lowValue + (highValue - lowValue) * (a_time - static_cast<float>(low));
}
}   // namespace f4m_14014cb50

// @f4 0x14014cbf0
namespace f4m_14014cbf0 {
// An object with packed flags at +0x8.  src: reasoned name
struct Flags {
    char unknown000[0x8];
    uint32_t bits;

    uint32_t FUN_14014cbf0() const;
};

// The 3-bit field at bit 2.
uint32_t Flags::FUN_14014cbf0() const
{
    return (bits >> 2) & 7;
}
}   // namespace f4m_14014cbf0

// @f4 0x14014cc00
namespace f4m_14014cc00 {
// The object whose flag word is updated.  src: reasoned name
struct Flagged {
    char pad00[0x08];
    uint32_t flags;  // +0x08
};

// The base object reached by backing up 0xF8 bytes.  src: reasoned name
struct Base {
    void** vtbl;  // +0x00
};

typedef void (*BaseSlot13)(Base*, int);

// Sets the mode bits and forwards to the base object when requested.
// src: reasoned name
void FUN_14014cc00(Flagged* self, uint8_t mode, bool apply)
{
    self->flags = (self->flags & 0xFFFFFFE3u) |
                  ((static_cast<uint32_t>(mode) & 7u) << 2);

    if (apply)
    {
        Base* base = reinterpret_cast<Base*>(reinterpret_cast<char*>(self) - 0xF8);
        if (base != NULL)
        {
            void** vtbl = base->vtbl;
            BaseSlot13 call = reinterpret_cast<BaseSlot13>(vtbl[13]);
            call(base, 8);
        }
    }
}
}   // namespace f4m_14014cc00

// @f4 0x14014cc40
namespace f4m_14014cc40 {
unsigned FUN_14014cc40(unsigned* values) {
    return values[2] >> 5;
}
}   // namespace f4m_14014cc40

// @f4 0x14014cc50
namespace f4m_14014cc50 {
// Only the slot this file needs is named; the earlier ones keep the layout.
class TESForm {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void AddChange(uint32_t changeFlags);  // 13
};

// The AI settings of an actor base.  src: RTTI (TESAIForm); bit widths from the setters next to this one
struct AIDATA {
    uint32_t aggression : 2;
    uint32_t confidence : 3;
    uint32_t energyLevel : 8;
};

// src: RTTI
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// src: RTTI
class TESAIForm : public BaseFormComponent {
public:
    void SetEnergyLevel(uint8_t energyLevel, bool markChanged);

    AIDATA aiData;  // 08
};

// The earlier part of TESActorBase (TESForm and the components before TESAIForm), as one block.
class TESActorBaseHead : public TESForm {
public:
    char m_pad08[0xf0];
};

// src: RTTI; TESAIForm sits at +0xF8.
class TESActorBase : public TESActorBaseHead, public TESAIForm {
public:
    enum ChangeFlags {
        CHANGE_ACTOR_BASE_AIDATA = 1 << 3
    };
};

// src: reasoned name (third AIDATA field after aggression and confidence; the actor base default writes 50)
void TESAIForm::SetEnergyLevel(uint8_t energyLevel, bool markChanged)
{
    aiData.energyLevel = energyLevel;
    if (markChanged) {
        TESActorBase* actorBase = static_cast<TESActorBase*>(this);
        if (actorBase)
            actorBase->AddChange(TESActorBase::CHANGE_ACTOR_BASE_AIDATA);
    }
}
}   // namespace f4m_14014cc50

// @f4 0x14014cc90
namespace f4m_14014cc90 {
class ModeOwner_14014cc90
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Refresh(int32_t mode);

    uint32_t flags;
};

void FUN_14014cc90(ModeOwner_14014cc90* owner, uint8_t mode, bool notify)
{
    if (mode >= 4)
        return;

    owner->flags &= 0xFFFF9FFF;
    owner->flags |= (uint32_t)(mode & 3) << 13;

    if (notify)
    {
        ModeOwner_14014cc90* self = (ModeOwner_14014cc90*)((uint8_t*)owner - 0xF8);
        if (self != 0)
            self->Refresh(8);
    }
}
}   // namespace f4m_14014cc90

// @f4 0x14014ccd0
namespace f4m_14014ccd0 {
// src: PC_PDB_2019 0x14014ccd0

struct TESForm_14014ccd0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void SetChanged(uint32_t flags);
};

struct AIData_14014ccd0 {
    uint8_t aggro;
    uint8_t confidence;
    uint8_t energy;
    uint8_t responsibility;
    uint8_t unk04;
    uint8_t mood;
    uint8_t aggroRadiusBehavior;
    uint8_t unk07;
    uint32_t radii[3];
    uint8_t noSlowApproach;
};

struct TESAIForm_14014ccd0 {
    uint8_t unk00[8];
    uint32_t aggro : 2;
    uint32_t confidence : 3;
    uint32_t energy : 8;
    uint32_t responsibility : 2;
    uint32_t unkBit15 : 3;
    uint32_t mood : 2;
    uint32_t aggroRadiusBehavior : 1;
    uint32_t unkBit21 : 11;
    uint16_t radii[3];
    uint8_t unk12[2];
    uint32_t noSlowApproach : 1;

    void SetAIData(const AIData_14014ccd0* data);
};

void TESAIForm_14014ccd0::SetAIData(const AIData_14014ccd0* data) {
    if (!data) {
        return;
    }
    TESForm_14014ccd0* form = (TESForm_14014ccd0*)((uintptr_t)this - 0xF8);
    aggro = data->aggro;
    if (form) {
        form->SetChanged(8);
    }
    mood = data->mood;
    if (form) {
        form->SetChanged(8);
    }
    confidence = data->confidence;
    if (form) {
        form->SetChanged(8);
    }
    energy = data->energy;
    if (form) {
        form->SetChanged(8);
    }
    if (data->responsibility < 4) {
        responsibility = data->responsibility;
        if (form) {
            form->SetChanged(8);
        }
    }
    aggroRadiusBehavior = data->aggroRadiusBehavior;
    if (form) {
        form->SetChanged(8);
    }
    noSlowApproach = data->noSlowApproach;
    for (int i = 0; i < 3; ++i) {
        uint32_t r = data->radii[i];
        radii[i] = (uint16_t)(r < 0xFFFF ? r : 0xFFFF);
        if (form) {
            form->SetChanged(8);
        }
    }
    if (confidence >= 5) {
        confidence = 0;
    }
}
}   // namespace f4m_14014ccd0

// @f4 0x14014ce70
namespace f4m_14014ce70 {
struct Object_14014ce70
{
    uint32_t FUN_14014ce70() const;

    uint8_t unk00[0x8];
    uint32_t unkBits : 20; // 0x08
    uint32_t flag : 1;    // bit 20
};

// Returns flag bit 20.
uint32_t Object_14014ce70::FUN_14014ce70() const
{
    return flag;
}
}   // namespace f4m_14014ce70

// @f4 0x14014ce80
namespace f4m_14014ce80 {
class DispatchInterface14014ce80_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_14014ce80(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) & 0xffefffffu);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) | ((static_cast<uint32_t>(static_cast<uint8_t>(arg2)) & 1) << 0x14));
    if ((arg1 + 0xffffffffffffff08ULL) == 0) {
        return static_cast<uint64_t>(((static_cast<uint32_t>(static_cast<uint8_t>(arg2)) & 1) << 0x14));
    }
    return reinterpret_cast<DispatchInterface14014ce80_24*>((arg1 + 0xffffffffffffff08ULL))->Invoke(8);
}
}   // namespace f4m_14014ce80

// @f4 0x14014ceb0
namespace f4m_14014ceb0 {
unsigned FUN_14014ceb0(unsigned* values) {
    return values[5] & 1u;
}
}   // namespace f4m_14014ceb0

// @f4 0x14014cec0
namespace f4m_14014cec0 {
struct Object;

struct Object
{
	char pad00[0x14];
	unsigned int u14;
};



void FUN_14014cec0(Object* apThis, unsigned char auiArg1)
{
	apThis->u14 = apThis->u14 & 0xfffffffe;
	apThis->u14 = apThis->u14 | ((unsigned char)auiArg1 & 1);
}
}   // namespace f4m_14014cec0

// @f4 0x14014cee0
namespace f4m_14014cee0 {
uint16_t FUN_14014cee0(const void* table, uint32_t index)
{
    const char* data = static_cast<const char*>(table);
    const uint16_t* entries = reinterpret_cast<const uint16_t*>(data + 12);
    return entries[index];
}
}   // namespace f4m_14014cee0

// @f4 0x14014cef0
namespace f4m_14014cef0 {
extern "C" void FUN_14014cef0(void* self, uint32_t index, uint32_t value)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    uint16_t clamped = 0xFFFFU;
    if (value < 0xFFFFU)
        clamped = static_cast<uint16_t>(value);
    *reinterpret_cast<uint16_t*>(base + (static_cast<uint64_t>(index) * 2) + 0xC) = clamped;
    if (self != nullptr) {
        uint8_t* obj = base - 0xF8;
        if (obj != nullptr) {
            void** vtable = *reinterpret_cast<void***>(obj);
            typedef void (*Func)(void*, uint32_t);
            Func fn = reinterpret_cast<Func>(vtable[0xD]);
            fn(obj, 8);
        }
    }
}
}   // namespace f4m_14014cef0

// @f4 0x14014cf30
namespace f4m_14014cf30 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_1407253f0(void*);

void FUN_14014cf30(Object* apArg1)
{
    FUN_1407253f0(&apArg1->m18);
}
}   // namespace f4m_14014cf30

// @f4 0x14014cf40
namespace f4m_14014cf40 {
class EntryList;

extern void FUN_140725410(EntryList* entries, void* item);

void FUN_14014cf40(void* record, void* item)
{
    char* data = static_cast<char*>(record);
    EntryList* entries = reinterpret_cast<EntryList*>(data + 0x18);
    FUN_140725410(entries, item);
}
}   // namespace f4m_14014cf40

// @f4 0x14014cf50
namespace f4m_14014cf50 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_1407254d0(void*);

void FUN_14014cf50(Object* apArg1)
{
    FUN_1407254d0(&apArg1->m18);
}
}   // namespace f4m_14014cf50

// @f4 0x14014cf60
namespace f4m_14014cf60 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_1407256d0(void*);

void FUN_14014cf60(Object* apArg1)
{
    FUN_1407256d0(&apArg1->m18);
}
}   // namespace f4m_14014cf60

// @f4 0x14014cf70
namespace f4m_14014cf70 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_140725920(void*);

void FUN_14014cf70(Object* apArg1)
{
    FUN_140725920(&apArg1->m18);
}
}   // namespace f4m_14014cf70

// @f4 0x14014cf80
namespace f4m_14014cf80 {
// The record that holds the part at 0xf8 (virtual 0x68).
class FUN_14014cf80_Outer
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();    virtual void Run();
};

struct FUN_14014cf80_Inner;

// Reasoned: runs the record a part belongs to (both may be NULL).
void FUN_14014cf80(FUN_14014cf80_Inner* part)
{
    if (part)
    {
        FUN_14014cf80_Outer* outer = reinterpret_cast<FUN_14014cf80_Outer*>(reinterpret_cast<char*>(part) - 0xf8);
        if (outer)
            outer->Run();
    }
}
}   // namespace f4m_14014cf80

// @f4 0x14014cfa0
namespace f4m_14014cfa0 {
// addr: 0x14014cfa0
// src: reasoned layout, PC_PDB_2019 0x14014cfa0

struct AIDATA_GAME_14014cfa0
{
    unsigned int aggression : 2;
    unsigned int confidence : 3;
    unsigned int energyLevel : 8;
    unsigned int morality : 2;
    unsigned int mood : 3;
    unsigned int assistance : 2;
    unsigned int aggroRadiusBehavior : 1;
    unsigned short aggroRadius[3];
    unsigned int noSlowApproach : 1;
};

struct AIDATA_SAVE_14014cfa0
{
    unsigned char aggression;
    unsigned char confidence;
    unsigned char energyLevel;
    unsigned char morality;
    unsigned char mood;
    unsigned char assistance;
    unsigned char aggroRadiusBehavior;
    unsigned int aggroRadius[3];
    bool noSlowApproach;
};

struct PackageList_14014cfa0
{
    void* head;
    void* next;
};

struct SaveBufferLayout_14014cfa0
{
    unsigned char pad[0x18];
    unsigned char flags[8];
};

class BGSSaveGameBuffer : public SaveBufferLayout_14014cfa0
{
public:

    bool GetFlag(unsigned int auiBit) const
    {
        return ((*(const unsigned int*)(flags + (auiBit >> 3))) >> (auiBit & 7)) & 1;
    }

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta);
};

struct TESAIFormLayout_14014cfa0
{
    void* vtbl;
    AIDATA_GAME_14014cfa0 AIData;
    PackageList_14014cfa0 AIPackList;
};

class TESAIForm : public TESAIFormLayout_14014cfa0
{
public:

    void FUN_14014cfa0(BGSSaveGameBuffer* apSaveGameBuffer);
};

void TESAIForm::FUN_14014cfa0(BGSSaveGameBuffer* apSaveGameBuffer)
{
    if (apSaveGameBuffer->GetFlag(27))
    {
        AIDATA_SAVE_14014cfa0 data;
        data.aggression = AIData.aggression;
        data.confidence = AIData.confidence;
        data.energyLevel = AIData.energyLevel;
        data.morality = AIData.morality;
        data.mood = AIData.mood;
        data.assistance = AIData.assistance;
        data.aggroRadiusBehavior = AIData.aggroRadiusBehavior;
        data.aggroRadius[0] = AIData.aggroRadius[0];
        data.aggroRadius[1] = AIData.aggroRadius[1];
        data.aggroRadius[2] = AIData.aggroRadius[2];
        data.noSlowApproach = AIData.noSlowApproach;
        apSaveGameBuffer->SaveDataEndian(&data, sizeof(data), 1, 0);
    }
}
}   // namespace f4m_14014cfa0
