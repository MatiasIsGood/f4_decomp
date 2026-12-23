// src/f4staging/f4blk_1411d0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <float.h>
#include <string.h>

// @f4 0x1411d0010
namespace f4m_1411d0010 {
struct MemoryManager;
struct RequestSource;
struct RequestDestination;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct PathRequest
{
    virtual ~PathRequest();
    long references;
};

PathRequest* FUN_1411caaf0(void* storage, const RequestSource* source, const RequestDestination* destination);

struct RequestBuilder
{
    PathRequest* current;
    uint8_t sourceState[0x18];
    uint64_t destinationState;

    PathRequest* FUN_1411d0010();
};

PathRequest* RequestBuilder::FUN_1411d0010()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, 0x198, 0, false);
    PathRequest* request = storage
        ? FUN_1411caaf0(storage, reinterpret_cast<const RequestSource*>(sourceState),
                        reinterpret_cast<const RequestDestination*>(&destinationState))
        : nullptr;

    PathRequest* previous = current;
    if (request != previous)
    {
        if (request)
            _InterlockedIncrement(&request->references);
        current = request;
        if (previous && !_InterlockedDecrement(&previous->references))
            delete previous;
    }
    return current;
}
}   // namespace f4m_1411d0010

// @f4 0x1411d00a0
namespace f4m_1411d00a0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_1411d0010(void*);

void FUN_1411d00a0(Object* apArg1)
{
    FUN_1411d0010(&apArg1->md0);
}
}   // namespace f4m_1411d00a0

// @f4 0x1411d00b0
namespace f4m_1411d00b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_1411d0010(void*);

void FUN_1411d00b0(Object* apArg1)
{
    FUN_1411d0010(&apArg1->m98);
}
}   // namespace f4m_1411d00b0

// @f4 0x1411d00c0
namespace f4m_1411d00c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_1411d0010(void*);

void FUN_1411d00c0(Object* apArg1)
{
    FUN_1411d0010(&apArg1->m78);
}
}   // namespace f4m_1411d00c0

// @f4 0x1411d00d0
namespace f4m_1411d00d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_1411d0010(void*);

void FUN_1411d00d0(Object* apArg1)
{
    FUN_1411d0010(&apArg1->m40);
}
}   // namespace f4m_1411d00d0

// @f4 0x1411d00e0
namespace f4m_1411d00e0 {
// Does nothing (an empty override or callback).
void FUN_1411d00e0()
{
}
}   // namespace f4m_1411d00e0

