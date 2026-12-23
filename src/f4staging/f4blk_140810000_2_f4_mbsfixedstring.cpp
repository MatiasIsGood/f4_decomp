// src/f4staging/f4blk_140810000_2_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <xmmintrin.h>
#include "NiTransform.h"
#include "MemoryManager.h"
#include "BSFixedString.h"

// @f4 0x140812ca0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_140812ca0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class BGSSynchronizedAnimationManager;
struct BSTObjectArenaScrapAllocBase;

extern BGSSynchronizedAnimationManager *DAT_1459d7608;
extern const char DAT_14374bc00[];
namespace BSStringUtilities {
  char *Rstrip(char *apString);
}
class ScrapHeap {
public:
  void *Allocate(size_t aSize, size_t aAlignment);
};
extern void FUN_141b13830(BSTObjectArenaScrapAllocBase *);

struct SubgraphIdentifier;
extern SubgraphIdentifier *FUN_1414a5bd0(SubgraphIdentifier *);
struct RawId {
  uint64_t identifier;
};
extern RawId *FUN_1414a5bf0(RawId *, uint64_t);
struct SubgraphIdentifier {
  uint64_t identifier;
  SubgraphIdentifier() { FUN_1414a5bd0(this); }
};

class BSResourceNiBinaryStream {
public:
  unsigned GetLine(char *apDest, unsigned auiBufferSize, int aiDelim);
};

extern const NiTransform DAT_145c08db0;

struct EventTransform : NiTransform {
  EventTransform() {
    // Q14: Copy the middle row by component and the translation before the final row.
    const NiTransform &src = DAT_145c08db0;
    _mm_store_ps(m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt));
    m_Rotate.m_pEntry[1].v.x = src.m_Rotate.m_pEntry[1].v.x;
    m_Rotate.m_pEntry[1].v.y = src.m_Rotate.m_pEntry[1].v.y;
    m_Rotate.m_pEntry[1].v.z = src.m_Rotate.m_pEntry[1].v.z;
    m_Rotate.m_pEntry[1].v.w = src.m_Rotate.m_pEntry[1].v.w;
    m_fScale = 1.0f;
    // The fourth lane carries the scale.
    _mm_store_ps(&m_Translate.x, _mm_load_ps(&src.m_Translate.x));
    _mm_store_ps(m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt));
  }

  EventTransform(const EventTransform &src) {
    _mm_store_ps(m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt));
    _mm_store_ps(m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt));
    _mm_store_ps(m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt));
    m_fScale = 1.0f;
    // The fourth lane carries the scale.
    _mm_store_ps(&m_Translate.x, _mm_load_ps(&src.m_Translate.x));
  }
};

struct SceneEventData {
  EventTransform transform;
  unsigned crc;
  BSFixedString name;
  SceneEventData() : crc(0) {}
};

template <class K, class V> struct BSTTuple {
  K first;
  V second;
  BSTTuple(const K &k, const V &v) : first(k), second(v) {}
  BSTTuple(BSTTuple &&o) : first(static_cast<K &&>(o.first)), second(o.second) {}
};
typedef BSTTuple<BSFixedString, SceneEventData> EventTuple;

struct BSTObjectArenaScrapAllocBase {
  ScrapHeap *scrapHeap;
  BSTObjectArenaScrapAllocBase() { FUN_141b13830(this); }
};

struct HeapArena;
class ScrapArena;
extern void FUN_140817500(ScrapArena *);
// Reserve takes only the heap arena and returns a slot for one event.
extern void *FUN_14081b3c0(HeapArena *);

struct HeapArena {
  struct Page;
  Page *head;
  Page **next;
  Page *tail;
  Page *free;
  char *end;
  char *begin;
  unsigned size;
  HeapArena() : head(0), next(&head), tail(0), free(0), end(0), begin(0), size(0) {}
  void push_back(EventTuple &&v) {
    EventTuple *p = static_cast<EventTuple *>(FUN_14081b3c0(this));
    if (p)
      new (p) EventTuple(static_cast<EventTuple &&>(v));
  }
};

