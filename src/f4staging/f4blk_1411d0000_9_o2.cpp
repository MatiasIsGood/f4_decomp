// src/f4staging/f4blk_1411d0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "Actor.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "BSPathingLocation.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "IMovementInterface.h"

// @f4 0x1411d9090
namespace f4m_1411d9090 {
class Object;
struct Result0;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual Result0* V17();
	char pad08[0xc];
	unsigned int u14;
};

struct Result0
{
	char pad00[0x144];
	unsigned int u144;
};



unsigned char FUN_1411d9090(Object* apThis)
{
	Result0* r0 = apThis->V17();
	if (apThis->u14 == 6)
	{
	unsigned int v0 = r0->u144 >> 1;
	if (!r0 || !((unsigned char)(v0) & 1))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1411d9090

// @f4 0x1411d90d0
namespace f4m_1411d90d0 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};
typedef void (*Callback)(void);

int FUN_140023740(__int64, __int64);
int FUN_1411e0460(__int64, __int64);

void FUN_1411d90d0(__int64 obj)
{
    struct Locals {
        __int64 first;
        __int64 unused;
        __int64 second;
        __int64 third;
        int fourth;
        int fifth;
    } locals;
    unsigned int value2;
    __int64 value3;
    __int64 value4;
    int value5;
    unsigned int value6;
    __int64 ptr;
    __int64 value7;
    unsigned int value8;
    __int64 value9;
    __int64 ptr2;
    if ((unsigned int)*(int*)((char*)obj + 0x14) - 5 > 3) {
        ((Callback)*(__int64*)((char*)*(__int64*)obj + 0xd0))();
    }
    unsigned int value = *(int*)((char*)obj + 0x14);
    if (value != 7) {
        value2 = *(int*)((char*)obj + 0x10);
        value3 = (__int64)&locals;
        value4 = (__int64)&value5;
        *(int*)((char*)obj + 0x14) = 7;
        locals.first = 0;
        value5 = value2;
        value6 = FUN_140023740(value4, value3);
        ptr = locals.first;
        if (ptr != 0) {
            value7 = *(__int64*)((char*)ptr + 0x328);
            if (value7 != 0) {
                value6 = (unsigned int)*(int*)((char*)obj + 0x38) >> 4;
                if (((unsigned char)value6 & 1) == 0) {
                    value8 = *(int*)((char*)obj + 0x14);
                    value9 = (__int64)&locals.second;
                    locals.second = ptr;
                    locals.third = obj;
                    locals.fourth = value;
                    locals.fifth = value8;
                    value6 = FUN_1411e0460(value7, value9);
                }
            }
            ptr2 = ptr + 32;
            if (((unsigned int)(int)_InterlockedDecrement((long*)((char*)ptr2 + 8)) & 1023) == 0) {
                *(__int64*)ptr2;
                ((VObject*)ptr2)->Unk_01();
            }
        }
    }
}
}   // namespace f4m_1411d90d0

// @f4 0x1411d91a0
namespace f4m_1411d91a0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

int FUN_140023740(__int64, __int64);
void FUN_1411dc280(__int64);
unsigned char FUN_1411dc340();
void FUN_1411dc520(__int64, int);
int FUN_1411e0460(__int64, __int64);

