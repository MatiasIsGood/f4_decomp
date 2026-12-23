// src/f4staging/f4blk_1407c0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1407c5010
namespace f4m_1407c5010 {
class BGSTerrainChunk;
class BGSDistantObjectBlock;
class BGSDistantTreeBlock;
class BGSTerrainNode;
namespace BGSBtrDB { struct DBTraits; }
namespace BGSBtoDB { struct DBTraits; }
namespace BGSBttDB { struct DBTraits; }
namespace BSResource {
struct EntryBase {};
class EntryDBBaseUtil {
public:
  static bool ReleaseEntryAction(EntryBase *apEntry) throw();
};
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
template <class T, class Args> class Entry : public EntryBase {};
template <class T> class EntryQueue {
  unsigned lock;
  T *head;
  T **tail;
public:
  void Push(T *apEntry) throw();
};
template <class T, unsigned Count> struct EntryBucketQueue {
  EntryQueue<T> Buckets[Count];
  volatile unsigned uiStep;
  void PushAbsolute(T *apEntry, unsigned step) { Buckets[step % Count].Push(apEntry); }
  void Push(T *apEntry, unsigned auiStepDelay) { PushAbsolute(apEntry, uiStep + auiStepDelay); }
};
typedef EntryDB<BGSBtrDB::DBTraits> BtrDB;
typedef EntryDB<BGSBtoDB::DBTraits> BtoDB;
typedef EntryDB<BGSBttDB::DBTraits> BttDB;
typedef Entry<BGSTerrainChunk *, EntryDBTraits<BGSBtrDB::DBTraits, BtrDB>::CArgs> BtrEntry;
typedef Entry<BGSDistantObjectBlock *, EntryDBTraits<BGSBtoDB::DBTraits, BtoDB>::CArgs> BtoEntry;
typedef Entry<BGSDistantTreeBlock *, EntryDBTraits<BGSBttDB::DBTraits, BttDB>::CArgs> BttEntry;
template <> class EntryDB<BGSBtrDB::DBTraits> {
  unsigned char dbState[0x13700];
public:
  EntryBucketQueue<BtrEntry, 128> ReleaseQueue;
  static EntryDB *Instance();
};
template <> class EntryDB<BGSBtoDB::DBTraits> {
  unsigned char dbState[0x14700];
public:
  EntryBucketQueue<BtoEntry, 128> ReleaseQueue;
  static EntryDB *Instance();
};
template <> class EntryDB<BGSBttDB::DBTraits> {
  unsigned char dbState[0x22700];
public:
  EntryBucketQueue<BttEntry, 128> ReleaseQueue;
  static EntryDB *Instance();
};
}
extern BSResource::BtrDB *DAT_145a40070;
extern BSResource::BtoDB *DAT_145a077c8;
extern BSResource::BttDB *DAT_145a1cc18;
inline BSResource::BtrDB *BSResource::BtrDB::Instance() { return DAT_145a40070; }
inline BSResource::BtoDB *BSResource::BtoDB::Instance() { return DAT_145a077c8; }
inline BSResource::BttDB *BSResource::BttDB::Instance() { return DAT_145a1cc18; }
namespace BSResource {
template <class T, class DB> class RHandleType {
  T *pEntry;
public:
  ~RHandleType() throw() {
    T *entry = pEntry;
    if (entry) {
      DB *db = DB::Instance();
      if (EntryDBBaseUtil::ReleaseEntryAction(entry))
        db->ReleaseQueue.Push(entry, 127);
    }
  }
};
}
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class BGSTerrainManager {
public:
  void RemoveFadeNode(BGSTerrainNode *apNode) throw();
};
class BGSTerrainNode {
public:
  enum CONTENT_TYPE { CT_ALL = 0x7f };
  BGSTerrainManager *pManager;
  BSResource::RHandleType<BSResource::BtrEntry, BSResource::BtrDB> ChunkHandle;
  BSResource::RHandleType<BSResource::BtoEntry, BSResource::BtoDB> BlockHandle;
  BSResource::RHandleType<BSResource::BttEntry, BSResource::BttDB> TreeHandle;
  BSResource::RHandleType<BSResource::BtrEntry, BSResource::BtrDB> MapChunkHandle;
  BSResource::RHandleType<BSResource::BtoEntry, BSResource::BtoDB> MapBlockHandle;
  BGSTerrainNode *pChildren, *pParent;
  unsigned uiNodeState, uiNodeNumber;
  short sBaseCellX, sBaseCellY;
  float fFade;
  void UnloadData(CONTENT_TYPE aeDataToUnload) throw();
  ~BGSTerrainNode();
};
// src: PC_PDB_2019 0x1407c5010
BGSTerrainNode::~BGSTerrainNode() {
  MemoryContext context(0x51);
  pManager->RemoveFadeNode(this);
  UnloadData(CT_ALL);
}
}   // namespace f4m_1407c5010

