// src/f4staging/f4blk_140f20000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSSpinLock.h"
#include "Actor.h"

// @f4 0x140f27010
namespace f4m_140f27010 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140f27010(bool enable);
};

void NiCamera::FUN_140f27010(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140f27010

// @f4 0x140f27040
namespace f4m_140f27040 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140f27040(bool enable);
};

void NiCamera::FUN_140f27040(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140f27040

// @f4 0x140f27070
namespace f4m_140f27070 {
struct IMovementAvoidanceManager_AvoidanceData;  // IMovementAvoidanceManager::AvoidanceData

// BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>
struct IMovementAvoidanceManager_AvoidanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IMovementAvoidanceManager_AvoidanceDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140f27070

// @f4 0x140f27140
namespace f4m_140f27140 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_140f27140(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140f27140(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 44);
}
}   // namespace f4m_140f27140

// @f4 0x140f271c0
namespace f4m_140f271c0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_140f271c0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140f271c0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 48);
}
}   // namespace f4m_140f271c0

// @f4 0x140f27200
namespace f4m_140f27200 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140f27200(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140f27200(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 44);
}
}   // namespace f4m_140f27200

// @f4 0x140f27240
namespace f4m_140f27240 {
// BSTArrayHeapAllocator::Allocate / Reallocate (bound members; the shared header does not declare them yet).
bool FUN_141b10ff0(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
    uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// src: PC_PDB_2019 (IMovementAvoidanceManager::AvoidanceData, 0x2c bytes; only its constructor is used here)
class IMovementAvoidanceManager
{
public:
    struct AvoidanceData
    {
        AvoidanceData() : uiAvoidanceID(0xFFFFFFFF), uiFlags(0) {}

        float fData[6];             // 00
        uint32_t uiAvoidanceID;     // 18
        uint32_t uiFlags;           // 1c
        float fExtra[3];            // 20
    };
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, the members used here)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool FUN_140f27240(uint32_t aiNewSize);   // SetSize (not bound in the symbol map yet)

    T* GetData() const { return (T*)this->data; }
    uint32_t GetCapacity() const { return this->capacity; }

private:
    __forceinline void ConstructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* pItem = GetData() + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i)
        {
            new (pItem) T();
            ++pItem;
        }
    }
    __forceinline void DestructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* pItem = GetData() + auiStart;
        for (uint32_t i = auiCount; i != 0; --i)
        {
            pItem->~T();
            ++pItem;
        }
    }
};

// src: PC_PDB_2019 0x140f27240
template <class T, class Allocator>
bool BSTArray<T, Allocator>::FUN_140f27240(uint32_t aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        if (GetData())
        {
            DestructItems(0, size);
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else
    {
        uint32_t uiCapacity = GetCapacity();
        if (aiNewSize > uiCapacity)
        {
            if (uiCapacity == 0)
                bResult = FUN_141b10ff0(this, aiNewSize, sizeof(T));
            else
                bResult = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(T));
            if (bResult)
                ConstructItems(size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            DestructItems(aiNewSize, size - aiNewSize);
        }
        else
        {
            ConstructItems(size, aiNewSize - size);
        }
    }
    if (bResult)
        size = aiNewSize;
    return bResult;
}

template bool BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>::FUN_140f27240(uint32_t aiNewSize);
}   // namespace f4m_140f27240

// @f4 0x140f27340
namespace f4m_140f27340 {
extern "C" void FUN_141b11260(void* dest, void* src, void* out, uint32_t size);

struct FUN_140f27340_Struct {
    uint64_t unk00;
    uint8_t* data;
};

extern "C" void FUN_140f27340(FUN_140f27340_Struct* self, uint32_t srcIndex, uint32_t destIndex)
{
    uint8_t* base = self->data;
    uint32_t destIdx = destIndex;
    uint8_t* src = base + static_cast<uint64_t>(destIdx) * 0x30;
    uint32_t srcIdx = srcIndex;
    uint8_t* dest = base + static_cast<uint64_t>(srcIdx) * 0x30;
    uint8_t out[0x30];
    FUN_141b11260(dest, src, out, 0x30);
}
}   // namespace f4m_140f27340

// @f4 0x140f27380
namespace f4m_140f27380 {
void FUN_141b11260(void* first, void* second, void* temporary, uint32_t itemSize);  // swaps two items through the temporary

// src: reasoned name (one instance of a BSTArray template). Swaps two 0x30-byte items, using a temporary on the
// stack.
void FUN_140f27380(void* first, void* second)
{
    char temporary[0x30];
    FUN_141b11260(first, second, temporary, 0x30);
}
}   // namespace f4m_140f27380

