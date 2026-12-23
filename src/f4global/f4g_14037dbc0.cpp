#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSPointerHandle.h"
#include <new>

extern __declspec(thread) unsigned DAT_146a8c9c0;

// Restores the previous memory context on exit.
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class ScrapHeap;
class TESFile {
public:
    char fileState[0x2b0];
    unsigned short formVersion;
    char chunkHeader[6];
    unsigned uiChunkSize;  // 0x2b8
    unsigned uiChunkHeaderOffset;
    unsigned uiCurrentFileOffset;  // 0x2c0
};
class TESFullName : public BaseFormComponent {
public:
    void* strFullName;
};
class BGSKeywordForm : public BaseFormComponent {
public:
    char keywordData[0x18];
};
class TESNPC : public TESForm {
};
class BGSLocationRefType : public TESForm {
};
class TESWorldSpace;
class BGSMusicType;
class TESFaction;
class BGSEncounterZone;
class BGSLocation;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
// The member returns its handle through the storage passed after this.
extern ObjectRefHandle* FUN_140411410(TESObjectREFR* self, ObjectRefHandle* result);

// Only the low byte of the returned form type is compared.
extern int FUN_1401312a0(TESFile* self);                                // TESFile::GetTESForm
extern TESFile* FUN_140153690(const TESForm* self, int aiIndex);        // TESForm::GetFile
extern void FUN_140154520(TESForm* self, TESFile* apFile);              // TESForm::LoadForm
extern void FUN_140153d70(TESForm* self, bool abInit);                  // TESForm::SetInitialized
extern TESFile* FUN_1401536f0(const TESForm* self);                     // TESForm::GetOwnerMaster
// Chunk tags are compared as signed 32-bit values.
extern int FUN_1401316e0(TESFile* self);                                // TESFile::GetTESChunk
extern MemoryManager& FUN_1400048a0();                                  // MemoryManager::Instance (the kept copy)
extern void* FUN_141b13f70(ScrapHeap* self, unsigned __int64 aSize, unsigned __int64 aAlignment);  // ScrapHeap::Allocate
extern void FUN_141b14580(ScrapHeap* self, void* apMem);                // ScrapHeap::Deallocate
extern bool FUN_1401317f0(TESFile* self, void* apData, unsigned int auiMaxSize);  // TESFile::GetChunkData
extern void FUN_1401549f0(unsigned int& aiID, TESFile* apFile);         // TESForm::AddCompileIndex
extern TESForm* FUN_140152c90(unsigned int aiSearchID);                 // TESForm::GetFormByNumericID
extern void FUN_140496450(TESWorldSpace* self, unsigned int auiKey, BGSLocation* apLoc);  // TESWorldSpace::SetLocationForCellKey
extern void FUN_141b107a0(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);  // BSCRC32::GenerateCRC
extern void FUN_140154230(const TESForm* self, TESFile* apFile);        // TESForm::LoadVMData
extern void FUN_140159870(TESFullName* apFullName, TESFile* apFile);    // TESFullName::LoadFullNameChunk
extern void FUN_1401544d0(TESForm* self, TESFile* apFile);              // TESForm::LoadSoundTagComponent
extern void FUN_1401410d0(BGSKeywordForm* self, TESFile* apFile);       // BGSKeywordForm::Load
extern void FUN_140051400(BGSMod::Template::Items* self, TESFile* apFile);                 // BGSMod::Template::Items::Load
extern bool FUN_140131730(TESFile* self);                               // TESFile::NextChunk

