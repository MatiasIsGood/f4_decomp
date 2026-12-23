// src/f4staging/f4blk_140cc0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140cc3580
namespace f4m_140cc3580 {
// src: reasoned name

extern unsigned char DAT_145a731d0[];
void* FUN_140cd3620(void*, void*);

void* FUN_140cc3580(char* rcx)
{
    return FUN_140cd3620(DAT_145a731d0, rcx);
}
}   // namespace f4m_140cc3580

// @f4 0x140cc35a0
namespace f4m_140cc35a0 {
// src: reasoned name

extern unsigned char DAT_145a731d0[];
void* FUN_140cd6340(void*, void*);

void* FUN_140cc35a0(char* rcx)
{
    return FUN_140cd6340(DAT_145a731d0, rcx);
}
}   // namespace f4m_140cc35a0

// @f4 0x140cc35c0
namespace f4m_140cc35c0 {
// src: reasoned name

extern unsigned char DAT_145a73230[];
void* FUN_140cd3980(void*, void*);

void* FUN_140cc35c0(char* rcx)
{
    return FUN_140cd3980(DAT_145a73230, rcx);
}
}   // namespace f4m_140cc35c0

// @f4 0x140cc35e0
namespace f4m_140cc35e0 {
extern char DAT_145a73230;
void FUN_140cd6680(void *global, void *object);

void FUN_140cc35e0(void *object) { FUN_140cd6680(&DAT_145a73230, object); }
}   // namespace f4m_140cc35e0

// @f4 0x140cc3600
namespace f4m_140cc3600 {
// src: reasoned name

extern unsigned char DAT_145a73290[];
void* FUN_140cd37d0(void*, void*);

void* FUN_140cc3600(char* rcx)
{
    return FUN_140cd37d0(DAT_145a73290, rcx);
}
}   // namespace f4m_140cc3600

// @f4 0x140cc3620
namespace f4m_140cc3620 {
// src: reasoned name

extern unsigned char DAT_145a73290[];
void* FUN_140cd64e0(void*, void*);

void* FUN_140cc3620(char* rcx)
{
    return FUN_140cd64e0(DAT_145a73290, rcx);
}
}   // namespace f4m_140cc3620

// @f4 0x140cc3640
namespace f4m_140cc3640 {
extern "C" bool FUN_141ac81f0(void* self);
extern "C" void FUN_141ac8a60(void* self, uint32_t value);
extern "C" void FUN_141ac88c0(void* self, uint32_t value);

struct Cls_140cc3640 {
    uint8_t unk00[8];
};

extern "C" void FUN_140cc3640(Cls_140cc3640* self, uint16_t value)
{
    if (FUN_141ac81f0(&self->unk00[8])) {
        if (value != 0) {
            FUN_141ac8a60(&self->unk00[8], value);
        } else {
            FUN_141ac88c0(&self->unk00[8], 0);
        }
    }
    if (FUN_141ac81f0(self)) {
        if (value != 0) {
            FUN_141ac8a60(self, value);
            return;
        }
        FUN_141ac88c0(self, 0);
    }
}
}   // namespace f4m_140cc3640

// @f4 0x140cc36d0
namespace f4m_140cc36d0 {
void FUN_140ccbc70(void* list, void* out, bool flag);
void FUN_140ccefd0(void* list);
void FlushList_140cc36d0(char* self) { char* list = self + 8; { char tmp[8]; FUN_140ccbc70(list, tmp, true); } FUN_140ccefd0(list); }
}   // namespace f4m_140cc36d0

// @f4 0x140cc3700
namespace f4m_140cc3700 {
class BSSoundHandle {
public:
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;

    bool IsPlaying() const;
    unsigned __int64 GetDuration() const;
    void Seek(unsigned __int64);
};

namespace BSAudioUtil {
    unsigned int SecondsToMilliseconds(float);
}

class SceneChannel {
public:
    uint8_t pad0[0x38];
    float fTime;
    bool bFlag;

    void UpdateMusicState(BSSoundHandle& arhMusic);
};

void SceneChannel::UpdateMusicState(BSSoundHandle& arhMusic) {
    if (arhMusic.IsPlaying()) {
        bFlag = false;
        if (fTime > 0.0f) {
            unsigned __int64 ms = BSAudioUtil::SecondsToMilliseconds(fTime);
            __int64 pos = arhMusic.GetDuration() - ms;
            if (pos > 0) {
                arhMusic.Seek(pos);
            }
            fTime = 0.0f;
        }
    }
}
}   // namespace f4m_140cc3700

