// src/f4staging/f4blk_141c30000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <new>

// @f4 0x141c3c050
namespace f4m_141c3c050 {
// NiTStringTemplateMap<NiTPointerMap<const char*, NiPointer<NiSequence>>, NiPointer<NiSequence>>::SetValue
// src: PC_PDB_2019 0x141c3c050
// src: New Vegas twin NiTStringTemplateMap::SetValue (fnv_decomp staging/blk_00e80000_o2.cpp), CC0

void* NiMalloc(size_t stSizeInBytes);

class NiSequence : public NiRefObject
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
	NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	NiPointer& operator=(const NiPointer& arPtr)
	{
		T* pOld = m_pObject;
		T* pNew = arPtr.m_pObject;
		if (pOld != pNew)
		{
			if (pNew)
				pNew->IncRefCount();
			m_pObject = pNew;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	T* m_pObject;
};

template <class TKEY, class TVAL>
class NiTMapItem
{
public:
	NiTMapItem* m_pkNext;
	TKEY m_key;
	TVAL m_val;
};

template <class T>
class NiTPointerAllocator
{
};

template <class TheAllocator, class TKEY, class TVAL>
class NiTMapBase
{
public:
	class AntiBloatAllocator : public TheAllocator
	{
	public:
		unsigned int m_uiCount;
	};

	virtual ~NiTMapBase();

protected:
	virtual unsigned int KeyToHashIndex(TKEY key) const;
	virtual bool IsKeysEqual(TKEY key1, TKEY key2) const;
	virtual void SetValue(NiTMapItem<TKEY, TVAL>* pkItem, TKEY key, TVAL val);
	virtual void ClearValue(NiTMapItem<TKEY, TVAL>* pkItem);
	virtual NiTMapItem<TKEY, TVAL>* NewItem() = 0;
	virtual void DeleteItem(NiTMapItem<TKEY, TVAL>* pkItem) = 0;

	unsigned int m_uiHashSize;
	NiTMapItem<TKEY, TVAL>** m_ppkHashTable;
	AntiBloatAllocator m_kAllocator;
};

template <class TKEY, class TVAL>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<size_t>, TKEY, TVAL>
{
};

template <class TPARENT, class TVAL>
class NiTStringTemplateMap : public TPARENT
{
protected:
	virtual void SetValue(NiTMapItem<const char*, TVAL>* pkItem, const char* pcKey, TVAL val);

	bool m_bCopy;
};

template <class TPARENT, class TVAL>
void NiTStringTemplateMap<TPARENT, TVAL>::SetValue(NiTMapItem<const char*, TVAL>* pkItem, const char* pcKey, TVAL val)
{
	if (m_bCopy)
	{
		size_t stLen = strlen(pcKey) + 1;
		pkItem->m_key = (char*)NiMalloc(stLen);
		strcpy_s((char*)pkItem->m_key, stLen, pcKey);
	}
	else
	{
		pkItem->m_key = pcKey;
	}
	pkItem->m_val = val;
}

template void NiTStringTemplateMap<NiTPointerMap<const char*, NiPointer<NiSequence> >, NiPointer<NiSequence> >::SetValue(NiTMapItem<const char*, NiPointer<NiSequence> >*, const char*, NiPointer<NiSequence>);
}   // namespace f4m_141c3c050

// @f4 0x141c3c120
namespace f4m_141c3c120 {
// src: checked FO4 clone template; target RTTI identifies NiLightColorController. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
extern unsigned char DAT_142e1f308;
struct Clone;struct Ctor_FUN_141c56350{virtual ~Ctor_FUN_141c56350();void* f8;void* f10;void* f18;void* f20;void* f28;void* f30;void* f38;void* f40;void* f48;Ctor_FUN_141c56350();void FUN_141c56140(Ctor_FUN_141c56350*,Clone*);};struct NiLightColorController:Ctor_FUN_141c56350{unsigned short value;NiLightColorController():value(0){}virtual ~NiLightColorController();NiLightColorController* FUN_141c3c120(Clone&);};
NiLightColorController* NiLightColorController::FUN_141c3c120(Clone& clone){Tag tag(0x74);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void* memory=DAT_1438cc980.FUN_141b0efd0(sizeof(NiLightColorController),0,false);NiLightColorController* result=memory?new(memory)NiLightColorController:0;FUN_141c56140(result,&clone);result->value=value;return result;}
}   // namespace f4m_141c3c120
