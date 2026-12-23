// src/f4staging/f4blk_141080000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141085040
namespace f4m_141085040 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern float DAT_143723588;

class Actor;

class CombatGroup
{
public:

    float GetTargetStealthPoints(Actor* target) const;
};

struct CombatManager
{
    uint8_t unknown000[0x10];
    CombatGroup** groups;
    uint8_t unknown018[0x2];
    uint16_t groupCount;
};

float FUN_141085040(CombatManager* object, Actor* target)
{
    float result = DAT_143723588;
    for (uint32_t index = 0; index < object->groupCount; ++index)
    {
        CombatGroup* group = object->groups[index];
        if (group != nullptr)
        {
            float points = group->GetTargetStealthPoints(target);
            if (result >= points)
                result = points;
        }
    }
    return result;
}
}   // namespace f4m_141085040

// @f4 0x1410850c0
namespace f4m_1410850c0 {
void FUN_140d95240(uint64_t, uint64_t);
void FUN_140f59dd0(uint64_t, uint64_t);
void FUN_141085af0(uint64_t, uint64_t);

void FUN_1410850c0(uint64_t argument1,int64_t argument2,int64_t argument3)



{

  int64_t value1;

  int64_t value2;

  

  if (argument2 != argument3) {

    value1 = *(int64_t *)(argument2 + 0x300);

    value2 = *(int64_t *)(value1 + 0x20);

    if ((value2 == 0) || (*(char *)(value2 + 0x24) != '\x18')) {

      FUN_140d95240((uint64_t)(argument2),(uint64_t)(argument3));

      value2 = *(int64_t *)(value1 + 0x20);

    }

    if ((value2 != 0) && (*(char *)(value2 + 0x24) == '\x18')) {

      FUN_140f59dd0((uint64_t)(value2),(uint64_t)(argument3));

    }

    FUN_141085af0((uint64_t)(argument1),(uint64_t)(argument2));

  }

  return;

}
}   // namespace f4m_1410850c0

// @f4 0x141085320
namespace f4m_141085320 {
typedef uint64_t code_t(...);

struct PairHolder
{
  int64_t found;
  int64_t copy;
};

uint64_t FUN_140023740(uint32_t*, int64_t*);
uint8_t FUN_141085150(uint64_t, int64_t, int64_t *a3);

static inline int64_t GetSmartPointer(uint32_t handle)
{
  PairHolder holder;
  holder.found = 0;
  FUN_140023740(&handle, &holder.found);
  int64_t sptarget = holder.found;
  holder.copy = sptarget;
  return sptarget;
}

bool FUN_141085320(uint64_t a1, uint64_t a2, int64_t *a3)
{
  uint32_t u3;
  int64_t l4;
  char c5;
  int64_t l6;
  int64_t l7;
  uint32_t u8;

  l6 = (**(code_t **)(*a3 + 0x790))(a3);
  if (l6 == 0) {
    return 0;
  }
  u3 = *(uint32_t *)(l6 + 0x18);
  u8 = 0;
  if (u3 != 0) {
    l7 = 0;
    do {
      l4 = GetSmartPointer(*(uint32_t *)(l7 + *(int64_t *)(l6 + 8)));
      c5 = FUN_141085150(a1, a2, (int64_t *)(l4));
      if (c5 != '\0') {
        if (l4 != 0) {
          int64_t *sub90 = (int64_t *)(l4 + 0x20);
          if ((_InterlockedDecrement((long *)(sub90 + 1)) & 0x3ff) == 0) {
            (**(code_t **)(*sub90 + 8))(sub90);
          }
        }
        return 1;
      }
      if (l4 != 0) {
        int64_t *sub91 = (int64_t *)(l4 + 0x20);
        if ((_InterlockedDecrement((long *)(sub91 + 1)) & 0x3ff) == 0) {
          (**(code_t **)(*sub91 + 8))(sub91);
        }
      }
      u8 = u8 + 1;
      l7 = l7 + 0xd0;
    } while (u8 < u3);
  }
  return 0;
}
}   // namespace f4m_141085320

// @f4 0x141085440
namespace f4m_141085440 {
// src: PC_PDB_2019 0x141085440

class Actor;
class HandleManager;
struct TargetArray;

template <int A, int B> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : bits(other.bits) {}
    unsigned int bits;
};

template <class T, class H> class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
    H handle;
};

struct HandleRefObject {
    void** vptr;
    volatile long refCount;
};