// @f4 0x140f27460
namespace f4m_140f27460 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f27460(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f27460

// @f4 0x140f274b0
namespace f4m_140f274b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f274b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f274b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f274b0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140f274b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140f274b0(void* context, Entry140f274b0** item)
{
    EntryManager140f274b0* manager = DAT_1458cd0a0;
    Entry140f274b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f274b0

// @f4 0x140f27610
namespace f4m_140f27610 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct MovementControllerNPC;
struct Object2_140f27610;
struct Object3_140f27610;

struct MovementControllerNPC
{
    ~MovementControllerNPC();
    void* m0; // +0x0
    uint8_t pad8[0x118];
    void* m120; // +0x120
    void* m128; // +0x128
    void* m130; // +0x130
    void* m138; // +0x138
    void* m140; // +0x140
    void* m148; // +0x148
    uint8_t pad150[0x8];
    unsigned char m158; // +0x158
    uint8_t pad159[0x17];
    unsigned char m170; // +0x170
    uint8_t pad171[0x17];
    Object2_140f27610* m188; // +0x188
};

struct Object2_140f27610
{
    virtual void* vf0(int);
    int m8; // +0x8
};

struct Object3_140f27610
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};


extern __declspec(thread) int DAT_146a8c9c0;
extern unsigned char DAT_142d475c0[];
extern unsigned char DAT_142d475e8[];
extern unsigned char DAT_142d47638[];
extern unsigned char DAT_142d476c8[];
extern unsigned char DAT_142d47758[];
extern unsigned char DAT_142d477b8[];
extern unsigned char DAT_142d477e8[];
extern unsigned char DAT_142d47848[];
extern unsigned char DAT_142d47898[];
extern unsigned char DAT_142d478e8[];
extern unsigned char DAT_142d47920[];
extern unsigned char DAT_145ad2ff8[];
extern unsigned char DAT_145ad3000[];
extern unsigned char DAT_146594690[];
extern unsigned char DAT_1465946a0[];
extern unsigned char DAT_1465946a8[];
extern unsigned char DAT_1465946b8[];
extern unsigned char DAT_146594918[];
void* FUN_140f28260(void*);
void* FUN_140f2d2a0(void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(Object3_140f27610*);
void* FUN_141b11250(Object3_140f27610*);
void* FUN_1424891c0(void*);
void FUN_1424ec510(void*);
void* FUN_1424eca50(void*, void*);
void* FUN_1424ef0d0(void*);
void* FUN_1424ef160(void*);
void* FUN_142503a80(void*);

// src: PC_PDB_2019 0x140f27610
MovementControllerNPC::~MovementControllerNPC()
{
    this->m0 = DAT_142d47758;
    this->m120 = DAT_142d477b8;
    this->m128 = DAT_142d477e8;
    this->m130 = DAT_142d47848;
    this->m138 = DAT_142d47898;
    this->m140 = DAT_142d478e8;
    this->m148 = DAT_142d47920;
    int value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x4c;
    FUN_140f28260(&this->m130);
    FUN_1424eca50(this, DAT_146594918);
    FUN_1424eca50(this, DAT_146594690);
    FUN_1424eca50(this, DAT_145ad2ff8);
    FUN_1424eca50(this, DAT_145ad3000);
    FUN_1424eca50(this, DAT_1465946b8);
    FUN_1424eca50(this, DAT_1465946a0);
    FUN_1424eca50(this, DAT_1465946a8);
    DAT_146a8c9c0 = value;
    if (this->m188 != 0)
    {
        Object2_140f27610* value10 = this->m188;
        if (_InterlockedDecrement((long*)&this->m188->m8) == 0)
        {
            value10->vf0(1);
        }
    }
    Object3_140f27610* sub = (Object3_140f27610*)&this->m170;
    void* value20 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value18 = sub->m0;
        if (sub->m10 != 0)
        {
            int value13 = sub->m10;
            void* value14 = sub->m0;
            void* cur = value14;
            unsigned __int64 cur2 = (unsigned int)value13;
            do
            {
                FUN_1424891c0(cur);
                cur = (uint8_t*)cur + 0x40;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value18 = cur;
        }
        FUN_141b111f0(sub);
        sub->m10 = 0;
        value20 = value18;
    }
    FUN_141b10fc0(&sub->m10);
    FUN_141b11250(sub);
    FUN_140f2d2a0(&this->m158);
    FUN_1424ef160(&this->m148);
    this->m140 = DAT_142d47638;
    FUN_1424ef0d0(&this->m140);
    this->m138 = DAT_142d475e8;
    FUN_1424ef0d0(&this->m138);
    FUN_142503a80(&this->m130);
    this->m128 = DAT_142d476c8;
    FUN_1424ef0d0(&this->m128);
    this->m120 = DAT_142d475c0;
    FUN_1424ef0d0(&this->m120);
    FUN_1424ec510(this);
}
}   // namespace f4m_140f27610

// @f4 0x140f27850
namespace f4m_140f27850 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct ThreadContext {
  unsigned previous;
  explicit ThreadContext(unsigned id) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = id;
  }
  void restore() { DAT_146a8c9c0 = previous; }
};
struct InterfaceID {
  const char *name;
};
extern InterfaceID DAT_146594918, DAT_146594690, DAT_145ad2ff8, DAT_145ad3000,
    DAT_1465946b8, DAT_1465946a0, DAT_1465946a8;
