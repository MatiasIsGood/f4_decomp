// src/f4staging/f4blk_141000000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x14100d3b0
namespace f4m_14100d3b0 {
extern const float DAT_1437201b0;
extern const float DAT_142c49180;

float FUN_14100d3b0(float value)
{
    return (DAT_142c49180 * DAT_1437201b0) + value;
}
}   // namespace f4m_14100d3b0

// @f4 0x14100d770
namespace f4m_14100d770 {
// FUN_14100d770: 480 bytes.
// Real name (PC_PDB_2019): CombatCoverUtilities::GetCoverHeight
// Declaration: static void CombatCoverUtilities::GetCoverHeight(CombatCoverEdge const& arCoverEdge, float afStartOffset, float afEndOffset, unsigned char& arucMinHeight, unsigned char& arucMaxHeight)
// Decorated: ?GetCoverHeight@CombatCoverUtilities@@SAXAEBVCombatCoverEdge@@MMAEAE1@Z
// Locals: spnavmesh
// Original source file: Game/AI/Combat/CombatCoverUtilities.cpp
// Tag it: // src: PC_PDB_2019 0x14100d770   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x14100d770` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


// src: PC_PDB_2019 0x14100d770 (name, declaration, CombatCoverEdge layout)

extern float DAT_14302fb00;      // 1/65535

class BSNavmeshCoverEdge
{
public:
    unsigned short usEdge;      // 0x0
    unsigned short usHeight;    // 0x2 (fraction of 65535)
    unsigned int uiFlags;       // 0x4

    float GetHeight() const { return usHeight * DAT_14302fb00; }
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    volatile long iRefCount;    // 0x8

    const BSNavmeshCoverEdge& QCoverEdge(unsigned short ausIndex) const throw();
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
        {
            delete pOld;
        }
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

class BSNavmeshInfo
{
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh) const throw();
};

class BSNavmeshEdgeHandle
{
public:
    BSNavmeshInfo* pNavmeshInfo;    // 0x0
    char _pad8[0x10];
};

class CombatCoverEdge
{
public:
    BSNavmeshEdgeHandle hEdge;          // 0x0
    NiPoint3 VertexArray[2];            // 0x18
    NiPoint3 Normal;                    // 0x30
    NiPoint3 EdgeVector;                // 0x3c
    float fLength;                      // 0x48
    unsigned int uiCoverKey;            // 0x4c
    unsigned short usCoverEdgeIndexArray[2]; // 0x50
};

class CombatCoverUtilities
{
public:
    static void GetCoverHeight(const CombatCoverEdge& arCoverEdge, float afStartOffset, float afEndOffset, unsigned char& arucMinHeight, unsigned char& arucMaxHeight);
};

extern unsigned int DAT_1438a55e8;      // cover-edge flags mask
extern unsigned char DAT_1438a55c8;     // cover-edge height mask

template <class T> inline T Min(T a, T b) { return a < b ? a : b; }
template <class T> inline T Max(T a, T b) { return a > b ? a : b; }

void CombatCoverUtilities::GetCoverHeight(const CombatCoverEdge& arCoverEdge, float afStartOffset, float afEndOffset, unsigned char& arucMinHeight, unsigned char& arucMaxHeight)
{
    arucMinHeight = 0;
    arucMaxHeight = 0;
    float fScale = 1.0f / arCoverEdge.fLength;
    float fStart = fScale * afStartOffset;
    if (!(fStart > 0.0f))
    {
        fStart = 0.0f;
    }
    float fEnd = fScale * afEndOffset;
    if (fEnd >= 1.0f)
    {
        fEnd = 1.0f;
    }
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spnavmesh;
    if (arCoverEdge.hEdge.pNavmeshInfo && arCoverEdge.hEdge.pNavmeshInfo->GetNavMesh(spnavmesh))
    {
        unsigned short usStart = arCoverEdge.usCoverEdgeIndexArray[0];
        while ((spnavmesh->QCoverEdge(usStart).uiFlags & DAT_1438a55e8) && !(spnavmesh->QCoverEdge(usStart).GetHeight() >= fStart))
        {
            ++usStart;
        }
        unsigned short usEnd = usStart;
        while ((spnavmesh->QCoverEdge(usEnd).uiFlags & DAT_1438a55e8) && !(spnavmesh->QCoverEdge(usEnd).GetHeight() >= fEnd))
        {
            ++usEnd;
        }
        arucMinHeight = 0xFF;
        for (unsigned short i = usStart; i <= usEnd; ++i)
        {
            unsigned char ucHeight = *(const unsigned char*)&spnavmesh->QCoverEdge(i).uiFlags & DAT_1438a55c8;
            arucMinHeight = Min(arucMinHeight, ucHeight);
            arucMaxHeight = Max(arucMaxHeight, ucHeight);
        }
    }
}
}   // namespace f4m_14100d770

// @f4 0x14100da70
namespace f4m_14100da70 {
extern "C" uint32_t DAT_145ad74fc;
extern "C" uint32_t DAT_145ad74f8;

extern "C" void FUN_14100da70(uint8_t* self, uint8_t value, uint8_t flag)
{
    uint32_t state = DAT_145ad74fc;
    if ((state & 1) == 0) {
        DAT_145ad74fc = state | 1;
        DAT_145ad74f8 = 0;
        state = 0;
    } else {
        state = DAT_145ad74f8;
    }
    uint8_t* p = self + state;
    *p &= 0xFC;
    uint8_t bits = (flag != 0) ? 2 : 0;
    *p |= bits | value;
}
}   // namespace f4m_14100da70

