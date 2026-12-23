// src/f4staging/f4blk_1402f0000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <math.h>

// @f4 0x1402fdd10
namespace f4m_1402fdd10 {
class NiRTTI;
class NiCloningProcess;

// src: PC_PDB_2019 (NiObject: GetRTTI is the third virtual; Clone is a public non-virtual member, 0x141b94be0)
class NiObject : public NiRefObject
{
public:
	virtual const NiRTTI* GetRTTI() const;   // +0x10

	NiObject* Clone(NiCloningProcess& arCloning);
};

class NiObjectNET : public NiObject
{
public:
	uint8_t pad10[0x30 - 0x10];
};

// Only the local transform's scale (+0x6c) is used here.
class NiAVObject : public NiObjectNET
{
public:
	uint8_t pad30[0x6c - 0x30];
	float fLocalScale;   // 6c: m_kLocal.m_fScale
};

class NiNode : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	NiPointer& operator=(T* apObject)
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRefCount();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

// Only the scale (+0x68) is used here.
class NiCloningProcess
{
public:
	uint8_t pad00[0x68];
	float fScale;   // 68
	uint8_t pad6c[0x70 - 0x6c];
};

class BSCloningProcess : public NiCloningProcess
{
public:
	uint8_t pad70[0x78 - 0x70];
};

namespace BSModelDB
{
	struct DBTraits;
}

namespace BSResource
{
	struct EntryBase
	{
		void* pVTable;
		uint32_t uiCtrl;
		volatile long iRefCount;
	};

	// src: RTTI (a base of EntryDBBase)
	struct EntryDBBaseUtil
	{
		static bool ReleaseEntryAction(EntryBase* apEntry);
	};

	template <class T_DBTraits, class T_EntryDB>
	struct EntryDBTraits
	{
		struct CArgs
		{
		};
	};

	template <class T, class T_CArgs>
	class Entry : public EntryBase
	{
	public:
		uint8_t pad10[0x20 - 0x10];
		T data;   // 20
	};

	template <class T_Entry>
	class EntryQueue
	{
	public:
		void Push(T_Entry* apEntry);

		uint32_t uiLock;
		T_Entry* pHead;
		T_Entry** ppTail;
	};

	// N rotating queues; an entry pushed with offset k lands k buckets after the current one.
	template <class T_Entry, uint32_t N>
	class EntryBucketQueue
	{
	public:
		void Push(T_Entry* apEntry, uint32_t auiOffset)
		{
			unsigned __int64 uiBucket = auiOffset + uiCurrentBucket;
			Buckets[uiBucket % N].Push(apEntry);
		}

		EntryQueue<T_Entry> Buckets[N];
		volatile uint32_t uiCurrentBucket;
	};

	template <class T_DBTraits>
	class EntryDB;

	template <class T_Entry, class T_EntryDB>
	class RHandleType;

	typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;

	template <class T_Traits>
	struct EntryDBBase : public EntryDBBaseUtil
	{
		// An entry whose last handle went away waits a full turn of the release queue.
		void Release(ModelEntry* apEntry)
		{
			if (ReleaseEntryAction(apEntry))
			{
				ReleaseQueue.Push(apEntry, 511);
			}
		}

		uint8_t pad0[0x88600];
		EntryBucketQueue<ModelEntry, 512> ReleaseQueue;
	};

	// src: RTTI (the first base of EntryDB)
	class IEntryDB
	{
	public:
		uint8_t pad0[0x100];
	};

	template <class T_DBTraits>
	class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
	{
	public:
		static EntryDB* QInstance();
	};
}

// BSResource::EntryDB<BSModelDB::DBTraits>::pinstanceS
extern BSResource::EntryDB<BSModelDB::DBTraits>* DAT_1458cd0a0;

namespace BSResource
{
	template <class T_DBTraits>
	EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
	{
		return DAT_1458cd0a0;
	}

	template <class T_Entry, class T_EntryDB>
	class RHandleType
	{
	public:
		RHandleType() : pEntry(0) {}
		RHandleType(const RHandleType& arOther)
		{
			if (arOther.pEntry)
			{
				_InterlockedIncrement(&arOther.pEntry->iRefCount);
			}
			pEntry = arOther.pEntry;
		}
		explicit RHandleType(T_Entry* apEntry)
		{
			if (apEntry)
			{
				_InterlockedIncrement(&apEntry->iRefCount);
			}
			pEntry = apEntry;
		}
		~RHandleType()
		{
			Release(pEntry);
		}

		// Takes a reference to arOther's entry; whichever reference is no longer held is released.
		// __forceinline (project rules allow it): the game inlines it; plain inline is not taken here.
		__forceinline RHandleType& operator=(const RHandleType& arOther)
		{
			T_Entry* pNew = arOther.pEntry;
			if (pNew)
			{
				_InterlockedIncrement(&pNew->iRefCount);
			}
			T_Entry* pOld = pEntry;
			if (arOther.pEntry != pOld)
			{
				pEntry = arOther.pEntry;
				Release(pOld);
			}
			else
			{
				Release(arOther.pEntry);
			}
			return *this;
		}

		T_Entry* pEntry;

	private:
		static void Release(T_Entry* apEntry)
		{
			if (apEntry)
			{
				T_EntryDB::QInstance()->Release(apEntry);
			}
		}
	};
}

namespace BSModelDB
{
	typedef BSResource::RHandleType<BSResource::ModelEntry, BSResource::EntryDB<DBTraits> > HandleType;
}

extern const NiRTTI DAT_1458e3120;   // RTTI of the node type that keeps its model handle at +0x1c8

// The cloned root's type when it keeps a reference to its model (layout reasoned: handle at +0x1c8).
class ModelNode_1402fdd10 : public NiNode
{
public:
	uint8_t pad70[0x1c8 - 0x70];
	BSModelDB::HandleType hModel;   // 1c8
};

class TESBoundObject
{
public:
	uint8_t pad00[0x68];
};

class BGSModelMaterialSwap
{
public:
	uint8_t pad00[0x40];
};

class BGSStaticCollection : public TESBoundObject, public BGSModelMaterialSwap
{
public:
	void CreateClone(NiPointer<NiAVObject>& arOutObject, BSCloningProcess& aProcess, bool abMergeShapes, bool abLOD);

protected:
	// __declspec(noalias) (project rules allow it): the game reloads hmodel from its stack slot after calls
	// instead of keeping a callee-saved copy.
	__declspec(noalias) bool GetOrCreateBaseModel(BSModelDB::HandleType& aHandle, bool abMergeShapes, bool abLOD) const;

public:
	void* pDataMap;   // a8
};

// src: PC_PDB_2019 0x1402fdd10
void BGSStaticCollection::CreateClone(NiPointer<NiAVObject>& arOutObject, BSCloningProcess& aProcess, bool abMergeShapes, bool abLOD)
{
	BSModelDB::HandleType hmodel;
	GetOrCreateBaseModel(hmodel, abMergeShapes, abLOD);

	NiAVObject* pClone = 0;
	NiNode* pBase = hmodel.pEntry->data;
	if (pBase)
	{
		pClone = static_cast<NiAVObject*>(pBase->Clone(aProcess));
		if (pClone)
		{
			pClone->fLocalScale = fabsf(aProcess.fScale);
			if (pClone->GetRTTI() == &DAT_1458e3120)
			{
				ModelNode_1402fdd10* pNode = static_cast<ModelNode_1402fdd10*>(pClone);
				pNode->hModel = hmodel;
			}
		}
	}
	arOutObject = pClone;
}
}   // namespace f4m_1402fdd10