void FUN_1411d91a0(__int64 a0)
{
    unsigned int v1004;
    __int64 v1005;
    unsigned int v1006;
    __int64 v1007;
    unsigned char v1012;
    __int64 v1021;
    unsigned int v1035;
    unsigned int v1036;
    __int64 v1037;
    __int64 v1038;
    unsigned int v1043;
    __int64 v1052;
    __int64 v1053;
    unsigned int v1054;
    unsigned int v1055;
    __int64 v1056;
    __int64 v1069;
    unsigned int v1072;
    unsigned char v1094;
    unsigned int v1103;
    unsigned int v1104;
    unsigned int v1105;
    __int64 v1106;
    unsigned char t10;
    __int64 t14;
    unsigned int t16;
    v1004 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 20));
    v1005 = (__int64)((__int64)(a0));
    if (v1004 != (unsigned int)8) {
        struct { __int64 q[5]; } lframe;
        int v_lh0;
        v1006 = (unsigned int)(v1004 + (unsigned int)(-5));
        if (v1006 > (unsigned int)1) {
            v1007 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
            v1012 = (unsigned char)((unsigned char (*)(void))(*(__int64*)((char*)(v1007) + 200)))();
            if (v1012 != (unsigned char)0) {
                v1021 = (__int64)(v1005);
                FUN_1411dc280((__int64)(v1021));
            }
        }
        v1035 = (unsigned int)(*(int*)((char*)(v1005) + 20));
        if (v1035 != (unsigned int)1) {
            v1036 = (unsigned int)(*(int*)((char*)(v1005) + 16));
            v1037 = (__int64)((__int64)&lframe);
            v1038 = (__int64)((__int64)&v_lh0);
            *(int*)((char*)(v1005) + 20) = (int)((int)1);
            *(__int64*)((char*)((__int64)&lframe)) = (__int64)((__int64)0);
            v_lh0 = (int)(v1036);
            v1043 = (int)FUN_140023740((__int64)(v1038), (__int64)(v1037));
            v1052 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
            if (v1052 != (__int64)0) {
                v1053 = (__int64)(*(__int64*)((char*)(v1052) + 808));
                if (v1053 != (__int64)0) {
                    v1054 = (unsigned int)(*(int*)((char*)(v1005) + 56));
                    v1043 = (unsigned int)(v1054 >> (unsigned char)4);
                    t10 = (unsigned char)((unsigned char)(v1043) & (unsigned char)1);
                    if (t10 == (unsigned char)0) {
                        v1055 = (unsigned int)(*(int*)((char*)(v1005) + 20));
                        v1056 = (__int64)((__int64)&lframe + (__int64)16);
                        *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1052);
                        *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1005);
                        *(int*)((char*)((__int64)&lframe) + 32) = (int)(v1035);
                        *(int*)((char*)((__int64)&lframe) + 36) = (int)(v1055);
                        v1043 = (int)FUN_1411e0460((__int64)(v1053), (__int64)(v1056));
                    }
                }
                v1069 = (__int64)(v1052 + (__int64)32);
                t14 = (__int64)((__int64)&*(int*)((char*)(v1069) + 8));
                v1072 = (int)_InterlockedDecrement((long*)(t14));
                t16 = (unsigned int)(v1072 & (unsigned int)1023);
                if (t16 == (unsigned int)0) {
                    (*(__int64*)((char*)(v1069)));
                    ((vc0*)(v1069))->s1();
                }
            }
        }
        return;
    }
    *(int*)((char*)((__int64)(a0)) + 24) = (int)((int)8);
    v1094 = (unsigned char)FUN_1411dc340();
    v1103 = (unsigned int)((int)6);
    v1104 = (unsigned int)((int)2);
    v1105 = (unsigned int)((v1094 != (unsigned char)0) ? v1104 : v1103);
    v1106 = (__int64)(v1005);
    FUN_1411dc520((__int64)(v1106), (int)((int)(v1105)));
    return;
}
}   // namespace f4m_1411d91a0

// @f4 0x1411d92b0
namespace f4m_1411d92b0 {
class DispatchInterface1411d92b0_17 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_1411dc520(uint64_t, uint32_t);

void FUN_1411d92b0(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x14);
    if ((value1 - 5) <= 1) {
        return;
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1411d92b0_17*>(arg1)->Invoke();
    FUN_1411dc520(arg1, (static_cast<uint8_t>(callResult1) != 0) ? 8 : 6);
    return;
}
}   // namespace f4m_1411d92b0

// @f4 0x1411d9300
namespace f4m_1411d9300 {
struct CombatPathController;
struct RefCounted;
struct CombatPath;

bool FUN_140023740(void*, void*);
void FUN_1411dc490(CombatPath*, float);
bool FUN_1411e0460(void*, void*);

struct CombatPathController
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8(CombatPath*);
    uint8_t pad8[0x8];
    CombatPathController* next;
};

struct RefCounted
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct CombatPath
{
    uint8_t pad0[0x10];
    int hActor;
    int eState;
    uint8_t pad18[0x18];
    CombatPathController* spPathController;
    unsigned int Flags;

    void FUN_1411d9300();
};

struct __declspec(align(16)) NiPointerActor
{
    Actor* ptr;
    NiPointerActor() : ptr(0) {}
};

struct CombatPathStateChangeEvent
{
    Actor* m0;
    CombatPath* m8;
    int m10;
    int m14;
};

extern float DAT_142c4b1f0;

