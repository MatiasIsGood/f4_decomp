// src/f4staging/f4blk_141100000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x1411011c0
namespace f4m_1411011c0 {
// src: reasoned name

void* FUN_141101050(void*, void*);

void* FUN_1411011c0(char* rcx)
{
    return FUN_141101050(rcx + 208, rcx);
}
}   // namespace f4m_1411011c0

// @f4 0x1411011d0
namespace f4m_1411011d0 {
// src: reasoned name

void* FUN_141101050(void*, void*);

void* FUN_1411011d0(char* rcx)
{
    return FUN_141101050(rcx + 152, rcx);
}
}   // namespace f4m_1411011d0

// @f4 0x1411011e0
namespace f4m_1411011e0 {
// src: reasoned name

void* FUN_141101050(void*, void*);

void* FUN_1411011e0(char* rcx)
{
    return FUN_141101050(rcx + 120, rcx);
}
}   // namespace f4m_1411011e0

// @f4 0x1411011f0
namespace f4m_1411011f0 {
// src: reasoned name

void* FUN_141101050(void*, void*);

void* FUN_1411011f0(char* rcx)
{
    return FUN_141101050(rcx + 64, rcx);
}
}   // namespace f4m_1411011f0

// @f4 0x141101200
namespace f4m_141101200 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void* FUN_1410ff3b0(void* mem);
}

struct _141101200_Ref {
    virtual void DeleteThis(uint32_t flags);
    virtual void v1();
    virtual void Attach(_141101200_Ref* other);
    long refCount;
};

struct _141101200_Ptr {
    _141101200_Ref* ptr;
    _141101200_Ref* Assign(_141101200_Ref* rhs) {
        _141101200_Ref* old = ptr;
        if (rhs != old) {
            if (rhs) _InterlockedIncrement(&rhs->refCount);
            ptr = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis(1);
            }
        }
        return ptr;
    }
};

// Allocates a child object of size 0x198, attaches it, and updates the pointer.
// src: reasoned name
_141101200_Ref* AttachNewChild_141101200(_141101200_Ptr* self) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x198, 0, false);
    _141101200_Ref* obj = mem ? (_141101200_Ref*)FUN_1410ff3b0(mem) : 0;
    self->ptr->Attach(obj);
    return self->Assign(obj);
}
}   // namespace f4m_141101200

// @f4 0x1411012d0
namespace f4m_1411012d0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_141101200(void*);

void FUN_1411012d0(Object* apArg1)
{
    FUN_141101200(&apArg1->md0);
}
}   // namespace f4m_1411012d0

// @f4 0x1411012e0
namespace f4m_1411012e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_141101200(void*);

void FUN_1411012e0(Object* apArg1)
{
    FUN_141101200(&apArg1->m98);
}
}   // namespace f4m_1411012e0

// @f4 0x1411012f0
namespace f4m_1411012f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_141101200(void*);

void FUN_1411012f0(Object* apArg1)
{
    FUN_141101200(&apArg1->m78);
}
}   // namespace f4m_1411012f0

// @f4 0x141101300
namespace f4m_141101300 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_141101200(void*);

void FUN_141101300(Object* apArg1)
{
    FUN_141101200(&apArg1->m40);
}
}   // namespace f4m_141101300

// @f4 0x141101310
namespace f4m_141101310 {
extern "C" void FUN_1411edc80(void* self, void* other);

struct FUN_141101310_Struct
{
    uint8_t unk000[0x168];
    uint64_t unk168;
    uint32_t unk170;
    uint32_t unk174;
    uint32_t unk178;
    uint32_t unk17c;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
};

extern "C" void FUN_141101310(FUN_141101310_Struct* self, FUN_141101310_Struct* other)
{
    FUN_1411edc80(self, other);
    other->unk168 = self->unk168;
    other->unk170 = self->unk170;
    other->unk174 = self->unk174;
    other->unk178 = self->unk178;
    other->unk17c = self->unk17c;
    other->unk180 = self->unk180;
    other->unk188 = self->unk188;
    other->unk190 = self->unk190;
}
}   // namespace f4m_141101310