struct MovementInterface {
  void *methods;
};
struct MovementAgent {
  virtual ~MovementAgent();
  long references;
};
struct LockGuard {
  BSSpinLock *held;
  LockGuard(BSSpinLock &lock) : held(&lock) { held->Lock(); }
  void release() {
    if (held)
      held->Unlock();
  }
};
struct AgentArray : BSTArrayHeapAllocator, BSTArrayBase {};
static void clearAgents(AgentArray *agents) {
  if (agents->data) {
    MovementAgent **item = static_cast<MovementAgent **>(agents->data);
    unsigned count = agents->size;
    if (count) {
      size_t remaining = count;
      do {
        MovementAgent *agent = *item;
        if (agent && !_InterlockedDecrement(&agent->references))
          delete agent;
        ++item;
      } while (--remaining);
    }
    agents->Deallocate();
    agents->size = 0;
  }
}
struct MovementControllerNPC {
  virtual void close() = 0;
  virtual void registerInterface(const InterfaceID &, MovementInterface *) = 0;
  virtual void removeInterface(const InterfaceID &) = 0;
  virtual MovementInterface *findInterface(const InterfaceID &) = 0;
  char state[0x118];
  MovementInterface message, motion, idle, direct, planner, animation;
  BSSpinLock lock;
  AgentArray agents;
  char controllerState[0x20];
  MovementControllerNPC *owner;
  void FUN_1424ec590();
  void FUN_140f27850();
};
void MovementControllerNPC::FUN_140f27850() {
  ThreadContext context(76);
  if (!findInterface(DAT_146594918))
    registerInterface(DAT_146594918, owner ? &owner->motion : 0);
  if (!findInterface(DAT_146594690))
    registerInterface(DAT_146594690, &idle);
  if (!findInterface(DAT_145ad2ff8))
    registerInterface(DAT_145ad2ff8, &direct);
  if (!findInterface(DAT_145ad3000))
    registerInterface(DAT_145ad3000, &planner);
  if (!findInterface(DAT_1465946b8))
    registerInterface(DAT_1465946b8, &motion);
  if (!findInterface(DAT_1465946a0))
    registerInterface(DAT_1465946a0, &message);
  if (!findInterface(DAT_1465946a8))
    registerInterface(DAT_1465946a8, &animation);
  FUN_1424ec590();
  LockGuard guard(lock);
  clearAgents(&agents);
  guard.release();
  context.restore();
}
}   // namespace f4m_140f27850

