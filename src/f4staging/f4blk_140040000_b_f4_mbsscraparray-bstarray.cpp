// src/f4staging/f4blk_140040000_b_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include <new>

// @f4 0x14004baa0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14004baa0 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class BGSKeyword {
  public:
    enum KeywordType { AttachPoint = 2 };
    static BGSKeyword *GetTypedKeywordByIndex(KeywordType, unsigned short);
};

struct BGSAttachParentArray : BaseFormComponent {
    unsigned short *pArray;
    unsigned uiSize;
};

template <class T, class U> struct BSTTuple {
    T First;
    U Second;
    bool operator==(const BSTTuple &rhs) const { return First == rhs.First && Second == rhs.Second; }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
  public:
    explicit BSScrapArray(unsigned count) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
        InitialReserve(allocator, count, sizeof(T));
    }
    __forceinline ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    __forceinline void Add(const T &item) {
        unsigned i =
            AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, sizeof(T));
        if (i != ~0u)
            new (static_cast<T *>(data) + i) T(item);
    }
    unsigned Find(const T &item) const {
        unsigned index = ~0u;
        for (unsigned i = 0; i < size && index == ~0u; ++i)
            if (static_cast<const T *>(data)[i] == item)
                index = i;
        return index;
    }
};

struct INSTANCE_FILTER {
    unsigned uiLevelOverride;
};
namespace BSRandom {
unsigned UnsignedInt(unsigned aMax);
int Int(int aMin, int aMax);
}

namespace BGSMod {
namespace Attachment {
class Mod;
struct Instance {
    Mod *pMod;
    unsigned char ucIndex;
    bool bOptional : 1;
    bool bChildrenExclusive : 1;
};
}
struct Container {
    struct BlockHeader {
        unsigned length : 24;
        unsigned id : 8;
    };
    char *pBuffer;
    unsigned uiSize;
    struct Data {
        Attachment::Instance *items;
        unsigned count;
        Data(Attachment::Instance *p, unsigned n) : items(p), count(n) {}
    };
    Data GetInstances() const {
        BlockHeader *header = pBuffer ? reinterpret_cast<BlockHeader *>(pBuffer + uiSize) : 0;
        if (header) {
            unsigned offset = 0;
            for (unsigned i = 0; i < 2; ++i, ++header) {
                if (header->id == 0) {
                    return Data(reinterpret_cast<Attachment::Instance *>(pBuffer + offset),
                                header->length / sizeof(Attachment::Instance));
                }
                if (header->id == 255)
                    break;
                offset += header->length;
            }
        }
        return Data(0, 0);
    }
};

namespace Attachment {
class Mod : public TESForm {
  public:
    char nameDescriptionAndModel[0x88 - sizeof(TESForm)];
    Container modData;
    BGSAttachParentArray AttachParents;
    char FilterKeywords[16];
    unsigned short pAttachPoint;
    unsigned char cTargetFormType, cMaxRank, cLvlsPerTierScaledOffset;
    char cPriority;
    bool bOptional : 1;
    bool bChildrenExclusive : 1;
    bool HasFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
    unsigned GetFilterChance(const INSTANCE_FILTER &, const Mod *, bool &) const;
};
}
}

typedef BSTTuple<const BGSKeyword *, unsigned> ParentData;
typedef BGSMod::Attachment::Instance ModInstance;
struct PickIndexFromArray {
    const INSTANCE_FILTER &filter;
    const ModInstance *const &mods;
};

template <class T, class Allocator> unsigned AddUnique(BSTArray<T, Allocator> &, const T &);
extern unsigned FUN_14004e140(BSTArray<ModInstance, BSScrapArrayAllocator> &, const ModInstance &);
extern BaseFormComponent *FUN_140154b60(TESForm *, unsigned);
extern unsigned FUN_14004c2f0(const PickIndexFromArray *, const BSScrapArray<unsigned> &);

