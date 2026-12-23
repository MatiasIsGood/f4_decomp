// src/f4staging/f4blk_1403e0000_d_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BaseFormComponent.h"
#include "TESFileContainer.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"

// @f4 0x1403edf30
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1403edf30 {
// Source: disassembly of 0x1403edf30 + shared headers BSTArray.h, BSScrapArray.h, BaseFormComponent.h,
// TESFileContainer.h, BSHandleRefObject.h, BSTEventSink.h, IAnimationGraphManagerHolder.h; layouts of TESForm,
// IKeywordFormBase and TESObjectREFR copied from TESForm.h, IKeywordFormBase.h and TESObjectREFR.h (flag-only, Q5 debt);
// IKeywordFormBase slot 2 named from the map's CollectAllKeywords overrides (TESObjectREFR's vftable slot 2 = 0x1403f6e40).
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TBO_InstanceData;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
    struct Event;
}

// src: PC_PDB_2019 bscore/bstarray.h:255 (BSTArray<T, Allocator> : Allocator, BSTArrayBase; flag-only copy of BSTArray_inst.h)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: PC_PDB_2019 BSTArray<...,BSScrapArrayAllocator>::BSTArray(unsigned int) (map); body from the disassembly
    BSTArray(uint32_t auiReserve) {
        InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserve, sizeof(T));
    }
    // src: PC_PDB_2019 BSTArray<...,BSScrapArrayAllocator>::~BSTArray (map); body from the disassembly
    ~BSTArray() {
        if (Allocator::QBuffer()) {
            Allocator::Deallocate();
            size = 0;
        }
    }
    // src: reasoned (null when empty, as the disassembly's begin/end test shows)
    T* begin() { return size == 0 ? 0 : static_cast<T*>(Allocator::QBuffer()); }
    // src: reasoned (null when empty, as the disassembly's begin/end test shows)
    T* end() { return size == 0 ? 0 : static_cast<T*>(Allocator::QBuffer()) + size; }
};

// src: PC_PDB_2019 BSScrapArray<T>::BSScrapArray(unsigned int) (map)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

// shared/formcomponents/tesform.h:263 (flag-only copy of TESForm.h, fields up to the last one used)
class TESForm : public BaseFormComponent {
public:
    void SetInGameFormFlags(unsigned short ausFlags, bool abSet);   // src: PC_PDB_2019 (map 0x1401547a0)

    TESFileContainer SourceFiles;   // 0x8
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
};

// src: PC_PDB_2019 BGSKeyword (TESForm base)
class BGSKeyword : public TESForm {
};

// shared/formcomponents/ikeywordformbase.h:20 (flag-only copy of IKeywordFormBase.h)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();   // slot 0 (+0x0)
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8), as IKeywordFormBase.h
    // slot 2 (+0x10): src: PC_PDB_2019 ?CollectAllKeywords@TESObjectREFR@@UEBAXAEAV?$BSScrapArray@PEBVBGSKeyword@@@@PEBVTBO_InstanceData@@@Z (map)
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arKeywords, const TBO_InstanceData* apInstanceData) const;
};

// shared/tesforms/world/tesobjectrefr.h:367 (flag-only copy of TESObjectREFR.h, bases up to the last one used)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase {
public:
    void UpdateCachedAttractFormFlag();
};

// src: reasoned (keyword attract-flag test inlined into 0x1403edf30)
inline bool IsAttractKeyword(const BGSKeyword* apKeyword) {
    return apKeyword && ((unsigned char)(apKeyword->sInGameFormFlags >> 5) & 1);   // Q14: byte-truncated shift, as the disassembly reads it
}

// src: PC_PDB_2019 0x1403edf30
void TESObjectREFR::UpdateCachedAttractFormFlag() {
    bool bAttract = false;
    BSScrapArray<const BGSKeyword*> keywords(32);
    CollectAllKeywords(keywords, 0);
    for (const BGSKeyword* pKeyword : keywords) {
        bAttract |= IsAttractKeyword(pKeyword);   // Q14: |= accumulate chosen for the bytes (sets the game's loop shape)
        if (bAttract)
            break;
    }
    bool bCached = (sInGameFormFlags >> 5) & 1;   // Q14: separate local chosen for the bytes (the game's compare order)
    if (bCached != bAttract)
        SetInGameFormFlags(0x20, bAttract);
}
}   // namespace f4m_1403edf30
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
