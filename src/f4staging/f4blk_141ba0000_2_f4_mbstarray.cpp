// src/f4staging/f4blk_141ba0000_2_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "NiRefObject.h"

// @f4 0x141ba2430
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141ba2430 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForRead();
	void UnlockRead();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>)
template <class T>
struct BSAutoLockReadLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForRead(); }
	static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T* QData() { return static_cast<T*>(this->data); }
	T& operator[](unsigned int uiIndex) { return QData()[uiIndex]; }

	unsigned int AddUninitializedItem()
	{
		unsigned int uiCapacity = this->capacity;
		BSTArrayAllocatorFunctor<Allocator> functor(this);
		return AddUninitialized(functor, uiCapacity, sizeof(T));
	}
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class NiRTTI;
extern const NiRTTI DAT_145c08ec0;   // the RTTI GetRTTI() is compared with (NiNode's)

class NiTimeController;
class NiCollisionObject;

template <class T>
class NiPointer
{
public:
	operator T*() const { return m_pObject; }
	T* m_pObject;
};

class NiExtraData;

// The extra data block of an NiObjectNET: a BSTArray of entries guarded by a read-write lock.
struct NiExtraDataContainer
{
	BSTArray<NiExtraData*> kExtra;   // 00
	mutable BSReadWriteLock kLock;   // 18

	unsigned int GetSize() const
	{
		BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(kLock);
		return kExtra.size;
	}
};

class NiObject : public NiRefObject
{
public:
	virtual const NiRTTI* GetRTTI() const;   // +0x10
};

class NiObjectNET : public NiObject
{
public:
	NiTimeController* GetControllers() const { return m_spControllers; }
	unsigned short GetExtraDataSize() const
	{
		return m_pExtra ? (unsigned short)m_pExtra->GetSize() : 0;
	}

	void* m_kName;                                   // 10
	NiPointer<NiTimeController> m_spControllers;     // 18
	NiExtraDataContainer* m_pExtra;                  // 20
};

class NiAVObject : public NiObjectNET
{
public:
	NiCollisionObject* GetCollisionObject() const { return m_spCollisionObject; }

	unsigned char pad28[0x100 - 0x28];
	NiPointer<NiCollisionObject> m_spCollisionObject;   // 100
	unsigned char pad108[0x120 - 0x108];
};

template <class T, class TAlloc>
class NiTArray
{
public:
	virtual ~NiTArray();
	unsigned int GetSize() const { return m_usSize; }
	T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

	T* m_pBase;
	unsigned short m_usMaxSize;
	unsigned short m_usSize;
	unsigned short m_usESize;
	unsigned short m_usGrowBy;
};
template <class T> class NiTNewInterface {};
template <class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {};

class NiNode : public NiAVObject
{
public:
	unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
	NiAVObject* GetAt(unsigned int i) const { return m_kChildren.GetAt(i); }

	NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 120
	uint32_t DirtyState;                                  // 138
	float fMeshLODFadeAmount;                             // 13c
};

namespace
{
	struct ChildBoneAccum
	{
		short sParent;                  // 00
		short sFirstChild;              // 02
		unsigned short usNumChildren;   // 04
		short sNextSibling;             // 06
		const NiNode* pNode;            // 08
		bool bRequired;                 // 10
		bool bChildRequired;            // 11
		bool bDescendantRequired;       // 12
	};

	inline bool IsSimpleNode(const NiNode* apNode)
	{
		return !apNode->GetControllers() && !apNode->GetCollisionObject() && !apNode->GetExtraDataSize();
	}

	// src: PC_PDB_2019 0x141ba2430
	void TraverseChildGraph(BSScrapArray<ChildBoneAccum>& arBoneAccumA, int aiParent, const NiNode* apNode)
	{
		int iPrevSibling = -1;
		const unsigned int uiCount = apNode->GetArrayCount();
		for (unsigned int i = 0; i < uiCount; ++i)
		{
			NiAVObject* pChild = apNode->GetAt(i);
			if (!pChild)
				continue;

			if (pChild->GetRTTI() == &DAT_145c08ec0)
			{
				const NiNode* pChildNode = static_cast<const NiNode*>(pChild);
				bool bRequired = !IsSimpleNode(pChildNode);

				unsigned int uiIndex = arBoneAccumA.AddUninitializedItem();
				ChildBoneAccum& kAccum = arBoneAccumA[uiIndex];
				kAccum.sFirstChild = -1;
				kAccum.sNextSibling = -1;
				kAccum.sParent = (short)aiParent;
				kAccum.pNode = pChildNode;
				kAccum.bRequired = bRequired;
				kAccum.usNumChildren = 0;
				kAccum.bChildRequired = false;
				kAccum.bDescendantRequired = false;

				if (aiParent >= 0)
				{
					ChildBoneAccum& kParent = arBoneAccumA[aiParent];
					if (kParent.usNumChildren++ == 0)
						kParent.sFirstChild = (short)uiIndex;
				}
				if (iPrevSibling >= 0)
					arBoneAccumA[iPrevSibling].sNextSibling = (short)uiIndex;
				iPrevSibling = uiIndex;

				TraverseChildGraph(arBoneAccumA, uiIndex, pChildNode);

				if (!bRequired)
					continue;
			}

			if (aiParent >= 0)
			{
				arBoneAccumA[aiParent].bChildRequired = true;
				for (int iAncestor = arBoneAccumA[aiParent].sParent; iAncestor >= 0; iAncestor = arBoneAccumA[iAncestor].sParent)
					arBoneAccumA[iAncestor].bDescendantRequired = true;
			}
		}
	}
}
}   // namespace f4m_141ba2430
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