void CombatPath::FUN_1411d9300()
{
    if (((unsigned int)(this->eState - 1)) <= 3)
    {
        FUN_1411dc490(this, DAT_142c4b1f0);
    }
    int eLastState = this->eState;
    if (eLastState != 5)
    {
        CombatPathController* controller = this->spPathController;
        this->eState = 5;
        while (controller != 0)
        {
            CombatPathController* next = controller->next;
            controller->vf8(this);
            controller = next;
        }
        int hpref = this->hActor;
        NiPointerActor spref;
        FUN_140023740(&hpref, &spref);
        Actor* raw = spref.ptr;
        if (raw != 0)
        {
            if (raw->pCombatController != 0)
            {
                if ((((uint8_t)(this->Flags >> 4) & 1)) == 0)
                {
                    CombatPathStateChangeEvent ev;
                    ev.m0 = raw;
                    ev.m8 = this;
                    ev.m10 = eLastState;
                    ev.m14 = this->eState;
                    FUN_1411e0460(raw->pCombatController, &ev);
                }
            }
            RefCounted* sub = (RefCounted*)((uint8_t*)raw + 0x20);
            long result5 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result5 - 1) & 0x3ff) == 0)
            {
                sub->vf1();
            }
        }
    }
}
}   // namespace f4m_1411d9300

// @f4 0x1411d9400
namespace f4m_1411d9400 {
extern float DAT_143724200;
extern float DAT_1437241e8;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
    void DecRef() {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class MovementControllerNPC {
public:
    void SetSprinting(bool);
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R> class BSTSmartPointer {
public:
    T* p;
};

class CombatEventSource;
class CombatPath;

class Actor {
public:
    uint8_t pad0[0x20];
    BSHandleRefObject ref;
    uint8_t pad1[0x328 - 0x20 - sizeof(BSHandleRefObject)];
    CombatEventSource* pCombatEventSource;
    void StopMoving(float);
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
};

template <class T> class NiPointer {
public:
    T* p;
    unsigned char pad_8[8];
    NiPointer() : p(0) {}
};

template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t h; };
template <class T, class U> class BSPointerHandle { public: uint32_t h; };
class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21,5>>& h, NiPointer<T>& out);
};

class CombatPathStateChangeEvent {
public:
    Actor* pActor;
    CombatPath* pPath;
    int eOldState;
    int eNewState;
};

class CombatPath;
class CombatEventSource {
    friend class CombatPath;
protected:
    template <class E> bool NotifyInternal(const E& e);
};

class CombatPathController {
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void stop(void* path);
    unsigned char pad_[8];
    CombatPathController* spNextController;
};
class CombatPathController;
class CombatPath {
public:
    uint8_t base[0x10];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21,5>> hActor;
    int eState;
    int eLastState;
    int eSpeed;
    uint32_t RetryTimer[2];
    uint32_t WaitTimer[2];
    CombatPathController* spPathController;
    uint32_t Flags;
    void StopImmediate();
};

// src: PC_PDB_2019 0x1411d9400
void CombatPath::StopImmediate()
{
    if ((unsigned)(eState - 1) <= 3) {
        float fTime = DAT_143724200;
        NiPointer<Actor> pActor;
        BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hTemp = hActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTemp, pActor);
        Actor* pOwner = pActor.p;
        if (pOwner) {
            if (!(fTime > 0.0f)) {
                fTime = DAT_1437241e8;
            }
            pOwner->StopMoving(fTime);
            pOwner->QMovementControllerNPC().p->SetSprinting(false);
            pOwner->ref.DecRef();
        }
    }
    int eOld = eState;
    if (eOld != 5) {
        eState = 5;
        CombatPathController* controller = spPathController;
        while (controller)
        {
            CombatPathController* next = controller->spNextController;
            controller->stop(this);
            controller = next;
        }
        NiPointer<Actor> pActor;
        BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hTemp = hActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTemp, pActor);
        Actor* pOwner = pActor.p;
        if (pOwner) {
            CombatEventSource* pSource = pOwner->pCombatEventSource;
            if (pSource && !(((unsigned char)(Flags >> 4)) & 1)) {
                CombatPathStateChangeEvent e;
                e.pActor = pOwner;
                e.pPath = this;
                e.eOldState = eOld;
                e.eNewState = eState;
                pSource->NotifyInternal<const CombatPathStateChangeEvent>(e);
            }
            pOwner->ref.DecRef();
        }
    }
}
}   // namespace f4m_1411d9400

// @f4 0x1411d9570
namespace f4m_1411d9570 {
extern float DAT_143724200;
extern float DAT_1437241e8;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
    void DecRef() {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class MovementControllerNPC {
public:
    void SetSprinting(bool);
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R> class BSTSmartPointer {
public:
    T* p;
};

class CombatEventSource;
class CombatPath;

class Actor {
public:
    uint8_t pad0[0x20];
    BSHandleRefObject ref;
    uint8_t pad1[0x328 - 0x20 - sizeof(BSHandleRefObject)];
    CombatEventSource* pCombatEventSource;
    void StopMoving(float);
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
};

template <class T> class NiPointer {
public:
    T* p;
    unsigned char pad_8[8];
    NiPointer() : p(0) {}
};

template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t h; };
template <class T, class U> class BSPointerHandle { public: uint32_t h; };
class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21,5>>& h, NiPointer<T>& out);
};

