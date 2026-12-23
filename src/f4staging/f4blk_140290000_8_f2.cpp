// src/f4staging/f4blk_140290000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <float.h>
#include <new>
#include <math.h>
#include <intrin.h>

// @f4 0x1402982e0
namespace f4m_1402982e0 {
class NiPoint2
{
public:
    float x;
    float y;
};

class TESRegionPoint
{
public:
    NiPoint2 Point;

    static float XIntercept(const TESRegionPoint* apVertex1, const TESRegionPoint* apVertex2, float afTestY);
};

class TESRegionPointList : public BSSimpleList<TESRegionPoint*>
{
public:
    class ScaleResult;

    float GetMinX() const;
    float GetMaxX() const;
    float GetMinY() const;
    float GetMaxY() const;
    bool IsInsideRegion(const TESRegionPoint* apTest) const;

    ScaleResult* pLastScaleResult;      // +16
    bool bOwnsPointMemory;              // +24
    NiPoint2 Minimums;                  // +28
    NiPoint2 Maximums;                  // +36
    unsigned int iDistanceInsideAtMax;  // +44
    unsigned int iCount;                // +48
};

__forceinline float TESRegionPointList::GetMinX() const
{
    float fMinX = FLT_MAX;
    const BSSimpleList<TESRegionPoint*>* pNode = this;
    if (Minimums.x < fMinX)
        return Minimums.x;

    while (pNode)
    {
        const TESRegionPoint* pPoint = pNode->m_item;
        if (!pPoint)
            break;
        if (pPoint->Point.x < fMinX)
            fMinX = pPoint->Point.x;
        pNode = pNode->m_pkNext;
    }
    return fMinX;
}

__forceinline float TESRegionPointList::GetMaxX() const
{
    float fMaxX = -FLT_MAX;
    const BSSimpleList<TESRegionPoint*>* pNode = this;
    if (Maximums.x > fMaxX)
        return Maximums.x;

    while (pNode)
    {
        const TESRegionPoint* pPoint = pNode->m_item;
        if (!pPoint)
            break;
        if (pPoint->Point.x > fMaxX)
            fMaxX = pPoint->Point.x;
        pNode = pNode->m_pkNext;
    }
    return fMaxX;
}

__forceinline float TESRegionPointList::GetMinY() const
{
    float fMinY = FLT_MAX;
    const BSSimpleList<TESRegionPoint*>* pNode = this;
    if (Minimums.y < fMinY)
        return Minimums.y;

    while (pNode)
    {
        const TESRegionPoint* pPoint = pNode->m_item;
        if (!pPoint)
            break;
        if (pPoint->Point.y < fMinY)
            fMinY = pPoint->Point.y;
        pNode = pNode->m_pkNext;
    }
    return fMinY;
}

__forceinline float TESRegionPointList::GetMaxY() const
{
    float fMaxY = -FLT_MAX;
    const BSSimpleList<TESRegionPoint*>* pNode = this;
    if (Maximums.y > fMaxY)
        return Maximums.y;

    while (pNode)
    {
        const TESRegionPoint* pPoint = pNode->m_item;
        if (!pPoint)
            break;
        if (pPoint->Point.y > fMaxY)
            fMaxY = pPoint->Point.y;
        pNode = pNode->m_pkNext;
    }
    return fMaxY;
}

// src: PC_PDB_2019 0x1402982e0
bool TESRegionPointList::IsInsideRegion(const TESRegionPoint* apTest) const
{
    int iCrossings = 0;

    if (!apTest || iCount < 3)
        return false;

    const float fTestX = apTest->Point.x;
    const float fTestY = apTest->Point.y;

    if (fTestX < GetMinX() || fTestX > GetMaxX() ||
        fTestY < GetMinY() || fTestY > GetMaxY())
        return false;

    const BSSimpleList<TESRegionPoint*>* pNode = this;
    const BSSimpleList<TESRegionPoint*>* pNext;
    do
    {
        pNext = pNode->m_pkNext;
        if (!pNext)
            pNext = this;
        const TESRegionPoint* pVertex1 = pNode->m_item;
        const TESRegionPoint* pVertex2 = pNext->m_item;

        const float fX1 = pVertex1->Point.x;
        const float fX2 = pVertex2->Point.x;

        if ((fX1 > fTestX && fX2 > fTestX) ||
            ((fX1 > fTestX || fX2 > fTestX) &&
             TESRegionPoint::XIntercept(pVertex1, pVertex2, fTestY) > fTestX))
        {
            const float fY1 = pVertex1->Point.y;
            const float fY2 = pVertex2->Point.y;

            if ((fY1 > fTestY && fTestY >= fY2) ||
                (fY1 <= fTestY && fTestY < fY2))
                ++iCrossings;
        }

        pNode = pNext;
    } while (pNode != this);

    return iCrossings % 2 ? true : false;
}
}   // namespace f4m_1402982e0

