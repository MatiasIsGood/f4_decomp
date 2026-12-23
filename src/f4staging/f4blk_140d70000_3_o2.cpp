// src/f4staging/f4blk_140d70000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"

// @f4 0x140d73610
namespace f4m_140d73610 {
uint64_t FUN_140e2cd40();

uint8_t FUN_140d73610(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x3a8);
    if (!(value1 == 0x7fffffff)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x43c);
        if (!((static_cast<uint8_t>((value2 >> 10)) & 1) != 0)) {
            const uint64_t callResult1 = FUN_140e2cd40();
            const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x3a8);
            if (!(static_cast<uint32_t>(callResult1) > value4)) {
                return 1;
            }
            *reinterpret_cast<uint32_t*>(arg1 + 0x3a8) = 0x7fffffff;
            return 0;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_140d73610

// @f4 0x140d73660
namespace f4m_140d73660 {
extern "C" int32_t DAT_145ac73ec;
extern "C" int8_t DAT_145ac73e1;
extern "C" int32_t DAT_14371c4a0;
extern "C" int32_t DAT_145ac73e8;

extern "C" void FUN_140d73660(void* self, uint8_t flag)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<uint32_t*>(p + 0x43C) &= 0xFFFFFBFFU;
    if (flag != 0) {
        int32_t edx = DAT_145ac73ec;
        int32_t eax = DAT_145ac73e1;
        eax += DAT_14371c4a0;
        edx <<= 4;
        edx |= DAT_145ac73e8;
        edx <<= 9;
        edx |= eax;
        *reinterpret_cast<uint32_t*>(p + 0x3A8) = edx;
    } else {
        *reinterpret_cast<uint32_t*>(p + 0x3A8) = 0x7FFFFFFF;
    }
}
}   // namespace f4m_140d73660

// @f4 0x140d736b0
namespace f4m_140d736b0 {
uint64_t FUN_140e2cd40();

uint8_t FUN_140d736b0(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x3a8);
    if (!(value1 == 0x7fffffff)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x43c);
        if (!((static_cast<uint8_t>((value2 >> 10)) & 1) == 0)) {
            const uint64_t callResult1 = FUN_140e2cd40();
            const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x3a8);
            if (!(static_cast<uint32_t>(callResult1) > value4)) {
                return 1;
            }
            *reinterpret_cast<uint32_t*>(arg1 + 0x43c) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x43c) & 0xfffffbffu);
            *reinterpret_cast<uint32_t*>(arg1 + 0x3a8) = 0x7fffffff;
            return 0;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_140d736b0

// @f4 0x140d73710
namespace f4m_140d73710 {
extern "C" int DAT_145ac73ec;
extern "C" char DAT_145ac73e1;
extern "C" int DAT_14371c4b8;
extern "C" int DAT_145ac73e8;

struct Cls_140d73710 {
    uint8_t unk00[0x3a8];
    uint32_t f3a8;
    uint8_t unk3ac[0x90];
    uint32_t f43c;
};

extern "C" void FUN_140d73710(Cls_140d73710* self, uint8_t flag)
{
    if (flag) {
        self->f43c |= 0x400;
        int edx = DAT_145ac73ec;
        int eax = DAT_145ac73e1;
        eax += DAT_14371c4b8;
        edx <<= 4;
        edx |= DAT_145ac73e8;
        edx <<= 9;
        edx |= eax;
        self->f3a8 = static_cast<uint32_t>(edx);
    } else {
        self->f43c &= 0xFFFFFBFF;
        self->f3a8 = 0x7FFFFFFF;
    }
}
}   // namespace f4m_140d73710

// @f4 0x140d73a00
namespace f4m_140d73a00 {
struct Part;
int FUN_140e72d50(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    int FUN_140d73a00();
};

// Hands the part on when there is one.
int Owner::FUN_140d73a00()
{
    if (part)
        return FUN_140e72d50(part);
    return 0;
}
}   // namespace f4m_140d73a00

