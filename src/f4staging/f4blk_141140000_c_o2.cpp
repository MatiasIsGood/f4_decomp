// src/f4staging/f4blk_141140000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <new>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14114c020
namespace f4m_14114c020 {
extern int DAT_145ad9600;
extern unsigned char DAT_145ad95f8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec640();

void* FUN_14114c020()
{
    if ((DAT_145ad9600 & 1) == 0)
    {
        DAT_145ad9600 = DAT_145ad9600 | 1;
        FUN_141b41d40(DAT_145ad95f8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec640);
    }
    return DAT_145ad95f8;
}
}   // namespace f4m_14114c020

// @f4 0x14114c080
namespace f4m_14114c080 {
extern int DAT_145ad9670;
extern unsigned char DAT_145ad9668[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec650();

void* FUN_14114c080()
{
    if ((DAT_145ad9670 & 1) == 0)
    {
        DAT_145ad9670 = DAT_145ad9670 | 1;
        FUN_141b41d40(DAT_145ad9668, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec650);
    }
    return DAT_145ad9668;
}
}   // namespace f4m_14114c080

// @f4 0x14114c0e0
namespace f4m_14114c0e0 {
void FUN_14114a5a0();

void FUN_14114c0e0(void)
{
    FUN_14114a5a0();
    return;
}
}   // namespace f4m_14114c0e0

// @f4 0x14114c0f0
namespace f4m_14114c0f0 {
// A node popped from the search's open list; its location starts at 0x08.
struct SearchNode
{
    uint64_t header;
    uint8_t location[1];  // 0x08
};

// Combat navmesh search (CombatNavmeshSearchT<flee goal, tunnel search policy>).
struct FleeNavmeshSearch
{
    uint8_t pad000[0x1c0];
    SearchNode* goalNode;     // 0x1c0
    uint8_t pad1c8[8];
    uint8_t goalPolicy[8];    // 0x1d0