class Actor {
public:
    virtual void unusedSlot000() = 0;
    virtual void unusedSlot001() = 0;
    virtual void unusedSlot002() = 0;
    virtual void unusedSlot003() = 0;
    virtual void unusedSlot004() = 0;
    virtual void unusedSlot005() = 0;
    virtual void unusedSlot006() = 0;
    virtual void unusedSlot007() = 0;
    virtual void unusedSlot008() = 0;
    virtual void unusedSlot009() = 0;
    virtual void unusedSlot010() = 0;
    virtual void unusedSlot011() = 0;
    virtual void unusedSlot012() = 0;
    virtual void unusedSlot013() = 0;
    virtual void unusedSlot014() = 0;
    virtual void unusedSlot015() = 0;
    virtual void unusedSlot016() = 0;
    virtual void unusedSlot017() = 0;
    virtual void unusedSlot018() = 0;
    virtual void unusedSlot019() = 0;
    virtual void unusedSlot020() = 0;
    virtual void unusedSlot021() = 0;
    virtual void unusedSlot022() = 0;
    virtual void unusedSlot023() = 0;
    virtual void unusedSlot024() = 0;
    virtual void unusedSlot025() = 0;
    virtual void unusedSlot026() = 0;
    virtual void unusedSlot027() = 0;
    virtual void unusedSlot028() = 0;
    virtual void unusedSlot029() = 0;
    virtual void unusedSlot030() = 0;
    virtual void unusedSlot031() = 0;
    virtual void unusedSlot032() = 0;
    virtual void unusedSlot033() = 0;
    virtual void unusedSlot034() = 0;
    virtual void unusedSlot035() = 0;
    virtual void unusedSlot036() = 0;
    virtual void unusedSlot037() = 0;
    virtual void unusedSlot038() = 0;
    virtual void unusedSlot039() = 0;
    virtual void unusedSlot040() = 0;
    virtual void unusedSlot041() = 0;
    virtual void unusedSlot042() = 0;
    virtual void unusedSlot043() = 0;
    virtual void unusedSlot044() = 0;
    virtual void unusedSlot045() = 0;
    virtual void unusedSlot046() = 0;
    virtual void unusedSlot047() = 0;
    virtual void unusedSlot048() = 0;
    virtual void unusedSlot049() = 0;
    virtual void unusedSlot050() = 0;
    virtual void unusedSlot051() = 0;
    virtual void unusedSlot052() = 0;
    virtual void unusedSlot053() = 0;
    virtual void unusedSlot054() = 0;
    virtual void unusedSlot055() = 0;
    virtual void unusedSlot056() = 0;
    virtual void unusedSlot057() = 0;
    virtual void unusedSlot058() = 0;
    virtual void unusedSlot059() = 0;
    virtual void unusedSlot060() = 0;
    virtual void unusedSlot061() = 0;
    virtual void unusedSlot062() = 0;
    virtual void unusedSlot063() = 0;
    virtual void unusedSlot064() = 0;
    virtual void unusedSlot065() = 0;
    virtual void unusedSlot066() = 0;
    virtual void unusedSlot067() = 0;
    virtual void unusedSlot068() = 0;
    virtual void unusedSlot069() = 0;
    virtual void unusedSlot070() = 0;
    virtual void unusedSlot071() = 0;
    virtual void unusedSlot072() = 0;
    virtual void unusedSlot073() = 0;
    virtual void unusedSlot074() = 0;
    virtual void unusedSlot075() = 0;
    virtual void unusedSlot076() = 0;
    virtual void unusedSlot077() = 0;
    virtual void unusedSlot078() = 0;
    virtual void unusedSlot079() = 0;
    virtual void unusedSlot080() = 0;
    virtual void unusedSlot081() = 0;
    virtual void unusedSlot082() = 0;
    virtual void unusedSlot083() = 0;
    virtual void unusedSlot084() = 0;
    virtual void unusedSlot085() = 0;
    virtual void unusedSlot086() = 0;
    virtual void unusedSlot087() = 0;
    virtual void unusedSlot088() = 0;
    virtual void unusedSlot089() = 0;
    virtual void unusedSlot090() = 0;
    virtual void unusedSlot091() = 0;
    virtual void unusedSlot092() = 0;
    virtual void unusedSlot093() = 0;
    virtual void unusedSlot094() = 0;
    virtual void unusedSlot095() = 0;
    virtual void unusedSlot096() = 0;
    virtual void unusedSlot097() = 0;
    virtual void unusedSlot098() = 0;
    virtual void unusedSlot099() = 0;
    virtual void unusedSlot100() = 0;
    virtual void unusedSlot101() = 0;
    virtual void unusedSlot102() = 0;
    virtual void unusedSlot103() = 0;
    virtual void unusedSlot104() = 0;
    virtual void unusedSlot105() = 0;
    virtual void unusedSlot106() = 0;
    virtual void unusedSlot107() = 0;
    virtual void unusedSlot108() = 0;
    virtual void unusedSlot109() = 0;
    virtual void unusedSlot110() = 0;
    virtual void unusedSlot111() = 0;
    virtual void unusedSlot112() = 0;
    virtual void unusedSlot113() = 0;
    virtual void unusedSlot114() = 0;
    virtual void unusedSlot115() = 0;
    virtual void unusedSlot116() = 0;
    virtual void unusedSlot117() = 0;
    virtual void unusedSlot118() = 0;
    virtual void unusedSlot119() = 0;
    virtual void unusedSlot120() = 0;
    virtual void unusedSlot121() = 0;
    virtual void unusedSlot122() = 0;
    virtual void unusedSlot123() = 0;
    virtual void unusedSlot124() = 0;
    virtual void unusedSlot125() = 0;
    virtual void unusedSlot126() = 0;
    virtual void unusedSlot127() = 0;
    virtual void unusedSlot128() = 0;
    virtual void unusedSlot129() = 0;
    virtual void unusedSlot130() = 0;
    virtual void unusedSlot131() = 0;
    virtual void unusedSlot132() = 0;
    virtual void unusedSlot133() = 0;
    virtual void unusedSlot134() = 0;
    virtual void unusedSlot135() = 0;
    virtual void unusedSlot136() = 0;
    virtual void unusedSlot137() = 0;
    virtual void unusedSlot138() = 0;
    virtual void unusedSlot139() = 0;
    virtual void unusedSlot140() = 0;
    virtual void unusedSlot141() = 0;
    virtual void unusedSlot142() = 0;
    virtual void unusedSlot143() = 0;
    virtual void unusedSlot144() = 0;
    virtual void unusedSlot145() = 0;
    virtual void unusedSlot146() = 0;
    virtual void unusedSlot147() = 0;
    virtual void unusedSlot148() = 0;
    virtual void unusedSlot149() = 0;
    virtual void unusedSlot150() = 0;
    virtual void unusedSlot151() = 0;
    virtual void unusedSlot152() = 0;
    virtual void unusedSlot153() = 0;
    virtual void unusedSlot154() = 0;
    virtual void unusedSlot155() = 0;
    virtual void unusedSlot156() = 0;
    virtual void unusedSlot157() = 0;
    virtual void unusedSlot158() = 0;
    virtual void unusedSlot159() = 0;
    virtual void unusedSlot160() = 0;
    virtual void unusedSlot161() = 0;
    virtual void unusedSlot162() = 0;
    virtual void unusedSlot163() = 0;
    virtual void unusedSlot164() = 0;
    virtual void unusedSlot165() = 0;
    virtual void unusedSlot166() = 0;
    virtual void unusedSlot167() = 0;
    virtual void unusedSlot168() = 0;
    virtual void unusedSlot169() = 0;
    virtual void unusedSlot170() = 0;
    virtual void unusedSlot171() = 0;
    virtual void unusedSlot172() = 0;
    virtual void unusedSlot173() = 0;
    virtual void unusedSlot174() = 0;
    virtual void unusedSlot175() = 0;
    virtual void unusedSlot176() = 0;
    virtual void unusedSlot177() = 0;
    virtual void unusedSlot178() = 0;
    virtual void unusedSlot179() = 0;
    virtual void unusedSlot180() = 0;
    virtual void unusedSlot181() = 0;
    virtual void unusedSlot182() = 0;
    virtual void unusedSlot183() = 0;
    virtual void unusedSlot184() = 0;
    virtual void unusedSlot185() = 0;
    virtual void unusedSlot186() = 0;
    virtual void unusedSlot187() = 0;
    virtual void unusedSlot188() = 0;
    virtual void unusedSlot189() = 0;
    virtual void unusedSlot190() = 0;
    virtual void unusedSlot191() = 0;
    virtual void unusedSlot192() = 0;
    virtual void unusedSlot193() = 0;
    virtual void unusedSlot194() = 0;
    virtual void unusedSlot195() = 0;
    virtual void unusedSlot196() = 0;
    virtual void unusedSlot197() = 0;
    virtual void unusedSlot198() = 0;
    virtual void unusedSlot199() = 0;
    virtual void unusedSlot200() = 0;
    virtual void unusedSlot201() = 0;
    virtual void unusedSlot202() = 0;
    virtual void unusedSlot203() = 0;
    virtual void unusedSlot204() = 0;
    virtual void unusedSlot205() = 0;
    virtual void unusedSlot206() = 0;
    virtual void unusedSlot207() = 0;
    virtual void unusedSlot208() = 0;
    virtual void unusedSlot209() = 0;
    virtual void unusedSlot210() = 0;
    virtual void unusedSlot211() = 0;
    virtual void unusedSlot212() = 0;
    virtual void unusedSlot213() = 0;
    virtual void unusedSlot214() = 0;
    virtual void unusedSlot215() = 0;
    virtual void unusedSlot216() = 0;
    virtual void unusedSlot217() = 0;
    virtual void unusedSlot218() = 0;
    virtual void unusedSlot219() = 0;
    virtual void unusedSlot220() = 0;
    virtual void unusedSlot221() = 0;
    virtual void unusedSlot222() = 0;
    virtual void unusedSlot223() = 0;
    virtual void unusedSlot224() = 0;
    virtual void unusedSlot225() = 0;
    virtual void unusedSlot226() = 0;
    virtual void unusedSlot227() = 0;
    virtual void unusedSlot228() = 0;
    virtual void unusedSlot229() = 0;
    virtual void unusedSlot230() = 0;
    virtual void unusedSlot231() = 0;
    virtual void unusedSlot232() = 0;
    virtual void unusedSlot233() = 0;
    virtual void unusedSlot234() = 0;
    virtual void unusedSlot235() = 0;
    virtual void unusedSlot236() = 0;
    virtual void unusedSlot237() = 0;
    virtual void unusedSlot238() = 0;
    virtual void unusedSlot239() = 0;
    virtual void unusedSlot240() = 0;
    virtual void unusedSlot241() = 0;
    virtual TargetArray* GetHostileTargets() = 0;
    char padToHandleRef[0x18];
    HandleRefObject ref;
    bool GetHostileToActor(Actor* other);
};

