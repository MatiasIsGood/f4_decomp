// src/f4staging/f4blk_140470000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14047d4a0
namespace f4m_14047d4a0 {
struct Target_14047d4a0
{
    char pad00[0x1a];
    uint8_t type;               // 0x1a
    char pad1b[0x125];
    uint16_t flags;
    bool IsBit4() const { return (flags >> 4) & 1; }
};

void FUN_1403293b0(Target_14047d4a0* target);

struct Owner_14047d4a0
{
    char pad00[0xe0];
    Target_14047d4a0* target;   // 0xe0

    bool FUN_14047d4a0();
};

bool Owner_14047d4a0::FUN_14047d4a0()
{
    Target_14047d4a0* t = target;
    if (t && t->type == 0x1b && t->IsBit4())
    {
        FUN_1403293b0(t);
        return true;
    }
    return false;
}
}   // namespace f4m_14047d4a0

// @f4 0x14047d990
namespace f4m_14047d990 {
extern const float DAT_142c48d60;
struct UnitRangeQuery {
  void *result;
  float minimum;
  float maximum;
  bool accepted;
  bool alternate;
};
extern bool FUN_14047d3b0(void *owner, UnitRangeQuery *query);
// src: reasoned — returns the query's acceptance flag after a successful
// unit-range query.
bool QueryUnitRangeAcceptance(void *owner) {
  bool result = false;
  UnitRangeQuery query = {0, 0.0f, DAT_142c48d60, true, false};
  if (FUN_14047d3b0(owner, &query))
    result = query.accepted;
  return result;
}
}   // namespace f4m_14047d990

// @f4 0x14047dc50
namespace f4m_14047dc50 {
// rewrite: w16 (insights R1880)

// src: PC_PDB_2019 0x14047dc50 (declaration types; members are read and written at byte offsets)

extern float DAT_142c48d60;
bool FUN_14047d3b0(uint8_t*, uint8_t*);
float FUN_140cc1860();

float FUN_14047dc50(uint8_t* self)
{
    uint64_t l38[3];
    float r0;
    float t1;
    bool r2;
    r0 = FUN_140cc1860();
    t1 = DAT_142c48d60;
    *(uint64_t*)((uint8_t*)l38) = (uint64_t)0;
    *(uint8_t*)((uint8_t*)l38 + 0x10) = (uint8_t)0x1; *(uint8_t*)(((uint8_t*)l38 + 0x10) + 1) = (uint8_t)0x0;
    *(float*)((uint8_t*)l38 + 0x8) = 0.0f;
    *(float*)((uint8_t*)l38 + 0xc) = t1;
    r2 = FUN_14047d3b0(self, ((uint8_t*)l38));
    if (((uint8_t)r2 != (uint8_t)0x0)) {
        return *(float*)((uint8_t*)l38 + 0x8);
    } else {
        return r0;
    }
}
}   // namespace f4m_14047dc50

// @f4 0x14047df30
namespace f4m_14047df30 {
class BGSSoundOutput;

namespace TESObjectACTIDefs {
// src: PC_PDB_2019 0x14047df30
struct RadioReceiverData {
    RadioReceiverData() : pOutputOverride(NULL), fFrequency(0.0f), fVolume(1.0f), bActive(true), NoStatic(false) {}

    BGSSoundOutput* pOutputOverride;
    float fFrequency;
    float fVolume;
    bool bActive;
    bool NoStatic;
};
}

// src: PC_PDB_2019 0x14047df30
class TESObjectREFR {
public:
    bool GetCurrentReceiverData(TESObjectACTIDefs::RadioReceiverData& arData) const;
    float GetReceiverVolume();
};

float TESObjectREFR::GetReceiverVolume()
{
    TESObjectACTIDefs::RadioReceiverData data;
    if (GetCurrentReceiverData(data))
        return data.fVolume;
    return 0.0f;
}
}   // namespace f4m_14047df30