    bool FUN_14114c0f0(SearchNode* node);
};

uint8_t FUN_14113e370(void* goalPolicy, void* location);
void FUN_1411e6ac0(FleeNavmeshSearch* search, SearchNode* node);
void FUN_14086baf0(FleeNavmeshSearch* search);

// Evaluates a node against the goal: 5 = expand it, 2 = it is the goal; returns whether the search is finished.
bool FleeNavmeshSearch::FUN_14114c0f0(SearchNode* node)
{
    int result = FUN_14113e370(goalPolicy, node->location);
    if (result == 5)
    {
        FUN_1411e6ac0(this, node);
        FUN_14086baf0(this);
    }
    else if (result == 2)
    {
        goalNode = node;
    }
    return result == 1;
}
}   // namespace f4m_14114c0f0

// @f4 0x14114c160
namespace f4m_14114c160 {
extern "C" uint8_t FUN_14113e370(void* self, void* param);
extern "C" void FUN_1411e6ac0(void* self, void* param);
extern "C" void FUN_14086baf0(void* self);

struct Object_141103fb0 {
    uint8_t unk000[0x1c0];
    void* field1c0;
    uint8_t unk1c8[0x8];
    uint8_t field1d0[0x8];
};

extern "C" bool FUN_14114c160(Object_141103fb0* self, void* param)
{
    uint32_t result = FUN_14113e370(self->field1d0, (uint8_t*)param + 8);
    if (result == 5) {
        FUN_1411e6ac0(self, param);
        FUN_14086baf0(self);
    } else if (result == 2) {
        self->field1c0 = param;
    }
    return result == 1;
}
}   // namespace f4m_14114c160

// @f4 0x14114c2b0
namespace f4m_14114c2b0 {
// src: PC_PDB_2019 0x14114c2b0

struct SingletonArray_14114c2b0 { unsigned char pad00[0x18]; unsigned int size; };
struct CombatBehaviorStack_14114c2b0 { void* pBuffer; unsigned int uiBufferSize; unsigned int uiSize; };
struct ObjectPtr_14114c2b0 { void* pThread; unsigned long long uiPosition; };
struct CombatBehaviorThread_14114c2b0 {
    CombatBehaviorStack_14114c2b0 Stack;
    unsigned char pad10[0x108];
    unsigned int uiStackPosition;
    unsigned char pad11c[0xc];
    ObjectPtr_14114c2b0 context;
};
struct BGSLoadGameBuffer_14114c2b0 { void** vtable; unsigned char pad08[0x28]; };
struct BGSLoadFormBuffer_14114c2b0 { BGSLoadGameBuffer_14114c2b0 base; unsigned char pad28[0x20]; };
struct BGSWorldLocation_14114c2b0 {
    float x, y, z;
    unsigned char pad0c[4];
    void* pCell;
    unsigned int uiVersion;
    unsigned char pad1c[0xc];
};
struct StaticBlackboard_14114c2b0 {
    BGSWorldLocation_14114c2b0 worldLocation;
    unsigned char pad28[8];
};

extern "C" {
    extern const float DAT_145c08da0;
    extern const float DAT_145c08da4;
    extern const float DAT_145c08da8;
    SingletonArray_14114c2b0* FUN_14114d0e0();
    void FUN_14086c050(CombatBehaviorStack_14114c2b0*, unsigned int);
    void* FUN_1411445b0(void*);
    void FUN_14114cef0(void*, BGSLoadGameBuffer_14114c2b0*);
    void FUN_140390fa0(BGSWorldLocation_14114c2b0*, BGSLoadGameBuffer_14114c2b0*);
    void FUN_140d06e20(BGSLoadGameBuffer_14114c2b0*, void*, unsigned int, unsigned int);
}

namespace nss {
class CombatBehaviorTreeCreateContextNode {
public:
    virtual void LoadGame(CombatBehaviorThread_14114c2b0* apThread, BGSLoadFormBuffer_14114c2b0* apLoadGameBuffer) const;
};

void CombatBehaviorTreeCreateContextNode::LoadGame(CombatBehaviorThread_14114c2b0* apThread, BGSLoadFormBuffer_14114c2b0* apLoadGameBuffer) const {
    CombatBehaviorStack_14114c2b0* stack = &apThread->Stack;
    SingletonArray_14114c2b0* singleton = FUN_14114d0e0();
    unsigned int newSize = singleton->size + 3;
    newSize &= 0xfffffffc;
    newSize += 0x20;
    newSize &= 0xfffffffc;
    newSize += stack->uiSize;
    FUN_14086c050(stack, newSize);
    unsigned int position = stack->uiSize;
    stack->uiSize = newSize;
    StaticBlackboard_14114c2b0* blackboard = (StaticBlackboard_14114c2b0*)((char*)stack->pBuffer + position);
    if (blackboard) {
        FUN_1411445b0(blackboard);
        blackboard->worldLocation.x = DAT_145c08da0;
        blackboard->worldLocation.y = DAT_145c08da4;
        blackboard->worldLocation.z = DAT_145c08da8;
        *(unsigned long long*)&blackboard->worldLocation.pCell = 0;
        (&blackboard->worldLocation.uiVersion)[0] = 0;
    }
    blackboard = (StaticBlackboard_14114c2b0*)((char*)stack->pBuffer + position);
    FUN_14114cef0(blackboard, (BGSLoadGameBuffer_14114c2b0*)apLoadGameBuffer);
    unsigned char version = ((unsigned char (__fastcall*)(BGSLoadGameBuffer_14114c2b0*))apLoadGameBuffer->base.vtable[1])((BGSLoadGameBuffer_14114c2b0*)apLoadGameBuffer);
    if (version >= 8) {
        FUN_140390fa0(&blackboard->worldLocation, (BGSLoadGameBuffer_14114c2b0*)apLoadGameBuffer);
        FUN_140d06e20((BGSLoadGameBuffer_14114c2b0*)apLoadGameBuffer, &blackboard->worldLocation.uiVersion, 4, 4);
    }
    newSize = stack->uiSize + 0x10;
    FUN_14086c050(stack, newSize);
    unsigned int secondPosition = (&stack->uiSize)[0];
    stack->uiSize = newSize;
    ObjectPtr_14114c2b0* destination = (ObjectPtr_14114c2b0*)((char*)stack->pBuffer + secondPosition);
    destination->pThread = apThread->context.pThread;
    destination->uiPosition = apThread->context.uiPosition;
    ObjectPtr_14114c2b0 replacement;
    replacement.pThread = apThread;
    *(unsigned int*)&replacement.uiPosition = apThread->uiStackPosition - 1;
    apThread->context = replacement;
}
}
}   // namespace f4m_14114c2b0

// @f4 0x14114c3e0
namespace f4m_14114c3e0 {
// The buffer object.  src: reasoned name
struct Obj
{
    void* m_p0;            // 0x00
    char pad008[4];
    int m_iC;              // 0x0c
    char pad010[0x110];
    unsigned int m_i120;   // 0x120
};

// Appends the new region.  src: reasoned name
extern "C" void FUN_14086c050(Obj* a1, int a2);

// Reads the region.  src: reasoned name
extern "C" void FUN_14116d700(void* a1, void* a2);

// Appends eight bytes and reads the result.
// src: reasoned name
void FUN_14114c3e0(void* self, Obj* a2, void* a3)
{
    int& cur = a2->m_iC;
    int offset = cur + 8;
    FUN_14086c050(a2, offset);
    cur = offset;
    FUN_14116d700((char*)a2->m_p0 + a2->m_i120, a3);
}
}   // namespace f4m_14114c3e0

// @f4 0x14114c430
namespace f4m_14114c430 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

void FUN_14086c050(Arg1*, unsigned int);
void FUN_14116d0c0(unsigned __int64, float, unsigned int);
void FUN_14116d430(unsigned __int64, unsigned __int64);

void FUN_14114c430(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apArg1->uc + 0x10;
	FUN_14086c050(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	unsigned __int64 v2 = (unsigned __int64)v1 + apArg1->u0;
	if ((v2))
	{
	FUN_14116d0c0(v2, 0.0f, 0);
	}
	FUN_14116d430((unsigned __int64)apArg1->u120 + apArg1->u0, auiArg2);
}
}   // namespace f4m_14114c430

// @f4 0x14114c490
namespace f4m_14114c490 {
// src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;
    unsigned char StackFrameArray[0x110];
    unsigned int uiStackPosition;
};

// src: PDB 1.10.155
struct CombatBehaviorFleeBase
{
    void* spPath;
    void* spAimController;
};

// Stack slot used while the flee node is loaded.
struct FleeNode
{
    CombatBehaviorFleeBase base;
    float fTime;
};

void FUN_14086c050(CombatBehaviorStack* stack, unsigned int newSize);
void FUN_14113ac00(CombatBehaviorFleeBase* base, void* buffer);
void FUN_140d06e20(void* buffer, void* data, unsigned int count, unsigned int elementSize);

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlee>::LoadGame  // src: PDB 1.10.155
void FUN_14114c490(void* aThis, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    unsigned int v5 = apThread->Stack.uiSize + 0x18;
    FUN_14086c050(&apThread->Stack, v5);
    unsigned int uiSize = apThread->Stack.uiSize;
    apThread->Stack.uiSize = v5;
    unsigned char* v7 = apThread->Stack.pBuffer + uiSize;
    if (v7 != nullptr)
    {
        FleeNode* node = (FleeNode*)v7;
        node->fTime = FLT_MAX;
        node->base.spPath = nullptr;
        node->base.spAimController = nullptr;
    }
    CombatBehaviorFleeBase* v8 = (CombatBehaviorFleeBase*)(apThread->Stack.pBuffer + apThread->uiStackPosition);
    FUN_14113ac00(v8, apLoadGameBuffer);
    FUN_140d06e20(apLoadGameBuffer, &v8[1], 4, 4);
}
}   // namespace f4m_14114c490

