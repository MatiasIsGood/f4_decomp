// src/f4staging/f4blk_140320000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x140321e10
namespace f4m_140321e10 {
class NiNode;
class BSGeometry;

class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void V01();
  virtual void V02();
  virtual void V03();
  virtual NiNode *IsNode();
  virtual void V05();
  virtual void V06();
  virtual void V07();
  virtual BSGeometry *IsGeometry();
  char objectData[0xb0 - 8];
  NiPoint3 worldBoundCenter;
  float worldBoundRadius;
};

class NiNode : public NiAVObject {
public:
  char nodeData[0x128 - 0xc0];
  NiAVObject **childrenData;
  unsigned short childrenCapacity;
  unsigned short childrenSize;
};

class BSGeometry : public NiAVObject {};

class TESObjectLIGH {
public:
  static bool GetLightDistance(NiAVObject *pObject, const NiPoint3 &rLightPoint, float &rfRadius);
};

// src: PC_PDB_2019 0x140321e10
bool TESObjectLIGH::GetLightDistance(NiAVObject *pObject, const NiPoint3 &rLightPoint, float &rfRadius) {
  bool bFound = false;
  if (!pObject)
    return false;
  NiNode *pNode = pObject->IsNode();
  if (pNode) {
    float dx = rLightPoint.x - pNode->worldBoundCenter.x;
    float dy = rLightPoint.y - pNode->worldBoundCenter.y;
    float dz = rLightPoint.z - pNode->worldBoundCenter.z;
    float fDistance = sqrtf(dx * dx + dy * dy + dz * dz) - pNode->worldBoundRadius;
    if (!(fDistance > rfRadius)) {
      unsigned i = pNode->childrenSize;
      while (i) {
        --i;
        NiAVObject *pChild = pNode->childrenData[i];
        bFound |= GetLightDistance(pChild, rLightPoint, rfRadius);
      }
    }
  } else {
    BSGeometry *pGeometry = pObject->IsGeometry();
    if (pGeometry) {
      float dx = rLightPoint.x - pGeometry->worldBoundCenter.x;
      float dy = rLightPoint.y - pGeometry->worldBoundCenter.y;
      float dz = rLightPoint.z - pGeometry->worldBoundCenter.z;
      float fDistance = sqrtf(dx * dx + dy * dy + dz * dz) - pGeometry->worldBoundRadius;
      if (fDistance < rfRadius) {
        rfRadius = fDistance;
        bFound = true;
      }
    }
  }
  return bFound;
}
}   // namespace f4m_140321e10

// @f4 0x140321fa0
namespace f4m_140321fa0 {
// Validates a group of settings: combines three switches into a mode mask (4 when none is on), resets two counters
// that are 3 or more to their defaults and two scales that are zero to 1.0, notifying each changed setting.

class Setting  // src: RTTI
{
public:
	virtual void Unk00();

	void FUN_141c91e10();  // the value changed

	union
	{
		bool b;
		uint32_t u;
		float f;
	} value;            // 08
	const char* name;   // 10
};

extern Setting DAT_1436e3ac0;
extern Setting DAT_1436e3ad8;
extern Setting DAT_1436e3b50;
extern Setting DAT_1436e3b68;
extern Setting DAT_1436e3b80;
extern Setting DAT_1436e3b98;
extern Setting DAT_1436e3bb0;

extern uint8_t DAT_1458e3740;  // mode mask

bool FUN_140321fa0()
{
	uint8_t mask = 0;
	if (DAT_1436e3b80.value.b == true)
		mask = 1;
	if (DAT_1436e3b98.value.b == true)
		mask |= 2;
	if (DAT_1436e3bb0.value.b == true)
		mask |= 4;
	if (!mask)
		mask = 4;
	DAT_1458e3740 = mask;

	if (DAT_1436e3ac0.value.u >= 3) {
		DAT_1436e3ac0.value.u = 1;
		DAT_1436e3ac0.FUN_141c91e10();
	}
	if (DAT_1436e3ad8.value.u >= 3) {
		DAT_1436e3ad8.value.u = 2;
		DAT_1436e3ad8.FUN_141c91e10();
	}
	if (DAT_1436e3b50.value.f == 0.0f) {
		DAT_1436e3b50.value.f = 1.0f;
		DAT_1436e3b50.FUN_141c91e10();
	}
	if (DAT_1436e3b68.value.f == 0.0f) {
		DAT_1436e3b68.value.f = 1.0f;
		DAT_1436e3b68.FUN_141c91e10();
	}
	return true;
}
}   // namespace f4m_140321fa0
