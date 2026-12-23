// src/f4staging/f4blk_140bf0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <type_traits>

// @f4 0x140bfd040
namespace f4m_140bfd040 {
extern "C" int FUN_140bf99e0(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void FUN_140bfd040(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_140bf99e0(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140bfd040

// @f4 0x140bfd320
namespace f4m_140bfd320 {
// src: reasoned from the reference count and queued load state.
struct ModelResource {
    const void* vtable;
    uint32_t referenceCount;
    volatile uint32_t state;

    bool IsQueued() const
    {
        return IsQueued(state);
    }

    static bool IsQueued(uint32_t state)
    {
        const uint32_t loadState = state & 0x70000000;
        return loadState == 0x10000000 || loadState == 0x20000000;
    }
};

// src: PC_PDB_2019 0x1402e5f40
struct BSQueuedResourceCollectionBase {
    std::aligned_storage<0x78, 8>::type queuedTaskState;
    volatile uint32_t busyCount;
    uint32_t bucketCount;
    void* buckets;
};

// src: PC_PDB_2019 0x1402e5f40
struct BSQueuedResourceCollection : BSQueuedResourceCollectionBase {
    struct HandleEntry {
        ModelResource* resource;
        uint64_t key;
        uint32_t next;
        uint32_t generation;
    };

    struct HandleArray {
        uint32_t capacity;
        union {
            HandleEntry* allocatedEntries;
            HandleEntry inlineEntry;
        };
        BSTArrayBase count;

        HandleEntry* Entries()
        {
            return capacity & 0x80000000 ? &inlineEntry : allocatedEntries;
        }
    } HandlesA;
    uint32_t BusyList;

    uint32_t FUN_1402e5f40();
};

// src: PC_PDB_2019 0x1402e5f40
struct CArgs {
    CArgs(void* output, bool read, bool wait, bool cache, bool write, bool track)
        : result(output)
    {
        if (read) {
            this->read = true;
        } else {
            this->read = false;
        }
        if (wait) {
            this->wait = true;
        } else {
            this->wait = false;
        }
        if (cache) {
            cachePolicy = 3;
        } else {
            cachePolicy = 0;
        }
        if (write) {
            this->write = true;
        } else {
            this->write = false;
        }
        if (track) {
            this->track = true;
        } else {
            this->track = false;
        }
    }

    void* result;
    bool read : 1;
    bool wait : 1;
    uint8_t cachePolicy : 2;
    bool write : 1;
    bool track : 1;
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

// The options precede the string in the queue arguments.
struct LoadArguments : CArgs {
    LoadArguments() : CArgs(NULL, true, false, true, false, true) {}

    BSFixedString name;
};

struct ModelLoadQueue;

extern "C" ModelResource* FUN_14000e590(void* streamer, const ModelResource* resource, LoadArguments& args);
extern "C" bool FUN_14000e330(ModelLoadQueue* database, ModelResource* resource, const LoadArguments& args,
                            bool background);

// src: reasoned from the database and streamer calls.
struct ModelLoadQueue {
    __forceinline uint32_t LoadIfQueued(ModelResource* resource)
    {
        const uint32_t state = resource->state;
        if (ModelResource::IsQueued(state)) {
            {
                LoadArguments args;
                if (FUN_14000e590(&streamer, resource, args)) {
                    FUN_14000e330(this, resource, args, false);
                }
            }
            return resource->state;
        }
        return state;
    }

    std::aligned_storage<0x100, 8>::type queueState;
    std::aligned_storage<0x100, 8>::type streamer;
};

// src: reasoned from the database and streamer calls.
struct ModelDatabase {
    std::aligned_storage<0x100, 8>::type registry;
    ModelLoadQueue entryDatabase;
};

extern "C" ModelDatabase* DAT_1458cd0a0;

// src: PC_PDB_2019 0x1402e5f40
uint32_t BSQueuedResourceCollection::FUN_1402e5f40()
{
    uint32_t index = BusyList;
    if (index != UINT32_MAX) {
        do {
            ModelResource* resource = HandlesA.Entries()[index].resource;
            if (resource && resource->IsQueued()) {
                resource = HandlesA.Entries()[index].resource;
                ModelDatabase* database = DAT_1458cd0a0;
                database->entryDatabase.LoadIfQueued(resource);
            }
            index = BusyList = HandlesA.Entries()[index].next;
            --busyCount;
        } while (index != UINT32_MAX);
    }
    return busyCount;
}
}   // namespace f4m_140bfd320

// @f4 0x140bfd490
namespace f4m_140bfd490 {
struct ResourceEntry_140bfd490 {
    uint32_t pad00[3];
    volatile uint32_t uiFlags;
};

struct HandleEntry_140bfd490 {
    ResourceEntry_140bfd490* pEntry;
    uint64_t unk08;
    uint32_t uiNext;
    uint32_t pad14;
};

struct SmallArray_140bfd490 {
    uint32_t uiFlags;
    uint32_t pad04;
    union {
        HandleEntry_140bfd490* pHeap;
        HandleEntry_140bfd490 Local[1];
    };
    uint32_t uiSize;
    uint32_t pad24;

    HandleEntry_140bfd490* Data() {
        return (uiFlags & 0x80000000u) ? Local : pHeap;
    }
};

struct RescheduleFunctor_140bfd490 {
    uint32_t uiPriority;
};

extern "C" {
extern uint8_t* DAT_1458cd0a0;
void FUN_14000eea0(void* apStreamer, ResourceEntry_140bfd490* apEntry, uint32_t auiPriority);
}

class BSQueuedResourceCollection_140bfd490 {
public:
    uint8_t pad00[0x78];
    uint32_t uiBusyCount;
    uint8_t pad7C[0x0C];
    SmallArray_140bfd490 HandlesA;
    uint32_t BusyList;

    uint32_t ProcessBusyHandles(const RescheduleFunctor_140bfd490& aFunctor);
};

// Processes busy resource handles, rescheduling active entries and unlinking completed ones.
// src: PC_PDB_2019 0x140bfd490
uint32_t BSQueuedResourceCollection_140bfd490::ProcessBusyHandles(const RescheduleFunctor_140bfd490& aFunctor) {
    uint32_t* pCur = &BusyList;
    uint32_t idx = *pCur;
    while (idx != 0xFFFFFFFFu) {
        ResourceEntry_140bfd490* pEntry = HandlesA.Data()[idx].pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                ResourceEntry_140bfd490* pResched = HandlesA.Data()[idx].pEntry;
                if (pResched) {
                    FUN_14000eea0(DAT_1458cd0a0 + 0x200, pResched, aFunctor.uiPriority);
                }
                pCur = &HandlesA.Data()[idx].uiNext;
                idx = *pCur;
                continue;
            }
        }
        *pCur = HandlesA.Data()[idx].uiNext;
        --uiBusyCount;
        idx = *pCur;
    }
    return uiBusyCount;
}
}   // namespace f4m_140bfd490

// @f4 0x140bfd5b0
namespace f4m_140bfd5b0 {
struct Node_140bfd5b0;
struct Leaf_140bfd5b0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_140bfd5b0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_140bfd5b0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_140bfd5b0* AsLeaf();
};

struct Node_140bfd5b0 {
    uint8_t unk00[0x128];
    Object_140bfd5b0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_140bf7dd0(void* visitor, Leaf_140bfd5b0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_140bfd5b0(Object_140bfd5b0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_140bfd5b0* leaf = object->AsLeaf()) {
            result = FUN_140bf7dd0(visitor, leaf);
        } else if (Node_140bfd5b0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140bfd5b0* child = node->children[i];
                result = FUN_140bfd5b0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140bfd5b0
