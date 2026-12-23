// src/f4staging/f4blk_140c50000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x140c5b010
namespace f4m_140c5b010 {
extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d2e9d8[];
    void FUN_141b0f450(void* mgr, uint32_t* state);
    void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* FUN_140c84180(void* mem, void* a, void* b, void* c);
}

struct _140c5b010_Tls {
    uint32_t prev;
    _140c5b010_Tls(uint32_t v) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = v; }
    ~_140c5b010_Tls() { DAT_146a8c9c0 = prev; }
};

struct _140c5b010_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c5b010(void* a, void* b, void* c) {
    _140c5b010_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c5b010_Obj* obj = (_140c5b010_Obj*)FUN_141b0efd0(DAT_1438cc980, 0x98, 0, false);
    if (obj) {
        FUN_140c84180(obj, a, b, c);
        obj->vtbl = DAT_142d2e9d8;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c5b010

// @f4 0x140c5b0d0
namespace f4m_140c5b0d0 {
// Starts the effect: sets flag 0x40, and when the target is an actor that can be disarmed, sets the value at
// +0x80 to 1, runs the base class's start and sets the value at +0x7C to 10.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// src: RTTI (Actor)
class Actor
{
public:
    bool FUN_140d8fc20();   // whether the actor can be disarmed
};

// src: RTTI (MagicTarget; a base of Actor at +0x110)
class MagicTarget
{
public:
    Actor* FUN_140c6cc60();   // the target as an actor, or null
};

// src: RTTI (ActiveEffect; BSIntrusiveRefCounted at +8)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    unsigned char unknown008[0x50];
    MagicTarget* target;      // 058
    unsigned char unknown060[0x1C];
    float unknown07C;         // 07C
    float unknown080;         // 080
    uint32_t flags;           // 084
};

// src: RTTI (StaggerEffect)
class StaggerEffect : public ActiveEffect
{
public:
    void FUN_140c842d0();   // the base class's start
};

// src: RTTI (DisarmEffect)
class DisarmEffect : public StaggerEffect
{
public:
    void FUN_140c5b0d0();
};

void DisarmEffect::FUN_140c5b0d0()
{
    flags |= 0x40;
    Actor* actor = target->FUN_140c6cc60();
    if (actor && actor->FUN_140d8fc20())
    {
        unknown080 = 1.0f;
        StaggerEffect::FUN_140c842d0();
        unknown07C = 10.0f;
    }
}
}   // namespace f4m_140c5b0d0

// @f4 0x140c5b120
namespace f4m_140c5b120 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    uint32_t m38;
    uint8_t pad3c[0x1c];
    void* m58;
};

struct Object2
{
    uint8_t pad0[0x134];
    uint32_t m134;
};

extern void* DAT_145ac64f0;
void FUN_140c4ede0(void*, int);
Object2* FUN_140c6cc60(void*);
void FUN_140d5dcf0(void*, void*, void*) throw();
void* FUN_140d89690(Object2*, void*);

void FUN_140c5b120(Object* apArg1, float apArg2)
{
    auto t1 = apArg1->m58;
    Object2* target = (Object2*)FUN_140c6cc60(t1);
    uint32_t local;
    if (target)
    {
        uint64_t flags;
        flags = target->m134;
        if (((uint8_t)(flags >> 9) & 1) != 0)
        {
            uint64_t actorHandle;
            local = apArg1->m38;
            void* taskQueue = DAT_145ac64f0;
            void* handle;
            handle = FUN_140d89690(target, &actorHandle);
            FUN_140d5dcf0(taskQueue, handle, &local);
            FUN_140c4ede0(apArg1, 0);
        }
    }
}
}   // namespace f4m_140c5b120