class CombatPathStateChangeEvent {
public:
    Actor* pActor;
    CombatPath* pPath;
    int eOldState;
    int eNewState;
};

class CombatPath;
class CombatEventSource {
    friend class CombatPath;
protected:
    template <class E> bool NotifyInternal(const E& e);
};

class CombatPathController;
class CombatPath {
public:
    uint8_t base[0x10];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21,5>> hActor;
    int eState;
    int eLastState;
    int eSpeed;
    uint32_t RetryTimer[2];
    uint32_t WaitTimer[2];
    void* spPathController;
    uint32_t Flags;
    void Pause();
};

// src: PC_PDB_2019 0x1411d9570
void CombatPath::Pause()
{
    if ((unsigned)(eState - 1) <= 3) {
        float fTime = DAT_143724200;
        NiPointer<Actor> pActor;
        BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hTemp = hActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTemp, pActor);
        Actor* pOwner = pActor.p;
        if (pOwner) {
            if (!(fTime > 0.0f)) {
                fTime = DAT_1437241e8;
            }
            pOwner->StopMoving(fTime);
            pOwner->QMovementControllerNPC().p->SetSprinting(false);
            pOwner->ref.DecRef();
        }
    }
    int eOld = eState;
    if (eOld != 4) {
        eState = 4;
        NiPointer<Actor> pActor;
        BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hTemp = hActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTemp, pActor);
        Actor* pOwner = pActor.p;
        if (pOwner) {
            CombatEventSource* pSource = pOwner->pCombatEventSource;
            if (pSource && !(((unsigned char)(Flags >> 4)) & 1)) {
                CombatPathStateChangeEvent e;
                e.pActor = pOwner;
                e.pPath = this;
                e.eOldState = eOld;
                e.eNewState = eState;
                pSource->NotifyInternal<const CombatPathStateChangeEvent>(e);
            }
            pOwner->ref.DecRef();
        }
    }
}
}   // namespace f4m_1411d9570

// @f4 0x1411d96c0
namespace f4m_1411d96c0 {
class BSHandleRefObject
{
public:
	virtual void Unk00();
	virtual void DeleteThis();  // 08

	void DecRefCount()
	{
		if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3FF) == 0)
			DeleteThis();
	}

	long refCount;  // 08 (low 10 bits)
};

struct StateListener;

class TESObjectREFR
{
public:
	uint64_t          unk00;      // 00
	uint64_t          unk08;      // 08
	uint64_t          unk10;      // 10
	uint64_t          unk18;      // 18
	BSHandleRefObject handleRef;  // 20
	uint8_t           unk30[0x2F8];
	StateListener*    listener;   // 328
};

void FUN_140023740(uint32_t* a_handle, TESObjectREFR** a_result);  // handle -> reference (adds a reference)

struct StateChangeEvent
{
	TESObjectREFR*        ref;       // 00
	struct TrackedState*  source;    // 08
	uint32_t              oldState;  // 10
	uint32_t              newState;  // 14
};

struct StateListener
{
	void FUN_1411e0460(StateChangeEvent& a_event);
};

// The looked-up reference and a second slot kept beside it.
struct RefPair
{
	TESObjectREFR* looked;  // 00
	TESObjectREFR* held;    // 08
};

// src: reasoned - moves the state to 4 (done) and tells the target reference's listener.
struct TrackedState
{
	bool IsSilent() const { return ((flags >> 4) & 1) != 0; }

	void FUN_1411d96c0();

	uint64_t unk00;   // 00
	uint64_t unk08;   // 08
	uint32_t target;  // 10 (reference handle)
	uint32_t state;   // 14
	uint64_t unk18;   // 18
	uint64_t unk20;   // 20
	uint64_t unk28;   // 28
	uint64_t unk30;   // 30
	uint32_t flags;   // 38
};

void TrackedState::FUN_1411d96c0()
{
	uint32_t oldState = state;
	if (oldState == 4)
		return;
	uint32_t handle = target;
	state = 4;
	RefPair refs;
	refs.looked = 0;
	FUN_140023740(&handle, &refs.looked);
	TESObjectREFR* ref = refs.looked;
	if (ref) {
		if (ref->listener && !IsSilent()) {
			StateChangeEvent event = { ref, this, oldState, state };
			ref->listener->FUN_1411e0460(event);
		}
		ref->handleRef.DecRefCount();
	}
}
}   // namespace f4m_1411d96c0