// @f4 0x14114c510
namespace f4m_14114c510 {
struct Pair_14114c510
{
    Pair_14114c510() throw() : a(0), b(0) {}
    uint64_t a;
    uint64_t b;
};

struct Buffer_14114c510
{
    char* data;             // 0x00
    char pad08[4];
    uint32_t size;          // 0x0c
    char pad10[0x120 - 0x10];
    uint32_t cursor;        // 0x120
};

void FUN_14086c050(Buffer_14114c510* buffer, uint32_t size);
void FUN_14113ac00(void* target, void* arg);

struct Node_14114c510
{
    void FUN_14114c510(Buffer_14114c510* buffer, void* arg);
};

void Node_14114c510::FUN_14114c510(Buffer_14114c510* buffer, void* arg)
{
    uint32_t newSize = buffer->size + 0x10;
    FUN_14086c050(buffer, newSize);
    uint32_t oldSize = buffer->size;
    buffer->size = newSize;
    new (buffer->data + oldSize) Pair_14114c510();
    FUN_14113ac00(buffer->data + buffer->cursor, arg);
}
}   // namespace f4m_14114c510

// @f4 0x14114c570
namespace f4m_14114c570 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_14113ac00(void* self, void* arg);

struct Cls_14114c570 {
    uint8_t* data;
    uint8_t unk08[4];
    uint32_t offset0c;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void FUN_14114c570(Cls_14114c570* self, Cls_14114c570* other, void* arg)
{
    uint32_t newOffset = other->offset0c + 0x10;
    FUN_14086c050(other, newOffset);
    uint32_t oldOffset = other->offset0c;
    other->offset0c = newOffset;
    uint8_t* p = other->data + oldOffset;
    if (p != nullptr) {
        *reinterpret_cast<uint64_t*>(p) = 0;
        *reinterpret_cast<uint64_t*>(p + 8) = 0;
    }
    void* target = other->data + other->offset120;
    FUN_14113ac00(target, arg);
}
}   // namespace f4m_14114c570

