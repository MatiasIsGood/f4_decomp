// src/f4staging/f4blk_141600000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x141607a50
namespace f4m_141607a50 {
struct Pair
{
    union
    {
        struct
        {
            volatile uint32_t a;
            volatile uint32_t b;
        };
        volatile uint64_t both;
    };
};

struct Object
{
    void* m0;
    volatile int m8;
    uint8_t padc[0x4];
    unsigned char m10;
    uint8_t pad11[0xf];
    unsigned char m20;
    uint8_t pad21[0x7];
    unsigned char m28;
    uint8_t pad29[0xf];
    unsigned char m38;
    uint8_t pad39[0x7];
    unsigned int m40;
    uint8_t pad44[0xc];
    unsigned char m50;
    uint8_t pad51[0x7];
    unsigned char m58;
    uint8_t pad59[0xf];
    unsigned char m68;
    uint8_t pad69[0x7];
    unsigned char m70;
    uint8_t pad71[0xf];
    unsigned char m80;
    uint8_t pad81[0x7];
    unsigned char m88;
    uint8_t pad89[0x3f];
    Pair mc8;
    Pair md0;
    void* md8;
};

extern unsigned char DAT_142dbe950[];
void FUN_141721260(void*, void*, int);
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

void* FUN_141607a50(Object* apArg1)
{
    int zero = 0;
    apArg1->m8 = zero;
    apArg1->m0 = (void*)DAT_142dbe950;
    FUN_141b10fd0((uint8_t*)apArg1 + 0x10);
    FUN_141b10d00((uint8_t*)apArg1 + 0x20);
    FUN_141b10fd0((uint8_t*)apArg1 + 0x28);
    FUN_141b10d00((uint8_t*)apArg1 + 0x38);
    apArg1->m40 = 0x80000000;
    FUN_141b10d00((uint8_t*)apArg1 + 0x50);
    FUN_141b10fd0((uint8_t*)apArg1 + 0x58);
    FUN_141b10d00((uint8_t*)apArg1 + 0x68);
    FUN_141b10fd0((uint8_t*)apArg1 + 0x70);
    FUN_141b10d00((uint8_t*)apArg1 + 0x80);
    FUN_141721260((uint8_t*)apArg1 + 0x88, (uint8_t*)apArg1 + 0xc8, zero);
    apArg1->mc8.a = zero;
    apArg1->mc8.b = zero;
    (void)apArg1->mc8.both;
    apArg1->md0.a = zero;
    apArg1->md0.b = zero;
    (void)apArg1->md0.both;
    apArg1->md8 = 0;
    return apArg1;
}
}   // namespace f4m_141607a50