// @f4 0x1411d9780
namespace f4m_1411d9780 {
class Actor;
class CombatObject;
class CombatEventSource;

struct CombatPathStateChangeEvent
{
    Actor* actor;
    CombatObject* combatObject;
    int oldState;
    int newState;
};

struct NiRef
{
    void** vtable;
    long count;
};

inline void ReleaseActor(Actor* p)
{
    if (p)
    {
        NiRef* ref = (NiRef*)((char*)p + 0x20);
        if ((_InterlockedDecrement(&ref->count) & 0x3ff) == 0)
            ((void (__fastcall *)(NiRef*))ref->vtable[1])(ref);
    }
}

class CombatPath
{
public:
    void FUN_1411d9780();

    char pad00[0x10];
    int hActor;
    int eState;
    int eLastState;
    int eSpeed;
    char pad20[0x10];
    void* spPathController;
    unsigned int Flags;
    char pad3c[4];
};

struct NiPointerActor { Actor* ptr; };

struct Locals
{
    NiPointerActor actor;
    char pad[8];
    CombatPathStateChangeEvent event;
};

extern "C" bool FUN_140023740(void* handle, NiPointerActor* actor);
extern "C" bool FUN_1411e0460(CombatEventSource* source, const CombatPathStateChangeEvent& event);

// src: PC_PDB_2019 0x1411d9780
void CombatPath::FUN_1411d9780()
{
    const int oldState = eState;
    if (oldState == 2)
        return;

    int handle = hActor;
    eState = 2;
    *(int*)((char*)this + 0x20) = 0xff7fffff;

    Locals loc;
    loc.actor.ptr = 0;
    FUN_140023740(&handle, &loc.actor);
    Actor* p = loc.actor.ptr;
    if (p)
    {
        CombatEventSource* src = *(CombatEventSource**)((char*)p + 0x328);
        if (src)
        {
            unsigned char low = (unsigned char)(Flags >> 4);
            if (!(low & 1))
            {
                loc.event.actor = p;
                loc.event.combatObject = (CombatObject*)this;
                loc.event.oldState = oldState;
                loc.event.newState = eState;
                FUN_1411e0460(src, loc.event);
            }
        }
    }
    ReleaseActor(p);
}
}   // namespace f4m_1411d9780

// @f4 0x1411d9840
namespace f4m_1411d9840 {
struct HandleObject {
  virtual void Reserved();
  virtual void Destroy();
  volatile long count;
};
struct Actor {
  char object[0x20];
  HandleObject reference;
  char pad30[0x328 - 0x30];
  void *listener;             // 0x328
};
struct OwnerRef {
  Actor *ptr;
  void *extra;
  OwnerRef() throw() : ptr(0) {}
};

inline void ReleaseActor(Actor *actor) {
  HandleObject &ref = actor->reference;
  long count = _InterlockedExchangeAdd(&ref.count, -1) - 1;
  if ((count & 0x3ff) == 0)
    ref.Destroy();
}

struct Obj_1411d9840;

struct Node_1411d9840 {
  virtual void v00();
  virtual void v01();
  virtual void v02();
  virtual void v03();
  virtual void v04();
  virtual void v05();
  virtual void v06();
  virtual void v07();
  virtual void v08();
  virtual void Notify(Obj_1411d9840 *obj);   // slot 9
  char pad08[8];
  Node_1411d9840 *next;       // 0x10
};

struct Event_1411d9840 {
  Actor *actor;
  Obj_1411d9840 *obj;
  uint32_t oldState;
  uint32_t newState;
};

struct Obj_1411d9840 {
  char pad00[0x10];
  uint32_t handle;            // 0x10
  uint32_t state;             // 0x14
  char pad18[0x30 - 0x18];
  Node_1411d9840 *listeners;  // 0x30
  uint32_t flags;             // 0x38
  bool IsBit4() const { return (flags >> 4) & 1; }
  void FUN_1411d9840();
};

extern "C" bool FUN_140023740(const unsigned *, OwnerRef *) throw();
void FUN_1411dc490(Obj_1411d9840 *obj, float value);
void FUN_1411e0460(void *listener, Event_1411d9840 *event);
extern float DAT_142c4b1f0;

void Obj_1411d9840::FUN_1411d9840() {
  if (state - 1 <= 3)
    FUN_1411dc490(this, DAT_142c4b1f0);
  uint32_t oldState = state;
  if (oldState != 6) {
    state = 6;
    for (Node_1411d9840 *node = listeners; node;) {
      Node_1411d9840 *next = node->next;
      node->Notify(this);
      node = next;
    }
    OwnerRef found;
    Event_1411d9840 event;
    uint32_t id = handle;
    FUN_140023740(&id, &found);
    Actor *actor = found.ptr;
    if (actor) {
      void *listener = actor->listener;
      if (listener && !IsBit4()) {
        event.actor = actor;
        event.obj = this;
        event.oldState = oldState;
        event.newState = state;
        FUN_1411e0460(listener, &event);
      }
      ReleaseActor(actor);
    }
  }
}
}   // namespace f4m_1411d9840

