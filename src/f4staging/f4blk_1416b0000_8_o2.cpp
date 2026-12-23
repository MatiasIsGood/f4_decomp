// src/f4staging/f4blk_1416b0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1416b86b0
namespace f4m_1416b86b0 {
extern uint8_t* DAT_14382a4d0;

struct AllocatorVtable_1416b86b0 {
    void* slot0;
    void* slot1;
    void* slot2;
    void* (*unk18)(void* self, uint32_t* size);
};

struct Object_1416b86b0 {
    AllocatorVtable_1416b86b0* vtable;
};

void FUN_1416b86b0(uint64_t unused, int count, uint8_t** out)
{
    uint32_t size = (uint32_t)(count * 9) << 5;
    Object_1416b86b0* allocator = (Object_1416b86b0*)&DAT_14382a4d0;
    uint8_t* block = (uint8_t*)allocator->vtable->unk18(allocator, &size);

    for (int i = 0; i < count; ++i) {
        out[i] = block;
        block += 0x120;
    }
}
}   // namespace f4m_1416b86b0

// @f4 0x1416b8720
namespace f4m_1416b8720 {
// addr: 0x1416b8720
// src: reasoned; frees contact jacobian injector buffer and clears pointer array

struct InjectorAllocator_1416b8720 {
    virtual void dtor();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern InjectorAllocator_1416b8720 DAT_14382a4d0;

void FUN_1416b8720(void* solver, void** injectors, int numInjectors)
{
    (void)solver;
    InjectorAllocator_1416b8720* alloc = &DAT_14382a4d0;
    alloc->bufFree(injectors[0], numInjectors * 288);
    for (int i = 0; i < numInjectors; ++i) {
        injectors[i] = 0;
    }
}
}   // namespace f4m_1416b8720

// @f4 0x1416b8770
namespace f4m_1416b8770 {
// Stand-ins for the solver's contact types. Only the writer pointer stored at
// the head of an injector is touched by bindInjectors.
struct hknpCsContactJacWriter;

struct hknpCsContactJacInjector
{
	hknpCsContactJacWriter* m_writer;
};

class hknpStreamContactSolver
{
public:
	virtual void bindInjectors(hknpCsContactJacInjector** injectors, hknpCsContactJacWriter** writers, int numInjectors);
};

// src: PC_PDB_2019 0x1416b8770
void hknpStreamContactSolver::bindInjectors(hknpCsContactJacInjector** injectors, hknpCsContactJacWriter** writers, int numInjectors)
{
	for (int i = 0; i < numInjectors; ++i)
	{
		injectors[i]->m_writer = writers[i];
	}
}
}   // namespace f4m_1416b8770

// @f4 0x1416b87a0
namespace f4m_1416b87a0 {
// src: PC_PDB_2019 (hknpStreamContactSolver), 16 bytes
class hknpStreamContactSolver {
public:
    virtual void flushInjectors(void** injectors, int numInjectors);
};

// src: PC_PDB_2019 0x1416b87a0
void hknpStreamContactSolver::flushInjectors(void** injectors, int numInjectors)
{
}
}   // namespace f4m_1416b87a0

// @f4 0x1416b87b0
namespace f4m_1416b87b0 {
class hknpBody;

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
};

struct hknpCsContactJacInjector
{
};

// Injector used by the stream solver: the two motions' centres of mass and orientations.
struct hknpStreamContactJacInjector : public hknpCsContactJacInjector
{
    hkVector4f vectorUnknown00;   // meaning unknown
    hkVector4f centerOfMassA;
    hkVector4f centerOfMassB;
    hkRotationf rotationA;
    hkRotationf rotationB;

