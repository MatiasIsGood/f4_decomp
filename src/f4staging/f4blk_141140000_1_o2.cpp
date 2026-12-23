// src/f4staging/f4blk_141140000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141141060
namespace f4m_141141060 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d6f3a8;

extern void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool flag);
extern void FUN_141b0f450(void* heap, void* state);
extern void FUN_1410cb900(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* FUN_141141060(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d6f3a8;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_141141060

// @f4 0x1411410e0
namespace f4m_1411410e0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();

class CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() throw();
    virtual void Unk00();

    void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }

    void* name;
    CombatBehaviorTreeNode* parent;
    CombatBehaviorTreeNode** children;
    uint32_t childCount;
    uint32_t childCapacity;
};

class CombatBehaviorFaceAngle;

template <class T, class A, class B>
class CombatBehaviorTreeNodeObject2 : public CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNodeObject2(const A& a, const B& b) : arg1(a), arg2(b) {}
    virtual void Unk00();
    A arg1;
    B arg2;
};

CombatBehaviorTreeNode* FUN_1411410e0(const float* angle, const bool* flag)
{
    return new CombatBehaviorTreeNodeObject2<CombatBehaviorFaceAngle, float, bool>(*angle, *flag);
}
}   // namespace f4m_1411410e0

// @f4 0x141141170
namespace f4m_141141170 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorFlee;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFlee>::Create();
}   // namespace f4m_141141170

// @f4 0x1411411e0
namespace f4m_1411411e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
// Vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, float>.
extern char DAT_142d6ef88;

// A behaviour-tree node: its vtable and the value copied from the caller.
struct CombatBehaviorTreeNode {
    const void* vtable;
    uint8_t gap_08[0x20];
    uint32_t value;
};

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void FUN_1410cb900(CombatBehaviorTreeNode* node);

// Allocates a 0x30-byte node, runs the base initialiser on it, installs the node's vtable and copies a value.
CombatBehaviorTreeNode* FUN_1411411e0(const uint32_t* value)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0)
    {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d6ef88;
        node->value = *value;
        return node;
    }

    return 0;
}
}   // namespace f4m_1411411e0

// @f4 0x141141260
namespace f4m_141141260 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorFleeThroughDoor;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFleeThroughDoor>::Create();
}   // namespace f4m_141141260

// @f4 0x1411412d0
namespace f4m_1411412d0 {
extern unsigned DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern const unsigned char DAT_142d6ece8[];

extern void FUN_141b0f450(unsigned char* cbuffer, unsigned* initFence);
extern void* FUN_141b0efd0(unsigned char* cbuffer, unsigned int size, int arg3, bool arg4);
extern void FUN_1410cb900(void* node);

// CombatBehaviorTree::CreateObject<CombatBehaviorFleeToAlly>  // src: PDB 1.10.155
void* FUN_1411412d0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    void* node = FUN_141b0efd0(DAT_1438cc980, 0x28, 0, false);
    if (node != nullptr)
    {
        FUN_1410cb900(node);
        *reinterpret_cast<const unsigned char**>(node) = DAT_142d6ece8;
        return node;
    }
    return nullptr;
}
}   // namespace f4m_1411412d0

// @f4 0x141141340
namespace f4m_141141340 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorFleeToCover;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFleeToCover>::Create();
}   // namespace f4m_141141340

// @f4 0x1411413b0
namespace f4m_1411413b0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorForceSuccess;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorForceSuccess>::Create();
}   // namespace f4m_1411413b0

// @f4 0x141141420
namespace f4m_141141420 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorHide;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorHide>::Create();
}   // namespace f4m_141141420

// @f4 0x141141490
namespace f4m_141141490 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142d6f468[];
void FUN_1410cb900(void*);
void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, size_t, int, bool);