// @f4 0x1411d9940
namespace f4m_1411d9940 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0;
    uint8_t pad8[0xc];
    uint32_t m14;
    uint8_t pad18[0x20];
    uint32_t m38;
};

struct Object2
{
    uint8_t pad0[0x144];
    uint32_t m144;
};

struct Object3
{
    uint8_t pad0[0x30];
    void* m30;
    void* m38;
    uint8_t pad40[0x48];
    Object2* m88;
    uint8_t pad90[0x28];
    void* mB8;
};

void FUN_1411dba90(Object*);
void FUN_1411dc520(Object*, int);

void FUN_1411d9940(Object* apArg1)
{
    FUN_1411dba90(apArg1);
    uint32_t* flags = &apArg1->m38;
    *flags &= 0xfffffffe;
    Object2* value2 = ((Object2* (*)(Object*))((void**)apArg1->m0)[0x88 / 8])(apArg1);
    value2->m144 &= 0xfffffffe;
    int value3 = apArg1->m14;
    uint32_t value4 = (uint32_t)(value3 - 5);
    if ((value4 & 0xfffffffc) != 0 || value3 == 7)
    {
        FUN_1411dc520(apArg1, value3);
    }
    else
    {
        FUN_1411dc520(apArg1, 0);
    }
    ((void (*)(Object*))((void**)apArg1->m0)[0xb8 / 8])(apArg1);
    if (apArg1->m14 == 9)
    {
        ((void (*)(Object*))((void**)apArg1->m0)[0x30 / 8])(apArg1);
    }
    else
    {
        ((void (*)(Object*))((void**)apArg1->m0)[0x38 / 8])(apArg1);
    }
}
}   // namespace f4m_1411d9940

// @f4 0x1411d99c0
namespace f4m_1411d99c0 {
extern "C" void FUN_1411dba90(void* self);
extern "C" void FUN_1411dc520(void* self, uint32_t mode);

struct Cls_1411d99c0 {
    void** vtable;
    uint8_t unk08[0xc];
    uint32_t state;
};

extern "C" void FUN_1411d99c0(Cls_1411d99c0* self)
{
    FUN_1411dba90(self);
    uint32_t mode = self->state;
    if (mode == 8) {
        mode = 0;
    }
    FUN_1411dc520(self, mode);
    if (self->state == 9) {
        void** vt = self->vtable;
        reinterpret_cast<void(*)(Cls_1411d99c0*)>(vt[6])(self);
    } else {
        void** vt = self->vtable;
        reinterpret_cast<void(*)(Cls_1411d99c0*)>(vt[7])(self);
    }
}
}   // namespace f4m_1411d99c0

// @f4 0x1411d9b70
namespace f4m_1411d9b70 {
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSPathingNode;
class BSVirtualPathingNode;
class BSPathingSolution;
class CombatPathManager;
class CombatPathingRequest;
struct IMovementQueryPathingState;
class MovementControllerNPC;
class MovementMessage;
template <class T>
struct CombatFlagsT;

// src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
    // src: reasoned (intrusive reference count)
    unsigned int DecRef()
    {
        return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
    }

    unsigned int uiRefCount;   // 0x0
};

// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    T* m_pObject;   // 0x0
};

// src: PDB 1.10.155
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155
template <class T, template <class> class TRefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;   // 0x0
};

// src: PDB 1.10.155
class BSPathingStart
{
public:
    BSPathingLocation Location;   // 0x0
    float Tangent;                // 0x30
};

// src: PDB 1.10.155
class BSPathingGoal
{
public:
    NiPoint3 TargetPoint;           // 0x0
    float fTargetAngleTolerance;    // 0xc
    BSPathingLocation Location;     // 0x10
    float fZDelta;                  // 0x40
    float fGoalRadius;              // 0x44
    float fNormalizedSpeedAtGoal;   // 0x48
};