// @f4 0x140cc3780
namespace f4m_140cc3780 {
// addr: 0x140cc3780
// src: reasoned from PC_PDB_2019 0x140cc3780 (SceneChannel::GetBestHandles)

struct SceneHandles_140cc3780 { unsigned int h[4]; };

struct SceneEntry_140cc3780
{   static bool IsSlotUnused(const SceneEntry_140cc3780* cur, const SceneEntry_140cc3780* end) { return cur < end && cur->next == nullptr; }
    unsigned int key;                    // 0x00
    SceneHandles_140cc3780 value;        // 0x04
    char pad14[4];                       // 0x14
    SceneEntry_140cc3780* next;          // 0x18
};  // size 0x20

struct SceneMap_140cc3780
{
    unsigned int pad0;                   // 0x00
    unsigned int capacity;               // 0x04
    unsigned int free;                   // 0x08
    unsigned int pad0c;                  // 0x0c
    char pad10[0x10];                    // 0x10
    SceneEntry_140cc3780* entries;       // 0x20
};

struct SceneChannel_140cc3780
{
    char pad0[8];                        // 0x00
    SceneMap_140cc3780 map;              // 0x08
    char pad30[8];                       // 0x30
};

bool FUN_140cd1e00(SceneMap_140cc3780* map, void* key, SceneHandles_140cc3780* out);

void FUN_140cc3780(SceneChannel_140cc3780* self, SceneHandles_140cc3780* arOutHandles)
{
    SceneMap_140cc3780* map = &self->map;
    if (FUN_140cd1e00(map, self->pad30, arOutHandles)) return;
    if (map->capacity == map->free) return;
    SceneEntry_140cc3780* it = map->entries;
    if (!it) return;
    SceneEntry_140cc3780* end = it + map->capacity;
    while (SceneEntry_140cc3780::IsSlotUnused(it, end))
        ++it;
    if (it) {
        arOutHandles->h[0] = it->value.h[0];
        arOutHandles->h[1] = it->value.h[1];
        arOutHandles->h[2] = it->value.h[2];
        arOutHandles->h[3] = it->value.h[3];
    }
}
}   // namespace f4m_140cc3780

// @f4 0x140cc3800
namespace f4m_140cc3800 {
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

namespace
{
    struct SceneChannel;

    template <class T, unsigned Count>
    struct StaticObjectCache {};

    struct TransmitterData;
}

extern StaticObjectCache<SceneChannel, 32> DAT_145a6ce70; // SceneChannelCache
// StaticObjectCache<SceneChannel, 32>::Release
void FUN_140cd4640(StaticObjectCache<SceneChannel, 32>* apCache, SceneChannel* apObject);

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

// Field names are guesses from their use here; offsets are the real ones.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typename Traits::entry_type* pTable;
};

typedef BSTScatterTableEntry<unsigned int, SceneChannel*, BSTScatterTableDefaultKVStorage> SceneChannelEntry;
typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, SceneChannel*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<SceneChannelEntry>, 8> >
    SceneChannelTable;
void FUN_140cceb10(SceneChannelTable* apTable);

namespace
{
    struct TransmitterData
    {
        ~TransmitterData();

        void* pUnknown00; // meaning unknown
        SceneChannelTable channels;
    };

    // src: PC_PDB_2019 0x140cc3800
    TransmitterData::~TransmitterData()
    {
        SceneChannelTable& table = channels;
        SceneChannelEntry* pEntry = table.pTable;
        if (pEntry)
        {
            for (unsigned int uiRemaining = table.uiSize; uiRemaining--; ++pEntry)
            {
                if (pEntry->pNext)
                {
                    FUN_140cd4640(&DAT_145a6ce70, pEntry->value);
                    pEntry->pNext = 0;
                }
            }
            void* pMemory = table.pTable;
            MemoryManager::GetSingleton().Deallocate(pMemory, false);
            table.uiSize = 0;
            table.pTable = 0;
        }
        else
            table.uiSize = 0;
        table.uiFree = table.uiLastFree = 0;
        FUN_140cceb10(&table);
    }
}
}   // namespace f4m_140cc3800

// @f4 0x140cc3a00
namespace f4m_140cc3a00 {
struct Object_140cc3a00;

struct Context_140cc3a00
{
    Object_140cc3a00* self;
    float* first;
    float* second;
};

extern float DAT_142c48d68;
extern char DAT_1437895d8;

void FUN_140cca120(void* target, Context_140cc3a00* context);
void FUN_140cc38c0(Object_140cc3a00* self, float value);

float FUN_140cc3a00(Object_140cc3a00* self)
{
    float second = 0.0f;
    float first = DAT_142c48d68;
    Context_140cc3a00 context;
    context.self = self;
    context.first = &first;
    context.second = &second;
    FUN_140cca120(&DAT_1437895d8, &context);
    FUN_140cc38c0(self, second);
    return second;
}
}   // namespace f4m_140cc3a00

// @f4 0x140cc3b20
namespace f4m_140cc3b20 {
uint8_t FUN_141ac81f0(char*);
void FUN_141ac88c0(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cc3b20(char* arg0)
{
    uint8_t result1 = FUN_141ac81f0((arg0 + 0x30));
    if (result1 != 0) {
        FUN_141ac88c0((arg0 + 0x30), 0);
    }
}
}   // namespace f4m_140cc3b20
