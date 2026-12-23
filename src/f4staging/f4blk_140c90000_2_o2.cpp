// src/f4staging/f4blk_140c90000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include "BSTArray.h"
#include <new>

// @f4 0x140c92000
namespace f4m_140c92000 {
struct Setting_140c92000
{
    char pad00[8];
    float value;            // 0x08
};

extern uint16_t DAT_145a6b0e4;

uint16_t FUN_141aedee0(float value);

void FUN_140c92000(Setting_140c92000* setting)
{
    DAT_145a6b0e4 = FUN_141aedee0(setting->value);
}
}   // namespace f4m_140c92000

// @f4 0x140c92020
namespace f4m_140c92020 {
// A handle to an object, built from its pointer.
struct Handle140c92020 {
    void* value;
};
void FUN_141aee0e0(Handle140c92020* handle, void* object);
void FUN_141aee2b0(Handle140c92020* handle, uint8_t kind, uint16_t first, uint16_t second);

// Send (kind, first, second) to `object` through a handle, when there is an object.
void FUN_140c92020(void* object, uint16_t first, uint16_t second, uint8_t kind)
{
    if (object != NULL)
    {
        Handle140c92020 handle;
        FUN_141aee0e0(&handle, object);
        FUN_141aee2b0(&handle, kind, first, second);
    }
}
}   // namespace f4m_140c92020

