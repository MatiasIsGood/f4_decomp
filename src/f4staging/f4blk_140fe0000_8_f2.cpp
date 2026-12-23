// src/f4staging/f4blk_140fe0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x140fe8190
namespace f4m_140fe8190 {
struct Point3
{
	float x;
	float y;
	float z;
};

class NiPoint3A
{
public:
	float x;
	float y;
	float z;
	float w;
};
struct BSPathingSolution
{
	float ComputeTotalPathLength() const;
	bool FindPointOnPath(float afT, float afLength, bool abFlag, float& arfDistance, NiPoint3A& arPoint, float afScale) const;
	uint32_t refCount;
	char unk04[0xA0 - 0x04];
	uint32_t pointCount;
	uint32_t GetCount() const { return pointCount; }
};


struct CurveHandle
{
	BSPathingSolution* ptr;
};

struct PathSource
{
	char unk00[0x58];
	Point3 position;
};

extern float DAT_1437b300c;
extern float DAT_1437b30a8;
extern float DAT_1437b3008;
extern const float DAT_1438487e0;
extern const float DAT_1438487e4;
extern const float DAT_1438487e8;
extern const float DAT_142c48d68;
extern const float DAT_142c48d60;
extern PathSource* DAT_145ad70e8;
extern char DAT_145ad70e0;
extern bool DAT_145ad7020;
extern float DAT_145ad70f8;
extern float DAT_145ad70fc;
extern float DAT_145ad7100;
extern int DAT_1438cce00;
extern char DAT_1438cc980;

bool FUN_14000c8f0(void* owner, CurveHandle* curve);
void FUN_14249c4f0(BSPathingSolution* curve);
void FUN_141b0f450(void* heap, void* initState);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

namespace VATSUtils
{
	bool HandleDeferredPath(float afTimeDelta);
}

// src: PC_PDB_2019 0x140fe8190 (Game/AI/Combat/VATS.cpp)
bool VATSUtils::HandleDeferredPath(float afTimeDelta)
{
	DAT_1437b300c += afTimeDelta;
	bool waiting = DAT_1437b30a8 > DAT_1437b300c;
	float x = DAT_1438487e0;
	float y = DAT_1438487e4;
	float z = DAT_1438487e8;
	CurveHandle spsolution;
	spsolution.ptr = 0;
	if (DAT_145ad70e8)
	{
		x = DAT_145ad70e8->position.x;
		y = DAT_145ad70e8->position.y;
		z = DAT_145ad70e8->position.z;
	}
	bool found = FUN_14000c8f0(&DAT_145ad70e0, &spsolution);
	if (!found)
		DAT_145ad7020 = true;
	if (found || !waiting)
		DAT_145ad7020 = false;
	BSPathingSolution* curve = spsolution.ptr;
	if (curve && waiting)
	{
		if (DAT_1437b3008 != DAT_142c48d68)
		{
			if (curve->ComputeTotalPathLength() > DAT_1437b3008)
			{
				float funused;
				NiPoint3A newPos;

				if (spsolution.ptr->FindPointOnPath((float)(spsolution.ptr->GetCount() - 1), DAT_1437b3008, false, funused, newPos, DAT_142c48d60))

				{
					DAT_145ad70f8 = newPos.x;
					DAT_145ad70fc = newPos.y;
					DAT_145ad7100 = newPos.z;
				}
			}
		}
		else if (x != DAT_1438487e0 || y != DAT_1438487e4 || z != DAT_1438487e8)
		{
			DAT_145ad70f8 = x;
			DAT_145ad70fc = y;
			DAT_145ad7100 = z;
		}
	}
	curve = spsolution.ptr;
	bool result = !DAT_145ad7020;
	if (curve && _InterlockedDecrement((long*)&curve->refCount) == 0)
	{
		FUN_14249c4f0(curve);
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, curve, false);
	}
	return result;
}
}   // namespace f4m_140fe8190

// @f4 0x140fe84c0
namespace f4m_140fe84c0 {
extern "C" {
    extern const NiPoint3 DAT_1438487e0;
    extern const float DAT_1437b3008;
    extern NiPoint3 DAT_145ad70f8;
}

class Actor;
class TESObjectREFR;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class Actor {
public:
    void SetHeading(TESObjectREFR* target);
    bool SettleActorAtLocation();
};

namespace VATSUtils {
    void ApplyPathStraightLine(NiPointer<Actor> const& attacker,
                               NiPointer<TESObjectREFR> const& target,
                               float value);
    void MoveToPathPosition(NiPointer<Actor> const& aspVATSAttacker,
                            NiPointer<TESObjectREFR> const& aspTargetRef);
}

typedef void (*PathCheckFn)(Actor*, NiPoint3*, unsigned char);
typedef void (*FinishFn)(Actor*, unsigned char);

// src: PC_PDB_2019 0x140fe84c0
void VATSUtils::MoveToPathPosition(
    NiPointer<Actor> const& aspVATSAttacker,
    NiPointer<TESObjectREFR> const& aspTargetRef)
{
    if (DAT_145ad70f8.x == DAT_1438487e0.x &&
        DAT_145ad70f8.y == DAT_1438487e0.y &&
        DAT_145ad70f8.z == DAT_1438487e0.z)
    {
        ApplyPathStraightLine(aspVATSAttacker, aspTargetRef, DAT_1437b3008);
    }
    else
    {
        if (aspVATSAttacker.m_pObject && aspTargetRef.m_pObject)
        {
            ((PathCheckFn)(*(void***)aspVATSAttacker.m_pObject)[0x650 / 8])(
                aspVATSAttacker.m_pObject, &DAT_145ad70f8, 1);
            aspVATSAttacker.m_pObject->SetHeading(aspTargetRef.m_pObject);
            aspVATSAttacker.m_pObject->SettleActorAtLocation();
        }

        DAT_145ad70f8 = DAT_1438487e0;
    }

    ((FinishFn)(*(void***)aspVATSAttacker.m_pObject)[0x280 / 8])(
        aspVATSAttacker.m_pObject, 1);
}
}   // namespace f4m_140fe84c0
