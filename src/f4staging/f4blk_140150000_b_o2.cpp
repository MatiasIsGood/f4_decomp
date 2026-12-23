// src/f4staging/f4blk_140150000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>

// @f4 0x14015b040
namespace f4m_14015b040 {
// src: FO4 RTTI identifies BaseFormComponent and TESImageSpaceModifiableForm.
class BaseFormComponent{public:virtual ~BaseFormComponent();};class TESImageSpaceModifiableForm:public BaseFormComponent{public:void* imageSpace;void FUN_14015b040(BaseFormComponent*);};void TESImageSpaceModifiableForm::FUN_14015b040(BaseFormComponent* value){TESImageSpaceModifiableForm* other=dynamic_cast<TESImageSpaceModifiableForm*>(value);if(other)imageSpace=other->imageSpace;}
}   // namespace f4m_14015b040

// @f4 0x14015b090
namespace f4m_14015b090 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4bf38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14015b090(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4bf38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14015b090

// @f4 0x14015b170
namespace f4m_14015b170 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14015b170(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14015b170

// @f4 0x14015b1c0
namespace f4m_14015b1c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14015b1c0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14015b1c0

// @f4 0x14015b230
namespace f4m_14015b230 {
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

int FUN_14015b230(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace f4m_14015b230

// @f4 0x14015b290
namespace f4m_14015b290 {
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
int FUN_14015b290(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_14015b290

// @f4 0x14015b2d0
namespace f4m_14015b2d0 {
struct Arg1;
struct Object;

struct Member8_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned int u0;
	unsigned char u4;
	unsigned char u5;
	unsigned char u6;
	char pad07[0x1];
	Member8_Arg1 k8;
};

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	unsigned char u4;
	unsigned char u5;
	unsigned char u6;
	char pad07[0x1];
	Member8_Object k8;
};

void FUN_14015e2b0(void*, void*);

Object* FUN_14015b2d0(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = (unsigned char)apArg1->u4;
	apThis->u5 = (unsigned char)apArg1->u5;
	FUN_14015e2b0(&apArg1->k8, &apThis->k8);
	apThis->u6 = (unsigned char)apArg1->u6;
	return apThis;
}
}   // namespace f4m_14015b2d0

// @f4 0x14015b320
namespace f4m_14015b320 {
extern "C" bool FUN_14015dfe0(const void* a, const void* b);

struct FUN_14015b320_Struct {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
};

extern "C" bool FUN_14015b320(const FUN_14015b320_Struct* self, const FUN_14015b320_Struct* other)
{
    if (self->unk00 != other->unk00)
        goto fail;
    if (self->unk04 != other->unk04)
        goto fail;
    if (self->unk05 != other->unk05)
        goto fail;
    if (self->unk06 != other->unk06)
        goto fail;
    if (!FUN_14015dfe0(reinterpret_cast<const uint8_t*>(self) + 8, reinterpret_cast<const uint8_t*>(other) + 8))
        goto fail;
    return true;
fail:
    return false;
}
}   // namespace f4m_14015b320

// @f4 0x14015b370
namespace f4m_14015b370 {
class BGSKeyword;

template <class K, class V>
struct BSTTuple {
    K first;
    V second;
};

class BSScrapArrayAllocator {};

template <class T, class Alloc>
struct BSTArray {
    void* allocator;
    T* items;
    void* reserved;
    unsigned int count;

    template <class K, class V>
    unsigned int Add(K key, V value);
};

struct INSTANCE_FILTER {
    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSScrapArrayAllocator> KeywordChanceA;

    void AddKeywordChance(BGSKeyword* apKeyword, unsigned int auiChance);
};

// src: PC_PDB_2019 0x14015b370
void INSTANCE_FILTER::AddKeywordChance(BGSKeyword* apKeyword, unsigned int auiChance)
{
    BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSScrapArrayAllocator>* array = &KeywordChanceA;
    int foundIndex = -1;
    unsigned int count = array->count;
    for (unsigned int i = 0; i < count; ++i) {
        if (foundIndex != -1)
            break;
        if (apKeyword == array->items[i].first)
            foundIndex = static_cast<int>(i);
    }
    if (foundIndex != -1)
        return;
    array->Add<BGSKeyword*, unsigned int>(apKeyword, auiChance);
}
}   // namespace f4m_14015b370

// @f4 0x14015b3d0
namespace f4m_14015b3d0 {
// src: PC_PDB_2019 0x14015b3d0
// Shared/FormComponents/TESLeveledList.cpp

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class BSScrapArrayAllocator
{
public:
    void* pScrapHeap;
    void* pBuffer;
    unsigned int uiCapacity;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t uiIndex) const { return static_cast<T*>(pBuffer)[uiIndex]; }

    template <class K>
    uint32_t GetIndexOfKey(const K& kKey) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < size; ++i)
        {
            if (uiIndex != (uint32_t)-1)
                break;
            if (kKey == (*this)[i].first)
                uiIndex = i;
        }
        return uiIndex;
    }
};

class TESFile;

// TESForm, only the members this function reads.  src: modding community (layout)
class TESForm
{
public:
    virtual ~TESForm();

    bool GetFormFlag15() const { return ((uiFormFlags >> 15) & 1) != 0; }

    TESFile** pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
};

class BGSKeyword : public TESForm
{
};

extern const unsigned int DAT_1436d79f0;  // the default keyword chance

struct INSTANCE_FILTER
{
    unsigned int GetKeywordChance(BGSKeyword* apKeyword) const;

    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int> > KeywordChanceA;
};

unsigned int INSTANCE_FILTER::GetKeywordChance(BGSKeyword* apKeyword) const
{
    unsigned int uiChance = 0;
    if (apKeyword)
    {
        uint32_t uiIndex = KeywordChanceA.GetIndexOfKey(apKeyword);
        if (uiIndex != (uint32_t)-1)
            uiChance = KeywordChanceA[uiIndex].second;
        else if (!apKeyword->GetFormFlag15())
            uiChance = DAT_1436d79f0;
    }
    return uiChance;
}
}   // namespace f4m_14015b3d0

// @f4 0x14015b460
namespace f4m_14015b460 {
struct Arg1;
struct Object;

struct Member18_Arg1
{
	char data[0x18];
};

struct Member38_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
	Member18_Arg1 k18;
	unsigned int u30;
	unsigned char u34;
	unsigned char u35;
	unsigned char u36;
	char pad37[0x1];
	Member38_Arg1 k38;
};

struct Member18_Object
{
	char data[0x18];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
	Member18_Object k18;
	unsigned int u30;
	unsigned char u34;
	unsigned char u35;
	unsigned char u36;
	char pad37[0x1];
	Member38_Object k38;
};

void FUN_14007eac0(void*, void*);
void FUN_14015e2b0(void*, void*);

Object* FUN_14015b460(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	apThis->u10 = apArg1->u10;
	FUN_14007eac0(&apThis->k18, &apArg1->k18);
	apThis->u30 = apArg1->u30;
	apThis->u34 = (unsigned char)apArg1->u34;
	apThis->u35 = (unsigned char)apArg1->u35;
	FUN_14015e2b0(&apArg1->k38, &apThis->k38);
	apThis->u36 = (unsigned char)apArg1->u36;
	return apThis;
}
}   // namespace f4m_14015b460

