// src/f4staging/f4blk_141180000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141184050
namespace f4m_141184050 {
// src: reasoned name

void* FUN_141183e90(void*, void*);

void* FUN_141184050(char* rcx)
{
    return FUN_141183e90(rcx + 208, rcx);
}
}   // namespace f4m_141184050

// @f4 0x141184060
namespace f4m_141184060 {
// src: reasoned name

void* FUN_141183f70(void*, void*);

void* FUN_141184060(char* rcx)
{
    return FUN_141183f70(rcx + 208, rcx);
}
}   // namespace f4m_141184060

// @f4 0x141184070
namespace f4m_141184070 {
// Forward declarations
struct CombatPathRequestGeneric; // src: PDB 1.10.155
struct CombatPathT; // src: PDB 1.10.155

__int64 __fastcall FUN_141183e90(CombatPathRequestGeneric *request, CombatPathT *path);

// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::StartRequest // src: PDB 1.10.155
__int64 __fastcall FUN_141184070(CombatPathT *thisPtr)
{
    return FUN_141183e90((CombatPathRequestGeneric *)((char *)thisPtr + 0x98), thisPtr);
}
}   // namespace f4m_141184070

// @f4 0x141184080
namespace f4m_141184080 {
// src: reasoned name

void* FUN_141183f70(void*, void*);

void* FUN_141184080(char* rcx)
{
    return FUN_141183f70(rcx + 152, rcx);
}
}   // namespace f4m_141184080

// @f4 0x141184090
namespace f4m_141184090 {
// src: reasoned name

void* FUN_141183e90(void*, void*);

void* FUN_141184090(char* rcx)
{
    return FUN_141183e90(rcx + 120, rcx);
}
}   // namespace f4m_141184090

// @f4 0x1411840a0
namespace f4m_1411840a0 {
// src: reasoned name

void* FUN_141183f70(void*, void*);

void* FUN_1411840a0(char* rcx)
{
    return FUN_141183f70(rcx + 120, rcx);
}
}   // namespace f4m_1411840a0

// @f4 0x1411840b0
namespace f4m_1411840b0 {
// src: reasoned name

void* FUN_141183e90(void*, void*);

void* FUN_1411840b0(char* rcx)
{
    return FUN_141183e90(rcx + 64, rcx);
}
}   // namespace f4m_1411840b0

// @f4 0x1411840c0
namespace f4m_1411840c0 {
// src: reasoned name

void* FUN_141183f70(void*, void*);

void* FUN_1411840c0(char* rcx)
{
    return FUN_141183f70(rcx + 64, rcx);
}
}   // namespace f4m_1411840c0

// @f4 0x1411840d0
namespace f4m_1411840d0 {
struct Virtual10
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual bool F9(void* apArg);
};

bool FUN_1411840d0(char* apThis)
{
	bool bResult = *reinterpret_cast<void**>(apThis + 0x118) != 0;
	if (!bResult && (*reinterpret_cast<Virtual10**>(apThis + 0x170))->F9(apThis))
		bResult = true;
	return bResult;
}
}   // namespace f4m_1411840d0

// @f4 0x141184120
namespace f4m_141184120 {
class OrCheckOwner;

// src: reasoned name. The checker asked when the owner has no target (virtual slot 9).
class OrCheckChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool Check(OrCheckOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. An owner with a target at +0x118 and a checker at +0x170.
class OrCheckOwner {
public:
    char unk000[0x118];
    void* target;              // 118
    char unk120[0x50];
    OrCheckChecker* checker;   // 170
};

// src: reasoned name (one instance of a template). Whether the owner has a target or its checker says yes.
bool FUN_141184120(OrCheckOwner* owner)
{
    bool result = owner->target != 0;
    if (!result && owner->checker->Check(owner)) {
        result = true;
    }
    return result;
}
}   // namespace f4m_141184120

// @f4 0x141184170
namespace f4m_141184170 {
struct Virtual10
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual bool F9(void* apArg);
};

bool FUN_141184170(char* apThis)
{
	bool bResult = *reinterpret_cast<void**>(apThis + 0x118) != 0;
	if (!bResult && (*reinterpret_cast<Virtual10**>(apThis + 0x170))->F9(apThis))
		bResult = true;
	return bResult;
}
}   // namespace f4m_141184170

// @f4 0x1411841c0
namespace f4m_1411841c0 {
struct Virtual10
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual bool F9(void* apArg);
};