class ScrapArena : private BSTObjectArenaScrapAllocBase {
  struct Page {
    char buffer[sizeof(EventTuple) * 32];
    Page *next;
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *free;
  char *end;
  char *begin;
  unsigned size;

public:
  ScrapArena() : head(0), next(&head), tail(0), free(0), end(0), begin(0), size(0) {}
  ~ScrapArena() { FUN_140817500(this); }
  void push_back(EventTuple &&v) {
    if (!tail || end == tail->buffer + sizeof(tail->buffer)) {
      Page *page;
      if (free) {
        page = free;
        free = free->next;
      } else {
        page = static_cast<Page *>(scrapHeap->Allocate(sizeof(Page), 0x10));
      }
      if (page) {
        page->next = 0;
        *next = page;
        next = &page->next;
        tail = page;
      } else {
        page = 0;
        tail = 0;
      }
      // The event storage starts at the page address.
      end = reinterpret_cast<char *>(page);
      if (!begin)
        begin = end;
    }
    ++size;
    EventTuple *p = reinterpret_cast<EventTuple *>(end);
    end += sizeof(EventTuple);
    if (p)
      new (p) EventTuple(static_cast<EventTuple &&>(v));
  }
};

class SyncData {
public:
  HeapArena eventToSceneData;
  char pad38[0xc];
  NiPoint3 offset;
  const char *sentinel;
  void *pad58;
  void *zero60;
  char pad68[8];
  SyncData() {
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    sentinel = DAT_14374bc00;
    zero60 = 0;
  }
  static void *operator new(size_t n) {
    return MemoryManager::Instance().Allocate(n, 0, false);
  }
};

// The third parameter receives the scrap arena by address.
extern unsigned FUN_140812460(BGSSynchronizedAnimationManager *, const SubgraphIdentifier &, const ScrapArena &, unsigned);

struct NiQuaternion {
  float w, x, y, z;
};

static inline NiQuaternion ParseQuaternion(char *buf) {
  NiQuaternion quat;
  quat.w = (float)atof(buf);
  char *q = strchr(buf + 1, ' ');
  quat.x = (float)atof(q);
  q = strchr(q + 1, ' ');
  quat.y = (float)atof(q);
  quat.z = (float)atof(strrchr(q, ' '));
  return quat;
}

// src: PC_PDB_2019 0x140812ca0
SyncData *ReadSyncAnimDataForSubgraph(BSResourceNiBinaryStream &arSyncAnimDataFile, unsigned auiVersion, bool abAdd) {
  SyncData *readData = abAdd ? 0 : new SyncData;
  SubgraphIdentifier subgraphID;
  char buf[0x400];
  if (auiVersion == 2) {
    arSyncAnimDataFile.GetLine(buf, 0x400, 10);
    BSStringUtilities::Rstrip(buf);
    RawId tmp;
    subgraphID.identifier = FUN_1414a5bf0(&tmp, _strtoui64(buf, 0, 10))->identifier;
  }
  arSyncAnimDataFile.GetLine(buf, 0x400, 10);
  unsigned count = atoi(buf);
  ScrapArena eventToSceneDataArena;

  for (unsigned i = 0; i < count; ++i) {
    SceneEventData eventData;
    char eventName[0x400];
    char eventName2[0x400];
    arSyncAnimDataFile.GetLine(eventName, 0x400, 10);
    BSStringUtilities::Rstrip(eventName);
    arSyncAnimDataFile.GetLine(buf, 0x400, 10);
    eventData.crc = (unsigned)_strtoui64(buf, 0, 10);
    if (auiVersion <= 3)
      arSyncAnimDataFile.GetLine(eventName2, 0x400, 10);
    arSyncAnimDataFile.GetLine(buf, 0x400, 10);
    NiPoint3 &t = eventData.transform.m_Translate;
    t.x = (float)atof(buf);
    char *p = strchr(buf + 1, ' ');
    t.y = (float)atof(p);
    t.z = (float)atof(strrchr(p, ' '));
    arSyncAnimDataFile.GetLine(buf, 0x400, 10);
    // Q14: Keep the parsed quaternion separate from the doubled components.
    NiQuaternion quat = ParseQuaternion(buf);
    float tx = quat.x * 2.0f;
    float ty = quat.y * 2.0f;
    float tz = quat.z * 2.0f;
    float wx = quat.w * tx;
    float wy = quat.w * ty;
    float wz = quat.w * tz;
    float xx = quat.x * tx;
    float xy = quat.x * ty;
    float xz = quat.x * tz;
    float yy = quat.y * ty;
    float yz = quat.y * tz;
    float zz = quat.z * tz;

    NiPoint4 *m = eventData.transform.m_Rotate.m_pEntry;
    m[0].v.x = 1.0f - (zz + yy);
    m[0].v.y = xy + wz;
    m[0].v.z = xz - wy;
    m[0].v.w = 0.0f;
    m[1].v.x = xy - wz;
    m[1].v.y = 1.0f - (zz + xx);
    m[1].v.z = yz + wx;
    m[1].v.w = 0.0f;
    m[2].v.x = xz + wy;
    m[2].v.y = yz - wx;
    m[2].v.z = 1.0f - (yy + xx);
    m[2].v.w = 0.0f;
    if (auiVersion <= 3) {
      arSyncAnimDataFile.GetLine(buf, 0x400, 10);
      arSyncAnimDataFile.GetLine(buf, 0x400, 10);
      arSyncAnimDataFile.GetLine(buf, 0x400, 10);
    }

    BSFixedString eventNameFS(eventName);
    EventTuple tuple(eventNameFS, eventData);
    if (readData)
      readData->eventToSceneData.push_back(static_cast<EventTuple &&>(tuple));
    else
      eventToSceneDataArena.push_back(static_cast<EventTuple &&>(tuple));
  }
  if (auiVersion == 2) {
    if (abAdd)
      FUN_140812460(DAT_1459d7608, subgraphID, eventToSceneDataArena, 0);
  } else if (auiVersion >= 3) {
    arSyncAnimDataFile.GetLine(buf, 0x400, 10);
    BSStringUtilities::Rstrip(buf);
    int n = atoi(buf);
    unsigned crc = 0;
    for (int i = 0; i < n; ++i) {
      arSyncAnimDataFile.GetLine(buf, 0x400, 10);
      BSStringUtilities::Rstrip(buf);
      RawId tmp;
      subgraphID.identifier = FUN_1414a5bf0(&tmp, _strtoui64(buf, 0, 10))->identifier;
      crc = FUN_140812460(DAT_1459d7608, subgraphID, eventToSceneDataArena, crc);
    }
  }
  return readData;
}
}   // namespace f4m_140812ca0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