// @f4 0x140c92080
namespace f4m_140c92080 {
namespace TESAudio {
enum CategoryDuckingType : int;
}
using TESAudio::CategoryDuckingType;
class BSReadWriteLock;
extern "C" BSReadWriteLock DAT_145a6b408;
extern void FUN_141b109b0(BSReadWriteLock *);
extern void FUN_141b10c00(BSReadWriteLock *);
extern void FUN_141b107a0(unsigned &, unsigned, unsigned);
struct DuckingEntry {
  CategoryDuckingType key;
  DuckingEntry *next;
};
inline bool IsEmpty(DuckingEntry *cur, DuckingEntry *end) {
  return cur < end && !cur->next;
}
struct ActiveRange {
  DuckingEntry *cur;
  DuckingEntry *end;
  ActiveRange() : cur(0), end(0) {}
};
struct DuckingSet {
  unsigned reserved, size, freeCount, lastFree;
  DuckingEntry *sentinel;
  void *allocator;
  DuckingEntry *entries;
  void insert(CategoryDuckingType &key, CategoryDuckingType value);
};
extern "C" DuckingSet DAT_143788198;
extern bool FUN_140c95f60(DuckingSet *, DuckingEntry *, unsigned,
                          const CategoryDuckingType &,
                          const CategoryDuckingType &, void *);
extern void FUN_140c9df20(DuckingSet *);
inline void DuckingSet::insert(CategoryDuckingType &key,
                               CategoryDuckingType value) {
  unsigned crc;
  FUN_141b107a0(crc, value, 0);
  unsigned hash = crc;
  struct NoOp {
  } previous;
  while (!FUN_140c95f60(this, entries, hash, key, key, &previous))
    FUN_140c9df20(this);
}
class BSISoundCategory {};
class BGSSoundCategory {
public:
  char formHeader[0x30];
  BSISoundCategory category;
};
extern BGSSoundCategory *FUN_14082fc50();
class BSSoundCategoryHandle {
  BSISoundCategory *pCategory;

public:
  BSSoundCategoryHandle(BSISoundCategory *);
  void FadeTo(bool, unsigned short, unsigned short);
};
extern "C" BSISoundCategory DAT_143787e80, DAT_143787e60;
extern "C" BSISoundCategory *DAT_145a6b0d8;
extern "C" unsigned short DAT_145a6b410, DAT_145a6b414, DAT_145a6b418,
    DAT_145a6b41c, DAT_145a6b0e4, DAT_145a6b0e0;
extern "C" unsigned short DAT_145a6b440;
extern "C" unsigned short DAT_145a6b4a8;
extern "C" unsigned short DAT_145a6b510;
extern "C" unsigned short DAT_145a6b578;
extern "C" unsigned short DAT_145a6b5e0;
extern "C" unsigned short DAT_145a6b648;
extern "C" unsigned short DAT_145a6b6b0;
extern "C" unsigned short DAT_145a6b718;
extern "C" unsigned short DAT_145a6b920;
extern "C" unsigned short DAT_145a6b988;
extern "C" unsigned short DAT_145a6b9f0;
extern "C" unsigned short DAT_145a6ba58;
extern "C" unsigned short DAT_145a6b780;
extern "C" unsigned short DAT_145a6b7e8;
extern "C" unsigned short DAT_145a6b850;
extern "C" unsigned short DAT_145a6b8b8;
struct FadeVoices {};
extern void FUN_140c92600(const FadeVoices &, unsigned short, unsigned short);
// The captures of the lambda in AddRemoveCategoryDucking: the four attenuations it raises.
struct LevelsClosure {
  unsigned short *pHLVoices, *pHolo, *pNHLVoices, *pBGFX;
};
// That lambda's body, which the game compiled as its own function: raises each attenuation to the level
// the ducking type sets for it.
static int FUN_140c92410(const LevelsClosure *apLevels, CategoryDuckingType type) {
    switch (type) {
    case 2:
    case 3:
    case 4:
      (*apLevels->pHLVoices) =
          DAT_145a6b440 > (*apLevels->pHLVoices) ? DAT_145a6b440 : (*apLevels->pHLVoices);
      (*apLevels->pHolo) = DAT_145a6b4a8 > (*apLevels->pHolo) ? DAT_145a6b4a8 : (*apLevels->pHolo);
      (*apLevels->pNHLVoices) =
          DAT_145a6b510 > (*apLevels->pNHLVoices) ? DAT_145a6b510 : (*apLevels->pNHLVoices);
      (*apLevels->pBGFX) = DAT_145a6b578 > (*apLevels->pBGFX) ? DAT_145a6b578 : (*apLevels->pBGFX);
      break;
    case 5:
      (*apLevels->pHLVoices) =
          DAT_145a6b5e0 > (*apLevels->pHLVoices) ? DAT_145a6b5e0 : (*apLevels->pHLVoices);
      (*apLevels->pHolo) = DAT_145a6b648 > (*apLevels->pHolo) ? DAT_145a6b648 : (*apLevels->pHolo);
      (*apLevels->pNHLVoices) =
          DAT_145a6b6b0 > (*apLevels->pNHLVoices) ? DAT_145a6b6b0 : (*apLevels->pNHLVoices);
      (*apLevels->pBGFX) = DAT_145a6b718 > (*apLevels->pBGFX) ? DAT_145a6b718 : (*apLevels->pBGFX);
      break;
    case 0:
    case 1:
      (*apLevels->pHLVoices) =
          DAT_145a6b920 > (*apLevels->pHLVoices) ? DAT_145a6b920 : (*apLevels->pHLVoices);
      (*apLevels->pHolo) = DAT_145a6b988 > (*apLevels->pHolo) ? DAT_145a6b988 : (*apLevels->pHolo);
      (*apLevels->pNHLVoices) =
          DAT_145a6b9f0 > (*apLevels->pNHLVoices) ? DAT_145a6b9f0 : (*apLevels->pNHLVoices);
      (*apLevels->pBGFX) = DAT_145a6ba58 > (*apLevels->pBGFX) ? DAT_145a6ba58 : (*apLevels->pBGFX);
      break;
    case 6:
      (*apLevels->pHLVoices) =
          DAT_145a6b780 > (*apLevels->pHLVoices) ? DAT_145a6b780 : (*apLevels->pHLVoices);
      (*apLevels->pHolo) = DAT_145a6b7e8 > (*apLevels->pHolo) ? DAT_145a6b7e8 : (*apLevels->pHolo);
      (*apLevels->pNHLVoices) =
          DAT_145a6b850 > (*apLevels->pNHLVoices) ? DAT_145a6b850 : (*apLevels->pNHLVoices);
      (*apLevels->pBGFX) = DAT_145a6b8b8 > (*apLevels->pBGFX) ? DAT_145a6b8b8 : (*apLevels->pBGFX);
      break;
    }
    return 1;
  }
namespace TESAudio {
namespace DuckingMgmt {
// src: PC_PDB_2019 0x140c92080
void AddRemoveCategoryDucking(CategoryDuckingType aParamType, bool aAdd) {
  CategoryDuckingType value = aParamType;
  FUN_141b109b0(&DAT_145a6b408);
  if (aAdd)
    DAT_143788198.insert(aParamType, value);
  else {
    unsigned crc;
    const CategoryDuckingType key = value;
    FUN_141b107a0(crc, key, 0);
    if (!DAT_143788198.entries)
      goto erased;
    DuckingEntry *entry = DAT_143788198.entries +
                          (static_cast<size_t>(crc) & (DAT_143788198.size - 1));
    if (!entry->next)
      goto erased;
    DuckingEntry *prev = 0;
    do {
      if (entry->key == key) {
        DuckingEntry *next = entry->next;
        if (next == DAT_143788198.sentinel) {
          if (prev)
            prev->next = DAT_143788198.sentinel;
          entry->next = 0;
        } else {
          entry->next = 0;
          memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
          next->next = 0;
        }
        ++DAT_143788198.freeCount;
        goto erased;
      }
      prev = entry;
      entry = entry->next;
    } while (entry != DAT_143788198.sentinel);
  }
erased:
  unsigned short attenHLVoices = 0, attenHolo = 0, attenNHLVoices = 0,
                 attenBGFX = 0;
  LevelsClosure levels = {&attenHLVoices, &attenHolo, &attenNHLVoices,
                          &attenBGFX};

  DuckingEntry *first = DAT_143788198.entries;
  ActiveRange range;
  if (first) {
    range.end = first + DAT_143788198.size;
    range.cur = first;
    while (IsEmpty(range.cur, range.end))
      ++range.cur;
  }
  DuckingEntry *last =
      DAT_143788198.entries ? DAT_143788198.entries + DAT_143788198.size : 0;
  int result = 1;
  while (range.cur != last && result == 1) {
    result = FUN_140c92410(&levels, range.cur->key);
    do {
      ++range.cur;
    } while (range.cur < range.end && !range.cur->next);
  }
  {
    unsigned short level = attenHLVoices;
    if (DAT_145a6b410 != level) {
      FadeVoices fade;
      FUN_140c92600(fade, level,
                    level > DAT_145a6b410 ? DAT_145a6b0e0 : DAT_145a6b0e4);
      DAT_145a6b410 = level;
    }
  }
  {
    unsigned short level = attenHolo;
    if (DAT_145a6b414 != level) {
      unsigned short time =
          level > DAT_145a6b414 ? DAT_145a6b0e0 : DAT_145a6b0e4;
      BGSSoundCategory *holo = FUN_14082fc50();
      BSISoundCategory *category = holo ? &holo->category : 0;
      if (category) {
        BSSoundCategoryHandle handle(category);
        handle.FadeTo(false, level, time);
      }
      DAT_145a6b414 = level;
    }
  }
  {
    unsigned short level = attenNHLVoices;
    if (DAT_145a6b418 != level) {
      unsigned short time =
          level > DAT_145a6b418 ? DAT_145a6b0e0 : DAT_145a6b0e4;
      {
        BSSoundCategoryHandle handle(&DAT_143787e80);
        handle.FadeTo(false, level, time);
      }
      if (DAT_145a6b0d8) {
        BSSoundCategoryHandle handle(DAT_145a6b0d8);
        handle.FadeTo(true, level, time);
      }
      DAT_145a6b418 = level;
    }
  }
  {
    unsigned short level = attenBGFX;
    if (DAT_145a6b41c != level) {
      unsigned short time =
          level > DAT_145a6b41c ? DAT_145a6b0e0 : DAT_145a6b0e4;
      {
        BSSoundCategoryHandle handle(&DAT_143787e60);
        handle.FadeTo(false, level, time);
      }
      DAT_145a6b41c = level;
    }
  }
  FUN_141b10c00(&DAT_145a6b408);
}
} // namespace DuckingMgmt
} // namespace TESAudio
}   // namespace f4m_140c92080