void* FUN_141141490(void* apArg1, void* apArg2, int apArg3)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* rbx = FUN_141b0efd0(DAT_1438cc980, 0x38, 0, false);
    if (rbx)
    {
        FUN_1410cb900(rbx);
        *(void**)rbx = (void*)DAT_142d6f468;
        *(void**)((char*)rbx + 0x28) = *(void**)apArg1;
        *(int*)((char*)rbx + 0x30) = *(int*)apArg2;
        return rbx;
    }
    return rbx;
}
}   // namespace f4m_141141490

// @f4 0x141141520
namespace f4m_141141520 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorPanic;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorPanic>::Create();
}   // namespace f4m_141141520

// @f4 0x141141590
namespace f4m_141141590 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorTrackTarget;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorTrackTarget>::Create();
}   // namespace f4m_141141590

// @f4 0x141141600
namespace f4m_141141600 {
// src: PC_PDB_2019 0x141141600

class CombatStaticBlackboardMember {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void Destroy(void* apObject);

    uint64_t pad08;
    uint32_t uiOffset;
};

struct CombatStaticBlackboardMemberArray {
    CombatStaticBlackboardMember** pData;
    uint64_t pad08;
    uint32_t uiCount;
    uint32_t pad14;
    uint32_t uiTotalSize;
};

extern CombatStaticBlackboardMemberArray* FUN_14114d0e0();

class CombatBehaviorStack {
public:
    uint8_t* pData;
    uint32_t uiCapacity;
    uint32_t uiSize;

    void FUN_141141600();
};

void CombatBehaviorStack::FUN_141141600() {
    uint32_t uiBlockSize = ((FUN_14114d0e0()->uiTotalSize + 3u) & ~3u) + 4u;
    uint8_t* pBase = pData + (uiSize - uiBlockSize);

    CombatStaticBlackboardMemberArray* pMembers = FUN_14114d0e0();
    if (pMembers->uiCount != 0) {
        for (uint32_t i = 0; i < pMembers->uiCount; ++i) {
            CombatStaticBlackboardMember* pMember = pMembers->pData[i];
            pMember->Destroy(pBase + pMember->uiOffset);
        }
    }

    uiSize -= (uiBlockSize + 3u) & ~3u;
}
}   // namespace f4m_141141600

// @f4 0x141141690
namespace f4m_141141690 {
// src: PC_PDB_2019 0x141141690

struct SingletonArray_14114d0e0
{
    void** data;       // 0x00
    uint32_t unk08;    // 0x08
    uint32_t unk0C;    // 0x0C
    uint32_t count;    // 0x10
    uint32_t unk14;    // 0x14
    uint32_t size;     // 0x18
};

SingletonArray_14114d0e0* GetSingletonArray_14114d0e0();

class CombatBehaviorContext
{
public:
    virtual void Unk0();
    virtual void Unk1();
    virtual void Unk2();
    virtual void Unk3();
    virtual void Relocate(void* address);

    uint32_t unk08;    // 0x08
    uint32_t unk0C;    // 0x0C
    uint32_t unk10;    // 0x10
};

class CombatBehaviorStack
{
public:
    void* memory;      // 0x00
    uint32_t unk08;    // 0x08
    uint32_t offset;   // 0x0C

    template <class T>
    void Deallocate();
};

struct CombatBehaviorContextHide
{
};

template <class T>
void CombatBehaviorStack::Deallocate()
{
    uint32_t size = ((GetSingletonArray_14114d0e0()->size + 3) & 0xFFFFFFFC) + 0x20;
    char* base = static_cast<char*>(memory) + (offset - size);

    SingletonArray_14114d0e0* array = GetSingletonArray_14114d0e0();
    if (array->count != 0)
    {
        for (uint32_t i = 0; i < array->count; ++i)
        {
            CombatBehaviorContext* context = static_cast<CombatBehaviorContext*>(array->data[i]);
            context->Relocate(base + context->unk10);
        }
    }

    offset -= (size + 3) & 0xFFFFFFFC;
}

template void CombatBehaviorStack::Deallocate<CombatBehaviorContextHide>();
}   // namespace f4m_141141690

