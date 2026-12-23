// src/f4staging/f4blk_142850000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x14285f3a0
namespace f4m_14285f3a0 {
// src: Gamebryo (NiPointer: an intrusive reference-counting smart pointer)
template <class T> class NiPointer
{
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& ptr) : m_pObject(ptr.m_pObject)
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    bool operator==(const NiPointer& ptr) const { return m_pObject == ptr.m_pObject; }

protected:
    T* m_pObject;
};

class BSFadeNode : public NiRefObject
{
};

class BSPointerAllocator
{
public:
    void Deallocate(void* pvMem);
};

template <class T> class NiTPointerAllocator : public BSPointerAllocator
{
};

typedef void* NiTListIterator;

template <class T> class NiTListItem
{
public:
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

// src: Gamebryo (NiTListBase / NiTPointerListBase: a doubly linked list of pointers)
template <class TheAllocator, class T> class NiTListBase
{
public:
    NiTListIterator GetHeadPos() const { return m_pkHead; }
    const T& GetNext(NiTListIterator& kPos) const
    {
        const T& element = ((NiTListItem<T>*)kPos)->m_element;
        kPos = ((NiTListItem<T>*)kPos)->m_pkNext;
        return element;
    }

protected:
    struct AntiBloatAllocator : public TheAllocator
    {
        unsigned int m_uiCount;
    };

    void DeleteItem(NiTListItem<T>* pkItem)
    {
        pkItem->m_element = 0;
        m_kAllocator.Deallocate(pkItem);
    }

    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    AntiBloatAllocator m_kAllocator;
};

template <class TheAllocator, class T> class NiTPointerListBase : public NiTListBase<TheAllocator, T>
{
public:
    NiTListIterator FindPos(const T& element, NiTListIterator kStart = 0) const
    {
        if (kStart == 0)
            kStart = GetHeadPos();

        while (kStart)
        {
            NiTListIterator kPos = kStart;
            if (element == GetNext(kStart))
                return kPos;
        }
        return 0;
    }

    T RemoveHead()
    {
        NiTListItem<T>* pkNode = m_pkHead;
        m_pkHead = m_pkHead->m_pkNext;
        if (m_pkHead)
            m_pkHead->m_pkPrev = 0;
        else
            m_pkTail = 0;

        T element = pkNode->m_element;
        DeleteItem(pkNode);
        m_kAllocator.m_uiCount--;
        return element;
    }

    T RemoveTail()
    {
        NiTListItem<T>* pkNode = m_pkTail;
        m_pkTail = m_pkTail->m_pkPrev;
        if (m_pkTail)
            m_pkTail->m_pkNext = 0;
        else
            m_pkHead = 0;

        T element = pkNode->m_element;
        DeleteItem(pkNode);
        m_kAllocator.m_uiCount--;
        return element;
    }

    T RemovePos(NiTListIterator& kPos)
    {
        NiTListItem<T>* pkNode = (NiTListItem<T>*)kPos;

        if (pkNode == m_pkHead)
        {
            kPos = pkNode->m_pkNext;
            return RemoveHead();
        }
        if (pkNode == m_pkTail)
        {
            kPos = 0;
            return RemoveTail();
        }

        NiTListItem<T>* pkPrev = pkNode->m_pkPrev;
        NiTListItem<T>* pkNext = pkNode->m_pkNext;
        kPos = pkNext;
        if (pkPrev)
            pkPrev->m_pkNext = pkNext;
        if (pkNext)
            pkNext->m_pkPrev = pkPrev;

        T element = pkNode->m_element;
        DeleteItem(pkNode);
        m_kAllocator.m_uiCount--;
        return element;
    }

    T Remove(const T& element);
};

// NiTPointerListBase::Remove: removes the first item equal to element and returns it (or element itself when absent).
// src: PC_PDB_2019 0x14285f3a0
template <class TheAllocator, class T> T NiTPointerListBase<TheAllocator, T>::Remove(const T& element)
{
    NiTListIterator kPos = FindPos(element);
    return kPos ? RemovePos(kPos) : element;
}

template class NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode> >;
}   // namespace f4m_14285f3a0