// @f4 0x140d73a20
namespace f4m_140d73a20 {
class CFilter
{
public:
	CFilter() {}
	CFilter(const CFilter& arFilter) : uiFilter(arFilter.uiFilter) {}

	unsigned int GetLayer() const { return uiFilter & 0x7f; }

	unsigned int uiFilter;
};

class bhkNPCollisionObject
{
public:
	CFilter GetCollisionFilterInfo() const;
};

class bhkCharacterController
{
public:
	void SetNoSim(bool abNoSim);
};

class AIProcess
{
public:
	bhkCharacterController* GetCharController();
};

class TaskQueueInterface
{
public:
	void QueueHavokCollisionFilterChange(bhkNPCollisionObject* apObject, unsigned int auiFilter);
};

// The task queue singleton (no symbol yet).
extern TaskQueueInterface* g_145ac64f0;

class MagicTarget
{
public:
	virtual ~MagicTarget();

	unsigned char pad08[0x18 - 8];
};

class ActorState
{
public:
	virtual void Pad00();
	virtual void Pad01();
	virtual void Pad02();
	virtual void Pad03();
	virtual void Pad04();
	virtual void Pad05();
	virtual void Pad06();
	virtual void Pad07();
	virtual void Pad08();
	virtual void Pad09();
	virtual void Pad0a();
	virtual void Pad0b();
	virtual void Pad0c();
	virtual void Pad0d();
	virtual void Pad0e();
	virtual void Pad0f();
	virtual void Pad10();
	virtual void Pad11();
	virtual void Pad12();
	virtual void Pad13();
	virtual void Pad14();
	virtual void Pad15();
	virtual void Pad16();
	virtual void Pad17();
	virtual void Pad18();
	virtual void Pad19();
	virtual void Pad1a();
	virtual void Pad1b();
	virtual void Pad1c();
	virtual void Pad1d();
	virtual void Pad1e();
	virtual void Pad1f();
	virtual void Pad20();
	virtual void Pad21();
	virtual void Pad22();
	virtual void Pad23();
	// vtable slot 36 (+0x120); returns nonzero while the actor is in a state that keeps collision off. Real name unconfirmed.
	virtual int VFunc24() const;

	unsigned char pad08[0x10 - 8];
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
	void EnableCollision() const;

	unsigned char pad138[0x300 - 0x138];
	AIProcess* currentProcess;
};

enum COL_LAYER
{
	COL_LAYER_CHARCONTROLLER = 30
};

// src: PC_PDB_2019 0x140d73a20
void Actor::EnableCollision() const
{
	if (currentProcess)
	{
		bhkCharacterController* controller = currentProcess->GetCharController();
		if (controller)
		{
			controller->SetNoSim(false);
			if (!VFunc24())
			{
				bhkNPCollisionObject* collisionObject = reinterpret_cast<bhkNPCollisionObject*>(controller);
				CFilter filter = collisionObject->GetCollisionFilterInfo();
				if (filter.GetLayer() == COL_LAYER_CHARCONTROLLER)
				{
					filter.uiFilter &= ~0x8000u;
				}
				g_145ac64f0->QueueHavokCollisionFilterChange(collisionObject, filter.uiFilter);
			}
		}
	}
}
}   // namespace f4m_140d73a20

// @f4 0x140d73ab0
namespace f4m_140d73ab0 {
struct Delegate_140d73ab0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual int unk120();
};