// @f4 0x141141730
namespace f4m_141141730 {
extern "C" {
    void FUN_14116d260(void* param);
}

struct TargetObject {
    void* vtable;
    uint32_t unk_field_1;
    uint32_t unk_field_0x0c;
};

void FUN_141141730(TargetObject* self) {
    uint32_t val = self->unk_field_0x0c;
    val -= 0x10;
    
    void* base = self->vtable;
    void* param = (uint8_t*)base + val;
    
    FUN_14116d260(param);
    
    self->unk_field_0x0c -= 0x10;
}
}   // namespace f4m_141141730

// @f4 0x141141760
namespace f4m_141141760 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    Object4* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};



void FUN_141141760(Object* apArg1)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)(apArg1->mc - 0x18)));
    if (sub->m8 != 0)
    {
        Object3* value2 = sub->m8;
        long count0 = _InterlockedDecrement((long*)&sub->m8->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (sub->m0 != 0)
    {
        Object4* value3 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
    apArg1->mc += -0x18;
}
}   // namespace f4m_141141760

// @f4 0x1411417c0
namespace f4m_1411417c0 {
// A reference-counted object that removes itself when its last reference goes.
struct RefObject {
    long refCount;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    // Drops one reference; returns the decremented count.
    long DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        return count;
    }
};

// Releases one reference; the object deletes itself when the count reaches zero.
static void ReleaseObject(RefObject* object) {
    if (object) {
        long count = object->DecRefCount();
        if (count == 0)
            object->DeleteThis();
    }
}

struct StackRecord {
    RefObject* first;
    RefObject* second;
};

// Byte-addressed stack of 16-byte records.
struct ByteStack {
    char* data;
    uint32_t capacity;
    uint32_t size;
};

// Pops the last record from a byte-counted stack, releasing the two objects it
// holds, then drops the stack's used byte count.
void FUN_1411417c0(ByteStack* self) {
    StackRecord* record = (StackRecord*)(self->data + (self->size - 16));
    ReleaseObject(record->second);
    ReleaseObject(record->first);
    self->size -= 16;
}
}   // namespace f4m_1411417c0

// @f4 0x141141820
namespace f4m_141141820 {
// A reference-counted object that removes itself when its last reference goes.
struct RefObject {
    long refCount;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    // Drops one reference; returns the decremented count.
    long DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        return count;
    }
};

// Releases one reference; the object deletes itself when the count reaches zero.
static void ReleaseObject(RefObject* object) {
    if (object) {
        long count = object->DecRefCount();
        if (count == 0)
            object->DeleteThis();
    }
}

struct StackRecord {
    RefObject* first;
    RefObject* second;
};

// Byte-addressed stack of 16-byte records.
struct ByteStack {
    char* data;
    uint32_t capacity;
    uint32_t size;
};

// Pops the last record from a byte-counted stack, releasing the two objects it
// holds, then drops the stack's used byte count.
void FUN_141141820(ByteStack* self) {
    StackRecord* record = (StackRecord*)(self->data + (self->size - 16));
    ReleaseObject(record->second);
    ReleaseObject(record->first);
    self->size -= 16;
}
}   // namespace f4m_141141820

// @f4 0x141141880
namespace f4m_141141880 {
// src: reasoned name. A 0x28-byte element of a byte stack; 0x1408634b0 destroys one.
struct StackElement_1408634b0 {
    char bytes[0x28];

    void FUN_141145270();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x28-byte element and pops it.
void FUN_141141880(ByteStack* stack)
{
    reinterpret_cast<StackElement_1408634b0*>(stack->block + (stack->used - 0x28))->FUN_141145270();
    stack->used -= 0x28;
}
}   // namespace f4m_141141880

// @f4 0x1411418d0
namespace f4m_1411418d0 {
extern "C" {
    void FUN_14116e6e0(void* param);
}

void FUN_1411418d0(void* self) {
    uint32_t* field_ptr = (uint32_t*)((uint8_t*)self + 0xC);
    uint32_t val = *field_ptr;
    void* base_ptr = *(void**)self;
    void* target_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)(val - 8));
    FUN_14116e6e0(target_ptr);
    *field_ptr -= 8;
}
}   // namespace f4m_1411418d0

