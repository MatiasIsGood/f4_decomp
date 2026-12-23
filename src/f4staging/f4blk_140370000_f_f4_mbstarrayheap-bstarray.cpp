// src/f4staging/f4blk_140370000_f_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSPointerHandle.h"
#include <new>

// @f4 0x14037f3d0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14037f3d0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class TESFile {
  public:
    char fileState[0x2b8];
    unsigned uiChunkSize;
};
class TESFullName : public BaseFormComponent {
  public:
    void *strFullName;
};
class BGSKeywordForm : public BaseFormComponent {
  public:
    char keywordData[0x18];
};
class TESFaction;
class BGSMusicType;
class BGSEncounterZone;
struct SpecialRefData;
struct UniqueNPCData;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
struct UnloadedRefData {
    unsigned uiRefID, uiParentSpaceID, uiCellKey;
};
typedef BSTArray<UnloadedRefData, BSTArrayHeapAllocator> RefArray;
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> Functor;
// Only the address of the removed ID set is passed to the membership test.
struct RemovedRefs {};
struct OverrideData {
    RefArray AddedDataA;
    RemovedRefs RemovedDataSet;
};
extern void *FUN_141b13f70(ScrapHeap *, size_t, size_t);
extern void FUN_141b14580(ScrapHeap *, void *);
extern TESFile *FUN_140153690(const TESForm *, int);
extern TESFile *FUN_1401322b0(TESFile *, unsigned);
extern bool FUN_140130a20(TESFile *, TESForm *);
extern CHUNK_ID FUN_1401316e0(TESFile *);
extern bool FUN_140131730(TESFile *);
extern bool FUN_1401317f0(TESFile *, void *, unsigned);
// SetSize takes the output array as its receiver and the chunk record count.
extern bool FUN_14038cc30(RefArray *, unsigned);
extern void FUN_1401549f0(unsigned &, TESFile *);
// GetIsElement takes the set following AddedDataA and a reference to the adjusted ID.
extern bool FUN_1401584b0(const RemovedRefs *, const unsigned &);

static inline unsigned GetSize(const BSTArrayBase &a) {
    return a.size;
}
static inline void Reserve(RefArray &array, unsigned count) {
    if (count > array.QAllocSize())
        array.SetAllocSize(Functor(&array), array.QAllocSize(), count, sizeof(UnloadedRefData));
}
static inline void Append(RefArray &array, const UnloadedRefData *entries, unsigned sourceIndex) {
    unsigned i = array.AddUninitialized(Functor(&array), array.QAllocSize(), sizeof(UnloadedRefData));
    if (i != ~0u)
        new (&static_cast<UnloadedRefData *>(array.data)[i]) UnloadedRefData(entries[sourceIndex]);
}

class BGSLocation : public TESForm, public TESFullName, public BGSKeywordForm {
  public:
    BGSLocation *pParentLoc;
    TESFaction *pUnreportedCrimeFaction;
    BGSMusicType *pMusicType;
    BGSEncounterZone *pZone;
    ObjectRefHandle hWorldLocMarker;
    float fWorldLocRadius;
    float fActorFadeMult;
    ObjectRefHandle hHorseLocMarker;
    BSTArray<SpecialRefData, BSTArrayHeapAllocator> SpecialRefsA;
    BSTArray<UniqueNPCData, BSTArrayHeapAllocator> UniqueNPCsA;
    OverrideData *pOverrideData;
    bool LoadPersistentRefChunk(RefArray &aOutArray);
};

// src: PC_PDB_2019 0x14037f3d0
bool BGSLocation::LoadPersistentRefChunk(RefArray &aOutArray) {
    MemoryContext context(0x68);
    if (aOutArray.data) {
        aOutArray.Deallocate();
        aOutArray.size = 0;
    }
    TESFile *file = FUN_140153690(this, 0);
    if (file && (file = FUN_1401322b0(file, 65536)) && FUN_140130a20(file, this)) {
        for (CHUNK_ID chunk = FUN_1401316e0(file); chunk; chunk = FUN_1401316e0(file)) {
            if (chunk == 'RPCL') {
                unsigned count = file->uiChunkSize / sizeof(UnloadedRefData);
                if (count) {
                    UnloadedRefData *records = static_cast<UnloadedRefData *>(FUN_141b13f70(
                        MemoryManager::Instance().GetThreadScrapHeap(), count * sizeof(UnloadedRefData), 8));
                    FUN_1401317f0(file, records, count * sizeof(UnloadedRefData));
                    FUN_14038cc30(&aOutArray, count);
                    RemovedRefs *removed = 0;
                    if (pOverrideData)
                        removed = &pOverrideData->RemovedDataSet;
                    for (unsigned i = 0; i < count; ++i) {
                        UnloadedRefData &entry = records[i];
                        FUN_1401549f0(entry.uiRefID, file);
                        FUN_1401549f0(entry.uiParentSpaceID, file);
                        if (!removed || !FUN_1401584b0(removed, entry.uiRefID)) {
                            UnloadedRefData &dest = static_cast<UnloadedRefData *>(aOutArray.data)[i];
                            dest.uiRefID = records[i].uiRefID;
                            dest.uiParentSpaceID = records[i].uiParentSpaceID;
                            dest.uiCellKey = records[i].uiCellKey;
                        }
                    }
                    FUN_141b14580(MemoryManager::Instance().GetThreadScrapHeap(), records);
                }
            }
            if (!FUN_140131730(file))
                break;
        }
    }
    if (pOverrideData) {
        Reserve(aOutArray, aOutArray.size + GetSize(pOverrideData->AddedDataA));
        for (unsigned i = 0; i < pOverrideData->AddedDataA.size; ++i)
            Append(aOutArray, static_cast<UnloadedRefData *>(pOverrideData->AddedDataA.data), i);
    }
    return GetSize(aOutArray) != 0;
}
}   // namespace f4m_14037f3d0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
