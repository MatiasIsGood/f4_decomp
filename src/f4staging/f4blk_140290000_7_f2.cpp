// src/f4staging/f4blk_140290000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <math.h>
#include <float.h>

// @f4 0x1402972e0
namespace f4m_1402972e0 {
class MemoryManager;
class TESRegionPoint {
public:
  float x;
  float y;
  float GetDistanceSquared(const TESRegionPoint *apOther) const;
  static bool LineSegmentsIntersect(const TESRegionPoint *apP1, const TESRegionPoint *apP2, const TESRegionPoint *apR1, const TESRegionPoint *apR2);
};
extern float FUN_140296b70(const TESRegionPoint *self, const TESRegionPoint *apOther);
extern bool FUN_140296c50(const TESRegionPoint *apP1, const TESRegionPoint *apP2, const TESRegionPoint *apR1, const TESRegionPoint *apR2);
extern void FUN_140298fc0(void *self, void *apDeallocateFn, void *apArg);
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem, bool abAlignmentRequired);
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

typedef BSSimpleList<TESRegionPoint *> PointNode;

class TESRegionPointList : public BSSimpleList<TESRegionPoint *> {
public:
  void *pLastScaleResult;
  bool bOwnsPointMemory;
  struct Point2 { float x, y; };
  Point2 Minimums;
  Point2 Maximums;
  unsigned int iDistanceInsideAtMax;
  unsigned int iCount;
  bool Add(TESRegionPoint *apPoint, float afMaxDelta);
};

float TESRegionPoint::GetDistanceSquared(const TESRegionPoint *apOther) const { return FUN_140296b70(this, apOther); }
bool TESRegionPoint::LineSegmentsIntersect(const TESRegionPoint *a, const TESRegionPoint *b, const TESRegionPoint *c, const TESRegionPoint *d) { return FUN_140296c50(a, b, c, d); }

// src: PC_PDB_2019 0x1402972e0
bool TESRegionPointList::Add(TESRegionPoint *apPoint, float afMaxDelta) {
  if (!apPoint)
    return false;
  if (m_item && m_item->GetDistanceSquared(apPoint) < afMaxDelta * afMaxDelta)
    return false;
  if (m_item) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450((char *)&DAT_1438cc980, &DAT_1438cce00);
    PointNode *node = (PointNode *)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, false);
    PointNode *n;
    if (node) {
      TESRegionPoint *item = m_item;
      node->m_pkNext = 0;
      node->m_item = item;
      n = node;
    } else
      n = 0;
    n->m_pkNext = m_pkNext;
    m_pkNext = n;
  }
  m_item = apPoint;
  if (iCount >= 4) {
    PointNode *prev = this;
    for (PointNode *cur = m_pkNext; cur; prev = cur, cur = cur->m_pkNext) {
      PointNode *a = cur->m_pkNext;
      if (!a)
        break;
      PointNode *b = a->m_pkNext;
      bool done = false;
      for (;;) {
        if (!b)
          done = true;
        if (prev && a && b && TESRegionPoint::LineSegmentsIntersect(prev->m_item, cur->m_item, a->m_item, b->m_item)) {
          PointNode *head = m_pkNext;
          if (head) {
            m_pkNext = head->m_pkNext;
            m_item = head->m_item;
            head->m_pkNext = 0;
            FUN_140298fc0(head, 0, 0);
            if (DAT_1438cce00 != 2)
              FUN_141b0f450((char *)&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, head, false);
          } else
            m_item = 0;
          return false;
        }
        a = b;
        if (b)
          b = b->m_pkNext;
        if (done)
          break;
      }
    }
  }
  ++iCount;
  if (apPoint->x < Minimums.x) Minimums.x = apPoint->x;
  if (apPoint->y < Minimums.y) Minimums.y = apPoint->y;
  if (apPoint->x > Maximums.x) Maximums.x = apPoint->x;
  if (apPoint->y > Maximums.y) Maximums.y = apPoint->y;
  return true;
}
}   // namespace f4m_1402972e0

// @f4 0x140297510
namespace f4m_140297510 {
// src: PC_PDB_2019 (layouts of the classes this function touches)
class NiPoint2 {
public:
    float x;
    float y;
};

class TESRegionPoint {
public:
    NiPoint2 Point;

    static bool PointLiesOnLine(const TESRegionPoint* apStart, const TESRegionPoint* apEnd,
                                const TESRegionPoint* apPoint, float afDelta);
};

class TESRegionPointList : public BSSimpleList<TESRegionPoint*> {
public:
    struct ScaleResult;

    ScaleResult* pLastScaleResult;
    bool bOwnsPointMemory;
    NiPoint2 Minimums;
    NiPoint2 Maximums;
    unsigned int iDistanceInsideAtMax;
    unsigned int iCount;