struct Owner_140d73ab0 {
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    uint64_t unk18;    
    uint64_t unk20;    
    uint64_t unk28;    
    uint64_t unk30;    
    uint64_t unk38;    
    uint64_t unk40;    
    uint64_t unk48;    
    uint64_t unk50;    
    uint64_t unk58;    
    uint64_t unk60;    
    uint64_t unk68;    
    uint64_t unk70;    
    uint64_t unk78;    
    uint64_t unk80;    
    uint64_t unk88;    
    uint64_t unk90;    
    uint64_t unk98;    
    uint64_t unka0;    
    uint64_t unka8;    
    uint64_t unkb0;    
    uint64_t unkb8;    
    uint64_t unkc0;    
    uint64_t unkc8;    
    uint64_t unkd0;    
    uint64_t unkd8;    
    uint64_t unke0;    
    uint64_t unke8;    
    uint64_t unkf0;    
    uint64_t unkf8;    
    uint64_t unk100;   
    uint64_t unk108;   
    uint64_t unk110;   
    uint64_t unk118;   
    uint64_t unk120;   
    Delegate_140d73ab0 delegate; 
    uint64_t unk130;   
    uint64_t unk138;   
    uint64_t unk140;   
    uint64_t unk148;   
    uint64_t unk150;   
    uint64_t unk158;   
    uint64_t unk160;   
    uint64_t unk168;   
    uint64_t unk170;   
    uint64_t unk178;   
    uint64_t unk180;   
    uint64_t unk188;   
    uint64_t unk190;   
    uint64_t unk198;   
    uint64_t unk1a0;   
    uint64_t unk1a8;   
    uint64_t unk1b0;   
    uint64_t unk1b8;   
    uint64_t unk1c0;   
    uint64_t unk1c8;   
    uint64_t unk1d0;   
    uint64_t unk1d8;   
    uint64_t unk1e0;   
    uint64_t unk1e8;   
    uint64_t unk1f0;   
    uint64_t unk1f8;   
    uint64_t unk200;   
    uint64_t unk208;   
    uint64_t unk210;   
    uint64_t unk218;   
    uint64_t unk220;   
    uint64_t unk228;   
    uint64_t unk230;   
    uint64_t unk238;   
    uint64_t unk240;   
    uint64_t unk248;   
    uint64_t unk250;   
    uint64_t unk258;   
    uint64_t unk260;   
    uint64_t unk268;   
    uint64_t unk270;   
    uint64_t unk278;   
    uint64_t unk280;   
    uint64_t unk288;   
    uint64_t unk290;   
    uint64_t unk298;   
    uint64_t unk2a0;   
    uint64_t unk2a8;   
    uint64_t unk2b0;   
    uint64_t unk2b8;   
    uint64_t unk2c0;   
    uint64_t unk2c8;   
    uint64_t unk2d0;   
    uint64_t unk2d8;   
    uint64_t unk2e0;   
    uint64_t unk2e8;   
    uint64_t unk2f0;   
    uint64_t unk2f8;   
    void* subObject;   
};

struct Worker_140d73ab0 {
    uint64_t unk00;    
};

extern void* DAT_145ac64f0;

Worker_140d73ab0* FUN_140e72d50(void* subObject);
void FUN_141d9b6c0(Worker_140d73ab0* worker, bool enabled);
void FUN_141d80640(Worker_140d73ab0* worker, uint32_t* outFlags);
void FUN_140d5a430(void* global, Worker_140d73ab0* worker, uint32_t flags);

void FUN_140d73ab0(Owner_140d73ab0* object)
{
    void* subObject = object->subObject;
    if (subObject == 0)
        return;

    Worker_140d73ab0* worker = FUN_140e72d50(subObject);
    if (worker == 0)
        return;

    FUN_141d9b6c0(worker, true);

    if (object->delegate.unk120() != 0)
        return;

    uint32_t flags;
    FUN_141d80640(worker, &flags);
    if ((flags & 0x7f) == 0x1e)
        flags |= 0x8000;
    FUN_140d5a430(DAT_145ac64f0, worker, flags);
}
}   // namespace f4m_140d73ab0

// @f4 0x140d73b40
namespace f4m_140d73b40 {
char* FUN_140e72d50(char*);
void FUN_141d98f60(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d73b40(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        char* result2 = FUN_140e72d50(value1);
        if (result2 != 0) {
            FUN_141d98f60(result2, 6);
        }
        return;
    }
}
}   // namespace f4m_140d73b40