// @f4 0x140c92410
namespace f4m_140c92410 {
extern uint16_t DAT_145a6b440;
extern uint16_t DAT_145a6b4a8;
extern uint16_t DAT_145a6b510;
extern uint16_t DAT_145a6b578;
extern uint16_t DAT_145a6b5e0;
extern uint16_t DAT_145a6b648;
extern uint16_t DAT_145a6b6b0;
extern uint16_t DAT_145a6b718;
extern uint16_t DAT_145a6b780;
extern uint16_t DAT_145a6b7e8;
extern uint16_t DAT_145a6b850;
extern uint16_t DAT_145a6b8b8;
extern uint16_t DAT_145a6b920;
extern uint16_t DAT_145a6b988;
extern uint16_t DAT_145a6b9f0;
extern uint16_t DAT_145a6ba58;

// Four values that are raised to per-mode minimums.
struct UnkMinimumTargets
{
    uint16_t* first;
    uint16_t* second;
    uint16_t* third;
    uint16_t* fourth;
};

inline void RaiseTo(uint16_t* value, uint16_t minimum)
{
    *value = minimum > *value ? minimum : *value;
}

int FUN_140c92410(UnkMinimumTargets* targets, int mode)
{
    switch (mode)
    {
    case 2:
    case 3:
    case 4:
        RaiseTo(targets->first, DAT_145a6b440);
        RaiseTo(targets->second, DAT_145a6b4a8);
        RaiseTo(targets->third, DAT_145a6b510);
        RaiseTo(targets->fourth, DAT_145a6b578);
        return 1;
    case 5:
        RaiseTo(targets->first, DAT_145a6b5e0);
        RaiseTo(targets->second, DAT_145a6b648);
        RaiseTo(targets->third, DAT_145a6b6b0);
        RaiseTo(targets->fourth, DAT_145a6b718);
        return 1;
    case 0:
    case 1:
        RaiseTo(targets->first, DAT_145a6b920);
        RaiseTo(targets->second, DAT_145a6b988);
        RaiseTo(targets->third, DAT_145a6b9f0);
        RaiseTo(targets->fourth, DAT_145a6ba58);
        return 1;
    case 6:
        RaiseTo(targets->first, DAT_145a6b780);
        RaiseTo(targets->second, DAT_145a6b7e8);
        RaiseTo(targets->third, DAT_145a6b850);
        RaiseTo(targets->fourth, DAT_145a6b8b8);
        break;
    }
    return 1;
}
}   // namespace f4m_140c92410

