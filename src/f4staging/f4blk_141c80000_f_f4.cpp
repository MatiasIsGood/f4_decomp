// src/f4staging/f4blk_141c80000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c8f390
namespace f4m_141c8f390 {
namespace BSResource {
    struct EntryBase {
        char opaque[0x20];
    };

    class EntryDBBaseUtil {
    public:
        static bool ReleaseEntryAction(EntryBase* entry);
    };
}

class NiNode;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

namespace BSModelDB {
    struct DBTraits;

    // The model-info output functor of the model database's report.  Reasoned type.
    struct OutputModelInfoFunctor;
}

namespace BSResource {
    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits {
        struct CArgs;
    };

    template <class T, class Args>
    class Entry : public EntryBase {
    };

    template <class T>
    class EntryQueue {
    public:
        void Push(T* entry);

        uint32_t lock;
        T* head;
        T** tail;
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelDB> ModelDBTraits;
typedef BSResource::Entry<NiPointer<NiNode>, ModelDBTraits::CArgs> ModelEntry;

namespace BSResource {
    template <>
    class EntryDB<BSModelDB::DBTraits> {
    public:
        EntryQueue<ModelEntry>& GetQueue(unsigned int index) { return releaseQueues[index & 511]; }

        void Release(ModelEntry* entry)
        {
            if (EntryDBBaseUtil::ReleaseEntryAction(entry)) {
                GetQueue(releaseIndex + 511).Push(entry);
            }
        }

        char prefix[0x88700];
        EntryQueue<ModelEntry> releaseQueues[512];
        volatile unsigned int releaseIndex;
    };
}

extern ModelDB* DAT_1458cd0a0;   // EntryDB<BSModelDB::DBTraits>::pinstanceS

// A handle to a model entry; releasing it returns the entry to the database.
struct ModelHandle {
    ModelHandle() : entry(nullptr) {}
    ~ModelHandle()
    {
        if (entry) {
            DAT_1458cd0a0->Release(entry);
        }
    }

    ModelEntry* entry;
};

// The visitor handed to the entry cache: the functor and the handle it may fill.
struct CachedForEachVisitor {
    BSModelDB::OutputModelInfoFunctor& rFunctor;
    ModelHandle& rHandle;
};

// BSResource::REntryCache<...>::ForEach<lambda> (bound in the shared symbol map)
void FUN_141c8f4b0(void* cache, CachedForEachVisitor& visitor);

namespace BSResource {
    template <class Traits>
    class EntryDBBase {
    public:
        template <class Functor>
        void CachedForEach(Functor& aFunctor);

        uint8_t unk000[0x80];
        uint8_t ECache[0x80];
    };
}

// src: PC_PDB_2019 0x141c8f390
template <>
template <>
void BSResource::EntryDBBase<ModelDBTraits>::CachedForEach<BSModelDB::OutputModelInfoFunctor>(BSModelDB::OutputModelInfoFunctor& aFunctor)
{
    ModelHandle h;
    CachedForEachVisitor visitor = { aFunctor, h };
    FUN_141c8f4b0(ECache, visitor);
}
}   // namespace f4m_141c8f390