// @f4 0x1407c5ad0
namespace f4m_1407c5ad0 {
class BGSDistantObjectBlock
{
public:
    void UpdateLODFade(float afFade, bool abFadeIn);
};

namespace BSResource
{
    struct EntryBase
    {
        char pad00[0xc];
        volatile uint32_t uiCtrl;       // 0x0c state bits 28..30, changed by the streaming threads
        char pad10[0x10];
    };

    template <class T, class CArgs>
    class Entry : public EntryBase
    {
    public:
        T Data;                         // 0x20
    };

    template <class E, class DB>
    class RHandleType
    {
    public:
        bool IsLoaded() const
        {
            if (!pEntry)
                return false;
            uint32_t uiState = pEntry->uiCtrl & 0x70000000;
            return uiState == 0x30000000 || uiState == 0x40000000;
        }
        E* GetEntry() const { return pEntry; }

        E* pEntry;
    };
}

class BGSTerrainManager;

typedef BSResource::Entry<BGSDistantObjectBlock*, int> BlockEntry_1407c5ad0;

extern bool DAT_143749948;
extern bool DAT_145a54482;
extern float DAT_142c48d60;
extern BGSTerrainManager* DAT_145a54488;

class BGSTerrainNode
{
public:
    enum NodeState
    {
        NS_FADE_IN = 0x8000,
        NS_FADE_OUT = 0x10000,
        NS_FADE_OUT_UNLOAD = 0x20000
    };
    enum CONTENT_TYPE
    {
        CT_TERRAIN = 0,
        CT_OBJECTS = 1,
        CT_BLOCK = 2
    };

    void StartFade(NodeState aeFadeState);
    void UnloadData(CONTENT_TYPE aeType);

    BGSTerrainManager* pManager;                                        // 0x00
    void* ChunkHandle;                                                  // 0x08
    BSResource::RHandleType<BlockEntry_1407c5ad0, int> BlockHandle;     // 0x10
    void* TreeHandle;                                                   // 0x18
    void* MapChunkHandle;                                               // 0x20
    void* MapBlockHandle;                                               // 0x28
    BGSTerrainNode* pChildren;                                          // 0x30
    BGSTerrainNode* pParent;                                            // 0x38
    unsigned int uiNodeState;                                           // 0x40
    unsigned int uiNodeNumber;                                          // 0x44
    short sBaseCellX;                                                   // 0x48
    short sBaseCellY;                                                   // 0x4a
    float fFade;                                                        // 0x4c
};

class BGSTerrainManager
{
public:
    void AddFadeNode(BGSTerrainNode* apNode);
};

// src: PC_PDB_2019 0x1407c5ad0
void BGSTerrainNode::StartFade(NodeState aeFadeState)
{
    if (!BlockHandle.IsLoaded())
        return;
    if (!BlockHandle.GetEntry()->Data)
        return;
    if (DAT_143749948 && !DAT_145a54482)
    {
        uiNodeState &= ~(NS_FADE_IN | NS_FADE_OUT | NS_FADE_OUT_UNLOAD);
        uiNodeState |= aeFadeState;
        fFade = (aeFadeState == NS_FADE_IN) ? 0.0f : DAT_142c48d60;
        BlockHandle.GetEntry()->Data->UpdateLODFade(fFade, !(uiNodeState & NS_FADE_IN));
        DAT_145a54488->AddFadeNode(this);
    }
    else if (aeFadeState == NS_FADE_OUT)
    {
        UnloadData(CT_BLOCK);
    }
    else if (aeFadeState == NS_FADE_OUT_UNLOAD)
    {
        UnloadData(CT_BLOCK);
        uiNodeState &= 0xfffffe5f;
        uiNodeState |= 0x40;
    }
}
}   // namespace f4m_1407c5ad0