    __forceinline void _init(const hknpMotion* motionA, const hknpMotion* motionB)
    {
        centerOfMassA = motionA->m_centerOfMassAndMassFactor;
        centerOfMassB = motionB->m_centerOfMassAndMassFactor;
        hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(motionA->m_orientation, rotationA);
        hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(motionB->m_orientation, rotationB);
    }
};

class hknpContactConstraintSolver
{
};

class hknpStreamContactSolver : public hknpContactConstraintSolver
{
public:
    virtual void initInjector(hknpCsContactJacInjector* injector, const hknpMotion* motionA, const hknpBody* bodyA,
                              const hknpMotion* motionB, const hknpBody* bodyB);
};

// src: PC_PDB_2019 0x1416b87b0
void hknpStreamContactSolver::initInjector(hknpCsContactJacInjector* injector, const hknpMotion* motionA,
                                           const hknpBody* bodyA, const hknpMotion* motionB, const hknpBody* bodyB)
{
    static_cast<hknpStreamContactJacInjector*>(injector)->_init(motionA, motionB);
}
}   // namespace f4m_1416b87b0

// @f4 0x1416b88e0
namespace f4m_1416b88e0 {
// The virtual setter has no observable effect in this build; its body is empty.
void FUN_1416b88e0()
{
}
}   // namespace f4m_1416b88e0

// @f4 0x1416b8d60
namespace f4m_1416b8d60 {
// src: PC_PDB_2019 0x1416b8d60
// hknpStreamContactSolver::initConstants

extern "C" float DAT_14382c7c4;
extern "C" float DAT_14382c7c8;

class hknpStreamContactSolver
{
public:
    virtual void reservedSlot();
    virtual void initConstants(float linearErrorRecoveryVelocity, float exponentialErrorRecoveryVelocity);
};

void hknpStreamContactSolver::initConstants(float linearErrorRecoveryVelocity, float exponentialErrorRecoveryVelocity)
{
    DAT_14382c7c4 = linearErrorRecoveryVelocity;
    DAT_14382c7c8 = -exponentialErrorRecoveryVelocity;
}
}   // namespace f4m_1416b8d60

// @f4 0x1416b8d80
namespace f4m_1416b8d80 {
struct hknpCsContactJacInjector;

class hknpStreamContactSolver
{
public:
    virtual void resetHintUsingSameBodies(hknpCsContactJacInjector* injector);
};

// src: PC_PDB_2019 0x1416b8d80
void hknpStreamContactSolver::resetHintUsingSameBodies(hknpCsContactJacInjector* injector)
{
}
}   // namespace f4m_1416b8d80

// @f4 0x1416b8d90
namespace f4m_1416b8d90 {
struct hknpCsContactJacInjector;

struct ContactSolverVariant
{
    virtual void FUN_1416b8d90(hknpCsContactJacInjector* injector);
};

void ContactSolverVariant::FUN_1416b8d90(hknpCsContactJacInjector*)
{
}
}   // namespace f4m_1416b8d90

