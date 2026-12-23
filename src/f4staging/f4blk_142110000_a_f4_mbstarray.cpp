// src/f4staging/f4blk_142110000_a_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <algorithm>
#include "BSTArray.h"

// @f4 0x14211a5d0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14211a5d0 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace Scaleform
{
namespace GFx
{
class DrawText;
}
}

template<class T, int N>
class DynamicMemoryManagementPol
{
protected:
    // src: PC_PDB_2019 0x140043110
    size_t Allocate(size_t count, T*& buffer)
    {
        const size_t limit = static_cast<size_t>(N);
        count = count > limit ? limit : count;
        buffer = static_cast<T*>(MemoryManager::Instance().Allocate(count * sizeof(T), 0, false));
        return buffer ? count : 0;
    }
};

template<class T, int N, template<class, int> class Policy>
class BSStringT : public Policy<T, N>
{
public:
    // src: PC_PDB_2019 0x140044040
    bool Set(const T* source, size_t requested = 0)
    {
        size_t length = source ? strlen(source) : 0;
        size_t count = (requested ? requested : length) + 1;
        T* oldString = pString;
        if (count > sMaxLen) {
            const size_t allocated = this->Allocate(count, pString);
            const size_t capacity = static_cast<unsigned short>(allocated <= 0xffff ? allocated : 0xffff);  // Q14: widen the clamped capacity for the length comparison.
            sMaxLen = static_cast<unsigned short>(capacity);
            count = capacity < count ? capacity : count;
        }
        if (count <= length)
            length = count - 1;

        if (pString) {
            if (source) {
                if (sMaxLen) {
                    const size_t copySize = sMaxLen < length ? sMaxLen : length;
                    if (pString < source + length && source < pString + copySize)
                        memmove_s(pString, sMaxLen, source, length);
                    else
                        memcpy_s(pString, sMaxLen, source, length);
                    pString[length] = 0;
                    sLen = static_cast<unsigned short>(length <= 0xffff ? length : 0xffff);
                } else {
                    sLen = 0;
                }
            } else if (count) {
                pString[0] = 0;
                sLen = 0;
            } else {
                pString = 0;
                sLen = 0;
                sMaxLen = 0;
            }
            if (oldString != pString && oldString)
                MemoryManager::Instance().Deallocate(oldString, false);
        }
        return length != 0;
    }

private:
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

struct DebugTextData
{
    float fUnknown0;  // meaning unknown
    float fUnknown4;  // meaning unknown
    uint32_t uiUnknown8;  // meaning unknown
    NiRefObject* pUnknown10;  // meaning unknown
    BSStringT<char, -1, DynamicMemoryManagementPol> sUnknown18;  // meaning unknown
    float fUnknown28;  // meaning unknown
    // The four color channels are read and written by DebugText::SetColor.
    NiColorA kUnknown2C;  // meaning unknown
    // DebugText::SetColor dispatches through this draw-text object.
    Scaleform::GFx::DrawText* pUnknown40;  // meaning unknown
};

extern "C" DebugTextData DAT_146578a30[200];

template<class T> class NiTListItem;

template<class T>
class NiTList
{
public:
    NiTList()
    {
        uiUnknown10 = 0;  // Q14: initialize the count before the list links.
        pUnknown0 = 0;
        pUnknown8 = 0;
    }
private:
    NiTListItem<T>* pUnknown0;  // meaning unknown
    NiTListItem<T>* pUnknown8;  // meaning unknown
    unsigned int uiUnknown10;  // meaning unknown
};

class IDebugText
{
public:
    virtual ~IDebugText();
    virtual void Reset() = 0;
};

class DebugText : public IDebugText
{
public:
    DebugText();
    void Reset() override;

private:
    struct sPrintData;
    NiTList<DebugTextData*> xFloatingTextList;
    BSTArray<sPrintData*, BSTArrayHeapAllocator> xPrintData;
    BSSpinLock PrintLock;
    int iFontHeight;
    int iHeight[3];  // Coordinate array from the class layout.
    int iXLocation[3];  // Coordinate array from the class layout.
};

// src: PC_PDB_2019 0x14211a5d0
DebugText::DebugText()
{
    PrintLock.owningThread = 0;
    PrintLock.lockCount = 0;
    PrintLock;  // Q14: retain the read of the initialized lock.
    for (int index = 0; index < 200; ++index) {
        DebugTextData* entry = &DAT_146578a30[index];
        entry->fUnknown0 = 0.0f;
        entry->fUnknown4 = 0.0f;
        entry->uiUnknown8 = 0;
        NiRefObject*& pointer = entry->pUnknown10;  // Q14: keep the pointer load after the entry clears.
        if (NiRefObject* object = pointer) {
            pointer = 0;
            object->DecRefCount();
        }

        entry->sUnknown18.Set(0);

        entry->fUnknown28 = -1.0f;
    }

    iFontHeight = 0;
    std::fill_n(reinterpret_cast<unsigned char*>(iHeight), sizeof iHeight, static_cast<unsigned char>(0));  // Q14: keep the font-height store separate.
    std::fill_n(reinterpret_cast<unsigned char*>(iXLocation), sizeof iXLocation, static_cast<unsigned char>(0));  // Q14: preserve the separate array clears.
    DebugText::Reset();
}
}   // namespace f4m_14211a5d0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14211a760
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14211a760 {
#define BSTARRAY_SPECIAL_MEMBERS

class NiAVObject;

class NiNode : public NiRefObject
{
public:
	virtual void Unk_02();
	virtual void Unk_03();
	virtual void Unk_04();
	virtual void Unk_05();
	virtual void Unk_06();
	virtual void Unk_07();
	virtual void Unk_08();
	virtual void Unk_09();
	virtual void Unk_0A();
	virtual void Unk_0B();
	virtual void Unk_0C();
	virtual void Unk_0D();
	virtual void Unk_0E();
	virtual void Unk_0F();
	virtual void Unk_10();
	virtual void Unk_11();
	virtual void Unk_12();
	virtual void Unk_13();
	virtual void Unk_14();
	virtual void Unk_15();
	virtual void Unk_16();
	virtual void Unk_17();
	virtual void Unk_18();
	virtual void Unk_19();
	virtual void Unk_1A();
	virtual void Unk_1B();
	virtual void Unk_1C();
	virtual void Unk_1D();
	virtual void Unk_1E();
	virtual void Unk_1F();
	virtual void Unk_20();
	virtual void Unk_21();
	virtual void Unk_22();
	virtual void Unk_23();
	virtual void Unk_24();
	virtual void Unk_25();
	virtual void Unk_26();
	virtual void Unk_27();
	virtual void Unk_28();
	virtual void Unk_29();
	virtual void Unk_2A();
	virtual void Unk_2B();
	virtual void Unk_2C();
	virtual void Unk_2D();
	virtual void Unk_2E();
	virtual void Unk_2F();
	virtual void Unk_30();
	virtual void Unk_31();
	virtual void Unk_32();
	virtual void Unk_33();
	virtual void Unk_34();
	virtual void Unk_35();
	virtual void Unk_36();
	virtual void Unk_37();
	virtual void Unk_38();
	virtual void Unk_39();
	virtual void Unk_3A();
	virtual void Unk_3B();
	virtual void Unk_3C();
	virtual void DetachChild(NiAVObject* apChild);
};

class NiAVObject : public NiRefObject
{
public:
	NiNode* GetParent() const { return m_pkParent; }

	void* pUnk10;
	void* pUnk18;
	void* pUnk20;
	NiNode* m_pkParent;
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRefCount();
			if (m_pObject)
			{
				T* pOld = m_pObject;
				m_pObject = apObject;
				pOld->DecRefCount();
			}
			else
				m_pObject = apObject;
		}
		return *this;
	}
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