// @f4 0x1411d00f0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411d00f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1411d00f0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411d00f0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411d0110
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411d0110 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1411d0110(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411d0110
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411d0130
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411d0130 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1411d0130(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411d0130
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411d0150
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411d0150 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1411d0150(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411d0150
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411d0170
namespace f4m_1411d0170 {
// An object owned through a pointer and destroyed through its virtual destructor.
class OwnedObject
{
public:
    virtual ~OwnedObject();
};

// src: reasoned name (deletes the object it is given through its virtual destructor)
void DeleteOwnedObject(void* owner, OwnedObject* object)
{
    delete object;
}
}   // namespace f4m_1411d0170

// @f4 0x1411d0190
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411d0190 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1411d0190(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411d0190
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411d01b0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411d01b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1411d01b0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411d01b0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411d01d0
namespace f4m_1411d01d0 {
// Does nothing (an empty override or callback).
void FUN_1411d01d0()
{
}
}   // namespace f4m_1411d01d0

// @f4 0x1411d01e0
namespace f4m_1411d01e0 {
extern "C" float DAT_142c4b1f4;
extern "C" float DAT_145ac7a08;

struct TargetStruct
{
    float val0;
    float val4;
};

extern "C" float FUN_1411d01e0(TargetStruct* self)
{
    float threshold = DAT_142c4b1f4;
    float v1 = self->val4;

    if (v1 > threshold)
    {
        float v0 = self->val0;
        float v_const = DAT_145ac7a08;
        return (v_const - v0) / v1;
    }

    return 0.0f;
}
}   // namespace f4m_1411d01e0

// @f4 0x1411d0210
namespace f4m_1411d0210 {
// Per-thread context whose name table lives at +0x138.
struct ThreadContext1411d0210 {
    uint8_t unknown000[0x138];
    void* nameTable;
};

extern __declspec(thread) ThreadContext1411d0210* DAT_146a8c8f0; // current thread's context

int FUN_1410c4040(const char* name, void* table, int length);
void FUN_1410c7c40(ThreadContext1411d0210* context, int index);
void FUN_1410c7fd0(ThreadContext1411d0210* context, bool flag);
void FUN_1410c7be0(ThreadContext1411d0210* context);

// Looks up the name (skipping its one-character prefix) in the current context's table and selects it; an unknown
// name falls back to the default entry.
void FUN_1411d0210(const char* prefixedName)
{
    void* table = DAT_146a8c8f0->nameTable;
    int index = FUN_1410c4040(prefixedName + 1, table, -1);
    if (index != -1) {
        FUN_1410c7c40(DAT_146a8c8f0, index);
        return;
    }
    FUN_1410c7fd0(DAT_146a8c8f0, true);
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411d0210

// @f4 0x1411d0270
namespace f4m_1411d0270 {
struct BehaviorThreadContext_1411d0270 {
    char pad000[0x138];
    void* data;                 // 0x138
};

struct Node_1411d0270 {
    uint32_t pad00;
    uint32_t key[1];            // 0x04
    uint32_t index;             // 0x08

    void FUN_1411d0270();
};

extern __declspec(thread) BehaviorThreadContext_1411d0270* DAT_146a8c8f0;

uint32_t FUN_1410c3970(void* key, void* data, uint32_t index);
void FUN_1410c7c40(void* context, uint32_t index);
void FUN_1410c7fd0(void* context, bool failed);
void FUN_1410c7be0(void* context);

void Node_1411d0270::FUN_1411d0270()
{
    uint32_t i = index;
    void* data = DAT_146a8c8f0->data;
    index = FUN_1410c3970(key, data, i);
    if (index != 0xffffffff) {
        FUN_1410c7c40(DAT_146a8c8f0, index);
        return;
    }
    FUN_1410c7fd0(DAT_146a8c8f0, true);
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411d0270

// @f4 0x1411d0390
namespace f4m_1411d0390 {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t DAT_146a8c8f0;
void FUN_1410c7be0(int64_t a1);
void FUN_1410c7c40(int64_t a1,uint32_t a2);

void FUN_1411d0390(int64_t a1,int64_t a2)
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
}   // namespace f4m_1411d0390

// @f4 0x1411d0430
namespace f4m_1411d0430 {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t DAT_146a8c8f0;
void FUN_1410c7be0(int64_t a1);
void FUN_1410c7c40(int64_t a1,uint32_t a2);

void FUN_1411d0430(int64_t a1,int64_t a2)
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
  if (c3 == '\0') {
    FUN_1410c7c40(a2,0);
    return;
  }
  if (*(char *)(a1 + 0x30) != '\0') {
    *(uint32_t *)(a2 + 0x148) = 1;
  }
  FUN_1410c7be0(a2);
  return;
}
}   // namespace f4m_1411d0430

// @f4 0x1411d04d0
namespace f4m_1411d04d0 {
struct Info_1411d04d0 {
    uint8_t unk00[0x18];        
    uint32_t size;              
};

struct Buffer_1411d04d0 {
    uint8_t* data;              
    uint8_t unk08[4];           
    uint32_t size;              
};

struct Element_1411d04d0 {
    float unk00;                
    float unk04;                
    float unk08;                
    float unk0c;                
    float unk10;                
    float unk14;                
    float unk18;                
    float unk1c;                
    uint16_t unk20;             
    uint8_t unk22;              
};

struct Location_1411d04d0 {
    Buffer_1411d04d0* buffer;   
    uint32_t offset;            
};

Info_1411d04d0* FUN_1411d50b0(void* context, Buffer_1411d04d0* buffer);
void FUN_14086c050(Buffer_1411d04d0* buffer, uint32_t size);
void FUN_1411cabd0(Element_1411d04d0* element);
void FUN_1411d0cb0(void* context, Buffer_1411d04d0* buffer, Location_1411d04d0 location);

void FUN_1411d04d0(void* context, Buffer_1411d04d0* buffer)
{
    Info_1411d04d0* info = FUN_1411d50b0(context, buffer);
    uint32_t alignedSize = (info->size + 3) & ~3u;
    uint32_t increment = (alignedSize + 0x28) & ~3u;
    uint32_t newSize = buffer->size + increment;
    FUN_14086c050(buffer, newSize);

    uint32_t oldSize = buffer->size;
    buffer->size = newSize;

    Location_1411d04d0 location;
    location.buffer = buffer;
    location.offset = oldSize;

    Element_1411d04d0* element = reinterpret_cast<Element_1411d04d0*>(buffer->data + oldSize);
    if (element != 0)
    {
        FUN_1411cabd0(element);
        element->unk10 = -3.4028234663852886e+38f;
        element->unk14 = -3.4028234663852886e+38f;
        (&element->unk00)[0] = 0.0f;
        element->unk04 = 0.0f;
        element->unk18 = -3.4028234663852886e+38f;
        element->unk08 = 0.0f;
        element->unk0c = 0.0f;
        element->unk1c = -3.4028234663852886e+38f;
        element->unk20 = 0;
        element->unk22 = 0;
    }

    FUN_1411d0cb0(context, buffer, location);
}
}   // namespace f4m_1411d04d0

// @f4 0x1411d0600
namespace f4m_1411d0600 {
// FUN_1411d0600 -- CombatBehaviorTreeNodeObject1<CombatBehaviorWaitBehindCover,
// CombatBehaviorExpression<CombatBehaviorFunc1<float(SettingT<GameSettingCollection>*)>>>,
// virtual function slot 2.  src: RTTI (owner in the symbol registry).
//
// Grows a per-frame node buffer by one 0x20-byte entry and fills the new entry:
// the wait time comes from the node's behaviour callback, the remaining fields
// are zeroed or defaulted.  The final call consumes the completed buffer.

extern "C" {
    void FUN_14086c050(void* buffer, uint32_t required);
    void FUN_1411c9aa0(void* item);
    void FUN_1411c19a0(void* item);
    extern float DAT_145ac7a08;
}

// The 0x20-byte record appended to the buffer.
struct WaitBehindCoverNode {
    char       reserved[8];   // +0x00
    uint64_t   endTime;       // +0x08
    uint64_t   startTime;     // +0x10
    float      waitTime;      // +0x18
    float      speed;         // +0x1c
};

// The growable node buffer passed in as the second argument.
struct NodeBuffer {
    char*      data;          // +0x00
    char       reserved8[4];  // +0x08 (capacity, managed by the grow helper)
    uint32_t   used;          // +0x0c  byte offset of the next free slot
    char       reserved10[0x110];
    uint32_t   tailOffset;    // +0x120
};

// The behaviour node.  At +0x28 it holds the evaluation callback and at +0x30
// the setting object that is passed to it.
struct BehaviorNode {
    char       reserved[0x28];
    float      (*evaluate)(void* setting);  // +0x28
    void*      setting;                     // +0x30
};

void FUN_1411d0600(BehaviorNode* self, NodeBuffer* buffer)
{
    const uint32_t newUsed = buffer->used + 0x20;
    FUN_14086c050(buffer, newUsed);

    const uint32_t oldUsed = buffer->used;
    buffer->used = newUsed;

    char* const slot = buffer->data + oldUsed;
    if (slot != 0) {
        const float value = self->evaluate(self->setting);

        FUN_1411c9aa0(slot + 1);

        WaitBehindCoverNode* node = reinterpret_cast<WaitBehindCoverNode*>(slot);
        node->endTime = 0;
        node->startTime = 0;
        const float defaultWait = DAT_145ac7a08;
        node->speed = value;
        node->waitTime = defaultWait;
    }

    FUN_1411c19a0(buffer->data + buffer->tailOffset);
}
}   // namespace f4m_1411d0600

// @f4 0x1411d0690
namespace f4m_1411d0690 {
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
class RandomChoiceChildSelector {
public:
    // RandomChoiceChildSelector::SelectChild(CombatBehaviorTreeNode*,uint)  // src: modding community (Buffout 4 PDB)
    uint32_t FUN_1410c4040(CombatBehaviorTreeNode* node, uint32_t previous);
    uint32_t SelectChild(CombatBehaviorTreeNode* node, uint32_t previous) { return FUN_1410c4040(node, previous); }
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
void CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<RandomChoiceChildSelector>>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorChildSelector<RandomChoiceChildSelector>))) CombatBehaviorChildSelector<RandomChoiceChildSelector>;
    thread->GetObject<CombatBehaviorChildSelector<RandomChoiceChildSelector>>()->Enter();
}
}   // namespace f4m_1411d0690

// @f4 0x1411d0720
namespace f4m_1411d0720 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_1411d0270(void* self);

struct Cls_1411d0720 {
    uint8_t* data;
    uint8_t unk08[0x4];
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void FUN_1411d0720(Cls_1411d0720* self, Cls_1411d0720* self2)
{
    uint32_t newSize = self2->size + 0xC;
    FUN_14086c050(self2, newSize);
    uint32_t oldSize = self2->size;
    self2->size = newSize;
    uint8_t* p = self2->data + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 4) = 0;
        *reinterpret_cast<uint32_t*>(p + 8) = 0xFFFFFFFF;
    }
    FUN_1411d0270(self2->data + self2->unk120);
}
}   // namespace f4m_1411d0720

// @f4 0x1411d0770
namespace f4m_1411d0770 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_1411c9a20(void* self);
extern "C" void FUN_1411c99a0(void* self);
extern "C" void FUN_1411c0b20(void* self);

struct Container_1411d0770 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void FUN_1411d0770(Container_1411d0770* self, Container_1411d0770* other)
{
    uint32_t newSize = other->size + 0x20;
    FUN_14086c050(other, newSize);
    uint32_t oldSize = other->size;
    other->size = newSize;
    uint8_t* p = other->data + oldSize;
    if (p != nullptr) {
        FUN_1411c9a20(p + 1);
        FUN_1411c99a0(p + 2);
        *reinterpret_cast<uint32_t*>(p + 4) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0xc) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xff7fffff;
        *reinterpret_cast<uint64_t*>(p + 0x18) = 0;
    }
    FUN_1411c0b20(other->data + other->unk120);
}
}   // namespace f4m_1411d0770