// src: PDB 1.10.155
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    // src: reasoned (bit zero requests deallocation)
    enum DestructionFlags
    {
        FreeStorage = 1
    };

    // src: reasoned (the request vtable's scalar deleting destructor)
    virtual void* ScalarDeletingDestructor(DestructionFlags aeFlags);

    BSPathingStart Start;   // 0x10
    BSPathingGoal Goal;     // 0x48
};

// src: PDB 1.10.155
class CombatPathingRequest : public BSPathingRequest
{
};

// src: PDB 1.10.155
class BSPathingNode
{
public:
    BSPathingLocation Location;   // 0x0
    BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount> spActionAtNode;   // 0x30
    NiPoint3 Tangent;             // 0x38
};

// src: PDB 1.10.155
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
    static void operator delete(void* apMemory)
    {
        MemoryManager::Instance().Deallocate(apMemory, false);
    }

    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;   // 0x08
    int iFirstLoadedVirtualNodeIndex;                                                // 0x88
    int iLastLoadedVirtualNodeIndex;                                                 // 0x8c
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;               // 0x90
    float fGoalRadius;                                                               // 0xb8
    bool bIncompletePath;                                                            // 0xbc
    bool bRequestGoalUnused;                                                         // 0xbd
};

// src: PDB 1.10.155 (IMovementQueryPathingState vtable)
struct IMovementQueryPathingState : public IMovementInterface
{
    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest);
    virtual bool GetCurrentPath(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arPath);
};

// src: PDB 1.10.155 (vtable)
class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    virtual bool RegisterInterface(const BSFixedString& arName, IMovementInterface* apInterface);
    virtual IMovementInterface* GetInterface(const BSFixedString& arName);
    virtual const IMovementInterface* GetInterface(const BSFixedString& arName) const;
};

// src: PDB 1.10.155 (CombatPath vtable, 30 slots) and class layout
class CombatPath : public NiRefObject
{
public:
    // src: PDB 1.10.155
    enum STATE
    {
        BUILDING = 1,    // src: PDB 1.10.155
        FOLLOWING = 2,
        QUEUED = 7,
        DONE = 8,        // src: reasoned (the finished state's enumerator is unnamed in the PDB facts)
        REQUEUING = 9
    };

    enum SPEED
    {
        WALK = 0,
        RUN = 1
    };

    virtual unsigned int GetObjectType();                                           // 2 (+0x10)
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer);                             // 3 (+0x18)
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);                             // 4 (+0x20)
    virtual void Update();                                                          // 5 (+0x28)
    virtual void Queue();                                                           // 6 (+0x30)
    virtual void Start();                                                           // 7 (+0x38)
    virtual void* GetPathDestination(unsigned int aeDestination);                    // 8 (+0x40)
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;        // 9 (+0x48)
    virtual bool GetPathDistance(float* arfDistance);                                // 10 (+0x50)
    virtual bool CheckFinalPathSegment();                                           // 11 (+0x58)
    virtual bool CalculatePathLocation(float afDistance, NiPoint3* apLocation);      // 12 (+0x60)
    virtual void SetSpeed(float afSpeed);                                           // 13 (+0x68)
    virtual void SetSpeed(SPEED aeSpeed);                                           // 14 (+0x70)
    virtual void SetAccelerationDecelerationMult(float afAccel, float afDecel);       // 15 (+0x78)
    virtual void* GetPathRequest(unsigned int aeType);                              // 16 (+0x80)
    virtual CombatPathingRequest* GetRequest() const;                               // 17 (+0x88)
    virtual BSPathingRequest* GetPathingRequest() const;                            // 18 (+0x90)
    virtual unsigned int GetPathType() const;                                       // 19 (+0x98)
    virtual unsigned int GetRequestType() const;                                    // 20 (+0xa0)
    virtual void BuildRequest(CombatFlagsT<__int64> aFlags);                        // 21 (+0xa8)
    virtual void UpdateDestination();                                               // 22 (+0xb0)
    virtual void SetupDestination();                                                // 23 (+0xb8)
    virtual void SetupRequest();                                                    // 24 (+0xc0)
    virtual bool StartRequest();                                                    // 25 (+0xc8)
    virtual bool QueueRequest();                                                    // 26 (+0xd0)
    virtual bool BuildPath();                                                       // 27 (+0xd8)
    virtual CombatPathingRequest* CreateRequest();                                  // 28 (+0xe0)
    virtual CombatPathingRequest* CloneRequest();                                   // 29 (+0xe8)

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;                   // 0x10
    STATE eState;                                                                   // 0x14
    STATE eLastState;                                                               // 0x18
    SPEED eSpeed;                                                                   // 0x1c
};

// src: PC_PDB_2019 0x1411ded10
class CombatPathManager
{
public:
    bool GetPath(const CombatPath* apPath,
                 BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest,
                 BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arPath);