// @f4 0x1402984f0
namespace f4m_1402984f0 {
struct NiPoint2 {
  float x, y;
};
class TESRegionPoint {
public:
  NiPoint2 Point;
  TESRegionPoint() throw();
  bool operator==(const TESRegionPoint &) const;
  float GetDistanceSquared(const TESRegionPoint *) const;
  float GetDistance(const TESRegionPoint *) const;
  TESRegionPoint *Copy(TESRegionPoint *) const;
};
class TESRegionPointList : public BSSimpleList<TESRegionPoint *> {
public:
  struct ScaleResult : TESRegionPoint {
    float distance, scale;
  };
  ScaleResult *pLastScaleResult;
  bool IsInsideRegion(const TESRegionPoint *) const;
  float GetScaleBasedOnLocation(const TESRegionPoint *, float);
};
extern void FUN_140003110(void *);
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(void *, size_t, unsigned, bool);
inline bool closeDistance(float a, float b) {
  if (a > b)
    return a - b < 0.001f;
  return b - a < 0.001f;
}
// src: PC_PDB_2019 0x1402984f0
float TESRegionPointList::GetScaleBasedOnLocation(const TESRegionPoint *apTest,
                                                  float afDistInsideAtMax) {
  bool wrapped = false;
  if (pLastScaleResult && apTest) {
    float prev = pLastScaleResult->distance;
    if (closeDistance(afDistInsideAtMax, prev) && *apTest == *pLastScaleResult)
      return pLastScaleResult->scale;
  }
  bool inside = IsInsideRegion(apTest);
  if (!apTest || !inside)
    return 0.0f;
  float scale = 1.0f;
  if (afDistInsideAtMax < 1.0f)
    return scale;
  float nearest = FLT_MAX;
  BSSimpleList<TESRegionPoint *> *current = this;
  do {
    BSSimpleList<TESRegionPoint *> *next = current->m_pkNext;
    if (!next) {
      next = this;
      wrapped = true;
    }
    float first = apTest->GetDistanceSquared(current->m_item);
    float second = apTest->GetDistanceSquared(next->m_item);
    float length = current->m_item->GetDistance(next->m_item);
    float square = current->m_item->GetDistanceSquared(next->m_item);
    float along = (square - second + first) / (2.0f * length);
    float distance;
    if (along >= length)
      distance = second;
    else if (along <= 0)
      distance = first;
    else
      distance = first - along * along;
    if (distance < nearest)
      nearest = distance;
    current = next;
  } while (!wrapped);
  float distance = sqrtf(nearest);
  if (distance < afDistInsideAtMax)
    scale = distance / afDistInsideAtMax;
  if (pLastScaleResult)
    FUN_140003110(pLastScaleResult);
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  ScaleResult *result = static_cast<ScaleResult *>(
      FUN_141b0efd0(DAT_1438cc980, sizeof(ScaleResult), 0, false));
  result = new (result) ScaleResult;
  pLastScaleResult = result;
  apTest->Copy(result);
  pLastScaleResult->distance = afDistInsideAtMax;
  pLastScaleResult->scale = scale;
  return scale;
}
}   // namespace f4m_1402984f0

// @f4 0x140298780
namespace f4m_140298780 {
struct Point;

// Singly linked list node (BSSimpleList<Point*>): the item, then the next node.
struct PointListNode
{
    Point* item;
    PointListNode* next;  // 0x08
};

extern const float DAT_142c48d68;

float FUN_140296b70(Point* from, Point* to);

// Returns the listed point closest to target (other than target itself), or null.
Point* FUN_140298780(PointListNode* node, Point* target)
{
    Point* closest = 0;
    float closestDistance = DAT_142c48d68;
    if (!target)
        return 0;
    for (; node && node->item; node = node->next)
    {
        if (node->item != target)
        {
            float distance = FUN_140296b70(node->item, target);
            if (distance < closestDistance)
            {
                closest = node->item;
                closestDistance = distance;
            }
        }
    }
    return closest;
}
}   // namespace f4m_140298780

// @f4 0x140298890
namespace f4m_140298890 {
extern float DAT_142c48d68;
extern float DAT_142c49180;

float FUN_140296b70(void* first, void* second);
float FUN_140296b30(void* first, void* second);

struct Node_140298890 { void* unk00; Node_140298890* unk08; };

float FUN_140298890(Node_140298890* root, void* observer)
{
    float best = DAT_142c48d68;
    float two = DAT_142c49180;
    bool wrapped = false;
    Node_140298890* current = root;
    do
    {
        Node_140298890* next = current->unk08;
        if (next == 0) { next = root; wrapped = true; }
        float da = FUN_140296b70(observer, current->unk00);
        float db = FUN_140296b70(observer, next->unk00);
        float len = FUN_140296b30(current->unk00, next->unk00);
        float lensq = FUN_140296b70(current->unk00, next->unk00);
        float proj = (lensq - db + da) / (len * two);
        float mn = da;
        if (!(proj < len)) mn = db;
        else if (!(proj > 0.0f)) mn = da;
        else mn = da - proj * proj;
        if (mn < best) best = mn;
        current = next;
    } while (!wrapped);
    return sqrtf(best);
}
}   // namespace f4m_140298890
