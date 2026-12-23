// src/f4staging/f4blk_141040000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x14104f000
namespace f4m_14104f000 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_142d5c418[];
void FUN_14104e660(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

Object* FUN_14104f000(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	FUN_14104e660(apThis, auiArg1, auiArg2, auiArg3, auiArg4);
	apThis->pVtable = DAT_142d5c418;
	return apThis;
}
}   // namespace f4m_14104f000

// @f4 0x14104f040
namespace f4m_14104f040 {
// Returns the global base value plus the object's +0x44 offset.
// src: reasoned name unknown; kept as the placeholder.

extern float DAT_1437229e8;

struct Object14104f040 {
    uint8_t unk00[0x44];
    float offset;

    float FUN_14104f040();
};

float Object14104f040::FUN_14104f040()
{
    return DAT_1437229e8 + offset;
}
}   // namespace f4m_14104f040

// @f4 0x14104f060
namespace f4m_14104f060 {
struct Result1;
struct Object;

struct Result1
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d5c0f8[];
extern void* DAT_142d5c278[];
extern void* DAT_142d5c418[];
void FUN_141b0f450(void*, void*);
void FUN_14104da80(Result1*, Object*);

Result1* FUN_14104f060(Object* apThis)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x50, 0, false));
	if (r1)
	{
	FUN_14104da80(r1, apThis);
	r1->pVtable = DAT_142d5c0f8;
	unsigned __int64 v0 = apThis->u38;
	r1->pVtable = DAT_142d5c278;
	r1->u38 = v0;
	r1->u40 = apThis->u40;
	r1->u48 = apThis->u48;
	r1->pVtable = DAT_142d5c418;
	return r1;
	}
	return r1;
}
}   // namespace f4m_14104f060

// @f4 0x14104f110
namespace f4m_14104f110 {
extern uint32_t DAT_145ad781c, DAT_145ad7818;
extern const char DAT_142d5c4c0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatInventoryItemGrenade; caches the registered type ID.
uint32_t FUN_14104f110() {
    if (!(DAT_145ad781c & 1)) {
        DAT_145ad781c |= 1;
        return DAT_145ad7818 = FUN_14108a550(DAT_142d5c4c0);
    }
    return DAT_145ad7818;
}
}   // namespace f4m_14104f110

// @f4 0x14104f150
namespace f4m_14104f150 {
class CombatInventoryItemGrenade;

unsigned int FUN_14104f150(const CombatInventoryItemGrenade*)
{
    return 0x5u;
}
}   // namespace f4m_14104f150

// @f4 0x14104f160
namespace f4m_14104f160 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    float m20; // +0x20
    int m24; // +0x24
    void* m28; // +0x28
    int m30; // +0x30
    uint8_t pad34[0x4];
    float m38; // +0x38
};


extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142d5c048[];
extern unsigned char DAT_142d5c4e8[];
void FUN_1402f7bf0(void*);

void* FUN_14104f160(Object* apArg1, void* apArg2, float apArg3, float apArg4)
{
    apArg1->m0 = DAT_142c4cc38;
    apArg1->m8 = 0;
    _InterlockedIncrement((long*)&DAT_145c08e70);
    apArg1->m0 = DAT_142d5c048;
    FUN_1402f7bf0(&apArg1->m10);
    apArg1->m20 = apArg3;
    apArg1->m24 = 0;
    apArg1->m28 = 0;
    (&apArg1->m30)[0] = 0;
    apArg1->m38 = apArg4;
    apArg1->m0 = DAT_142d5c4e8;
    return apArg1;
}
}   // namespace f4m_14104f160

// @f4 0x14104f1f0
namespace f4m_14104f1f0 {
struct Self14104f1f0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030;
    float value;
};

// src: reasoned - float accessor at offset 0x38
float FUN_14104f1f0(Self14104f1f0* self)
{
    return self->value;
}
}   // namespace f4m_14104f1f0

// @f4 0x14104f200
namespace f4m_14104f200 {
struct ScaledFloatOwner {
    uint8_t unk00[0x38];
    float value;   // 38
};

extern float DAT_143722af0;   // the scale

// src: the function's name is not known. Returns the +0x38 value times DAT_143722af0.
float FUN_14104f200(ScaledFloatOwner* owner)
{
    return DAT_143722af0 * owner->value;
}
}   // namespace f4m_14104f200

// @f4 0x14104f220
namespace f4m_14104f220 {
extern "C" float DAT_143722a18;
struct Obj {
    char m_pad_0[0x38];
    float m_f;
};

float FUN_14104f220(Obj* self) { return DAT_143722a18 + self->m_f; }
}   // namespace f4m_14104f220