// @f4 0x140c92600
namespace f4m_140c92600 {
struct Notifier_140c92600
{
    void* handle;

    void FUN_141aee0e0(void* source);                                                  // binds to the source
    void FUN_141aee2b0(void* unused, uint32_t a, uint32_t b);                          // sends the change
};

char* FUN_14082fbf0();
char* FUN_14082fb30();
char* FUN_14082fca0();

static void Notify_140c92600(char* object, uint16_t a, uint16_t b)
{
    if (object)
    {
        char* source = object + 0x30;
        if (source)
        {
            Notifier_140c92600 notifier;
            notifier.FUN_141aee0e0(source);
            notifier.FUN_141aee2b0(0, a, b);
        }
    }
}

void FUN_140c92600(void* unused, uint16_t a, uint16_t b)
{
    Notify_140c92600(FUN_14082fbf0(), a, b);
    Notify_140c92600(FUN_14082fb30(), a, b);
    Notify_140c92600(FUN_14082fca0(), a, b);
}
}   // namespace f4m_140c92600

// @f4 0x140c926f0
namespace f4m_140c926f0 {
struct Result0;
struct Local20;

struct Member30_Result0
{
	char data[0x8];
};

struct Result0
{
	char pad00[0x30];
	Member30_Result0 k30;
};

struct Local20
{
	char pad00[0x8];
};

Result0* FUN_14082fc50();
void FUN_141aee0e0(void*, void*);
void FUN_141aee2b0(void*, unsigned int, unsigned int, unsigned int);

void FUN_140c926f0(void*, unsigned short auiArg1, unsigned short auiArg2)
{
	Local20 kLocal20;
	Result0* r0 = FUN_14082fc50();
	if (r0)
	{
	if (&r0->k30)
	{
	FUN_141aee0e0(&kLocal20, &r0->k30);
	FUN_141aee2b0(&kLocal20, 0, (unsigned short)((unsigned short)auiArg1), (unsigned short)((unsigned short)auiArg2));
	}
	}
}
}   // namespace f4m_140c926f0

// @f4 0x140c92750
namespace f4m_140c92750 {
// The provider returned by the thread-local lookup: a fixed header followed by the item block.  src: reasoned name
struct Provider {
    char pad00[0x30];
    char items[0x10];  // 0x30
};

// A one-word token that names the item block a queued operation applies to.  src: reasoned name
struct QueueToken {
    void* items;  // 0x00
};

extern "C" Provider* FUN_14082fc50();
extern "C" void FUN_141aee0e0(QueueToken* token, void* items);
extern "C" void FUN_141aee2b0(QueueToken* token, bool reversed, uint16_t first, uint16_t second);

// Queues the pair of values against the current provider's item block.  src: reasoned name
void Provider_AddPair(uint16_t first, uint16_t second)
{
    Provider* provider = FUN_14082fc50();
    if (provider != NULL && provider->items != NULL) {
        QueueToken token;
        FUN_141aee0e0(&token, provider->items);
        FUN_141aee2b0(&token, false, first, second);
    }
}
}   // namespace f4m_140c92750