    TESRegionPoint* Find(TESRegionPoint* apPoint, float afDelta) const;
    bool AddBetweenPoints(TESRegionPoint* apPoint, float afDelta);
};

// src: symbol map
void* AllocateDefaultAlignedBytes(size_t size);

typedef BSSimpleList<TESRegionPoint*> PointNode;

static inline PointNode* NewPointNode()
{
    void* pMemory = AllocateDefaultAlignedBytes(sizeof(PointNode));
    PointNode* pNode;
    if (pMemory) {
        pNode = (PointNode*)pMemory;
        pNode->m_item = 0;
        pNode->m_pkNext = 0;
    } else {
        pNode = 0;
    }
    return pNode;
}

// src: PC_PDB_2019 0x140297510
bool TESRegionPointList::AddBetweenPoints(TESRegionPoint* apPoint, float afDelta)
{
    PointNode* pNode = this;
    if (!apPoint || afDelta < 0.0f)
        return false;
    if (Find(apPoint, afDelta))
        return false;

    for (; pNode && pNode->m_item; pNode = pNode->m_pkNext) {
        PointNode* pNext = pNode->m_pkNext;
        if (pNext && pNext->m_item) {
            if (TESRegionPoint::PointLiesOnLine(pNode->m_item, pNode->m_pkNext->m_item, apPoint, afDelta)) {
                PointNode* pNew = NewPointNode();
                pNew->m_item = apPoint;
                pNew->m_pkNext = pNode->m_pkNext;
                pNode->m_pkNext = pNew;
                ++iCount;
                if (apPoint->Point.x < Minimums.x)
                    Minimums.x = apPoint->Point.x;
                if (apPoint->Point.y < Minimums.y)
                    Minimums.y = apPoint->Point.y;
                if (apPoint->Point.x > Maximums.x)
                    Maximums.x = apPoint->Point.x;
                if (apPoint->Point.y > Maximums.y)
                    Maximums.y = apPoint->Point.y;
                return true;
            }
        } else if (TESRegionPoint::PointLiesOnLine(pNode->m_item, m_item, apPoint, afDelta)) {
            PointNode* pNew = NewPointNode();
            pNew->m_item = apPoint;
            pNew->m_pkNext = 0;
            pNode->m_pkNext = pNew;
            ++iCount;
            if (apPoint->Point.x < Minimums.x)
                Minimums.x = apPoint->Point.x;
            if (apPoint->Point.y < Minimums.y)
                Minimums.y = apPoint->Point.y;
            if (apPoint->Point.x > Maximums.x)
                Maximums.x = apPoint->Point.x;
            if (apPoint->Point.y > Maximums.y)
                Maximums.y = apPoint->Point.y;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140297510

// @f4 0x1402978f0
namespace f4m_1402978f0 {
// src: PC_PDB_2019 0x1402978f0
// Shared/Regions/TESRegionPointList.cpp

struct NiPoint2
{
    float x;
    float y;
};

class TESRegionPoint
{
public:
    NiPoint2 Point; // 0x00
};

class TESRegionPointList : public BSSimpleList<TESRegionPoint*>
{
public:
    struct ScaleResult;

    TESRegionPoint* Find(TESRegionPoint* apPoint, float afMaxDelta) const;
    bool Move(TESRegionPoint* apOldPointToFind, TESRegionPoint* apNewPoint,
              float afMaxDeltaFind, float afMaxDeltaSet);

    ScaleResult* pLastScaleResult;     // 0x10
    bool bOwnsPointMemory;             // 0x18
    NiPoint2 Minimums;                 // 0x1C
    NiPoint2 Maximums;                 // 0x24
    unsigned int iDistanceInsideAtMax; // 0x2C
    unsigned int iCount;               // 0x30
};

bool TESRegionPointList::Move(TESRegionPoint* apOldPointToFind, TESRegionPoint* apNewPoint,
                              float afMaxDeltaFind, float afMaxDeltaSet)
{
    if (!apOldPointToFind || !apNewPoint)
        return false;

    if (Find(apNewPoint, afMaxDeltaSet))
        return false;


    TESRegionPoint* pPoint = Find(apOldPointToFind, afMaxDeltaFind);
    if (pPoint)
    {
        pPoint->Point.x = apNewPoint->Point.x;
        pPoint->Point.y = apNewPoint->Point.y;

        if (pPoint->Point.x < Minimums.x)
            Minimums.x = pPoint->Point.x;
        if (pPoint->Point.y < Minimums.y)
            Minimums.y = pPoint->Point.y;
        if (pPoint->Point.x > Maximums.x)
            Maximums.x = pPoint->Point.x;
        if (pPoint->Point.y > Maximums.y)
            Maximums.y = pPoint->Point.y;

        return true;
    }

    return false;
}
}   // namespace f4m_1402978f0

// @f4 0x140297a40
namespace f4m_140297a40 {
struct Point2 {
    float x;
    float y;
};

struct PointNode {
    Point2* data;
    PointNode* next;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t count;
};

Point2* FUN_140297a40(PointNode* list, Point2* point, float tolerance)
{
    if (!point || list->count == 0)
        return 0;
    for (PointNode* node = list; node; node = node->next) {
        if (node->data == point)
            return point;
    }
    if (!(tolerance > 0.0f)) {
        for (PointNode* node = list; node; node = node->next) {
            Point2* p = node->data;
            if (p && point->x == p->x && point->y == p->y)
                return p;
        }
        return 0;
    }
    for (PointNode* node = list; node; node = node->next) {
        Point2* p = node->data;
        if (!(fabsf(point->x - p->x) > tolerance) && !(fabsf(point->y - p->y) > tolerance))
            return p;
    }
    return 0;
}
}   // namespace f4m_140297a40

// @f4 0x140297c10
namespace f4m_140297c10 {
class NiPoint2 {
public:
  float x, y;
};
class TESRegionPoint {
public:
  NiPoint2 Point;
  TESRegionPoint();
  void Set(float x, float y) {
    Point.x = x;
    Point.y = y;
  }
  static bool LineSegmentsIntersect(const TESRegionPoint *,
                                    const TESRegionPoint *,
                                    const TESRegionPoint *,
                                    const TESRegionPoint *);
};
typedef BSSimpleList<TESRegionPoint *> PointNode;
class TESRegionPointList : public PointNode {
public:
  struct ScaleResult;
  ScaleResult *pLastScaleResult;
  bool bOwnsPointMemory;
  NiPoint2 Minimums, Maximums;
  unsigned iDistanceInsideAtMax, iCount;
  bool Validate(bool) const;
  bool IsInsideRegion(const TESRegionPoint *) const;
  bool IntersectsRect(const NiPoint2 &aRectMin, const NiPoint2 &aRectMax) const;
  bool SegmentIntersects(const TESRegionPoint *a,
                         const TESRegionPoint *b) const {
    if (iCount >= 3) {
      const PointNode *node = this;
      do {
        const PointNode *next = node->m_pkNext;
        if (!next)
          next = this;
        if (TESRegionPoint::LineSegmentsIntersect(a, b, node->m_item,
                                                  next->m_item))
          return true;
        node = next;
      } while (node != this);
    }
    return false;
  }
  float GetMinX() const {
    const PointNode *node = this;
    float result = FLT_MAX;
    float cached = Minimums.x;
    if (cached < result)
      return cached;
    for (; node && node->m_item; node = node->m_pkNext) {
      float coord = node->m_item->Point.x;
      if (coord < result)
        result = coord;
    }
    return result;
  }
  float GetMinY() const {
    const PointNode *node = this;
    float result = FLT_MAX;
    float cached = Minimums.y;
    if (cached < result)
      return cached;
    for (; node && node->m_item; node = node->m_pkNext) {
      float coord = node->m_item->Point.y;
      if (coord < result)
        result = coord;
    }
    return result;
  }
  float GetMaxX() const {
    const PointNode *node = this;
    float result = -FLT_MAX;
    float cached = Maximums.x;
    if (cached > result)
      return cached;
    for (; node && node->m_item; node = node->m_pkNext) {
      float coord = node->m_item->Point.x;
      if (coord > result)
        result = coord;
    }
    return result;
  }
  float GetMaxY() const {
    const PointNode *node = this;
    float result = -FLT_MAX;
    float cached = Maximums.y;
    if (cached > result)
      return cached;
    for (; node && node->m_item; node = node->m_pkNext) {
      float coord = node->m_item->Point.y;
      if (coord > result)
        result = coord;
    }
    return result;
  }
};

// src: PC_PDB_2019 0x140297c10
bool TESRegionPointList::IntersectsRect(const NiPoint2 &aRectMin,
                                        const NiPoint2 &aRectMax) const {
  bool intersects = false;
  if (Validate(true)) {
    TESRegionPoint test1, test2;
    int xMin = int(GetMinX()), xMax = int(GetMaxX());
    int yMin = int(GetMinY()), yMax = int(GetMaxY());
    float left = aRectMin.x, bottom = aRectMin.y;
    float right = aRectMax.x, top = aRectMax.y;
    if (xMin >= left && xMax < right && yMin >= bottom && yMax < top) {
      intersects = true;
    } else {
      test1.Set((left + right) * 0.5f, (bottom + top) * 0.5f);
      if (IsInsideRegion(&test1)) {
        intersects = true;
      } else {

        test1.Set(left, bottom);
        test2.Set(right - 0.001f, bottom);
        if (SegmentIntersects(&test1, &test2)) {
          intersects = true;
        } else {

          test1.Set(left, bottom);
          test2.Set(left, top - 0.001f);
          if (SegmentIntersects(&test1, &test2)) {
            intersects = true;
          } else {
            test1.Set(right - 0.001f, bottom);
            test2.Set(right - 0.001f, top - 0.001f);
            if (SegmentIntersects(&test1, &test2)) {
              intersects = true;
            } else {
              test1.Set(left, top - 0.001f);
              test2.Set(right - 0.001f, top - 0.001f);
              if (SegmentIntersects(&test1, &test2))
                intersects = true;
            }
          }
        }
      }
    }
  }
  return intersects;
}
}   // namespace f4m_140297c10