// @f4 0x1407c5bc0
namespace f4m_1407c5bc0 {
// rewrite: sign (insights R1780)

// src: PC_PDB_2019 0x1407c5bc0 (declaration types; members are read and written at byte offsets)

void FUN_1407c5ad0(uint8_t*, int32_t);
void FUN_1407c5bc0(uint8_t*, int32_t);

void FUN_1407c5bc0(uint8_t* self, int32_t a1)
{
    uint32_t v0;
    FUN_1407c5ad0(self, a1);
    v0 = 0;
    do {
        if ((*(int64_t*)(self + 0x30) != (int64_t)0)) {
            if ((((((int64_t)v0 + ((int64_t)v0 * (int64_t)4)) << (uint8_t)0x4) + *(int64_t*)(self + 0x30)) != (int64_t)0)) {
                FUN_1407c5bc0((uint8_t*)((((int64_t)v0 + ((int64_t)v0 * (int64_t)4)) << (uint8_t)0x4) + *(int64_t*)(self + 0x30)), a1);
            }
        }
        v0 = (v0 + 1);
    } while (((int32_t)v0 < 4));
}
}   // namespace f4m_1407c5bc0

// @f4 0x1407c5c20
namespace f4m_1407c5c20 {
// frame time in seconds (unbound global)
extern float DAT_146721b9c;
// distant-terrain fade duration (unbound global)
extern float DAT_143749960;

// src: PC_PDB_2019 (BGSDistantObjectBlock, reduced)
class BGSDistantObjectBlock
{
public:
    void UpdateLODFade(float afFade, bool abFadingOut);
};

namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::Entry: state in bits 28-30 of the control word, data after the header)
    template <class T>
    class Entry
    {
    public:
        enum
        {
            STATE_MASK = 0x70000000,
            STATE_LOADED = 0x30000000,
            STATE_RELEASING = 0x40000000
        };

        bool HasData() const
        {
            unsigned state = uiCtrl & STATE_MASK;
            return state == STATE_LOADED || state == STATE_RELEASING;
        }

        char m_entryHeader[0xc];
        volatile unsigned uiCtrl;   // 0c
        char m_entryLinks[0x10];
        T data;            // 20
    };

    // src: PC_PDB_2019 (BSResource::RHandleType, reduced)
    template <class T>
    class RHandleType
    {
    public:
        T GetData() const
        {
            if (pEntry && pEntry->HasData())
                return pEntry->data;
            return 0;
        }

        Entry<T>* pEntry;
    };
}

// src: PC_PDB_2019 (BGSTerrainNode, reduced)
class BGSTerrainNode
{
public:
    enum CONTENT_TYPE
    {
        CT_OBJECTS = 2
    };

    void UpdateFade();
    void UnloadData(CONTENT_TYPE aeType);

    void* pManager;                                              // 00
    void* ChunkHandle;                                           // 08
    BSResource::RHandleType<BGSDistantObjectBlock*> BlockHandle; // 10
    char m_unk18[0x28];
    enum NODE_STATE
    {
        NS_LOAD_STATE_MASK = 0x1e0,
        NS_LOAD_STATE_UNLOADED = 0x40,
        NS_FADING_IN = 15,
        NS_FADING_OUT = 16,
        NS_FADING_TO_UNLOAD = 17
    };

    bool GetState(unsigned auiBit) const { return ((uiNodeState >> auiBit) & 1) != 0; }

    unsigned uiNodeState;    // 40
    unsigned uiNodeNumber;   // 44
    short sBaseCellX;        // 48
    short sBaseCellY;        // 4a
    float fFade;             // 4c
};