// @f4 0x14100dab0
namespace f4m_14100dab0 {
extern "C" uint32_t DAT_145ad7504;
extern "C" uint32_t DAT_145ad7500;

extern "C" uint32_t FUN_14100dab0(float value)
{
    uint32_t flags = DAT_145ad7504;
    if ((flags & 1) == 0) {
        DAT_145ad7504 = flags | 1;
        DAT_145ad7500 = 0;
    }
    uint32_t index = DAT_145ad7500;
    uint8_t byte = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(&value) + index);
    return byte & 1;
}
}   // namespace f4m_14100dab0

// @f4 0x14100daf0
namespace f4m_14100daf0 {
extern "C" uint32_t DAT_145ad750c;
extern "C" uint32_t DAT_145ad7508;

extern "C" uint32_t FUN_14100daf0(float value)
{
    uint32_t flags = DAT_145ad750c;
    if ((flags & 1) == 0) {
        DAT_145ad750c = flags | 1;
        DAT_145ad7508 = 0;
    }
    uint32_t index = DAT_145ad7508;
    uint8_t byte = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(&value) + index);
    return (byte >> 1) & 1;
}
}   // namespace f4m_14100daf0

// @f4 0x14100ded0
namespace f4m_14100ded0 {
struct CoverPoint {
  float x, y, z;
  CoverPoint &operator=(const CoverPoint &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
};
struct CoverFrame {
  char basis[0x18];
  CoverPoint origin;
  char axes[0x18];
  CoverPoint direction;
  CoverPoint at(float t) const {
    CoverPoint p = {origin.x + direction.x * t, origin.y + direction.y * t,
                    origin.z + direction.z * t};
    return p;
  }
};
struct CoverSample {
  char header[0x10];
  CoverFrame frame;
  char bounds[0x16];
  unsigned char edges;
  float low, high;
  char span[8];
  CoverPoint first, second;
  char surface[0x10];
  unsigned kind, flags;
  float firstDistance, secondDistance;
  bool isEdge() const {
    switch (kind) {
    case 2:
    case 3:
    case 4:
    case 5:
      return true;
    default:
      return false;
    }
  }
};
inline bool usesEndpoints(int value) {
  switch (value) {
  case 2:
  case 3:
    return true;
  default:
    return false;
  }
}
struct CoverRequest {
  unsigned char kind;
  bool enabled, reverse;
};
struct CoverProvider;
struct CoverQuery {
  virtual void query0();
  virtual void query1();
  virtual void query2();
  virtual void query3();
  virtual void query4();
  virtual void query5();
  virtual void query6();
  virtual bool accepts(CoverRequest &, const CoverPoint &);
  char state[0x2c];
  unsigned flags;
};
struct CoverProvider {
  char state[0x22];
  bool enabled;
};
struct CombatContext {
  char state[0x48];
  CoverProvider *provider;
  char environment[0x60];
  CoverQuery *query;
};
struct CombatActor {
  char state[0x134];
  unsigned flags;
  char process[0x1f0];
  CombatContext *context;
};
struct CoverGeometry;
extern CoverGeometry *FUN_14108d7a0(CoverProvider *);
extern float FUN_141008730(const CoverFrame &, const CoverPoint &,
                           CoverGeometry *);
extern float FUN_1410110b0(CombatActor *);
extern void FUN_14100e1d0(CombatActor *, CoverSample *, CoverRequest &,
                          CoverGeometry *, float &, float &, CoverPoint &,
                          CoverPoint &);
extern float DAT_143720510;

void FUN_14100ded0(CombatActor *actor, CoverSample *sample) {
  if ((static_cast<unsigned char>(sample->flags >> 14) & 1) ||
      !sample->isEdge())
    return;
  unsigned posture = (actor->flags >> 11) & 7;
  if (unsigned(posture - 2) <= 3)
    return;
  CombatContext *ctx = actor->context;
  if (!ctx)
    return;
  CoverProvider *provider = ctx->provider;
  if (!provider->enabled || !ctx->query ||
      !(static_cast<unsigned char>(ctx->query->flags >> 7) & 1))
    return;
  CoverRequest request = {static_cast<unsigned char>(sample->kind), true,
                          (sample->flags & 8) == 0};
  CoverGeometry *geometry = FUN_14108d7a0(provider);
  if (usesEndpoints(request.kind)) {
    float sign = request.reverse ? 1.f : -1.f;
    if (!(sign *
              FUN_141008730(sample->frame,
                            sample->isEdge() ? sample->second : sample->first,
                            geometry) >
          0))
      return;
    if (!actor->context->query->accepts(request, sample->second))
      return;
  } else {
    if ((sample->edges & 3) != 3)
      return;
    float distance = FUN_1410110b0(actor);
    float limit = DAT_143720510;
    limit *= distance;
    if (sample->high - sample->low >= limit)
      return;
    CoverPoint point = sample->frame.at((sample->low + sample->high) * .5f);
    float sign = request.reverse ? 1.f : -1.f;
    if (!(sign * FUN_141008730(sample->frame, point, geometry) > 0))
      return;
    CoverPoint opposite;
    float a = 0, b = 0;
    FUN_14100e1d0(actor, sample, request, geometry, a, b, opposite, point);
    if (!actor->context->query->accepts(request, point))
      return;
    sample->first = opposite;
    sample->firstDistance = a;
    sample->second = point;
    sample->secondDistance = b;
  }
  if (request.reverse)
    sample->flags |= 8;
  else
    sample->flags &= ~8u;
}
}   // namespace f4m_14100ded0
