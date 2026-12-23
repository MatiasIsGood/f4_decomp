// src/f4staging/f4blk_142700000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14270ffd0
namespace f4m_14270ffd0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;  // the MemoryManager singleton
extern unsigned int DAT_1438cce00;   // its initialisation state (2 = ready)

class ScrapHeap
{
public:
	void* Allocate(size_t auiSize, size_t auiAlignment);
};

class MemoryManager
{
public:
	__forceinline static MemoryManager& GetSingleton()
	{
		if (DAT_1438cce00 != 2)
			UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
		return DAT_1438cc980;
	}
	ScrapHeap* GetThreadScrapHeap();

protected:
	static void UpdateInitState(char* apManager, unsigned int* apState);
};

class BSFixedString;
struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript
{
	class StructTypeInfo;
	class ObjectTypeInfo;
}

template <class T, class R> class BSTSmartPointer
{
public:
	T* pPtr;
};

template <class K, class V> class BSTScrapHashMap
{
public:
	BSTScrapHashMap();

	__forceinline static void* operator new(size_t auiSize)
	{
		ScrapHeap* pHeap = MemoryManager::GetSingleton().GetThreadScrapHeap();
		ScrapHeap** pBlock = (ScrapHeap**)pHeap->Allocate(auiSize + 8, 8);
		if (pBlock)
		{
			*pBlock = pHeap;
			++pBlock;
		}
		return pBlock;
	}
	static void operator delete(void*) {}

	char pad[0x30];
};

namespace BSScript
{
	namespace Internal
	{
		class WritableTypeTable
		{
		public:
			BSTScrapHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> >& GetStructMap();

			BSTScrapHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> >* pObjTypeMap;
			BSTScrapHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> >* pStructTypeMap;
		};

		// src: PC_PDB_2019 0x14270ffd0
		BSTScrapHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> >& WritableTypeTable::GetStructMap()
		{
			if (!pStructTypeMap)
				pStructTypeMap = new BSTScrapHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> >;
			return *pStructTypeMap;
		}
	}
}
}   // namespace f4m_14270ffd0
