// src/f4staging/f4blk_140070000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <type_traits>
#include <stdint.h>
#include <string.h>
#include <new>
#include <stddef.h>

// @f4 0x140075040
namespace f4m_140075040 {
class ObjectStatusProcessor {
public:
    virtual ~ObjectStatusProcessor();
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual uint8_t ProcessFirst(const void* object) = 0;
    virtual uint8_t ProcessSecond(const void* object) = 0;
};

struct ObjectStatusAccumulator {
    uint8_t* result;
    ObjectStatusProcessor* processor;
};

// src: reasoned name; accumulates the corresponding processor status for each non-null object.
int AccumulateSecondFormStatus(ObjectStatusAccumulator* context, const void* key, const void* object)
{
    (void)key;
    if (object)
        *context->result &= context->processor->ProcessSecond(object);
    return 1;
}
}   // namespace f4m_140075040

// @f4 0x140075080
#pragma push_macro("INGREDIENT_BASES")
namespace f4m_140075080 {
// addr: 0x140075080
// src: reasoned name -- IngredientItem constructor

extern "C" {
void FUN_140077680(void*);
void FUN_140052c50(void*);
void FUN_14015aed0(void*);
void FUN_14016a1e0(void*);
void FUN_14013f3b0(void*);
void FUN_140139560(void*);
void FUN_140146df0(void*);
void FUN_140169a30(void*);
void FUN_140077730(void*);
}

struct __declspec(novtable) TESBoundObject {
    virtual void mf();
    char pad0[0x12];
    uint8_t formType;
    char pad1[0x4d];
    TESBoundObject() { FUN_140077680(this); }
};

struct __declspec(novtable) TESFullName { virtual void f1(); char pad[8]; };
struct __declspec(novtable) BaseFormComponent { virtual void f2(); };
struct __declspec(novtable) IKeywordFormBase { virtual void f3(); char pad[0x48]; };
struct __declspec(novtable) BGSModelMaterialSwap {
    virtual void f4(); char pad[0x38];
    BGSModelMaterialSwap() { FUN_140052c50(this); }
};
struct __declspec(novtable) TESIcon {
    virtual void f5(); char pad[8];
    TESIcon() { FUN_14015aed0(this); }
};
struct __declspec(novtable) TESWeightForm {
    virtual void f6(); char pad[8];
    TESWeightForm() { FUN_14016a1e0(this); }
};
struct __declspec(novtable) BGSEquipType {
    virtual void f7(); char pad[8];
    BGSEquipType() { FUN_14013f3b0(this); }
};
struct __declspec(novtable) BGSDestructibleObjectForm {
    virtual void f8(); char pad[8];
    BGSDestructibleObjectForm() { FUN_140139560(this); }
};
struct __declspec(novtable) BGSPickupPutdownSounds {
    virtual void f9(); char pad[0x10];
    BGSPickupPutdownSounds() { FUN_140146df0(this); }
};
struct __declspec(novtable) TESValueForm {
    virtual void f10(); char pad[8];
    TESValueForm() { FUN_140169a30(this); }
};

typedef volatile uint8_t vbyte;
static inline vbyte* byteAt(void* p, uintptr_t off) { return (vbyte*)p + off; }

#define INGREDIENT_BASES TESBoundObject, TESFullName, BaseFormComponent, IKeywordFormBase, BGSModelMaterialSwap, TESIcon, TESWeightForm, BGSEquipType, BGSDestructibleObjectForm, BGSPickupPutdownSounds, TESValueForm

struct IngredientItem : INGREDIENT_BASES {
    IngredientItem();
    volatile uint32_t unk178;
    uint32_t unk17c;
    uint32_t unk180;
};

IngredientItem::IngredientItem()
{
    unk178 = 0xffffffffu;
    unk17c = 0;
    unk180 = 0;
    *byteAt(this, 0x1a) = 0x21;
    unk178 = 0xffffffffu;
    FUN_140077730(this);
}
}   // namespace f4m_140075080
#pragma pop_macro("INGREDIENT_BASES")