// @f4 0x1411d07f0
namespace f4m_1411d07f0 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_1411c9a20(void* self);
extern "C" void FUN_1411c99a0(void* self);
extern "C" void FUN_1411c1690(void* self);

struct Container_1411d0770 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void FUN_1411d07f0(Container_1411d0770* self, Container_1411d0770* other)
{
    uint32_t newSize = other->size + 0x20;
    FUN_14086c050(other, newSize);
    uint32_t oldSize = other->size;
    other->size = newSize;
    uint8_t* p = other->data + oldSize;
    if (p != nullptr) {
        FUN_1411c9a20(p + 1);
        FUN_1411c99a0(p + 2);
        *reinterpret_cast<uint32_t*>(p + 4) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0xc) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xff7fffff;
        *reinterpret_cast<uint64_t*>(p + 0x18) = 0;
    }
    FUN_1411c1690(other->data + other->unk120);
}
}   // namespace f4m_1411d07f0

// @f4 0x1411d0870
namespace f4m_1411d0870 {
void FUN_14086c050(void* object, int value);
void FUN_1411c25b0(void* pointer);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void FUN_1411d0870(void* context, Object* object)
{
    uint32_t nextOffset = object->unknown00c + 8;
    FUN_14086c050(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0xff7fffff;
        element->unknown004 = 0xff7fffff;
    }
    FUN_1411c25b0(object->base + object->unknown120);
}
}   // namespace f4m_1411d0870