// @f4 0x140d73b80
namespace f4m_140d73b80 {
extern "C" void* FUN_140e72d50(void* self);
extern "C" uint32_t FUN_140dc5e80(void* self);
extern "C" void FUN_141d98f60(void* self, uint32_t value);

extern "C" void FUN_140d73b80(void* self)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x300);
    if (obj != nullptr) {
        void* result = FUN_140e72d50(obj);
        if (result != nullptr) {
            uint32_t value = FUN_140dc5e80(self);
            FUN_141d98f60(result, value);
        }
    }
}
}   // namespace f4m_140d73b80

// @f4 0x140d73bd0
namespace f4m_140d73bd0 {
struct Part;
bool FUN_140e72e30(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    bool FUN_140d73bd0();
};

// Hands the part on when there is one.
bool Owner::FUN_140d73bd0()
{
    if (part)
        return FUN_140e72e30(part);
    return false;
}
}   // namespace f4m_140d73bd0

// @f4 0x140d73bf0
namespace f4m_140d73bf0 {
class Actor;

// src: RTTI (slot 200 of Actor's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140d73bf0(Actor* object)
{
}
}   // namespace f4m_140d73bf0

// @f4 0x140d73c00
namespace f4m_140d73c00 {
class TESObjectREFR
{
public:
    float GetDistanceSqFromPoint(const NiPoint3& akPoint) const;

    char pad00[0xd0];
    NiPoint3 data_pos;      // 0xd0
};

class TESRace
{
public:
    char pad00[0x1ac];
    int iSize;              // 0x1ac
};

class Actor : public TESObjectREFR
{
public:
    unsigned int CheckHighDetail();

    char pad0dc[0x418 - 0xdc];
    TESRace* pRace;         // 0x418
};

extern TESObjectREFR* DAT_145aa4388;        // PlayerCharacter::pSingleton
extern const float DAT_14371b0d8;
extern const float DAT_14371b078;

// src: PC_PDB_2019 0x140d73c00
unsigned int Actor::CheckHighDetail()
{
    float fDist = GetDistanceSqFromPoint(DAT_145aa4388->data_pos);
    float fRange = pRace->iSize == 3 ? DAT_14371b0d8 : DAT_14371b078;
    return fRange * fRange >= fDist;
}
}   // namespace f4m_140d73c00

// @f4 0x140d73d30
namespace f4m_140d73d30 {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void FUN_140e29120(Part* part);

// Passes the part on when there is one.
void FUN_140d73d30(Owner* owner)
{
    if (owner->part)
        FUN_140e29120(owner->part);
}
}   // namespace f4m_140d73d30

// @f4 0x140d73d50
namespace f4m_140d73d50 {
struct Object;

struct Object
{
	char pad00[0x2d0];
	unsigned int u2d0;
	char pad2d4[0xb8];
	float f38c;
};



unsigned char FUN_140d73d50(Object* apThis)
{
	unsigned int v0 = apThis->u2d0;
	unsigned int v1 = v0 >> 8;
	if (((unsigned char)(v1) & 1))
	{
	if (((unsigned char)(v0 >> 7) & 1))
	{
	if (0.0f >= apThis->f38c)
	{
	return 0;
	}
	}
	}
	return 1;
}
}   // namespace f4m_140d73d50

// @f4 0x140d73d80
namespace f4m_140d73d80 {
extern "C" void* DAT_1459d6fd0;
extern "C" void* DAT_145ac64f0;
extern "C" void FUN_140d5d6f0(void* self, void* obj);

extern "C" void FUN_140d73d80(void* self)
{
    if (self == DAT_1459d6fd0) {
        return;
    }
    uint32_t flags = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
    uint8_t bit = static_cast<uint8_t>(flags >> 0xB);
    if (bit & 1) {
        return;
    }
    FUN_140d5d6f0(DAT_145ac64f0, self);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x440) |= 0x400;
}
}   // namespace f4m_140d73d80

// @f4 0x140d73dd0
namespace f4m_140d73dd0 {
extern "C" uint32_t FUN_140d73dd0(void* rcx)
{
    uint64_t* ptr_ptr = (uint64_t*)((uint8_t*)rcx + 0x300);
    uint64_t rax = *ptr_ptr;

    if (rax != 0)
    {
        uint8_t* target = (uint8_t*)rax + 0xdf;
        return (uint32_t)*target;
    }
    else
    {
        return 0xffffffff;
    }
}
}   // namespace f4m_140d73dd0