// @f4 0x140075330
namespace f4m_140075330 {
extern "C" void FUN_140077730(void* self);

void FUN_140075330(void* self) {
    *(int*)((char*)self + 0x178) = -1;
    *(int*)((char*)self + 0x17c) = 0;
    FUN_140077730(self);
}
}   // namespace f4m_140075330

// @f4 0x140075350
namespace f4m_140075350 {
void FUN_140078cf0(void*);
void FUN_140152220(void*);

void FUN_140075350(void* apArg1)
{
    FUN_140078cf0(apArg1);
    FUN_140152220(apArg1);
}
}   // namespace f4m_140075350

// @f4 0x140075380
namespace f4m_140075380 {
extern "C" void FUN_140077d70(void* self);

void FUN_140075380(void* self) {
    uint8_t b = (uint8_t)((*(uint32_t*)((char*)self + 0x10)) >> 3);
    if (!(b & 1)) FUN_140077d70(self);
}
}   // namespace f4m_140075380

// @f4 0x1400753a0
namespace f4m_1400753a0 {
struct GlobalData;

GlobalData* FUN_14006b2a0();

class IngredientItem
{
public:
    void* FUN_1400753a0();
};

// Returns the pointer held at +0x768 of the lazily created global singleton.
void* IngredientItem::FUN_1400753a0()
{
    GlobalData* data = FUN_14006b2a0();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(data) + 0x768);
}
}   // namespace f4m_1400753a0

// @f4 0x1400753c0
namespace f4m_1400753c0 {
typedef void (*Fn)(void*, int);

void FUN_1400753c0(void* self, int shift) {
    *(uint16_t*)((char*)self + 0x180) |= (uint16_t)(1u << (shift & 0xff));
    Fn fn = ((Fn*)*(void***)self)[13];
    fn(self, (int)0x80000000);
}
}   // namespace f4m_1400753c0

// @f4 0x1400753f0
namespace f4m_1400753f0 {
// A game object whose virtual entry at +0x68 takes a flag mask and whose 16-bit
// mask at +0x180 collects one bit per step.
class UnkFlagOwner
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68(uint32_t mask);

    uint64_t unk008; // 008
    uint64_t unk010; // 010
    uint64_t unk018; // 018
    uint64_t unk020; // 020
    uint64_t unk028; // 028
    uint64_t unk030; // 030
    uint64_t unk038; // 038
    uint64_t unk040; // 040
    uint64_t unk048; // 048
    uint64_t unk050; // 050
    uint64_t unk058; // 058
    uint64_t unk060; // 060
    uint64_t unk068; // 068
    uint64_t unk070; // 070
    uint64_t unk078; // 078
    uint64_t unk080; // 080
    uint64_t unk088; // 088
    uint64_t unk090; // 090
    uint64_t unk098; // 098
    uint64_t unk0A0; // 0A0
    uint64_t unk0A8; // 0A8
    uint64_t unk0B0; // 0B0
    uint64_t unk0B8; // 0B8
    uint64_t unk0C0; // 0C0
    uint64_t unk0C8; // 0C8
    uint64_t unk0D0; // 0D0
    uint64_t unk0D8; // 0D8
    uint64_t unk0E0; // 0E0
    uint64_t unk0E8; // 0E8
    uint64_t unk0F0; // 0F0
    uint64_t unk0F8; // 0F8
    uint64_t unk100; // 100
    uint64_t unk108; // 108
    uint64_t unk110; // 110
    uint64_t unk118; // 118
    uint64_t unk120; // 120
    uint64_t unk128; // 128
    uint64_t unk130; // 130
    uint64_t unk138; // 138
    uint64_t unk140; // 140
    uint64_t unk148; // 148
    uint64_t unk150; // 150
    uint64_t unk158; // 158
    uint64_t unk160; // 160
    uint64_t unk168; // 168
    uint64_t unk170; // 170
    uint64_t unk178; // 178

    uint16_t unk180; // 180
};

