// src/f4staging/f4blk_140030000_c_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSScrapArray.h"
#include "BaseFormComponent.h"
#include "MemoryManager.h"

// @f4 0x14003c640
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14003c640 {
// BGSObjectInstanceExtra::RemoveInvalidMods
// src: PC_PDB_2019 0x14003c640

#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BGSKeyword;

// src: PC_PDB_2019 (layout)
struct BGSTypedKeywordValueArrayBase {
    void* array;
    uint32_t size;
};

// src: PC_PDB_2019 (layout)
class BGSAttachParentArray : public BaseFormComponent {
public:
    BGSTypedKeywordValueArrayBase attachPoints;
};

// src: PC_PDB_2019 (layout)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() : BSScrapArrayAllocator(), BSTArrayBase() {}
    ~BSScrapArray() {
        if (QBuffer()) {
            Deallocate();
            size = 0;
        }
    }
};

extern "C" {
    extern uint8_t DAT_1436cde48;
    void FUN_140042810(void* tableBase);
    void FUN_1400404c0(const BGSTypedKeywordValueArrayBase* attachPoints, const void* functor);
    void FUN_1400409a0(void* self, const void* functor);
    int FUN_14003e510(const void* functor, const void* indexData);
}

// src: PC_PDB_2019 (BSTScatterTableBase<BGSKeyword*, const BGSAttachParentArray*> layout)
struct AttachParentMapBase {
    uint32_t pad00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t freeOffset;
    const void* sentinel;
    ScrapHeap* scrapHeap;
    void* entries;

    AttachParentMapBase()
        : size(0)
        , freeCount(0)
        , freeOffset(0)
        , sentinel(&DAT_1436cde48)
        , scrapHeap(MemoryManager::Instance().GetThreadScrapHeap())
        , entries(0)
    {}

    ~AttachParentMapBase() {
        FUN_140042810(this);
    }
};

// src: PC_PDB_2019 (BSTScrapHashMap<BGSKeyword*, const BGSAttachParentArray*> layout)
struct AttachParentMap {
    uint64_t pad00;
    AttachParentMapBase base;
};

// src: PC_PDB_2019 (BGSObjectInstanceExtra::ModIndexData layout)
struct ModIndexData {
    uint32_t objectID;
    uint16_t index;
    uint8_t rank;
    uint8_t disabled;
};

// src: PC_PDB_2019 (BGSMod::Template::Items header entry)
struct ModDataHeader {
    uint32_t size : 24;
    uint32_t type : 8;
};

// src: PC_PDB_2019 (BGSMod::Template::Items data buffer)
struct ModDataBuffer {
    char* buffer;
    uint32_t size;
};

static inline void GetIndexData(const ModDataBuffer* values, const ModIndexData*& outData, uint32_t& outCount) {
    char* buf = values->buffer;
    if (buf) {
        const ModDataHeader* hdr = reinterpret_cast<const ModDataHeader*>(buf + values->size);
        if (hdr) {
            uint32_t offset = 0;
            for (uint32_t i = 0; i < 1; ++i) {
                uint8_t type = static_cast<uint8_t>(hdr->type);
                if (type == 0) {
                    outData = reinterpret_cast<const ModIndexData*>(buf + offset);
                    outCount = hdr->size / sizeof(ModIndexData);
                    return;
                }
                if (type == 0xFF) {
                    break;
                }
                offset += hdr->size;
                ++hdr;
            }
        }
    }
    outData = 0;
    outCount = 0;
}

// src: PC_PDB_2019 (layout)
class BGSObjectInstanceExtra : public BSExtraData {
public:
    ModDataBuffer* values;

    unsigned int RemoveInvalidMods(const BGSAttachParentArray* apBaseParents);
};

struct CollectParentsFunctor {
    BSScrapArray<BGSKeyword*>& keywords;
    const BGSAttachParentArray*& currentParent;
    AttachParentMap& parentMap;
};

struct VisitModFunctor {
    const BGSAttachParentArray** currentParent;
    CollectParentsFunctor* collectFunctor;
};

struct VisitModWrapper {
    VisitModFunctor& inner;
};

struct RemoveInvalidFunctor {
    BSScrapArray<BGSKeyword*>& keywords;
    BGSObjectInstanceExtra* self;
    unsigned int& removedCount;
    bool& removedAny;
    AttachParentMap& parentMap;
};

// Removes invalid object mods whose attach parents are no longer satisfied.
// src: PC_PDB_2019 0x14003c640
unsigned int BGSObjectInstanceExtra::RemoveInvalidMods(const BGSAttachParentArray* apBaseParents)
{
    unsigned int removedCount = 0;
    bool removedAny = true;
    VisitModFunctor visitModFunctor;
    const VisitModWrapper visitModWrapper = { visitModFunctor };

    while (removedAny) {
        removedAny = false;
        BSScrapArray<BGSKeyword*> keywords;
        AttachParentMap parentMap;
        const BGSAttachParentArray* currentParent = 0;

        CollectParentsFunctor collectFunctor = { keywords, currentParent, parentMap };
        if (apBaseParents) {
            currentParent = apBaseParents;
            FUN_1400404c0(&apBaseParents->attachPoints, &collectFunctor);
            currentParent = 0;
        }

        visitModFunctor.currentParent = &currentParent;
        visitModFunctor.collectFunctor = &collectFunctor;
        FUN_1400409a0(this, &visitModWrapper);

        RemoveInvalidFunctor removeFunctor = { keywords, this, removedCount, removedAny, parentMap };
        if (values) {
            const ModIndexData* items;
            uint32_t count;
            GetIndexData(values, items, count);
            for (uint32_t i = 0; i < count; ++i) {
                if (!FUN_14003e510(&removeFunctor, &items[i])) {
                    break;
                }
            }
        }
    }

    return removedCount;
}
}   // namespace f4m_14003c640
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
