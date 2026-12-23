// src/f4staging/f4blk_140c20000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c269c0
namespace f4m_140c269c0 {
struct CriticalSection {
  void *state[5];
};
extern "C" __declspec(dllimport) void EnterCriticalSection(CriticalSection *);
extern "C" __declspec(dllimport) void LeaveCriticalSection(CriticalSection *);
struct PipboyValue {
  void *vtable;
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};
struct PipboyObject;
struct Entry {
  const char *key;
  PipboyObject *value;
  Entry *next;
};
extern void FUN_141b10830(unsigned *, const char *, unsigned);
struct MemberMap {
  bool lookup(const char *const &key, Entry *&result) const {
    result = find(key);
    return result != 0;
  }
  void *allocatorBase;
  unsigned flags;
  unsigned capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *find(const char *const &key) const {
    unsigned hash;
    FUN_141b10830(&hash, key, 0);
    if (!entries)
      return 0;
    Entry *entry = entries + (hash & (capacity - 1));
    if (entry && entry->next) {
      while (entry && entry->key != key) {
        entry = entry->next;
        if (!entry)
          break;
        if (entry == sentinel)
          return 0;
      }
      return entry;
    }
    return 0;
  }
};
struct PipboyObject : PipboyValue {
  MemberMap members;
  PipboyObject *get(const char *const &key) const {
    PipboyObject *value = 0;
    Entry *entry = 0;
    members.lookup(key, entry);
    if (entry)
      value = static_cast<PipboyObject *>(entry->value);
    return value;
  }
};
extern const char *DAT_145a69688, *DAT_145a69690, *DAT_145a696b0;
struct BSCriticalSectionGuard {
  CriticalSection *section;
  explicit BSCriticalSectionGuard(CriticalSection &s) : section(&s) {
    EnterCriticalSection(section);
  }
  ~BSCriticalSectionGuard() {
    if (section)
      LeaveCriticalSection(section);
  }
};

struct MarkerGroup {
  char state[0x30];
};
struct ObjectRefHandle {
  unsigned value;
  ObjectRefHandle(const ObjectRefHandle &other) : value(other.value) {}
};
struct PipboyMapData {
  char base[0x60];
  CriticalSection lock;
  char sourceState[0x60];
  PipboyObject *root;
  char channels[0x60];
  void **markers;
  size_t capacity;
  unsigned count;
  ObjectRefHandle *handles;
  char channelState[0x10];
  MarkerGroup localMarkers, worldMarkers;
  char interpolation[8];
  float localScale;
  float blendParameters[2];
  float worldScale;
  void FUN_140c26440(PipboyObject *, MarkerGroup *, unsigned, float);
  void FUN_140c26200(void *, ObjectRefHandle);
  void FUN_140c269c0() throw();
};
// src: Pipboy object layout and the Local, World and Quests property names.
void PipboyMapData::FUN_140c269c0() throw() {
  PipboyObject *localMap = root->get(DAT_145a69688);
  PipboyObject *localQuests = localMap->get(DAT_145a696b0);
  FUN_140c26440(localQuests, &localMarkers, true, localScale);
  PipboyObject *worldMap = root->get(DAT_145a69690);
  PipboyObject *worldQuests = worldMap->get(DAT_145a696b0);
  FUN_140c26440(worldQuests, &worldMarkers, false, worldScale);
  BSCriticalSectionGuard guard(lock);
  for (unsigned i = 0; i < count; ++i) {
    void *marker = markers[i];
    ObjectRefHandle handle = handles[i];
    FUN_140c26200(marker, handle);
  }
}
}   // namespace f4m_140c269c0

// @f4 0x140c26c40
namespace f4m_140c26c40 {
// Adds a Pipboy object under `parent` and fills it with four primitive members
// (two floats, an unsigned byte and a bool, all zero); returns the new object.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// member names (BSFixedString)
extern char DAT_145a696b8;
extern char DAT_145a696d8;
extern char DAT_145a696e0;
extern char DAT_145a696e8;
extern char DAT_145a696f8;
// PipboyPrimitiveValue<float>, <unsigned char>, <bool> vtables
extern char DAT_142d2a6c0;
extern char DAT_142d2b650;
extern char DAT_142d2a618;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct PipboyValue_FUN_140c26c40
{
	void* vtbl;
	uint8_t pad08[0x10];
};

template <class T>
struct PipboyPrimitive_FUN_140c26c40 : PipboyValue_FUN_140c26c40
{
	T value; // 0x18
};

PipboyValue_FUN_140c26c40* FUN_140c312d0(void* memory, PipboyValue_FUN_140c26c40* parent);
void FUN_140c47ac0(void* memory, PipboyValue_FUN_140c26c40* parent);
void FUN_140c31a60(PipboyValue_FUN_140c26c40* object, void* name, PipboyValue_FUN_140c26c40* value);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

template <class T>
static PipboyValue_FUN_140c26c40* NewPrimitive(PipboyValue_FUN_140c26c40* parent, void* vtbl)
{
	PipboyPrimitive_FUN_140c26c40<T>* value = (PipboyPrimitive_FUN_140c26c40<T>*)HeapAllocate(0x20);
	if (value)
	{
		FUN_140c47ac0(value, parent);
		value->vtbl = vtbl;
		value->value = 0;
	}
	else
		value = 0;
	return value;
}

PipboyValue_FUN_140c26c40* FUN_140c26c40(PipboyValue_FUN_140c26c40* parent)
{
	void* memory = HeapAllocate(0x98);
	PipboyValue_FUN_140c26c40* object = memory ? FUN_140c312d0(memory, parent) : 0;
	FUN_140c31a60(parent, &DAT_145a696b8, object);
	FUN_140c31a60(object, &DAT_145a696d8, NewPrimitive<float>(object, &DAT_142d2a6c0));
	FUN_140c31a60(object, &DAT_145a696e0, NewPrimitive<float>(object, &DAT_142d2a6c0));
	FUN_140c31a60(object, &DAT_145a696e8, NewPrimitive<uint8_t>(object, &DAT_142d2b650));
	FUN_140c31a60(object, &DAT_145a696f8, NewPrimitive<bool>(object, &DAT_142d2a618));
	return object;
}
}   // namespace f4m_140c26c40