// @f4 0x1411d08c0
namespace f4m_1411d08c0 {
// The node keeps a byte buffer, a byte count and an index of its active element.
struct BehaviorNode {
    uint8_t* base;
    uint8_t pad08[4];
    uint32_t count;
    uint8_t pad10[0x110];
    uint32_t active;
};

// One record in the node's buffer.
struct BehaviorRecord {
    uint64_t first;
    uint64_t second;
    uint32_t reserved;
    uint32_t minRadius;
    uint32_t maxRadius;
};

extern "C" void FUN_14086c050(void* node, uint32_t count);
extern "C" void FUN_1411bfb20(void* record);

void FUN_1411d08c0(void* context, BehaviorNode* node) {
    uint32_t newCount = node->count + 0x20;
    FUN_14086c050(node, newCount);
    uint32_t oldCount = node->count;
    node->count = newCount;
    uint8_t* fresh = node->base + oldCount;
    if (fresh) {
        BehaviorRecord* record = (BehaviorRecord*)fresh;
        record->minRadius = 0xff7fffff;
        record->maxRadius = 0xff7fffff;
        record->first = 0;
        record->second = 0;
    }
    FUN_1411bfb20((void*)(node->base + node->active));
}
}   // namespace f4m_1411d08c0

// @f4 0x1411d0920
namespace f4m_1411d0920 {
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

// class key unknown (no RTTI)
class CombatBehaviorChangeCoverStance {
public:
    // The data it keeps on the behavior stack (4 bytes).  src: reasoned
    struct Context {
    };

