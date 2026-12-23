// src/f4staging/f4blk_140090000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stddef.h>
#include "TESObjectREFR.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"

// @f4 0x140093250
namespace f4m_140093250 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct MemoryContextGuard
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

struct BSExtraData
{
    void* vftable;
    BSExtraData* pNext;
    uint8_t cType;
};

struct ReflectedByArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct ExtraReflectedBy : public BSExtraData
{
    ReflectedByArray aRefs;
};

extern "C" {
BSExtraData* FUN_1400436a0(void* list, uint8_t type);
void FUN_141b111f0(void* alloc);
}

class ExtraDataList
{
public:
    void RemoveAllReflectedByRefs();
};

// src: PC_PDB_2019 0x140093250
void ExtraDataList::RemoveAllReflectedByRefs()
{
    MemoryContextGuard guard;
    guard.Enter(0x5e);

    ExtraReflectedBy* pExtra = static_cast<ExtraReflectedBy*>(FUN_1400436a0(this, 0x62));
    if (pExtra)
    {
        ReflectedByArray* pArray = &pExtra->aRefs;
        if (pArray && pArray->data != 0)
        {
            FUN_141b111f0(pArray);
            pArray->size = 0;
        }
    }

    guard.Leave();
}
}   // namespace f4m_140093250

// @f4 0x1400932e0
namespace f4m_1400932e0 {
// Base of every extra-data entry attached to a reference (0x18 bytes).
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* next;  // 0x08
    uint8_t type;       // 0x10
};

// Interface implemented by the extra-data entry of type 0x80.
class ExtraDataInterface
{
public:
    virtual ~ExtraDataInterface();
};

// The extra-data entry of type 0x80.
class TypedExtraData : public BSExtraData, public ExtraDataInterface
{
};

struct ExtraDataList;

BSExtraData* FUN_1400436a0(ExtraDataList* list, uint8_t type);

// Returns the interface of the list's type-0x80 entry, or null.
ExtraDataInterface* FUN_1400932e0(ExtraDataList* list)
{
    return static_cast<TypedExtraData*>(FUN_1400436a0(list, 0x80));
}
}   // namespace f4m_1400932e0

// @f4 0x140093310
namespace f4m_140093310 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
void* FUN_140093310(void* a)
{
    void* r = FUN_1400436a0(a, 0x81);
    if (r) return (char*)r + 0x18;
    return nullptr;
}
}   // namespace f4m_140093310

// @f4 0x140093340
namespace f4m_140093340 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, int *) throw();
extern void *FUN_141b0efd0(MemoryManager *, size_t, size_t, bool) throw();

static void ensureMemoryManager() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
}

template <class T> struct BSSimpleList {
  T item;
  BSSimpleList *next;
  BSSimpleList(T entry = 0) : item(entry), next(0) {}

  static void *operator new(size_t n) throw() {
    return FUN_141b0efd0(&DAT_1438cc980, n, 0, false);
  }
  bool contains(T entry) const {
    for (const BSSimpleList *node = this; node; node = node->next)
      if (node->item == entry)
        return true;
    return false;
  }
};
struct TESObjectREFR;
typedef BSSimpleList<TESObjectREFR *> WaterLights;
struct BSExtraData {
  BSExtraData *next;
  unsigned short flags;
  unsigned char type;
  BSExtraData(unsigned char kind) : next(0), flags(0), type(kind) {}
  virtual ~BSExtraData();
};
struct ExtraWaterLightRefs : BSExtraData {
  WaterLights lights;
  ExtraWaterLightRefs() : BSExtraData(128) {}
  virtual ~ExtraWaterLightRefs();
  static void *operator new(size_t n) throw() {
    return FUN_141b0efd0(&DAT_1438cc980, n, 0, false);
  }
};
struct ExtraDataList {
  BSExtraData *FUN_1400436a0(unsigned char kind);
  void FUN_140042fa0(BSExtraData *item);
};
extern void FUN_1400b4400(WaterLights *, TESObjectREFR *const &, bool, bool);
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned n) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = n; }
  void restore() { DAT_146a8c9c0 = previous; }
};
void FUN_140093340(ExtraDataList *list, TESObjectREFR *light, bool add) {
  TESObjectREFR *entry = light;
  MemoryContext context(94);
  ExtraWaterLightRefs *extra =
      static_cast<ExtraWaterLightRefs *>(list->FUN_1400436a0(128));
  if (extra) {
    WaterLights *existing = &extra->lights;
    if (add) {
      if (!existing->contains(entry)) {
        WaterLights *head = existing;
        if (entry) {
          if (head->item) {
            ensureMemoryManager();
            WaterLights *displaced = new WaterLights(head->item);
            displaced->next = head->next;
            head->next = displaced;
            head->item = entry;
          } else {
            head->item = entry;
          }
        }
      }
    } else {
      FUN_1400b4400(existing, light, false, false);
    }
  } else if (add) {
    ensureMemoryManager();
    extra = new ExtraWaterLightRefs;
    list->FUN_140042fa0(extra);
    WaterLights *head = &extra->lights;
    if (entry) {
      if (head->item) {
        ensureMemoryManager();
        WaterLights *displaced = new WaterLights(head->item);
        displaced->next = head->next;
        head->next = displaced;
        head->item = entry;
      } else {
        head->item = entry;
      }
    }
  }
  context.restore();
}
}   // namespace f4m_140093340