// @f4 0x14114c5d0
namespace f4m_14114c5d0 {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        FUN_14086c050(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// src: RTTI (class key)
class BGSLoadFormBuffer;

// class key unknown (no RTTI)
class CombatBehaviorFleeToCover {
public:
    // src: reasoned (the values the game stores, in its order)
    CombatBehaviorFleeToCover()
    {
        value00 = 0;
        value08 = 0;
        value10 = 0;
        value18 = 0;
        value20 = 0;
    }

    uint64_t value00;
    uint64_t value08;
    uint64_t value10;
    uint64_t value18;
    uint64_t value20;

    // CombatBehaviorFleeToCover::LoadGame  // src: modding community (Buffout 4 PDB)
    void FUN_14113bfa0(BGSLoadFormBuffer* buffer);
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Pushes a new CombatBehaviorFleeToCover and loads its state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToCover>::LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer)
{
    thread->stack.Allocate<CombatBehaviorFleeToCover>();
    thread->GetObject<CombatBehaviorFleeToCover>()->FUN_14113bfa0(buffer);
}
}   // namespace f4m_14114c5d0

// @f4 0x14114c640
namespace f4m_14114c640 {
void FUN_14086c050(void*, int);

void FUN_14114c640(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    FUN_14086c050(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_14114c640

// @f4 0x14114c670
namespace f4m_14114c670 {
extern float DAT_145ac7a08;

struct Object_14114c670 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
};

struct Container_14114c670 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

void FUN_14086c050(Container_14114c670* container, uint32_t size);
void FUN_140e8f110(void* destination, void* source);

void FUN_14114c670(Container_14114c670* container, Container_14114c670* other, void* source)
{
    uint32_t newSize = other->unk0c + 0x10;
    FUN_14086c050(other, newSize);

    uint32_t oldSize = other->unk0c;
    other->unk0c = newSize;
    uint8_t* block = other->data + oldSize;

    if (block != 0)
    {
        *(uint32_t*)(block + 0) = 0xff7fffff;
        *(uint32_t*)(block + 4) = 0xff7fffff;
        *(uint32_t*)(block + 8) = 0xff7fffff;
        *(uint32_t*)(block + 12) = 0xff7fffff;
        float value = DAT_145ac7a08;
        *(uint32_t*)(block + 4) = 0x461c4000;
        *(float*)(block + 0) = value;
        float value2 = DAT_145ac7a08;
        *(uint32_t*)(block + 12) = 0x3f800000;
        *(float*)(block + 8) = value2;
    }

    uint8_t* target = other->data + other->offset120;
    FUN_140e8f110(target, source);
    FUN_140e8f110(target + 8, source);
}
}   // namespace f4m_14114c670

// @f4 0x14114c720
namespace f4m_14114c720 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_14116e6a0(void* ptr);
extern "C" void FUN_14116e7c0(void* ptr, void* src);

struct Cls_1410d8b00 {
    uint8_t* data;
    uint8_t unk08[4];
    uint32_t offset0c;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void FUN_14114c720(Cls_1410d8b00* self, Cls_1410d8b00* other, void* src)
{
    uint32_t newOffset = other->offset0c + 8;
    FUN_14086c050(other, newOffset);
    uint32_t oldOffset = other->offset0c;
    other->offset0c = newOffset;
    void* dst = other->data + oldOffset;
    if (dst != nullptr) {
        FUN_14116e6a0(dst);
    }
    void* dst2 = other->data + other->offset120;
    FUN_14116e7c0(dst2, src);
}
}   // namespace f4m_14114c720

// @f4 0x14114c780
namespace f4m_14114c780 {
void FUN_14086c050(void*, int);

void FUN_14114c780(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    FUN_14086c050(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_14114c780

// @f4 0x14114c7b0
namespace f4m_14114c7b0 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_14116cdc0(void* ptr, float value, bool flag);
extern "C" void FUN_14116cee0(void* ptr, void* arg);
extern "C" float DAT_142c48d68;

struct Cls_14114c7b0 {
    uint8_t unk00[8];
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void FUN_14114c7b0(Cls_14114c7b0* self, Cls_14114c7b0* obj, void* arg)
{
    uint32_t ebx = obj->unk0c + 8;
    FUN_14086c050(obj, ebx);
    uint32_t ecx = obj->unk0c;
    obj->unk0c = ebx;
    void* ptr = static_cast<uint8_t*>(*reinterpret_cast<void**>(obj)) + ecx;
    if (ptr != nullptr) {
        FUN_14116cdc0(ptr, DAT_142c48d68, true);
    }
    void* ptr2 = static_cast<uint8_t*>(*reinterpret_cast<void**>(obj)) + obj->unk120;
    FUN_14116cee0(ptr2, arg);
}
}   // namespace f4m_14114c7b0

// @f4 0x14114c8b0
namespace f4m_14114c8b0 {
struct Object;

struct Member8_Object
{
	char data[0x18];
};

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Member20_Object k20;
};

void FUN_14114c810();
void FUN_1411facd0(void*, unsigned __int64);
void FUN_1411ecfc0(void*, unsigned __int64);

void FUN_14114c8b0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14114c810();
	FUN_1411facd0(&apThis->k8, auiArg1);
	FUN_1411ecfc0(&apThis->k20, auiArg1);
}
}   // namespace f4m_14114c8b0

// @f4 0x14114c8f0
namespace f4m_14114c8f0 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void FUN_141b0f450(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void FUN_14249c4f0();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        FUN_14249c4f0();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void FUN_140f3fa20(BGSLoadGameBuffer* buffer);                // constructor
    void FUN_140f3fa40();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* DAT_145a5c770;    // the combat path manager


// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};

// src: symbol map (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: symbol map (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat
{
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x14114c8f0
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.FUN_140f3fa20(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.FUN_140f3fa40();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace f4m_14114c8f0

// @f4 0x14114ca60
namespace f4m_14114ca60 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void FUN_141b0f450(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void FUN_14249c4f0();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        FUN_14249c4f0();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void FUN_140f3fa20(BGSLoadGameBuffer* buffer);                // constructor
    void FUN_140f3fa40();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* DAT_145a5c770;    // the combat path manager


// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};

// src: symbol map (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: symbol map (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat
{
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x14114ca60
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.FUN_140f3fa20(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.FUN_140f3fa40();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace f4m_14114ca60

// @f4 0x14114cbd0
namespace f4m_14114cbd0 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void FUN_141b0f450(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void FUN_14249c4f0();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        FUN_14249c4f0();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void FUN_140f3fa20(BGSLoadGameBuffer* buffer);                // constructor
    void FUN_140f3fa40();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* DAT_145a5c770;    // the combat path manager


// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: symbol map (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: symbol map (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat
{
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x14114cbd0
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.FUN_140f3fa20(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.FUN_140f3fa40();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace f4m_14114cbd0

// @f4 0x14114cd40
namespace f4m_14114cd40 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void FUN_141b0f450(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void FUN_14249c4f0();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        FUN_14249c4f0();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void FUN_140f3fa20(BGSLoadGameBuffer* buffer);                // constructor
    void FUN_140f3fa40();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* DAT_145a5c770;    // the combat path manager


// src: symbol map (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: symbol map (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat
{
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x14114cd40
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    if (this->eState == 8) {
        PathingStreamLoadGame stream;
        stream.FUN_140f3fa20(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.FUN_140f3fa40();
    } else if (this->eState == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace f4m_14114cd40

// @f4 0x14114ceb0
namespace f4m_14114ceb0 {
struct Object_14114ceb0
{
    void* unk00;   
};

void FUN_1411ee4d0(Object_14114ceb0* self);
void FUN_1411facd0(void* self, void* arg);
void FUN_1411ecfc0(void* self, void* arg);

void FUN_14114ceb0(Object_14114ceb0* self, void* arg)
{
    FUN_1411ee4d0(self);
    FUN_1411facd0((char*)self + 0x168, arg);
    FUN_1411ecfc0((char*)self + 0x180, arg);
}
}   // namespace f4m_14114ceb0

// @f4 0x14114cef0
namespace f4m_14114cef0 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* FUN_14114d0e0(void*);
uint32_t FUN_140d06dc0(void*);
void FUN_141b41ca0(void*);
void FUN_140d06d40(void*, void*);
bool FUN_140885ea0(void*, void*);
void FUN_141b41e60(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FUN_140885ea0(*(void**)((char*)data+off), local); }
struct ShapeList140886780 {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner140886780 {
    char pad[0x24];
    uint32_t value;
};

struct Context140886780 {
    void FUN_14114cef0(void* arg2);
};

void Context140886780::FUN_14114cef0(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList140886780* list = (ShapeList140886780*)FUN_14114d0e0(arg1);
    uint32_t num = FUN_140d06dc0(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        FUN_141b41ca0(&local);
        FUN_140d06d40(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = FUN_140d06dc0(arg2);
        uint32_t oldVal = ((ShapeOwner140886780*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner140886780*)arg2)->value < total)
            ((ShapeOwner140886780*)arg2)->value = total;

        FUN_141b41e60(&local);
    } while (--count != 0);
}
}   // namespace f4m_14114cef0