// @f4 0x14015b560
namespace f4m_14015b560 {
class TESForm;
class ContainerItemExtra;

// The thread's memory context id.
extern __declspec(thread) volatile uint32_t DAT_146a8c9c0;

struct LEVELED_OBJECT {
    TESForm* pForm;
    ContainerItemExtra* pItemExtra;
    uint16_t sCount;
    uint16_t sLevel;
    uint8_t cChanceNone;

    LEVELED_OBJECT(const LEVELED_OBJECT& o) : pForm(o.pForm), pItemExtra(o.pItemExtra), sCount(o.sCount), sLevel(o.sLevel), cChanceNone(o.cChanceNone) {}
    LEVELED_OBJECT& operator=(const LEVELED_OBJECT& o)
    {
        pForm = o.pForm;
        sCount = o.sCount;
        sLevel = o.sLevel;
        cChanceNone = o.cChanceNone;
        pItemExtra = o.pItemExtra;
        return *this;
    }

    void Swap(LEVELED_OBJECT& arObj);
};

// src: PC_PDB_2019 0x14015b560
void LEVELED_OBJECT::Swap(LEVELED_OBJECT& arObj)
{
    LEVELED_OBJECT temp(*this);
    *this = arObj;
    arObj = temp;
    uint32_t context = DAT_146a8c9c0;
    DAT_146a8c9c0 = context;
}
}   // namespace f4m_14015b560

// @f4 0x14015b610
namespace f4m_14015b610 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
	unsigned char u2c;
};
extern void* DAT_142c59d48[];

