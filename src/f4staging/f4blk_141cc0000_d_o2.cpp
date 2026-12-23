// src/f4staging/f4blk_141cc0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141ccd520
namespace f4m_141ccd520 {
class Unknown141ccd520Context {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
};

bool FUN_142860580();
void FUN_1428608f0(Unknown141ccd520Context* context);
void FUN_142860930();
void FUN_14287d770(bool enable);
bool FUN_14282eb50(Unknown141ccd520Context* context);

// One 0x40-byte entry of the block list.
class Unknown141ccd520Item {
public:
    void FUN_141ccefb0(Unknown141ccd520Context* context);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

// Sixteen entries followed by the link to the next block.
struct Unknown141ccd520Block {
    Unknown141ccd520Item items[16];
    Unknown141ccd520Block* next;
};

struct Unknown141ccd520Iterator {
    Unknown141ccd520Iterator(Unknown141ccd520Item* item, Unknown141ccd520Block* block) : item(item), block(block) {}
    Unknown141ccd520Iterator(const Unknown141ccd520Iterator& other) : item(other.item), block(other.block) {}

    Unknown141ccd520Iterator& operator++()
    {
        ++item;
        if (item >= block->items + 16) {
            block = block->next;
            if (block) {
                item = block->items;
            }
        }
        return *this;
    }

    Unknown141ccd520Item* item;
    Unknown141ccd520Block* block;
};

// A queue of entries kept in linked blocks.
struct Unknown141ccd520Queue {
    Unknown141ccd520Iterator begin() const
    {
        return head == tail ? end() : Unknown141ccd520Iterator(firstBlock ? head : nullptr, firstBlock);
    }

    Unknown141ccd520Iterator end() const
    {
        Unknown141ccd520Item* item = tail;
        if (lastBlock && item >= lastBlock->items + 16 && lastBlock->next) {
            item = lastBlock->next->items;
        }
        return Unknown141ccd520Iterator(item, nullptr);
    }

    Unknown141ccd520Block* firstBlock;
    uint64_t unk08;
    Unknown141ccd520Block* lastBlock;
    uint64_t unk18;
    Unknown141ccd520Item* tail;
    Unknown141ccd520Item* head;
};

class Unknown141ccd520List {
public:
    void FUN_141ccebf0(Unknown141ccd520Context* context);

    uint64_t unk00;
};

class Unknown141ccd520 {
public:
    void FUN_141ccd520(Unknown141ccd520Context* context);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    Unknown141ccd520Queue unk60;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    Unknown141ccd520List unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    Unknown141ccd520List unk118;
};

static inline void Flush(Unknown141ccd520Context* context)
{
    if (FUN_14282eb50(context)) {
        context->Unk160();
    }
}

void Unknown141ccd520::FUN_141ccd520(Unknown141ccd520Context* context)
{
    if (FUN_142860580()) {
        FUN_1428608f0(context);
    }
    FUN_14287d770(true);
    unk118.FUN_141ccebf0(context);
    Flush(context);
    unkD8.FUN_141ccebf0(context);
    Flush(context);
    Unknown141ccd520Iterator it = unk60.begin();
    Unknown141ccd520Iterator last = unk60.end();
    for (; it.item != last.item; ++it) {
        it.item->FUN_141ccefb0(context);
    }
    Flush(context);
    FUN_14287d770(false);
    if (FUN_142860580()) {
        FUN_142860930();
    }
}
}   // namespace f4m_141ccd520

// @f4 0x141ccd6b0
namespace f4m_141ccd6b0 {
struct Object;

struct Member60_Object
{
	char data[0x38];
};

struct Member98_Object
{
	char data[0x38];
};

struct Memberd8_Object
{
	char data[0x38];
};

struct Member118_Object
{
	char data[0x38];
};

struct Object
{
	char pad00[0x60];
	Member60_Object k60;
	Member98_Object k98;
	unsigned __int64 ud0;
	Memberd8_Object kd8;
	unsigned __int64 u110;
	Member118_Object k118;
	unsigned __int64 u150;
};

void FUN_14064b2a0(void*, unsigned char);
void FUN_14064b160(void*, unsigned char);

void FUN_141ccd6b0(Object* apThis, unsigned char auiArg1, unsigned char auiArg2)
{
	if ((unsigned char)auiArg1)
	{
	FUN_14064b2a0(&apThis->k98, 1);
	FUN_14064b2a0(&apThis->kd8, 1);
	apThis->u110 = 0;
	apThis->ud0 = 0;
	FUN_14064b160(&apThis->k60, 1);
	}
	if ((unsigned char)((unsigned char)auiArg2))
	{
	FUN_14064b2a0(&apThis->k118, 1);
	apThis->u150 = 0;
	}
}
}   // namespace f4m_141ccd6b0

// @f4 0x141ccd740
namespace f4m_141ccd740 {
struct CullingWork {
    unsigned char data[0x3a70];
};
struct CullingBatch {
    unsigned char data[0x40];
    void FUN_141cd1710(bool);
    ~CullingBatch() { FUN_141cd1710(true); }
};
template<class T, unsigned Capacity>
struct BlockQueue {
    struct Block { T items[Capacity]; Block* next; };
    Block* first;
    Block** appendLink;
    Block* last;
    Block* freeBlocks;
    T* write;
    T* read;
    unsigned count;

