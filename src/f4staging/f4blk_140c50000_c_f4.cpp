// src/f4staging/f4blk_140c50000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140c5c180
namespace f4m_140c5c180 {
class ActiveEffect;
struct EffectSlot {
  ActiveEffect *operator->() const { return ptr; }
  ActiveEffect *ptr;
  operator ActiveEffect *() const { return ptr; }
};

struct BSTArrayIteratorBase { ~BSTArrayIteratorBase() {} };
struct EffectIterator : BSTArrayIteratorBase {
  EffectSlot *current;
  EffectIterator(EffectSlot *p) : current(p) {}
  EffectIterator(const EffectIterator &rhs) : current(rhs.current) {}
  EffectIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const EffectIterator &rhs) const {
    return current != rhs.current;
  }
  EffectSlot &operator*() const { return *current; }
};
struct EffectArray : BSTArrayHeapAllocator, BSTArrayBase {
  EffectIterator begin() const {
    EffectSlot *p;
    if (!size)
      p = 0;
    else
      p = static_cast<EffectSlot *>(data);
    return EffectIterator(p);
  }
  EffectIterator end() const {
    EffectSlot *p;
    if (!size)
      p = 0;
    else
      p = static_cast<EffectSlot *>(data) + size;
    return EffectIterator(p);
  }
};
struct ActiveEffectList {
  EffectArray DataA;
  unsigned char ucIterating;
};
class ActiveEffect;
class Actor;
class MagicItem;
extern bool FUN_140023870(void * aHandle, void * spSmartPointerOut);
extern float FUN_140078da0(MagicItem const *self, class Actor * apActor);
extern float FUN_140c4eb90(ActiveEffect const *self);
extern void FUN_140c4ede0(ActiveEffect *self, bool abForceNow);

class MagicTarget {
public:
    virtual ~MagicTarget();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual ActiveEffectList *GetActiveEffectList();
};
struct HandleRef {
    virtual ~HandleRef();
    virtual void DeleteThis();
    long uiRefCount;
    void Release() {
        if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff)) DeleteThis();
    }
};
class Actor {
public:
    char form[0x20];
    HandleRef handleRef;
};
struct ActorOwner {
    Actor *ptr;
    ActorOwner() : ptr(0) {}
    ~ActorOwner() { if (ptr) ptr->handleRef.Release(); }
};
class MagicItem;
struct MagicItemMethods {
    void *formMethods[103];
    int (*GetSpellType)(MagicItem *);
};
class MagicItem {
public:
    MagicItemMethods *vtable;
    int GetSpellType() { return vtable->GetSpellType(this); }
};
struct EffectSetting {
    char effectData[0xf4];
    unsigned delivery;
};
struct EffectItem {
    char data[16];
    EffectSetting *pEffectSetting;
};
class ActiveEffect {
public:
    virtual ~ActiveEffect();
    long refCount;
    char controller[0x2c];
    unsigned hCaster;
    char sourceNode[12];
    MagicItem *pSpell;
    EffectItem *pEffect;
    MagicTarget *pTarget;
};
struct EffectOwner {
    ActiveEffect *ptr;
    explicit EffectOwner(ActiveEffect *p) : ptr(p) { _InterlockedIncrement(&ptr->refCount); }
    ~EffectOwner() { if (!_InterlockedDecrement(&ptr->refCount)) delete ptr; }
};
class DispelEffect : public ActiveEffect {
public:
    void Start();
};
extern float DAT_14372dac0;

// src: PC_PDB_2019 0x140c5c180
void DispelEffect::Start()
{
    Actor *caster = 0;
    if (pEffect->pEffectSetting && pEffect->pEffectSetting->delivery == 0) {
        unsigned handle = hCaster;
        ActorOwner spcasterActor;
        FUN_140023870(&handle, &spcasterActor);
        caster = spcasterActor.ptr;
    }
    EffectOwner keepAlive(this);
    ActiveEffectList *list = pTarget->GetActiveEffectList();
    if (list) {
        ++list->ucIterating;
        for (EffectSlot &entry : list->DataA) {
            if (entry && entry != this) {
                MagicItem *item = entry->pSpell;
                if (item->GetSpellType() == 0 || item->GetSpellType() == 13) {
                    float scale = DAT_14372dac0;
                    float cost = FUN_140078da0(item, caster);
                    if (!(cost > FUN_140c4eb90(this) * scale))
                        FUN_140c4ede0(entry, false);
                }
            }
        }
        --list->ucIterating;
    }
}
}   // namespace f4m_140c5c180

// @f4 0x140c5cc80
namespace f4m_140c5cc80 {
// FUN_140c5cc80: 173 bytes.
// Allocates a 0xb8-byte object through the memory manager, constructs it with
// the three given arguments, and returns it.  The allocation runs under the
// engine's 0x5c memory context.

extern __declspec(thread) int DAT_146a8c9c0;

extern MemoryManager DAT_1438cc980;      // MemoryManager singleton
extern uint32_t DAT_1438cce00;           // MemoryManager::FlagsMemoryManager
extern void FUN_141b0f450(MemoryManager* manager, uint32_t* flags);
extern void* FUN_140c5ca40(void* object, void* owner, void* value, void* extra);

// Allocation context scope: stores the previous tag and restores it on exit.
struct AllocationTagScope
{
    int previous;

    AllocationTagScope(int tag)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }

    ~AllocationTagScope()
    {
        DAT_146a8c9c0 = previous;
    }
};

void* FUN_140c5cc80(void* owner, void* value, void* extra)
{
    AllocationTagScope scope(0x5c);

    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    void* memory = DAT_1438cc980.Allocate(0xb8, 0, false);
    if (memory) {
        memory = FUN_140c5ca40(memory, owner, value, extra);
    }

    return memory;
}
}   // namespace f4m_140c5cc80