struct DebugTextData
{
	~DebugTextData();
	static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

	void* pUnk00;
	void* pUnk08;
	NiPointer<NiAVObject> spTextNode;
};

typedef void* NiTListIterator;

template <class T>
class NiTListItem
{
public:
	static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

	NiTListItem* m_pkNext;
	NiTListItem* m_pkPrev;
	T m_element;
};

template <class T>
class DFALL
{
public:
	void Deallocate(T* apItem) { delete apItem; }

	unsigned int m_uiCount;
};

template <class TheAllocator, class T>
class NiTPointerListBase
{
public:
	~NiTPointerListBase() { RemoveAll(); }

	void RemoveAll();
	T RemoveTail();

	NiTListIterator GetHeadPos() const { return m_pkHead; }
	const T& GetNext(NiTListIterator& kPos) const
	{
		const T& element = ((NiTListItem<T>*)kPos)->m_element;
		kPos = ((NiTListItem<T>*)kPos)->m_pkNext;
		return element;
	}
	void DeleteItem(NiTListItem<T>* pkItem)
	{
		pkItem->m_element = 0;
		m_kAllocator.Deallocate(pkItem);
	}
	NiTListIterator FindPos(const T element, NiTListIterator kStart = 0) const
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
	T Remove(const T element)
	{
		NiTListIterator kPos = FindPos(element);
		return kPos ? RemovePos(kPos) : element;
	}

	NiTListItem<T>* m_pkHead;
	NiTListItem<T>* m_pkTail;
	TheAllocator m_kAllocator;
};

template <class T>
class NiTList : public NiTPointerListBase<DFALL<NiTListItem<T> >, T>
{
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	~BSTArray()
	{
		if (data)
		{
			Allocator::Deallocate();
			size = 0;
		}
	}
};

class IDebugText
{
public:
	virtual ~IDebugText() {}
};

class DebugText : public IDebugText
{
public:
	struct sPrintData;

	virtual ~DebugText();
	void DeleteAllDebugText();

	NiTList<DebugTextData*> xFloatingTextList;
	BSTArray<sPrintData*, BSTArrayHeapAllocator> xPrintData;
	BSSpinLock PrintLock;
	int iFontHeight;
	int iHeight[3];
	int iXLocation[3];
};

// src: PC_PDB_2019 0x14211a760
DebugText::~DebugText()
{
	DeleteAllDebugText();

	NiTListIterator kPos = xFloatingTextList.GetHeadPos();
	while (kPos)
	{
		DebugTextData* pData = xFloatingTextList.GetNext(kPos);
		if (pData->spTextNode->GetRefCount() > 2)
		{
			pData->spTextNode->GetParent()->DetachChild(pData->spTextNode);
			pData->spTextNode = 0;
		}
		delete xFloatingTextList.Remove(pData);
	}
}
}   // namespace f4m_14211a760
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
