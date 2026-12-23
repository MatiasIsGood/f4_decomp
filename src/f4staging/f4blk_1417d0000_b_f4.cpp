// src/f4staging/f4blk_1417d0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417dbb30
namespace f4m_1417dbb30 {
class hkObjectResource;
class hkDataObject;
class hkTypeInfoRegistry;

// Havok 2014.1 hkClassNameRegistry.h
class hkClassNameRegistry : public hkReferencedObject
{
};

// Copier (hkDataObjectUtil.cpp): turns an hkDataObject tree into native objects.
struct Copier
{
	__forceinline Copier(const hkClassNameRegistry* classReg, hkBool32 destroyOnCopy)
		: m_doneObjectIndex(-1), m_classReg(classReg), m_vtableReg(0), m_pass(1), m_destroyOnCopy(destroyOnCopy)
	{
	}
	~Copier();

	hkObjectResource* toObject(const hkDataObject& src, const hkTypeInfoRegistry* typeReg);

	hkArray<void*> m_allocations;
	hkArray<void*> m_pendingObjects;
	hkPointerMap<const void*, void*> m_copyFromOriginal;
	int m_doneObjectIndex;
	hkPointerMap<const void*, int> m_classIndexFromName;
	hkArray<void*> m_exports;
	hkArray<void*> m_imports;
	hkRefPtr<const hkClassNameRegistry> m_classReg;
	void* m_vtableReg;
	int m_pass;
	hkBool32 m_destroyOnCopy;
};

// Havok 2014.1 hkDataObjectUtil.h
namespace hkDataObjectUtil
{
	hkObjectResource* __cdecl toObjectWithRegistry(const hkDataObject& src, const hkClassNameRegistry* classReg, const hkTypeInfoRegistry* typeReg, hkBool32 destroyOnCopy);
}

// src: PC_PDB_2019 0x1417dbb30
hkObjectResource* __cdecl hkDataObjectUtil::toObjectWithRegistry(const hkDataObject& src, const hkClassNameRegistry* classReg, const hkTypeInfoRegistry* typeReg, hkBool32 destroyOnCopy)
{
	Copier copier(classReg, destroyOnCopy);
	return copier.toObject(src, typeReg);
}
}   // namespace f4m_1417dbb30