// @f4 0x14104f240
namespace f4m_14104f240 {
// addr: 0x14104f240
// src: public symbol name, PC_PDB_2019 0x14104f240
// CombatInventoryItemShield_14104f240::FUN_14104f240: the score this shield adds in a
// combat. The attacker handle is resolved to a smart pointer so the reference it
// holds is released again; the shield's own form is copied through its instance
// data, whose value is the score.

// Gamebryo's reference-counted base (private stand-in until include/ has it).
class NiRefObject_14104f240
{
public:
    virtual ~NiRefObject_14104f240() throw();
    virtual void DeleteThis() throw();

    void DecRefCount() throw()
    {
        long uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if ((uiNewRefCount & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

// Gamebryo's reference-counting pointer (private stand-in until include/ has it).
template <class T>
class NiPointer_14104f240
{
public:
    NiPointer_14104f240() : m_pObject(0) {}
    ~NiPointer_14104f240() throw() { if (m_pObject) m_pObject->kRef.DecRefCount(); }

    T* m_pObject;
};

class Actor_14104f240
{
public:
    uint8_t unk000[0x20];
    NiRefObject_14104f240 kRef;                      // 0x20
};

// BSPointerHandleManagerInterface<Actor_14104f240, HandleManager>::GetSmartPointer
extern "C" bool FUN_140023870(const void* apHandle, NiPointer_14104f240<Actor_14104f240>* apSmartPointer) throw();

// A 32-bit object handle (private stand-in for BSUntypedPointerHandle<21,5>).
class BSPointerHandle_14104f240
{
public:
    uint32_t uiHandle;
};

// The attacker handle is read from a shared zero slot once it has been resolved.
extern "C" BSPointerHandle_14104f240 DAT_1438cce04;

class HandleHolder_14104f240
{
public:
    HandleHolder_14104f240(Actor_14104f240* apActor, BSPointerHandle_14104f240 ahHandle) throw() : pActor(apActor), hHandle(apActor ? DAT_1438cce04 : ahHandle) {}
    Actor_14104f240* pActor;
    BSPointerHandle_14104f240 hHandle;
    NiPointer_14104f240<Actor_14104f240> spActor;

    BSPointerHandle_14104f240 Resolve(BSPointerHandle_14104f240 ahHandle) const { return pActor ? DAT_1438cce04 : ahHandle; }
};

class CombatController_14104f240
{
public:
    uint8_t unk000[0x68];
    BSPointerHandle_14104f240 hAttacker;             // 0x68
    uint8_t unk06C[0x10C];
    Actor_14104f240* spCachedAttacker;               // 0x178
};

// The data of a shield's object instance: its own value overrides the form's.
// Its release is a virtual call through its own vtable at slot zero.
class TBO_InstanceData_14104f240
{
public:
    virtual void DeleteThis(unsigned int abDelete) throw();  // 0x00
    long refCount;                           // 0x08
    void DecRefCount() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
    uint8_t unk00C[0x54 - 0x0C];
    uint16_t uiValue;                        // 0x54
};

// An instance of a game object: the form and the instance data that overrides it.
// src: PC_PDB_2019 (BGSObjectInstance_14104f240)
class BGSObjectInstance_14104f240
{
public:
    BGSObjectInstance_14104f240(const BGSObjectInstance_14104f240& arOther) throw() { FUN_1402f7bf0(arOther); }
    BGSObjectInstance_14104f240(class TESForm_14104f240* apForm, class TBO_InstanceData_14104f240* apData) throw() { FUN_1402f7b50(apForm, apData); }
    void FUN_1402f7bf0(const BGSObjectInstance_14104f240& arOther) throw();
    void FUN_1402f7b50(class TESForm_14104f240* apForm, class TBO_InstanceData_14104f240* apData) throw();
    ~BGSObjectInstance_14104f240() throw() { if (pData) pData->DecRefCount(); }

    class TESForm_14104f240* pForm;                  // 0x00
    class TBO_InstanceData_14104f240* pData;         // 0x08
};

// The shield form itself, carrying the same value when there is no instance data.
class TESForm_14104f240
{
public:
    uint8_t unk000[0x2a4];
    uint16_t uiValue;                      // 0x2a4
};

// The common part of every combat inventory entry (its base class, 8 bytes).
class CombatInventoryItem_14104f240
{
public:
    uint32_t unk000;
    uint32_t unk004;
};

// The combat inventory entry the shield is used from.
class CombatInventoryItemShield_14104f240 : public CombatInventoryItem_14104f240
{
public:
    virtual float FUN_14104f240(CombatController_14104f240* apCombatController) const throw();

    BGSObjectInstance_14104f240 ObjectInstance;      // 0x10

};

float CombatInventoryItemShield_14104f240::FUN_14104f240(CombatController_14104f240* apCombatController) const throw()
{
    BGSObjectInstance_14104f240 instance(ObjectInstance);
    BGSObjectInstance_14104f240 data(instance.pForm, instance.pData);

    HandleHolder_14104f240 holder(apCombatController->spCachedAttacker, apCombatController->hAttacker);
    if (holder.hHandle.uiHandle)
        FUN_140023870(&holder.hHandle, &holder.spActor);

    uint16_t uiValue = data.pData ? data.pData->uiValue : data.pForm->uiValue;
    float score = (float)uiValue;

    return score;
}
}   // namespace f4m_14104f240

// @f4 0x14104f420
namespace f4m_14104f420 {
// src: PC_PDB_2019 0x14104f420 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d5c4e8[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint8_t* FUN_141b0efd0(uint8_t*, uint64_t, uint32_t, bool);
void FUN_14104da80(uint8_t*, uint8_t*);
void FUN_141b0f450(uint8_t*, uint8_t*);

uint8_t* FUN_14104f420(uint8_t* self)
{
    if ((*(uint32_t*)DAT_1438cce00 != 2)) {
        FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
    }
    uint8_t* r0 = FUN_141b0efd0(DAT_1438cc980, (uint64_t)(0 + 0x40), 0, false);
    if (((uint64_t)r0 != (uint64_t)0)) {
        FUN_14104da80(r0, self);
        *(uint64_t*)(r0) = (uint64_t)DAT_142d5c4e8;
        *(uint32_t*)(r0 + 0x38) = *(uint32_t*)(self + 0x38);
        return r0;
    } else {
        return r0;
    }
}
}   // namespace f4m_14104f420

// @f4 0x14104f4b0
namespace f4m_14104f4b0 {
// addr: 0x14104f4b0
// src: Fallout 4 PC_PDB_2019 0x14104f4b0 (CombatInventoryItemShield::CheckBusy)

class NiRefObject_14104f4b0
{
public:
	virtual ~NiRefObject_14104f4b0();
	virtual void DeleteThis() throw();

	void DecRefCount()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
		{
			DeleteThis();
		}
	}

	volatile long m_uiRefCount;
};

class TESForm_14104f4b0
{
public:
	virtual ~TESForm_14104f4b0();

	unsigned char pad08[0x18];
};

class Actor_14104f4b0 : public TESForm_14104f4b0, public NiRefObject_14104f4b0
{
public:
};

template <class T>
class NiPointer_14104f4b0
{
public:
	NiPointer_14104f4b0(T* apObject = 0) : m_pObject(apObject) {}
	NiPointer_14104f4b0(NiPointer_14104f4b0&& arPointer) throw() : m_pObject(arPointer.m_pObject) { arPointer.m_pObject = 0; }
	NiPointer_14104f4b0& operator=(NiPointer_14104f4b0&& arPointer)
	{
		T* old = m_pObject;
		m_pObject = arPointer.m_pObject;
		arPointer.m_pObject = 0;
		if (old)
		{
			old->DecRefCount();
		}
		return *this;
	}
	~NiPointer_14104f4b0() throw()
	{
		if (m_pObject)
		{
			m_pObject->DecRefCount();
		}
	}
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle_14104f4b0
{
public:
	BSUntypedPointerHandle_14104f4b0() : iHandle(0) {}
	BSUntypedPointerHandle_14104f4b0(const BSUntypedPointerHandle_14104f4b0& arHandle) : iHandle(arHandle.iHandle) {}

	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle_14104f4b0<21, 5> >
class BSPointerHandle_14104f4b0
{
public:
	bool IsValid() const { return Handle.iHandle != 0; }

	HANDLE Handle;
};

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool FUN_140023870(const BSPointerHandle_14104f4b0<Actor_14104f4b0>& arHandle, NiPointer_14104f4b0<Actor_14104f4b0>& arSmartPointer) throw();
// Actor::IsBashing
bool FUN_140e00d10(const Actor_14104f4b0* apActor) throw();
// Actor::GetBlocking
bool FUN_140db86a0(const Actor_14104f4b0* apActor) throw();

// The invalid (null) Actor_14104f4b0 handle (no symbol yet).
extern const BSPointerHandle_14104f4b0<Actor_14104f4b0> g_1438cce04;

class CombatController_14104f4b0
{
public:
	unsigned char pad00[0x68];
	BSPointerHandle_14104f4b0<Actor_14104f4b0> hAttacker;
	unsigned char pad6c[0x178 - 0x6c];
	NiPointer_14104f4b0<Actor_14104f4b0> spCachedAttacker;
};

class CombatInventoryItem_14104f4b0
{
public:
	virtual ~CombatInventoryItem_14104f4b0();
	virtual bool CheckBusy(CombatController_14104f4b0* apCombatController) const;

	unsigned char pad08[0x38 - 8];
};

class CombatInventoryItemShield_14104f4b0 : public CombatInventoryItem_14104f4b0
{
public:
	bool FUN_14104f4b0(CombatController_14104f4b0* apCombatController) const;

	float fMaxRange;
};

// A combat actor reference: its cached pointer, or its handle when there is none.
struct CombatActorRef_14104f4b0
{
	CombatActorRef_14104f4b0(BSPointerHandle_14104f4b0<Actor_14104f4b0> aHandle, Actor_14104f4b0* apCachedActor) throw() :
		pCachedActor(apCachedActor),
		hActor(apCachedActor ? g_1438cce04 : aHandle)
	{
	}

	Actor_14104f4b0* pCachedActor;
	BSPointerHandle_14104f4b0<Actor_14104f4b0> hActor;
};

// A combat actor resolved from its reference, keeping a reference while it lives.
struct CombatActorLookup_14104f4b0
{
	CombatActorLookup_14104f4b0(const CombatActorRef_14104f4b0& arRef) throw()
	{
		if (arRef.hActor.IsValid())
		{
			FUN_140023870(arRef.hActor, spActor);
			pActor = spActor;
		}
		else
		{
			pActor = arRef.pCachedActor;
		}
	}

	NiPointer_14104f4b0<Actor_14104f4b0> spActor;
	Actor_14104f4b0* pActor;
};

struct CombatActorPointer_14104f4b0
{
	CombatActorPointer_14104f4b0(CombatActorLookup_14104f4b0&& arLookup) throw() :
		spActor(static_cast<NiPointer_14104f4b0<Actor_14104f4b0>&&>(arLookup.spActor)),
		pActor(arLookup.pActor)
	{
	}

	NiPointer_14104f4b0<Actor_14104f4b0> spActor;
	Actor_14104f4b0* pActor;
};

// CombatInventoryItemShield::CheckBusy
bool CombatInventoryItemShield_14104f4b0::FUN_14104f4b0(CombatController_14104f4b0* apCombatController) const
{
	CombatActorPointer_14104f4b0 spattacker(CombatActorLookup_14104f4b0(CombatActorRef_14104f4b0(apCombatController->hAttacker, apCombatController->spCachedAttacker)));
	return FUN_140e00d10(spattacker.pActor) || FUN_140db86a0(spattacker.pActor);
}
}   // namespace f4m_14104f4b0

// @f4 0x14104f560
namespace f4m_14104f560 {
// CombatInventoryItemShield::SaveGame  // src: PDB 1.10.155
struct CombatInventoryItem {
    unsigned char reserved[0x38];
};

struct CombatInventoryItemShield : CombatInventoryItem {
    float fMaxRange;
};

struct BGSSaveFormBuffer {
    unsigned char reserved[8];
    unsigned char* pBuffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

void FUN_14104dc90(CombatInventoryItemShield* aThis, BGSSaveFormBuffer* aBuffer);
void FUN_140d0a110(BGSSaveFormBuffer* aBuffer, uint32_t aNewSize);

void FUN_14104f560(CombatInventoryItemShield* aThis, BGSSaveFormBuffer* aBuffer)
{
    FUN_14104dc90(aThis, aBuffer);
    float fMaxRange = aThis->fMaxRange;
    uint32_t newPos = aBuffer->iBufferPosition + 4;
    if (newPos > aBuffer->iBufferSize)
        FUN_140d0a110(aBuffer, newPos);
    *(float*)(aBuffer->pBuffer + aBuffer->iBufferPosition) = fMaxRange;
    aBuffer->iBufferPosition = newPos;
}
}   // namespace f4m_14104f560

// @f4 0x14104f5c0
namespace f4m_14104f5c0 {
struct Object;

struct Member10_Object
{
	char data[0x10];
};

struct Member20_Object
{
	char data[0x4];
};

struct Member24_Object
{
	char data[0x4];
};

struct Member28_Object
{
	char data[0x10];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member20_Object k20;
	Member24_Object k24;
	Member28_Object k28;
	Member38_Object k38;
};

void FUN_14108b4b0();
void FUN_1402f8100(void*, unsigned __int64);
void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);
void FUN_14104d980(void*, unsigned __int64);
void FUN_1408ab020(void*, unsigned __int64);

void FUN_14104f5c0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14108b4b0();
	FUN_1402f8100(&apThis->k10, auiArg1);
	FUN_140d06e20(auiArg1, &apThis->k20, 4, 4);
	FUN_14104d980(&apThis->k28, auiArg1);
	FUN_1408ab020(&apThis->k24, auiArg1);
	FUN_140d06e20(auiArg1, &apThis->k38, 4, 4);
}
}   // namespace f4m_14104f5c0

// @f4 0x14104f640
namespace f4m_14104f640 {
extern uint32_t DAT_145ad7824, DAT_145ad7820;
extern const char DAT_142d5c590[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatInventoryItemShield; caches the registered type ID.
uint32_t FUN_14104f640() {
    if (!(DAT_145ad7824 & 1)) {
        DAT_145ad7824 |= 1;
        return DAT_145ad7820 = FUN_14108a550(DAT_142d5c590);
    }
    return DAT_145ad7820;
}
}   // namespace f4m_14104f640

// @f4 0x14104f680
namespace f4m_14104f680 {
class CombatInventoryItemShield;

unsigned int FUN_14104f680(const CombatInventoryItemShield*)
{
    return 0x3u;
}
}   // namespace f4m_14104f680

// @f4 0x14104f690
namespace f4m_14104f690 {
class CombatInventoryItemShield;

unsigned int FUN_14104f690(const CombatInventoryItemShield*)
{
    return 0x3u;
}
}   // namespace f4m_14104f690

// @f4 0x14104f6a0
namespace f4m_14104f6a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
    uint8_t pad11[0xf];
    float m20;
    int m24;
    void* m28;
    int m30;
    uint8_t pad34[0x4];
    float m38;
};

struct Object2
{
    virtual void vf0(int);
    int m8;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object2* m8;
};

extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142d5c048[];
extern unsigned char DAT_142d5c4e8[];
extern unsigned char DAT_142d5c5b8[];
void FUN_1402f7b50(void*, void*, int);
void FUN_1402f7bf0(void*, void*);

void* FUN_14104f6a0(Object* apArg1, void* apArg2, float apArg3, float apArg4)
{
    StackObj20 tmp;
    FUN_1402f7b50(&tmp, apArg2, 0);
    apArg1->m0 = DAT_142c4cc38;
    apArg1->m8 = 0;
    _InterlockedIncrement((long*)&DAT_145c08e70);
    apArg1->m0 = DAT_142d5c048;
    FUN_1402f7bf0(&apArg1->m10, &tmp);
    Object2* refCount = tmp.m8;
    apArg1->m20 = apArg3;
    apArg1->m24 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    (&apArg1->m38)[0] = apArg4;
    (&apArg1->m0)[0] = DAT_142d5c4e8;
    if (refCount != 0)
    {
        if (_InterlockedDecrement((long*)&refCount->m8) == 0)
        {
            void** vtable = *(void***)refCount;
            int arg = 0 + 1;
            ((void (__stdcall*)(Object2*, int))vtable[0])(refCount, arg);
        }
    }
    apArg1->m0 = DAT_142d5c5b8;
    return apArg1;
}
}   // namespace f4m_14104f6a0

// @f4 0x14104f760
namespace f4m_14104f760 {
struct Self14104f760 {
    void* f000; void* f008; void* f010; void* f018;
    float value;
};

// src: reasoned - float accessor at offset 0x20
float FUN_14104f760(Self14104f760* self)
{
    return self->value;
}
}   // namespace f4m_14104f760

// @f4 0x14104f770
namespace f4m_14104f770 {
extern const void* const DAT_142d5c4e8[];
extern const void* const DAT_142d5c5b8[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

// src: RTTI
struct CombatInventoryItemOneHandedBlock
{
    const void* const* vtable; 
    uint8_t unk08[0x30];
    int unk38;                 
};

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, int alignment, int flags);
void FUN_14104da80(CombatInventoryItemOneHandedBlock* item, const void* source);

CombatInventoryItemOneHandedBlock* FUN_14104f770(const void* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    CombatInventoryItemOneHandedBlock* item = (CombatInventoryItemOneHandedBlock*)FUN_141b0efd0(&DAT_1438cc980, 0x40, 0, 0);
    if (item)
    {
        FUN_14104da80(item, source);
        item->vtable = DAT_142d5c4e8;
        int value = *(const int*)((const uint8_t*)source + 0x38);
        item->vtable = DAT_142d5c5b8;
        item->unk38 = value;

        return item;
    }

    return 0;
}
}   // namespace f4m_14104f770

// @f4 0x14104f970
namespace f4m_14104f970 {
extern uint32_t DAT_145ad782c, DAT_145ad7828;
extern const char DAT_142d5c660[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatInventoryItemOneHandedBlock; caches the registered type ID.
uint32_t FUN_14104f970() {
    if (!(DAT_145ad782c & 1)) {
        DAT_145ad782c |= 1;
        return DAT_145ad7828 = FUN_14108a550(DAT_142d5c660);
    }
    return DAT_145ad7828;
}
}   // namespace f4m_14104f970

// @f4 0x14104f9b0
namespace f4m_14104f9b0 {
class CombatInventoryItemOneHandedBlock;

unsigned int FUN_14104f9b0(const CombatInventoryItemOneHandedBlock*)
{
    return 0x6u;
}
}   // namespace f4m_14104f9b0

// @f4 0x14104f9c0
namespace f4m_14104f9c0 {
uint64_t FUN_1402f7b50(uint64_t, uint64_t, uint32_t);
uint64_t FUN_1402f7bf0(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface14104f9c0_7d {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142c4cc38[];
extern volatile long DAT_145c08e70;
extern unsigned char DAT_142d5c048[];
extern unsigned char DAT_142d5c698[];

uint64_t FUN_14104f9c0(uint64_t arg1, uint64_t arg2, float arg3, float arg4)
{
    struct LocalRecord1 {
        uint8_t unusedData0[8];
        uint64_t value8;
    };
    LocalRecord1 localRecord1;
    FUN_1402f7b50(reinterpret_cast<uintptr_t>(&localRecord1), arg2, 0);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4cc38);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    _InterlockedIncrement(&DAT_145c08e70);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d5c048);
    FUN_1402f7bf0(arg1 + 0x10, reinterpret_cast<uintptr_t>(&localRecord1));
    const uint64_t value881 = localRecord1.value8;
    *reinterpret_cast<float*>(arg1 + 0x20) = arg3;
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = 0;
    if (!(value881 == 0)) {
        const uint32_t atomicValue1131 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value881)->value));
        if (!(atomicValue1131 != 0)) {
            const uint64_t value1191 = *reinterpret_cast<const uint64_t*>(value881);
            reinterpret_cast<DispatchInterface14104f9c0_7d*>(value881)->Invoke(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1));
        }
    }
    *reinterpret_cast<float*>(arg1 + 0x38) = arg4;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d5c698);
    return arg1;
}
}   // namespace f4m_14104f9c0

