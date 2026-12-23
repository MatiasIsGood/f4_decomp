// src/f4staging/f4blk_140490000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140495160
namespace f4m_140495160 {
struct BaseForm
{
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t formType;
};

struct ObjectReference
{
    uint64_t referenceState[28];
    const BaseForm* baseForm;
};

bool FUN_140495160(const ObjectReference* reference)
{
    bool accepted = false;
    if (reference && reference->baseForm)
    {
        switch (reference->baseForm->formType)
        {
        case 0x12:
        case 0x1b:
        case 0x1f:
        case 0x20:
        case 0x24:
        case 0x25:
        case 0x28:
        case 0x29:
        case 0x2a:
        case 0x2e:
        case 0x37:
            accepted = true;
            break;
        }
    }
    return accepted;
}
}   // namespace f4m_140495160

// @f4 0x1404957f0
namespace f4m_1404957f0 {
struct Point3 {
    float x, y, z;
};

struct Reference;
struct ReferenceSearch;

struct SearchResults {
    Point3 origin;
    float closestDistance;
    Reference* closest;
    float alternateDistance;
    Reference* alternate;
};

void FUN_140499130(ReferenceSearch*, SearchResults*);

Reference* FUN_1404957f0(ReferenceSearch* search, const Point3& position,
                        bool checkClosest, bool checkAlternate)
{
    const float initialDistance = 3.402823466e+38f;
    SearchResults results = {
        { position.x, position.y, position.z }, initialDistance, nullptr, initialDistance, nullptr
    };
    FUN_140499130(search, &results);

    if (checkClosest && checkAlternate) {
        return results.alternateDistance > results.closestDistance ? results.closest : results.alternate;
    }
    if (!checkClosest && checkAlternate) {
        return results.alternate;
    }
    return results.closest;
}
}   // namespace f4m_1404957f0

// @f4 0x1404958a0
namespace f4m_1404958a0 {
struct Arg1;
struct Localm38;
struct Arg2;
struct Arg3;

struct Arg1
{
	float f0;
	float f4;
	float f8;
};

struct Localm38
{
	float f0;
	float f4;
	float f8;
	unsigned int uc;
	unsigned __int64 u10;
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
	char pad28[0x8];
};

struct Arg2
{
	unsigned __int64 u0;
};

struct Arg3
{
	unsigned __int64 u0;
};

void FUN_140499130(float, void*);

void FUN_1404958a0(void*, Arg1* apArg1, Arg2* apArg2, Arg3* apArg3)
{
	Localm38 kLocalm38;
	float v0 = apArg1->f0;
	float v1 = apArg1->f4;
	kLocalm38.uc = 0x7f7fffff;
	kLocalm38.u10 = 0;
	kLocalm38.u18 = 0x7f7fffff;
	kLocalm38.u20 = 0;
	kLocalm38.f0 = v0;
	float v2 = apArg1->f8;
	kLocalm38.f4 = v1;
	kLocalm38.f8 = v2;
	FUN_140499130(v2, &kLocalm38);
	apArg2->u0 = kLocalm38.u10;
	unsigned __int64 v3 = kLocalm38.u20;
	apArg3->u0 = v3;
}
}   // namespace f4m_1404958a0

// @f4 0x140495920
namespace f4m_140495920 {
extern const float DAT_142c48d68;
struct __declspec(align(16)) QueryPoint4 {
  float x;
  float y;
  float z;
  float scale;
};
struct PositionQuery {
  QueryPoint4 point;
  void *result;
};
extern void FUN_1404995b0(void *owner, PositionQuery *query);
// src: reasoned — resolves a result from a position and the shared query scale.
void *QueryResultAtPosition(void *owner, const float *position) {
  PositionQuery query = {{position[0], position[1], position[2], DAT_142c48d68},
                         0};
  FUN_1404995b0(owner, &query);
  return query.result;
}
}   // namespace f4m_140495920

// @f4 0x140495980
namespace f4m_140495980 {
extern void *FUN_140495a10(void *context);
extern void *FUN_14008b830(void *extraData);
extern void FUN_1403df920(void *owner, void *reference, bool keepCurrent);
inline bool IsReferenceOwnerLocked(uint32_t flags) { return (flags >> 14) & 1; }
// src: reasoned — updates reference ownership unless its ownership flag is
// locked.
void UpdateUnlockedReferenceOwner(void *context, void *reference) {
  if (reference) {
    uint8_t *data = static_cast<uint8_t *>(reference);
    if (!IsReferenceOwnerLocked(
            *reinterpret_cast<const uint32_t *>(data + 0x10))) {
      void *owner = FUN_140495a10(context);
      void *current = FUN_14008b830(*reinterpret_cast<void **>(data + 0x100));
      if (current != owner)
        FUN_1403df920(owner, reference, false);
    }
  }
}
}   // namespace f4m_140495980