// @f4 0x140c5b200
namespace f4m_140c5b200 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5b200(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5b200

// @f4 0x140c5b250
namespace f4m_140c5b250 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5b250(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c5b250

// @f4 0x140c5b2a0
namespace f4m_140c5b2a0 {
// src: PC_PDB_2019 0x140c5b2a0

class DisguiseEffect;

class EffectListener
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void OnActiveStatusChanged(DisguiseEffect* apEffect);   // 11
};

struct EFFECT_STATUS
{
    unsigned int uiStatus : 15;          // 0x00  bits 0-14
    unsigned int bInactive : 1;          // bit 15
    unsigned int uiStatus2 : 16;         // bits 16-31
};

class ActiveEffect
{
public:
    virtual void Unused00();                                             // 0
    virtual void Unused01();                                             // 1
    virtual void Unused02();                                             // 2
    virtual void Unused03();                                             // 3
    virtual void Unused04();                                             // 4
    virtual void Unused05();                                             // 5
    virtual void Unused06();                                             // 6
    virtual void EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate);   // 7

    uint8_t pad08[0x50];                 // 0x08
    EffectListener* pListener;           // 0x58
    uint8_t pad60[0x24];                 // 0x60
    EFFECT_STATUS status;                // 0x84
};

class DisguiseEffect : public ActiveEffect
{
public:
    virtual void EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate);

    uint8_t pad88[0x10];                 // 0x88
    int eState;                          // 0x98
};

void DisguiseEffect::EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate)
{
    bool bWasActive = !status.bInactive;

    ActiveEffect::EvaluateActiveStatus(afTimeDelta, abForceUpdate);

    bool bIsActive = !status.bInactive;
    if (bIsActive && eState == 2)
        status.bInactive = false;
    else
        status.bInactive = true;

    bool bNowActive = !status.bInactive;
    if (pListener != 0 && bNowActive != bWasActive)
        pListener->OnActiveStatusChanged(this);
}
}   // namespace f4m_140c5b2a0

// @f4 0x140c5b330
namespace f4m_140c5b330 {
// Saves the effect as any active effect, then the value at +0x98.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSSaveFormBuffer)
class BGSSaveFormBuffer
{
public:
    void FUN_140d09eb0(const void* data, uint32_t size, uint32_t elementSize, uint32_t option);   // writes data
};

// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    void FUN_140c4f3d0(BGSSaveFormBuffer* buffer) const;   // the active effect's own SaveGame
};

// src: RTTI (DisguiseEffect); the value is named by its offset
class DisguiseEffect : public ActiveEffect
{
public:
    void FUN_140c5b330(BGSSaveFormBuffer* buffer) const;   // SaveGame

    unsigned char unknown008[0x90];
    uint32_t unknown098;   // 098
};

void DisguiseEffect::FUN_140c5b330(BGSSaveFormBuffer* buffer) const
{
    ActiveEffect::FUN_140c4f3d0(buffer);
    buffer->FUN_140d09eb0(&unknown098, 4, 4, 0);
}
}   // namespace f4m_140c5b330

// @f4 0x140c5b380
namespace f4m_140c5b380 {
struct Object;

struct Member98_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x98];
	Member98_Object k98;
};

void FUN_140c4f660();
void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);

void FUN_140c5b380(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140c4f660();
	FUN_140d06e20(auiArg1, &apThis->k98, 4, 4);
}
}   // namespace f4m_140c5b380

// @f4 0x140c5b3c0
namespace f4m_140c5b3c0 {
void FUN_140c4fa00();
void FUN_140c5b3f0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c5b3c0(char* arg0)
{
    FUN_140c4fa00();
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x98));
    if (value2 <= 1) {
        FUN_140c5b3f0(arg0);
    }
}
}   // namespace f4m_140c5b3c0

