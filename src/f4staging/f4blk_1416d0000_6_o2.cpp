// src/f4staging/f4blk_1416d0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1416d6360
namespace f4m_1416d6360 {
class hknpCsUint8Reader;
extern const void *FUN_14175e5b0(hknpCsUint8Reader *);
class hknpCsUint8Reader {
public:
  const void *m_currentBlock;
  const char *m_currentByteLocation;
  int m_numElementsToReadInOtherBlocks;
  int m_numElementsToReadInThisBlock;
  void advance(int size) {
    if (--m_numElementsToReadInThisBlock > 0)
      m_currentByteLocation += size;
    else
      FUN_14175e5b0(this);
  }
};
struct hknpStreamContactJacobian {
  unsigned char flags, solverFlags, numContactPoints, frictionType,
      modifierFlags;
  unsigned char bodyFlags, surfaceFlags, quality;
  unsigned bodyA, bodyB, motionA, motionB;
  float friction;
  unsigned material;
  __m128 normal;
  unsigned manifoldId;
  unsigned short indexA, indexB;
  const void *cache;
  void copyFrom(const hknpStreamContactJacobian &s) {
    flags = s.flags;
    solverFlags = s.solverFlags;
    numContactPoints = s.numContactPoints;
    frictionType = s.frictionType;
    modifierFlags = s.modifierFlags;
    bodyFlags = s.bodyFlags;
    surfaceFlags = s.surfaceFlags;
    quality = s.quality;
    bodyA = s.bodyA;
    bodyB = s.bodyB;
    motionA = s.motionA;
    motionB = s.motionB;
    friction = s.friction;
    material = s.material;
    normal = s.normal;
    manifoldId = s.manifoldId;
    indexA = s.indexA;
    indexB = s.indexB;
    cache = s.cache;
  }
  int modifierSize() const {
    unsigned char f = modifierFlags;
    if (!f)
      return 0;
    const int firstVectorBytes = int((size_t(f) << 4) & 16);
    const int secondVectorBytes = int((size_t(f) << 3) & 16);
    return 16 + ((f & 28) ? 16 : 0) + firstVectorBytes + secondVectorBytes;
  }
};
extern const int DAT_142dc0c58[];
namespace StreamContactSolver {
struct Stats;
// src: PC_PDB_2019 0x1416d6360
void skipContact(hknpCsUint8Reader &reader,
                 const hknpStreamContactJacobian *jac, Stats &) {
  const bool contiguous = !(jac->flags & 2);
  hknpStreamContactJacobian local;
  if (!contiguous) {
    local.copyFrom(*jac);
    reader.advance(sizeof(local));
  }
  const hknpStreamContactJacobian *header = contiguous ? jac : &local;
  for (int i = 0; i < jac->numContactPoints; ++i)
    if (!contiguous)
      reader.advance(32);
  if (header->frictionType && !contiguous)
    reader.advance(144);
  if (!contiguous) {
    if (header->modifierFlags)
      reader.advance(header->modifierSize());
  } else {
    int modifierSize = 0;
    int frictionSize = DAT_142dc0c58[header->frictionType];
    modifierSize = header->modifierSize();
    reader.advance((header->numContactPoints + 2) * 32 + frictionSize +
                   modifierSize);
  }
}
} // namespace StreamContactSolver
}   // namespace f4m_1416d6360