    void recycle() {
        Block* next = first->next;
        if (first == last) {
            write = 0;
            read = 0;
            appendLink = &first;
            last = 0;
        } else {
            read = reinterpret_cast<T*>(next);
        }
        first->next = freeBlocks;
        freeBlocks = first;
        first = next;
    }

    void pop() {
        read->~T();
        if (++read >= first->items + Capacity)
            recycle();
        --count;
    }

    void reset() {
        appendLink = &first;
        last = 0;
        write = 0;
        read = 0;
    }

};

struct WorkList {
    BlockQueue<CullingWork, 1> blocks;
    unsigned __int64 total;
};
struct CullingQueues {
    unsigned char state[0x60];
    BlockQueue<CullingBatch, 16> batches;
    WorkList lists[3];
};

void FUN_141ccd740(CullingQueues* queues) {
    {
        BlockQueue<CullingWork, 1>& queue = queues->lists[0].blocks;
        while (queue.count)
            queue.pop();
        while (queue.first)
            queue.recycle();
        queue.reset();
    }
    {
        BlockQueue<CullingWork, 1>& queue = queues->lists[1].blocks;
        while (queue.count)
            queue.pop();
        while (queue.first)
            queue.recycle();
        queue.reset();
    }
    {
        BlockQueue<CullingWork, 1>& queue = queues->lists[2].blocks;
        while (queue.count)
            queue.pop();
        while (queue.first)
            queue.recycle();
        queue.reset();
    }
    {
        BlockQueue<CullingBatch, 16>& queue = queues->batches;
        while (queue.count)
            queue.pop();
        while (queue.first)
            queue.recycle();
        queue.reset();
    }
    queues->lists[0].total = 0;
    queues->lists[1].total = 0;
    queues->lists[2].total = 0;
}
}   // namespace f4m_141ccd740

// @f4 0x141ccda60
namespace f4m_141ccda60 {
void FUN_141cce930();

void FUN_141ccda60(void)
{
    FUN_141cce930();
    return;
}
}   // namespace f4m_141ccda60

// @f4 0x141ccda70
namespace f4m_141ccda70 {
void FUN_141ccea20();

void FUN_141ccda70(void)
{
    FUN_141ccea20();
    return;
}
}   // namespace f4m_141ccda70

// @f4 0x141ccda80
namespace f4m_141ccda80 {
extern void* DAT_146098e28;
void FUN_141cd0b80(void*, int);

void FUN_141ccda80(int apArg1)
{
    FUN_141cd0b80(DAT_146098e28, apArg1);
}
}   // namespace f4m_141ccda80

// @f4 0x141ccdaa0
namespace f4m_141ccdaa0 {
extern void* DAT_146098e28;
void FUN_141cd1ae0(void*, void*);

void FUN_141ccdaa0(void* apArg1)
{
    FUN_141cd1ae0(DAT_146098e28, apArg1);
}
}   // namespace f4m_141ccdaa0

// @f4 0x141ccdcc0
namespace f4m_141ccdcc0 {
struct __declspec(align(16)) XMFLOAT4A {
  float x, y, z, w;
};
struct CullingPlanes {
  XMFLOAT4A planes[6];
};

class BSCompoundFrustum;
class BSGeometry;
class NiBound;
class NiAVObject;

struct CullState {
  bool planes[5];

  CullState() {
    planes[0] = false;
    planes[1] = false;
    planes[2] = false;
    planes[3] = false;
    planes[4] = false;
  }
};

class BSCuller {
public:
  CullingPlanes kPlanes;
  unsigned char frustumState[0x3060 - sizeof(CullingPlanes)];
  CullState states[512];
  BSCompoundFrustum *pCompoundFrustum;
  uint32_t uiCount;
  bool bAlphaStarted;
  bool bAlphaStopped;
  bool bNoSortAlpha;
  bool bIgnorePrecull;

