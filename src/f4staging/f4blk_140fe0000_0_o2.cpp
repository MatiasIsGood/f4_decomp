// src/f4staging/f4blk_140fe0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"

// @f4 0x140fe0300
namespace f4m_140fe0300 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x4];
    int m4; // +0x4
    unsigned char m8; // +0x8
    uint8_t pad9[0x119];
    unsigned char m122; // +0x122
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual unsigned char vf192(int);
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void FUN_14000ac90(void*, void*);
unsigned char FUN_140699520(int);

unsigned char FUN_140fe0300(Object* apArg1)
{
    Object2* tmp;
    void* value2;
    void* value;
    Object4* sub;
    long result;
    tmp = 0;
    FUN_14000ac90(&apArg1->m8, &tmp);
    Object3* value3;
    unsigned char value4;
    if (tmp != 0)
    {
        value = tmp;
        if (!((((tmp->vf192(0) == 0 && FUN_140699520(apArg1->m4) != 0) && (apArg1->m122 & 2) == 0) && (apArg1->m122 & 1) == 0) && (apArg1->m122 & 4) == 0))
        {
            value2 = value;
            goto L_64;
        }
        value3 = (Object3*)value;
        value4 = 1;
    }
    else
    {
        value2 = tmp;
        L_64: ;
        value3 = (Object3*)value2;
        value4 = 0;
    }
    if (value3 != 0)
    {
        sub = (Object4*)&value3->m20;
        result = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
    return value4;
}
}   // namespace f4m_140fe0300

// @f4 0x140fe04d0
namespace f4m_140fe04d0 {
// src: PC_PDB_2019 0x140fe04d0

struct RefCounted_140fe04d0
{
	virtual void vf00(unsigned int flags);
	virtual void vf08();
	long refCount;  // 08
};

struct BSUntypedPointerHandle_140fe04d0
{
	unsigned int value;
};

struct BSPointerHandle_140fe04d0
{
	BSUntypedPointerHandle_140fe04d0 handle;
	BSPointerHandle_140fe04d0(const BSPointerHandle_140fe04d0& o) : handle(o.handle) {}
};

struct NiPointer_140fe04d0
{
	RefCounted_140fe04d0* object;

	NiPointer_140fe04d0& operator=(const NiPointer_140fe04d0& o)
	{
		RefCounted_140fe04d0* old = object;
		RefCounted_140fe04d0* n = o.object;
		if (old != n) {
			if (n)
				_InterlockedIncrement(&n->refCount);
			object = n;
			if (old) {
				if (_InterlockedDecrement(&old->refCount) == 0)
					old->vf08();
			}
		}
		return *this;
	}
};

struct VATSCommand_140fe04d0
{
	unsigned int unk00;
	unsigned int type;  // 04
	unsigned int target;  // 08
	unsigned int unk0c;
	NiPointer_140fe04d0 aim;  // 10
	unsigned int unk18;
	unsigned int unk1c;
	unsigned int unk20;
	unsigned int unk24;
	unsigned int unk28;
	unsigned int unk2c;
	unsigned int unk30;
	unsigned int unk34;
	unsigned int unk38;
	unsigned int unk3c;
	unsigned int unk40;
	unsigned int unk44;
	unsigned int unk48;
	unsigned int unk4c;
	unsigned int unk50;
	unsigned int unk54;
	unsigned int unk58;
	unsigned int unk5c;
	unsigned int unk60;
	unsigned int unk64;
	unsigned int unk68;
	unsigned int unk6c;
	unsigned int unk70;
	unsigned int unk74;
	unsigned int unk78;
	unsigned int unk7c;
	unsigned int unk80;
	unsigned int unk84;
	unsigned int unk88;
	unsigned int unk8c;
	unsigned int unk90;
	unsigned int unk94;
	unsigned int unk98;
	unsigned int unk9c;
	unsigned int unka0;
	unsigned int unka4;
	unsigned int unka8;
	unsigned int unkac;
	unsigned int unkb0;
	unsigned int unkb4;
	unsigned int unkb8;
	unsigned int unkbc;
	unsigned int unkc0;
	unsigned int unkc4;
	unsigned int unkc8;
	unsigned int unkcc;
	unsigned int unkd0;
	unsigned int unkd4;
	unsigned int unkd8;
	unsigned int unkdc;
	unsigned int unke0;
	unsigned int unke4;
	unsigned int unke8;
	unsigned int unkec;
	unsigned int unkf0;
	unsigned int unkf4;
	unsigned int unkf8;
	unsigned int unkfc;
	unsigned int unk100;
	unsigned int unk104;
	unsigned int unk108;
	float unk10c;
	unsigned int unk110;
	unsigned int unk114;
	unsigned int unk118;
	unsigned int unk11c;
	unsigned char unk120;
	unsigned char unk121;