// @f4 0x14104fa70
namespace f4m_14104fa70 {
// CombatInventoryItemTorch; src: RTTI. include/ does not define it yet.
struct CombatInventoryItemTorch {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    float unk38;
};

float FUN_14104fa70(CombatInventoryItemTorch* self)
{
    return self->unk38;
}
}   // namespace f4m_14104fa70

// @f4 0x14104fa80
namespace f4m_14104fa80 {
struct ScaledFloatOwner {
    uint8_t unk00[0x38];
    float value;   // 38
};

extern float DAT_143722af0;   // the scale

// src: the function's name is not known. Returns the +0x38 value times DAT_143722af0.
float FUN_14104fa80(ScaledFloatOwner* owner)
{
    return DAT_143722af0 * owner->value;
}
}   // namespace f4m_14104fa80

// @f4 0x14104faa0
namespace f4m_14104faa0 {
extern "C" float DAT_143722a30;
struct Obj {
    char m_pad_0[0x38];
    float m_f;
};

float FUN_14104faa0(Obj* self) { return DAT_143722a30 + self->m_f; }
}   // namespace f4m_14104faa0

// @f4 0x14104fac0
namespace f4m_14104fac0 {
extern "C" void FUN_1402f7bf0(void* self, void* src);
extern "C" float FUN_14104fb20(void* self, void* ptr);

struct RefCounted_14104fac0 {
    void* vtable;
    volatile long refCount;
};

struct Holder_14104fac0 {
    void* ptr;
    RefCounted_14104fac0* ref;
};

extern "C" float FUN_14104fac0(void* self, void* out)
{
    Holder_14104fac0 holder;
    FUN_1402f7bf0(&holder, reinterpret_cast<uint8_t*>(self) + 0x10);
    float result = FUN_14104fb20(out, holder.ptr);
    RefCounted_14104fac0* ref = holder.ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vt = reinterpret_cast<void**>(ref->vtable);
            typedef void (__fastcall *ReleaseFn)(RefCounted_14104fac0*, int);
            ReleaseFn fn = reinterpret_cast<ReleaseFn>(vt[0]);
            fn(ref, 1);
        }
    }
    return result;
}
}   // namespace f4m_14104fac0

