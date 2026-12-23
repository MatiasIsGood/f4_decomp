// src/f4staging/f4blk_140e70000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <intrin.h>
#include <float.h>

// @f4 0x140e7d000
namespace f4m_140e7d000 {
void FUN_140e7d000(uint64_t arg1, uint64_t arg2, float arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        return;
    }
    const float value2 = *reinterpret_cast<const float*>(value1 + 0x45c);
    if (!(value2 > _mm_cvtss_f32(_mm_setzero_ps()))) {
        return;
    }
    *reinterpret_cast<float*>(value1 + 0x45c) = (value2 - arg3);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const float value5 = *reinterpret_cast<const float*>(value4 + 0x45c);
    if (!(_mm_cvtss_f32(_mm_setzero_ps()) >= value5)) {
        return;
    }
    *reinterpret_cast<uint32_t*>(value4 + 0x45c) = 0;
    *reinterpret_cast<uint32_t*>(arg2 + 0x134) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x134) & 0xfffffdffu);
    return;
}
}   // namespace f4m_140e7d000

// @f4 0x140e7d050
namespace f4m_140e7d050 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
	void DecRefCount()
	{
		if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0)
			DeleteThis();
	}
};

class NiPointerActor_FUN_140e7d050;

class Actor : public TESForm, public BSHandleRefObject
{
public:
	bool FUN_140e0f2c0(NiPointerActor_FUN_140e7d050& arMount) const throw();   // Actor::GetMount
	void FUN_140d87810(bool abFlag) throw();                                    // Actor::SetMountDismount
	bool FUN_140e0f7d0() throw();                                               // Actor::IsDismountable
};

class NiPointerActor_FUN_140e7d050
{
public:
	NiPointerActor_FUN_140e7d050() throw() : m_pObject(0) {}
	~NiPointerActor_FUN_140e7d050() throw()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}
	Actor* operator->() const throw() { return m_pObject; }

	Actor* m_pObject;
};

struct MiddleHighProcessData
{
	char pad[0x460];
	float fMountDismountTimer;
};

class AIProcess
{
public:
	void UpdateMountDismountTimer(Actor& arActor, float afDelta);
	void* pMiddleLow;
	MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e7d050
void AIProcess::UpdateMountDismountTimer(Actor& arActor, float afDelta)
{
	if (!pMiddleHigh)
		return;
	if (0.0f >= pMiddleHigh->fMountDismountTimer)
		return;
	NiPointerActor_FUN_140e7d050 spmount;
	if (!arActor.FUN_140e0f2c0(spmount) || spmount->FUN_140e0f7d0())
		pMiddleHigh->fMountDismountTimer -= afDelta;
	if (pMiddleHigh->fMountDismountTimer <= 0.0f) {
		pMiddleHigh->fMountDismountTimer = -FLT_MAX;
		arActor.FUN_140d87810(false);
	}
}
}   // namespace f4m_140e7d050