Object* FUN_14015b610(Object* apThis)
{
	apThis->pVtable = DAT_142c59d48;
	apThis->u18 = 0;
	apThis->u28 = 0;
	apThis->u2c = 0;
	apThis->u20 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_14015b610

// @f4 0x14015b640
namespace f4m_14015b640 {
extern void* DAT_142c59d48[];
extern void* DAT_142c4bf38[];
void FUN_14015b690(void* apThis);

void FUN_14015b640(void** apThis)
{
	*apThis = DAT_142c59d48;
	FUN_14015b690(apThis);
	*apThis = DAT_142c4bf38;
}
}   // namespace f4m_14015b640

// @f4 0x14015b670
namespace f4m_14015b670 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields18And28And2CAnd20And8And10(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint32_t*>(fields + 40) = 0;
    fields[44] = 0;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
}
}   // namespace f4m_14015b670

// @f4 0x14015b690
namespace f4m_14015b690 {
class TESForm;
class TESGlobal;
class TESLeveledList;

template <class Key, class Value> struct BSTTuple;
template <class Element, class Allocator> class BSTArray;

namespace BGSTypedFormValuePair {
union SharedVal;
typedef BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator> FormValues;
void Clear(FormValues*& values);
}

namespace BSCRC32 {
void GenerateCRC(unsigned int& hash, uint64_t key, unsigned int seed);
}

static inline unsigned int HashLeveledList(const TESLeveledList* list)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(list), 0);
    return hash;
}

struct LeveledListCacheEntry
{
    const TESLeveledList* key;
    void* value;
    LeveledListCacheEntry* next;
};

extern LeveledListCacheEntry* DAT_1436d7a28;
extern unsigned int DAT_1436d7a0c;
extern LeveledListCacheEntry* DAT_1436d7a18;
extern unsigned int DAT_1436d7a10;

class TESLeveledList
{
public:
    virtual void ClearDataComponent();
    void FreeLeveledList();

private:
    TESGlobal* pChanceGlobal;
    BGSTypedFormValuePair::FormValues* pKeywordChanceA;
};

// src: PC_PDB_2019 0x14015b690
void TESLeveledList::ClearDataComponent()
{
    FreeLeveledList();

    const unsigned int hash = HashLeveledList(this);
    LeveledListCacheEntry* buckets = DAT_1436d7a28;
    if (buckets) {
        LeveledListCacheEntry* entry = &buckets[hash & (DAT_1436d7a0c - 1)];
        if (entry->next) {
            LeveledListCacheEntry* end = DAT_1436d7a18;
            LeveledListCacheEntry* previous = nullptr;
            do {
                if (entry->key == this) {
                    LeveledListCacheEntry* next = entry->next;
                    if (next == end) {
                        if (previous)
                            previous->next = end;
                        entry->next = nullptr;
                    } else {
                        entry->next = nullptr;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = nullptr;
                    }
                    ++DAT_1436d7a10;
                    break;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != end);
        }
    }

    return BGSTypedFormValuePair::Clear(pKeywordChanceA);
}
}   // namespace f4m_14015b690

// @f4 0x14015b770
namespace f4m_14015b770 {
// The chance of none: the value of the chance global when there is one, else the stored chance.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 FormComponents.h and TESForms.h.
class TESGlobal
{
public:
    unsigned char unknown000[0x30];
    float value;
};

// src: RTTI (TESLeveledList); the target is its GetChanceNone (src: CommonLibF4 FormComponents.h, slot 07).
class TESLeveledList
{
public:
    virtual ~TESLeveledList();

    uint8_t FUN_14015b770() const;

    TESGlobal* chanceGlobal;
    unsigned char unknown010[0x1A];
    uint8_t chanceNone;
    uint8_t llFlags;
};

uint8_t TESLeveledList::FUN_14015b770() const
{
    if (chanceGlobal)
        return static_cast<uint8_t>(chanceGlobal->value);
    return chanceNone;
}
}   // namespace f4m_14015b770

// @f4 0x14015b790
namespace f4m_14015b790 {
// Stand-in for the owner class until include/ defines it.
struct Owner_14015b790 {
    uint8_t unknown0[42];
    bool value;
};

// Stores the incoming value into the object's field.
void FUN_14015b790(Owner_14015b790* p, bool value) { p->value = value; }
}   // namespace f4m_14015b790

// @f4 0x14015b7a0
namespace f4m_14015b7a0 {
struct Self14015b7a0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; short f028; char f02a;
    unsigned char value;
};