namespace BGSMod {
// Both recursive calls enter this function directly. External linkage keeps the entry visible.
// src: PC_PDB_2019 0x14004baa0
void CollectModsFromModInstance(const Attachment::Instance &arInstance, const INSTANCE_FILTER &arFilter,
                                BSScrapArray<Attachment::Instance> &arOutModA,
                                BSScrapArray<const BGSKeyword *> &arOutParentA,
                                BSScrapArray<ParentData> &arUsedParentA, BGSKeyword *apParentKeyword,
                                int aiOverrideIndex) {
    if (!arInstance.pMod)
        return;

    BGSKeyword *attachPoint =
        BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::AttachPoint, arInstance.pMod->pAttachPoint);
    const unsigned index = aiOverrideIndex >= 0 ? aiOverrideIndex : arInstance.ucIndex;
    {
        const ParentData thisdata = {attachPoint, index};
        if (attachPoint) {
            if (attachPoint != apParentKeyword && arUsedParentA.Find(thisdata) != ~0u)
                return;
            if (!arInstance.pMod->HasFlag(7))
                AddUnique(arUsedParentA, thisdata);
        }
    }

    if (aiOverrideIndex >= 0) {
        Attachment::Instance addinst = arInstance;
        addinst.ucIndex = static_cast<unsigned char>(aiOverrideIndex);
        arOutModA.Add(addinst);
    } else {
        FUN_14004e140(arOutModA, arInstance);
    }
    BGSAttachParentArray *parents =
        static_cast<BGSAttachParentArray *>(FUN_140154b60(arInstance.pMod, 0x41505041));
    if (parents) {
        for (unsigned i = 0; i < parents->uiSize; ++i) {
            const BGSKeyword *keyword =
                BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::AttachPoint, parents->pArray[i]);
            if (keyword)
                AddUnique(arOutParentA, keyword);
        }
    }

    const Container::Data data = arInstance.pMod->modData.GetInstances();
    const ModInstance *pmoddata = data.items;
    const unsigned count = data.count;
    if (!count)
        return;
    if (!arInstance.bChildrenExclusive && !arInstance.pMod->bChildrenExclusive) {
        for (unsigned i = 0; i < count; ++i) {
            if (!arFilter.uiLevelOverride || pmoddata[i].ucIndex <= arFilter.uiLevelOverride)
                CollectModsFromModInstance(pmoddata[i], arFilter, arOutModA, arOutParentA, arUsedParentA,
                                           attachPoint, -1);
        }
        return;
    }

    // Exclusive children share a single roll.
    BSScrapArray<unsigned> mustpickA(count);
    BSScrapArray<unsigned> pickA(count);
    BSScrapArray<unsigned> etcA(count);
    BSScrapArray<unsigned> lvlkeyvalidA(count);
    BSScrapArray<unsigned> lvlvalidA(count);
    {
        unsigned roll = BSRandom::UnsignedInt(100);
        for (unsigned i = 0; i < count; ++i) {
            if (arFilter.uiLevelOverride && pmoddata[i].ucIndex > arFilter.uiLevelOverride)
                continue;
            lvlvalidA.Add(i);
            bool bdefault = false;
            if (pmoddata[i].pMod) {
                unsigned chance = pmoddata[i].pMod->GetFilterChance(arFilter, arInstance.pMod, bdefault);
                if (bdefault && !arInstance.bOptional) {
                    etcA.Add(i);
                } else if (chance) {
                    lvlkeyvalidA.Add(i);
                    if (roll <= chance)
                        pickA.Add(i);
                    if (chance >= 100)
                        mustpickA.Add(i);
                }
            }
        }
    }
    const ModInstance *child = 0;
    {
        const PickIndexFromArray pickindexfromarrayfunc = {arFilter, pmoddata};
        if (mustpickA.size)
            child = &pmoddata[FUN_14004c2f0(&pickindexfromarrayfunc, mustpickA)];
        else if (pickA.size)
            child = &pmoddata[FUN_14004c2f0(&pickindexfromarrayfunc, pickA)];
        else if (!arInstance.bOptional) {
            if (etcA.size)
                child = &pmoddata[FUN_14004c2f0(&pickindexfromarrayfunc, etcA)];
            else if (lvlkeyvalidA.size)
                child = &pmoddata[FUN_14004c2f0(&pickindexfromarrayfunc, lvlkeyvalidA)];
            else if (lvlvalidA.size)
                child = &pmoddata[FUN_14004c2f0(&pickindexfromarrayfunc, lvlvalidA)];
            else
                child = &pmoddata[static_cast<unsigned>(BSRandom::Int(0, count))];
        }
    }
    if (child)
        CollectModsFromModInstance(*child, arFilter, arOutModA, arOutParentA, arUsedParentA, attachPoint,
                                   index);
}
}
}   // namespace f4m_14004baa0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