// @f4 0x140f27aa0
namespace f4m_140f27aa0 {
class BSFixedString {
  const char *text;

public:
  BSFixedString() throw();
  BSFixedString(const BSFixedString &) throw();
  ~BSFixedString() throw();
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct __declspec(align(16)) NiPoint3A : NiPoint3 {};
extern const NiPoint3 DAT_145c08da0;
struct CurrentMovementData {
  NiPoint3A MovementSpeed, RotationSpeed;
};
struct DesiredMovementData {
  NiPoint3A Position, Orientation, MovementSpeed, RotationSpeed;
};
struct IdleSelectionMovementData {
  int eType;
  CurrentMovementData CurrentMovement;
  DesiredMovementData DesiredMovement;
  float Speeds[28];
  bool bRequestQuickTurn;
  IdleSelectionMovementData() throw();
  __forceinline void Clear() {
    eType = -1;
    static_cast<NiPoint3 &>(CurrentMovement.MovementSpeed) = DAT_145c08da0;
    static_cast<NiPoint3 &>(CurrentMovement.RotationSpeed) = DAT_145c08da0;
    static_cast<NiPoint3 &>(DesiredMovement.Position) = DAT_145c08da0;
    static_cast<NiPoint3 &>(DesiredMovement.Orientation) = DAT_145c08da0;
    static_cast<NiPoint3 &>(DesiredMovement.MovementSpeed) = DAT_145c08da0;
    static_cast<NiPoint3 &>(DesiredMovement.RotationSpeed) = DAT_145c08da0;
  }
};
struct IdleMovementData {
  NiPoint3A Translation, Rotation, StartVelocity, EndVelocity, StartRotSpeed,
      EndRotSpeed, AverageRotSpeed;
  NiPoint3A TranslationUntilAllowRotation, VelocityAtAllowRotation,
      RotSpeedAtAllowRotation;
  float fDuration, fTweenStart, fTweenEnd, fRotationTweenStart,
      fRotationTweenEnd, SyncAnimTimes[4];
  bool bUsesAllowRotation;
  IdleMovementData() throw();
  IdleMovementData(const IdleMovementData &) throw();
};
struct IdleResultMovementData {
  IdleMovementData MovementData;
  BSFixedString DynamicAnimationFilename;
  unsigned IdleFormID;
  IdleResultMovementData() throw() : IdleFormID(0) {}
  __forceinline IdleResultMovementData(const IdleResultMovementData &p) throw()
      : MovementData(p.MovementData),
        DynamicAnimationFilename(p.DynamicAnimationFilename),
        IdleFormID(p.IdleFormID) {}
  IdleResultMovementData &operator=(const IdleResultMovementData &) throw();
};
class ScrapHeap;
extern void *FUN_141b13f70(ScrapHeap *, size_t, size_t) throw();
struct BSTObjectArenaScrapAllocBase {
  ScrapHeap *heap;
  BSTObjectArenaScrapAllocBase() throw();
};
struct IdleArena : BSTObjectArenaScrapAllocBase {
  struct Page {
    IdleResultMovementData values[32];
    Page *next;
  };
  Page *head;
  Page **appendLink;
  Page *tail;
  Page *freePages;
  IdleResultMovementData *back;
  IdleResultMovementData *front;
  unsigned count;
  void FUN_140f2d3c0() throw();
  IdleArena() throw()
      : head(0), appendLink(&head), tail(0), freePages(0), back(0), front(0),
        count(0) {}
  ~IdleArena() throw() { FUN_140f2d3c0(); }
  __forceinline void Add(const IdleResultMovementData &data) throw() {
    if (!tail || back == tail->values + 32) {
      Page *page = freePages;
      if (page)
        freePages = page->next;
      else
        page = static_cast<Page *>(
            FUN_141b13f70(heap, sizeof(page->values) + sizeof(Page *), 16));
      if (page) {
        page->next = 0;
        *appendLink = page;
        appendLink = &page->next;
        tail = page;
      } else
        tail = 0;
      back = reinterpret_cast<IdleResultMovementData *>(tail);
      front = front ? front : back;
    }
    ++count;
    new (back++) IdleResultMovementData(data);
  }
};
class BSScrapArrayAllocator {
public:
  ScrapHeap *pScrapHeap;
  void *pBuffer;
  unsigned uiAllocSize;
  BSScrapArrayAllocator() throw() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
  void Deallocate() throw();
};
extern void FUN_141b10d00(BSTArrayBase *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
extern bool FUN_141b10d50(BSTArrayBase *, void *, unsigned, unsigned) throw();
extern const void *DAT_142c49db8[];
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit BSScrapArray(unsigned reserve) throw() {
    FUN_141b10d00(this);
    struct Functor {
      const void *const *methods;
      BSScrapArrayAllocator *allocator;
    };
    Functor functor = {DAT_142c49db8, this};
    FUN_141b10d50(this, &functor, reserve, sizeof(T));
  }
  T &operator[](unsigned i) { return static_cast<T *>(pBuffer)[i]; }
  __forceinline ~BSScrapArray() throw() {
    T *p = static_cast<T *>(pBuffer);
    if (p) {
      for (unsigned i = 0, n = size; i < n; ++i, ++p)
        p->~T();
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
  }
};
namespace AnimationSystemUtils {
struct UtilsClipData {
  const void *pClipData;
  const void *pAnimData;
  float playbackParameters[4];
  ~UtilsClipData() throw();
};
} // namespace AnimationSystemUtils
class TESIdleForm {
public:
  char formData[0x14];
  unsigned formID;
};
namespace InteractionUtils {
struct InteractionData {
  BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
  unsigned __int64 Identifier;
  BSFixedString DynamicAnimationFilename;
  const TESIdleForm &rIdleToPlay;
};
} // namespace InteractionUtils
class BGSAction;
struct ISelectIdleFilter {
  virtual ~ISelectIdleFilter();
  virtual const IdleResultMovementData *Select(const IdleArena &) = 0;
  virtual bool RequireTweenability() const = 0;
  bool Tweenable() const throw() {
    bool value = RequireTweenability();
    return value;
  }
  const IdleResultMovementData *Choose(const IdleArena &arena) throw() {
    const IdleResultMovementData *value = Select(arena);
    return value;
  }
};
class MovementControllerAI {
public:
  virtual ~MovementControllerAI();
  virtual void AddRef();
  virtual void Release();
  virtual void *Query(const BSFixedString &);
  char controllerData[0x118];
};
struct IMovementSelectIdle {
  virtual bool SelectIdle(const IdleSelectionMovementData &,
                          ISelectIdleFilter &, IdleResultMovementData &) = 0;
};
struct IMovementMessageInterface {
  virtual ~IMovementMessageInterface();
};
struct IMovementMotionDrivenControl {
  virtual ~IMovementMotionDrivenControl();
};
class MovementControllerNPC : public MovementControllerAI,
                              public IMovementMessageInterface,
                              public IMovementMotionDrivenControl,
                              public IMovementSelectIdle {
public:
  char messageState[0x58];
  Actor *pActor;
  virtual bool SelectIdle(const IdleSelectionMovementData &,
                          ISelectIdleFilter &, IdleResultMovementData &);
};
extern BSFixedString DAT_1465946a0;
extern int FUN_140db8920(const Actor *) throw();
extern void FUN_140e48940(AIProcess *,
                          const IdleSelectionMovementData &) throw();
extern BGSAction *FUN_140f2ac50(const MovementControllerNPC *, int) throw();
extern bool
FUN_140199410(const Actor &, const Actor *, unsigned, bool,
              BSScrapArray<InteractionUtils::InteractionData> &) throw();
extern bool
FUN_140285c30(const Actor &, unsigned, const BSFixedString &,
              const BSScrapArray<AnimationSystemUtils::UtilsClipData> &,
              IdleResultMovementData &, bool) throw();

// src: PC_PDB_2019 0x140f27aa0
bool MovementControllerNPC::SelectIdle(
    const IdleSelectionMovementData &arMovementDataC,
    ISelectIdleFilter &arFilter, IdleResultMovementData &arResultData) {
  bool found = false;
  if (pActor && Query(DAT_1465946a0)) {
    AIProcess *process = pActor->pCurrentProcess;
    if (FUN_140db8920(pActor) == 0) {
      FUN_140e48940(process, arMovementDataC);
      if (FUN_140f2ac50(this, arMovementDataC.eType)) {
        IdleArena resultDataA;
        BSScrapArray<InteractionUtils::InteractionData> possibleIdleA(32);
        const unsigned noAction = 0x18a;
        int type = arMovementDataC.eType;
        unsigned action = noAction;
        switch (type) {
        case -1:
          action = noAction;
          break;
        case 0:
          action = 0x4a;
          break;
        case 1:
          action = 0x4b;
          break;
        case 2:
          action = 0x4c;
          break;
        default:
          break;
        }
        FUN_140199410(*pActor, 0, action, true, possibleIdleA);
        if (possibleIdleA.size) {
          unsigned i = 0;
          do {
            IdleResultMovementData idleResultData;
            const InteractionUtils::InteractionData &idle = possibleIdleA[i];
            unsigned id = idle.rIdleToPlay.formID;
            if (FUN_140285c30(*pActor, id, idle.DynamicAnimationFilename,
                              idle.ClipData, idleResultData,
                              arFilter.Tweenable()))
              resultDataA.Add(idleResultData);
          } while (++i < possibleIdleA.size);
        }
        found = resultDataA.count != 0;
        if (found) {
          const IdleResultMovementData *item = arFilter.Choose(resultDataA);
          found = item != 0;
          if (found)
            arResultData = *item;
        }
      }
      IdleSelectionMovementData clearData;
      clearData.Clear();
      FUN_140e48940(process, clearData);
    }
  }
  return found;
}
}   // namespace f4m_140f27aa0