// @f4 0x141141910
namespace f4m_141141910 {
extern "C" {
    void FUN_14116cea0(void* param);
}

void FUN_141141910(void* self) {
    uint32_t* field_ptr = (uint32_t*)((uint8_t*)self + 0xC);
    uint32_t val = *field_ptr;
    void* base_ptr = *(void**)self;
    void* target_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)(val - 8));
    FUN_14116cea0(target_ptr);
    *field_ptr -= 8;
}
}   // namespace f4m_141141910

// @f4 0x141141940
namespace f4m_141141940 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d6ec28;

extern void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool flag);
extern void FUN_141b0f450(void* heap, void* state);
extern void FUN_1410cb900(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* FUN_141141940(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d6ec28;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_141141940

// @f4 0x1411419c0
namespace f4m_1411419c0 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d6f288;

extern void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool flag);
extern void FUN_141b0f450(void* heap, void* state);
extern void FUN_1410cb900(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* FUN_1411419c0(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d6f288;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_1411419c0

// @f4 0x141141a40
namespace f4m_141141a40 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d6efe8;

extern void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool flag);
extern void FUN_141b0f450(void* heap, void* state);
extern void FUN_1410cb900(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* FUN_141141a40(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d6efe8;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_141141a40

// @f4 0x141141ac0
namespace f4m_141141ac0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_141141ac0(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_141141ac0

// @f4 0x141141b10
namespace f4m_141141b10 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_141141b10(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_141141b10

// @f4 0x141141b60
namespace f4m_141141b60 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_141141b60(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_141141b60

// @f4 0x141141bb0
namespace f4m_141141bb0 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** DAT_145a5cf50;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_0a22a504e3995bfb4e102a10165be93d_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTest0a22a504e3995bfb4e102a10165be93d {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = DAT_145a5cf50[shape.type][other.type](shape, other);
        if (hit != shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_0a22a504e3995bfb4e102a10165be93d_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult FUN_141141bb0(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::FUN_141141bb0<ShapeTest0a22a504e3995bfb4e102a10165be93d>(ShapeTest0a22a504e3995bfb4e102a10165be93d& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_141141bb0

// @f4 0x141141c90
namespace f4m_141141c90 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** DAT_145a5cf50;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_fd3956f02be3b027d566347719b512f0_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTestfd3956f02be3b027d566347719b512f0 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (!shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = DAT_145a5cf50[shape.type][other.type](shape, other);
        if (hit == shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_fd3956f02be3b027d566347719b512f0_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult FUN_141141c90(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::FUN_141141c90<ShapeTestfd3956f02be3b027d566347719b512f0>(ShapeTestfd3956f02be3b027d566347719b512f0& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_141141c90

// @f4 0x141141d60
namespace f4m_141141d60 {
// Each element is tested against two values carried by the caller's context.
int FUN_141141de0(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_141141d60(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_141141de0(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141141d60

// @f4 0x141141de0
namespace f4m_141141de0 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_141141de0(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_141141de0(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_141141de0

// @f4 0x141141fa0
namespace f4m_141141fa0 {
class LockedKeyCollection;
class KeyTable;

void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_141141eb0(KeyTable* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable(LockedKeyCollection* collection, uintptr_t key)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    FUN_141b10930(lock);

    const uintptr_t requestedKey = key;
    KeyTable* table = reinterpret_cast<KeyTable*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    FUN_141141eb0(table, &requestedKey);

    if (lock) {
        FUN_141b10bf0(lock);
    }
}
}   // namespace f4m_141141fa0