// Marks the owner's four steps one after another.
void FUN_1400753f0(UnkFlagOwner* owner)
{
    for (uint32_t index = 0; index < 4; ++index)
    {
        owner->unk180 |= (uint16_t)(1 << index);
        owner->unk68(0x80000000);
    }
}
}   // namespace f4m_1400753f0

// @f4 0x140075440
namespace f4m_140075440 {
class TESForm {
public:
    virtual ~TESForm();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent();
    virtual void CopyComponent2();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load();
    virtual bool LoadPartial();
    virtual bool LoadEdit();
    virtual TESForm* CreateDuplicateForm();
    virtual bool AddChange(unsigned int);
};

class IngredientItem : public TESForm {
    uint8_t magicItemData[0xc8];
    uint8_t modelMaterialSwap[0x40];
    uint8_t icon[0x10], weightForm[0x10], equipType[0x10], destructibleObject[0x10];
    uint8_t pickupPutdownSounds[0x18], valueForm[0x10];
    struct Data { int value; unsigned int flags; } data;
    struct GameData { uint16_t knownEffectFlags; } gamedata;

    bool IsEffectKnown(unsigned int index) const {
        return (gamedata.knownEffectFlags & (1u << index)) != 0;
    }

    void SetIngredientEffectLearned(unsigned int index) {
        gamedata.knownEffectFlags |= static_cast<uint16_t>(1u << index);
        AddChange(0x80000000u);
    }

public:
    unsigned int LearnNextIngredientEffect();
};

// src: PC_PDB_2019 0x140075440
unsigned int IngredientItem::LearnNextIngredientEffect() {
    unsigned int learned = ~0u;
    unsigned int index = 0;
    for (; index < 4; ++index) {
        if (!IsEffectKnown(index))
            break;
    }
    if (index < 4) {
        SetIngredientEffectLearned(index);
        learned = index;
    }
    return learned;
}
}   // namespace f4m_140075440

// @f4 0x1400754b0
namespace f4m_1400754b0 {
struct IngredientItem
{
    enum
    {
        kAddChangeSlot = 13,
        kEffectCount = 4
    };

    void** formDispatch;
    std::aligned_storage<0xC8, 8>::type magicItemData;
    std::aligned_storage<0x40, 8>::type modelMaterialSwap;
    std::aligned_storage<0x10, 8>::type icon;
    std::aligned_storage<0x10, 8>::type weight;
    std::aligned_storage<0x10, 8>::type equipType;
    std::aligned_storage<0x10, 8>::type destructibleObject;
    std::aligned_storage<0x18, 8>::type pickupPutdownSounds;
    std::aligned_storage<0x10, 8>::type value;
    int32_t ingredientValue;
    uint32_t ingredientFlags;
    uint16_t knownEffects;
    uint16_t consumptionProgress;

    void MarkEffectsChanged()
    {
        typedef void (*AddChange)(IngredientItem*, uint32_t);
        reinterpret_cast<AddChange>(formDispatch[kAddChangeSlot])(this, 0x80000000);
    }

    int FUN_140075440();
    int FUN_1400754b0(uint16_t consumed);
};

extern int32_t DAT_1436cfde0;

int IngredientItem::FUN_1400754b0(uint16_t consumed)
{
    int learnedEffect = -1;
    consumptionProgress += consumed;
    const int32_t remaining = consumptionProgress - DAT_1436cfde0;
    if (remaining >= 0)
    {
        learnedEffect = FUN_140075440();
        consumptionProgress = static_cast<uint16_t>(remaining);
    }
    MarkEffectsChanged();
    return learnedEffect;
}
}   // namespace f4m_1400754b0

// @f4 0x140075540
namespace f4m_140075540 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

extern uint32_t DAT_1436cfe34;
extern uint64_t DAT_1436cfe40;
extern uint64_t DAT_1436cfe50;

struct IngredientItem
{
    uint8_t pad0[0x14];
    uint32_t formID;

    static bool IsKnownFailure(const IngredientItem& arItem1, const IngredientItem& arItem2);
};