// @f4 0x140c927c0
namespace f4m_140c927c0 {
struct Packet_140c927c0
{
    uint64_t data;
};

extern char DAT_143787e80;
extern void* DAT_145a6b0d8;

void FUN_141aee0e0(Packet_140c927c0* packet, const void* source);
void FUN_141aee2b0(Packet_140c927c0* packet, bool flag, uint16_t a, uint16_t b);

void FUN_140c927c0(void* unused, uint16_t a, uint16_t b)
{
    Packet_140c927c0 packet;
    FUN_141aee0e0(&packet, &DAT_143787e80);
    FUN_141aee2b0(&packet, false, a, b);
    if (DAT_145a6b0d8)
    {
        FUN_141aee0e0(&packet, DAT_145a6b0d8);
        FUN_141aee2b0(&packet, true, a, b);
    }
}
}   // namespace f4m_140c927c0

// @f4 0x140c92840
namespace f4m_140c92840 {
// Sends the two 16-bit values to the default target (DAT_143787e80) and, when the optional second target
// (DAT_145a6b0d8) exists, to that one too with the flag set. Real names unknown.

struct Target140c92840;
extern Target140c92840 DAT_143787e80;
extern Target140c92840* DAT_145a6b0d8;

struct Sender140c92840
{
    void* target;
};

void FUN_141aee0e0(Sender140c92840* sender, Target140c92840* target);
void FUN_141aee2b0(Sender140c92840* sender, bool secondary, uint16_t first, uint16_t second);

void FUN_140c92840(uint16_t first, uint16_t second)
{
    Sender140c92840 sender;
    FUN_141aee0e0(&sender, &DAT_143787e80);
    FUN_141aee2b0(&sender, false, first, second);
    if (DAT_145a6b0d8) {
        FUN_141aee0e0(&sender, DAT_145a6b0d8);
        FUN_141aee2b0(&sender, true, first, second);
    }
}
}   // namespace f4m_140c92840

// @f4 0x140c928c0
namespace f4m_140c928c0 {
extern unsigned char DAT_143787e60[];

// src: PDB 1.10.155
void FUN_141aee0e0(void* handle, const void* category);
// src: PDB 1.10.155
void FUN_141aee2b0(void* handle, bool immediate, unsigned short fadeMS, unsigned short targetVolume);

// src: PDB 1.10.155
struct BSSoundCategoryHandle {
    void* data;
};

void FUN_140c928c0(void*, unsigned short aFadeMS, unsigned short a3)
{
    BSSoundCategoryHandle category;
    FUN_141aee0e0(&category, &DAT_143787e60);
    FUN_141aee2b0(&category, false, aFadeMS, a3);
}
}   // namespace f4m_140c928c0

// @f4 0x140c92910
namespace f4m_140c92910 {
struct ResourceSet;
extern ResourceSet DAT_143787e60;

struct ResourceAccess {
    void FUN_141aee0e0(ResourceSet* resources);
    void FUN_141aee2b0(uint32_t flags, uint16_t first, uint16_t second);

    void* resources;
};

// Links two resource ids.
void FUN_140c92910(uint16_t first, uint16_t second) {
    ResourceAccess access;
    access.FUN_141aee0e0(&DAT_143787e60);
    access.FUN_141aee2b0(0, first, second);
}
}   // namespace f4m_140c92910

// @f4 0x140c92970
namespace f4m_140c92970 {
extern uint8_t DAT_145a6b060;
extern unsigned char DAT_145a6b408[];

void FUN_141b109b0(void*);
void FUN_141b10c00(void*);

void FUN_140c92970(uint8_t value)
{
    FUN_141b109b0(DAT_145a6b408);
    DAT_145a6b060 = value;
    FUN_141b10c00(DAT_145a6b408);
}
}   // namespace f4m_140c92970

// @f4 0x140c92c10
namespace f4m_140c92c10 {
struct Resource;
struct ResourceCache {};

struct ResourceManager
{
    std::aligned_storage<0x200, 8>::type registry;
    ResourceCache cache;
};

struct RequestPriority
{
    uint32_t value;
};

extern ResourceManager* DAT_1438ccfd8;
void FUN_140006840(ResourceCache* cache, Resource* resource, uint32_t priority);

bool FUN_140c92c10(const RequestPriority& priority, Resource* const& reference)
{
    Resource* resource = reference;
    if (resource)
        FUN_140006840(&DAT_1438ccfd8->cache, resource, priority.value);
    return false;
}
}   // namespace f4m_140c92c10