template <class T> class NiPointer {
public:
    NiPointer() : ptr(0)  {}
    T* ptr;
    T* mirror;
};

inline void ReleaseActor(Actor* pTarget)
{
    HandleRefObject* ref = &pTarget->ref;
    const long previous = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
    if ((previous & 0x3ff) == 0)
        ((void (*)(HandleRefObject*))ref->vptr[1])(ref);
}

template <class T, class M> class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

struct TargetEntry {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > handle;
    char pad[0xd0 - 4];
};

struct TargetArray {
    char pad0[8];
    TargetEntry* entries;
    char pad1[8];
    uint32_t count;
};

class CombatManager {
public:
    bool GetHostileToActorsTargets(Actor* apActor, Actor* apAttacker);
};

bool CombatManager::GetHostileToActorsTargets(Actor* apActor, Actor* apAttacker)
{
    TargetArray* targets = apAttacker->GetHostileTargets();
    if (!targets || !apActor)
        return false;

    const uint32_t count = targets->count;
    uint32_t i = 0;
    Actor* pTarget = 0;
    uintptr_t offset;
    if (count) {
        offset = 0;
        do {
            BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > handle = *(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*)((char*)targets->entries + offset);
            NiPointer<Actor> sptarget;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, sptarget);
            pTarget = sptarget.ptr;
            sptarget.mirror = pTarget;
            if (pTarget) {
                if (apActor->GetHostileToActor(pTarget)) {
                    ReleaseActor(pTarget);
                    return true;
                }
                ReleaseActor(pTarget);
            }
            ++i;
            offset += 0xd0;
        } while (i < count);
    }
    return false;
}
}   // namespace f4m_141085440