  BSCuller()
      : pCompoundFrustum(0), uiCount(0), bAlphaStarted(false),
        bAlphaStopped(false), bNoSortAlpha(false), bIgnorePrecull(false) {}
};

extern int FUN_141ccb940(BSCuller *self, NiAVObject *apObj, NiBound const &aBound, int aiCombinedStart);
extern void *FUN_141cd2fd0(void *self);
extern void *FUN_14064b670(void *self);

struct CullerArenaAlloc {};

template <class T, class Alloc, unsigned N> class BSTObjectArena {
public:
  void *head;
  void *next;
  void *tail;
  void *freePages;
  T *pEnd;
  T *pBegin;
  uint32_t size;
};

class CullingJob {
public:
  struct SubGroupAlloc {};
  struct SubGroup {
    BSTObjectArena<BSCuller, SubGroupAlloc, 1> kCullers;
    BSCuller *pCurrent;
  };
};

class BSCullingGroup {
public:
  CullingPlanes pCullingPlanes;
  BSTObjectArena<CullingJob::SubGroup, CullerArenaAlloc, 16> kP1SubGroupA;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kNodeCuller;
  BSCuller *pCurN;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP1GeomCuller;
  BSCuller *pCurP1;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP2GeomCuller;
  BSCuller *pCurP2;
  BSCompoundFrustum *pCompoundFrustum;
  const void *pCamera;
  bool bUseExistingVis;
  bool bCallFadeNodeOnVisible;
  bool bIgnorePrecull;

  void AddP1(BSGeometry *apGeom, const NiBound &aBound, bool abStartAlpha,
             bool abNoSortAlpha, bool abStopAlpha, CullingJob::SubGroup *apSubGroup);
};

__forceinline BSCuller *AllocateCuller(void *apStorage) {
  return apStorage ? new (apStorage) BSCuller : nullptr;
}

// src: PC_PDB_2019 0x141ccdcc0
void BSCullingGroup::AddP1(BSGeometry *apGeom, const NiBound &aBound, bool abStartAlpha,
                           bool abNoSortAlpha, bool abStopAlpha, CullingJob::SubGroup *apSubGroup) {
  int iStart = -1;
  BSCuller *pCuller = apSubGroup ? apSubGroup->pCurrent : pCurP1;
  do {
    if (pCuller->uiCount >= 512) {
      if (apSubGroup) {
        pCuller = AllocateCuller(FUN_141cd2fd0(&apSubGroup->kCullers));
        apSubGroup->pCurrent = pCuller;
      } else {
        pCuller = AllocateCuller(FUN_14064b670(&kP1GeomCuller));
        pCurP1 = pCuller;
      }
      pCuller->bIgnorePrecull = bIgnorePrecull;
      XMFLOAT4A *dst = pCuller->kPlanes.planes;
      for (int i = 0; i < 6; i++)
        _mm_store_ps(&dst[i].x, _mm_load_ps(&pCullingPlanes.planes[i].x));
      pCuller->pCompoundFrustum = pCompoundFrustum;
    }
    if (abStartAlpha) {
      pCuller->bAlphaStarted = true;
      pCuller->bNoSortAlpha = abNoSortAlpha;
    }
    iStart = FUN_141ccb940(pCuller, (NiAVObject *)apGeom, aBound, iStart);
    if (abStopAlpha) {
      if (pCuller->bAlphaStarted) {
        pCuller->bAlphaStarted = false;
        pCuller->bNoSortAlpha = false;
      } else {
        pCuller->bAlphaStopped = true;
      }
    }
  } while (iStart >= 0);
}
}   // namespace f4m_141ccdcc0

// @f4 0x141ccde90
namespace f4m_141ccde90 {
// src: PC_PDB_2019 0x141ccde90 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class BSCompoundFrustum;
class BSPortalGraphEntry;
class NiVisibleArray;

extern char DAT_14384e788[];

class NiCullingProcess
{
public:
    NiCullingProcess(NiVisibleArray*);
    virtual ~NiCullingProcess();
    uint8_t pad08[0x118];
};

struct BSTHashMap_NiAVObject_bool_BSTDefaultScatterTabl_8c41
{
    BSTHashMap_NiAVObject_bool_BSTDefaultScatterTabl_8c41(void* aunk18) : unk0C(0), unk10(0), unk14(0), unk18(aunk18), unk28(0) {}

    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
    uint32_t unk10;   // 10
    uint32_t unk14;   // 14
    void* unk18;   // 18
    uint8_t pad20[0x8];
    uint64_t unk28;   // 28
};

struct BSCullingProcess_BSCPCullingType
{
    BSCullingProcess_BSCPCullingType() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct NiPointer_NiAccumulator
{
    NiPointer_NiAccumulator() : unk00(0) {}

    uint64_t unk00;   // 00
};

class BSCullingProcess : public NiCullingProcess
{
public:
    BSCullingProcess(NiVisibleArray*);