// @f4 0x14285f730
namespace f4m_14285f730 {
// NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode>>::RemoveHead
// src: PC_PDB_2019 0x14285f730
// src: Fallout 3 twin NiTPointerListBase::RemoveHead (f3_decomp staging/blk_00b60000_o2.cpp), CC0

class BSFadeNode : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount() { unsigned int uiCount = _InterlockedDecrement((long*)&m_uiRefCount); if (!uiCount) DeleteThis(); }
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	NiPointer(const NiPointer& arPtr)
	{
		T* p = arPtr.m_pObject;
		m_pObject = p;
		if (p)
			p->IncRefCount();
		m_pObject = p;
	}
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
	NiPointer& operator=(const NiPointer& arPtr)
	{
		if (m_pObject != arPtr.m_pObject)
		{
			if (arPtr.m_pObject)
				arPtr.m_pObject->IncRefCount();
			T* pOld = m_pObject;
			m_pObject = arPtr.m_pObject;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	T* m_pObject;
};

class BSPointerAllocator
{
public:
	void Deallocate(void* apPointer);
};

template <class T>
class NiTPointerAllocator : public BSPointerAllocator
{
};

template <class T>
class NiTListItem
{
public:
	NiTListItem* m_pkNext;
	NiTListItem* m_pkPrev;
	T m_element;
};

template <class TheAllocator, class T>
class NiTListBase
{
public:
	class AntiBloatAllocator : public TheAllocator
	{
	public:
		unsigned int m_uiCount;
	};

	NiTListItem<T>* m_pkHead;
	NiTListItem<T>* m_pkTail;
	AntiBloatAllocator m_kAllocator;
};

template <class TheAllocator, class T>
class NiTPointerListBase : public NiTListBase<TheAllocator, T>
{
public:
	T RemoveHead();
	void DeleteItem(NiTListItem<T>* pkItem)
	{
		pkItem->m_element = 0;
		this->m_kAllocator.Deallocate(pkItem);
	}
};

template <class TheAllocator, class T>
T NiTPointerListBase<TheAllocator, T>::RemoveHead()
{
	NiTListItem<T>* pkNode = this->m_pkHead;
	this->m_pkHead = pkNode->m_pkNext;
	if (this->m_pkHead)
		this->m_pkHead->m_pkPrev = 0;
	else
		this->m_pkTail = 0;
	T element = pkNode->m_element;
	DeleteItem(pkNode);
	this->m_kAllocator.m_uiCount--;
	return element;
}

template NiPointer<BSFadeNode> NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode> >::RemoveHead();
}   // namespace f4m_14285f730

// @f4 0x14285f7b0
namespace f4m_14285f7b0 {
// src: PC_PDB_2019 (BSFadeNode derives from NiRefObject)
class BSFadeNode : public NiRefObject
{
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = apObject;
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        return operator=(arPtr.m_pObject);
    }