    bool GetPath(const CombatPath* apPath,
                 BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arPath)
    {
        BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
        spRequest.pPtr = nullptr;
        const bool bHasPath = GetPath(apPath, spRequest, arPath);
        if (spRequest.pPtr != nullptr && spRequest.pPtr->DecRef() == 0)
            spRequest.pPtr->ScalarDeletingDestructor(BSPathingRequest::FreeStorage);
        return bHasPath;
    }
};

extern CombatPathManager* DAT_145a5c770;   // CombatPathManager::pinstanceS  // src: PDB 1.10.155
extern BSFixedString DAT_146594838;        // IMovementQueryPathingState::TypeString  // src: PDB 1.10.155

class HandleManager;

// src: PC_PDB_2019 0x140023740
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arActor);
};
BSTSmartPointer<MovementControllerNPC, ::BSTSmartPointerIntrusiveRefCount>* FUN_140dadbf0(const Actor* apActor);   // Actor::QMovementControllerNPC
BSPathingLocation* FUN_1424891f0(BSPathingLocation* apThis, const BSPathingLocation* arOther);   // BSPathingLocation::operator=

// src: PC_PDB_2019 0x1411d9b70
bool CombatPath::GetPathDestination(BSPathingLocation& arDestination) const
{
    bool bResult = false;
    if (eState == DONE)
    {
        BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> sppath;
        sppath.pPtr = nullptr;
        const bool bHasPath = DAT_145a5c770->GetPath(this, sppath);
        BSPathingSolution* pPath = sppath.pPtr;
        if (bHasPath && pPath->CurrentPathingNodes.size != 0)
        {
            FUN_1424891f0(&arDestination,
                          &static_cast<BSPathingNode*>(pPath->CurrentPathingNodes.data)[pPath->CurrentPathingNodes.size - 1].Location);
            bResult = true;
        }
        if (pPath != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(&pPath->uiRefCount)) == 0)
        {
            BSPathingSolution* pReleasedPath = sppath.pPtr;
            pReleasedPath->~BSPathingSolution();
            MemoryManager::Instance().Deallocate(pReleasedPath, false);
        }
    }
    else
    {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor = this->hActor;
        NiPointer<Actor> spactor;
        spactor.m_pObject = nullptr;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);

        BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;
        spPathRequest.pPtr = GetRequest();
        if (spPathRequest.pPtr != nullptr)
            _InterlockedIncrement(reinterpret_cast<long*>(&spPathRequest.pPtr->uiRefCount));

        if (spactor.m_pObject != nullptr && spPathRequest.pPtr != nullptr)
        {
            BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spcurrentRequest = { nullptr };
            BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spcurrentPath = { nullptr };
            IMovementQueryPathingState* pPathingState = static_cast<IMovementQueryPathingState*>(
                FUN_140dadbf0(spactor.m_pObject)->pPtr->GetInterface(DAT_146594838));
            const BSPathingLocation* pDestination;
            if (pPathingState != nullptr
                && pPathingState->GetCurrentRequest(spcurrentRequest)
                && spcurrentRequest.pPtr == GetPathingRequest()
                && pPathingState->GetCurrentPath(spcurrentPath)
                && spcurrentPath.pPtr->CurrentPathingNodes.size > 0)
            {
                pDestination = &static_cast<BSPathingNode*>(spcurrentPath.pPtr->CurrentPathingNodes.data)[spcurrentPath.pPtr->CurrentPathingNodes.size - 1].Location;
            }
            else
            {
                pDestination = &spPathRequest.pPtr->Goal.Location;
            }
            FUN_1424891f0(&arDestination, pDestination);
            bResult = true;
            BSPathingSolution* pCurrentPath = spcurrentPath.pPtr;
            if (pCurrentPath != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(&pCurrentPath->uiRefCount)) == 0)
                delete pCurrentPath;
            BSPathingRequest* pCurrentRequest = spcurrentRequest.pPtr;
            if (pCurrentRequest != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(&pCurrentRequest->uiRefCount)) == 0)
                pCurrentRequest->ScalarDeletingDestructor(BSPathingRequest::FreeStorage);
        }
        BSPathingRequest* pRequest = spPathRequest.pPtr;
        if (pRequest != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(&pRequest->uiRefCount)) == 0)
            pRequest->ScalarDeletingDestructor(BSPathingRequest::FreeStorage);
        if (spactor.m_pObject != nullptr)
            spactor.m_pObject->DecRefCount();
    }
    return bResult;
}
}   // namespace f4m_1411d9b70
