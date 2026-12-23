// src/f4staging/f4blk_140860000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x14086e570
namespace f4m_14086e570 {
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void __fastcall FUN_141b0f450(void* mgr, uint32_t* flag);
extern "C" void* __fastcall FUN_141b0efd0(void* mgr, size_t sz, uint32_t align, bool b);

struct _14086e570_Ref {
    virtual void* ScalarDtor(uint32_t flags) = 0;
    int32_t refCount;
};

extern "C" _14086e570_Ref* __fastcall FUN_14085ff60(void* mem, void* a, void* b);

struct _14086e570_Ptr {
    _14086e570_Ref* p;
    void operator=(_14086e570_Ref* rhs) {
        _14086e570_Ref* old = p;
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

struct _14086e570_Obj {
    _14086e570_Ptr ptr;
    uint8_t pad8[0x38];
    uint8_t end40[8];

    // src: reasoned name
    _14086e570_Ref* __fastcall InitPtr();
};

_14086e570_Ref* __fastcall _14086e570_Obj::InitPtr() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x1f8, 0, false);
    _14086e570_Ref* res = mem ? FUN_14085ff60(mem, pad8, end40) : 0;
    ptr = res;
    return ptr.p;
}
}   // namespace f4m_14086e570

// @f4 0x14086e600
namespace f4m_14086e600 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

struct Obj_14086e600
{
    virtual void Destroy(uint32_t flags);
    volatile long refCount;     // 0x08
};

struct Holder_14086e600
{
    Obj_14086e600* object;      // 0x00
    char pad08[0x28];
    char pad30[8];
};

Obj_14086e600* FUN_1408600c0(void* memory, void* a, void* b) throw();

Obj_14086e600* FUN_14086e600(Holder_14086e600* self)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x1b0, 0, false);
    Obj_14086e600* created = memory ? FUN_1408600c0(memory, &self->pad08, &self->pad30) : 0;
    Obj_14086e600* old = self->object;
    if (created != old)
    {
        if (created)
            _InterlockedIncrement(&created->refCount);
        self->object = created;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->Destroy(1);
    }
    return self->object;
}
}   // namespace f4m_14086e600

// @f4 0x14086e690
namespace f4m_14086e690 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void FUN_14086e570(void*);

void FUN_14086e690(Object* apArg1)
{
    FUN_14086e570(&apArg1->m110);
}
}   // namespace f4m_14086e690

// @f4 0x14086e6a0
namespace f4m_14086e6a0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_14086e600(void*);

void FUN_14086e6a0(Object* apArg1)
{
    FUN_14086e600(&apArg1->md0);
}
}   // namespace f4m_14086e6a0

// @f4 0x14086e6b0
namespace f4m_14086e6b0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void FUN_14086e570(void*);

void FUN_14086e6b0(Object* apArg1)
{
    FUN_14086e570(&apArg1->md8);
}
}   // namespace f4m_14086e6b0

// @f4 0x14086e6c0
namespace f4m_14086e6c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_14086e600(void*);

void FUN_14086e6c0(Object* apArg1)
{
    FUN_14086e600(&apArg1->m98);
}
}   // namespace f4m_14086e6c0

// @f4 0x14086e6d0
namespace f4m_14086e6d0 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void FUN_14086e570(void*);

void FUN_14086e6d0(Object* apArg1)
{
    FUN_14086e570(&apArg1->mb8);
}
}   // namespace f4m_14086e6d0

// @f4 0x14086e6e0
namespace f4m_14086e6e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_14086e600(void*);

void FUN_14086e6e0(Object* apArg1)
{
    FUN_14086e600(&apArg1->m78);
}
}   // namespace f4m_14086e6e0

// @f4 0x14086e6f0
namespace f4m_14086e6f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void FUN_14086e570(void*);

void FUN_14086e6f0(Object* apArg1)
{
    FUN_14086e570(&apArg1->m80);
}
}   // namespace f4m_14086e6f0

// @f4 0x14086e700
namespace f4m_14086e700 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_14086e600(void*);