bool FUN_1411841c0(char* apThis)
{
	bool bResult = *reinterpret_cast<void**>(apThis + 0x118) != 0;
	if (!bResult && (*reinterpret_cast<Virtual10**>(apThis + 0x170))->F9(apThis))
		bResult = true;
	return bResult;
}
}   // namespace f4m_1411841c0

// @f4 0x141184210
namespace f4m_141184210 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread141184210 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_141184270(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode141184210 {
    void FUN_141184210(BehaviorThread141184210* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode141184210::FUN_141184210(BehaviorThread141184210* thread)
{
    FUN_141184270(thread->stack + thread->frameOffset);
}
}   // namespace f4m_141184210

// @f4 0x141184220
namespace f4m_141184220 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread141184220 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14116da00(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode141184220 {
    void FUN_141184220(BehaviorThread141184220* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode141184220::FUN_141184220(BehaviorThread141184220* thread)
{
    FUN_14116da00(thread->stack + thread->frameOffset);
}
}   // namespace f4m_141184220

// @f4 0x141184230
namespace f4m_141184230 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread141184230 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14116f2b0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode141184230 {
    void FUN_141184230(BehaviorThread141184230* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode141184230::FUN_141184230(BehaviorThread141184230* thread)
{
    FUN_14116f2b0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_141184230

// @f4 0x141184240
namespace f4m_141184240 {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void FUN_14116f2b0(unsigned __int64, Ptr*);
void FUN_141184240(int, Ptr* p) { FUN_14116f2b0(p->m_off + p->m_base, p); }
}   // namespace f4m_141184240

// @f4 0x141184250
namespace f4m_141184250 {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void FUN_14116f2b0(unsigned __int64, Ptr*);
void FUN_141184250(int, Ptr* p) { FUN_14116f2b0(p->m_off + p->m_base, p); }
}   // namespace f4m_141184250

// @f4 0x141184260
namespace f4m_141184260 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread141184260 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14116ef40(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode141184260 {
    void FUN_141184260(BehaviorThread141184260* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode141184260::FUN_141184260(BehaviorThread141184260* thread)
{
    FUN_14116ef40(thread->stack + thread->frameOffset);
}
}   // namespace f4m_141184260

// @f4 0x141184270
namespace f4m_141184270 {
class CombatUnreachableTargetAddedEvent;

class CombatBehaviorThread {
public:
    uint8_t unk00[0x148];
    int iStatus;
    uint32_t unk14c;
    uint32_t uiFlags;
    bool GetAscendingUpdate() const;
    void Ascend();
    void Descend(unsigned int);
    void SetFailed(bool);
    bool IsSucceeded() const { return iStatus == 1; }
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

template <class T>
class CombatFlagsT {
public:
    T flags;
    bool Get0() const { return (flags & 1) != 0; }
    bool Get1() const { return ((flags >> 1) & 1) != 0; }
};

class CombatBehaviorBranch {
public:
    uint32_t unk00;
};

template <class E>
class CombatBehaviorWaitForEvent;

template <class T, class E>
class CombatBehaviorWaitForEventBase : public CombatBehaviorBranch {
public:
    CombatFlagsT<unsigned int> Flags;
    void Update();
};

// src: PC_PDB_2019 0x141184270
template <class T, class E>
void CombatBehaviorWaitForEventBase<T, E>::Update()
{
    CombatBehaviorThread* pThread = DAT_146a8c8f0;
    if (pThread->GetAscendingUpdate()) {
        const bool bSucc = DAT_146a8c8f0->IsSucceeded(); if ((bSucc && Flags.Get1()) || (!bSucc && Flags.Get0())) {
            DAT_146a8c8f0->SetFailed(false);
            Flags.flags |= 4;
            pThread->uiFlags |= 1;
        } else {
            DAT_146a8c8f0->Ascend();
        }
    } else {
        DAT_146a8c8f0->Descend(0);
    }
}

template void CombatBehaviorWaitForEventBase<CombatBehaviorWaitForEvent<CombatUnreachableTargetAddedEvent const>, CombatUnreachableTargetAddedEvent const>::Update();
}   // namespace f4m_141184270

// @f4 0x141184320
namespace f4m_141184320 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_141184320(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_141184320

// @f4 0x141184350
namespace f4m_141184350 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_141184350(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_141184350

// @f4 0x141184380
namespace f4m_141184380 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_141184380(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_141184380

// @f4 0x1411843b0
namespace f4m_1411843b0 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_1411843b0(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_1411843b0

// @f4 0x1411843e0
namespace f4m_1411843e0 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_1411843e0(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_1411843e0

// @f4 0x141184410
namespace f4m_141184410 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_141184410(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_141184410

// @f4 0x141184440
namespace f4m_141184440 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_141184440(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_141184440

// @f4 0x141184470
namespace f4m_141184470 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_141184470(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_141184470

// @f4 0x1411844a0
namespace f4m_1411844a0 {
// FUN_1411844a0: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_1411844a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_1411844a0 {
    uint64_t unk00;  // 00

    bool FUN_1411844a0(const Other_1411844a0* a_other);
};

bool Object_1411844a0::FUN_1411844a0(const Other_1411844a0* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_1411844a0

// @f4 0x1411844b0
namespace f4m_1411844b0 {
class CombatUnreachableTargetAddedEvent;

template <class T> class CombatBehaviorTreeNodeObjectBase;

template <class T> class CombatBehaviorWaitForEvent;

struct CombatBehaviorThread;

bool FUN_1410bf210(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<const CombatUnreachableTargetAddedEvent>>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool FUN_1411844b0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<const CombatUnreachableTargetAddedEvent>>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf210(thread);
}
}   // namespace f4m_1411844b0

// @f4 0x1411844c0
namespace f4m_1411844c0 {
class CombatBehaviorCheckUnreachableTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCheckUnreachableTarget>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1411844c0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCheckUnreachableTarget>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1411844c0

// @f4 0x1411844d0
namespace f4m_1411844d0 {
class CombatBehaviorFindValidLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocation>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1411844d0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocation>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1411844d0

// @f4 0x1411844e0
namespace f4m_1411844e0 {
class CombatBehaviorFindValidLocationLargeActor;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationLargeActor>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1411844e0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationLargeActor>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1411844e0

// @f4 0x1411844f0
namespace f4m_1411844f0 {
class CombatBehaviorFindValidLocationOnNavmesh;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationOnNavmesh>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1411844f0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationOnNavmesh>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1411844f0

// @f4 0x141184500
namespace f4m_141184500 {
class CombatBehaviorReturnToCombatArea;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorReturnToCombatArea>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_141184500(CombatBehaviorTreeNodeObjectBase<CombatBehaviorReturnToCombatArea>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_141184500

// @f4 0x141184510
namespace f4m_141184510 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_141184510(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141184510

// @f4 0x141184530
namespace f4m_141184530 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_141184530(void **item);
};

bool HolderStub::FUN_141184530(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_141184530

// @f4 0x141184570
namespace f4m_141184570 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_141184570(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_141184570

// @f4 0x141184580
namespace f4m_141184580 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141184580(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141184580

// @f4 0x1411845d0
namespace f4m_1411845d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1411845d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1411845d0

// @f4 0x141184660
namespace f4m_141184660 {
void FUN_140011500(void* target);

int32_t FUN_141184660(void** owner)
{
    FUN_140011500(*owner);
    return true;
}
}   // namespace f4m_141184660

// @f4 0x141184690
namespace f4m_141184690 {
void FUN_1400115b0(void* target);

int32_t FUN_141184690(void** owner)
{
    FUN_1400115b0(*owner);
    return true;
}
}   // namespace f4m_141184690

// @f4 0x141184b20
namespace f4m_141184b20 {
struct AIProcess;
struct Actor;
bool FUN_140e70ba0(AIProcess *);
bool FUN_140e38f20(AIProcess *);
bool FUN_140d741e0(Actor *);

// src: CommonLibF4 Actor::currentProcess and ActorState::weaponState.
struct EquipActorView {
  uint8_t referenceAndActorInterfaces[0x128];
  const void *stateVtable;
  uint32_t movementFlags;
  uint32_t equipmentFlags;
  uint8_t eventInterfacesAndActorData[0x300 - 0x138];
  AIProcess *currentProcess;
  bool WantsToDraw() const { return (equipmentFlags & 0x0eu) == 2; }
};
static_assert(offsetof(EquipActorView, currentProcess) == 0x300,
              "Actor process");

// src: callback negated by the combat movement tree's Wait for Equip node.
bool ShouldWaitForEquip(Actor *actor) {
  const EquipActorView *state = reinterpret_cast<const EquipActorView *>(actor);
  return FUN_140e70ba0(state->currentProcess) ||
         FUN_140e38f20(state->currentProcess) ||
         (state->WantsToDraw() && FUN_140d741e0(actor));
}
}   // namespace f4m_141184b20
