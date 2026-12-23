// src/f4staging/f4blk_141f80000_1_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f818f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f818f0 {
// src: PC_PDB_2019 0x141f818f0
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" unsigned long DAT_145b02f18;

class hkMonitorStream
{
public:
	struct Command { const char* m_commandAndText; };
	struct TimerCommand : public Command
	{
		hkUint32 m_time0;
		hkUint32 m_time1;
		__forceinline void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
	};
	static __forceinline hkMonitorStream& __cdecl getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18)); }
	__forceinline void timerBegin(const char* name)
	{
		if (m_end.val() < m_capacityMinus16.val())
		{
			TimerCommand* cmd = reinterpret_cast<TimerCommand*>(m_end.val());
			cmd->m_commandAndText = name;
			cmd->setTime();
			m_end = reinterpret_cast<char*>(cmd + 1);
		}
	}
	__forceinline void timerEnd()
	{
		if (m_end.val() < m_capacityMinus16.val())
		{
			TimerCommand* cmd = reinterpret_cast<TimerCommand*>(m_end.val());
			cmd->m_commandAndText = "Et";
			cmd->setTime();
			m_end = reinterpret_cast<char*>(cmd + 1);
		}
	}
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};

template <typename BATCH>
struct hclMxBatchReaderCpu
{
	const BATCH* m_currentBatch;
	__forceinline hclMxBatchReaderCpu(const hkArray<BATCH>& batches) : m_currentBatch(batches.begin()) {}
	__forceinline const BATCH* getBatch()
	{
		hkMath::forcePrefetch<256>(m_currentBatch + 1);
		return m_currentBatch++;
	}
};

class hclConstraintSet : public hkReferencedObject
{
public:
	hkStringPtr m_name;
	hkEnum<int, unsigned int> m_type;
};

class hclCompressibleLinkConstraintSetMx : public hclConstraintSet
{
public:
	struct Batch
	{
		hkFloat32 m_restLengths[16];
		hkFloat32 m_compressionLengths[16];
		hkFloat32 m_stiffnessesA[16];
		hkFloat32 m_stiffnessesB[16];
		hkUint16 m_particlesA[16];
		hkUint16 m_particlesB[16];
	};
	struct Single { hkFloat32 m_restLength, m_compressionLength, m_stiffnessA, m_stiffnessB; hkUint16 m_particleA, m_particleB; };
	static const int BATCH_SIZE = 16;
	hkArray<Batch> m_batches;
	hkArray<Single> m_singles;
private:
	template <typename READER>
	void _solveBatches(hkVector4f* positions, const hkSimdFloat32& constraintStiffness) const;
};
template <typename READER>
void hclCompressibleLinkConstraintSetMx::_solveBatches(hkVector4f* positions, const hkSimdFloat32& constraintStiffness) const
{
	const unsigned int numBatches = m_batches.getSize();
	READER reader(m_batches);
	hkMonitorStream& stream = hkMonitorStream::getInstance();
	stream.timerBegin("TtBatched Compressible Links");
	hkVector4f* invLengths = hkAllocateStack<hkVector4f>(16);
	hkVector4f* sqrLengths = hkAllocateStack<hkVector4f>(16);
	for (unsigned int b = 0; b < numBatches; ++b)
	{
		const Batch* batch = reader.getBatch();
		for (int i = 0; i < 4; ++i)
		{
			const hkUint16* pA = &batch->m_particlesA[i * 4];
			const hkUint16* pB = &batch->m_particlesB[i * 4];
			hkMxVector<4> posA; posA.gather<sizeof(hkVector4f)>(positions, pA);
			hkMxVector<4> posB; posB.gather<sizeof(hkVector4f)>(positions, pB);
			hkMxVector<4> diff; diff.setSub(posB, posA);
			hkMxReal<4> sqrLen; diff.lengthSquared<3>(sqrLen);
			sqrLen.storePacked(sqrLengths[i]);
		}
		{
			hkMxVector<4> sqrLen; sqrLen.moveLoad(sqrLengths);
			sqrLen.setSqrtInverse(sqrLen); sqrLen.moveStore(invLengths);
		}
		hkVector4f* pSqr = sqrLengths;
		const hkVector4f* pInv = invLengths;
		for (unsigned int i = 0; i < 4; ++i, ++pSqr, ++pInv)
		{
			const hkUint16* pA = &batch->m_particlesA[i * 4];
			const hkUint16* pB = &batch->m_particlesB[i * 4];
			hkMxVector<4> posA; posA.gather<sizeof(hkVector4f)>(positions, pA);
			hkMxVector<4> posB; posB.gather<sizeof(hkVector4f)>(positions, pB);
			hkMxVector<4> diff; diff.setSub(posB, posA);
			hkMxReal<4> invLenMx; invLenMx.setBroadcast(pInv[0]);
			diff.mul(invLenMx);
			pSqr[0].mul(pInv[0]);
			const hkVector4f& len = pSqr[0];
			hkVector4f restLen; restLen.load<4>(&batch->m_restLengths[i * 4]);
			hkVector4f compLen; compLen.load<4>(&batch->m_compressionLengths[i * 4]);
			hkVector4f stiffA; stiffA.load<4>(&batch->m_stiffnessesA[i * 4]);
			hkVector4f stiffB; stiffB.load<4>(&batch->m_stiffnessesB[i * 4]);
			stiffA.mul(constraintStiffness);
			stiffB.mul(constraintStiffness);
			hkVector4f zero; zero.setZero();
			hkVector4f dRest; dRest.setSub(len, restLen);
			hkVector4f dComp; dComp.setSub(len, compLen);
			hkVector4f d; d.setSelect(len.greaterEqual(restLen), dRest, zero);
			d.setSelect(len.lessEqual(compLen), dComp, d);
			hkVector4f impA; impA.setMul(d, stiffA);
			hkVector4f impB; impB.setMul(d, stiffB);
			hkMxReal<4> impAMx; impAMx.setBroadcast(impA);
			hkMxReal<4> impBMx; impBMx.setBroadcast(impB);
			posA.addMul(impAMx, diff);
			posB.addMul(impBMx, diff);
			posA.scatter<sizeof(hkVector4f)>(positions, &batch->m_particlesA[i * 4]);
			posB.scatter<sizeof(hkVector4f)>(positions, &batch->m_particlesB[i * 4]);
		}
	}
	hkDeallocateStack<hkVector4f>(sqrLengths, 16);
	hkDeallocateStack<hkVector4f>(invLengths, 16);
	stream.timerEnd();
}
template void hclCompressibleLinkConstraintSetMx::_solveBatches<hclMxBatchReaderCpu<hclCompressibleLinkConstraintSetMx::Batch> >(hkVector4f*, const hkSimdFloat32&) const;
}   // namespace f4m_141f818f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