// @f4 0x1416b8da0
namespace f4m_1416b8da0 {
namespace hkBlockStreamBase {
class Range {
public:
  void *m_startBlock;
  unsigned short m_startByteLocation, m_startBlockNumElements;
  int m_numElements;
};
class Reader {
public:
  const void *m_currentBlock;
  const void *m_currentByteLocation;
  int m_numElementsToReadInOtherBlocks, m_numElementsToReadInThisBlock;
  void setToRange(const Range *);
};
class Writer {
public:
  void *m_blockStream;
  struct Block {
    char header[32];
    char data[4064];
  } *m_currentBlock;
  int m_currentByteLocation, m_currentBlockNumElems;
  void *m_tlAllocator;
  hkBool m_finalized;
  int m_accessSize;

protected:
  void *allocateAndAccessNewBlock();

public:
  void *reserve(int bytes) {
    return m_currentByteLocation + bytes <= 4064
               ? m_currentBlock->data + m_currentByteLocation
               : allocateAndAccessNewBlock();
  }
};
} // namespace hkBlockStreamBase
class hknpCsContactJacWriter : public hkBlockStreamBase::Writer {};
class __declspec(align(16)) hknpCsContactJacRange
    : public hkBlockStreamBase::Range {
public:
  hknpCsContactJacRange *m_next;
  char m_solverAndState[56];
};
class hknpCsContactJacGrid : public hkArray<hknpCsContactJacRange> {};
struct ContactJacobian {
  int solverData[2];
  int m_bodyId[2];
};
struct hknpBody {
  char m_transformAndFlags[104];
  int m_motionId;
  char m_bodyData[36];
};
struct hknpMotion {
  char m_motionData[62];
  unsigned char m_cellIndex;
  char m_velocity[65];
};
class hknpWorld {
public:
  char m_header[32];
  hknpBody *m_bodies;
  char m_managerState[184];
  hknpMotion *m_motions;
};
class hknpSimulationThreadContext {
public:
  hknpWorld *m_world;
};
extern unsigned char DAT_145b06c90[17][17];
class hknpStreamContactSolver {
public:
  virtual void
  moveCrossGridRanges(hknpSimulationThreadContext *,
                      const hkArrayBase<const hknpCsContactJacRange *> &,
                      hknpCsContactJacWriter *, hknpCsContactJacGrid *,
                      hknpCsContactJacWriter *, hknpCsContactJacGrid *);
};
// src: PC_PDB_2019 0x1416b8da0
void hknpStreamContactSolver::moveCrossGridRanges(
    hknpSimulationThreadContext *tc,
    const hkArrayBase<const hknpCsContactJacRange *> &crossGridJacobianRanges,
    hknpCsContactJacWriter *fixedWriter, hknpCsContactJacGrid *fixedGrid,
    hknpCsContactJacWriter *movingWriter, hknpCsContactJacGrid *movingGrid) {
  for (int i = 0; i < crossGridJacobianRanges.getSize(); ++i) {
    const hknpCsContactJacRange *range = crossGridJacobianRanges[i];
    if (!range->m_numElements)
      continue;
    hkBlockStreamBase::Reader jacReader;
    jacReader.setToRange(range);
    const ContactJacobian *j =
        static_cast<const ContactJacobian *>(jacReader.m_currentByteLocation);
    hknpWorld *world = tc->m_world;
    int a = world->m_motions[world->m_bodies[j->m_bodyId[0]].m_motionId]
                .m_cellIndex;
    int b = world->m_motions[world->m_bodies[j->m_bodyId[1]].m_motionId]
                .m_cellIndex;
    hknpCsContactJacWriter *jacWriter;
    hknpCsContactJacGrid *jacGrid;
    int linkIdx;
    jacWriter = fixedWriter;
    jacGrid = fixedGrid;
    if (a == 255)
      linkIdx = b;
    else if (b == 255)
      linkIdx = a;
    else {
      jacWriter = movingWriter;
      jacGrid = movingGrid;
      unsigned cellA = (unsigned(a) + 1) & 0xff;
      unsigned cellB = (unsigned(b) + 1) & 0xff;
      linkIdx = DAT_145b06c90[cellB][cellA];
    }
    if (range->m_numElements) {
      hknpCsContactJacRange &head = (*jacGrid)[linkIdx];
      if (!head.m_numElements)
        head = *range;
      else {
        hknpCsContactJacRange *copy = static_cast<hknpCsContactJacRange *>(
            jacWriter->reserve(sizeof(*range)));
        *copy = *range;
        if (!head.m_numElements)
          head = *copy;
        else {
          copy->m_next = head.m_next;
          head.m_next = copy;
        }
        jacWriter->m_currentByteLocation += sizeof(*range);
        ++jacWriter->m_currentBlockNumElems;
      }
    }
  }
}
}   // namespace f4m_1416b8da0