// @f4 0x141085560
namespace f4m_141085560 {
void FUN_141085d30(void*, void*, void*);

void FUN_141085560(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141085d30(apArg1, apArg3, apArg2);
}
}   // namespace f4m_141085560

// @f4 0x141085580
namespace f4m_141085580 {
void FUN_141085eb0(void*, void*, void*);

void FUN_141085580(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141085eb0(apArg1, apArg3, apArg2);
}
}   // namespace f4m_141085580

// @f4 0x1410855a0
namespace f4m_1410855a0 {
extern void FUN_141085af0(void* object, void* value);

struct CountedDispatcher {
    uint64_t field_0x00;
    uint64_t field_0x08;
    uint64_t field_0x10;
    uint64_t field_0x18;
    uint64_t field_0x20;
    uint64_t field_0x28;
    uint64_t field_0x30;
    uint64_t field_0x38;
    uint64_t field_0x40;
    uint64_t field_0x48;
    uint32_t field_0x50;
    uint32_t callCount;
};

// Forwards the value to the dispatch helper, then counts the call on the object.
void FUN_1410855a0(CountedDispatcher* dispatcher, void* context, void* value)
{
    FUN_141085af0(dispatcher, value);
    ++dispatcher->callCount;
}
}   // namespace f4m_1410855a0

// @f4 0x1410855c0
namespace f4m_1410855c0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
};
void FUN_1410855c0(UnknownRecord* record)
{
    --record->unk54;
}
}   // namespace f4m_1410855c0
