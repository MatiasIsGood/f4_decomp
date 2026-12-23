// src/f4staging/f4blk_1400e0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1400ee320
namespace f4m_1400ee320 {
namespace BSTextureDB { struct DBTraits; }
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};

namespace BSResource {
    struct EntryBase;
    template <class Traits> class EntryDB;
}
struct ReleaseQueue {
    unsigned __int64 lock;
    BSResource::EntryBase* head;
    BSResource::EntryBase** tail;
};
void FUN_1400f06c0(ReleaseQueue* queue, BSResource::EntryBase* entry);
struct ReleaseState {
    unsigned char precedingState[0x22700];
    struct {
        ReleaseQueue Buckets[64];
        volatile unsigned int uiStep;
        void Push(BSResource::EntryBase* apEntry, unsigned int auiStepDelay) {
            auiStepDelay += uiStep;
            auiStepDelay &= 63;
            FUN_1400f06c0(&Buckets[auiStepDelay], apEntry);
        }
    } ReleaseQueueData;
};
extern ReleaseState* DAT_1458d0800;
bool FUN_141b6e100(BSResource::EntryBase* entry);

template <class DB, unsigned int Count>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        struct HandleType {
            BSResource::EntryBase* entry;
            ~HandleType() {
                if (entry) {
                    BSResource::EntryBase* released = entry;
                    ReleaseState* state = DAT_1458d0800;
                    if (FUN_141b6e100(released))
                        state->ReleaseQueueData.Push(released, 63);
                }
            }
        } Handle;
        BSFixedString Name;
        unsigned int NextBusy;
    };
};

template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        unsigned char local[Bytes];
        void* heap;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

typedef BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2>::HandleEntry TextureHandleEntry;

template <>
// src: PC_PDB_2019 0x1400ee320
void BSTArray<TextureHandleEntry, BSTSmallArrayHeapAllocator<48> >::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    TextureHandleEntry* items = static_cast<TextureHandleEntry*>((capacity & 0x80000000u) ? static_cast<void*>(local) : heap);
    TextureHandleEntry* item = items + aiStartIndex;
    if (aiCount) {
        size_t remaining = aiCount;
        do {
            item->~TextureHandleEntry();
            ++item;
        } while (--remaining);
    }
}
}   // namespace f4m_1400ee320

// @f4 0x1400ee6d0
namespace f4m_1400ee6d0 {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
private:
    const char* text;
};

struct TextureEntry {
    void* texture;
    uint32_t referenceCount;
    uint32_t control;
};

struct TextureHandle {
    TextureEntry* entry;
};

struct TextureLoadOptions {
    uint32_t loadLevel;
    bool cubeMap;
    bool replicateCubeMap;
    bool ddx;
    bool srgb;
    bool allowDegrade;

    TextureLoadOptions()
        : loadLevel(0), cubeMap(false), replicateCubeMap(false), ddx(false),
          srgb(false), allowDegrade(true)
    {
    }
};

struct TextureLoadArguments {
    TextureLoadOptions options;
    BSFixedString entryName;
};

struct TextureStreamer {};

struct TextureDBBase {
    uint64_t streamerState[32];
    TextureStreamer streamer;
};

struct TextureDB {
    uint64_t entryCacheState[32];
    TextureDBBase database;
};

TextureEntry* FUN_1400f0230(TextureStreamer*, const TextureEntry*, TextureLoadArguments&);
bool FUN_1400ef830(TextureDBBase*, TextureEntry*, const TextureLoadArguments&, bool);

enum TextureLoadResult {
    kLoadSuccess = 0,
    kLoadFailed = 1
};

TextureLoadResult FUN_1400ee6d0(TextureDB* db, const TextureHandle& handle)
{
    TextureLoadResult result = kLoadSuccess;
    TextureEntry* entry = handle.entry;
    const uint32_t state = entry->control & 0x70000000u;
    if (state == 0x10000000u || state == 0x20000000u) {
        TextureDBBase& database = db->database;
        {
            TextureLoadArguments arguments;
            if (FUN_1400f0230(&database.streamer, entry, arguments))
                FUN_1400ef830(&database, entry, arguments, false);
        }

        const uint32_t loadedState = entry->control & 0x70000000u;
        if (loadedState != 0x30000000u && loadedState != 0x40000000u)
            result = kLoadFailed;
    }
    return result;
}
}   // namespace f4m_1400ee6d0
