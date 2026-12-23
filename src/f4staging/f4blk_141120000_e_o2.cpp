// src/f4staging/f4blk_141120000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14112e000
namespace f4m_14112e000 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void FUN_14112de40(void*);

void FUN_14112e000(Object* apArg1)
{
    FUN_14112de40(&apArg1->m80);
}
}   // namespace f4m_14112e000

// @f4 0x14112e010
namespace f4m_14112e010 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_14112ded0(void*);

void FUN_14112e010(Object* apArg1)
{
    FUN_14112ded0(&apArg1->m40);
}
}   // namespace f4m_14112e010

// @f4 0x14112e020
namespace f4m_14112e020 {
// Does nothing (an empty override or callback).
void FUN_14112e020()
{
}
}   // namespace f4m_14112e020

// @f4 0x14112e030
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14112e030 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14112e030(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14112e030
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e050
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14112e050 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14112e050(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14112e050
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e070
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14112e070 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14112e070(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14112e070
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e090
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14112e090 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14112e090(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14112e090
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e0b0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14112e0b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14112e0b0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14112e0b0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e0d0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14112e0d0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14112e0d0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14112e0d0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e0f0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14112e0f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14112e0f0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14112e0f0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e110
namespace f4m_14112e110 {
struct FactoryContext;

struct FactoryProduct
{
    virtual ~FactoryProduct();
};

void FUN_14112e110(FactoryContext* context, FactoryProduct* object)
{
    delete object;
}
}   // namespace f4m_14112e110

// @f4 0x14112e130
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14112e130 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14112e130(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14112e130
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e150
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14112e150 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14112e150(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14112e150
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e170
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14112e170 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14112e170(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14112e170
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e190
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14112e190 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14112e190(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14112e190
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e1b0
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_14112e1b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_14112e1b0(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_14112e1b0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x14112e1d0
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_14112e1d0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_14112e1d0(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_14112e1d0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x14112e1f0
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_14112e1f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_14112e1f0(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_14112e1f0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x14112e210
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14112e210 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14112e210(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14112e210
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e230
namespace f4m_14112e230 {
// Does nothing (an empty override or callback).
void FUN_14112e230()
{
}
}   // namespace f4m_14112e230

// @f4 0x14112e240
namespace f4m_14112e240 {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t DAT_146a8c8f0;
void FUN_1410c7be0(int64_t a1);
void FUN_1410c7c40(int64_t a1,uint32_t a2);

void FUN_14112e240(int64_t a1,int64_t a2)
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
}   // namespace f4m_14112e240

// @f4 0x14112e3a0
namespace f4m_14112e3a0 {
struct Object_14112e3a0;
struct Object2_14112e3a0;

struct Object_14112e3a0
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
    uint8_t pad10[0x110];
    int m120; // +0x120
};

struct Object2_14112e3a0
{
    uint8_t pad0[0x28];
    float m28; // +0x28
};

void* FUN_14086c050(Object_14112e3a0*, int);
void FUN_14116cd80(void*);
void* FUN_14116cf30(void*, float, float, int);

void FUN_14112e3a0(Object2_14112e3a0* apArg1, Object_14112e3a0* apArg2)
{
    int value = apArg2->mc + 0x10;
    FUN_14086c050(apArg2, apArg2->mc + 0x10);
    int value3 = apArg2->mc;
    apArg2->mc = value;
    if (((uint8_t*)apArg2->m0 + ((unsigned __int64)(unsigned int)value3)) != 0)
    {
        FUN_14116cf30((uint8_t*)apArg2->m0 + ((unsigned __int64)(unsigned int)value3), apArg1->m28, 3.402823466e+38f, 0);
    }
    FUN_14116cd80((uint8_t*)apArg2->m0 + ((unsigned __int64)(unsigned int)apArg2->m120));
}
}   // namespace f4m_14112e3a0

// @f4 0x14112e410
namespace f4m_14112e410 {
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
class CombatBehaviorChase {
public:
    // The data it keeps on the behavior stack (32 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value00 = 0;
            value08 = 0;
            value10 = 0;
            value18 = 0;
        }

        uint64_t value00;
        uint64_t value08;
        uint64_t value10;
        uint64_t value18;
    };

    // CombatBehaviorChase::Enter  // src: modding community (Buffout 4 PDB)
    void FUN_141118280();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorChase>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorChase::Context>();
    thread->GetObject<CombatBehaviorChase>()->FUN_141118280();
}
}   // namespace f4m_14112e410

// @f4 0x14112e470
namespace f4m_14112e470 {
// The behavior object stored in the frame (CombatBehaviorDistract): state, then two timers.
struct Behavior14112e470 {
    Behavior14112e470()
    {
        startTime = -3.402823466e+38f;
        endTime = -3.402823466e+38f;
        target = NULL;
        state = 0;
        data = 0;
    }

    void* target;      // 00
    uint64_t state;    // 08
    uint64_t data;     // 10
    float startTime;   // 18
    float endTime;     // 1C
};

// A combat behavior thread: its object stack, top and current frame.
struct BehaviorThread14112e470 {
    char* stack;           // 000
    char pad008[4];
    uint32_t top;          // 00C
    char pad010[0x110];
    uint32_t frameOffset;  // 120
};
// Make sure the stack holds `size` bytes.
void FUN_14086c050(BehaviorThread14112e470* thread, uint32_t size);
// Run the behavior in the current frame.
void FUN_141119800(void* behavior);

// Stand-in for CombatBehaviorTreeNodeObject<CombatBehaviorDistract>.
struct BehaviorNode14112e470 {
    void FUN_14112e470(BehaviorThread14112e470* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObject<CombatBehaviorDistract>, virtual function slot 2: push a new
// CombatBehaviorDistract frame and run the current frame's behavior.
void BehaviorNode14112e470::FUN_14112e470(BehaviorThread14112e470* thread)
{
    uint32_t newTop = thread->top + sizeof(Behavior14112e470);
    FUN_14086c050(thread, newTop);
    uint32_t oldTop = thread->top;
    thread->top = newTop;
    new (thread->stack + oldTop) Behavior14112e470;
    FUN_141119800(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14112e470

// @f4 0x14112e4d0
namespace f4m_14112e4d0 {
// Grows the array's byte size.  src: reasoned name
extern "C" void FUN_14086c050(void* aArray, unsigned int aNewSize);

// Handles the element stored at the fixed offset.  src: reasoned name
extern "C" void FUN_141117850(void* aElement);

// The growable array: data pointer, byte size and a second offset.
// src: reasoned name
struct GrowableArray
{
    void* m_pData;              // +0x000
    char pad8[0x04];
    unsigned int m_uiSize;      // +0x00C
    char pad10[0x110];
    unsigned int m_uiField120;  // +0x120
};

// Appends a zeroed 0x20-byte element and hands the fixed one to the handler.
// src: reasoned name
void FUN_14112e4d0(void* aUnused, GrowableArray* array)
{
    unsigned int oldSize = array->m_uiSize;
    unsigned int newSize = oldSize + 0x20;
    FUN_14086c050(array, newSize);

    unsigned int offset = array->m_uiSize;
    array->m_uiSize = newSize;

    void* slot = (char*)array->m_pData + offset;
    if (slot)
    {
        ((void**)slot)[0] = NULL;
        ((void**)slot)[1] = NULL;
        ((void**)slot)[2] = NULL;
        ((void**)slot)[3] = NULL;
    }

    return FUN_141117850((char*)array->m_pData + array->m_uiField120);
}
}   // namespace f4m_14112e4d0

// @f4 0x14112e530
namespace f4m_14112e530 {
void FUN_14086c050(void* object, int value);
void FUN_141119290(void* pointer);

struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void FUN_14112e530(void* context, Object* object)
{
    uint32_t nextOffset = object->unknown00c + 0x10;
    FUN_14086c050(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0;
        element->unknown008 = 0;
    }
    FUN_141119290(object->base + object->unknown120);
}
}   // namespace f4m_14112e530

// @f4 0x14112e580
namespace f4m_14112e580 {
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
class CombatBehaviorStalk {
public:
    // The data it keeps on the behavior stack (24 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value08 = -3.402823466e+38f;
            value0C = -3.402823466e+38f;
            value00 = 0;
            value10 = 0;
        }

        uint64_t value00;
        float value08;
        float value0C;
        uint64_t value10;
    };

    // CombatBehaviorStalk::Enter  // src: modding community (Buffout 4 PDB)
    void FUN_141118c10();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorStalk>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorStalk::Context>();
    thread->GetObject<CombatBehaviorStalk>()->FUN_141118c10();
}
}   // namespace f4m_14112e580

// @f4 0x14112e5e0
namespace f4m_14112e5e0 {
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

// The context CombatBehaviorContextFlankingMovement behaviors run in.  src: RTTI
class CombatBehaviorContextFlankingMovement {
public:
    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // Nothing to do here for this context.  src: reasoned
    void Update() {}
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlankingMovement>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextFlankingMovement* context = object.Get<CombatBehaviorContextFlankingMovement>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->FUN_1410c7c40(0);
        }
    }
}
}   // namespace f4m_14112e5e0

// @f4 0x14112e670
namespace f4m_14112e670 {
struct CombatBehaviorThread
{
    char* pStack;
    uint32_t unk08;
    uint32_t uiStackSize;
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
    uint64_t first128;
    uint64_t second130;
};

struct StackEntry_14112e670
{
    uint64_t first;
    uint64_t second;
};

struct SingletonArray_1411367e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    unsigned int uiCount;
};

extern "C" SingletonArray_1411367e0* FUN_1411367e0() throw();
extern "C" void FUN_1411259c0(void*) throw();

class CombatBehaviorContextFlankingMovement;
template <class T>
class CombatBehaviorTreeCreateContextNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x14112e670
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlankingMovement>::Exit(CombatBehaviorThread* apThread) const
{
    uint32_t old = apThread->uiStackSize;
    const StackEntry_14112e670* pOld = (const StackEntry_14112e670*)(apThread->pStack + (old - 16));
    uint64_t first = pOld->first;
    uint64_t second = pOld->second;
    apThread->uiStackSize = old - 16;

    SingletonArray_1411367e0* pSingleton = FUN_1411367e0();
    uint32_t size = 8 + ((pSingleton->uiCount + 3) & 0xfffffffcu);
    FUN_1411259c0(apThread->pStack + (apThread->uiStackSize - size));
    apThread->uiStackSize -= (size + 3) & 0xfffffffcu;
    uint64_t& rFirst = apThread->first128;
    uint64_t& rSecond = apThread->second130;
    rFirst = first;
    rSecond = second;
}
}   // namespace f4m_14112e670

// @f4 0x14112e6f0
namespace f4m_14112e6f0 {
// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct DestroyStack32 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

void FUN_141125950(void* element);   // destroys a 32-byte element

// src: RTTI (vtable slot 3); the function's name is not known. Pops the stack's last 32-byte element: destroys it
// and shrinks the size.
void FUN_14112e6f0(void* owner, DestroyStack32* stack)
{
    FUN_141125950(stack->data + static_cast<uint32_t>(stack->size - 0x20));
    stack->size -= 0x20;
}
}   // namespace f4m_14112e6f0

// @f4 0x14112e720
namespace f4m_14112e720 {
extern void FUN_14111f2c0(void* value);

void FUN_14112e720(void*, void* value)
{
    FUN_14111f2c0(value);
}
}   // namespace f4m_14112e720

// @f4 0x14112e730
namespace f4m_14112e730 {
// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct DestroyStack32 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

void FUN_141125a90(void* element);   // destroys a 32-byte element

// src: RTTI (vtable slot 3); the function's name is not known. Pops the stack's last 32-byte element: destroys it
// and shrinks the size.
void FUN_14112e730(void* owner, DestroyStack32* stack)
{
    FUN_141125a90(stack->data + static_cast<uint32_t>(stack->size - 0x20));
    stack->size -= 0x20;
}
}   // namespace f4m_14112e730

// @f4 0x14112e760
namespace f4m_14112e760 {
// src: RTTI (?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFlankDistant)
// Virtual function slot 3: release the two refcounted pointers of the last
// sixteen-byte element of a byte buffer and drop that element.

struct RefObject {
    virtual void slot0();
    virtual void Release();  // vtable slot 1
    long refCount;           // +0x8
    void DecRef() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            Release();
    }
};

struct ObjectList {
    uint8_t* data;      // +0x0
    uint32_t capacity;  // +0x8
    uint32_t byteSize;  // +0xc
};

void FUN_14112e760(void*, ObjectList* list) {
    RefObject** slot = reinterpret_cast<RefObject**>(list->data + (list->byteSize - 16));
    RefObject* second = slot[1];
    if (second)
        second->DecRef();
    RefObject* first = slot[0];
    if (first)
        first->DecRef();
    list->byteSize -= 16;
}
}   // namespace f4m_14112e760

// @f4 0x14112e7c0
namespace f4m_14112e7c0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct RefObj_14112e7c0
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

struct Entry_14112e7c0
{
    RefObj_14112e7c0* first;        // 0x00
    void* pad08;
    RefObj_14112e7c0* second;       // 0x10
};

struct Stack_14112e7c0
{
    Entry_14112e7c0* data;      // 0x00
    char pad08[4];
    uint32_t count;             // 0x0c
};

static inline void Release_14112e7c0(RefObj_14112e7c0* p)
{
    if (p && AtomicDecrement(&p->refCount) == 0)
        p->DeleteThis();
}

struct Node_14112e7c0
{
    void FUN_14112e7c0(Stack_14112e7c0* stack);
};

void Node_14112e7c0::FUN_14112e7c0(Stack_14112e7c0* stack)
{
    Entry_14112e7c0* entry = (Entry_14112e7c0*)((char*)stack->data + (stack->count - 0x18));
    Release_14112e7c0(entry->second);
    Release_14112e7c0(entry->first);
    stack->count -= 0x18;
}
}   // namespace f4m_14112e7c0

// @f4 0x14112e820
namespace f4m_14112e820 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    // Drops one reference; the last one deletes the object.  src: modding community (Buffout 4 PDB)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
};

// A combat behavior object: plain data, then one counted reference.  src: RTTI (name); layout src: reasoned (0x10
// bytes, the reference at +8)
class CombatBehaviorWatchTarget {
public:
    uint64_t data;
    NiPointer<NiRefObject> target;
};

// The part of a behavior tree node that keeps its behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the node: destroys its behavior object on top of the thread's stack.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorWatchTarget>::Exit(CombatBehaviorThread* thread)
{
    CombatBehaviorStack& stack = thread->stack;
    reinterpret_cast<CombatBehaviorWatchTarget*>(stack.buffer + (stack.size - static_cast<uint32_t>(sizeof(CombatBehaviorWatchTarget))))->~CombatBehaviorWatchTarget();
    stack.size -= sizeof(CombatBehaviorWatchTarget);
}
}   // namespace f4m_14112e820

// @f4 0x14112e860
namespace f4m_14112e860 {
struct ReadRecord
{
    uint32_t type;
    uint32_t size;
    uint32_t offset;
    uint32_t flags;
};

struct ReadRecordStack
{
    uint32_t capacityAndMode;
    union
    {
        ReadRecord* heap;
        ReadRecord local[16];
    };
    uint32_t size;

    const ReadRecord& Back() const
    {
        const uint32_t index = size - 1;
        const ReadRecord* records = (capacityAndMode & 0x80000000) ? local : heap;
        return records[index];
    }
};

struct LoadContext
{
    const uint8_t* data;
    size_t dataSize;
    ReadRecordStack records;
};

extern __declspec(thread) LoadContext* DAT_146a8c8f0;
void FUN_1410c7be0(LoadContext* context);
void FUN_1410c7e40(LoadContext* context);
void FUN_1410c7fd0(LoadContext* context, bool closing);

void FUN_14112e860(const uint8_t* record)
{
    LoadContext* context = DAT_146a8c8f0;
    if (context->data + context->records.Back().offset == record)
    {
        FUN_1410c7fd0(context, true);
        return FUN_1410c7be0(context);
    }
    return FUN_1410c7e40(context);
}
}   // namespace f4m_14112e860

// @f4 0x14112e8d0
namespace f4m_14112e8d0 {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FUN_140885ea0(Entry* entry, void* key);

Entry* FUN_14112e8d0(EntryArray* array, void* key)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FUN_140885ea0(entries[i], key)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace f4m_14112e8d0

// @f4 0x14112e950
namespace f4m_14112e950 {
struct MainObject;

struct VTableObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual bool unknown050(MainObject* mainObject);
};

struct Field3bObject
{
    uint8_t unknown000[0x3b];
    uint8_t unknown03b;
    uint8_t unknown03c[0x4];
    float unknown040;
};

struct Object200
{
    uint8_t unknown000[0x170];
    Field3bObject* unknown170;
};

struct MainObject
{
    uint8_t unknown000[0x170];
    VTableObject* unknown170;
    uint8_t unknown178[0x50];
    uint32_t unknown1c8;
    uint8_t unknown1cc[0x34];
    Object200* unknown200;

    void FUN_14112e950();
};

void MainObject::FUN_14112e950()
{
    if (!unknown170->unknown050(this))
        unknown1c8 = 2;
    Field3bObject* field = unknown200->unknown170;
    field->unknown03b &= 0xfc;
    field->unknown040 = 3.402823466e+38f;
}
}   // namespace f4m_14112e950

// @f4 0x14112e9a0
namespace f4m_14112e9a0 {
struct MainObject;

struct VTableObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual bool unknown050(MainObject* mainObject);
};

struct Field3bObject
{
    uint8_t unknown000[0x3b];
    uint8_t unknown03b;
    uint8_t unknown03c[0x4];
    float unknown040;
};

struct Object200
{
    uint8_t unknown000[0x170];
    Field3bObject* unknown170;
};

struct MainObject
{
    uint8_t unknown000[0x170];
    VTableObject* unknown170;
    uint8_t unknown178[0x50];
    uint32_t unknown1c8;
    uint8_t unknown1cc[0x34];
    Object200* unknown200;

    void FUN_14112e9a0();
};

void MainObject::FUN_14112e9a0()
{
    if (!unknown170->unknown050(this))
        unknown1c8 = 2;
    Field3bObject* field = unknown200->unknown170;
    field->unknown03b &= 0xfc;
    field->unknown040 = 3.402823466e+38f;
}
}   // namespace f4m_14112e9a0

// @f4 0x14112e9f0
namespace f4m_14112e9f0 {
class OuterObject;

class PolymorphicObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual bool unknown050(OuterObject* object);
};

struct StateObject
{
    uint8_t unknown000[0x3b];
    uint8_t unknown03b;
    uint8_t unknown03c[4];
    float unknown040;
};

struct MidObject
{
    uint8_t unknown000[0x170];
    StateObject* unknown170;
};

class OuterObject
{
public:
    void FUN_14112e9f0();

    uint8_t unknown000[0x170];
    PolymorphicObject* unknown170;
    uint8_t unknown178[0x50];
    int unknown1c8;
    uint8_t unknown1cc[0x3c];
    MidObject* unknown208;
};

void OuterObject::FUN_14112e9f0()
{
    if (!unknown170->unknown050(this))
        unknown1c8 = 2;
    StateObject* state = unknown208->unknown170;
    state->unknown03b &= 0xfc;
    state->unknown040 = 3.402823466e+38f;
}
}   // namespace f4m_14112e9f0

// @f4 0x14112ea40
namespace f4m_14112ea40 {
class OuterObject;

class PolymorphicObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual bool unknown050(OuterObject* object);
};

struct StateObject
{
    uint8_t unknown000[0x3b];
    uint8_t unknown03b;
    uint8_t unknown03c[4];
    float unknown040;
};

struct MidObject
{
    uint8_t unknown000[0x170];
    StateObject* unknown170;
};

class OuterObject
{
public:
    void FUN_14112ea40();

    uint8_t unknown000[0x170];
    PolymorphicObject* unknown170;
    uint8_t unknown178[0x50];
    int unknown1c8;
    uint8_t unknown1cc[0x3c];
    MidObject* unknown208;
};

void OuterObject::FUN_14112ea40()
{
    if (!unknown170->unknown050(this))
        unknown1c8 = 2;
    StateObject* state = unknown208->unknown170;
    state->unknown03b &= 0xfc;
    state->unknown040 = 3.402823466e+38f;
}
}   // namespace f4m_14112ea40

// @f4 0x14112ea90
namespace f4m_14112ea90 {
struct CombatPathObject;

// Abstract goal policy consulted by a combat path object.  src: reasoned name
struct PathGoalPolicy {
    virtual bool check0() = 0;
    virtual bool check1() = 0;
    virtual bool check2() = 0;
    virtual bool check3() = 0;
    virtual bool check4() = 0;
    virtual bool check5() = 0;
    virtual bool check6() = 0;
    virtual bool check7() = 0;
    virtual bool check8() = 0;
    virtual bool check9() = 0;
    virtual bool acceptPath(CombatPathObject* path) = 0;
};

// Stand-in layout for the combat path object.  src: reasoned name
struct CombatPathObject {
    int field00, field04, field08, field0c;
    int field10, field14, field18, field1c;
    int field20, field24, field28, field2c;
    int field30, field34, field38, field3c;
    int field40, field44, field48, field4c;
    int field50, field54, field58, field5c;
    int field60, field64, field68, field6c;
    int field70, field74, field78, field7c;
    int field80, field84, field88, field8c;
    int field90, field94, field98, field9c;
    int fielda0, fielda4, fielda8, fieldac;
    int fieldb0, fieldb4, fieldb8, fieldbc;
    int fieldc0, fieldc4, fieldc8, fieldcc;
    int fieldd0, fieldd4, fieldd8, fielddc;
    int fielde0, fielde4, fielde8, fieldec;
    int fieldf0, fieldf4, fieldf8, fieldfc;
    int field100, field104, field108, field10c;
    int field110, field114, field118, field11c;
    int field120, field124, field128, field12c;
    int field130, field134, field138, field13c;
    int field140, field144, field148, field14c;
    int field150, field154, field158, field15c;
    int field160, field164, field168, field16c;
    PathGoalPolicy* goalPolicy;
    int field178, field17c, field180, field184;
    int field188, field18c, field190, field194;
    int field198, field19c, field1a0, field1a4;
    int field1a8, field1ac, field1b0, field1b4;
    int field1b8, field1bc, field1c0, field1c4;
    int pathState;
};

// Ask the goal policy to advance the path; mark the path failed if it declines.  src: reasoned name
void advanceCombatPath(CombatPathObject* self) {
    if (!self->goalPolicy->acceptPath(self)) {
        self->pathState = 2;
    }
}
}   // namespace f4m_14112ea90

// @f4 0x14112eac0
namespace f4m_14112eac0 {
struct Handler
{
    virtual bool unk00();
    virtual bool unk08();
    virtual bool unk10();
    virtual bool unk18();
    virtual bool unk20();
    virtual bool unk28();
    virtual bool unk30();
    virtual bool unk38();
    virtual bool unk40();
    virtual bool unk48();
    virtual bool Check(void* owner);
};

struct State
{
    char unk00[0x170];
    Handler* handler;
    char unk178[0x50];
    int status;
};

void FUN_14112eac0(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace f4m_14112eac0

// @f4 0x14112eb10
namespace f4m_14112eb10 {
void FUN_1411edae0();

void FUN_14112eb10(void)
{
    FUN_1411edae0();
    return;
}
}   // namespace f4m_14112eb10

// @f4 0x14112eb20
namespace f4m_14112eb20 {
void FUN_1411edae0();

void FUN_14112eb20(void)
{
    FUN_1411edae0();
    return;
}
}   // namespace f4m_14112eb20

// @f4 0x14112eb30
namespace f4m_14112eb30 {
void FUN_1411edae0();

void FUN_14112eb30(void)
{
    FUN_1411edae0();
    return;
}
}   // namespace f4m_14112eb30

// @f4 0x14112eb40
namespace f4m_14112eb40 {
void* FUN_14112eb40(void* value)
{
    return value;
}
}   // namespace f4m_14112eb40

// @f4 0x14112eb50
namespace f4m_14112eb50 {
namespace BSCRC32 {
enum ForceCaseMode {};
}
namespace BSCRC32 { unsigned int GenerateCRC(unsigned int &, char const *__restrict, BSCRC32::ForceCaseMode, unsigned int); }
uint32_t FUN_14112eb50(uint8_t *self);

extern uint32_t DAT_145a5951c;
extern uint32_t DAT_145a59520;

inline bool bit_1(uint32_t f) { return (f >> 1) & 1; }

uint32_t FUN_14112eb50(uint8_t *self)
{
    uint32_t home_8;
    uint32_t home_10;
    uint32_t home_18;

    if ((!bit_1(*(uint32_t *)(self + 0x144))) || (((uint8_t)self[0x144] & 1) == 0)) {
        if ((!bit_1(*(uint32_t *)(self + 0x144))) || (((uint8_t)self[0x144] & 1) != 0)) {
            if ((DAT_145a59520 & 1) == 0) {
                DAT_145a59520 = DAT_145a59520 | 1;
                BSCRC32::GenerateCRC(*(unsigned int *)(&home_18), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
                DAT_145a5951c = home_18;
                return home_18;
            }
        }
        else if ((DAT_145a59520 & 1) == 0) {
            DAT_145a59520 = DAT_145a59520 | 1;
            BSCRC32::GenerateCRC(*(unsigned int *)(&home_10), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
            DAT_145a5951c = home_10;
            return home_10;
        }
    }
    else if ((DAT_145a59520 & 1) == 0) {
        DAT_145a59520 = DAT_145a59520 | 1;
        BSCRC32::GenerateCRC(*(unsigned int *)(&home_8), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
        DAT_145a5951c = home_8;
        return home_8;
    }
    return DAT_145a5951c;
}
}   // namespace f4m_14112eb50

// @f4 0x14112ec30
namespace f4m_14112ec30 {
// CombatPathingRequestStandard_14112ec30::GetBuilderType - class type of the path builder
// this request builds.
// src: PC_PDB_2019 0x14112ec30

// BSCRC32::GenerateCRC - CRC of a class name, written through the result pointer.
void FUN_141b10470(unsigned int* result, const char* name, int caseMode, int startValue);

extern const char DAT_142d090b8[];  // "CombatPathBuilderStandard"
extern unsigned int DAT_145a59514;  // CombatPathBuilderStandard::GetClassType's class type
extern unsigned int DAT_145a59518;  // and the guard of its one-time initialisation

template <class T>
struct CombatFlagsT  // src: PDB 1.10.155
{
    T Flags;
};

struct CombatPathingRequestStandard_14112ec30  // src: PDB 1.10.155
{
    virtual unsigned int GetBuilderType() const;

    char pad008[0x13c];
    CombatFlagsT<int> Flags;
};

// Every builder variant of the standard request is a CombatPathBuilderStandard,
// so each arm hands back its class type, initialised on first use.
unsigned int CombatPathingRequestStandard_14112ec30::GetBuilderType() const
{
    unsigned int uiNoneClassType;
    unsigned int uiLastClassType;
    unsigned int uiFirstClassType;

    if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) != 0)
    {
        if ((DAT_145a59518 & 1) == 0)
        {
            DAT_145a59518 |= 1;
            FUN_141b10470(&uiFirstClassType, DAT_142d090b8, 0, 0);
            DAT_145a59514 = uiFirstClassType;
            return uiFirstClassType;
        }
    }
    else if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) == 0)
    {
        if ((DAT_145a59518 & 1) == 0)
        {
            DAT_145a59518 |= 1;
            FUN_141b10470(&uiLastClassType, DAT_142d090b8, 0, 0);
            DAT_145a59514 = uiLastClassType;
            return uiLastClassType;
        }
    }
    else
    {
        if ((DAT_145a59518 & 1) == 0)
        {
            DAT_145a59518 |= 1;
            FUN_141b10470(&uiNoneClassType, DAT_142d090b8, 0, 0);
            DAT_145a59514 = uiNoneClassType;
            return uiNoneClassType;
        }
    }
    return DAT_145a59514;
}
}   // namespace f4m_14112ec30

// @f4 0x14112ed10
namespace f4m_14112ed10 {
namespace BSCRC32 {
enum ForceCaseMode {};
}
namespace BSCRC32 { unsigned int GenerateCRC(unsigned int &, char const *__restrict, BSCRC32::ForceCaseMode, unsigned int); }
uint32_t FUN_14112ed10(uint8_t *self);

extern uint32_t DAT_145a5951c;
extern uint32_t DAT_145a59520;

inline bool bit_1(uint32_t f) { return (f >> 1) & 1; }

uint32_t FUN_14112ed10(uint8_t *self)
{
    uint32_t home_8;
    uint32_t home_10;
    uint32_t home_18;

    if ((!bit_1(*(uint32_t *)(self + 0x144))) || (((uint8_t)self[0x144] & 1) == 0)) {
        if ((!bit_1(*(uint32_t *)(self + 0x144))) || (((uint8_t)self[0x144] & 1) != 0)) {
            if ((DAT_145a59520 & 1) == 0) {
                DAT_145a59520 = DAT_145a59520 | 1;
                BSCRC32::GenerateCRC(*(unsigned int *)(&home_18), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
                DAT_145a5951c = home_18;
                return home_18;
            }
        }
        else if ((DAT_145a59520 & 1) == 0) {
            DAT_145a59520 = DAT_145a59520 | 1;
            BSCRC32::GenerateCRC(*(unsigned int *)(&home_10), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
            DAT_145a5951c = home_10;
            return home_10;
        }
    }
    else if ((DAT_145a59520 & 1) == 0) {
        DAT_145a59520 = DAT_145a59520 | 1;
        BSCRC32::GenerateCRC(*(unsigned int *)(&home_8), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
        DAT_145a5951c = home_8;
        return home_8;
    }
    return DAT_145a5951c;
}
}   // namespace f4m_14112ed10

// @f4 0x14112ee20
namespace f4m_14112ee20 {
extern int DAT_145ad94b0;
extern unsigned char DAT_145ad94a8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec370();

void* FUN_14112ee20()
{
    if ((DAT_145ad94b0 & 1) == 0)
    {
        DAT_145ad94b0 = DAT_145ad94b0 | 1;
        FUN_141b41d40(DAT_145ad94a8, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bec370);
    }
    return DAT_145ad94a8;
}
}   // namespace f4m_14112ee20

// @f4 0x14112ee80
namespace f4m_14112ee80 {
extern int DAT_145ad9458;
extern unsigned char DAT_145ad9450[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec380();

void* FUN_14112ee80()
{
    if ((DAT_145ad9458 & 1) == 0)
    {
        DAT_145ad9458 = DAT_145ad9458 | 1;
        FUN_141b41d40(DAT_145ad9450, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec380);
    }
    return DAT_145ad9450;
}
}   // namespace f4m_14112ee80

// @f4 0x14112eee0
namespace f4m_14112eee0 {
extern int DAT_145ad9438;
extern unsigned char DAT_145ad9430[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec390();

void* FUN_14112eee0()
{
    if ((DAT_145ad9438 & 1) == 0)
    {
        DAT_145ad9438 = DAT_145ad9438 | 1;
        FUN_141b41d40(DAT_145ad9430, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec390);
    }
    return DAT_145ad9430;
}
}   // namespace f4m_14112eee0

// @f4 0x14112ef40
namespace f4m_14112ef40 {
extern int DAT_145ad9448;
extern unsigned char DAT_145ad9440[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec3a0();

void* FUN_14112ef40()
{
    if ((DAT_145ad9448 & 1) == 0)
    {
        DAT_145ad9448 = DAT_145ad9448 | 1;
        FUN_141b41d40(DAT_145ad9440, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec3a0);
    }
    return DAT_145ad9440;
}
}   // namespace f4m_14112ef40

// @f4 0x14112efa0
namespace f4m_14112efa0 {
extern int DAT_145ad9468;
extern unsigned char DAT_145ad9460[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec3b0();

void* FUN_14112efa0()
{
    if ((DAT_145ad9468 & 1) == 0)
    {
        DAT_145ad9468 = DAT_145ad9468 | 1;
        FUN_141b41d40(DAT_145ad9460, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec3b0);
    }
    return DAT_145ad9460;
}
}   // namespace f4m_14112efa0
