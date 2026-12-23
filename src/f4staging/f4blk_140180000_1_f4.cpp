// src/f4staging/f4blk_140180000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x140181900
namespace f4m_140181900 {
// BGSDecalManager::ProcessQueuedSkinnedDecals

class NiAVObject : public NiRefObject
{
};

class BSTempEffectGeometryDecal : public NiRefObject
{
public:
	void DecalProjection();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Attach();   // slot 41 (+0x148)
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject)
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
	NiPointer& operator=(const NiPointer& arPtr) { return operator=(arPtr.m_pObject); }
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <class T>
class BSTMessageQueue
{
public:
	virtual ~BSTMessageQueue();
	virtual bool Push(const T& arMessage);
	virtual bool TryPush(const T& arMessage);
	virtual bool Pop(T& arMessage);
	virtual bool TryPop(T& arMessage);
};

template <class T, unsigned int N>
class BSTCommonStaticMessageQueue : public BSTMessageQueue<T>
{
public:
	char cStorage[0x2100 - 8];
};

class BGSDecalManager
{
public:
	struct PendingSkinnedDecal
	{
		NiPointer<BSTempEffectGeometryDecal> spDecal;
		NiPointer<NiAVObject> spTarget;
		unsigned __int64 uiUnk10;   // 0x10, not touched here (an 8-byte field sizes the local to 0x18, the frame to 0x40)
	};

	void ProcessQueuedSkinnedDecals();

	unsigned int uiSingletonFlag;
	unsigned int uiDecalsThisFrame;
	unsigned int uiSkinnedDecalsThisFrame;
	unsigned int uiDecalCount;
	unsigned int uiSkinnedDecalCount;
	char unk14[0x6c];
	BSTCommonStaticMessageQueue<PendingSkinnedDecal, 128> PendingSkinnedDecalAttachQueue;
};

// src: PC_PDB_2019 0x140181900
void BGSDecalManager::ProcessQueuedSkinnedDecals()
{
	unsigned int uiCount = 2;
	PendingSkinnedDecal decal;
	while (uiCount && PendingSkinnedDecalAttachQueue.TryPop(decal))
	{
		--uiCount;
		if (decal.spTarget->GetRefCount() > 1)
		{
			decal.spDecal->DecalProjection();
			decal.spDecal->Attach();
		}
		else
		{
			decal.spDecal = 0;
			decal.spTarget = 0;
		}
	}
}
}   // namespace f4m_140181900