void FUN_14086e700(Object* apArg1)
{
    FUN_14086e600(&apArg1->m40);
}
}   // namespace f4m_14086e700

// @f4 0x14086e8c0
namespace f4m_14086e8c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14086e8c0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14086e8c0

// @f4 0x14086e900
namespace f4m_14086e900 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14086e900(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14086e900

// @f4 0x14086e960
namespace f4m_14086e960 {
void FUN_141b137e0(void);

void FUN_14086e960(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        FUN_141b137e0();
        *((int32_t*)((uintptr_t)obj + 4)) -= 0x54;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x10));
        *((int32_t*)((uintptr_t)apArg2 + 0x7e8)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x540)) = value;
        *((void**)((uintptr_t)obj + 0x10)) = apArg2;
    }
}
}   // namespace f4m_14086e960

// @f4 0x14086e9d0
namespace f4m_14086e9d0 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void FUN_14086e9d0(DeletableObject* object) const;
};

void ObjectDeleter::FUN_14086e9d0(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_14086e9d0

// @f4 0x14086e9f0
namespace f4m_14086e9f0 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void FUN_14086e9f0(DeletableObject* object) const;
};

void ObjectDeleter::FUN_14086e9f0(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_14086e9f0

// @f4 0x14086ea10
namespace f4m_14086ea10 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void FUN_14086ea10(DeletableObject* object) const;
};

void ObjectDeleter::FUN_14086ea10(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_14086ea10

// @f4 0x14086ea30
namespace f4m_14086ea30 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void FUN_14086ea30(DeletableObject* object) const;
};

void ObjectDeleter::FUN_14086ea30(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_14086ea30

// @f4 0x14086ea50
namespace f4m_14086ea50 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void FUN_14086ea50(DeletableObject* object) const;
};

void ObjectDeleter::FUN_14086ea50(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_14086ea50

// @f4 0x14086ea70
namespace f4m_14086ea70 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void FUN_14086ea70(DeletableObject* object) const;
};

void ObjectDeleter::FUN_14086ea70(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_14086ea70

// @f4 0x14086ea90
namespace f4m_14086ea90 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void FUN_14086ea90(DeletableObject* object) const;
};

void ObjectDeleter::FUN_14086ea90(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_14086ea90

// @f4 0x14086eab0
namespace f4m_14086eab0 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void FUN_14086eab0(DeletableObject* object) const;
};

void ObjectDeleter::FUN_14086eab0(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_14086eab0

// @f4 0x14086ead0
namespace f4m_14086ead0 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void FUN_14086ead0(DeletableObject* object) const;
};

void ObjectDeleter::FUN_14086ead0(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_14086ead0

// @f4 0x14086eaf0
namespace f4m_14086eaf0 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void FUN_14086eaf0(DeletableObject* object) const;
};

void ObjectDeleter::FUN_14086eaf0(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_14086eaf0

// @f4 0x14086eb10
namespace f4m_14086eb10 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void FUN_14086eb10(DeletableObject* object) const;
};

