// src/f4staging/f4blk_141320000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141324f70
namespace f4m_141324f70 {
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
	static void Acquire(T* apPtr) { _InterlockedIncrement(&apPtr->uiRefCount); }
	static void Release(T* apPtr)
	{
		if (_InterlockedDecrement(&apPtr->uiRefCount) == 0)
		{
			apPtr->DeleteThis(1);
		}
	}
};

template <class T, template <class> class RM = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	~BSTSmartPointer()
	{
		if (pPtr)
		{
			RM<T>::Release(pPtr);
		}
	}
	BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(0)
	{
		T* pNew = aRhs.pPtr;
		if (pNew)
		{
			RM<T>::Acquire(pNew);
			pPtr = pNew;
		}
	}
	T* operator->() const { return pPtr; }
	operator bool() const { return pPtr != 0; }
	T* pPtr;
};

namespace BSScript
{

class StructTypeInfo
{
public:
	virtual void DeleteThis(unsigned int auiFlags);
	volatile long uiRefCount;
};

class Struct
{
public:
	BSSpinLock kStructLock;
	uint32_t uiRefCount;
	uint32_t uiFlags;
	BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> spType;

	BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> GetType() const
	{
		return spType;
	}
};

class IVirtualMachine;

class TypeInfo
{
public:
	enum RawType
	{
		kNone = 0,
		kObject = 1,
		kString = 2,
		kInt = 3,
		kFloat = 4,
		kBool = 5,
		kVar = 6,
		kStruct = 7
	};

	union Data
	{
		RawType eRawType;
		void* pComplexType;
		uintptr_t uiRaw;
	};

	TypeInfo(RawType aeType)
	{
		kData.uiRaw = 0;
		kData.eRawType = aeType;
	}
	TypeInfo(const BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>& aspType, bool abArray);

	Data kData;
};

class Variable
{
public:
	Variable(const TypeInfo& arType) : kType(arType), uiValue(0) {}
	void FromStruct(const BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount>& aspStruct);

	TypeInfo kType;
	uint64_t uiValue;
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount> >
{
	static Variable CreateVarFromValue(const BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount>& aValue, IVirtualMachine& arVM);
};

// src: PC_PDB_2019 0x141324f70
Variable TypeTraits<BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount> >::CreateVarFromValue(const BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount>& aValue, IVirtualMachine& arVM)
{
	TypeInfo ptype(TypeInfo::kStruct);
	if (aValue)
	{
		BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> structType(aValue->GetType());
		ptype = TypeInfo(structType, false);
	}
	Variable kResult(ptype);
	kResult.FromStruct(aValue);
	return kResult;
}

}
}   // namespace f4m_141324f70
