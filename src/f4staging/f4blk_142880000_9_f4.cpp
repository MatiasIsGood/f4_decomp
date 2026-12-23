// src/f4staging/f4blk_142880000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142889050
namespace f4m_142889050 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// NiPointer as the constructor below uses it: built from a pointer (counted) and assigned one with the counting
// assignment. A separate name so the unit keeps the one NiPointer definition the other sources use.
template <class T>
class NiPointerCounted : public NiPointer<T>
{
public:
	NiPointerCounted(T* a_object = 0)
	{
		this->m_object = a_object;
		if (this->m_object) {
			_InterlockedIncrement(&this->m_object->m_refCount);
		}
	}

	NiPointerCounted& operator=(T* a_object)
	{
		if (this->m_object != a_object) {
			if (a_object) {
				_InterlockedIncrement(&a_object->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// The base part, built by its constructor FUN_1427bb950.
struct __declspec(novtable) BSShaderProperty
{
	BSShaderProperty() { FUN_1427bb950(); }
	virtual ~BSShaderProperty();
	void FUN_1427bb950();

	uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;  // 08-3F
	uint64_t unk40, unk48, unk50, unk58, unk60, unk68;         // 40-6F
};

// src: RTTI (??_7BSDistantTreeShaderProperty@@6B@, the vtable this constructor installs)
struct BSDistantTreeShaderProperty : BSShaderProperty
{
	BSDistantTreeShaderProperty();
	virtual ~BSDistantTreeShaderProperty();

	unsigned int m_unk70;  // 70
	NiPointerCounted<NiRefObject> m_object78;  // 78
	void* m_unk80;  // 80
};

// Sets the value at +0x70 to 0x4b, assigns null to the pointer at +0x78 (it starts null), clears the field at +0x80.
BSDistantTreeShaderProperty::BSDistantTreeShaderProperty()
{
	m_unk70 = 0x4b;
	m_object78 = 0;
	m_unk80 = 0;
}
}   // namespace f4m_142889050

// @f4 0x142889ef0
namespace f4m_142889ef0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiTexture
{
public:
    virtual ~NiTexture();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
    void Reset()
    {
        T* old = m_pObject;
        if (old)
        {
            m_pObject = 0;
            if (AtomicDecrement(&old->m_uiRefCount) == 0) old->DeleteThis();
        }
    }
    ~NiPointer()
    {
        T* old = m_pObject;
        if (old && AtomicDecrement(&old->m_uiRefCount) == 0) old->DeleteThis();
    }
};

class BSShaderMaterial
{
public:
    virtual ~BSShaderMaterial();
    char pad08[0x30];
};

// src: PC_PDB_2019 0x142889ef0
class BSWaterShaderMaterial : public BSShaderMaterial
{
public:
    virtual ~BSWaterShaderMaterial();
    NiPointer<NiTexture> spStaticReflectionMap;
    NiPointer<NiTexture> spNormalMap01;
    NiPointer<NiTexture> spNormalMap02;
    NiPointer<NiTexture> spNormalMap03;
};

BSWaterShaderMaterial::~BSWaterShaderMaterial()
{
    spStaticReflectionMap.Reset();
    spNormalMap01.Reset();
    spNormalMap02.Reset();
    spNormalMap03.Reset();
}
}   // namespace f4m_142889ef0
