// src/f4staging/f4blk_141770000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141772910
namespace f4m_141772910 {
class hkOstream;
class hknpWorld;

struct hkVector4f
{
    float m[4];
};

struct hkcdManifold4
{
    char reserved0[0x10];
    hkVector4f m_normal;
    char reserved1[0x20];
    hkVector4f m_pos0;
    hkVector4f m_pos1;
    hkVector4f m_pos2;
    hkVector4f m_pos3;
};

class hknpContactSolverEvent
{
    void* m_vtable;
public:
    void calculateContactPointPositions(hknpWorld* world, hkcdManifold4* manifold) const;
};

class hknpMotionWeldTOICommand : public hknpContactSolverEvent
{
public:
    unsigned int m_bodyIds[2];
    void printCommand(hknpWorld* world, hkOstream& out) const;
};

extern "C" void FUN_1416dbd90(const hknpMotionWeldTOICommand* self, hknpWorld* world, hkcdManifold4* manifold);
extern "C" hkOstream* FUN_14174d030(hkOstream* stream, const char* text);
extern "C" hkOstream* FUN_14174d150(hkOstream* stream, unsigned int value);
extern "C" hkOstream* FUN_14174d260(hkOstream* stream, const hkVector4f& value);
extern "C" char DAT_142c5aa80;

void hknpMotionWeldTOICommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    hkcdManifold4 manifold;
    FUN_1416dbd90(this, world, &manifold);

    unsigned int id1 = m_bodyIds[1];
    unsigned int id0 = m_bodyIds[0];

    hkOstream* stream = &out;
    stream = FUN_14174d030(stream, "hknpMotionWeldTOICommand bodyIds=");
    stream = FUN_14174d150(stream, id0);
    stream = FUN_14174d030(stream, &DAT_142c5aa80);
    stream = FUN_14174d150(stream, id1);
    stream = FUN_14174d030(stream, " normal=");
    stream = FUN_14174d260(stream, manifold.m_normal);
    stream = FUN_14174d030(stream, " pos0=");
    stream = FUN_14174d260(stream, manifold.m_pos0);
    stream = FUN_14174d030(stream, " pos1=");
    stream = FUN_14174d260(stream, manifold.m_pos1);
    stream = FUN_14174d030(stream, " pos2=");
    stream = FUN_14174d260(stream, manifold.m_pos2);
    stream = FUN_14174d030(stream, " pos3=");
    stream = FUN_14174d260(stream, manifold.m_pos3);
}
}   // namespace f4m_141772910

// @f4 0x141772a20
namespace f4m_141772a20 {
extern uint64_t FUN_14174d030(uint64_t, uint64_t);
extern void FUN_14174d150(uint64_t, uint64_t);

void FUN_141772a20(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = FUN_14174d030((uint64_t)(argument3), (uint64_t)("hknpAddContactConstraintRangeCommand idA="));
  FUN_14174d150((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141772a20
