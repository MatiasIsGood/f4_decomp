// src/f4staging/f4blk_140050000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x14005d190
#pragma push_macro("NIOBJ_VSLOT")
namespace f4m_14005d190 {
class bhkWorld;

template <class T>
class NiPointer
{
public:
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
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

#define NIOBJ_VSLOT(n) virtual void VirtualSlot##n();

// NiObject: slots 2..39 (0x10..0x138) are not modelled by name here.
class NiObject : public NiRefObject
{
public:
    NIOBJ_VSLOT(02) NIOBJ_VSLOT(03) NIOBJ_VSLOT(04) NIOBJ_VSLOT(05) NIOBJ_VSLOT(06) NIOBJ_VSLOT(07)
    NIOBJ_VSLOT(08) NIOBJ_VSLOT(09) NIOBJ_VSLOT(10) NIOBJ_VSLOT(11) NIOBJ_VSLOT(12) NIOBJ_VSLOT(13)
    NIOBJ_VSLOT(14) NIOBJ_VSLOT(15) NIOBJ_VSLOT(16) NIOBJ_VSLOT(17) NIOBJ_VSLOT(18) NIOBJ_VSLOT(19)
    NIOBJ_VSLOT(20) NIOBJ_VSLOT(21) NIOBJ_VSLOT(22) NIOBJ_VSLOT(23) NIOBJ_VSLOT(24) NIOBJ_VSLOT(25)
    NIOBJ_VSLOT(26) NIOBJ_VSLOT(27) NIOBJ_VSLOT(28) NIOBJ_VSLOT(29) NIOBJ_VSLOT(30) NIOBJ_VSLOT(31)
    NIOBJ_VSLOT(32) NIOBJ_VSLOT(33) NIOBJ_VSLOT(34) NIOBJ_VSLOT(35) NIOBJ_VSLOT(36) NIOBJ_VSLOT(37)
    NIOBJ_VSLOT(38) NIOBJ_VSLOT(39)
};

class NiAVObject;
class NiCollisionObject : public NiObject
{
public:
    virtual void SetSceneGraphObject(NiAVObject* apSceneObject);   // slot 40 (+0x140)
    NIOBJ_VSLOT(41) NIOBJ_VSLOT(42) NIOBJ_VSLOT(43) NIOBJ_VSLOT(44) NIOBJ_VSLOT(45)

    NiAVObject* pSceneObject;   // 10
};

class NiAVObject : public NiObject
{
public:
    void SetCollisionObject(NiCollisionObject* apCollisionObject)
    {
        spCollisionObject = apCollisionObject;
        if (spCollisionObject && spCollisionObject->pSceneObject != this)
            spCollisionObject->SetSceneGraphObject(this);
    }

    char pad010[0x100 - 0x10];
    NiPointer<NiCollisionObject> spCollisionObject;   // 100
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    virtual void AddToWorld(bhkWorld& arWorld);   // slot 46 (+0x170)
    virtual void RemoveFromWorld();               // slot 47 (+0x178)
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };

    template <class Container, class Functor>
    ForEachResult ForEach(Container& arContainer, Functor& arFunctor)
    {
        ForEachResult eResult = kContinue;
        typename Container::iterator itBegin = arContainer.begin();
        typename Container::iterator& it = itBegin;
        for (typename Container::iterator itEnd = arContainer.end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != kContinue)
                break;
        }
        return eResult;
    }
}

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }

    T* pItem;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
    void clear()
    {
        if (this->data)
        {
            T* p = (T*)this->data;
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i, ++p)
                p->~T();
            size = 0;
        }
    }
};

typedef BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> CollisionArray_14005d190;

// <lambda_99ec5571844cefe39206f0680e2ecd46> (CellHfCollision::Kill's second pass): unlink each scene object from its
// collision object
struct Lambda_14005d190
{
    BSContainer::ForEachResult operator()(NiPointer<bhkNPCollisionObject>& arspObject) const
    {
        NiAVObject* pSceneObject = arspObject->pSceneObject;
        if (pSceneObject)
            pSceneObject->SetCollisionObject(0);
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x14005d190
// BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>::ForEach<<lambda_99ec5571844cefe39206f0680e2ecd46> >
BSContainer::ForEachResult FUN_14005d190(CollisionArray_14005d190& arArray, const Lambda_14005d190& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    CollisionArray_14005d190::iterator itBegin = arArray.begin();
    CollisionArray_14005d190::iterator& it = itBegin;
    for (CollisionArray_14005d190::iterator itEnd = arArray.end(); it != itEnd; ++it)
    {
        eResult = arFunctor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_14005d190
#pragma pop_macro("NIOBJ_VSLOT")

// @f4 0x14005d5b0
namespace f4m_14005d5b0 {
// src: PC_PDB_2019 0x14005d5b0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x14005d5b0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

class RefHolder_14005d5b0
{
public:
	hkReferencedObject* m_p;

	~RefHolder_14005d5b0()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem_14005d5b0
{
	char m_head[0x20];
	hkStringPtr m_str;
	char m_mid[0x30];
	RefHolder_14005d5b0 m_ref;
};

template void hkArrayUtil::destruct<Elem_14005d5b0>(Elem_14005d5b0* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_14005d5b0
