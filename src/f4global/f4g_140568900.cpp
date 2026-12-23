#include "f4_common.h"
#include <new>
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "TESForm.h"
enum RecordChunk {
    kDATA = 0x41544144,
    kVMAD = 0x44414d56,
    kEDID = 0x44494445,
    kOBND = 0x444e424f,
    kOBTE = 0x4554424f,
    kFULL = 0x4c4c5546,
    kOBML = 0x4c4d424f,
    kNNAM = 0x4d414e4e,
    kTNAM = 0x4d414e54,
    kPTRN = 0x4e525450,
    kSTCP = 0x50435453,
    kOBLT = 0x544c424f
};
class TESFile {
  public:
    char fileState[0x2b8];
    unsigned m_actualChunkSize;
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void *, unsigned);
    bool NextChunk();
};
class BSFixedStringCS {
  public:
    const char *pData;
    ~BSFixedStringCS();
};
class BGSLocalizedString : public BSFixedStringCS {
  public:
    BGSLocalizedString();
    BGSLocalizedString(const char *);
    void LoadChunk(TESFile &);
};
class TESFullName {
  public:
    static void SetSparseFullName(TESForm *, const BGSLocalizedString &);
};
namespace BGSMod {
namespace Template {
class Items {
  public:
    void Load(TESFile *);
};
} // namespace Template
} // namespace BGSMod
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class BGSKeyword : public TESForm {
  public:
    BSFixedString cFormEditorID;
    virtual bool Load(TESFile *);
};
class BGSAttractionRule;
// The table stores two pointers and a link in each 24-byte entry.
struct RuleEntry {
    const BGSKeyword *key;
    BGSAttractionRule *value;
    RuleEntry *next;
    void Set(const BGSKeyword *const &aKey, BGSAttractionRule *const &aValue, RuleEntry *apNext) {
        key = aKey;
        value = aValue;
        next = apNext;
    }
};
// SetAt reads the capacity and sentinel here. Load passes the entries separately.
struct RuleMap {
    unsigned reserved, capacity, freeCount, freeIndex;
    RuleEntry *sentinel;
    void *allocator;
    RuleEntry *entries;
};
extern RuleMap DAT_143713b70;
typedef BSTArray<BGSKeyword *, BSTArrayHeapAllocator> KeywordArray;
extern KeywordArray DAT_1459da3c0[];
// The last reference is passed to SetAt but never read on replacement.
struct NoOpPreviousValueFunctor {};
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
extern void FUN_14056a270(RuleMap *);
extern void FUN_140154520(TESForm *, TESFile *);
extern void FUN_140154230(const TESForm *, TESFile *);
extern void FUN_1401544d0(TESForm *, TESFile *);
extern void FUN_1401547a0(TESForm *, unsigned short, bool);
// The free slot belongs to the same table and receives the displaced entry.
extern RuleEntry *FUN_14056a0f0(RuleMap *, RuleEntry *);