    // CombatBehaviorChangeCoverStance::Enter  // src: modding community (Buffout 4 PDB)
    void FUN_1411c2150();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverStance>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorChangeCoverStance::Context>();
    thread->GetObject<CombatBehaviorChangeCoverStance>()->FUN_1411c2150();
}
}   // namespace f4m_1411d0920

// @f4 0x1411d0960
namespace f4m_1411d0960 {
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
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// A behavior that advances from cover to cover.  src: RTTI (name); layout src: reasoned
class CombatBehaviorCoverAdvance {
public:
    CombatBehaviorCoverAdvance() : startTime(-FLT_MAX), endTime(-FLT_MAX), distance(-1.0f) {}

    // CombatBehaviorCoverAdvance::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1411bda40();
    void Enter() { FUN_1411bda40(); }

    CombatPointer first;
    CombatPointer second;
    CombatPointer third;
    CombatPointer fourth;
    CombatPointer fifth;
    float startTime;
    float endTime;
    float distance;
    uint8_t pad34[4];  // src: reasoned (not set by the constructor)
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
void CombatBehaviorTreeNodeObject<CombatBehaviorCoverAdvance>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorCoverAdvance))) CombatBehaviorCoverAdvance;
    thread->GetObject<CombatBehaviorCoverAdvance>()->Enter();
}
}   // namespace f4m_1411d0960

// @f4 0x1411d09d0
namespace f4m_1411d09d0 {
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
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// A behavior that flanks from cover.  src: RTTI (name); layout src: reasoned
class CombatBehaviorCoverFlank {
public:
    CombatBehaviorCoverFlank() : startTime(-FLT_MAX), endTime(-FLT_MAX), distance(-1.0f) {}

    // CombatBehaviorCoverFlank::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1411be240();
    void Enter() { FUN_1411be240(); }

    CombatPointer first;
    CombatPointer second;
    CombatPointer third;
    CombatPointer fourth;
    CombatPointer fifth;
    float startTime;
    float endTime;
    float distance;
    uint8_t pad34[4];  // src: reasoned (not set by the constructor)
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
void CombatBehaviorTreeNodeObject<CombatBehaviorCoverFlank>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorCoverFlank))) CombatBehaviorCoverFlank;
    thread->GetObject<CombatBehaviorCoverFlank>()->Enter();
}
}   // namespace f4m_1411d09d0

// @f4 0x1411d0a40
namespace f4m_1411d0a40 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_1411bf350(void* self);

struct FUN_141101fe0_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[0x22];
    uint32_t unk120;
};

extern "C" void FUN_1411d0a40(FUN_141101fe0_Struct* self, FUN_141101fe0_Struct* param_rdx)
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
    FUN_1411bf350(target);
}
}   // namespace f4m_1411d0a40

// @f4 0x1411d0aa0
namespace f4m_1411d0aa0 {
struct Actor;

struct CandidateState
{
    Actor* primary;
    Actor* alternate;
    float primaryScore;
    float alternateScore;

    CandidateState() throw()
    {
        primaryScore = -FLT_MAX;
        alternateScore = -FLT_MAX;
        memset(&primary, 0, sizeof(primary));
        memset(&alternate, 0, sizeof(alternate));
    }
};

struct BehaviorArena
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t usedSize;

    void FUN_14086c050(uint32_t requiredSize);

    void* Reserve(uint32_t size)
    {
        uint32_t newSize = usedSize + size;
        FUN_14086c050(newSize);
        uint32_t offset = usedSize;
        usedSize = newSize;
        return data + offset;
    }

    CandidateState* CurrentState() const
    {
        const size_t stateOffsetSlot = 0x120;
        const uint8_t* fields = reinterpret_cast<const uint8_t*>(this);
        return reinterpret_cast<CandidateState*>(data + *reinterpret_cast<const uint32_t*>(fields + stateOffsetSlot));
    }
};

void FUN_1411be920(CandidateState* state);

struct BehaviorNode
{
    void FUN_1411d0aa0(BehaviorArena* arena);
};