// @f4 0x1416b8fc0
namespace f4m_1416b8fc0 {
namespace hkBlockStreamBase {
struct Block {
  char header[32];
  char data[4064];
};
class Writer;
class Range {
public:
  void *m_startBlock;
  unsigned short m_startByteLocation, m_startBlockNumElements;
  int m_numElements;
  void setEndPoint(const Writer *__restrict);
};
class Reader {
public:
  const void *m_currentBlock;
  const void *m_currentByteLocation;
  int m_numElementsToReadInOtherBlocks, m_numElementsToReadInThisBlock;
  void setToRange(const Range *);
};
class Writer {
public:
  struct Stream {
    void *allocator;
    int m_numTotalElements;
  };
  Stream *m_blockStream;
  Block *m_currentBlock;
  int m_currentByteLocation, m_currentBlockNumElems;
  void *m_tlAllocator;
  hkBool m_finalized;
  int m_accessSize;

protected:
  void *allocateAndAccessNewBlock();

public:
  void *reserve(int bytes) {
    return m_currentByteLocation + bytes <= 4064
               ? m_currentBlock->data + m_currentByteLocation
               : allocateAndAccessNewBlock();
  }
};
} // namespace hkBlockStreamBase
class hknpCsContactJacWriter : public hkBlockStreamBase::Writer {
public:
  struct SolveStateInfo {
    int totalBytes, maxNumPoints;
  } m_solveStateInfo;
};
class __declspec(align(16)) hknpCsContactJacRange
    : public hkBlockStreamBase::Range {
public:
  hknpCsContactJacRange *m_next;
  char rangeState[8];
  unsigned char m_solverId;
  char solverPadding[15];
  hkBlockStreamBase::Range m_tempsRange;
  hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
  hknpCsContactJacRange() {
    m_numElements = 0;
    m_next = 0;
    m_solverId = 0;
    m_tempsRange.m_numElements = 0;
    m_solveStateInfo.totalBytes = 0;
    m_solveStateInfo.maxNumPoints = 0;
  }
};
class hknpCsContactJacGrid : public hkArray<hknpCsContactJacRange> {};
struct hknpManifoldCollisionCache {
  char m_solverInfo[40];
  void *m_contactJacobianBlock;
  unsigned short m_contactJacobianOffset;
};
struct ContactJacobian {
  int solverData[2];
  int m_bodyId[2];
  char m_contactData[40];
  hknpManifoldCollisionCache *m_manifoldCache;
};
struct hknpBody {
  char m_transformAndFlags[104];
  int m_motionId;
  char m_bodyData[36];
};
struct hknpMotion {
  char m_motionData[62];
  unsigned char m_cellIndex;
  char m_velocity[65];
};
class hknpWorld {
public:
  char m_header[32];
  hknpBody *m_bodies;
  char m_managerState[184];
  hknpMotion *m_motions;
};
class hknpSimulationThreadContext {
public:
  hknpWorld *m_world;
};
extern unsigned char DAT_145b06c90[17][17];
class hknpCsUint8Reader : public hkBlockStreamBase::Reader {};
struct hknpStreamContactJacobian;

class hknpStreamContactSolver {
public:
  static hknpStreamContactJacobian *
  cloneJacobianIntoStream(const void *, hknpManifoldCollisionCache *,
                          hknpCsUint8Reader *, hknpCsContactJacWriter *,
                          hkBlockStreamBase::Block **);
  virtual void
  copyCrossGridJacobians(hknpSimulationThreadContext *,
                         const hkArrayBase<const hkBlockStreamBase::Range *> &,
                         hknpCsContactJacWriter *, hknpCsContactJacGrid *,
                         hknpCsContactJacWriter *, hknpCsContactJacGrid *);
};
// src: PC_PDB_2019 0x1416b8fc0
void hknpStreamContactSolver::copyCrossGridJacobians(
    hknpSimulationThreadContext *tc,
    const hkArrayBase<const hkBlockStreamBase::Range *>
        &crossGridJacobianRanges,
    hknpCsContactJacWriter *fixedWriter, hknpCsContactJacGrid *fixedGrid,
    hknpCsContactJacWriter *movingWriter, hknpCsContactJacGrid *movingGrid) {
  const int numRanges = crossGridJacobianRanges.getSize();
  for (int i = 0; i < numRanges; ++i) {
    const hkBlockStreamBase::Range *range = crossGridJacobianRanges[i];
    if (!range->m_numElements)
      continue;
    hknpCsUint8Reader jacReader;
    jacReader.setToRange(range);
    const ContactJacobian *jacobian =
        static_cast<const ContactJacobian *>(jacReader.m_currentByteLocation);
    do {
      hknpWorld *world = tc->m_world;
      int a =
          world->m_motions[world->m_bodies[jacobian->m_bodyId[0]].m_motionId]
              .m_cellIndex;
      int b =
          world->m_motions[world->m_bodies[jacobian->m_bodyId[1]].m_motionId]
              .m_cellIndex;
      hknpCsContactJacWriter *jacWriter;
      hknpCsContactJacGrid *jacGrid;
      int linkIdx;
      jacWriter = fixedWriter;
      jacGrid = fixedGrid;
      if (a == 255)
        linkIdx = b;
      else if (b == 255)
        linkIdx = a;
      else {
        jacWriter = movingWriter;
        jacGrid = movingGrid;
        unsigned cellA = (unsigned(a) + 1) & 0xff;
        unsigned cellB = (unsigned(b) + 1) & 0xff;
        linkIdx = DAT_145b06c90[cellB][cellA];
      }
      hknpCsContactJacRange rangeCopy;
      hkBlockStreamBase::Block *currentBlock = jacWriter->m_currentBlock;
      unsigned short startByteLocation =
          (unsigned short)jacWriter->m_currentByteLocation;
      unsigned short startBlockNumElements =
          (unsigned short)jacWriter->m_currentBlockNumElems;
      int numElements = -(jacWriter->m_blockStream->m_numTotalElements +
                          jacWriter->m_currentBlockNumElems);
      rangeCopy.m_startBlock = currentBlock;
      rangeCopy.m_startByteLocation = startByteLocation;
      rangeCopy.m_startBlockNumElements = startBlockNumElements;
      rangeCopy.m_numElements = numElements;
      (&jacWriter->m_solveStateInfo.totalBytes)[0] = 0;
      (&jacWriter->m_solveStateInfo.maxNumPoints)[0] = 0;
      hknpManifoldCollisionCache *manifoldCache = jacobian->m_manifoldCache;
      hkBlockStreamBase::Block *jacobianBlock;
      hknpStreamContactJacobian *dest = cloneJacobianIntoStream(
          jacobian, manifoldCache, &jacReader, jacWriter, &jacobianBlock);
      if (manifoldCache) {
        hkBlockStreamBase::Block *block = jacWriter->m_currentBlock;
        manifoldCache->m_contactJacobianBlock = block;
        manifoldCache->m_contactJacobianOffset =
            static_cast<unsigned short>((char *)dest - (char *)block);
      }
      rangeCopy.setEndPoint(jacWriter);
      rangeCopy.m_solveStateInfo = jacWriter->m_solveStateInfo;
      if (rangeCopy.m_numElements) {

        hknpCsContactJacRange &head = (*jacGrid)[linkIdx];
        if (!head.m_numElements)
          head = rangeCopy;
        else {
          hknpCsContactJacRange *copy = static_cast<hknpCsContactJacRange *>(
              jacWriter->reserve(sizeof(rangeCopy)));
          *copy = rangeCopy;
          if (!head.m_numElements)
            head = *copy;
          else {
            copy->m_next = head.m_next;
            head.m_next = copy;
          }
          jacWriter->m_currentByteLocation += sizeof(rangeCopy);
          ++jacWriter->m_currentBlockNumElems;
        }
      }
      jacobian =
          static_cast<const ContactJacobian *>(jacReader.m_currentByteLocation);
    } while (jacobian);
  }
}
}   // namespace f4m_1416b8fc0