    BSTHashMap_NiAVObject_bool_BSTDefaultScatterTabl_8c41 kRoomSharedMap;   // 120 BSTHashMap<NiAVObject *,bool,BSTDefaultScatterTable>
    BSPortalGraphEntry* pPortalGraphEntry;   // 150
    BSCullingProcess_BSCPCullingType kCullMode;   // 158 BSCullingProcess::BSCPCullingType
    uint8_t eTypeStackA[0x28];   // 15C BSCullingProcess::BSCPCullingType[40B]
    unsigned int iCTStackIndex;   // 184
    BSCompoundFrustum* pCompoundFrustum;   // 188
    NiPointer_NiAccumulator spAccumulator;   // 190 NiPointer<NiAccumulator>
    bool bRecurseToGeometry;   // 198
};

BSCullingProcess::BSCullingProcess(NiVisibleArray* apVisibleSet)
    : NiCullingProcess(apVisibleSet), kRoomSharedMap((void*)DAT_14384e788), pPortalGraphEntry(0), kCullMode(), iCTStackIndex(0), pCompoundFrustum(0), spAccumulator(), bRecurseToGeometry(true)
{
}
}   // namespace f4m_141ccde90

// @f4 0x141ccdf10
namespace f4m_141ccdf10 {
// A polymorphic object owned by the culling process: the first virtual slot
// destroys it, the second releases the last reference.  src: reasoned name
class RefCountedObject {
public:
    virtual void DeleteThis(int flag);      // vtable +0x00
    virtual void Release();                 // vtable +0x08
    volatile long m_lRefCount;              // +0x08
};

// BSCullingProcess: the tracked frame is destroyed ahead of the base class.
// src: RTTI (??_7BSCullingProcess@@6B@)
struct BSCullingProcess {
    void* m_pVtable;            // 0x000
    uint8_t pad008[0x120];      // 0x008
    uint8_t m_member128[0x28];  // 0x128
    RefCountedObject* m_p150;   // 0x150
    uint8_t pad158[0x38];       // 0x158
    RefCountedObject* m_p190;   // 0x190
};

// Vtable of the class.  src: RTTI
extern "C" char DAT_142e31158[];

// Culling-process frame destructor and base-class destructor.  src: reasoned name
extern "C" void FUN_141ccffe0(void* frame);
extern "C" void FUN_141bc4a40(void* self);

// Destroys the culling process: releases the tracked frame, both owned
// objects, then runs the base destructor.  src: RTTI
void FUN_141ccdf10(BSCullingProcess* self)
{
    self->m_pVtable = DAT_142e31158;

    RefCountedObject* tracked = self->m_p150;
    if (tracked)
        tracked->DeleteThis(1);

    RefCountedObject* shared = self->m_p190;
    if (shared && _InterlockedDecrement(&shared->m_lRefCount) == 0)
        shared->Release();

    FUN_141ccffe0(self->m_member128);
    return FUN_141bc4a40(self);
}
}   // namespace f4m_141ccdf10

// @f4 0x141ccdf70
namespace f4m_141ccdf70 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x190.  src: reasoned name
struct Holder {
    char unknown000[0x190];
    RefObject* object;

