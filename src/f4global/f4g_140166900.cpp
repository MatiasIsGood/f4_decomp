#include <new>
#include <stddef.h>
class SpellItem;
class TESLevSpell;
class TESShout;
struct SpellMemory {
    void* FUN_141b0efd0(size_t size, unsigned alignment, bool aligned);
    void FUN_141b0f2e0(void* block, bool aligned);
    void FUN_141b0f450(unsigned* state);
};
extern SpellMemory DAT_1438cc980;
extern unsigned DAT_1438cce00;
inline SpellMemory& spellMemory() {
    if (DAT_1438cce00 != 2)
        DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
    return DAT_1438cc980;
}
struct SpellListData {
    SpellItem** spells;
    TESLevSpell** leveled;
    TESShout** shouts;
    unsigned count, leveledCount, shoutCount;
    SpellListData() : spells(0), leveled(0), shouts(0), count(0), leveledCount(0), shoutCount(0) {}
    static void* operator new(size_t size) {
        return spellMemory().FUN_141b0efd0(size, 0, false);
    }
};
enum SpellAllocation { spellArray };
inline void* operator new[](size_t size, SpellAllocation) {
    return spellMemory().FUN_141b0efd0(size, 0, false);
}

class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESSpellList : public BaseFormComponent {
public:
    SpellListData* data;
    void CopyComponent(BaseFormComponent* source);
};
extern void FUN_140167220(TESSpellList*);
extern void FUN_140021bd0(void*);
extern void* FUN_140042ee0(size_t);
enum FormAllocation { formArray };
inline void* operator new[](size_t bytes, FormAllocation) {
    return FUN_140042ee0(bytes);
}
// src: TESSpellList RTTI and the component copy virtual.
void TESSpellList::CopyComponent(BaseFormComponent* source) {
    TESSpellList* from = dynamic_cast<TESSpellList*>(source);
    if (from) {
        if (from->data) {
            if (!data)
                data = new SpellListData();
            if (from->data->count != data->count) {
                FUN_140021bd0(data->spells);
                data->spells = 0;
            }
            if (from->data->count) {
                if (from->data->count != data->count) {
                    data->spells = new (formArray) SpellItem*[from->data->count];
                    data->count = from->data->count;
                }
                for (unsigned i = 0; i < from->data->count; ++i)
                    data->spells[i] = from->data->spells[i];
            } else {
                data->count = 0;
            }
            if (from->data->leveledCount != data->leveledCount) {
                void* old = data->leveled;
                spellMemory().FUN_141b0f2e0(old, false);
                data->leveled = 0;
            }
            if (from->data->leveledCount) {
                if (from->data->leveledCount != data->leveledCount) {
                    data->leveled = new (spellArray) TESLevSpell*[from->data->leveledCount];
                    data->leveledCount = from->data->leveledCount;
                }
                for (unsigned i = 0; i < from->data->leveledCount; ++i)
                    data->leveled[i] = from->data->leveled[i];
            } else {
                data->leveledCount = 0;
            }
            if (from->data->shoutCount != data->shoutCount) {
                void* old = data->shouts;
                spellMemory().FUN_141b0f2e0(old, false);
                data->shouts = 0;
            }
            if (from->data->shoutCount) {
                if (from->data->shoutCount != data->shoutCount) {
                    data->shouts = new (spellArray) TESShout*[from->data->shoutCount];
                    data->shoutCount = from->data->shoutCount;
                }
                for (unsigned i = 0; i < from->data->shoutCount; ++i)
                    data->shouts[i] = from->data->shouts[i];
            } else {
                data->shoutCount = 0;
            }
        } else {
            FUN_140167220(this);
        }
    }
}