// src: PC_PDB_2019 0x1407c5c20
void BGSTerrainNode::UpdateFade()
{
    float fStep = DAT_146721b9c / DAT_143749960;
    if (fStep >= 0.1f)
        fStep = 0.1f;

    if (GetState(NS_FADING_IN))
    {
        fFade += fStep;
        if (fFade > 1.0f)
        {
            fFade = 1.0f;
            uiNodeState &= ~(1u << NS_FADING_IN);
        }
    }
    else if (GetState(NS_FADING_OUT) || GetState(NS_FADING_TO_UNLOAD))
    {
        fFade -= fStep;
        if (!(fFade >= 0.0f))
        {
            fFade = 0.0f;
            UnloadData(CT_OBJECTS);
            if (GetState(NS_FADING_OUT))
                uiNodeState &= ~(1u << NS_FADING_OUT);
            else
                uiNodeState = (uiNodeState & ~((1u << NS_FADING_TO_UNLOAD) | NS_LOAD_STATE_MASK)) | NS_LOAD_STATE_UNLOADED;
        }
    }

    BGSDistantObjectBlock* pBlock = BlockHandle.GetData();
    if (pBlock)
        pBlock->UpdateLODFade(fFade, !GetState(NS_FADING_IN));
}
}   // namespace f4m_1407c5c20

// @f4 0x1407c5f20
namespace f4m_1407c5f20 {
// rewrite: sign (insights R1780)

// src: PC_PDB_2019 0x1407c5f20 (declaration types; members are read and written at byte offsets)

void FUN_1407c5d30(uint8_t*, int32_t);
void FUN_1407c5f20(uint8_t*, int32_t);

void FUN_1407c5f20(uint8_t* self, int32_t a1)
{
    uint32_t v0;
    if (((uint8_t)(*(uint8_t*)(self + 0x40) & (uint8_t)0x1) == (uint8_t)0x0)) {
        FUN_1407c5d30(self, a1);
    }
    if (((uint8_t)((uint8_t)a1 & (uint8_t)0x2) != (uint8_t)0x0)) {
        *(uint32_t*)(self + 0x40) = (*(uint32_t*)(self + 0x40) & 0xfffffe3fu);
        *(uint32_t*)(self + 0x40) = (*(uint32_t*)(self + 0x40) | 0x20);
    }
    if (((uint8_t)((uint8_t)a1 & (uint8_t)0x4) != (uint8_t)0x0)) {
        *(uint32_t*)(self + 0x40) = (*(uint32_t*)(self + 0x40) & 0xfffff3ffu);
        *(uint32_t*)(self + 0x40) = (*(uint32_t*)(self + 0x40) | 0x200);
    }
    v0 = 0;
    do {
        if ((*(int64_t*)(self + 0x30) != (int64_t)0)) {
            if ((((((int64_t)v0 + ((int64_t)v0 * (int64_t)4)) << (uint8_t)0x4) + *(int64_t*)(self + 0x30)) != (int64_t)0)) {
                FUN_1407c5f20((uint8_t*)((((int64_t)v0 + ((int64_t)v0 * (int64_t)4)) << (uint8_t)0x4) + *(int64_t*)(self + 0x30)), a1);
            }
        }
        v0 = (v0 + 1);
    } while (((int32_t)v0 < 4));
}
}   // namespace f4m_1407c5f20

// @f4 0x1407c5fa0
namespace f4m_1407c5fa0 {
struct Source {
    uint8_t unk00[8];
    void* key;
};

struct Holder {
    Source* source;
};

struct View {
    uint8_t unk00[0x48];
    uint32_t extent;
    uint32_t origin;
    uint8_t unk50[8];
    void* blocker;
};

struct Item {
    Source* source;
    uint8_t unk08[0x38];
    uint32_t flags;
    uint8_t unk44[4];
    int16_t x;
    int16_t y;
};

extern View* DAT_145aa4288;
extern uint32_t DAT_145a54570;
extern int32_t DAT_1436d9b50;
void* FUN_1400f7a80(View* view);

void FUN_1407c5fa0(Item* item)
{
    void* key = item->source->key;
    if (key != FUN_1400f7a80(DAT_145aa4288) || DAT_145aa4288->blocker != 0) {
        item->flags &= 0xffffbfff;
        return;
    }
    View* view = DAT_145aa4288;
    int32_t left = view->extent;
    int32_t top = view->origin;
    uint32_t flags = item->flags;
    int32_t margin = DAT_145a54570 >> 1;
    int32_t span = (flags >> 0x15) & 0x3fc;
    left -= margin;
    top -= margin;
    if (DAT_1436d9b50 + left < item->x || left > item->x + span || DAT_1436d9b50 + top < item->y || top > item->y + span)
        flags &= ~0x4000u;
    else
        flags |= 0x4000;
    item->flags = flags;
}
}   // namespace f4m_1407c5fa0