struct UniqueNPCData {
    TESNPC* pNPC;
    unsigned uiRefID;
    BGSLocation* pEditorLoc;
};
struct SpecialRefData {
    BGSLocationRefType* pRefType;
    unsigned uiRefID;
    unsigned uiParentSpaceID;
    unsigned uiCellKey;
};
struct UnloadedRefData {
    unsigned uiRefID;
    unsigned uiParentSpaceID;
    unsigned uiCellKey;
};
template <class T> inline void RemoveIndex(BSTArray<T, BSTArrayHeapAllocator>& entries, unsigned i)
{
    if (entries.size == 1) {
        if (entries.data)
            entries.size = 0;
    } else {
        entries.MoveItems(entries.data, i, i + 1, entries.size - i - 1, sizeof(T));
        --entries.size;
    }
}
template <class T> inline void AllocateSufficient(BSTArray<T, BSTArrayHeapAllocator>& arArray, unsigned auiNumToAdd)
{
    unsigned uiNewSize = arArray.size + auiNumToAdd;
    if (uiNewSize > arArray.capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arArray);
        arArray.SetAllocSize(functor, arArray.capacity, uiNewSize, sizeof(T));
    }
}
extern bool FUN_140385d30(TESFile* self, UniqueNPCData* apData, unsigned int auiCount);   // TESFile::GetChunkDataStructArrayStream<UniqueNPCData>
extern bool FUN_140385ba0(TESFile* self, SpecialRefData* apData, unsigned int auiCount);  // TESFile::GetChunkDataStructArrayStream<SpecialRefData>
extern unsigned int FUN_1403892b0(BSTArray<UniqueNPCData, BSTArrayHeapAllocator>* self, const UniqueNPCData& aValue);   // BSTArray<UniqueNPCData, BSTArrayHeapAllocator>::Add
extern unsigned int FUN_140389230(BSTArray<SpecialRefData, BSTArrayHeapAllocator>* self, const SpecialRefData& aValue);  // BSTArray<SpecialRefData, BSTArrayHeapAllocator>::Add
extern unsigned int FUN_14018e690(BSTArray<UnloadedRefData, BSTArrayHeapAllocator>* self, const UnloadedRefData& aValue);  // BSTArray<UnloadedRefData, BSTArrayHeapAllocator>::Add
extern void FUN_140383970(BSTArray<UnloadedRefData, BSTArrayHeapAllocator>& arArray, unsigned int auiNumToAdd);  // AllocateSufficient<UnloadedRefData> (kept copy)

struct NoOpPreviousValueFunctor {
};
struct EnableParentEntry { unsigned refID, parentID; unsigned char flags; };
struct EnableParentData {
    EnableParentData() {}
    EnableParentData(const EnableParentData& rhs) : hParent(rhs.hParent), cFlags(rhs.cFlags) {}
    ObjectRefHandle hParent;
    unsigned char cFlags;
};
// The scatter table stores its entries pointer at +0x20.
template <class V> struct BSTHashMapUInt {
    unsigned traits;
    unsigned uiSize;
    unsigned uiFreeCount;
    unsigned uiLastFree;
    void* pSentinel;
    void* pAllocator;
    void* pEntries;
    bool SetAt(void* apTable, unsigned auiHash, const unsigned& aKey, const V& aValue, NoOpPreviousValueFunctor& arFunctor);
    void Rehash();
    void Insert(const unsigned& aKey, const V& aValue)
    {
        unsigned hashRaw;
        FUN_141b107a0(hashRaw, aKey, 0);
        const unsigned uiHash = hashRaw;
        NoOpPreviousValueFunctor functor;
        while (!SetAt(pEntries, uiHash, aKey, aValue, functor))
            Rehash();
    }
};
// SetAt and Rehash take the scatter table kernel as their first argument.

extern bool FUN_1401227b0(BSTHashMapUInt<bool>* self, void* apTable, unsigned int auiHashValue, const unsigned& aKey,
                          const bool& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler);
extern void FUN_14012b300(BSTHashMapUInt<bool>* self);
struct ParentEntry {
    unsigned key;
    EnableParentData value;
    ParentEntry* next;

    ParentEntry(ParentEntry* apNext, const unsigned& aKey, const EnableParentData& aValue)
        : key(aKey), value(aValue), next(apNext) {}
};
extern ParentEntry* FUN_14038a240(BSTHashMapUInt<EnableParentData>* self, ParentEntry* apTable);