void ObjectDeleter::FUN_14086eb10(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_14086eb10

// @f4 0x14086eb30
namespace f4m_14086eb30 {
void FUN_14086eb30(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_14086eb30

// @f4 0x14086eb40
namespace f4m_14086eb40 {
void FUN_14086eb40(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_14086eb40

// @f4 0x14086eb50
namespace f4m_14086eb50 {
void FUN_14086eb50(void *object) {
  char *bytes = static_cast<char *>(object);
  *reinterpret_cast<uint64_t *>(bytes + 8) = 0;
}
}   // namespace f4m_14086eb50

// @f4 0x14086eb60
namespace f4m_14086eb60 {
// Does nothing (an empty override or callback).
void FUN_14086eb60()
{
}
}   // namespace f4m_14086eb60

// @f4 0x14086eb70
namespace f4m_14086eb70 {
// Does nothing (an empty override or callback).
void FUN_14086eb70()
{
}
}   // namespace f4m_14086eb70

// @f4 0x14086eb80
namespace f4m_14086eb80 {
// Does nothing (an empty override or callback).
void FUN_14086eb80()
{
}
}   // namespace f4m_14086eb80

// @f4 0x14086eb90
namespace f4m_14086eb90 {
// Does nothing (an empty override or callback).
void FUN_14086eb90()
{
}
}   // namespace f4m_14086eb90

// @f4 0x14086eba0
namespace f4m_14086eba0 {
// Does nothing (an empty override or callback).
void FUN_14086eba0()
{
}
}   // namespace f4m_14086eba0

// @f4 0x14086ebb0
namespace f4m_14086ebb0 {
// Does nothing (an empty override or callback).
void FUN_14086ebb0()
{
}
}   // namespace f4m_14086ebb0

// @f4 0x14086ebc0
namespace f4m_14086ebc0 {
// Does nothing (an empty override or callback).
void FUN_14086ebc0()
{
}
}   // namespace f4m_14086ebc0

// @f4 0x14086ebd0
namespace f4m_14086ebd0 {
// Does nothing (an empty override or callback).
void FUN_14086ebd0()
{
}
}   // namespace f4m_14086ebd0

// @f4 0x14086ebe0
namespace f4m_14086ebe0 {
// src: modding community (BSTScatterTable entry, 0x10 bytes).
struct ScatterEntry10 {
    char bytes[0x10];
};

// src: reasoned name. A BSTScatterTable iterator: the current entry and the end of the entries.
struct ScatterIterator10 {
    ScatterIterator10(ScatterEntry10* entry, ScatterEntry10* end) : entry(entry), end(end) {}

    ScatterEntry10* entry;  // 00
    ScatterEntry10* end;    // 08
};

// src: modding community (BSTScatterTable with 0x10-byte entries).
struct ScatterTable10 {
    uint32_t unk00;            // 00
    uint32_t capacity;         // 04
    char unk08[0x18];          // 08
    ScatterEntry10* entries;   // 20
};

class ScatterTable10Ends_14086ebe0 : public ScatterTable10 {
public:
    ScatterIterator10 FUN_14086ebe0();
};

// src: reasoned name (BSTScatterTable::end, one instance of the template; the class exists only to make it a
// member). The past-the-end iterator, or a null one when no entries are allocated.
ScatterIterator10 ScatterTable10Ends_14086ebe0::FUN_14086ebe0()
{
    if (entries) {
        ScatterEntry10* end = entries + capacity;
        return ScatterIterator10(end, end);
    }
    return ScatterIterator10(0, 0);
}
}   // namespace f4m_14086ebe0

// @f4 0x14086ec10
namespace f4m_14086ec10 {
// src: PC_PDB_2019 0x14086ec10 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint8_t DAT_146a8c8f0[];
uint32_t FUN_1410c3970(uint8_t*, uint8_t*, uint32_t);
void FUN_1410c7be0(uint8_t*);
void FUN_1410c7c40(uint8_t*, uint32_t);
void FUN_1410c7fd0(uint8_t*, bool);

void FUN_14086ec10(uint8_t* self)
{
    uint64_t t0;
    uint64_t t1;
    uint32_t r2;
    uint64_t t3;
    t0 = *(uint64_t*)(DAT_146a8c8f0);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x138);
    r2 = FUN_1410c3970((self + 0x4), (uint8_t*)t1, 0xffffffffu);
    t3 = *(uint64_t*)(DAT_146a8c8f0);
    if ((r2 != 0xffffffffu)) {
        FUN_1410c7c40((uint8_t*)t3, r2);
        return;
    } else {
        FUN_1410c7fd0((uint8_t*)t3, true);
        FUN_1410c7be0((uint8_t*)*(uint64_t*)(DAT_146a8c8f0));
        return;
    }
}
}   // namespace f4m_14086ec10

// @f4 0x14086ec80
namespace f4m_14086ec80 {
class CombatBehaviorTreeNode;

class CombatBehaviorThread
{
public:
    void Ascend();
    void SetFailed(bool abFailed);

    CombatBehaviorTreeNode* GetNode() const { return pNode; }
    char pad00[0x138];
    CombatBehaviorTreeNode* pNode;      // 0x138
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehavior
{
protected:
    CombatBehaviorThread* CreateChildThread(unsigned int auiChild, bool abFlag) const;
};

class CombatBehaviorNode : public CombatBehavior
{
public:
    char node;
};

class ConditionalChildSelector
{
public:
    unsigned int SelectChild(const CombatBehaviorTreeNode* apNode, unsigned int auiPrev) const;
    char sel;
};

template <class Selector>
class CombatBehaviorDynamicSelector : public CombatBehaviorNode, public Selector
{
public:
    void Enter();

    CombatBehaviorThread* pChildThread;     // 0x08
    unsigned int uiCurrentChild;            // 0x10
};

// src: PC_PDB_2019 0x14086ec80
template <>
void CombatBehaviorDynamicSelector<ConditionalChildSelector>::Enter()
{
    uiCurrentChild = SelectChild(DAT_146a8c8f0->GetNode(), 0xffffffff);
    if (uiCurrentChild != 0xffffffff)
    {
        pChildThread = CreateChildThread(uiCurrentChild, true);
    }
    else
    {
        CombatBehaviorThread* thread = DAT_146a8c8f0;
        thread->SetFailed(true);
        thread->Ascend();
    }
}
}   // namespace f4m_14086ec80

// @f4 0x14086ed10
namespace f4m_14086ed10 {
// src: PC_PDB_2019 0x14086ed10 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint8_t DAT_146a8c8f0[];
uint32_t FUN_1410c38b0(uint8_t*, uint8_t*, uint32_t);
void FUN_1410c7be0(uint8_t*);
void FUN_1410c7c40(uint8_t*, uint32_t);
void FUN_1410c7fd0(uint8_t*, bool);

void FUN_14086ed10(uint8_t* self)
{
    uint32_t t0;
    uint64_t t1;
    uint64_t t2;
    uint32_t r3;
    uint64_t t4;
    t0 = *(uint32_t*)(self + 0x4);
    t1 = *(uint64_t*)(DAT_146a8c8f0);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x138);
    r3 = FUN_1410c38b0((self + 0x1), (uint8_t*)t2, t0);
    *(uint32_t*)(self + 0x4) = r3;
    t4 = *(uint64_t*)(DAT_146a8c8f0);
    if ((r3 != 0xffffffffu)) {
        FUN_1410c7c40((uint8_t*)t4, r3);
        return;
    } else {
        FUN_1410c7fd0((uint8_t*)t4, true);
        FUN_1410c7be0((uint8_t*)*(uint64_t*)(DAT_146a8c8f0));
        return;
    }
}
}   // namespace f4m_14086ed10

// @f4 0x14086ed90
namespace f4m_14086ed90 {
typedef uint64_t (*Callback0R)(void);
typedef void (*Callback0V)(void);
extern void FUN_1410c7be0(uint64_t);
extern void FUN_1410c7c40(uint64_t, uint64_t);

void FUN_14086ed90(int64_t argument1,int64_t argument2)
{
  char value1;

  ((Callback0V)(*(uint64_t *)(argument1 + 0x30)))();
  value1 = (char)(((Callback0R)(*(uint64_t *)(argument1 + 0x28)))());
  if (value1 != '\0') {
    FUN_1410c7c40((uint64_t)(argument2), (uint64_t)(0));
    return;
  }
  if (*(char *)(argument1 + 0x38) != '\0') {
    *(uint32_t *)(argument2 + 0x148) = 1;
  }
  FUN_1410c7be0((uint64_t)(argument2));
  return;
}
}   // namespace f4m_14086ed90

// @f4 0x14086ede0
namespace f4m_14086ede0 {
struct Object;
struct Arg1;

struct Member28_Object
{
	char data[0x20];
};

struct Object
{
	char pad00[0x28];
	Member28_Object k28;
	unsigned char u48;
};

struct Arg1
{
	char pad00[0x148];
	unsigned int u148;
};

unsigned char FUN_140854540(void*);
void FUN_1410c7c40(Arg1*, unsigned int);
void FUN_1410c7be0(Arg1*);

void FUN_14086ede0(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = FUN_140854540(&apThis->k28);
	if ((unsigned char)r0)
	{
	FUN_1410c7c40(apArg1, 0);
	return;
	}
	if (apThis->u48)
	{
	apArg1->u148 = 1;
	}
	FUN_1410c7be0(apArg1);
}
}   // namespace f4m_14086ede0

// @f4 0x14086ee40
namespace f4m_14086ee40 {
// addr: 0x14088c6a0
// src: reasoned from PC_PDB_2019 0x14088c6a0 (CombatBehaviorTreeConditionalNode grenade expression Enter)

struct ValueEntry14088c6a0
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray14088c6a0
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry14088c6a0* heapEntries;
        ValueEntry14088c6a0 localEntries[1];
    };

    ValueEntry14088c6a0* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle14088c6a0
{
    ValueArray14088c6a0* values;
    uint32_t index;
};

struct CombatBehaviorThread14088c6a0
{
    char pad000[0x128];
    ValueHandle14088c6a0 handle;
    char pad138[0x148 - 0x138];
    int eState;
};

// CombatBehaviorThread::Ascend
void FUN_1410c7be0(CombatBehaviorThread14088c6a0* apThread);
// CombatBehaviorThread::Descend
void FUN_1410c7c40(CombatBehaviorThread14088c6a0* apThread, unsigned int aChild);

extern __declspec(thread) CombatBehaviorThread14088c6a0* DAT_146a8c8f0;

inline void* GetValuePointer14088c6a0(ValueArray14088c6a0* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA14088c6a0
{
    uint64_t unk00;
};

struct ContextBaseB14088c6a0
{
    uint64_t unk00;
};

struct CombatBehaviorContextGrenade : ContextBaseA14088c6a0, ContextBaseB14088c6a0
{
    float Test() const;
};

typedef float (CombatBehaviorContextGrenade::*MemberFunc14088c6a0)() const;

struct Expression14088c6a0
{
    bool (*func)(float);
    MemberFunc14088c6a0 member;

    operator bool() const // inlined accessor
    {
        CombatBehaviorThread14088c6a0* pThread = DAT_146a8c8f0;
        ValueHandle14088c6a0 handle = pThread->handle;
        return func((((CombatBehaviorContextGrenade*)GetValuePointer14088c6a0(handle.values, handle.index))->*member)());
    }
};

struct ConditionalNode14088c6a0
{
    char pad00[0x28];
    Expression14088c6a0 expression;
    bool bFailState;
};

void FUN_14086ee40(const ConditionalNode14088c6a0* node, CombatBehaviorThread14088c6a0* apThread)
{
    if (node->expression)
    {
        FUN_1410c7c40(apThread, 0);
        return;
    }
    if (node->bFailState)
        apThread->eState = 1;
    FUN_1410c7be0(apThread);
}
}   // namespace f4m_14086ee40

// @f4 0x14086eee0
namespace f4m_14086eee0 {
// addr: 0x14088c6a0
// src: reasoned from PC_PDB_2019 0x14088c6a0 (CombatBehaviorTreeConditionalNode grenade expression Enter)

struct ValueEntry14088c6a0
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray14088c6a0
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry14088c6a0* heapEntries;
        ValueEntry14088c6a0 localEntries[1];
    };

    ValueEntry14088c6a0* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle14088c6a0
{
    ValueArray14088c6a0* values;
    uint32_t index;
};

struct CombatBehaviorThread14088c6a0
{
    char pad000[0x128];
    ValueHandle14088c6a0 handle;
    char pad138[0x148 - 0x138];
    int eState;
};

// CombatBehaviorThread::Ascend
void FUN_1410c7be0(CombatBehaviorThread14088c6a0* apThread);
// CombatBehaviorThread::Descend
void FUN_1410c7c40(CombatBehaviorThread14088c6a0* apThread, unsigned int aChild);

extern __declspec(thread) CombatBehaviorThread14088c6a0* DAT_146a8c8f0;

inline void* GetValuePointer14088c6a0(ValueArray14088c6a0* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA14088c6a0
{
    uint64_t unk00;
};

struct ContextBaseB14088c6a0
{
    uint64_t unk00;
};

struct CombatBehaviorContextGrenade : ContextBaseA14088c6a0, ContextBaseB14088c6a0
{
    float Test() const;
};

typedef float (CombatBehaviorContextGrenade::*MemberFunc14088c6a0)() const;

struct Expression14088c6a0
{
    bool (*func)(float);
    MemberFunc14088c6a0 member;

    operator bool() const // inlined accessor
    {
        CombatBehaviorThread14088c6a0* pThread = DAT_146a8c8f0;
        ValueHandle14088c6a0 handle = pThread->handle;
        return func((((CombatBehaviorContextGrenade*)GetValuePointer14088c6a0(handle.values, handle.index))->*member)());
    }
};

struct ConditionalNode14088c6a0
{
    char pad00[0x28];
    Expression14088c6a0 expression;
    bool bFailState;
};

void FUN_14086eee0(const ConditionalNode14088c6a0* node, CombatBehaviorThread14088c6a0* apThread)
{
    if (node->expression)
    {
        FUN_1410c7c40(apThread, 0);
        return;
    }
    if (node->bFailState)
        apThread->eState = 1;
    FUN_1410c7be0(apThread);
}
}   // namespace f4m_14086eee0

// @f4 0x14086ef80
namespace f4m_14086ef80 {
struct CombatBehaviorContextChargingMovement
{
    void FUN_140846430();
};

struct CombatBehaviorStack;

struct CombatBehaviorStackObjectPtr
{
    CombatBehaviorStack* stack;
    uint32_t offset;
};

struct CombatBehaviorStack
{
    char* data;
    uint32_t capacity;
    uint32_t size;
    void FUN_14086c050(uint32_t newSize);
    CombatBehaviorStackObjectPtr Push(uint32_t size);
};

struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;
    char pad10[278];
};

struct CombatStaticBlackboardMemberArrayCloseMovement
{
    char pad00[24];
    uint32_t count;
};

struct CombatBehaviorTreeCreateContextNodeBase;

struct CombatBehaviorTreeCreateContextNodeCombatBehaviorContextChargingMovement
{
    CombatBehaviorTreeCreateContextNodeBase* base;
    void FUN_14086fab0(CombatBehaviorThread* thread, CombatBehaviorStackObjectPtr contextPtr) const;
    void Enter(CombatBehaviorThread* apThread) const;
};

CombatStaticBlackboardMemberArrayCloseMovement* FUN_140879730();

CombatBehaviorStackObjectPtr CombatBehaviorStack::Push(uint32_t size)
{
    uint32_t newSize = size + this->size;
    FUN_14086c050(newSize);
    CombatBehaviorStackObjectPtr result;
    result.stack = this;
    result.offset = this->size;
    this->size = newSize;
    if (this->data + result.offset)
        ((CombatBehaviorContextChargingMovement*)(this->data + result.offset))->FUN_140846430();
    return result;
}

// src: PC_PDB_2019 0x14086ef80
void CombatBehaviorTreeCreateContextNodeCombatBehaviorContextChargingMovement::Enter(CombatBehaviorThread* apThread) const
{
    uint32_t contextSize = (FUN_140879730()->count + 3) & 0xfffffffc;
    CombatBehaviorStackObjectPtr pcontextPtr = apThread->Stack.Push((contextSize + 0x70) & 0xfffffffc);
    this->FUN_14086fab0(apThread, pcontextPtr);
}
}   // namespace f4m_14086ef80