// @f4 0x140c5b3f0
namespace f4m_140c5b3f0 {
struct Object;
class Result2;
struct Local8;
struct Result5;

struct Object
{
	char pad00[0x48];
	unsigned __int64 u48;
	unsigned __int64 u50;
	char pad58[0x40];
	unsigned int u98;
};

class Result2
{

public:
	virtual void V0();
	virtual void V1();
	volatile long u8;
	char pad0c[0x24];
	unsigned __int64 u30;
};

struct Local8
{
	unsigned __int64 u0;
};

struct Member110_Result5
{
	char data[0x8];
};

struct Result5
{
	char pad00[0x110];
	Member110_Result5 k110;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 DAT_1458cee98;
extern unsigned __int64 DAT_145aa4388;
void FUN_141b0f450(void*, void*);
Result2* FUN_140c5b6b0(unsigned __int64, Object*);
void FUN_140c5bce0(unsigned __int64, void*);
void FUN_140f5f710(Result2*);
Result5* FUN_140eb7bf0(unsigned __int64);
void FUN_140c6b580(void*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

void FUN_140c5b3f0(Object* apThis)
{
	Local8 kLocal8;
	apThis->u98 = 0;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x40, 0, false);
	Result2* v0;
	if (r1)
	{
	Result2* r2 = FUN_140c5b6b0(r1, apThis);
	if (r2)
	{
	_InterlockedIncrement(&r2->u8);
	}
	v0 = (Result2*)r2;
	}
	else
	{
	v0 = 0;
	}
	unsigned __int64 v1 = DAT_1458cee98;
	kLocal8.u0 = (unsigned __int64)v0;
	FUN_140c5bce0(v1, &kLocal8);
	FUN_140f5f710(v0);
	v0->u30 = 0;
	Result5* r5 = FUN_140eb7bf0(DAT_145aa4388);
	if (r5)
	{
	FUN_140c6b580(&r5->k110, apThis->u50, apThis->u48, DAT_145aa4388, 0);
	}
	if (!apThis->u98)
	{
	apThis->u98 = 1;
	}
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V1();
	}
}
}   // namespace f4m_140c5b3f0

// @f4 0x140c5b4f0
namespace f4m_140c5b4f0 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142d2ec18[];
void __fastcall FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall FUN_140c4e360(void* mem, void* a, void* b, void* c);
void __fastcall FUN_140c5b3f0(void* obj);
}

struct AutoTag_140c5b4f0 {
    uint32_t prev;
    AutoTag_140c5b4f0(uint32_t v) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = v; }
    ~AutoTag_140c5b4f0() { DAT_146a8c9c0 = prev; }
};

struct Effect_140c5b4f0 {
    void* vtbl;
    uint8_t pad08[0x90];
    uint32_t f98;
};

// Allocates, constructs, and initializes an active effect instance under guarded TLS tag 0x5c.
// src: PC_PDB_2019 0x140c5b4f0
void* CreateEffect_140c5b4f0(void* a, void* b, void* c) {
    AutoTag_140c5b4f0 guard(0x5c);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Effect_140c5b4f0* obj = reinterpret_cast<Effect_140c5b4f0*>(FUN_141b0efd0(DAT_1438cc980, 0xa0, 0, false));
    if (obj) {
        FUN_140c4e360(obj, a, b, c);
        obj->f98 = 0;
        obj->vtbl = DAT_142d2ec18;
    } else {
        obj = 0;
    }
    FUN_140c5b3f0(obj);
    return obj;
}
}   // namespace f4m_140c5b4f0

// @f4 0x140c5b6b0
namespace f4m_140c5b6b0 {
extern "C" void FUN_140f5f660(void* self, int a);
extern "C" void* FUN_140c6cc60(void* self);
extern "C" void FUN_1400229c0(void* out, void* self);
extern "C" void* DAT_142d2ebd8;
extern "C" uint32_t DAT_1438cce04;

struct Cls_140c5b6b0 {
    void* vftable;
    uint8_t unk08[0x28];
    void* unk30;
    uint32_t unk38;
};

extern "C" Cls_140c5b6b0* FUN_140c5b6b0(Cls_140c5b6b0* self, void* arg)
{
    FUN_140f5f660(self, 8);
    self->unk30 = arg;
    self->vftable = &DAT_142d2ebd8;
    self->unk38 = 0;
    if (arg != nullptr) {
        void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg) + 0x58);
        if (rcx != nullptr) {
            void* rax = FUN_140c6cc60(rcx);
            if (rax != nullptr && (*(reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax) + 0x28)) & 0x3ff) == 0) {
                self->unk38 = DAT_1438cce04;
                return self;
            }
            uint32_t out;
            FUN_1400229c0(&out, rax);
            self->unk38 = out;
        }
    }
    return self;
}
}   // namespace f4m_140c5b6b0

// @f4 0x140c5b740
namespace f4m_140c5b740 {
struct DetectionChecker;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct DetectionChecker
{
    uint8_t pad0[0x2c];
    unsigned int m2c; // +0x2c
    Object5* m30; // +0x30
    unsigned char m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0x48];
    Object6* m48; // +0x48
    uint8_t pad50[0x48];
    int m98; // +0x98
};

struct Object6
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
    virtual int vf103();
};