// SetAt for the enable-parent map.
// The table argument points to the first entry and the kernel is passed first.
// @f4-second-body 0x140386890
bool FUN_140386890(BSTHashMapUInt<EnableParentData>* self, ParentEntry* apTable, unsigned auiHashValue,
                   const unsigned& aKey, const EnableParentData& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler)
{
    bool inserted = false;
    if (apTable) {
        ParentEntry* target = &apTable[auiHashValue & size_t(self->uiSize - 1)];
        if (!target->next) {
            new (target) ParentEntry(static_cast<ParentEntry*>(self->pSentinel), aKey, aValue);
            --self->uiFreeCount;
            inserted = true;
        } else {
            ParentEntry* iter = target;
            do {
                if (iter->key == aKey) {
                    iter->value.hParent = aValue.hParent;
                    iter->value.cFlags = aValue.cFlags;
                    inserted = true;
                    break;
                }
                iter = iter->next;
            } while (iter != static_cast<ParentEntry*>(self->pSentinel));
            if (!inserted) {
                ParentEntry* fresh = FUN_14038a240(self, apTable);
                if (fresh) {
                    unsigned hash;
                    FUN_141b107a0(hash, target->key, 0);
                    ParentEntry* home = &apTable[hash & size_t(self->uiSize - 1)];
                    if (target == home) {
                        new (fresh) ParentEntry(target->next, aKey, aValue);
                        target->next = fresh;
                    } else {
                        while (home->next != target)
                            home = home->next;
                        memcpy_s(fresh, sizeof(*fresh), target, sizeof(*target));
                        home->next = fresh;
                        new (target) ParentEntry(static_cast<ParentEntry*>(self->pSentinel), aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
extern void FUN_14038b440(BSTHashMapUInt<EnableParentData>* self);
template <> inline bool BSTHashMapUInt<bool>::SetAt(void* apTable, unsigned auiHash, const unsigned& aKey, const bool& aValue,
                                                   NoOpPreviousValueFunctor& arFunctor)
{
    return FUN_1401227b0(this, apTable, auiHash, aKey, aValue, arFunctor);
}
template <> inline void BSTHashMapUInt<bool>::Rehash() { FUN_14012b300(this); }
template <> inline bool BSTHashMapUInt<EnableParentData>::SetAt(void* apTable, unsigned auiHash, const unsigned& aKey,
                                                               const EnableParentData& aValue, NoOpPreviousValueFunctor& arFunctor)
{
    return FUN_140386890(this, static_cast<ParentEntry*>(apTable), auiHash, aKey, aValue, arFunctor);
}
template <> inline void BSTHashMapUInt<EnableParentData>::Rehash() { FUN_14038b440(this); }
extern BSTHashMapUInt<bool> DAT_1436e8d18;
extern BSTHashMapUInt<EnableParentData> DAT_1436e8cb8;

struct BSTSetUInt {
    char table[0x30];
};
// BSTScatterTableBase<unsigned, unsigned, BSTSetKeyValuePolicy>::SetAtImpl
extern bool FUN_1400b5d00(BSTSetUInt* self, const unsigned int& aKey, const unsigned int& aValue);
struct OverrideData {
    BSTArray<UnloadedRefData, BSTArrayHeapAllocator> AddedData;
    char removed[0x8];
    BSTSetUInt RemovedData;
};
// OverrideData::OverrideData (declared from the call site, returns this)
extern OverrideData* FUN_140387aa0(void* self);

class BGSLocation : public TESForm, public TESFullName, public BGSKeywordForm {
public:
    virtual bool Load(TESFile* apFile);
    // The initialization test reads bit 3 of the inherited form flags.
    bool IsInitialized() const { return (iFormFlags >> 3) & 1; }

    BGSLocation* pParentLoc;
    TESFaction* pUnreportedCrimeFaction;
    BGSMusicType* pMusicType;
    BGSEncounterZone* pZone;
    ObjectRefHandle hWorldLocMarker;
    float fWorldLocRadius;
    float fActorFadeMult;
    ObjectRefHandle hHorseLocMarker;
    BSTArray<SpecialRefData, BSTArrayHeapAllocator> SpecialRefsA;
    BSTArray<UniqueNPCData, BSTArrayHeapAllocator> UniqueNPCsA;
    OverrideData* pOverrideData;
    BSTArray<unsigned, BSTArrayHeapAllocator> NewUnloadedRefsA;
    char NewSpecialRefsA[0x18];
    void* spPromoteRefsTask;
    char PromotedRefsArray[0x18];
    volatile int iLoadedCount;
    unsigned uiFileOffset;
};

// src: PC_PDB_2019 0x14037dbc0
bool BGSLocation::Load(TESFile* apFile)
{
    MemoryContext loadContext(0x68);
    unsigned uitempint = 0;
    if (static_cast<unsigned char>(FUN_1401312a0(apFile)) != 0x6b)
        return false;
    if (IsInitialized() && FUN_140153690(this, -1)) {
        unsigned uiCount = UniqueNPCsA.size;
        for (unsigned i = 0; i < uiCount; ++i) {
            BGSLocation*& editor = static_cast<UniqueNPCData*>(UniqueNPCsA.data)[i].pEditorLoc;
            if (editor)
                editor = reinterpret_cast<BGSLocation*>(editor->iFormID);
        }
    }
    FUN_140154520(this, apFile);
    FUN_140153d70(this, false);
    if (apFile == FUN_1401536f0(this))
        uiFileOffset = apFile->uiCurrentFileOffset;
    while (int chunk = FUN_1401316e0(apFile)) {
        switch (chunk) {
        case 'DIDE': {
            MemoryContext editorContext(0x62);
            MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
            char* buf = static_cast<char*>(scrap.pPtr);
            FUN_1401317f0(apFile, buf, apFile->uiChunkSize);
            SetFormEditorID(buf);
            break;
        }
        case 'LLUF':
            FUN_140159870(this, apFile);
            break;
        case 'ZISK':
            FUN_1401410d0(this, apFile);
            break;
        case 'DNBO':
            LoadObjectBound(apFile);
            break;
        case 'DAMV':
            FUN_140154230(this, apFile);
            break;
        case 'LMBO':
        case 'ETBO':
        case 'TLBO':
            if (BGSMod::Template::Items* pItems = GetObjectTemplate())
                FUN_140051400(pItems, apFile);
            break;
        case 'PCTS':
            FUN_1401544d0(this, apFile);
            break;
        case 'NRTP':
            LoadPreviewTransform(apFile);
            break;
        case 'MANP':
            uitempint = 0;
            FUN_1401317f0(apFile, &uitempint, 4);
            pParentLoc = reinterpret_cast<BGSLocation*>(uitempint);
            break;
        case 'MANF':
            uitempint = 0;
            FUN_1401317f0(apFile, &uitempint, 4);
            pUnreportedCrimeFaction = reinterpret_cast<TESFaction*>(uitempint);
            break;
        case '1MAN':
            uitempint = 0;
            FUN_1401317f0(apFile, &uitempint, 4);
            pMusicType = reinterpret_cast<BGSMusicType*>(uitempint);
            break;
        case 'MANM':
            uitempint = 0;
            FUN_1401317f0(apFile, &uitempint, 4);
            hWorldLocMarker.iBits = uitempint;
            break;
        case '0MAN':
            uitempint = 0;
            FUN_1401317f0(apFile, &uitempint, 4);
            hHorseLocMarker.iBits = uitempint;
            break;
        case 'MANR':
            FUN_1401317f0(apFile, &fWorldLocRadius, 4);
            break;
        case 'MANA':
            FUN_1401317f0(apFile, &fActorFadeMult, 4);
            break;
        case 'NUCA':
        case 'NUCL': {
            auto& entries = UniqueNPCsA;
            unsigned uiCount = apFile->uiChunkSize / 12;
            UniqueNPCData* data = static_cast<UniqueNPCData*>(
                FUN_141b13f70(MemoryManager::Instance().GetThreadScrapHeap(), uiCount * sizeof(UniqueNPCData), 8));
            FUN_140385d30(apFile, data, uiCount);
            AllocateSufficient(entries, uiCount);
            for (unsigned i = 0; i < uiCount; ++i) {
                uitempint = 0;
                uitempint = *reinterpret_cast<unsigned*>(&data[i].pNPC);
                if (uitempint) {
                    FUN_1401549f0(uitempint, FUN_140153690(this, -1));
                    data[i].pNPC = dynamic_cast<TESNPC*>(FUN_140152c90(uitempint));
                }
                if (data[i].pNPC) {
                    FUN_1401549f0(data[i].uiRefID, apFile);
                    FUN_1403892b0(&entries, data[i]);
                }
            }
            FUN_141b14580(MemoryManager::Instance().GetThreadScrapHeap(), data);
            break;
        }
        case 'NUCR': {
            unsigned uiBytes = apFile->uiChunkSize;
            unsigned uiCount = uiBytes >> 2;
            MemoryManager::AutoScrapBuffer scrap(uiBytes, 8);
            unsigned* buf = static_cast<unsigned*>(scrap.pPtr);
            FUN_1401317f0(apFile, buf, uiCount * 4);
            for (unsigned i = 0; i < uiCount; ++i) {
                FUN_1401549f0(buf[i], apFile);
                uitempint = 0;
                TESNPC* pNPC = reinterpret_cast<TESNPC*>(buf[i]);
                uitempint = *reinterpret_cast<unsigned*>(&pNPC);
                if (uitempint) {
                    FUN_1401549f0(uitempint, FUN_140153690(this, -1));
                    pNPC = dynamic_cast<TESNPC*>(FUN_140152c90(uitempint));
                }
                if (pNPC) {
                    for (unsigned j = 0; j < UniqueNPCsA.size; ++j) {
                        if (static_cast<UniqueNPCData*>(UniqueNPCsA.data)[j].pNPC == pNPC) {
                            RemoveIndex(UniqueNPCsA, j);
                            break;
                        }
                    }
                }
            }
            break;
        }
        case 'RSCA':
        case 'RSCL': {
            auto& entries = SpecialRefsA;
            unsigned uiCount = apFile->uiChunkSize >> 4;
            SpecialRefData* data = static_cast<SpecialRefData*>(
                FUN_141b13f70(MemoryManager::Instance().GetThreadScrapHeap(), uiCount * sizeof(SpecialRefData), 8));
            FUN_140385ba0(apFile, data, uiCount);
            AllocateSufficient(entries, uiCount);
            for (unsigned i = 0; i < uiCount; ++i) {
                uitempint = 0;
                uitempint = *reinterpret_cast<unsigned*>(&data[i].pRefType);
                if (uitempint) {
                    FUN_1401549f0(uitempint, FUN_140153690(this, -1));
                    data[i].pRefType = dynamic_cast<BGSLocationRefType*>(FUN_140152c90(uitempint));
                }
                if (data[i].pRefType) {
                    FUN_1401549f0(data[i].uiParentSpaceID, apFile);
                    FUN_1401549f0(data[i].uiRefID, apFile);
                    FUN_140389230(&entries, data[i]);
                }
            }
            FUN_141b14580(MemoryManager::Instance().GetThreadScrapHeap(), data);
            break;
        }
        case 'RSCR': {
            unsigned uiBytes = apFile->uiChunkSize;
            unsigned uiCount = uiBytes >> 2;
            MemoryManager::AutoScrapBuffer scrap(uiBytes, 8);
            unsigned* buf = static_cast<unsigned*>(scrap.pPtr);
            FUN_1401317f0(apFile, buf, uiCount * 4);
            for (unsigned i = 0; i < uiCount; ++i) {
                FUN_1401549f0(buf[i], apFile);
                for (unsigned j = 0; j < SpecialRefsA.size; ++j) {
                    if (static_cast<SpecialRefData*>(SpecialRefsA.data)[j].uiRefID == buf[i]) {
                        RemoveIndex(SpecialRefsA, j);
                        break;
                    }
                }
            }
            break;
        }
        case 'CECA':
        case 'CECL': {
            unsigned uiCount = apFile->uiChunkSize >> 2;
            if (uiCount > 1) {
                unsigned* buffer =
                    static_cast<unsigned*>(FUN_141b13f70(FUN_1400048a0().GetThreadScrapHeap(), uiCount * sizeof(unsigned), 8));
                FUN_1401317f0(apFile, buffer, uiCount * 4);
                FUN_1401549f0(buffer[0], apFile);
                TESForm* pWorld = FUN_140152c90(buffer[0]);
                if (pWorld && pWorld->cFormType == 0x4a) {
                    for (unsigned i = 1; i < uiCount; ++i)
                        FUN_140496450(reinterpret_cast<TESWorldSpace*>(pWorld), buffer[i], this);
                }
                FUN_141b14580(FUN_1400048a0().GetThreadScrapHeap(), buffer);
            }
            break;
        }
        case 'CECR': {
            unsigned uiCount = apFile->uiChunkSize >> 2;
            if (uiCount > 1) {
                MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
                unsigned* buffer = static_cast<unsigned*>(scrap.pPtr);
                FUN_1401317f0(apFile, buffer, uiCount * 4);
                FUN_1401549f0(buffer[0], apFile);
                TESForm* pWorld = FUN_140152c90(buffer[0]);
                if (pWorld && pWorld->cFormType == 0x4a) {
                    for (unsigned i = 1; i < uiCount; ++i)
                        FUN_140496450(reinterpret_cast<TESWorldSpace*>(pWorld), buffer[i], 0);
                }
            }
            break;
        }
        case 'DICA':
        case 'DICL': {
            unsigned uiCount = apFile->uiChunkSize >> 2;
            unsigned* buffer =
                static_cast<unsigned*>(FUN_141b13f70(FUN_1400048a0().GetThreadScrapHeap(), uiCount * sizeof(unsigned), 8));
            FUN_1401317f0(apFile, buffer, uiCount * 4);
            if (uiCount > 0) {
                const bool disabled = true;
                for (unsigned i = 0; uiCount > i; ++i) {
                    unsigned uirefID = buffer[i];
                    FUN_1401549f0(uirefID, apFile);
                    DAT_1436e8d18.Insert(uirefID, disabled);
                }
            }
            FUN_141b14580(MemoryManager::Instance().GetThreadScrapHeap(), buffer);
            break;
        }
        case 'PECA':
        case 'PECL': {
            unsigned uiCount = static_cast<unsigned>(apFile->uiChunkSize / 12ui64);
            EnableParentEntry* buffer = static_cast<EnableParentEntry*>(
                FUN_141b13f70(MemoryManager::Instance().GetThreadScrapHeap(), uiCount * 12ui64, 8));
            FUN_1401317f0(apFile, buffer, uiCount * 12);
            if (uiCount) {
                EnableParentEntry* current = buffer;
                for (unsigned i = 0; i < uiCount; ++i, ++current) {
                    EnableParentEntry& entry = buffer[i];
                    FUN_1401549f0(entry.refID, apFile);
                    FUN_1401549f0(entry.parentID, apFile);
                    TESForm* pParent = FUN_140152c90(current->parentID);
                    if (pParent && pParent->IsReference()) {
                        EnableParentData data;
                        ObjectRefHandle handle;
                        data.hParent = *FUN_140411410(pParent->IsReference(), &handle);
                        data.cFlags = current->flags;
                        DAT_1436e8cb8.Insert(current->refID, data);
                    }
                }
            }
            FUN_141b14580(MemoryManager::Instance().GetThreadScrapHeap(), buffer);
            break;
        }
        case 'RPCR': {
            if (!pOverrideData) {
                void* pMem = ::operator new(0x48);
                pOverrideData = pMem ? FUN_140387aa0(pMem) : 0;
            }
            OverrideData* pData = pOverrideData;
            unsigned uiCount = apFile->uiChunkSize >> 2;
            if (uiCount) {
                MemoryManager::AutoScrapBuffer scrap(uiCount * sizeof(unsigned), 8);
                unsigned* buf = static_cast<unsigned*>(scrap.pPtr);
                FUN_1401317f0(apFile, buf, uiCount * 4);
                for (unsigned i = 0; i < uiCount; ++i) {
                    FUN_1401549f0(buf[i], apFile);
                    FUN_1400b5d00(&pData->RemovedData, buf[i], buf[i]);
                }
            }
            break;
        }
        case 'RPCA': {
            if (!pOverrideData) {
                void* pMem = ::operator new(0x48);
                pOverrideData = pMem ? FUN_140387aa0(pMem) : 0;
            }
            OverrideData* pData = pOverrideData;
            unsigned uiCount = static_cast<unsigned>(apFile->uiChunkSize / sizeof(UnloadedRefData));
            if (uiCount) {
                MemoryManager::AutoScrapBuffer scrap(uiCount * sizeof(UnloadedRefData), 8);
                UnloadedRefData* buf = static_cast<UnloadedRefData*>(scrap.pPtr);
                FUN_1401317f0(apFile, buf, uiCount * sizeof(UnloadedRefData));
                FUN_140383970(pData->AddedData, uiCount);
                for (unsigned i = 0; i < uiCount; ++i) {
                    FUN_1401549f0(buf[i].uiRefID, apFile);
                    FUN_1401549f0(buf[i].uiParentSpaceID, apFile);
                    FUN_14018e690(&pData->AddedData, buf[i]);
                }
            }
            break;
        }
        }
        if (!FUN_140131730(apFile))
            break;
    }
    return true;
}