// @f4 0x141607b30
namespace f4m_141607b30 {
extern unsigned char DAT_142dbe950[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_1404338f0(void*, void*);
void FUN_141721260(void*, void*, int);
void FUN_1417213f0(void*, void*);
void FUN_141609fd0(void*, void*);

struct BSAnimationGraphManager {
    void* vtbl;
    uint32_t refCount;
    uint32_t pad0c;
    uint8_t spBoundChannelA[0x18];
    uint8_t spBumpedChannelA[0x18];
    uint32_t spGraphAFlag;
    void* spGraphAData;
    uint32_t spGraphASize;
    uint32_t pad54;
    uint8_t spSubManagersA[0x18];
    uint8_t EventQueueA[0x18];
    uint8_t VariableCache[0x40];
    union {
        BSSpinLock slUpdateLock;
        volatile uint64_t slUpdateLockBits;
    };
    union {
        BSSpinLock slDependentManagerLock;
        volatile uint64_t slDependentManagerLockBits;
    };
    uint32_t uiActiveGraph;
    uint32_t uiGenerateDepth;
};

BSAnimationGraphManager* FUN_141607b30(BSAnimationGraphManager* p, void* aspAnimGraphA, int aiVariableCacheSize)
{
    p->refCount = 0;
    (&p->vtbl)[0] = (void*)DAT_142dbe950;
    FUN_141b10fd0((uint8_t*)p + 0x10);
    FUN_141b10d00((uint8_t*)p + 0x20);
    FUN_141b10fd0((uint8_t*)p + 0x28);
    FUN_141b10d00((uint8_t*)p + 0x38);
    p->spGraphAFlag = 0x80000000;
    FUN_141b10d00((uint8_t*)p + 0x50);
    FUN_141b10fd0((uint8_t*)p + 0x58);
    FUN_141b10d00((uint8_t*)p + 0x68);
    FUN_141b10fd0((uint8_t*)p + 0x70);
    FUN_141b10d00((uint8_t*)p + 0x80);
    FUN_141721260((uint8_t*)p + 0x88, &p->slUpdateLock, aiVariableCacheSize);
    p->slUpdateLock.owningThread = 0;
    p->slUpdateLock.lockCount = 0;
    p->slUpdateLockBits;
    p->slDependentManagerLock.owningThread = 0;
    p->slDependentManagerLock.lockCount = 0;
    p->slDependentManagerLockBits;
    *(uint64_t*)((uint8_t*)p + 0xd8) = 0;
    FUN_141609fd0(aspAnimGraphA, (uint8_t*)p + 0x40);
    void** slot = (void**)((uint8_t*)p + 0x48);
    void* arr = (void*)slot;
    if ((p->spGraphAFlag & 0x80000000) == 0)
        arr = *slot;
    uint32_t idx = p->uiActiveGraph;
    void* graph = *(void**)((uint8_t*)arr + (uint64_t)idx * 8);
    FUN_1404338f0((uint8_t*)graph + 0x68, p);
    void* elem = (void*)slot;
    if ((p->spGraphAFlag & 0x80000000) == 0)
        elem = *slot;
    FUN_1417213f0((uint8_t*)p + 0x88, (uint8_t*)elem + (uint64_t)p->uiActiveGraph * 8);
    return p;
}
}   // namespace f4m_141607b30

// @f4 0x141607e40
namespace f4m_141607e40 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Obj_1607e40 {
    uint8_t unk00[0x40];
    uint32_t capacity;
    uint32_t unk44;
    void* items[1];
    uint32_t size;
    uint8_t unk54[0xc8 - 0x54];
    BSSpinLock lock;
    uint8_t unkD0[8];
    uint32_t idx;

    void* at(uint32_t i) {
        void** buf = (capacity >> 31) ? items : static_cast<void**>(items[0]);
        return buf[i];
    }
};

extern "C" uint8_t __fastcall FUN_141620dc0(void* item);

uint8_t __fastcall target_141607e40(Obj_1607e40* self) {
    LockGuard guard(&self->lock);
    uint8_t ok = 1;
    if (self->size != 0) {
        if (self->at(self->idx) && FUN_141620dc0(self->at(self->idx))) {
            ok = 1;
        } else {
            ok = 0;
        }
    }
    return ok;
}
}   // namespace f4m_141607e40

// @f4 0x141607ee0
namespace f4m_141607ee0 {
// src: PC_PDB_2019 0x141607ee0 BSAnimationGraphManager::Deactivate (layout from disasm)
struct BShkbAnimationGraph;
bool FUN_1416268c0(BShkbAnimationGraph* g, void* arg);
struct BSAnimationGraphManager {
  char pad0[0x40]; uint32_t smallCap; char pad1[4]; BShkbAnimationGraph** heapData; // 0x40 cap/flags, 0x48 data ptr (inline when flag set)
  uint32_t graphCount; char pad2[0xc8 - 0x54]; BSSpinLock lock; char pad4[0x8]; uint32_t activeIdx;
  bool Deactivate();
};
static inline BShkbAnimationGraph** SmallData(uint32_t cap, BShkbAnimationGraph** const* p) {
  if ((cap >> 31) != 0) return (BShkbAnimationGraph**)p;
  return *p;
}
bool BSAnimationGraphManager::Deactivate()
{
  BSSpinLock* l = &lock;
  l->Lock(0);
  bool result = true;
  if (graphCount != 0) {
    if (SmallData(smallCap, &heapData)[activeIdx] != 0) result = FUN_1416268c0(SmallData(smallCap, &heapData)[activeIdx], 0);
  }
  if (l) l->Unlock();
  return result;
}
}   // namespace f4m_141607ee0