struct IngredientFailureEntry
{
    uint64_t key;
    IngredientFailureEntry* next;
};

// src: PC_PDB_2019 0x140075540
bool IngredientItem::IsKnownFailure(const IngredientItem& arItem1, const IngredientItem& arItem2)
{
    uint32_t high = arItem1.formID;
    uint32_t low = arItem2.formID;
    if (high < low) {
        uint32_t tmp = high;
        high = low;
        low = tmp;
    }
    uint64_t key = ((uint64_t)high << 32) | low;

    uint32_t hash;
    FUN_141b10830(&hash, key, 0);

    IngredientFailureEntry* result = nullptr;
    IngredientFailureEntry* table = (IngredientFailureEntry*)DAT_1436cfe50;
    if (table) {
        IngredientFailureEntry* entry = &table[hash & (DAT_1436cfe34 - 1)];
        if (entry && entry->next) {
            uint64_t end = DAT_1436cfe40;
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while ((uint64_t)entry != end);
        }
    }
    return result ? true : false;
}
}   // namespace f4m_140075540

// @f4 0x1400755f0
namespace f4m_1400755f0 {
struct _1400755f0_Form {
    uint8_t pad00[0x14];
    uint32_t formID;
};

struct _1400755f0_Entry {
    uint64_t key;
    _1400755f0_Entry* next;
    __forceinline _1400755f0_Entry(uint64_t k, _1400755f0_Entry* n) : key(k), next(n) {}
};

extern "C" {
    void FUN_141b10830(uint32_t* pOutHash, uint64_t ullKey, uint32_t uiSeed);
    void FUN_140077260(void* pBase);
    extern uint32_t DAT_1436cfe30;
    extern uint32_t DAT_1436cfe34;
    extern uint32_t DAT_1436cfe38;
    extern uint32_t DAT_1436cfe3c;
    extern _1400755f0_Entry* DAT_1436cfe40;
    extern _1400755f0_Entry* DAT_1436cfe50;
}

static __forceinline uint32_t Hash_1400755f0(uint64_t k) {
    uint32_t uiHash;
    FUN_141b10830(&uiHash, k, 0);
    return uiHash;
}

static __forceinline _1400755f0_Entry* GetFreeEntry_1400755f0(_1400755f0_Entry* pEntries) {
    _1400755f0_Entry* pSpare = 0;
    if (DAT_1436cfe38) {
        uint32_t uiMask = DAT_1436cfe34 - 1;
        do {
            DAT_1436cfe3c = (DAT_1436cfe3c - 1) & uiMask;
            _1400755f0_Entry* pCand = &pEntries[DAT_1436cfe3c];
            if (!pCand->next) {
                pSpare = pCand;
            }
        } while (!pSpare);
        --DAT_1436cfe38;
    }
    return pSpare;
}

static __forceinline int SetAtIfNotPresent_1400755f0(_1400755f0_Entry* pEntries, uint32_t uiHash, uint64_t k) {
    int result = 0;
    if (pEntries) {
        _1400755f0_Entry* pSlot = &pEntries[(DAT_1436cfe34 - 1) & uiHash];
        if (!pSlot->next) {
            new (pSlot) _1400755f0_Entry(k, DAT_1436cfe40);
            --DAT_1436cfe38;
            result = 1;
        } else {
            _1400755f0_Entry* pCur = pSlot;
            bool bFound = false;
            do {
                if (pCur->key == k) {
                    bFound = true;
                    break;
                }
                pCur = pCur->next;
            } while (pCur != DAT_1436cfe40);
            if (bFound) {
                result = -1;
            } else {
                _1400755f0_Entry* pSpare = GetFreeEntry_1400755f0(pEntries);
                if (pSpare) {
                    uint32_t uiHomeHash = Hash_1400755f0(pSlot->key);
                    _1400755f0_Entry* pHome = &pEntries[(DAT_1436cfe34 - 1) & uiHomeHash];
                    if (pSlot == pHome) {
                        new (pSpare) _1400755f0_Entry(k, pSlot->next);
                        pSlot->next = pSpare;
                    } else {
                        _1400755f0_Entry* pPrev = pHome;
                        while (pPrev->next != pSlot) {
                            pPrev = pPrev->next;
                        }
                        memcpy_s(pSpare, sizeof(_1400755f0_Entry), pSlot, sizeof(_1400755f0_Entry));
                        pPrev->next = pSpare;
                        new (pSlot) _1400755f0_Entry(k, DAT_1436cfe40);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}

// Records a known failed ingredient pair in the global failure scatter set.
// src: PC_PDB_2019 0x1400755f0
void AddKnownFailure_1400755f0(_1400755f0_Form* pA, _1400755f0_Form* pB) {
    uint32_t idA = pA->formID;
    uint32_t idB = pB->formID;
    if (idA < idB) {
        uint32_t tmp = idA;
        idA = idB;
        idB = tmp;
    }
    uint64_t key = (static_cast<uint64_t>(idA) << 32) | idB;
    uint32_t uiHash = Hash_1400755f0(key);
    while (!SetAtIfNotPresent_1400755f0(DAT_1436cfe50, uiHash, key)) {
        FUN_140077260(&DAT_1436cfe30);
    }
}
}   // namespace f4m_1400755f0

// @f4 0x140075790
namespace f4m_140075790 {
class BGSSaveGameBuffer {
    virtual ~BGSSaveGameBuffer();
    char* Buffer;
    unsigned int iBufferSize, iBufferPosition;
protected:
    void ExpandBuffer(unsigned int);
public:
    void SaveDataEndian(const void*, unsigned int, unsigned int, unsigned int);
    void SaveData(const unsigned int* source, unsigned int size, unsigned int flags) {
        if (size == sizeof(*source)) {
            const unsigned int value = *source;
            const unsigned int end = iBufferPosition + sizeof(value);
            if (end > iBufferSize)
                ExpandBuffer(end);
            *reinterpret_cast<unsigned int*>(Buffer + iBufferPosition) = value;
            iBufferPosition = end;
        } else {
            SaveDataEndian(source, size, sizeof(*source), flags);
        }
    }
};

struct ItemPairSaver {
    BGSSaveGameBuffer* buffer;
};
struct SetForEachShimFunctor {
    ItemPairSaver& visitor;
};
struct IngredientPairSet {
    unsigned int unk00, capacity, freeCount;
};
extern IngredientPairSet DAT_1436cfe30;
void FUN_140076280(IngredientPairSet* pairs, SetForEachShimFunctor* visitor);

class IngredientItem {
public:
    static void SaveSharedData(BGSSaveGameBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019 0x140075790
void IngredientItem::SaveSharedData(BGSSaveGameBuffer* apSaveGameBuffer) {
    unsigned int uisize = DAT_1436cfe30.capacity - DAT_1436cfe30.freeCount;
    apSaveGameBuffer->SaveData(&uisize, sizeof(uisize), 0);
    ItemPairSaver pairsaver = {apSaveGameBuffer};
    SetForEachShimFunctor shim = {pairsaver};
    FUN_140076280(&DAT_1436cfe30, &shim);
}
}   // namespace f4m_140075790

// @f4 0x140075800
namespace f4m_140075800 {
// src: PC_PDB_2019 0x140075800

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

class BGSLoadGameBuffer {
public:
    bool LoadFormID(unsigned int& arFormID);
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiEndianSize);
};

class IngredientItem {
public:
    static void LoadSharedData(BGSLoadGameBuffer* apLoadGameBuffer);
};

struct BSTSetKeyValuePolicy {
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return first; }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, BSTScatterTableEntry* nextEntry)
    {
        first = key;
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) { return table + (hash & (size - 1)); }

    Entry* Find(Entry* table, unsigned int hash, const Key& key)
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    Entry* GetNewEntry(Entry* table)
    {
Entry* found = 0;
 if (freeCount) {
 do {
 --lastFree;
 lastFree &= size - 1;
 Entry* entry = &table[lastFree];
 if (entry->IsEmpty())
 found = entry;
 } while (!found);
 --freeCount;
 }
 return found;
    }

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry(table);
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    void Insert(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K>
class BSTSet {
public:
    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> > table;
};

extern BSTSet<uint64_t> DAT_1436cfe28;

void IngredientItem::LoadSharedData(BGSLoadGameBuffer* apLoadGameBuffer)
{
    unsigned int uisize = 0;
    apLoadGameBuffer->LoadDataEndian(&uisize, 4, 4);
    while (uisize) {
        --uisize;
        unsigned int iitem1 = 0;
        apLoadGameBuffer->LoadFormID(iitem1);
        unsigned int iitem2 = 0;
        apLoadGameBuffer->LoadFormID(iitem2);
        DAT_1436cfe28.table.Insert((static_cast<uint64_t>(iitem1) << 32) | iitem2);
    }
}
}   // namespace f4m_140075800

// @f4 0x140075a10
namespace f4m_140075a10 {
struct BSTSetKeyValuePolicy;

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, Value, Policy>, set form: the key is the value)
template <class Key, class Value, class Policy>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    BSTScatterTableEntry* pNext;    // 08 null: the slot is free
};

// src: PC_PDB_2019 (BSTScatterTableHeapAllocator<Entry>)
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key, Value, Policy, HashPolicy, Allocator, N>)
template <class Key, class Value, class Policy, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Policy> entry_type;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>, reduced)
template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    static void NoOpFunctor(const key_type& arKey, const value_type& arValue);

    // Drops every entry; the table keeps its storage.
    void Clear()
    {
        if (pTable) {
            entry_type* pEntry = pTable;
            unsigned int uiCount = uiSize;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    NoOpFunctor(pEntry->key, pEntry->key);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
        } else {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    char unk00[0xc];          // 00
    unsigned int uiSize;      // 0c capacity, a power of two
    unsigned int uiFree;      // 10
    unsigned int uiLastFree;  // 14
    entry_type* pTerminator;  // 18
    char unk20[8];            // 20
    entry_type* pTable;       // 28
};

typedef BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned __int64, BSTSetKeyValuePolicy,
                                                    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,
                                                                                                     unsigned __int64,
                                                                                                     BSTSetKeyValuePolicy> >,
                                                    8> >
    UInt64SetKernel;

class BGSLoadGameBuffer;

extern UInt64SetKernel DAT_1436cfe28;   // IngredientItem's shared set of 64-bit keys

// src: PC_PDB_2019 (IngredientItem, reduced)
class IngredientItem
{
public:
    static void RevertSharedData(BGSLoadGameBuffer* apBuffer);
};

// src: PC_PDB_2019 0x140075a10 (Shared/Magic/IngredientItem.cpp): on revert, forgets the shared data set.
void IngredientItem::RevertSharedData(BGSLoadGameBuffer* apBuffer)
{
    DAT_1436cfe28.Clear();
}
}   // namespace f4m_140075a10

// @f4 0x140075ac0
namespace f4m_140075ac0 {
// IngredientItem virtual function slot 17 (src: RTTI). Serializes the ingredient's
// packed value into the caller's record when the record accepts embedded data.

// Record buffer written by the serialize helpers.  src: layout inferred from use.
#pragma pack(push, 1)
struct ItemSaveBuffer {
    char padding[0x1b];
    uint32_t flags;
};
#pragma pack(pop)

struct IngredientItem {
    char padding[0x180];
    uint32_t value;

    void FUN_140075ac0(ItemSaveBuffer* buffer);
};

void FUN_140152a00(void* item, void* buffer);
void FUN_140d09eb0(void* buffer, const void* source, uint32_t count, uint32_t flag,
                   uint32_t reserved);

void IngredientItem::FUN_140075ac0(ItemSaveBuffer* buffer) {
    FUN_140152a00(this, buffer);
    if (buffer->flags & 0x80000000u) {
        FUN_140d09eb0(buffer, &this->value, 4, 1, 0);
    }
}
}   // namespace f4m_140075ac0

// @f4 0x140075b10
namespace f4m_140075b10 {
// Virtual slot 18: runs the base form handler on the buffer, then, when the buffer's change flags have bit 31 set,
// reads the 4-byte value at 0x180.

struct FormBuffer
{
	void FUN_140d06e20(void* a_out, uint32_t a_size, uint32_t a_count);

	uint64_t unk00;        // 00
	uint64_t unk08;        // 08
	uint64_t unk10;        // 10
	uint64_t unk18;        // 18
	uint64_t unk20;        // 20
	uint64_t unk28;        // 28
	uint64_t unk30;        // 30
	uint64_t unk38;        // 38
	uint32_t changeFlags;  // 40
};

class IngredientItem  // src: RTTI
{
public:
	void FUN_140152a90(FormBuffer* a_buffer);
	void FUN_140075b10(FormBuffer* a_buffer);

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint32_t unk180;  // 180
};

void IngredientItem::FUN_140075b10(FormBuffer* a_buffer)
{
	FUN_140152a90(a_buffer);
	if (a_buffer->changeFlags & 0x80000000)
		a_buffer->FUN_140d06e20(&unk180, 4, 1);
}
}   // namespace f4m_140075b10

// @f4 0x140075b60
namespace f4m_140075b60 {
// Reverts the ingredient as any form; when the use change is reverted, no effect is known and the player has not used it.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSLoadFormBuffer); the two change-flag fields are named in our own words
class BGSLoadFormBuffer
{
public:
    unsigned char unknown000[0x40];
    uint32_t changeFlags;           // 040: the changes this load restores
    uint32_t revertedChangeFlags;   // 044: the changes a revert undoes
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    void FUN_140152bb0(BGSLoadFormBuffer* buffer);   // TESForm's Revert (src: CommonLibF4 TESForms.h)

    unsigned char unknown008[0x18];
};

// src: RTTI (IngredientItem; bases MagicItem ... TESValueForm); gamedata and the change type after CommonLibF4
// MagicItems.h and TESForms.h
class IngredientItem : public TESForm
{
public:
    enum
    {
        kIngredientUse = 1u << 31   // CHANGE_TYPE
    };

    struct GameData
    {
        uint16_t knownEffectFlags;   // 0
        uint16_t playerUses;         // 2
    };

    void FUN_140075b60(BGSLoadFormBuffer* buffer);   // Revert

    unsigned char unknown020[0x160];
    GameData gamedata;   // 180
};

void IngredientItem::FUN_140075b60(BGSLoadFormBuffer* buffer)
{
    TESForm::FUN_140152bb0(buffer);
    if (buffer->revertedChangeFlags & kIngredientUse)
    {
        gamedata.knownEffectFlags = 0;
        gamedata.playerUses = 0;
    }
}
}   // namespace f4m_140075b60

// @f4 0x140075c20
namespace f4m_140075c20 {
extern "C" void* FUN_14006b1f0();
void* FUN_140075c20() { void* p = FUN_14006b1f0(); return *(void**)((char*)p + 0x28); }
}   // namespace f4m_140075c20

// @f4 0x140075c70
namespace f4m_140075c70 {
extern "C" void FUN_1401317f0(void* destination, const void* data, uint32_t count);

// src: reasoned name
void CopyReportedData(void* source, void* destination)
{
    typedef uint64_t (*GetCount)(void*);
    typedef const void* (*GetData)(void*);

    const uint64_t count = reinterpret_cast<GetCount>(
        (*static_cast<void***>(source))[0x410 / sizeof(void*)])(source);
    const void* data = reinterpret_cast<GetData>(
        (*static_cast<void***>(source))[0x408 / sizeof(void*)])(source);
    FUN_1401317f0(destination, data, static_cast<uint32_t>(count));
}
}   // namespace f4m_140075c70

// @f4 0x140075cd0
namespace f4m_140075cd0 {
struct TESFile;
struct BaseFormComponent {
  virtual ~BaseFormComponent();
};
struct MagicItem : BaseFormComponent {
  unsigned char magicItemState[0xc8];
};
struct BGSModelMaterialSwap : BaseFormComponent {
  void *modelData[5];
  void *materialSwap;
  float colorRemapping;
};
struct TESIcon : BaseFormComponent {
  void *textureName;
};
struct TESWeightForm : BaseFormComponent {
  float weight;
};
struct BGSEquipType : BaseFormComponent {
  virtual void componentMethod1();
  virtual void componentMethod2();
  virtual void componentMethod3();
  virtual void componentMethod4();
  virtual void componentMethod5();
  virtual void componentMethod6();
  virtual void componentMethod7();
  virtual void setSlot(unsigned);
  void *slot;
};
struct BGSDestructibleObjectForm : BaseFormComponent {
  void *destructionData;
};
struct BGSPickupPutdownSounds : BaseFormComponent {
  void *pickupSound, *dropSound;
};
struct IngredientItem : MagicItem,
                        BGSModelMaterialSwap,
                        TESIcon,
                        TESWeightForm,
                        BGSEquipType,
                        BGSDestructibleObjectForm,
                        BGSPickupPutdownSounds {};
extern void FUN_1401317f0(TESFile *, void *, unsigned);
extern void FUN_1401523a0(IngredientItem *, TESFile *, void *, unsigned short);
extern void FUN_1401600f0(BGSModelMaterialSwap *, TESFile *);
extern void FUN_140169570(TESIcon *, TESFile *);
extern void FUN_140139650(BGSDestructibleObjectForm *, TESFile *);

// src: IngredientItem RTTI and record tags in its loading switch
void LoadIngredientChunk(IngredientItem *item, TESFile *file, int type) {
  // Record tags are stored with their first character in the low byte.
  switch (type) {
  case 'ATAD':
    FUN_1401523a0(item, file, 0, 0);
    break;
  case 'CDOM': {
    float color = 0.0f;
    FUN_1401317f0(file, &color, sizeof(color));
    static_cast<BGSModelMaterialSwap *>(item)->colorRemapping = color;
    break;
  }
  case 'CMAD':
  case 'DTSD':
  case 'TSED':
    FUN_140139650(item, file);
    break;
  case 'DDOM':
  case 'DSOM':
  case 'LDOM':
  case 'TDOM':
    FUN_1401600f0(item, file);
    break;
  case 'MANY': {
    unsigned formID = 0;
    FUN_1401317f0(file, &formID, sizeof(formID));
    item->pickupSound =
        reinterpret_cast<void *>(static_cast<unsigned __int64>(formID));
    break;
  }
  case 'MANZ': {
    unsigned formID = 0;
    FUN_1401317f0(file, &formID, sizeof(formID));
    item->dropSound =
        reinterpret_cast<void *>(static_cast<unsigned __int64>(formID));
    break;
  }
  case 'NOCI':
    FUN_140169570(item, file);
    break;
  case 'PYTE': {
    unsigned formID = 0;
    FUN_1401317f0(file, &formID, sizeof(formID));
    item->setSlot(formID);
    break;
  }
  case 'SDOM': {
    unsigned formID = 0;
    FUN_1401317f0(file, &formID, sizeof(formID));
    static_cast<BGSModelMaterialSwap *>(item)->materialSwap =
        reinterpret_cast<void *>(static_cast<unsigned __int64>(formID));
    break;
  }
  }
}
}   // namespace f4m_140075cd0

// @f4 0x140075fd0
namespace f4m_140075fd0 {
void FUN_140075fd0(void* self, void* other) {
    if (!other) return;
    if (*(uint8_t*)((char*)other + 0x1a) != *(uint8_t*)((char*)self + 0x1a)) return;
    *(int*)((char*)self + 0x178) = *(int*)((char*)other + 0x178);
    *(int*)((char*)self + 0x17c) = *(int*)((char*)other + 0x17c);
}
}   // namespace f4m_140075fd0
