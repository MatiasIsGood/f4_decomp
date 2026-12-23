// src/f4staging/f4blk_1419c0000_8_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419c83b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419c83b0 {
// src: rebuilt from the listing, jump table and PDB layouts (Havok 2014 hkpConstraintData::getConstraintInfoUtil; atom enum from havokstuff 2014SDK Physics/Constraint/Atom/hkpConstraintAtom.h:39-94)
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?getConstraintInfoUtil@hkpConstraintData@@SAXPEBUhkpConstraintAtom@@HAEAUConstraintInfo@1@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Physics/Constraint/Data/hkpConstraintData.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintInfo;
struct hkpConstraintInfo
{
	int m_maxSizeOfSchema;
	int m_sizeOfSchemas;
	int m_numSolverResults;
	int m_numSolverElemTemps;
};
class hkpConstraintData : public hkReferencedObject
{
public:
	struct ConstraintInfo;
	struct ConstraintInfo : public hkpConstraintInfo
	{
		hkpConstraintAtom* m_atoms;
		unsigned int m_sizeOfAllAtoms;
		unsigned int m_extraSchemaSize;
	};
	static void getConstraintInfoUtil(hkpConstraintAtom const * atoms, int sizeOfAllAtoms, hkpConstraintData::ConstraintInfo & infoOut);
	unsigned __int64 m_userData;
};
struct hkpConstraintAtom
{
	enum AtomType {};
	hkEnum<hkpConstraintAtom::AtomType,unsigned short> m_type;
};
void hkpConstraintData::getConstraintInfoUtil(hkpConstraintAtom const * atoms, int sizeOfAllAtoms, hkpConstraintData::ConstraintInfo & infoOut)
{
	infoOut.m_atoms = const_cast<hkpConstraintAtom*>(atoms);
	infoOut.m_sizeOfAllAtoms = sizeOfAllAtoms;
	infoOut.m_maxSizeOfSchema = 0;
	infoOut.m_sizeOfSchemas = 0;
	infoOut.m_numSolverResults = 0;
	infoOut.m_numSolverElemTemps = 0;
	infoOut.m_sizeOfSchemas += 0x20;
	const hkpConstraintAtom* atom = atoms;
	const hkpConstraintAtom* end = hkAddByteOffsetConst(atoms, sizeOfAllAtoms);
	while (atom < end)
	{
	next_switch:
		bool skipAdvance = false;
		switch (atom->m_type)
		{
		case 0:
			atom = (const hkpConstraintAtom*)(((hkUlong)atom + 15) & ~(hkUlong)15);
			goto next_switch;
		case 5:
			infoOut.m_sizeOfSchemas += 0x90; infoOut.m_numSolverResults += 3; infoOut.m_numSolverElemTemps += 3; infoOut.m_extraSchemaSize += -0x10;
			break;
		case 24:
			infoOut.m_sizeOfSchemas += 0x30; infoOut.m_numSolverResults += 3; infoOut.m_numSolverElemTemps += 3; infoOut.m_extraSchemaSize += 0x40;
			break;
		case 25:
		case 26:
			infoOut.m_sizeOfSchemas += 0x80; infoOut.m_numSolverResults += 3; infoOut.m_numSolverElemTemps += 3; infoOut.m_extraSchemaSize += 0x40;
			atom = hkAddByteOffsetConst(atom, 0x60);
			continue;
		case 6:
			infoOut.m_sizeOfSchemas += 0x30; infoOut.m_numSolverResults += 1; infoOut.m_numSolverElemTemps += 1; infoOut.m_extraSchemaSize += 0x40;
			atom = hkAddByteOffsetConst(atom, 0xc);
			continue;
		case 7:
		case 14:
			infoOut.m_sizeOfSchemas += 0x30; infoOut.m_numSolverResults += 1; infoOut.m_numSolverElemTemps += 1;
			break;
		case 23:
			break;
		case 8:
		case 9:
		case 21:
		case 22:
			infoOut.m_sizeOfSchemas += 0x40; infoOut.m_numSolverResults += 1; infoOut.m_numSolverElemTemps += 1;
			break;
		case 10:
		case 12:
			infoOut.m_sizeOfSchemas += 0x40; infoOut.m_numSolverResults += 2; infoOut.m_numSolverElemTemps += 2;
			break;
		case 11:
			infoOut.m_sizeOfSchemas += 0x50; infoOut.m_numSolverResults += 2; infoOut.m_numSolverElemTemps += 2;
			atom = hkAddByteOffsetConst(atom, 0x18);
			continue;
		case 13:
			{
				const int n = ((const unsigned char*)atom)[3];
				infoOut.m_numSolverResults += n;
				infoOut.m_sizeOfSchemas += n * 32;
				infoOut.m_numSolverElemTemps += n;
			}
			break;
		case 15:
		case 16:
			infoOut.m_sizeOfSchemas += 0x30; infoOut.m_numSolverResults += 1; infoOut.m_numSolverElemTemps += 1;
			atom = hkAddByteOffsetConst(atom, 0x20);
			continue;
		case 17:
			{
				const int n = ((const unsigned char*)atom)[4];
				infoOut.m_sizeOfSchemas += n * 48;
				infoOut.m_numSolverResults += n * 2;
				infoOut.m_numSolverElemTemps += n * 2;
			}
			break;
		case 18:
			infoOut.m_sizeOfSchemas += 0x40; infoOut.m_numSolverResults += 2; infoOut.m_numSolverElemTemps += 2;
			atom = hkAddByteOffsetConst(atom, 0x28);
			continue;
		case 19:
			infoOut.m_sizeOfSchemas += 0xc0; infoOut.m_numSolverResults += 6; infoOut.m_numSolverElemTemps += 6;
			atom = hkAddByteOffsetConst(atom, 0x60);
			continue;
		case 20:
			infoOut.m_sizeOfSchemas += 0x40; infoOut.m_numSolverResults += 1; infoOut.m_numSolverElemTemps += 1;
			atom = hkAddByteOffsetConst(atom, 0x40);
			continue;
		case 28:
			infoOut.m_sizeOfSchemas += 0x70; infoOut.m_numSolverElemTemps += 2;
			atom = hkAddByteOffsetConst(atom, 0x30);
			continue;
		case 3:
			atom = hkAddByteOffsetConst(atom, 0x30);
			continue;
		case 2:
			atom = hkAddByteOffsetConst(atom, 0x90);
			continue;
		case 4:
			atom = hkAddByteOffsetConst(atom, 0x70);
			continue;
		case 1:
			return;
		case 30:
		case 31:
		case 32:
		case 33:
		case 34:
			return;
		case 27:
		case 29:
		default:
			skipAdvance = true;
			break;
		}
		if (!skipAdvance)
			atom = hkAddByteOffsetConst(atom, 0x10);
	}
}
}   // namespace f4m_1419c83b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