// @f4 0x14104fbe0
namespace f4m_14104fbe0 {
// MemoryManager singleton state and the init fence guarding it.
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// Class vtable referenced by the clone.
extern const unsigned char DAT_142d5c698[];

// MemoryManager::UpdateInitState
void FUN_141b0f450(unsigned char *state, unsigned int *initFence);
// MemoryManager::Allocate
void *FUN_141b0efd0(unsigned char *state, unsigned int size, unsigned int align, bool zeroed);
// CombatInventoryItem copy constructor
void FUN_14104da80(void *dest, void *source);

// CombatInventoryItemTorch // src: RTTI
struct CombatInventoryItemTorch // src: PDB 1.10.155
{
    void *__vftable;      // 0x00
    unsigned char pad[0x30]; // 0x08
    float fMaxRange;      // 0x38

    CombatInventoryItemTorch *Clone(); // src: PDB 1.10.155
};

// CombatInventoryItemTorch::Clone // src: PDB 1.10.155
CombatInventoryItemTorch *CombatInventoryItemTorch::Clone()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    CombatInventoryItemTorch *result =
        (CombatInventoryItemTorch *)FUN_141b0efd0(DAT_1438cc980, 0x40, 0, false);
    if (result != nullptr)
    {
        FUN_14104da80(result, this);
        result->__vftable = (void *)DAT_142d5c698;
        result->fMaxRange = this->fMaxRange;
        return result;
    }
    return result;
}
}   // namespace f4m_14104fbe0