// @f4 0x140c92c90
namespace f4m_140c92c90 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140c92c90(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140c92c90

// @f4 0x140c92d20
namespace f4m_140c92d20 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c92d20(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c92d20

// @f4 0x140c92d40
namespace f4m_140c92d40 {
struct EventSource;

extern EventSource* DAT_1438ccfd8;

void FUN_140004050(EventSource* source, void* sink);

// Registers the sink with the global event source; always succeeds.
bool FUN_140c92d40(void* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c92d40

// @f4 0x140c92d90
namespace f4m_140c92d90 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c92d90 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c92d90 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c92d90* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140c92d90* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c92d90(void* context, Entry140c92d90** item)
{
    EntryManager140c92d90* manager = DAT_1438ccfd0;
    Entry140c92d90* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c92d90

// @f4 0x140c92de0
namespace f4m_140c92de0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c92de0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c92de0

// @f4 0x140c92ec0
namespace f4m_140c92ec0 {
// The base of every game form: a vtable and 24 bytes of form data.  src: PC_PDB_2019 0x140c92ec0
class TESForm {
public:
	virtual ~TESForm();

	char formData[24];
};

// The interface a sound output model offers to the audio system.  src: PC_PDB_2019 0x140c92ec0
class BSISoundOutputModel {
public:
	virtual ~BSISoundOutputModel();
};

// A sound output model form: TESForm at 0, BSISoundOutputModel at 32.  src: PC_PDB_2019 0x140c92ec0
class BGSAudioEffectChain;

class BGSSoundOutput : public TESForm, public BSISoundOutputModel {
public:
	struct DynamicAttenuationCharacteristics;
	struct SpeakerArrays;
	enum SPEAKER_OUTPUT_MODE {};

	DynamicAttenuationCharacteristics* pAttenuation;
	SpeakerArrays* pSpeakerOutputArrays;
	BGSAudioEffectChain* pEffectChain;
	unsigned int uiFlags;
	SPEAKER_OUTPUT_MODE eMode;
	unsigned short uiStaticAttenuation;
};

// A growable array: the heap allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x140c92ec0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	template <class P0>
	uint32_t Add(P0 aP0);

	template <class P0>
	void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0)
	{
		T* item = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++item) {
			new (item) T(aP0);
		}
	}
};

// Appends one element converted from aP0 and returns its index, or 0xFFFFFFFF when the array
// cannot grow.  src: PC_PDB_2019 0x140c92ec0
template <class T, class Allocator>
template <class P0>
uint32_t BSTArray<T, Allocator>::Add(P0 aP0)
{
	BSTArrayAllocatorFunctor<Allocator> functor(this);

	const uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
	if (index != static_cast<uint32_t>(-1)) {
		ConstructItems(index, 1, aP0);
	}
	return index;
}

template uint32_t BSTArray<BSISoundOutputModel*, BSTArrayHeapAllocator>::Add<BGSSoundOutput*>(BGSSoundOutput*);
}   // namespace f4m_140c92ec0

// @f4 0x140c92f40
namespace f4m_140c92f40 {
void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed);

// src: reasoned name (hashes a string key with a seed)
uint32_t HashCStringKey(const char* const& key, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, seed);
    return hash;
}
}   // namespace f4m_140c92f40

// @f4 0x140c92f60
namespace f4m_140c92f60 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

// Hashes the value the source points at and returns the result.
uint32_t FUN_140c92f60(uint64_t* source, uint32_t seed, uint32_t count)
{
    uint32_t hash;
    FUN_141b10830(&hash, *source, seed);
    return hash;
}
}   // namespace f4m_140c92f60

// @f4 0x140c92f80
namespace f4m_140c92f80 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b107a0(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t FUN_140c92f80(const uint32_t* id, int flags)
{
    Handle handle;
    FUN_141b107a0(&handle, *id, flags);
    return handle.value;
}
}   // namespace f4m_140c92f80

// @f4 0x140c92fa0
namespace f4m_140c92fa0 {
void FUN_141b107a0(int* apOut, int aiA, int aiB);

int FUN_140c92fa0(int* apThis, int aiValue, void* apUnused)
{
	int iResult;
	FUN_141b107a0(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace f4m_140c92fa0