extern void* DAT_145aa4388;
void* FUN_140023740(void*, void*);
void* FUN_140c4ede0(void*, int);
void* FUN_140c6d1f0(void*, int, unsigned char);
void FUN_140eb0ab0(void*, int);

void FUN_140c5b740(DetectionChecker* apThis)
{
    {
        Object2* tmp;
        if (apThis->m30 == 0)
        {
            tmp = 0;
            FUN_140023740(&apThis->m38, &tmp);
            void* value7 = tmp;
            if (tmp != 0)
            {
                Object3* value2 = (Object3*)tmp;
                void* result2 = FUN_140c6d1f0(&tmp->m110, 0x2c, 1);
                apThis->m30 = (Object5*)result2;
                Object4* sub = (Object4*)&value2->m20;
                long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
                if (((result3 - 1) & 0x3ff) == 0)
                {
                    sub->vf1();
                }
                value7 = value2;
            }
        }
    }
    if (apThis->m30 != 0)
    {
        if ((((uint8_t)(apThis->m2c >> 2) & 1)) != 0)
        {
            if (apThis->m30->m98 == 1)
            {
                FUN_140c4ede0(apThis->m30, 0);
            }
            apThis->m30->m98 = 3;
            void* value10 = DAT_145aa4388;
            int result6 = apThis->m30->m48->vf103();
            FUN_140eb0ab0(value10, result6);
            return;
        }
        apThis->m30->m98 = 2;
    }
}
}   // namespace f4m_140c5b740

// @f4 0x140c5b820
namespace f4m_140c5b820 {
extern "C" void FUN_140023740(void* self, void** out);
extern "C" void FUN_140daa3a0(void* self, void* a, void* b, int c);
extern "C" void* DAT_145aa4388;

struct Cls_140c5b820 {
    void* unk00;
};

struct RefCounted_140c5b820 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool FUN_140c5b820(Cls_140c5b820* self, void* obj)
{
    void* result = nullptr;
    FUN_140023740(obj, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(ptr);
        bool r = reinterpret_cast<bool(*)(void*, int)>(vtbl[0xc0])(ptr, 0);
        if (!r) {
            FUN_140daa3a0(ptr, DAT_145aa4388, self->unk00, 3);
        }
        RefCounted_140c5b820* rc = reinterpret_cast<RefCounted_140c5b820*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl2 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
        }
    }
    return true;
}
}   // namespace f4m_140c5b820