// @f4 0x1411013a0
namespace f4m_1411013a0 {
class CombatPathBuilder;
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> PathingSolutionPtr;

class CombatPathingGoalPolicyRetreat;
class CombatPathingSearchPolicyStandard;

template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric {
public:
    virtual CombatPathBuilder* CreateBuilder(const PathingSolutionPtr& solution);
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> Request;

namespace CombatPathBuilderUtilities {
    template <class RequestType, class GoalPolicy, class SearchPolicy>
    CombatPathBuilder* CreateBuilder(RequestType* request, const PathingSolutionPtr& solution);
}

extern "C" CombatPathBuilder* FUN_1410fd570(Request* request, const PathingSolutionPtr& solution);

struct BuilderFlags {
    unsigned int bits;
    bool useStandardGoal() const { return (bits >> 1) & 1; }
    bool finishedBuilding() const { return (bits & 1) != 0; }
};

// src: PC_PDB_2019 0x1411013a0
template <>
CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::CreateBuilder(
    const PathingSolutionPtr& solution)
{
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(this) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return FUN_1410fd570(this, solution);
    return CombatPathBuilderUtilities::CreateBuilder<Request, CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>(this, solution);
}
}   // namespace f4m_1411013a0

// @f4 0x1411013c0
namespace f4m_1411013c0 {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>
extern char DAT_142d6a578;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_1411013c0
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_1411013c0
{
    void* vtbl;
    Owner_FUN_1411013c0* owner;
};

struct Search_FUN_1411013c0
{
    void* vtbl;
};

void FUN_1410fe9d0(void* memory, PathBuilder_FUN_1411013c0* builder, Owner_FUN_1411013c0** owner);
Search_FUN_1411013c0* FUN_1410feaa0(void* memory, PathBuilder_FUN_1411013c0* builder, Owner_FUN_1411013c0** owner);

Search_FUN_1411013c0* FUN_1411013c0(PathBuilder_FUN_1411013c0* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x200, 0, false);
            if (memory)
                return FUN_1410feaa0(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            Search_FUN_1411013c0* search = (Search_FUN_1411013c0*)FUN_141b0efd0(&DAT_1438cc980, 0x208, 0, false);
            if (search)
            {
                FUN_1410fe9d0(search, self, &self->owner);
                search->vtbl = &DAT_142d6a578;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_1411013c0

// @f4 0x141101be0
namespace f4m_141101be0 {
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void __fastcall FUN_141b0f450(void* mgr, uint32_t* flag);
extern "C" void* __fastcall FUN_141b0efd0(void* mgr, size_t sz, uint32_t align, bool b);

struct _141101be0_Ref {
    virtual void* ScalarDtor(uint32_t flags) = 0;
    int32_t refCount;
};

extern "C" _141101be0_Ref* __fastcall FUN_1410ff320(void* mem, void* a, void* b);

struct _141101be0_Ptr {
    _141101be0_Ref* p;
    void operator=(_141101be0_Ref* rhs) {
        _141101be0_Ref* old = p;
        if (rhs != old) {
            if (rhs) {
                _InterlockedIncrement((long*)&rhs->refCount);
            }
            p = rhs;
            if (old && _InterlockedDecrement((long*)&old->refCount) == 0) {
                old->ScalarDtor(1);
            }
        }
    }
};

struct _141101be0_Obj {
    _141101be0_Ptr ptr;
    uint8_t pad8[0x18];
    uint8_t end40[8];

    // src: reasoned name
    _141101be0_Ref* __fastcall InitPtr();
};

_141101be0_Ref* __fastcall _141101be0_Obj::InitPtr() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x198, 0, false);
    _141101be0_Ref* res = mem ? FUN_1410ff320(mem, pad8, end40) : 0;
    ptr = res;
    return ptr.p;
}
}   // namespace f4m_141101be0

// @f4 0x141101c70
namespace f4m_141101c70 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_141101be0(void*);

void FUN_141101c70(Object* apArg1)
{
    FUN_141101be0(&apArg1->md0);
}
}   // namespace f4m_141101c70

// @f4 0x141101c80
namespace f4m_141101c80 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_141101be0(void*);

void FUN_141101c80(Object* apArg1)
{
    FUN_141101be0(&apArg1->m98);
}
}   // namespace f4m_141101c80