// @f4-second-body 0x1405695f0
bool FUN_1405695f0(RuleMap *self, RuleEntry *apTable, unsigned auiHashValue, const BGSKeyword *const &aKey,
                   BGSAttractionRule *const &aValue, NoOpPreviousValueFunctor &arPreviousValueHandler) {
    bool result = false;
    if (apTable) {
        RuleEntry *slot = &apTable[(self->capacity - 1) & size_t(auiHashValue)];
        if (!slot->next) {
            slot->Set(aKey, aValue, self->sentinel);
            --self->freeCount;
            result = true;
        } else {
            RuleEntry *current = slot;
            do {
                if (current->key == aKey) {
                    current->value = aValue;
                    result = true;
                    break;
                }
                current = current->next;
            } while (current != self->sentinel);
            if (!result) {
                RuleEntry *available = FUN_14056a0f0(self, apTable);
                if (available) {
                    unsigned hash;
                    FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(slot->key), 0);
                    RuleEntry *head = &apTable[(self->capacity - 1) & size_t(hash)];
                    if (slot == head) {
                        available->Set(aKey, aValue, slot->next);
                        slot->next = available;
                    } else {
                        while (head->next != slot)
                            head = head->next;
                        memcpy_s(available, sizeof(RuleEntry), slot, sizeof(RuleEntry));
                        head->next = available;
                        slot->Set(aKey, aValue, self->sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}

static __forceinline unsigned FindKeyword(KeywordArray &arArray, BGSKeyword *const &arValue) {
    unsigned index = -1;
    for (unsigned i = 0; i < arArray.size && index == -1; ++i)
        if (static_cast<BGSKeyword **>(arArray.data)[i] == arValue)
            index = i;
    return index;
}
static __forceinline unsigned AppendKeyword(KeywordArray &arArray, BGSKeyword *const &arValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&arArray);
    unsigned added = arArray.AddUninitialized(allocator, arArray.capacity, sizeof(arValue));
    if (added != -1)
        new (static_cast<BGSKeyword **>(arArray.data) + added) BGSKeyword *(arValue);
    return added;
}

// @f4-second-body 0x1405690e0
unsigned FUN_1405690e0(KeywordArray &arArray, BGSKeyword *const &arValue) {
    unsigned index = FindKeyword(arArray, arValue);
    if (index == -1) {
        index = AppendKeyword(arArray, arValue);
    }
    return index;
}

// src: PC_PDB_2019 0x140568900
bool BGSKeyword::Load(TESFile *apFile) {
    MemoryContext context(0x62);
    FUN_140154520(this, apFile);
    while (int chunk = apFile->GetTESChunk()) {
        switch (chunk) {
        case kNNAM: {
            char buffer[260];
            apFile->GetChunkData(buffer, sizeof(buffer));
            BGSLocalizedString temp(buffer);
            TESFullName::SetSparseFullName(this, temp);
            break;
        }
        case kFULL: {
            BGSLocalizedString temp;
            temp.LoadChunk(*apFile);
            TESFullName::SetSparseFullName(this, temp);
            break;
        }
        case kDATA: {
            unsigned uitempID = 0;
            apFile->GetChunkData(&uitempID, sizeof(uitempID));
            BGSAttractionRule *pformIDAsRule =
                reinterpret_cast<BGSAttractionRule *>(static_cast<uintptr_t>(uitempID));
            const BGSKeyword *key = this;
            RuleMap &map = DAT_143713b70;
            NoOpPreviousValueFunctor previous;
            unsigned hash;
            FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(key), 0);
            unsigned keyHash = hash;
            while (!FUN_1405695f0(&map, map.entries, keyHash, key, pformIDAsRule, previous))
                FUN_14056a270(&map);
            break;
        }
        case kTNAM: {
            unsigned etype = 0;
            apFile->GetChunkData(&etype, sizeof(etype));
            if (etype > 0 && etype <= 18) {
                if (etype == 10)
                    FUN_1401547a0(this, 32, true);
                BGSKeyword *ptemp = this;
                FUN_1405690e0(DAT_1459da3c0[etype], ptemp);
            }
            break;
        }
        case kEDID: {
            MemoryContext context(0x62);
            MemoryManager::AutoScrapBuffer scrap(apFile->m_actualChunkSize, 8);
            char *buffer = static_cast<char *>(scrap.pPtr);
            apFile->GetChunkData(buffer, apFile->m_actualChunkSize);
            SetFormEditorID(buffer);
            break;
        }
        case kVMAD:
            FUN_140154230(this, apFile);
            break;
        case kOBND:
            LoadObjectBound(apFile);
            break;
        case kPTRN:
            LoadPreviewTransform(apFile);
            break;
        case kOBML:
        case kOBTE:
        case kOBLT: {
            BGSMod::Template::Items *items = GetObjectTemplate();
            if (items)
                items->Load(apFile);
            break;
        }
        case kSTCP:
            FUN_1401544d0(this, apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}