// @f4 0x140c5b8b0
namespace f4m_140c5b8b0 {
extern "C" void* FUN_140c6cc60(void* self);
extern "C" void FUN_140eb7a80(void* a, void* b);
extern "C" bool FUN_140dff960(void* self, void* a);
extern "C" void* DAT_145aa4388;

struct Cls_140c5b8b0 {
    uint8_t unk00[0x58];
    void* unk58;
};

extern "C" void FUN_140c5b8b0(Cls_140c5b8b0* self)
{
    void* rcx = self->unk58;
    if (rcx == nullptr) {
        return;
    }
    void* rbx = FUN_140c6cc60(rcx);
    if (rbx == nullptr) {
        return;
    }
    FUN_140eb7a80(DAT_145aa4388, rbx);
    if (!FUN_140dff960(rbx, DAT_145aa4388)) {
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(rbx);
    reinterpret_cast<void(*)(void*)>(vtbl[0x100])(rbx);
}
}   // namespace f4m_140c5b8b0

// @f4 0x140c5b920
namespace f4m_140c5b920 {
uint64_t FUN_140c6cc60(uint64_t);
uint64_t FUN_140eb7b40(uint64_t, uint64_t);

extern uint64_t DAT_145aa4388;

void FUN_140c5b920(uint64_t arg1)
{
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    if (!(value41 == 0)) {
        const uint64_t value181 = DAT_145aa4388;
        const uint64_t callResult251 = FUN_140c6cc60(value41);
        FUN_140eb7b40(value181, callResult251);
    }
}
}   // namespace f4m_140c5b920

// @f4 0x140c5b980
namespace f4m_140c5b980 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5b980(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5b980

// @f4 0x140c5ba00
namespace f4m_140c5ba00 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5ba00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5ba00

// @f4 0x140c5ba80
namespace f4m_140c5ba80 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5ba80(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5ba80

// @f4 0x140c5bb10
namespace f4m_140c5bb10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5bb10(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c5bb10

// @f4 0x140c5bb60
namespace f4m_140c5bb60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5bb60(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c5bb60

// @f4 0x140c5bbe0
namespace f4m_140c5bbe0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c5bbe0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c5bbe0

// @f4 0x140c5bc00
namespace f4m_140c5bc00 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140c5bc00(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c5bc00

// @f4 0x140c5bc30
namespace f4m_140c5bc30 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* DAT_1458cd0a0;
void FUN_14000e040(AssetRegistry* registry, Asset* asset);

bool FUN_140c5bc30(const void*, Asset* const& entry)
{
    Asset* asset = entry;
    AssetManager* manager = DAT_1458cd0a0;
    const uint32_t kindMask = 0x70000000u;
    const uint32_t kind = asset->referenceState & kindMask;
    // The first two reference states can be registered.
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        FUN_14000e040(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace f4m_140c5bc30

// @f4 0x140c5bc80
namespace f4m_140c5bc80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5bc80(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c5bc80

// @f4 0x140c5bdc0
namespace f4m_140c5bdc0 {
// The constructor of DisguiseEffect: builds the base part, sets its own vtable and clears the 32-bit value at +0x98.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x140c4e360, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base_140c5bdc0 {
public:
    Base_140c5bdc0() { FUN_140c4e360(); }
    virtual ~Base_140c5bdc0();

    void FUN_140c4e360();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
};

// src: RTTI
class DisguiseEffect : public Base_140c5bdc0 {
public:
    DisguiseEffect();
    virtual ~DisguiseEffect();

    uint32_t value;  // 98
};

DisguiseEffect::DisguiseEffect() : value(0)
{
}
}   // namespace f4m_140c5bdc0

// @f4 0x140c5be60
namespace f4m_140c5be60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140f5f6d0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140c5be60(void* apArg1, int apArg2)
{
    FUN_140f5f6d0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140c5be60

// @f4 0x140c5bec0
namespace f4m_140c5bec0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class DisguiseEffect;

void FUN_140c4e550(DisguiseEffect* object);  // DisguiseEffect's destructor

// src: RTTI (slot 0 of DisguiseEffect's vtable, .?AVDisguiseEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DisguiseEffect* object, unsigned int flags)
{
    FUN_140c4e550(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c5bec0

// @f4 0x140c5bf30
namespace f4m_140c5bf30 {
class DetectionListener;

// src: RTTI (slot 4 of DetectionListener's vtable, shared with 3 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c5bf30(DetectionListener* object)
{
}
}   // namespace f4m_140c5bf30

// @f4 0x140c5bf40
namespace f4m_140c5bf40 {
// FUN_140c5bf40: clears the pointer at +0x30.
// src: reasoned (name unknown)
struct Object_140c5bf40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    void*    value;  // 30

    void FUN_140c5bf40();
};

void Object_140c5bf40::FUN_140c5bf40()
{
    value = 0;
}
}   // namespace f4m_140c5bf40

// @f4 0x140c5bf50
namespace f4m_140c5bf50 {
struct Record_140c5bf50
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
};
bool FUN_140c5bf50(const Record_140c5bf50* record, unsigned int mask)
{
    return (record->unk2c & mask) != 0;
}
}   // namespace f4m_140c5bf50

// @f4 0x140c5bf60
namespace f4m_140c5bf60 {
// FUN_140c5bf60: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_140c5bf60 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_140c5bf60 {
    uint64_t unk00;  // 00

    void FUN_140c5bf60(Inner_140c5bf60* a_object);
};

void Object_140c5bf60::FUN_140c5bf60(Inner_140c5bf60* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_140c5bf60

// @f4 0x140c5bf80
namespace f4m_140c5bf80 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140c5bf80(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140c5bf80

// @f4 0x140c5bfa0
namespace f4m_140c5bfa0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140c5bfa0(void **item);
};

bool HolderStub::FUN_140c5bfa0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140c5bfa0

// @f4 0x140c5bfe0
namespace f4m_140c5bfe0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140c5bfe0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140c5bfe0

// @f4 0x140c5bff0
namespace f4m_140c5bff0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5bff0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5bff0