// @f4 0x141101c90
namespace f4m_141101c90 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_141101be0(void*);

void FUN_141101c90(Object* apArg1)
{
    FUN_141101be0(&apArg1->m78);
}
}   // namespace f4m_141101c90

// @f4 0x141101ca0
namespace f4m_141101ca0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_141101be0(void*);

void FUN_141101ca0(Object* apArg1)
{
    FUN_141101be0(&apArg1->m40);
}
}   // namespace f4m_141101ca0

// @f4 0x141101cb0
namespace f4m_141101cb0 {
// Does nothing (an empty override or callback).
void FUN_141101cb0()
{
}
}   // namespace f4m_141101cb0

// @f4 0x141101cc0
namespace f4m_141101cc0 {
// Per-thread context whose name table lives at +0x138.
struct ThreadContext141101cc0 {
    uint8_t unknown000[0x138];
    void* nameTable;
};

extern __declspec(thread) ThreadContext141101cc0* DAT_146a8c8f0; // current thread's context

int FUN_1410c3f50(const char* name, void* table, int length);
void FUN_1410c7c40(ThreadContext141101cc0* context, int index);
void FUN_1410c7fd0(ThreadContext141101cc0* context, bool flag);
void FUN_1410c7be0(ThreadContext141101cc0* context);

// Looks up the name (skipping its one-character prefix) in the current context's table and selects it; an unknown
// name falls back to the default entry.
void FUN_141101cc0(const char* prefixedName)
{
    void* table = DAT_146a8c8f0->nameTable;
    int index = FUN_1410c3f50(prefixedName + 1, table, -1);
    if (index != -1) {
        FUN_1410c7c40(DAT_146a8c8f0, index);
        return;
    }
    FUN_1410c7fd0(DAT_146a8c8f0, true);
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_141101cc0

// @f4 0x141101d20
namespace f4m_141101d20 {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t DAT_146a8c8f0;
void FUN_1410c7be0(int64_t a1);
void FUN_1410c7c40(int64_t a1,uint32_t a2);

void FUN_141101d20(int64_t a1,int64_t a2)
{
  int64_t l1;
  int64_t *pl2;
  char c3;
  int64_t *pl4;
  
  l1 = *(int64_t *) ((int64_t)&DAT_146a8c8f0);
  pl2 = *(int64_t **)(l1 + 0x128);
  pl4 = pl2 + 3;
  if ((*(uint32_t *)(pl2 + 2) & 0x80000000) == 0) {
    pl4 = (int64_t *)(*(int64_t **)(l1 + 0x128))[3];
  }
  c3 = (char)((**(code_t **)(a1 + 0x28)) ((uint64_t)*(uint32_t *)(pl4 + (uint64_t)*(uint32_t *)(l1 + 0x130) * 2 + 1) + *(*(int64_t **)(l1 + 0x128))));
  if (c3 != '\0') {
    FUN_1410c7c40(a2,0);
    return;
  }
  if (*(char *)(a1 + 0x30) != '\0') {
    *(uint32_t *)(a2 + 0x148) = 1;
  }
  FUN_1410c7be0(a2);
  return;
}
}   // namespace f4m_141101d20

// @f4 0x141101ea0
namespace f4m_141101ea0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Object
{
	char pad00[0x28];
	float f28;
};

void FUN_14086c050(Arg1*, unsigned int);
void FUN_1410c5060(unsigned __int64, float);
void FUN_14116cd80(unsigned __int64);

void FUN_141101ea0(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apArg1->uc + 8;
	FUN_14086c050(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	unsigned __int64 v2 = (unsigned __int64)v1 + apArg1->u0;
	if ((v2))
	{
	FUN_1410c5060(v2, apThis->f28);
	}
	FUN_14116cd80((unsigned __int64)apArg1->u120 + apArg1->u0);
}
}   // namespace f4m_141101ea0

// @f4 0x141101f00
namespace f4m_141101f00 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        FUN_14086c050(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// src: RTTI (class key)
class CombatBehaviorTreeNode;

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7fd0(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7c40(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7be0();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
    uint8_t pad124[0x14];
    CombatBehaviorTreeNode* activeNode;  // src: reasoned (the node that is running)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// The empty first base of a behavior (the selector sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Picks which child of a node runs next.  src: modding community (Buffout 4 PDB)
class ConditionalChildSelector {
public:
    // ConditionalChildSelector::SelectChild(CombatBehaviorTreeNode*,uint)  // src: modding community (Buffout 4 PDB)
    uint32_t FUN_1410c3f50(CombatBehaviorTreeNode* node, uint32_t previous);
    uint32_t SelectChild(CombatBehaviorTreeNode* node, uint32_t previous) { return FUN_1410c3f50(node, previous); }
};

// A behavior that runs the child its selector picks; it fails when there is none.  src: RTTI
template <class Selector>
class CombatBehaviorChildSelector : public CombatBehaviorBase, public Selector {
public:
    // Picks a child and enters it, or fails.  src: reasoned
    void Enter()
    {
        uint32_t child = SelectChild(DAT_146a8c8f0->activeNode, 0xFFFFFFFF);
        if (child != 0xFFFFFFFF) {
            DAT_146a8c8f0->FUN_1410c7c40(child);
        } else {
            DAT_146a8c8f0->FUN_1410c7fd0(true);
            DAT_146a8c8f0->FUN_1410c7be0();
        }
    }
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ConditionalChildSelector>>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorChildSelector<ConditionalChildSelector>))) CombatBehaviorChildSelector<ConditionalChildSelector>;
    thread->GetObject<CombatBehaviorChildSelector<ConditionalChildSelector>>()->Enter();
}
}   // namespace f4m_141101f00

// @f4 0x141101f90
namespace f4m_141101f90 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_1410fae00(void* self);

struct Target_140885b10 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void FUN_141101f90(void* unused_rcx, Target_140885b10* self)
{
    uint32_t newSize = self->size + 8;
    FUN_14086c050(self, newSize);
    uint32_t oldSize = self->size;
    self->size = newSize;
    uint8_t* slot = self->data + oldSize;
    if (slot != nullptr) {
        *reinterpret_cast<uint64_t*>(slot) = 0;
    }
    void* tail = self->data + self->unk120;
    FUN_1410fae00(tail);
}
}   // namespace f4m_141101f90

// @f4 0x141101fe0
namespace f4m_141101fe0 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_1410f9600(void* self);

struct FUN_141101fe0_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[0x22];
    uint32_t unk120;
};

extern "C" void FUN_141101fe0(FUN_141101fe0_Struct* self, FUN_141101fe0_Struct* param_rdx)
{
    uint32_t newSize = param_rdx->unk0c + 0x10;
    FUN_14086c050(param_rdx, newSize);
    uint32_t oldSize = param_rdx->unk0c;
    param_rdx->unk0c = newSize;
    uint8_t* slot = reinterpret_cast<uint8_t*>(param_rdx->unk00) + oldSize;
    if (slot != nullptr)
    {
        *reinterpret_cast<uint64_t*>(slot) = 0;
        *reinterpret_cast<uint32_t*>(slot + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(slot + 0xc) = 0xff7fffff;
    }
    uint32_t offset = param_rdx->unk120;
    void* target = reinterpret_cast<uint8_t*>(param_rdx->unk00) + offset;
    FUN_1410f9600(target);
}
}   // namespace f4m_141101fe0
