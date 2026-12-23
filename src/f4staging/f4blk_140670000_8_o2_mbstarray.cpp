// src/f4staging/f4blk_140670000_8_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x140678b20
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140678b20 {
#define BSTARRAY_SPECIAL_MEMBERS

class TESNPC;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
public:
    const BSTSmartPointer &operator=(const BSTSmartPointer &);
    T *ptr;
};
namespace BSFaceGenUtils { class FaceGenData; }
typedef BSTSmartPointer<BSFaceGenUtils::FaceGenData,BSTSmartPointerIntrusiveRefCount> FaceDataPtr;
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator {
        T *current;
        iterator(T *entry) : current(entry) {}
        T &operator*() const { return *current; }
        iterator &operator++() { ++current; return *this; }
        bool operator!=(const iterator &rhs) const { return current != rhs.current; }
    };
    iterator begin() const {
        T *p = static_cast<T *>(this->data);
        unsigned n = size;
        return !n ? 0 : p;
    }
    iterator end() const {
        T *p = static_cast<T *>(this->data);
        unsigned n = size;
        return !n ? 0 : p + n;
    }
    BSTArray() { size = 0; }
    ~BSTArray() { Clear(); }
    void Clear() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
    void Push(const T &value) {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        unsigned index = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != static_cast<unsigned>(-1)) {
            T *slot = static_cast<T *>(this->data) + index;
            if (slot) new (slot) T(value);
        }
    }
};
typedef BSTArray<TESNPC *,BSTArrayHeapAllocator> NPCArray;
namespace BGSCharacterTint {
class Entry { public: virtual ~Entry(); };
namespace Template {class Groups;}
class Entries : public BSTArray<Entry *,BSTArrayHeapAllocator> {
public:
    __forceinline ~Entries() {
        for (Entry *entry : *this) delete entry;
        Clear();
    }
    void MakeContiguous(const Template::Groups *);
};
}
class TESNPC {
public:
    char actorBaseData[0x300];
    BGSCharacterTint::Entries *pTintingData;
    const BGSCharacterTint::Template::Groups *GetTintingTemplate() const;
};
class Actor {
public:
    TESNPC *GetNPC() const;
};
class PlayerCharacter : public Actor {
public:
    char playerState[0xd00];
    BGSCharacterTint::Entries *pTintingData;
};
class BSFaceGenPendingHeadData {
public:
    char headData[0x83];
    bool bCustomizationPending;
};
class BSFaceGenManager {
public:
    struct PendingCustomizationData {
        TESNPC *pNPC;
        void *spGeom;
        BSFaceGenPendingHeadData *spPendingHeadData;
        void (*pOnFinish)(void *);
        void *pOnFinishData;
        bool bUpdateBodyTint, bInitialize, bBlocking;
        FaceDataPtr spFaceGenData;
    };
    char pendingQueues[0x31b8];
    PendingCustomizationData CurrentPendingCustomization, NextPendingCustomization;
    BSSpinLock PendingCustomizationTextureUpdateLock;
    void *pCustomizationBuffer;
    char OwnCustomizationData[0x238];
    TESNPC *pCachedNPC;
    FaceDataPtr spCachedFaceGenData;
    NPCArray CachedNPCsA;
    unsigned uiCurrentPresetPreloading, uiPresetPreloadingPivot;
    enum PendingTextureState { Loading = 3 } ePendingState;

    void PreLoadPresetsTextures(const FaceDataPtr &, TESNPC *, const NPCArray *, unsigned) throw(); // Q14: nonthrowing preload
};
extern bool FUN_14067c090(const NPCArray *, NPCArray &);
extern bool FUN_14068aa60(const BSFaceGenUtils::FaceGenData &);
extern void FUN_1402a4740(BGSCharacterTint::Entries *, const BGSCharacterTint::Entries *);
extern bool FUN_140689bb0(TESNPC &, const BGSCharacterTint::Entries &, BSFaceGenUtils::FaceGenData &, void *, unsigned, bool);
extern PlayerCharacter *DAT_145aa4388;
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(DAT_146a8c9c0) {
        DAT_146a8c9c0 = context;
    }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
// src: PC_PDB_2019 0x140678b20
void BSFaceGenManager::PreLoadPresetsTextures(const FaceDataPtr &aspFaceGenData, TESNPC *apNPC,
    const NPCArray *pCharacterPresetsA, unsigned uiPivotIndex) throw() {
    MemoryContext context(78);
    if (CurrentPendingCustomization.spPendingHeadData)
        CurrentPendingCustomization.spPendingHeadData->bCustomizationPending = false;
    if (CurrentPendingCustomization.pOnFinish)
        CurrentPendingCustomization.pOnFinish(CurrentPendingCustomization.pOnFinishData);
    pCachedNPC = apNPC;
    spCachedFaceGenData = aspFaceGenData;
    if (pCharacterPresetsA)
        FUN_14067c090(pCharacterPresetsA, CachedNPCsA);
    else
        CachedNPCsA.Push(apNPC);
    uiPresetPreloadingPivot = uiPivotIndex < CachedNPCsA.size ? uiPivotIndex : 0;
    if (!FUN_14068aa60(*spCachedFaceGenData.ptr)) ePendingState = Loading;
    if (ePendingState != Loading) {
        TESNPC *preset = static_cast<TESNPC **>(CachedNPCsA.data)[uiPresetPreloadingPivot];
        BGSCharacterTint::Entries tintingArray;
        const BGSCharacterTint::Entries *tints = preset == DAT_145aa4388->GetNPC() ?
            DAT_145aa4388->pTintingData : preset->pTintingData;
        if (tints) FUN_1402a4740(&tintingArray, tints);
        tintingArray.MakeContiguous(preset->GetTintingTemplate());
        FUN_140689bb0(*preset, tintingArray, *spCachedFaceGenData.ptr, pCustomizationBuffer, 0, true);
        uiCurrentPresetPreloading = uiPresetPreloadingPivot;
        ePendingState = Loading;
    } else {
        uiCurrentPresetPreloading = static_cast<unsigned>(-2);
    }
}
}   // namespace f4m_140678b20
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
