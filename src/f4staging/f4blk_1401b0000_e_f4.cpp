// src/f4staging/f4blk_1401b0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1401be6d0
namespace f4m_1401be6d0 {
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);

inline MemoryManager& GetMemoryManager()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return *reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
}

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	uint32_t uiHandle;
};

class BSHandleRefObject
{
public:
	virtual ~BSHandleRefObject();
	virtual void DeleteThis();

	void DecRefCount()
	{
		if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
			DeleteThis();
	}

	volatile long uiRefCount;
};

template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}
	T* operator->() const { return m_pObject; }
	operator T*() const { return m_pObject; }

	T* m_pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	__declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

class TESForm
{
public:
	virtual ~TESForm();

	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
};

class TESBoundObject : public TESForm
{
public:
	uint8_t unk20[0x48];
};

class TESRace;
class NiAVObject;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
	virtual void Unk001();
	virtual void Unk002();
	virtual void Unk003();
	virtual void Unk004();
	virtual void Unk005();
	virtual void Unk006();
	virtual void Unk007();
	virtual void Unk008();
	virtual void Unk009();
	virtual void Unk00A();
	virtual void Unk00B();
	virtual void Unk00C();
	virtual void Unk00D();
	virtual void Unk00E();
	virtual void Unk00F();
	virtual void Unk010();
	virtual void Unk011();
	virtual void Unk012();
	virtual void Unk013();
	virtual void Unk014();
	virtual void Unk015();
	virtual void Unk016();
	virtual void Unk017();
	virtual void Unk018();
	virtual void Unk019();
	virtual void Unk01A();
	virtual void Unk01B();
	virtual void Unk01C();
	virtual void Unk01D();
	virtual void Unk01E();
	virtual void Unk01F();
	virtual void Unk020();
	virtual void Unk021();
	virtual void Unk022();
	virtual void Unk023();
	virtual void Unk024();
	virtual void Unk025();
	virtual void Unk026();
	virtual void Unk027();
	virtual void Unk028();
	virtual void Unk029();
	virtual void Unk02A();
	virtual void Unk02B();
	virtual void Unk02C();
	virtual void Unk02D();
	virtual void Unk02E();
	virtual void Unk02F();
	virtual void Unk030();
	virtual void Unk031();
	virtual void Unk032();
	virtual void Unk033();
	virtual void Unk034();
	virtual void Unk035();
	virtual void Unk036();
	virtual void Unk037();
	virtual void Unk038();
	virtual void Unk039();
	virtual void Unk03A();
	virtual void Unk03B();
	virtual void Unk03C();
	virtual void Unk03D();
	virtual void Unk03E();
	virtual void Unk03F();
	virtual void Unk040();
	virtual void Unk041();
	virtual void Unk042();
	virtual void Unk043();
	virtual void Unk044();
	virtual void Unk045();
	virtual void Unk046();
	virtual void Unk047();
	virtual void Unk048();
	virtual void Unk049();
	virtual void Unk04A();
	virtual void Unk04B();
	virtual void Unk04C();
	virtual void Unk04D();
	virtual void Unk04E();
	virtual void Unk04F();
	virtual void Unk050();
	virtual void Unk051();
	virtual void Unk052();
	virtual void Unk053();
	virtual void Unk054();
	virtual void Unk055();
	virtual void Unk056();
	virtual void Unk057();
	virtual void Unk058();
	virtual void Unk059();
	virtual void Unk05A();
	virtual void Unk05B();
	virtual void Unk05C();
	virtual void Unk05D();
	virtual void Unk05E();
	virtual void Unk05F();
	virtual void Unk060();
	virtual void Unk061();
	virtual void Unk062();
	virtual void Unk063();
	virtual void Unk064();
	virtual void Unk065();
	virtual void Unk066();
	virtual void Unk067();
	virtual void Unk068();
	virtual void Unk069();
	virtual void Unk06A();
	virtual void Unk06B();
	virtual void Unk06C();
	virtual void Unk06D();
	virtual void Unk06E();
	virtual void Unk06F();
	virtual void Unk070();
	virtual void Unk071();
	virtual void Unk072();
	virtual void Unk073();
	virtual void Unk074();
	virtual void Unk075();
	virtual void Unk076();
	virtual void Unk077();
	virtual void Unk078();
	virtual void Unk079();
	virtual void Unk07A();
	virtual void Unk07B();
	virtual void Unk07C();
	virtual void Unk07D();
	virtual void Unk07E();
	virtual void Unk07F();
	virtual void Unk080();
	virtual void Unk081();
	virtual void Unk082();
	virtual void Unk083();
	virtual void Unk084();
	virtual void Unk085();
	virtual void Unk086();
	virtual void Unk087();
	virtual void Unk088();
	virtual void Unk089();
	virtual NiAVObject* Get3D(bool abFirstPerson) const;
	virtual NiAVObject* Get3D() const;
	virtual NiAVObject* GetFullyLoaded3D() const;
};

