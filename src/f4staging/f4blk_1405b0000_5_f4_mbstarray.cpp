// src/f4staging/f4blk_1405b0000_5_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x1405b58e0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1405b58e0 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BGSCharacterTint {
namespace Template {
class Groups;
struct Entry {
    char description[0x18];
    unsigned eSlot;
};
} // namespace Template
class Entry {
  public:
    virtual ~Entry();
    Template::Entry *pTemplate;
    unsigned short usIDLink;
    unsigned char cTintingValue;
};

class PaletteEntry : public Entry {
  public:
    unsigned uiTintingColor;
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
  public:
    EntryArray() { size = 0; }
    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    struct iterator {
        Entry **p;
        iterator(Entry **v) : p(v) {}
        bool operator!=(const iterator &v) const { return p != v.p; }
        iterator &operator++() {
            ++p;
            return *this;
        }
        Entry *operator*() const { return *p; }
    };
    iterator begin() const { return !size ? 0 : static_cast<Entry **>(data); }
    iterator end() const { return !size ? 0 : static_cast<Entry **>(data) + size; }
    ~EntryArray() { Clear(); }
};

class Entries : public EntryArray {
  public:
    Entry *GetFirstEntryForSlot(unsigned slot) {
        for (auto it = begin(), last = end(); it != last; ++it) {
            Entry *e = *it;
            if (e->pTemplate && e->pTemplate->eSlot == slot) {
                return e;
            }
        }
        return 0;
    }

    void RemoveAll() {
        iterator first = begin();
        iterator last = end();
        for (; first != last; ++first)
            delete *first;
        Clear();
    }
    ~Entries() { RemoveAll(); }
};
} // namespace BGSCharacterTint
using BGSCharacterTint::Entries;
using BGSCharacterTint::Entry;

class NiColorA {
  public:
    float r, g, b, a;
    void Set(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) {
        const float scale = 1.f / 255.f;
        r = red * scale;
        g = green * scale;
        b = blue * scale;
        a = alpha * scale;
    }
};

class TESRace {
  public:
    char raceData[0x698];
    struct FaceData {
        const BGSCharacterTint::Template::Groups *groups;
    };
    FaceData *pFaceRelatedData[2];
};

class PlayerCharacter {
  public:
    char actorState[0xd00];
    Entries *pTintingData;
};
extern PlayerCharacter *DAT_145aa4388;
extern bool DAT_143733ce0;
enum SEX : int;
class TESActorBase : public TESForm {
  public:
    char components[0x1b8 - sizeof(TESForm)];
};

class TESNPC : public TESActorBase {
  public:
    TESRace *pRace;
    char npcData[0x2ea - 0x1c0];
    unsigned char uiBodyTintColorR, uiBodyTintColorG, uiBodyTintColorB, uiBodyTintColorA;
    char tintData[0x300 - 0x2ee];
    Entries *pTintingData;

    void CalculateBodyTintColor(NiColorA &, Entry *, bool, bool);
};
extern bool FUN_140679b20(TESNPC *);
extern void FUN_1402a4740(Entries *, const Entries &);
extern SEX FUN_1405a2560(const TESActorBase *);
extern void FUN_1402a48e0(Entries *, const BGSCharacterTint::Template::Groups *);

// src: PC_PDB_2019 0x1405b58e0
void TESNPC::CalculateBodyTintColor(NiColorA &arResult, Entry *apSkinToneTintingEntry, bool abForceCalculate,
                                    bool abAllowCheckout) {
    bool isPlayer = GetFormID() == 7;
    if (abForceCalculate || isPlayer || !DAT_143733ce0 || !FUN_140679b20(this)) {
        Entries tintingArray;
        Entry *tint = 0;
        if (apSkinToneTintingEntry) {
            tint = apSkinToneTintingEntry;
        } else {
            if (DAT_145aa4388 && isPlayer)
                FUN_1402a4740(&tintingArray, *DAT_145aa4388->pTintingData);
            else if (pTintingData)
                FUN_1402a4740(&tintingArray, *pTintingData);
            TESRace *race = pRace;
            TESRace::FaceData *face = race ? race->pFaceRelatedData[FUN_1405a2560(this)] : 0;
            FUN_1402a48e0(&tintingArray, face ? face->groups : 0);
            tint = tintingArray.GetFirstEntryForSlot(12);
        }

        if (tint) {
            unsigned color = static_cast<BGSCharacterTint::PaletteEntry *>(tint)->uiTintingColor;
            static const float inv255 = 1.f / 255.f;
            NiColorA tintColor = {float((unsigned char)color) * inv255,
                                  float((unsigned char)((unsigned short)color >> 8)) * inv255,
                                  float((unsigned char)(color >> 16)) * inv255, 1};
            uiBodyTintColorR = (unsigned char)(tintColor.r * 255.f);
            uiBodyTintColorG = (unsigned char)(tintColor.g * 255.f);
            uiBodyTintColorB = (unsigned char)(tintColor.b * 255.f);
            uiBodyTintColorA = (unsigned char)(tint->cTintingValue * .01f * 255.f);
        } else {
            uiBodyTintColorR = 128;
            uiBodyTintColorG = 128;
            uiBodyTintColorB = 128;
            uiBodyTintColorA = 255;
        }
    }
    arResult.Set(uiBodyTintColorR, uiBodyTintColorG, uiBodyTintColorB, uiBodyTintColorA);
}
}   // namespace f4m_1405b58e0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
