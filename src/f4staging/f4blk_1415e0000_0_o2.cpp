// src/f4staging/f4blk_1415e0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1415e0000
namespace f4m_1415e0000 {
// src: PC_PDB_2019 0x1415e0000
struct hkContainerHeapAllocator
{
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hkcdStaticMeshTreeBase
{
public:
	bool commitFilterChanges(hkArray<unsigned int, hkContainerHeapAllocator>& arr) const;
};

struct Holder_1415e0000
{
	char m_pad0[8];
	char* m_p8;
	char m_pad10[0x10];
};

// src: PC_PDB_2019 0x1415e0000
bool Commit_1415e0000(Holder_1415e0000* pThis)
{
	hkcdStaticMeshTreeBase* pBase = (hkcdStaticMeshTreeBase*)(*(char**)(pThis->m_p8 + 0x60) + 0x10);
	return pBase->commitFilterChanges(*(hkArray<unsigned int, hkContainerHeapAllocator>*)((char*)pThis + 0x10));
}
}   // namespace f4m_1415e0000

// @f4 0x1415e0020
namespace f4m_1415e0020 {
// src: PC_PDB_2019 0x1415e0020 (HalfEdge::compare)
struct HalfEdge_1415e0020 {
    int m_va;
    int m_vb;
    int m_e;
    int FUN_1415e0020(const HalfEdge_1415e0020& other) const;
};

int HalfEdge_1415e0020::FUN_1415e0020(const HalfEdge_1415e0020& other) const
{
    if (m_va < other.m_va) return -1;
    if (m_va > other.m_va) return 1;
    if (m_vb < other.m_vb) return -1;
    return m_vb > other.m_vb ? 1 : 0;
}
}   // namespace f4m_1415e0020