void BehaviorNode::FUN_1411d0aa0(BehaviorArena* arena)
{
    new (arena->Reserve(sizeof(CandidateState))) CandidateState;
    return FUN_1411be920(arena->CurrentState());
}
}   // namespace f4m_1411d0aa0

// @f4 0x1411d0b00
namespace f4m_1411d0b00 {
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
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// A behavior that finds cover.  src: RTTI (name); layout src: reasoned
class CombatBehaviorFindCover {
public:
    CombatBehaviorFindCover() : startTime(-FLT_MAX), endTime(-FLT_MAX), distance(-1.0f) {}

    // CombatBehaviorFindCover::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1411bc8a0();
    void Enter() { FUN_1411bc8a0(); }

    CombatPointer first;
    CombatPointer second;
    CombatPointer third;
    CombatPointer fourth;
    CombatPointer fifth;
    float startTime;
    float endTime;
    float distance;
    uint8_t pad34[4];  // src: reasoned (not set by the constructor)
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
void CombatBehaviorTreeNodeObject<CombatBehaviorFindCover>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorFindCover))) CombatBehaviorFindCover;
    thread->GetObject<CombatBehaviorFindCover>()->Enter();
}
}   // namespace f4m_1411d0b00

// @f4 0x1411d0b70
namespace f4m_1411d0b70 {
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
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// A behavior that runs its child and ignores its failure.  src: RTTI (name); layout src: reasoned
class CombatBehaviorIgnoreFailure {
public:
    // Starts the behavior.  src: reasoned
    void Enter()
    {
        DAT_146a8c8f0->FUN_1410c7c40(0);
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
void CombatBehaviorTreeNodeObject<CombatBehaviorIgnoreFailure>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorIgnoreFailure))) CombatBehaviorIgnoreFailure;
    thread->GetObject<CombatBehaviorIgnoreFailure>()->Enter();
}
}   // namespace f4m_1411d0b70

// @f4 0x1411d0bc0
namespace f4m_1411d0bc0 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_1410c3680(void* self);

struct FUN_1411d0bc0_Struct {
    uint8_t* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void FUN_1411d0bc0(FUN_1411d0bc0_Struct* self, FUN_1411d0bc0_Struct* other)
{
    uint32_t newSize = other->unk0c + 4;
    FUN_14086c050(other, newSize);
    uint32_t oldOffset = other->unk0c;
    other->unk0c = newSize;
    uint32_t* slot = reinterpret_cast<uint32_t*>(other->data + oldOffset);
    if (slot != nullptr) {
        *slot = 0;
    }
    void* target = other->data + other->unk120;
    FUN_1410c3680(target);
}
}   // namespace f4m_1411d0bc0

// @f4 0x1411d0cb0
namespace f4m_1411d0cb0 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        FUN_14086c050(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7c40(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    void* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The context CombatBehaviorContextCover behaviors run in.  src: RTTI
class CombatBehaviorContextCover {
public:
    // CombatBehaviorContextCover::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1411b9cb0();
    void Enter() { FUN_1411b9cb0(); }
    // CombatBehaviorContextCover::Update(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1411b9eb0();
    void Update() { FUN_1411b9eb0(); }
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCover>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextCover* context = object.Get<CombatBehaviorContextCover>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->FUN_1410c7c40(0);
        }
    }
}
}   // namespace f4m_1411d0cb0

// @f4 0x1411d0d80
namespace f4m_1411d0d80 {
extern "C" void FUN_1409b3c40(void* out, void* key);
extern "C" void* FUN_1409b3c20(void* self);
extern "C" void FUN_1411c13b0(void* self, void* arg);
extern "C" void FUN_1409b3c70(void* self);

extern "C" void FUN_1411d0d80(void* self, void* arg)
{
    void* key = *reinterpret_cast<void**>(self);
    void* local;
    FUN_1409b3c40(&local, key);
    void* obj = FUN_1409b3c20(self);
    FUN_1411c13b0(obj, arg);
    FUN_1409b3c70(&local);
}
}   // namespace f4m_1411d0d80