// @f4 0x140d73df0
namespace f4m_140d73df0 {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void FUN_140e2add0(Part* part);

// Passes the part on when there is one.
void FUN_140d73df0(Owner* owner)
{
    if (owner->part)
        FUN_140e2add0(owner->part);
}
}   // namespace f4m_140d73df0

// @f4 0x140d73e10
namespace f4m_140d73e10 {
struct Part;
bool FUN_140e2adb0(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    bool FUN_140d73e10();
};

// Hands the part on when there is one.
bool Owner::FUN_140d73e10()
{
    if (part)
        return FUN_140e2adb0(part);
    return false;
}
}   // namespace f4m_140d73e10

// @f4 0x140d73e30
namespace f4m_140d73e30 {
extern int* DAT_143797790[];

struct Actor;
struct TESPackage;
struct AIProcess;
extern int FUN_140e2a740(AIProcess* process);

struct TESPackage
{
    char gap0[0x24];
    unsigned char cPackType;
    char gap25[0x9b];
    int ePROCEDURE_TYPE;
};

struct CurrentPackageType
{
    char gap0[0x20];
    TESPackage* pPackage;
};

struct AIProcess
{
    CurrentPackageType CurrentPackage;
};

struct ActorProc
{
    char gap0[0x300];
    AIProcess* pCurrentProcess;
};

// Actor::GetAlertSearch  // src: PDB 1.10.155
bool FUN_140d73e30(ActorProc* thisActor)
{
    bool found = false;
    AIProcess* process = thisActor->pCurrentProcess;
    if (process != nullptr)
    {
        TESPackage* package = process->CurrentPackage.pPackage;
        if (package != nullptr && package->cPackType == 30)
        {
            int procType = package->ePROCEDURE_TYPE;
            int runIndex = FUN_140e2a740(process);
            if (DAT_143797790[procType][runIndex] == 0x2f)
                found = true;
        }
    }
    return found;
}
}   // namespace f4m_140d73e30

// @f4 0x140d73ea0
namespace f4m_140d73ea0 {
struct Object;
struct Object2;

struct Object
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
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual void vf199();
    virtual void vf200();
    virtual void vf201();
    virtual void vf202();
    virtual void vf203();
    virtual void vf204();
    virtual void vf205();
    virtual void vf206();
    virtual void vf207();
    virtual void vf208();
    virtual void vf209();
    virtual void vf210();
    virtual void vf211();
    virtual void vf212();
    virtual void vf213();
    virtual void vf214();
    virtual void vf215();
    virtual void vf216();
    virtual void vf217();
    virtual void vf218();
    virtual void vf219();
    virtual void vf220();
    virtual void vf221();
    virtual void vf222();
    virtual void vf223();
    virtual void vf224();
    virtual void vf225();
    virtual void vf226();
    virtual void vf227();
    virtual void vf228();
    virtual void vf229();
    virtual void vf230();
    virtual void vf231();
    virtual void vf232();
    virtual void vf233();
    virtual void vf234();
    virtual void vf235();
    virtual void vf236();
    virtual void vf237();
    virtual void vf238();
    virtual void vf239();
    virtual void vf240();
    virtual void vf241();
    virtual void vf242();
    virtual void vf243();
    virtual void vf244();
    virtual void vf245();
    virtual void vf246();
    virtual void vf247();
    virtual void vf248();
    virtual void vf249();
    virtual void vf250();
    virtual void vf251();
    virtual void vf252();
    virtual void vf253();
    virtual unsigned char vf254();
    uint8_t pad8[0x2c8];
    int m2d0; // +0x2d0
    uint8_t pad2d4[0x54];
    Object2* m328; // +0x328
    uint8_t pad330[0x50];
    int m380; // +0x380
};