    void FUN_141ccdf70(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::FUN_141ccdf70(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_141ccdf70

// @f4 0x141ccdfb0
namespace f4m_141ccdfb0 {
struct NiBound {
  float center[3];
  union {
    float radius;
    unsigned radiusBits;
  };
};
class BSCullingProcess;
class NiAVObject {
public:
  struct Methods {
    void *baseMethods[57];
    void (*OnVisible)(NiAVObject *, BSCullingProcess *);
  } *methods;
  char objectAndTransforms[168];
  NiBound m_kWorldBound;
  char m_kPreviousWorld[64];
  void *m_spCollisionObject;
  uint64_t m_uFlags;

  bool flag(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
  void accumulated(bool value) {
    if (value)
      m_uFlags |= uint64_t(1) << 42;
    else
      m_uFlags &= ~(uint64_t(1) << 42);
  }
};
struct NiFrustumPlanes {
  float m_akCullingPlanes[6][4];
  unsigned m_uiActivePlanes, m_uiBasePlaneStates, m_Pad[2];
};
class NiCullingProcess {
public:
  struct Methods {
    void *baseMethods[31];
    bool (*TestBaseVisibility)(NiCullingProcess *, const NiBound &);
  };
  virtual void Process(NiAVObject *);
  const Methods *dispatchTable() const {
    return *reinterpret_cast<const Methods *const *>(this);
  }
  bool m_bUseVirtualAppend;
  void *m_pkVisibleSet;
  const void *m_pkCamera;
  float m_kFrustum[7];
  NiFrustumPlanes m_kPlanes, kCustomCullPlanes;
  bool m_bCameraRelatedUpdates, bUpdateAccumulateFlag, bIgnorePreprocess,
      bCustomCullPlanes;

protected:
  void DoCulling(NiAVObject *);
};
struct BSCompoundFrustum {
  char kPlanes[24], kFunctionOperators[24];
  NiFrustumPlanes kViewFrustum;
  float kViewPosition[3];
  void *pCamera;
  void *pCPUFeatures;
  int iFreePlane, iFreeOp, iFirstOp;
  bool bSkipViewFrustum;
};
extern void FUN_141cf2770(BSCompoundFrustum *, int *__restrict, unsigned);
extern bool FUN_141cf0eb0(BSCompoundFrustum *, NiAVObject *);
extern void FUN_141cf27c0(BSCompoundFrustum *, int *, unsigned);
class BSCullingProcess : public NiCullingProcess {
  char kRoomSharedMap[48];
  void *pPortalGraphEntry;
  unsigned kCullMode, eTypeStackA[10], iCTStackIndex;
  BSCompoundFrustum *pCompoundFrustum;

public:
  virtual void Process(NiAVObject *);
};

// src: PC_PDB_2019 0x141ccdfb0
void BSCullingProcess::Process(NiAVObject *apObject) {
  if (!apObject->m_kWorldBound.radiusBits && !apObject->flag(11))
    return;
  if (kCullMode == 1 || kCullMode == 2) {
    if (kCullMode == 1) {
      apObject->methods->OnVisible(apObject, this);
      if (bUpdateAccumulateFlag)
        apObject->accumulated(true);
    } else if (bUpdateAccumulateFlag)
      apObject->accumulated(false);
  } else if (apObject->flag(26) && !bIgnorePreprocess && kCullMode != 4) {
    if (!apObject->flag(39)) {
      apObject->methods->OnVisible(apObject, this);
      if (bUpdateAccumulateFlag)
        apObject->accumulated(true);
    } else if (bUpdateAccumulateFlag)
      apObject->accumulated(false);
  } else if (pCompoundFrustum && pCompoundFrustum->iFreeOp && kCullMode != 3) {
    if (!apObject->flag(11)) {
      int puisaveActive[256];
      FUN_141cf2770(pCompoundFrustum, puisaveActive, 256);
      unsigned active = m_kPlanes.m_uiActivePlanes;
      if ((pCompoundFrustum->bSkipViewFrustum ||
           dispatchTable()->TestBaseVisibility(this,
                                               apObject->m_kWorldBound)) &&
          FUN_141cf0eb0(pCompoundFrustum, apObject)) {
        apObject->methods->OnVisible(apObject, this);
        if (bUpdateAccumulateFlag)
          apObject->accumulated(true);
      } else if (bUpdateAccumulateFlag) {
        apObject->accumulated(false);
      }
      FUN_141cf27c0(pCompoundFrustum, puisaveActive, 256);
      m_kPlanes.m_uiActivePlanes = active;
    } else {
      apObject->methods->OnVisible(apObject, this);
      if (bUpdateAccumulateFlag)
        apObject->accumulated(true);
    }
  } else if (apObject->flag(11) || !m_kPlanes.m_uiActivePlanes) {
    apObject->methods->OnVisible(apObject, this);
    if (bUpdateAccumulateFlag)
      apObject->accumulated(true);
  } else {
    DoCulling(apObject);
  }
}
}   // namespace f4m_141ccdfb0