// @f4 0x1411d0dd0
namespace f4m_1411d0dd0 {
extern "C" void FUN_1409b3c40(void* out, void* key);
extern "C" void* FUN_1409b3c20(void* self);
extern "C" void FUN_1411c1290(void* self, void* arg);
extern "C" void FUN_1409b3c70(void* self);

extern "C" void FUN_1411d0dd0(void* self, void* arg)
{
    void* key = *reinterpret_cast<void**>(self);
    void* local;
    FUN_1409b3c40(&local, key);
    void* obj = FUN_1409b3c20(self);
    FUN_1411c1290(obj, arg);
    FUN_1409b3c70(&local);
}
}   // namespace f4m_1411d0dd0

// @f4 0x1411d0e20
namespace f4m_1411d0e20 {
extern "C" void FUN_1409b3c40(void* out, void* key);
extern "C" void* FUN_1409b3c20(void* self);
extern "C" void FUN_1411c1f20(void* self, void* arg);
extern "C" void FUN_1409b3c70(void* self);

extern "C" void FUN_1411d0e20(void* self, void* arg)
{
    void* key = *reinterpret_cast<void**>(self);
    void* local;
    FUN_1409b3c40(&local, key);
    void* obj = FUN_1409b3c20(self);
    FUN_1411c1f20(obj, arg);
    FUN_1409b3c70(&local);
}
}   // namespace f4m_1411d0e20

// @f4 0x1411d0e70
namespace f4m_1411d0e70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0x4];
    volatile int mc;
    uint8_t pad10[0x118];
    Object3* m128;
    int m130;
};

struct Object2
{
    void* m0;
    void* m8;
};

struct Object3
{
    void* m0;
    uint8_t pad8[0x8];
    int m10;
    uint8_t pad14[0x4];
    void* m18;
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18;
};

extern "C" void FUN_1411ba4e0(void*, void*);
extern "C" Object4* FUN_1411d50b0();
extern "C" void FUN_1411cbbf0(void*);

void FUN_1411d0e70(void* apArg1, Object* apArg2)
{
    auto t2 = apArg2->mc;
    int offset = t2 + -0x10;
    Object2* sub = (Object2*)((uint8_t*)apArg2->m0 + (int64_t)(uint32_t)offset);
    void* value2 = sub->m0;
    void* value3 = sub->m8;
    apArg2->mc = offset;

    void* value4 = &apArg2->m128->m18;
    if ((apArg2->m128->m10 & 0x80000000) != 0)
    {
        value4 = &apArg2->m128->m18;
    }
    else
    {
        value4 = *(void**)&apArg2->m128->m18;
    }

    FUN_1411ba4e0((uint8_t*)apArg2->m128->m0 + ((uint64_t)(uint32_t)(*(int*)((uint8_t*)value4 + (((uint64_t)(uint32_t)apArg2->m130) + ((uint64_t)(uint32_t)apArg2->m130)) * 8 + 0x8))), apArg2->m128);

    Object4* singleton = FUN_1411d50b0();
    int aligned = (singleton->m18 + 3) & 0xfffffffc;
    int size = aligned + 0x28;
    int current = apArg2->mc;
    FUN_1411cbbf0((uint8_t*)apArg2->m0 + (uint64_t)(uint32_t)(current - size));
    (&apArg2->mc)[0] -= (size + 3) & 0xfffffffc;
    apArg2->m128 = (Object3*)value2;
    *(void**)&apArg2->m130 = value3;
}
}   // namespace f4m_1411d0e70

// @f4 0x1411d0f20
namespace f4m_1411d0f20 {
// src: RTTI
// Virtual slot 3 of CombatBehaviorTreeNodeObjectBase (a CombatBehavior child selector):
// decrement the signed child counter held at +0xC of the node it is given by 4.
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void FUN_1411d0f20(void* node);
};

void CombatBehaviorTreeNodeObjectBase::FUN_1411d0f20(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace f4m_1411d0f20

// @f4 0x1411d0f30
namespace f4m_1411d0f30 {
// The node stack a combat behavior tree pops from: a base pointer and a byte offset.
struct CombatBehaviorNodeStack {
    void* base;        // 0x00
    uint32_t unk08;    // 0x08
    uint32_t unk0C;    // 0x0c
};

class RandomChanceChildSelector;
template <class T> class CombatBehaviorFallbackSelector;

template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void FUN_1411d0f30(CombatBehaviorNodeStack* stack);
};

// src: RTTI (virtual slot 3). Drops this node's bytes from the stack's byte offset.
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>::FUN_1411d0f30(CombatBehaviorNodeStack* stack)
{
    stack->unk0C -= 12;
}
}   // namespace f4m_1411d0f30