struct Object2
{
    uint8_t pad0[0x6c];
    int m6c; // +0x6c
};

unsigned char FUN_14089e270(void*);

void FUN_140d73ea0(Object* apArg1)
{
    if (apArg1->vf254() != 0)
    {
        if (apArg1->m328 == 0)
        {
            return;
        }
        void* value = apArg1->m328;
        apArg1->m380 = apArg1->m328->m6c;
        if (FUN_14089e270(value) != 0)
        {
            apArg1->m2d0 |= 0x4000;
            return;
        }
        apArg1->m2d0 &= -0x4001;
        return;
    }
    apArg1->m2d0 &= -0x4001;
    (&apArg1->m380)[0] = 0;
}
}   // namespace f4m_140d73ea0

// @f4 0x140d73f20
namespace f4m_140d73f20 {
uint64_t FUN_140d892e0(uint64_t, uint32_t);
uint64_t FUN_140e454a0(uint64_t, uint64_t, uint8_t);

uint64_t FUN_140d73f20(uint64_t arg1)
{
    FUN_140d892e0(arg1, 0);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x300);
    return FUN_140e454a0(value2, arg1, 1);
}
}   // namespace f4m_140d73f20

// @f4 0x140d73f50
namespace f4m_140d73f50 {
// ExtraDataList layout.  // src: PDB 1.10.155
struct BaseExtraList { char pad0[1]; };
struct ExtraRWLock { char pad0[0x20]; };
struct ExtraDataList {
    char pad0[8];
    BaseExtraList extraData;                     // offset 0x08
    char pad1[0x20 - 8 - sizeof(BaseExtraList)];
    ExtraRWLock extraRWLock;                     // offset 0x20
};
extern "C" {
void FUN_141b10930(BSSpinLock* lock);            // BSReadWriteLock::LockForRead
void FUN_141b10bf0(BSSpinLock* lock);            // BSReadWriteLock::UnlockRead
unsigned char FUN_140080710(BaseExtraList* extraData, unsigned char type); // BaseExtraList::HasExtra
unsigned char FUN_14008b1d0(ExtraDataList* extraList); // ExtraDataList::GetGhost
}
struct MagicTargetCore { void** vtable; };
struct MagicTarget { char pad0[0x68]; MagicTargetCore core; };
struct CachedValues { char pad0[0x2c]; unsigned int flags; };
struct AIProcess { char pad0[0x58]; CachedValues* cachedValues; };
struct Actor {
    char pad0[0xe0];
    MagicTarget* magicTarget;                    // offset 0xe0
    char pad1[0x100 - 0xe0 - sizeof(void*)];
    ExtraDataList* extraList;                    // offset 0x100
    char pad2[0x300 - 0x100 - sizeof(void*)];
    AIProcess* currentProcess;                   // offset 0x300
};

struct ReadGuard {
    BSSpinLock* lock;
    ReadGuard(BSSpinLock* p) : lock(p) { FUN_141b10930(lock); }
    ~ReadGuard() { if (lock) FUN_141b10bf0(lock); }
};

unsigned char FUN_140d73f50(Actor* actor)
{
    unsigned char result = 0;
    MagicTarget* magic = actor->magicTarget;
    MagicTargetCore* core = &magic->core;
    result = ((unsigned char (__fastcall *)(MagicTargetCore*))core->vtable[0x40 / sizeof(void*)])(core);

    unsigned char hasGhostExtra;
    {
        ExtraDataList* pPtr = actor->extraList;
        ReadGuard guard((BSSpinLock*)&pPtr->extraRWLock);
        hasGhostExtra = (unsigned char)FUN_140080710(&pPtr->extraData, 0x1f);
    }

    if (hasGhostExtra)
    {
        AIProcess* process = actor->currentProcess;
        if (process)
        {
            CachedValues* cached = process->cachedValues;
            if (cached)
                result = (cached->flags >> 0x14) & 1u;
            else
                result = 0;
        }
        else
            result = FUN_14008b1d0(actor->extraList);
    }
    return result;
}
}   // namespace f4m_140d73f50