// @f4 0x1404959e0
namespace f4m_1404959e0 {
struct FUN_1404959e0_Target;
void FUN_1403b6420(FUN_1404959e0_Target* target, void* value);

// Reasoned: hands the value to the target at 0x70 when both exist.
struct FUN_1404959e0_Owner
{
    void FUN_1404959e0(void* value);

    uint8_t               unk00[0x70];
    FUN_1404959e0_Target* target; // 0x70
};

void FUN_1404959e0_Owner::FUN_1404959e0(void* value)
{
    if (value && target)
        FUN_1403b6420(target, value);
}
}   // namespace f4m_1404959e0

// @f4 0x140495a00
namespace f4m_140495a00 {
struct UnkObject {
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
    uint64_t unk60;
    uint64_t unk68;
    void* unk70;
};

void* FUN_140495a00(UnkObject* self) {
    return self->unk70;
}
}   // namespace f4m_140495a00

// @f4 0x140495a10
namespace f4m_140495a10 {
// Returns the object at +0x70, creating it first when missing (a 0xF0-byte object, initialized, set up and attached
// through FUN_140493f20), with the TLS allocation context set to 103 for the duration.

extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = saved; }

	int32_t saved;
};

struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state);
	void* FUN_141b0efd0(uint64_t a_size, uint32_t a_alignment, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct Created140495a10
{
	Created140495a10* FUN_1403acbd0();
	void FUN_1403af4b0(bool a_flag);
	void FUN_1403aff30();
};

struct Owner140495a10
{
	Created140495a10* FUN_140495a10();
	void FUN_140493f20(Created140495a10* a_object);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	Created140495a10* created;  // 70
};

Created140495a10* Owner140495a10::FUN_140495a10()
{
	AllocContext context(103);
	if (!created) {
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
		void* memory = DAT_1438cc980.FUN_141b0efd0(0xF0, 0, false);
		Created140495a10* object = memory ? static_cast<Created140495a10*>(memory)->FUN_1403acbd0() : 0;
		object->FUN_1403af4b0(true);
		object->FUN_1403aff30();
		FUN_140493f20(object);
	}
	Created140495a10* result = created;
	context.Restore();
	return result;
}
}   // namespace f4m_140495a10

// @f4 0x140495f50
namespace f4m_140495f50 {
class TESObjectREFR;
struct BSTObjectArenaScrapAlloc {
  void *allocator;
};
extern void *FUN_141b138a0(const BSTObjectArenaScrapAlloc *self,
                           unsigned auiSize);

template <class T, class Allocator, unsigned PageSize>
class BSTObjectArena : public Allocator {
public:
  struct Page {
    T items[PageSize];
    Page *next;
  };
  Page *pHead;
  Page **ppTail;
  Page *pCurr, *pAvail;
  T *pCurrAddPos, *pCurrHeadPos;
  unsigned Size;

  Page *NewPage() {
    Page *page = pAvail;
    if (page)
      pAvail = page->next;
    else
      page = static_cast<Page *>(FUN_141b138a0(this, sizeof(Page)));
    if (page) {
      page->next = 0;
      *ppTail = page;
      ppTail = &page->next;
    } else
      return 0;
    return page;
  }

  T *AddSlot() {
    if (!pCurr || pCurrAddPos == pCurr->items + PageSize) {
      pCurr = NewPage();
      pCurrAddPos = reinterpret_cast<T *>(pCurr);
      if (!pCurrHeadPos)
        pCurrHeadPos = pCurrAddPos;
    }
    T *slot = pCurrAddPos++;
    ++Size;
    return slot;
  }
};

template <class T> struct DoorArray : BSTArrayHeapAllocator, BSTArrayBase {
  struct iterator {
    T *ptr;
    iterator(T *p) : ptr(p) {}

    T operator*() const { return *ptr; }
    iterator &operator++() {
      ++ptr;
      return *this;
    }
    bool operator!=(const iterator &rhs) const { return ptr != rhs.ptr; }
  };
  bool empty() const { return size == 0; }
  iterator begin() const {
    return iterator(empty() ? 0 : static_cast<T *>(data));
  }
  iterator end() const {
    return iterator(empty() ? 0 : static_cast<T *>(data) + size);
  }
};

class TESWorldSpace {
  char worldState[0x148];
  DoorArray<TESObjectREFR *> TeleportDoorCache;

public:
  void BuildTeleportDoorList(
      BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> &arOutArray)
      const;
};

// src: PC_PDB_2019 0x140495f50
void TESWorldSpace::BuildTeleportDoorList(
    BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> &arOutArray)
    const {
  for (auto door : TeleportDoorCache) {
    TESObjectREFR **slot = arOutArray.AddSlot();
    if (slot)
      new (slot) TESObjectREFR *(door);
  }
}
}   // namespace f4m_140495f50
