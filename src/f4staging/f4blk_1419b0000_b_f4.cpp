// src/f4staging/f4blk_1419b0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1419bbc50
namespace f4m_1419bbc50 {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x1419bbc50
extern unsigned int DAT_145b02960;

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(DAT_145b02960);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char* m_pBlockEnd;
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

template <typename K>
struct hkMapOperations
{
};

template <typename K, typename V, typename OPS>
class hkMapBase
{
public:
	void clearAndDeallocate(hkMemoryAllocator& alloc);
	~hkMapBase();

	char m_pad[0x10];
};

template <typename K, typename V, typename OPS>
class hkLocalPointerMap_1419bbc50 : public hkMapBase<K, V, OPS>
{
public:
	void* m_pStorage;
	int m_iNumBytes;

	~hkLocalPointerMap_1419bbc50()
	{
		this->clearAndDeallocate(DAT_14382a4d0);
		hkLifoAllocator::free(m_pStorage, m_iNumBytes);
		this->clearAndDeallocate(DAT_14382a4d0);
	}
};

template class hkLocalPointerMap_1419bbc50<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >;
}   // namespace f4m_1419bbc50