// @f4 0x1400937e0
namespace f4m_1400937e0 {
// src: PC_PDB_2019 0x1400937e0
// ExtraDataList::RemoveAllLitWaterRefs -- release every water reference held in
// the extra data of type 0x81, freeing the chained list nodes.

typedef BSSimpleList<TESObjectREFR*> WaterRefList;

struct BSExtraData;

class ExtraDataList {
public:
    BSExtraData* GetByType(unsigned char type);
    void RemoveAllLitWaterRefs();
};

struct BSExtraData {
    char pad[0x18];
    WaterRefList refs;
};

extern __declspec(thread) int DAT_146a8c9c0;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void FUN_1400b4b70(void* list, void* cb, void* ctx);
void FUN_141b0f450(char* manager, unsigned int* fence);
void FUN_141b0f2e0(char* manager, void* block, bool zero);

struct TlsSavedValue {
    int value;
};

void ExtraDataList::RemoveAllLitWaterRefs()
{
    TlsSavedValue saved;
    saved.value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x5e;

    BSExtraData* const extra = GetByType(0x81);
    if (extra) {
        WaterRefList* const list = &extra->refs;
        if (list) {
            while (list->m_pkNext) {
                WaterRefList* const next = list->m_pkNext->m_pkNext;
                list->m_pkNext->m_pkNext = 0;
                if (WaterRefList* const node = list->m_pkNext) {
                    FUN_1400b4b70(node, 0, 0);
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(DAT_1438cc980, node, false);
                }
                list->m_pkNext = next;
            }
            list->m_item = 0;
        }
    }
    DAT_146a8c9c0 = saved.value;
}
}   // namespace f4m_1400937e0

// @f4 0x140093a10
namespace f4m_140093a10 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
void* FUN_140093a10(void* a)
{
    void* r = FUN_1400436a0(a, 0x67);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace f4m_140093a10

// @f4 0x140093b50
namespace f4m_140093b50 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
void* FUN_140093b50(void* a)
{
    void* r = FUN_1400436a0(a, 0x6b);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace f4m_140093b50

// @f4 0x140093b90
namespace f4m_140093b90 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140093b90
{
    explicit ScopedMemoryContext_140093b90(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140093b90() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class ActorPackageData;

class BSExtraData
{
public:
    explicit BSExtraData(uint8_t extraType) throw() : next(0), flags(0), type(extraType) {}
    virtual ~BSExtraData() throw();

    BSExtraData* next;   // 0x08
    uint16_t flags;      // 0x10
    uint8_t type;        // 0x12
};

class ExtraPackageData : public BSExtraData
{
public:
    ExtraPackageData(ActorPackageData* data) throw() : BSExtraData(0x6c), packageData(data) {}
    virtual ~ExtraPackageData() throw();

    ActorPackageData* packageData;   // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(uint8_t type) const throw();
    BSExtraData* AddExtra(BSExtraData* extra) throw();
    void SetActorPackageData(ActorPackageData* apData) throw();
};

// src: PC_PDB_2019 0x140093b90
void ExtraDataList::SetActorPackageData(ActorPackageData* apData) throw()
{
    ScopedMemoryContext_140093b90 scope(0x5e);
    BSExtraData* extra = GetExtraData(0x6c);
    if (extra)
    {
        ((ExtraPackageData*)extra)->packageData = apData;
    }
    else
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
        extra = memory ? new (memory) ExtraPackageData(apData) : 0;
        AddExtra(extra);
    }
}
}   // namespace f4m_140093b90

// @f4 0x140093c70
namespace f4m_140093c70 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
void* FUN_140093c70(void* a)
{
    void* r = FUN_1400436a0(a, 0x6c);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace f4m_140093c70

// @f4 0x140093ca0
namespace f4m_140093ca0 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kPackageData type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemovePackageDataExtraData(ExtraDataList* list)
{
    const unsigned char packageDataType = 0x6c;
    return FUN_140043ea0(list, packageDataType);
}
}   // namespace f4m_140093ca0

// @f4 0x140093f60
namespace f4m_140093f60 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140093f60
{
    explicit ScopedMemoryContext_140093f60(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140093f60() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class BSExtraData
{
public:
    char pad00[0x18];
};

class TESTopic;

class ExtraSayToTopicInfo : public BSExtraData
{
public:
    ExtraSayToTopicInfo() throw();
    void SetTopic(TESTopic* apTopic) throw();
    char pad18[0x68 - 0x18];
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(uint8_t type) const throw();
    BSExtraData* AddExtra(BSExtraData* apExtra) throw();
    bool RemoveExtra(uint8_t type) throw();
    void SetExtraSayToTopicOnExtra(TESTopic* apTopic);
};

// src: PC_PDB_2019 0x140093f60
void ExtraDataList::SetExtraSayToTopicOnExtra(TESTopic* apTopic)
{
    ScopedMemoryContext_140093f60 scope(0x5e);
    if (!apTopic)
    {
        RemoveExtra(0x71);
    }
    else
    {
        ExtraSayToTopicInfo* extra = (ExtraSayToTopicInfo*)GetExtraData(0x71);
        if (!extra)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x68, 0, false);
            extra = memory ? new (memory) ExtraSayToTopicInfo() : 0;
            AddExtra(extra);
        }
        extra->SetTopic(apTopic);
    }
}
}   // namespace f4m_140093f60
