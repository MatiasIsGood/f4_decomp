// src/f4staging/f4blk_141920000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x14192d360
namespace f4m_14192d360 {
class hkVector4f
{
public:
	void setZero() { m_quad = _mm_setzero_ps(); }
	__m128 m_quad;
};

class hkBaseObject
{
public:
	virtual ~hkBaseObject() {}
};

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
	hkReferencedObject() : m_memSizeAndRefCount(0xFFFF0001) {}
	uint32_t m_memSizeAndRefCount;  // 08
};

class __declspec(novtable) hkpConstraintData : public hkReferencedObject
{
public:
	hkpConstraintData() : m_userData(0) {}
	uint64_t m_userData;  // 10
};

class hkpBallAndSocketConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		Atoms();
		uint8_t unk00[0x10];
		hkVector4f m_translationA;  // 10
		hkVector4f m_translationB;  // 20
	};

	hkpBallAndSocketConstraintData();
	virtual ~hkpBallAndSocketConstraintData();

	uint64_t pad18;
	Atoms m_atoms;  // 20
};

// src: PC_PDB_2019 0x14192d360
hkpBallAndSocketConstraintData::hkpBallAndSocketConstraintData()
{
	m_atoms.m_translationA.setZero();
	m_atoms.m_translationB.setZero();
}
}   // namespace f4m_14192d360
