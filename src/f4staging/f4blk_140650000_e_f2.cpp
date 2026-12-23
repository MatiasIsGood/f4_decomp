// src/f4staging/f4blk_140650000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14065e030
namespace f4m_14065e030 {
extern "C" float FUN_140d7a100(void* self);

struct FUN_14065e030_Struct {
    void* unk00;
    float* unk08;
    void** unk10;
};

extern "C" int FUN_14065e030(FUN_14065e030_Struct* self, void* value)
{
    float result = FUN_140d7a100(self->unk00);
    float* threshold = self->unk08;
    if (result < *threshold) {
        *threshold = result;
        void** slot = self->unk10;
        *slot = value;
    }
    return 1;
}
}   // namespace f4m_14065e030

// @f4 0x14065e340
namespace f4m_14065e340 {
struct SearchOrigin;

// Candidate considered by the search.
struct Candidate
{
    uint8_t pad000[0x16c];
    uint32_t flags;  // 0x16c (bit 1: excluded)
    uint32_t type;   // 0x170

    bool IsExcluded() const { return (flags >> 1) & 1; }
};

float FUN_140d7a100(SearchOrigin* origin, Candidate* candidate);

// Running closest-candidate result.
struct ClosestResult
{
    SearchOrigin* origin;  // 0x00
    float* bestDistance;   // 0x08
    Candidate** best;      // 0x10
};

// Visitor that keeps the closest candidate of the wanted type (10 accepts any type).
struct ClosestVisitor
{
    const uint32_t* wantedType;  // 0x00
    ClosestResult* result;       // 0x08

    uint32_t FUN_14065e340(Candidate* candidate);
};

// Considers one candidate; always continues the walk.
uint32_t ClosestVisitor::FUN_14065e340(Candidate* candidate)
{
    if (candidate)
    {
        uint32_t type = *wantedType;
        if ((type == 10 || candidate->type == type) && !candidate->IsExcluded())
        {
            ClosestResult* closest = result;
            float distance = FUN_140d7a100(closest->origin, candidate);
            if (distance < *closest->bestDistance)
            {
                *closest->bestDistance = distance;
                *closest->best = candidate;
            }
        }
    }
    return 1;
}
}   // namespace f4m_14065e340

// @f4 0x14065e3b0
namespace f4m_14065e3b0 {
struct FollowerEntry {
  void *follower;
  float distanceSquared, followDistance;
  float radius;
};

struct FollowerOrder {
  bool operator()(const FollowerEntry &value, const FollowerEntry &pivot) const {
    return value.followDistance == pivot.followDistance
               ? pivot.distanceSquared < value.distanceSquared
               : value.followDistance > pivot.followDistance;
  }
};

struct FollowerEntries {
  void *allocator;
  FollowerEntry *entries;
  FollowerEntry &operator[](unsigned index) const { return entries[index]; }
};

extern void FUN_141b11260(void *left, void *right, void *temporary,
                          unsigned itemSize);

unsigned FUN_14065e3b0(FollowerEntries &array, const FollowerOrder &order,
                       unsigned first, unsigned end) {
  unsigned left = first;
  const FollowerEntry &pivot = array[first];
  FollowerEntry temporary;
  unsigned last = end;
  while (left < last) {
    while (left < last && order(array[last], pivot))
      --last;
    while (left < last && !order(array[left], pivot))
      ++left;
    if (left < last)
      FUN_141b11260(&array[left], &array[last], &temporary,
                    sizeof(temporary));
  }
  FUN_141b11260(&array[first], &array[last], &temporary,
                sizeof(temporary));
  return last;
}
}   // namespace f4m_14065e3b0

// @f4 0x14065e680
namespace f4m_14065e680 {
struct ActorValueInfo;

struct AVStore
{
    uint8_t pad0[0x438];
    void* m_data;
    uint8_t pad440[0x8];
    uint32_t m_count;

    ActorValueInfo** begin()
    {
        return m_count == 0 ? 0 : (ActorValueInfo**)m_data;
    }

    ActorValueInfo** end()
    {
        return m_count == 0 ? 0 : (ActorValueInfo**)m_data + m_count;
    }
};

struct GetMaxFunctor
{
    void* m_actor;
    float* m_max;
    ActorValueInfo** m_result;
};

struct LambdaTmp
{
    void* m0;
    void* m8;
};

extern void* DAT_1458cf080;
extern "C" void* FUN_14006b1f0();
extern "C" void FUN_14065e740(void*, int, void*);
extern "C" float FUN_140d7a100(void*, ActorValueInfo*);

void FUN_14065e680(GetMaxFunctor* arFunctor, int aeType)
{
    if (aeType == 5)
    {
        AVStore* av = (AVStore*)FUN_14006b1f0();
        for (ActorValueInfo* info : *av)
        {
            if (info != 0)
            {
                float value = FUN_140d7a100(arFunctor->m_actor, info);
                if (value < *arFunctor->m_max)
                {
                    *arFunctor->m_max = value;
                    *arFunctor->m_result = info;
                }
            }
        }
        return;
    }

    LambdaTmp tmp;
    tmp.m8 = arFunctor;
    tmp.m0 = (void*)&aeType;
    FUN_14065e740(DAT_1458cf080, 0x62, &tmp);
}
}   // namespace f4m_14065e680