// @f4 0x14104fc70
namespace f4m_14104fc70 {
// addr: 0x14104f4b0
// src: Fallout 4 PC_PDB_2019 0x14104f4b0 (CombatInventoryItemShield::CheckBusy)

class NiRefObject_14104f4b0
{
public:
	virtual ~NiRefObject_14104f4b0();
	virtual void DeleteThis() throw();

	void DecRefCount()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
		{
			DeleteThis();
		}
	}

	volatile long m_uiRefCount;
};

class TESForm_14104f4b0
{
public:
	virtual ~TESForm_14104f4b0();

	unsigned char pad08[0x18];
};

class Actor_14104f4b0 : public TESForm_14104f4b0, public NiRefObject_14104f4b0
{
public:
};

template <class T>
class NiPointer_14104f4b0
{
public:
	NiPointer_14104f4b0(T* apObject = 0) : m_pObject(apObject) {}
	NiPointer_14104f4b0(NiPointer_14104f4b0&& arPointer) throw() : m_pObject(arPointer.m_pObject) { arPointer.m_pObject = 0; }
	NiPointer_14104f4b0& operator=(NiPointer_14104f4b0&& arPointer)
	{
		T* old = m_pObject;
		m_pObject = arPointer.m_pObject;
		arPointer.m_pObject = 0;
		if (old)
		{
			old->DecRefCount();
		}
		return *this;
	}
	~NiPointer_14104f4b0() throw()
	{
		if (m_pObject)
		{
			m_pObject->DecRefCount();
		}
	}
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle_14104f4b0
{
public:
	BSUntypedPointerHandle_14104f4b0() : iHandle(0) {}
	BSUntypedPointerHandle_14104f4b0(const BSUntypedPointerHandle_14104f4b0& arHandle) : iHandle(arHandle.iHandle) {}

	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle_14104f4b0<21, 5> >
class BSPointerHandle_14104f4b0
{
public:
	bool IsValid() const { return Handle.iHandle != 0; }

	HANDLE Handle;
};

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool FUN_140023870(const BSPointerHandle_14104f4b0<Actor_14104f4b0>& arHandle, NiPointer_14104f4b0<Actor_14104f4b0>& arSmartPointer) throw();
// Actor::IsBashing
bool FUN_140e00d10(const Actor_14104f4b0* apActor) throw();
// Actor::GetBlocking
bool FUN_140db86a0(const Actor_14104f4b0* apActor) throw();

// The invalid (null) Actor_14104f4b0 handle (no symbol yet).
extern const BSPointerHandle_14104f4b0<Actor_14104f4b0> g_1438cce04;

class CombatController_14104f4b0
{
public:
	unsigned char pad00[0x68];
	BSPointerHandle_14104f4b0<Actor_14104f4b0> hAttacker;
	unsigned char pad6c[0x178 - 0x6c];
	NiPointer_14104f4b0<Actor_14104f4b0> spCachedAttacker;
};

class CombatInventoryItem_14104f4b0
{
public:
	virtual ~CombatInventoryItem_14104f4b0();
	virtual bool CheckBusy(CombatController_14104f4b0* apCombatController) const;

	unsigned char pad08[0x38 - 8];
};

class CombatInventoryItemShield_14104f4b0 : public CombatInventoryItem_14104f4b0
{
public:
	bool FUN_14104fc70(CombatController_14104f4b0* apCombatController) const;

	float fMaxRange;
};

// A combat actor reference: its cached pointer, or its handle when there is none.
struct CombatActorRef_14104f4b0
{
	CombatActorRef_14104f4b0(BSPointerHandle_14104f4b0<Actor_14104f4b0> aHandle, Actor_14104f4b0* apCachedActor) throw() :
		pCachedActor(apCachedActor),
		hActor(apCachedActor ? g_1438cce04 : aHandle)
	{
	}

	Actor_14104f4b0* pCachedActor;
	BSPointerHandle_14104f4b0<Actor_14104f4b0> hActor;
};

// A combat actor resolved from its reference, keeping a reference while it lives.
struct CombatActorLookup_14104f4b0
{
	CombatActorLookup_14104f4b0(const CombatActorRef_14104f4b0& arRef) throw()
	{
		if (arRef.hActor.IsValid())
		{
			FUN_140023870(arRef.hActor, spActor);
			pActor = spActor;
		}
		else
		{
			pActor = arRef.pCachedActor;
		}
	}

	NiPointer_14104f4b0<Actor_14104f4b0> spActor;
	Actor_14104f4b0* pActor;
};

struct CombatActorPointer_14104f4b0
{
	CombatActorPointer_14104f4b0(CombatActorLookup_14104f4b0&& arLookup) throw() :
		spActor(static_cast<NiPointer_14104f4b0<Actor_14104f4b0>&&>(arLookup.spActor)),
		pActor(arLookup.pActor)
	{
	}

	NiPointer_14104f4b0<Actor_14104f4b0> spActor;
	Actor_14104f4b0* pActor;
};

// CombatInventoryItemShield::CheckBusy
bool CombatInventoryItemShield_14104f4b0::FUN_14104fc70(CombatController_14104f4b0* apCombatController) const
{
	CombatActorPointer_14104f4b0 spattacker(CombatActorLookup_14104f4b0(CombatActorRef_14104f4b0(apCombatController->hAttacker, apCombatController->spCachedAttacker)));
	return FUN_140e00d10(spattacker.pActor) || FUN_140db86a0(spattacker.pActor);
}
}   // namespace f4m_14104fc70

// @f4 0x14104fe90
namespace f4m_14104fe90 {
struct Object
{
    uint8_t unknown000[0x38];
    float unknown038;
};

struct Array
{
    uint8_t unknown000[0x8];
    uint8_t* unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
};

void FUN_14104dc90(Object* object, Array* array);
void FUN_140d0a110(Array* array, uint32_t size);

void FUN_14104fe90(Object* object, Array* array)
{
    FUN_14104dc90(object, array);
    float value = object->unknown038;
    uint32_t newSize = array->unknown014 + 4;
    if (newSize > array->unknown010)
    {
        FUN_140d0a110(array, newSize);
    }
    uint32_t offset = array->unknown014;
    float* destination = (float*)(array->unknown008 + offset);
    *destination = value;
    array->unknown014 = newSize;
}
}   // namespace f4m_14104fe90

// @f4 0x14104fef0
namespace f4m_14104fef0 {
class TorchLoadBuffer;
void FUN_140d06e20(TorchLoadBuffer* buffer, void* data, uint32_t size, uint32_t readSize);  // reads raw bytes
void FUN_1402f8100(void* value, TorchLoadBuffer* buffer);                                   // loads the member at +0x10
void FUN_14104d980(void* value, TorchLoadBuffer* buffer);                                   // loads the member at +0x28
void FUN_1408ab020(void* value, TorchLoadBuffer* buffer);                                   // loads the member at +0x24

// src: RTTI (.?AVCombatInventoryItemTorch@@, a CombatInventoryItem); fields from this function
struct CombatInventoryItemTorchLoadView {
    void* vtable;
    void* unk08;
    uint8_t unk10[0x10];  // 10
    float unk20;          // 20
    uint32_t unk24;       // 24
    uint8_t unk28[0x10];  // 28
    float unk38;          // 38
};

void FUN_14108b4b0(CombatInventoryItemTorchLoadView* item, TorchLoadBuffer* buffer);  // the base object's load

// src: RTTI (slot 4 of CombatInventoryItemTorch's vtable); the function's name is not known. Loads the base object,
// the member at +0x10, the float at +0x20, the members at +0x28 and +0x24, then the float at +0x38.
void FUN_14104fef0(CombatInventoryItemTorchLoadView* item, TorchLoadBuffer* buffer)
{
    FUN_14108b4b0(item, buffer);
    FUN_1402f8100(item->unk10, buffer);
    FUN_140d06e20(buffer, &item->unk20, 4, 4);
    FUN_14104d980(item->unk28, buffer);
    FUN_1408ab020(&item->unk24, buffer);
    FUN_140d06e20(buffer, &item->unk38, 4, 4);
}
}   // namespace f4m_14104fef0

// @f4 0x14104ff70
namespace f4m_14104ff70 {
extern uint32_t DAT_145ad7834, DAT_145ad7830;
extern const char DAT_142d5c740[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatInventoryItemTorch; caches the registered type ID.
uint32_t FUN_14104ff70() {
    if (!(DAT_145ad7834 & 1)) {
        DAT_145ad7834 |= 1;
        return DAT_145ad7830 = FUN_14108a550(DAT_142d5c740);
    }
    return DAT_145ad7830;
}
}   // namespace f4m_14104ff70

// @f4 0x14104ffb0
namespace f4m_14104ffb0 {
class CombatInventoryItemTorch;

unsigned int FUN_14104ffb0(const CombatInventoryItemTorch*)
{
    return 0x9u;
}
}   // namespace f4m_14104ffb0

// @f4 0x14104ffc0
namespace f4m_14104ffc0 {
class CombatInventoryItemTorch;

unsigned int FUN_14104ffc0(const CombatInventoryItemTorch*)
{
    return 0x3u;
}
}   // namespace f4m_14104ffc0

// @f4 0x14104ffd0
namespace f4m_14104ffd0 {
class CombatInventoryItemTorch;

unsigned int FUN_14104ffd0(const CombatInventoryItemTorch*)
{
    return 0x3u;
}
}   // namespace f4m_14104ffd0