	void SetTarget(const BSPointerHandle_140fe04d0& h) { target = h.handle.value; }
};

struct SmartPointerCommand_140fe04d0
{
	VATSCommand_140fe04d0* object;
};

class BGSEquipIndex
{
public:
	unsigned int index;
};

class TESObjectWEAP;

template <class T>
class BGSObjectInstanceT
{
public:
	T* object;
	RefCounted_140fe04d0* instanceData;
};

class Actor
{
public:
	BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aIndex) const;
};

extern Actor* DAT_145aa4388;
extern unsigned int DAT_1458e2998;
extern float DAT_1437b32d0;

struct VATS_140fe04d0
{
	static void FUN_140fe04d0(const SmartPointerCommand_140fe04d0& aspSightCommand, BSPointerHandle_140fe04d0 ahTarget, const NiPointer_140fe04d0& aspAimObj);
};

void VATS_140fe04d0::FUN_140fe04d0(const SmartPointerCommand_140fe04d0& aspSightCommand, BSPointerHandle_140fe04d0 ahTarget, const NiPointer_140fe04d0& aspAimObj)
{
	BSPointerHandle_140fe04d0 target(ahTarget);
	VATSCommand_140fe04d0* cmd = aspSightCommand.object;
	BGSEquipIndex equip = { DAT_1458e2998 };
	BGSObjectInstanceT<TESObjectWEAP> weapon = DAT_145aa4388->GetCurrentWeapon(equip);
	RefCounted_140fe04d0* instance = weapon.instanceData;
	if (instance) {
		if (_InterlockedDecrement(&instance->refCount) == 0)
			instance->vf00(1);
	}
	cmd->type = 0xb;
	cmd->SetTarget(target);
	unsigned char& flags = cmd->unk121;
	flags &= 0xef;
	cmd->unk120 = 1;
	aspSightCommand.object->unk121 |= 8;
	aspSightCommand.object->unk10c = DAT_1437b32d0;
	aspSightCommand.object->aim = aspAimObj;
}
}   // namespace f4m_140fe04d0

// @f4 0x140fe05b0
namespace f4m_140fe05b0 {
template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
	BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arOther) { iHandle = arOther.iHandle; return *this; }

	uint32_t iHandle;
};

class TESObjectREFR;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
	BSPointerHandle& operator=(const BSPointerHandle& arOther) { H::operator=(arOther); return *this; }
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* pObject)
	{
		T* pOld = m_pObject;
		if (pOld != pObject)
		{
			if (pObject)
				pObject->IncRefCount();
			m_pObject = pObject;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	NiPointer& operator=(const NiPointer& ptr) { return operator=(ptr.m_pObject); }

	T* m_pObject;
};

class NiAVObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if (_InterlockedDecrement((long*)&m_uiRefCount) == 0)
			DeleteThis();
	}
};

class TBO_InstanceData
{
public:
	virtual void Release(uint32_t auiFlags);
	uint32_t uiRefCount;
};

class TESForm;
class TESObjectWEAP;

class BGSObjectInstance
{
public:
	BGSObjectInstance(const BGSObjectInstance& a);
	~BGSObjectInstance()
	{
		TBO_InstanceData* p = pInstanceData;
		if (p && !_InterlockedDecrement((long*)&p->uiRefCount))
			p->Release(1);
	}

	TESForm* pObject;
	TBO_InstanceData* pInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

template <class T, class R>
class BSTSmartPointer
{
public:
	T* operator->() const { return pPtr; }
	T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

class BGSEquipIndex
{
public:
	uint32_t uiIndex;
};

class Actor
{
public:
	BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
};

class PlayerCharacter;


extern Actor* DAT_145aa4388;
extern BGSEquipIndex DAT_1458e2998;

class ActionPoints
{
public:
	enum Action
	{
		RELOAD = 5
	};
	static float GetActionPoints(Action aeAction, bool abA, bool abB);
};

class VATSCommand
{
public:
	uint32_t uiRefCount;
	uint32_t eType;
	BSPointerHandle<TESObjectREFR> hTarget;
	NiPointer<NiAVObject> spAimObj;
	char pad18[0x108 - 0x18];
	float fAPCost;
	char pad10c[0x120 - 0x10c];
	void SetupReload(BSPointerHandle<TESObjectREFR> ahTarget)
	{
		{
			BGSObjectInstanceT<TESObjectWEAP> kWeapon = DAT_145aa4388->GetCurrentWeapon(DAT_1458e2998);
		}
		eType = ActionPoints::RELOAD;
		hTarget = ahTarget;
		ucFlags &= ~0x10;
		bReady = true;
	}
	bool bReady;
	uint8_t ucFlags;
};

class VATS
{
public:
	static void SetupReloadCommand(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspReloadCommand, BSPointerHandle<TESObjectREFR> ahTarget, const NiPointer<NiAVObject>& aspAimObj);
};

// src: PC_PDB_2019 0x140fe05b0
void VATS::SetupReloadCommand(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspReloadCommand, BSPointerHandle<TESObjectREFR> ahTarget, const NiPointer<NiAVObject>& aspAimObj)
{
	aspReloadCommand->SetupReload(ahTarget);
	aspReloadCommand->fAPCost = ActionPoints::GetActionPoints(ActionPoints::RELOAD, true, false);
	aspReloadCommand->ucFlags |= 8;
	aspReloadCommand->spAimObj = aspAimObj;
}
}   // namespace f4m_140fe05b0

// @f4 0x140fe0690
namespace f4m_140fe0690 {
class TESObjectREFR;

extern void* DAT_1459dc520;

struct ObjectRefPointer
{
    TESObjectREFR* object;