class TBO_InstanceData
{
public:
	virtual void DeleteThis(uint32_t auiFlags);

	void DecRef()
	{
		if (_InterlockedDecrement(&uiRefCount) == 0)
			DeleteThis(1);
	}

	volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Acquire(T* apObject) { apObject->IncRef(); }
	template <class T>
	static void Release(T* apObject) { apObject->DecRef(); }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer(T* apObject) : pObject(apObject)
	{
		if (pObject)
			pObject->IncRef();
	}
	~BSTSmartPointer()
	{
		if (pObject)
			pObject->DecRef();
	}

	T* pObject;
};

class BGSObjectInstance
{
public:
	BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

	TESForm* pObject;
	BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
	BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

enum SEX
{
	SEX_MALE,
	SEX_FEMALE
};

class BipedAnim;

class TESObjectARMO : public TESBoundObject
{
public:
	static void AddToBiped(const BGSObjectInstanceT<TESObjectARMO>& arArmor, TESRace* apRace, const BSTSmartPointer<BipedAnim>& arBiped, SEX aeSex, unsigned short ausRating);

	uint8_t unk68[0x23e];
	unsigned short usRating;
	uint8_t unk2a8[0x38];
};

struct BIPOBJECT
{
	~BIPOBJECT();
	BIPOBJECT& operator=(const BIPOBJECT& arObject);
	void Clear();

	TESForm* pParent;
	uint8_t unk08[0x50];
};

class NiNode;

class BipedAnim
{
public:
	~BipedAnim()
	{
		pRoot = 0;
		RemoveAllParts();
	}

	void IncRef() { _InterlockedIncrement(&uiRefCount); }
	void DecRef()
	{
		if (_InterlockedDecrement(&uiRefCount) == 0)
		{
			this->~BipedAnim();
			GetMemoryManager().Deallocate(this, false);
		}
	}

	void RemoveAllParts();
	void InitNaked(TESRace* apRace, TESObjectARMO* apSkin, SEX aeSex);

	volatile long uiRefCount;
	NiNode* pRoot;
	BIPOBJECT object[44];
	BIPOBJECT bufferedObjects[44];
	BSPointerHandle<TESObjectREFR> hActorRef;
};

// src: PC_PDB_2019 0x1401be6d0
void BipedAnim::InitNaked(TESRace* apRace, TESObjectARMO* apSkin, SEX aeSex)
{
	if (!apSkin)
		return;

	bool bBufferEmpty = true;
	for (int i = 0; i < 44; ++i)
	{
		if (bufferedObjects[i].pParent)
			bBufferEmpty = false;
	}

	NiPointer<TESObjectREFR> spactorRef;
	BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);
	if (spactorRef && spactorRef->GetFullyLoaded3D())
	{
		for (int i = 0; i < 44; ++i)
		{
			if (bBufferEmpty)
				bufferedObjects[i] = object[i];
			object[i].Clear();
		}
	}
	else
	{
		if (bBufferEmpty)
		{
			for (int i = 0; i < 44; ++i)
				bufferedObjects[i].Clear();
		}
		for (int i = 0; i < 44; ++i)
			object[i].Clear();
	}

	BSTSmartPointer<BipedAnim> apbipedAnim(this);
	TESObjectARMO::AddToBiped(BGSObjectInstanceT<TESObjectARMO>(apSkin, 0), apRace, apbipedAnim, aeSex, apSkin->usRating);
}
}   // namespace f4m_1401be6d0
