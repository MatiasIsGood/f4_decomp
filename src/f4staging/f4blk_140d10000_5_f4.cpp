// src/f4staging/f4blk_140d10000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x140d15450
namespace f4m_140d15450 {
class BGSLoadGameBuffer;
class BGSSaveLoadGame;
class TESForm;
extern bool FUN_140d06bc0(BGSLoadGameBuffer*, unsigned&);
extern void FUN_140d06e20(BGSLoadGameBuffer*, void*, unsigned, unsigned);
extern unsigned FUN_140d06dc0(BGSLoadGameBuffer*);

struct EffectItem {
    char effectData[16];
    void* baseEffect;
    char conditions[16];
};
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fc0(BSTArrayBase*);
extern void FUN_141b11250(BSTArrayHeapAllocator*);
extern bool FUN_140d18e60(void*, unsigned);
extern void FUN_14006d110(EffectItem*, BGSLoadGameBuffer*);
extern void FUN_14006cda0(EffectItem*);
extern bool FUN_14006cfe0(EffectItem const*, EffectItem const*);

struct EffectArray : BSTArrayHeapAllocator, BSTArrayBase {
    EffectArray() { FUN_141b10fd0(this); FUN_141b10d00(this); }
    EffectItem* items() const { return static_cast<EffectItem*>(data); }
    void erase(unsigned i) {
        if (size == 1) {
            if (data) {
                FUN_14006cda0(items());
                size = 0;
            }
        } else {
            FUN_14006cda0(items() + i);
            MoveItems(data, i, i + 1, size - i - 1, sizeof(EffectItem));
            --size;
        }
    }
    ~EffectArray() {
        EffectItem* item = items();
        if (item) {
            unsigned n = size;
            if (n) {
                size_t remaining = n;
                do {
                    FUN_14006cda0(item++);
                } while (--remaining);
            }
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

struct FormDispatch {
    void (*other[65])();
    void (*setFormID)(TESForm*, unsigned, bool);
};
class TESForm {
public:
    FormDispatch* methods;
    char record[12];
    unsigned formID;
    unsigned short flags;
    unsigned char formType;
};
class AlchemyItem : public TESForm {
public:
    char magicData[0x98 - 0x20];
    EffectItem** effects;
    unsigned __int64 allocation;
    unsigned effectCount;
    EffectItem* effect(unsigned index) const { return index < effectCount ? effects[index] : 0; }
};
extern TESForm* FUN_140152c90(unsigned);
extern void FUN_141b10830(unsigned&, unsigned __int64, unsigned);
extern void FUN_141b107a0(unsigned&, unsigned, unsigned);
extern void FUN_140cddf70(BGSSaveLoadGame*, TESForm*);
extern void FUN_140cdd160(BGSSaveLoadGame*, unsigned);
extern AlchemyItem* FUN_140d15b00(const EffectArray&, bool);
extern BGSSaveLoadGame* DAT_145a73360;

struct CreatedMagicItemData {
    AlchemyItem* item;
    unsigned useCount;
};
struct MapEntry;
struct NoOpPreviousValueFunctor {};
struct MapKernel;
extern bool FUN_140d16cc0(MapKernel*, MapEntry*, unsigned, unsigned const&, CreatedMagicItemData const&, NoOpPreviousValueFunctor&);
extern void FUN_140d184d0(MapKernel*);
struct MapKernel {
    unsigned flags, capacity, freeCount, freeIndex;
    MapEntry* sentinel;
    void* allocator;
    MapEntry* entries;
    __forceinline void set(const unsigned& key, const CreatedMagicItemData& value) {
        unsigned crc;
        FUN_141b107a0(crc, key, 0);
        unsigned hash = crc;
        NoOpPreviousValueFunctor handler;
        while (!FUN_140d16cc0(this, entries, hash, key, value, handler))
            FUN_140d184d0(this);
    }
};
struct SetEntry {
    TESForm* item;
    SetEntry* next;
};
struct DeleteSet {
    void* policy;
    unsigned flags, capacity, freeCount, freeIndex;
    SetEntry* sentinel;
    void* allocator;
    SetEntry* entries;
    __forceinline void remove(TESForm* form) {
        unsigned hash;
        FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(form), 0);
        if (!entries)
            return;
        SetEntry* entry = entries + (hash & (capacity - 1));
        if (!entry->next)
            return;
        SetEntry* previous = 0;
        do {
            if (entry->item == form) {
                SetEntry* next = entry->next;
                if (next == sentinel) {
                    if (previous)
                        previous->next = sentinel;
                    entry->next = 0;
                } else {
                    entry->next = 0;
                    memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                    next->next = 0;
                }
                ++freeCount;
                return;
            }
            previous = entry;
            entry = entry->next;
        } while (entry != sentinel);
    }
};
struct PotionTable {
    void* policy;
    MapKernel kernel;
};
class BGSCreatedObjectManager {
    char enchantmentArrays[0x38];
    PotionTable Potions, Poisons;
    DeleteSet QueuedDeleteMagicItems;
    __forceinline void remember(AlchemyItem* item, unsigned count, bool poison) {
        if (poison) {
            unsigned key = item->formID;
            CreatedMagicItemData value = {item, count};
            Poisons.kernel.set(key, value);
        } else {
            unsigned key = item->formID;
            CreatedMagicItemData value = {item, count};
            Potions.kernel.set(key, value);
        }
    }
protected:
    void LoadPotion(BGSLoadGameBuffer* apLoadGameBuffer, bool abPoison);
};

// src: PC_PDB_2019 0x140d15450
void BGSCreatedObjectManager::LoadPotion(BGSLoadGameBuffer* apLoadGameBuffer, bool abPoison) {
    unsigned iid = 0, uiusecount = 0;
    EffectArray effectdataA;
    FUN_140d06bc0(apLoadGameBuffer, iid);
    FUN_140d06e20(apLoadGameBuffer, &uiusecount, sizeof(uiusecount), sizeof(uiusecount));
    unsigned count = FUN_140d06dc0(apLoadGameBuffer);
    FUN_140d18e60(&effectdataA, count);
    for (unsigned i = 0; i < count; ++i) {
        FUN_14006d110(effectdataA.items() + i, apLoadGameBuffer);
        if (!effectdataA.items()[i].baseEffect) {
            effectdataA.erase(i);
            --i;
            --count;
        }
    }
    TESForm* form = FUN_140152c90(iid);
    if (form) {
        if (form->formType == 0x30) {
            AlchemyItem* potion = static_cast<AlchemyItem*>(form);
            if (effectdataA.size == potion->effectCount) {
                bool equal = true;
                for (unsigned i = 0; i < effectdataA.size && equal; ++i)
                    equal = !FUN_14006cfe0(effectdataA.items() + i, potion->effect(i));
                if (equal) {
                    QueuedDeleteMagicItems.remove(potion);
                    remember(potion, uiusecount, abPoison);
                    return;
                }
            }
        }
        FUN_140cddf70(DAT_145a73360, form);
    }
    FUN_140cdd160(DAT_145a73360, iid);
    AlchemyItem* potion = FUN_140d15b00(effectdataA, abPoison);
    potion->methods->setFormID(potion, iid, true);
    remember(potion, uiusecount, abPoison);
}
}   // namespace f4m_140d15450