    ObjectRefPointer& FUN_140020650(TESObjectREFR* ref);
};

struct RefTracker
{
    uint8_t unk00[0xa0];
    ObjectRefPointer ref;

    void FUN_140fe0690(TESObjectREFR* candidate);
};

// Takes the candidate reference when none is held yet and its field at +0xe0 is the expected one.
void RefTracker::FUN_140fe0690(TESObjectREFR* candidate)
{
    if (!ref.object && candidate && *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(candidate) + 0xe0) == DAT_1459dc520)
        ref.FUN_140020650(candidate);
}
}   // namespace f4m_140fe0690

// @f4 0x140fe06c0
namespace f4m_140fe06c0 {
class TESForm
{
public:
    virtual ~TESForm();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    inline NiPointer() : m_pObject(0) {}

    inline NiPointer<T>& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
};

class VATS
{
public:
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88;
    NiPointer<TESObjectREFR> spVATSTarget;   // 0x90
    NiPointer<Actor> spVATSAttacker;         // 0x98
    NiPointer<Actor> spStranger;             // 0xa0

    void ClearVATSActors();
};

// src: PC_PDB_2019 0x140fe06c0
void VATS::ClearVATSActors()
{
    spStranger = 0;
    spVATSAttacker = 0;
    spVATSTarget = 0;
}
}   // namespace f4m_140fe06c0

// @f4 0x140fe0d30
namespace f4m_140fe0d30 {
extern "C" void* DAT_1458d0898;
extern "C" float DAT_143726bd0;
extern "C" float DAT_143726be8;
extern "C" float DAT_142c48d60;
extern "C" void* FUN_14204c870();
extern "C" bool FUN_142042160(void* a, void* b);

struct Cls_140fe0d30 {
    uint8_t unk00[0x40];
    uint32_t f40;
};

extern "C" float FUN_140fe0d30(Cls_140fe0d30* self)
{
    if (self->f40 != 0) {
        return DAT_143726bd0;
    }
    void* rbx = DAT_1458d0898;
    void* rax = FUN_14204c870();
    if (FUN_142042160(rbx, rax)) {
        return DAT_143726be8;
    }
    return DAT_142c48d60;
}
}   // namespace f4m_140fe0d30

// @f4 0x140fe0d90
namespace f4m_140fe0d90 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct QueuedRequest140fe0d90 {
    volatile long refCount; // 00
    uint32_t unk04;         // 04
    uint32_t unk08;         // 08
    uint32_t id;            // 0C
};

void FUN_1402bfcd0(QueuedRequest140fe0d90* request) throw(); // drops one reference

class QueuedRequestPtr140fe0d90 {
public:
    QueuedRequestPtr140fe0d90() : ptr(0) {}
    ~QueuedRequestPtr140fe0d90() { FUN_1402bfcd0(ptr); }
    QueuedRequestPtr140fe0d90& operator=(QueuedRequest140fe0d90* object)
    {
        QueuedRequest140fe0d90* old = ptr;
        if (object)
            _InterlockedIncrement(&object->refCount);
        ptr = object;
        FUN_1402bfcd0(old);
        return *this;
    }

    QueuedRequest140fe0d90* ptr;
};

class RequestQueue140fe0d90 {
public:
    uint32_t GetFrontRequestId();

    uint8_t unk00[0x28];
    QueuedRequest140fe0d90** requests; // 28
    uint8_t unk30[8];
    uint32_t requestCount;             // 38
    uint8_t unk3C[0xd0 - 0x3c];
    BSSpinLock lock;                   // D0
};

// src: reasoned name (id of the first queued request, or -1 when the queue is empty)
uint32_t RequestQueue140fe0d90::GetFrontRequestId()
{
    QueuedRequestPtr140fe0d90 front;
    bool found;
    {
        BSAutoLock guard(&lock);
        if (requestCount != 0 && requests[0])
            front = requests[0];
        found = front.ptr != 0;
    }
    return found ? front.ptr->id : 0xffffffff;
}
}   // namespace f4m_140fe0d90