    bool operator==(const NiPointer& arOther) const
    {
        return m_pObject == arOther.m_pObject;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (NiTListItem<T>)
template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

// src: PC_PDB_2019 (NiTPointerAllocator<T>)
template <class T>
class NiTPointerAllocator
{
public:
    struct AllocNode
    {
        AllocNode* m_pkNext;
        void* m_pkData;
        T m_element;
    };

    void Deallocate(void* apDel)
    {
        AllocNode* pNode = static_cast<AllocNode*>(apDel);
        pNode->m_pkNext = m_pkFreeList;
        m_pkFreeList = pNode;
    }

    AllocNode* m_pkFreeList;
};

// src: PC_PDB_2019 (NiTPointerListBase)
template <class TAllocator, class T>
class NiTPointerListBase
{
public:
    T Remove(const T& arElement);
    T RemovePos(void*& akPos);

    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    unsigned int m_uiCount;
    TAllocator m_kAllocator;
};

// src: PC_PDB_2019 0x14285f860
template <class TAllocator, class T>
T NiTPointerListBase<TAllocator, T>::RemovePos(void*& akPos)
{
    NiTListItem<T>* pItem = static_cast<NiTListItem<T>*>(akPos);
    if (!pItem)
        return T();

    if (pItem == m_pkHead)
    {
        m_pkHead = pItem->m_pkNext;
        if (m_pkHead)
            m_pkHead->m_pkPrev = 0;
        else
            m_pkTail = 0;
    }
    else if (pItem == m_pkTail)
    {
        m_pkTail = pItem->m_pkPrev;
        if (m_pkTail)
            m_pkTail->m_pkNext = 0;
        else
            m_pkHead = 0;
    }
    else
    {
        if (pItem->m_pkPrev)
            pItem->m_pkPrev->m_pkNext = pItem->m_pkNext;
        if (pItem->m_pkNext)
            pItem->m_pkNext->m_pkPrev = pItem->m_pkPrev;
    }

    akPos = pItem->m_pkNext;
    T kElement = pItem->m_element;
    pItem->m_element = 0;
    --m_uiCount;
    m_kAllocator.Deallocate(pItem);
    return kElement;
}

// src: PC_PDB_2019 0x14285f3a0
template <class TAllocator, class T>
T NiTPointerListBase<TAllocator, T>::Remove(const T& arElement)
{
    NiTListItem<T>* pItem = m_pkHead;
    while (pItem)
    {
        if (pItem->m_element == arElement)
        {
            if (pItem == m_pkHead)
            {
                m_pkHead = pItem->m_pkNext;
                if (m_pkHead)
                    m_pkHead->m_pkPrev = 0;
                else
                    m_pkTail = 0;
            }
            else if (pItem == m_pkTail)
            {
                m_pkTail = pItem->m_pkPrev;
                if (m_pkTail)
                    m_pkTail->m_pkNext = 0;
                else
                    m_pkHead = 0;
            }
            else
            {
                if (pItem->m_pkPrev)
                    pItem->m_pkPrev->m_pkNext = pItem->m_pkNext;
                if (pItem->m_pkNext)
                    pItem->m_pkNext->m_pkPrev = pItem->m_pkPrev;
            }

            T kResult = pItem->m_element;
            pItem->m_element = 0;
            --m_uiCount;
            m_kAllocator.Deallocate(pItem);
            return kResult;
        }
        pItem = pItem->m_pkNext;
    }
    return T();
}

// src: PC_PDB_2019 (NiTPointerList)
template <class T>
class NiTPointerList : public NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, T>
{
};

// src: PC_PDB_2019 (FadeNodeListT)
template <class T>
class FadeNodeListT : public NiTPointerList<T>
{
public:
    void RemoveItem(BSFadeNode* apItem, void* akIterator);
};

// src: PC_PDB_2019 0x14285f7b0
template <>
void FadeNodeListT<NiPointer<BSFadeNode> >::RemoveItem(BSFadeNode* apItem, void* akIterator)
{
    if (akIterator != 0)
        RemovePos(akIterator);
    else
        Remove(apItem);
}
}   // namespace f4m_14285f7b0

// @f4 0x14285f950
namespace f4m_14285f950 {
// NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode>>::RemoveTail
// src: PC_PDB_2019 0x14285f950
// src: New Vegas twin NiTPointerListBase::RemoveTail (fnv_decomp staging/blk_00c20000_od_ob1_variant.cpp), CC0

class BSFadeNode : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount() { unsigned int uiCount = _InterlockedDecrement((long*)&m_uiRefCount); if (!uiCount) DeleteThis(); }
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	NiPointer(const NiPointer& arPtr)
	{
		T* p = arPtr.m_pObject;
		m_pObject = p;
		if (p)
			p->IncRefCount();
		m_pObject = p;
	}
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
	NiPointer& operator=(const NiPointer& arPtr)
	{
		if (m_pObject != arPtr.m_pObject)
		{
			if (arPtr.m_pObject)
				arPtr.m_pObject->IncRefCount();
			T* pOld = m_pObject;
			m_pObject = arPtr.m_pObject;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	T* m_pObject;
};

class BSPointerAllocator
{
public:
	void Deallocate(void* apPointer);
};

template <class T>
class NiTPointerAllocator : public BSPointerAllocator
{
};

template <class T>
class NiTListItem
{
public:
	NiTListItem* m_pkNext;
	NiTListItem* m_pkPrev;
	T m_element;
};

template <class TheAllocator, class T>
class NiTListBase
{
public:
	class AntiBloatAllocator : public TheAllocator
	{
	public:
		unsigned int m_uiCount;
	};

	NiTListItem<T>* m_pkHead;
	NiTListItem<T>* m_pkTail;
	AntiBloatAllocator m_kAllocator;
};

template <class TheAllocator, class T>
class NiTPointerListBase : public NiTListBase<TheAllocator, T>
{
public:
	T RemoveTail();
	void DeleteItem(NiTListItem<T>* pkItem)
	{
		pkItem->m_element = 0;
		this->m_kAllocator.Deallocate(pkItem);
	}
};

template <class TheAllocator, class T>
T NiTPointerListBase<TheAllocator, T>::RemoveTail()
{
	NiTListItem<T>* pkNode = this->m_pkTail;
	this->m_pkTail = pkNode->m_pkPrev;
	if (this->m_pkTail)
		this->m_pkTail->m_pkNext = 0;
	else
		this->m_pkHead = 0;
	T element = pkNode->m_element;
	DeleteItem(pkNode);
	this->m_kAllocator.m_uiCount--;
	return element;
}

template NiPointer<BSFadeNode> NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode> >::RemoveTail();
}   // namespace f4m_14285f950