// src: reasoned - low bit of the byte at 0x2b
bool FUN_14015b7a0(Self14015b7a0* self)
{
    if (self->value & 1)
        return true;
    return false;
}
}   // namespace f4m_14015b7a0

// @f4 0x14015b7b0
namespace f4m_14015b7b0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt2BMask1(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[43] |= 0x1;
    } else {
        fields[43] &= ~0x1;
    }
}
}   // namespace f4m_14015b7b0

// @f4 0x14015b7d0
namespace f4m_14015b7d0 {
// Tells whether the leveled list calculates for each item: list flag bit 1.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 FormComponents.h and TESForms.h.
class TESGlobal
{
public:
    unsigned char unknown000[0x30];
    float value;
};

// src: RTTI (TESLeveledList); the target is its GetMultCalc (src: CommonLibF4 FormComponents.h, slot 08).
class TESLeveledList
{
public:
    virtual ~TESLeveledList();

    bool FUN_14015b7d0() const;

    TESGlobal* chanceGlobal;
    unsigned char unknown010[0x1A];
    uint8_t chanceNone;
    uint8_t llFlags;
};

bool TESLeveledList::FUN_14015b7d0() const
{
    return ((llFlags >> 1) & 1) ? true : false;
}
}   // namespace f4m_14015b7d0

// @f4 0x14015b7e0
namespace f4m_14015b7e0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt2BMask2(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[43] |= 0x2;
    } else {
        fields[43] &= ~0x2;
    }
}
}   // namespace f4m_14015b7e0

// @f4 0x14015b800
namespace f4m_14015b800 {
struct Flags
{
	char pad00[0x2b];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
};

bool FUN_14015b800(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_14015b800

// @f4 0x14015b810
namespace f4m_14015b810 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt2BMask4(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[43] |= 0x4;
    } else {
        fields[43] &= ~0x4;
    }
}
}   // namespace f4m_14015b810

// @f4 0x14015b830
namespace f4m_14015b830 {
// src: RTTI (class key)
class TESGlobal;

// src: RTTI (class key)
class TESLeveledList;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10830(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the leveled list to its global hash table.  src: reasoned (key, value, next: 24 bytes)
struct SpecialGlobalEntry {
    const TESLeveledList* key;
    TESGlobal* value;
    SpecialGlobalEntry* next;
};

// A hash table from leveled list to its global.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct SpecialGlobalMap {
    SpecialGlobalEntry* Find(const TESLeveledList* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        SpecialGlobalEntry* entry = &entries[hash & (capacity - 1)];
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
    SpecialGlobalEntry* sentinel;
    uint64_t pad20;
    SpecialGlobalEntry* entries;
};

// The leveled list to its global table.  src: reasoned (read by the getter below)
extern SpecialGlobalMap DAT_1436d7a00;

// src: RTTI
class TESLeveledList {
public:
    TESGlobal* GetSpecialGlobal() const;
};

// The global that this leveled list uses for its special count, or none.  src: modding community (Buffout 4 PDB)
TESGlobal* TESLeveledList::GetSpecialGlobal() const
{
    TESGlobal* result = 0;
    SpecialGlobalEntry* entry = DAT_1436d7a00.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_14015b830

// @f4 0x14015b8b0
namespace f4m_14015b8b0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

class TESGlobal;


// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESLeveledList;

typedef BSTScatterTableTraits<const TESLeveledList*, TESGlobal*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESLeveledList*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESLeveledList*, TESGlobal*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSTScatterTable<OverrideTraits> DAT_1436d7a08;        // TESLeveledList -> special global

// src: PC_PDB_2019
class TESLeveledList
{
public:
    void SetSpecialGlobal(TESGlobal* apGlobal);
};

// src: PC_PDB_2019 0x14015b8b0
void TESLeveledList::SetSpecialGlobal(TESGlobal* apGlobal)
{
    if (apGlobal)
        DAT_1436d7a08.SetAt(this, apGlobal);
    else
        DAT_1436d7a08.Remove(this);
}
}   // namespace f4m_14015b8b0

// @f4 0x14015ba20
namespace f4m_14015ba20 {
uint64_t FUN_14015e4d0(uint64_t, uint64_t);

uint64_t FUN_14015ba20(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    outputValue1 = arg2;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t callResult1 = FUN_14015e4d0(reinterpret_cast<uintptr_t>(&outputValue1), value2);
    return callResult1;
}
}   // namespace f4m_14015ba20
