// src/f4staging/f4blk_1410d0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <float.h>
#include "TESForm.h"
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x1410d3250
namespace f4m_1410d3250 {
// FUN_1410d3250: creates a node with FUN_1410d3f50, names it "ConditionalNode - <name>", hands it the context, and
// returns the result that FUN_1410c95a0 fills from the name and the context. The node, its creator, the context and
// the result are private stand-ins in own words; BSFixedString's constructor and destructor and FormatTextBuffer are
// bound by name; the format text is a shared global.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    void FUN_141b41fc0(const BSFixedString& other);   // assignment

    uint8_t unknown000[0x8];
};

struct Node
{
    uint8_t unknown000[0x8];
    BSFixedString name;
};

class Result;
class Creator;
class Context;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char DAT_142d0ca68[];   // "ConditionalNode - %s"
Node* FUN_1410d3f50(Creator* creator, int unknown);
void FUN_1410cb9e0(Node* node, Context* context);
void FUN_1410c95a0(Result* result, const char* name, Context* context);

Result* FUN_1410d3250(Result* result, const char* name, Creator* creator, Context* context)
{
    Node* node = FUN_1410d3f50(creator, 0);
    char text[0x104];
    FormatTextBuffer(text, sizeof(text), DAT_142d0ca68, name);
    node->name.FUN_141b41fc0(BSFixedString(text));
    FUN_1410cb9e0(node, context);
    FUN_1410c95a0(result, name, context);
    return result;
}
}   // namespace f4m_1410d3250

// @f4 0x1410d33d0
namespace f4m_1410d33d0 {
struct BSFixedString
{
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct NodeData
{
    void* first;
    void* second;
};

struct NodeBase
{
    void* vtable;
    uint8_t field_08[0x20];
    void* owner;
    NodeData data;
};

struct Owner
{
    uint8_t field_00[8];
    uint8_t registry[8];
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142d67068;

void FUN_141b0f450(MemoryManager* heap, int* state);
void FUN_1410cb900(NodeBase* node);
void FUN_141b41fc0(void* registry, const BSFixedString& name);
void* FUN_1410c95a0(void* result, const char* label, NodeBase* node);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds a node, registers its name with the owner and wraps it in a labelled result.
void* FUN_1410d33d0(void* result, const char* name, const NodeData* data, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    NodeBase* memory = static_cast<NodeBase*>(DAT_1438cc980.Allocate(0x40, 0, false));
    NodeBase* node;
    if (memory)
    {
        FUN_1410cb900(memory);
        memory->owner = owner;
        memory->vtable = &DAT_142d67068;
        memory->data = *data;
        node = memory;
    }
    else
    {
        node = 0;
    }
    FUN_141b41fc0(owner->registry, BSFixedString(name));
    char label[0x104];
    FormatTextBuffer(label, sizeof(label), "ValueNode - %s", name);
    FUN_1410c95a0(result, label, node);
    return result;
}
}   // namespace f4m_1410d33d0

// @f4 0x1410d3520
namespace f4m_1410d3520 {
class TESForm;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long uiRefCount;
};

class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;

    BGSObjectInstance(const BGSObjectInstance& arOther);
    ~BGSObjectInstance() {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0) {
            delete pData;
        }
    }
};

class CombatAcquireObject {
public:
    uint32_t uiHandle;
    BGSObjectInstance Object;
    float fData0;
    float fData1;
    float fData2;
    float fData3;
    float fData4;

    CombatAcquireObject(const CombatAcquireObject& arOther)
        : uiHandle(arOther.uiHandle)
        , Object(arOther.Object)
        , fData0(arOther.fData0)
        , fData1(arOther.fData1)
        , fData2(arOther.fData2)
        , fData3(arOther.fData3)
        , fData4(arOther.fData4) {}
};

class CombatBehaviorContextAcquireObject;

template <class TClass, class TFunc>
class CombatBehaviorMemberFunc {};

template <class TExpr>
class CombatBehaviorExpression {
public:
    template <class TRet>
    operator TRet() const;
};

class CombatBehaviorAcquireFurniture {
    CombatBehaviorAcquireFurniture(CombatBehaviorAcquireFurniture&);

public:
    uint64_t pUnknown0;
    uint64_t pUnknown8;
    CombatAcquireObject TargetObject;

    CombatBehaviorAcquireFurniture(const CombatAcquireObject& arTarget)
        : pUnknown0(0), pUnknown8(0), TargetObject(arTarget) {}
};

class CombatBehaviorStack {
public:
    class ObjectPtr {
    public:
        CombatBehaviorStack* pStack;
        unsigned int uiOffset;

        ObjectPtr(CombatBehaviorStack* apStack, unsigned int auiOffset)
            : pStack(apStack), uiOffset(auiOffset) {}
    };

    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;

    void CheckBuffer(unsigned int auiNewSize);

    template <class T, class TData1>
    ObjectPtr Allocate(const TData1& arData1);
};

// src: PC_PDB_2019 0x1410d3520
template <class T, class TData1>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate(const TData1& arData1) {
    unsigned int uiNewSize = uiSize + sizeof(T);
    CheckBuffer(uiNewSize);
    unsigned int uiOffset = uiSize;
    uiSize = uiNewSize;
    ObjectPtr ptr(this, uiOffset);
    new (pBuffer + uiOffset) T(arData1);
    return ptr;
}

template CombatBehaviorStack::ObjectPtr
CombatBehaviorStack::Allocate<
    CombatBehaviorAcquireFurniture,
    CombatBehaviorExpression<
        CombatBehaviorMemberFunc<
            CombatBehaviorContextAcquireObject,
            CombatAcquireObject const& (CombatBehaviorContextAcquireObject::*)(void) const
        >
    >
>(
    const CombatBehaviorExpression<
        CombatBehaviorMemberFunc<
            CombatBehaviorContextAcquireObject,
            CombatAcquireObject const& (CombatBehaviorContextAcquireObject::*)(void) const
        >
    >& arData1
);
}   // namespace f4m_1410d3520

// @f4 0x1410d3660
namespace f4m_1410d3660 {
// src: PC_PDB_2019 0x1410d3660
// CombatBehaviorStack::Allocate<CombatBehaviorAcquireItem,
//     CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,
//         CombatAcquireObject const& (CombatBehaviorContextAcquireObject::*)(void) const> > >
// Unit: Game/AI/Combat/CombatBehaviorAcquire.cpp (CombatBehaviorAcquire.obj)

inline void* operator new(size_t, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) { }

class TESForm;
class CombatBehaviorContextAcquireObject;

// src: PC_PDB_2019 BSIntrusiveRefCounted  (bssystem/bstsmartpointer.h)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef()
    {
        return static_cast<unsigned int>(
            _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)));
    }

    // src: PC_PDB_2019 0x140003ed0 (BSIntrusiveRefCounted::DecRef returns the new count)
    unsigned int DecRef()
    {
        return static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)));
    }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 TBO_InstanceData  (shared/tesforms/objects/tesobject.h)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PC_PDB_2019 BSTSmartPointerIntrusiveRefCount  (bssystem/bstsmartpointer.h)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr);

    static void Release(T* apPtr)
    {
        if (apPtr != 0 && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 BSTSmartPointer  (bssystem/bstsmartpointer.h)
template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) { }

    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr != 0)
            RefManager<T>::Acquire(pPtr);
    }

    ~BSTSmartPointer()
    {
        RefManager<T>::Release(pPtr);
    }

    T* pPtr;
};

// src: PC_PDB_2019 BGSObjectInstance  (shared/tesforms/objects/bgsobjectinstance.h)
class BGSObjectInstance
{
public:
    // src: PC_PDB_2019 0x1402f7bf0
    BGSObjectInstance(const BGSObjectInstance& arCopy);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PC_PDB_2019 NiPoint3  (gamebryo/corelibs/nimain/nipoint3.h)
class NiPoint3
{
public:
    NiPoint3() { }
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) { }

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 BSUntypedPointerHandle  (bsmain/bspointerhandle.h)
template <unsigned int AGE_SHIFT, unsigned int AGE_WIDTH>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

// src: PC_PDB_2019 BSPointerHandle  (bsmain/bspointerhandle.h)
template <class T, class HandleType>
class BSPointerHandle : public HandleType
{
};

class TESObjectREFR;

// src: PC_PDB_2019 CombatAcquireObject  (game/ai/combat/combatbehavioracquire.h)
class CombatAcquireObject
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) { }

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 NiRefObject  (gamebryo/corelibs/nimain/nirefobject.h)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    // src: PC_PDB_2019 0x1400118f0 (NiRefObject::DecRefCount returns the new count)
    unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));

        if (uiCount == 0)
            DeleteThis();

        return uiCount;
    }

    unsigned int m_uiRefCount;
};

// src: PC_PDB_2019 NiPointer  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatObject : public NiRefObject
{
};

class CombatPath : public CombatObject
{
};

// game/ai/combat/combatbehaviorexpression.h
template <class TMemberFunc>
struct CombatBehaviorMemberFuncValue;

template <class TContext, class TValue>
struct CombatBehaviorMemberFuncValue<TValue (TContext::*)(void) const>
{
    typedef TValue ValueType;
};

template <class TContext, class TMemberFunc>
class CombatBehaviorMemberFunc
{
public:
    typedef typename CombatBehaviorMemberFuncValue<TMemberFunc>::ValueType ValueType;

    TMemberFunc pFunc;
};

template <class TExpression>
class CombatBehaviorExpression
{
public:
    typedef typename TExpression::ValueType ValueType;

    template <class T> operator T() const;

    TExpression kExpression;
};

// game/ai/combat/combatbehaviorcontext.h
class CombatBehaviorAction
{
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
};

template <class TContext>
class CombatBehaviorContextAction :
    public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

// The acquire-item record a behavior stack holds: the path to the object, the
// object the actor picks up and the two timers that pace the pickup.
// src: PC_PDB_2019 CombatBehaviorAcquireItem  (game/ai/combat/combatbehavioracquire.h)
class CombatBehaviorAcquireItem :
    public CombatBehaviorContextAction<CombatBehaviorContextAcquireObject>
{
public:
    CombatBehaviorAcquireItem(const CombatAcquireObject& arItem) : Item(arItem) { }

    void Enter();

    NiPointer<CombatPath> spPath;
    CombatAcquireObject Item;
    AITimer PickupTimer;
    AITimer WaitTimer;

private:
    CombatBehaviorAcquireItem(CombatBehaviorAcquireItem&);
    CombatBehaviorAcquireItem& operator=(CombatBehaviorAcquireItem&);
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(const CombatBehaviorStack* apStack, unsigned int auiPosition)
            : pStack(apStack), uiPosition(auiPosition)
        {
        }

        const CombatBehaviorStack* pStack;
        unsigned int uiPosition;
    };

    void CheckBuffer(unsigned int auiSize);

    template <class T, class TData1>
    ObjectPtr Allocate(const TData1& arData1);

    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

template <class T, class TData1>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate(const TData1& arData1)
{
    const unsigned int uiNewSize = uiSize + static_cast<unsigned int>(sizeof(T));
    CheckBuffer(uiNewSize);

    ObjectPtr kPtr(this, uiSize);
    uiSize = uiNewSize;

    new (pBuffer + kPtr.uiPosition) T(arData1);

    return kPtr;
}

typedef CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,
    CombatAcquireObject const& (CombatBehaviorContextAcquireObject::*)(void) const> >
    CombatAcquireItemExpression;

template CombatBehaviorStack::ObjectPtr
CombatBehaviorStack::Allocate<CombatBehaviorAcquireItem, CombatAcquireItemExpression>(
    const CombatAcquireItemExpression& arData1);
}   // namespace f4m_1410d3660

// @f4 0x1410d37e0
namespace f4m_1410d37e0 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
};

// The blackboard values a context keeps on the behavior stack.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned (the data size at +0x18)
template <class Blackboard>
class CombatStaticBlackboardMemberArray {
public:
    uint8_t pad000[0x18];
    uint32_t dataSize;
};

// src: modding community (Buffout 4 PDB)
class CombatBehaviorContextBase;
class CombatBehaviorContextAcquireObject;

// src: modding community (Buffout 4 PDB)
template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase;

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase> ContextBlackboard;

// A singleton made on first use.  src: modding community (Buffout 4 PDB)
template <class T>
class BSTSingletonImplicit {
public:
    static T* QInstance();
};

// The singleton holding the flee blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...AcquireObject...>>::QInstance(void)  // src: modding community
    // (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* FUN_1410d8d10();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return FUN_1410d8d10(); }
};

// The context acquire-object behaviors run in.  src: RTTI (name); layout src: reasoned (0x68 bytes)
class CombatBehaviorContextAcquireObject {
public:
    CombatBehaviorContextAcquireObject() { FUN_1410d5a20(); }

    // CombatBehaviorContextAcquireObject::CombatBehaviorContextAcquireObject(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorContextAcquireObject* FUN_1410d5a20();

    uint8_t data[0x68];
};

// Makes room for a CombatBehaviorContextAcquireObject and its blackboard data on top of the stack (rounded up to 4 bytes), constructs it there
// and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextAcquireObject>()
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = size + ((dataSize + sizeof(CombatBehaviorContextAcquireObject) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorContextAcquireObject();
    return object;
}
}   // namespace f4m_1410d37e0

// @f4 0x1410d3910
namespace f4m_1410d3910 {
// src: PC_PDB_2019 0x1410d3910
// CombatBehaviorStack::Allocate<CombatBehaviorFollowPath,
//     CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,
//         NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)(void)> > >
// Unit: Game/AI/Combat/CombatBehaviorAcquire.cpp (CombatBehaviorAcquire.obj)

inline void* operator new(size_t, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) { }

// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    // src: PC_PDB_2019 0x1400118f0 (NiRefObject::DecRefCount returns the new count)
    unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));

        if (uiCount == 0)
            DeleteThis();

        return uiCount;
    }

    unsigned int m_uiRefCount;
};

// src: PC_PDB_2019 NiPointer<CombatPath>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatObject : public NiRefObject
{
};

class CombatPath : public CombatObject
{
};

class CombatBehaviorContextAcquireObject;

// game/ai/combat/combatbehaviorexpression.h
template <class TMemberFunc>
struct CombatBehaviorMemberFuncValue;

template <class TContext, class TValue>
struct CombatBehaviorMemberFuncValue<TValue (TContext::*)(void)>
{
    typedef TValue ValueType;
};

template <class TContext, class TMemberFunc>
class CombatBehaviorMemberFunc
{
public:
    typedef typename CombatBehaviorMemberFuncValue<TMemberFunc>::ValueType ValueType;

    TMemberFunc pFunc;
};

template <class TExpression>
class CombatBehaviorExpression
{
public:
    typedef typename TExpression::ValueType ValueType;

    template <class T> operator T() const;

    TExpression kExpression;
};

// src: PC_PDB_2019 CombatBehaviorFollowPath  (game/ai/combat/combatbehaviormisc.h)
class CombatBehaviorAction
{
};

class CombatBehaviorFollowPath : public CombatBehaviorAction
{
public:
    CombatBehaviorFollowPath(const NiPointer<CombatPath>& arPath);

    void Enter();

    NiPointer<CombatPath> spPath;

private:
    CombatBehaviorFollowPath(CombatBehaviorFollowPath&);
    CombatBehaviorFollowPath& operator=(CombatBehaviorFollowPath&);
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(const CombatBehaviorStack* apStack, unsigned int auiPosition)
            : pStack(apStack), uiPosition(auiPosition)
        {
        }

        const CombatBehaviorStack* pStack;
        unsigned int uiPosition;
    };

    void CheckBuffer(unsigned int auiSize);

    template <class T, class TData1>
    ObjectPtr Allocate(const TData1& arData1);

    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

template <class T, class TData1>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate(const TData1& arData1)
{
    const unsigned int uiNewSize = uiSize + static_cast<unsigned int>(sizeof(T));
    CheckBuffer(uiNewSize);

    ObjectPtr kPtr(this, uiSize);
    uiSize = uiNewSize;

    new (pBuffer + kPtr.uiPosition) T(arData1);

    return kPtr;
}

typedef CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,
    NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)(void)> > AcquirePathExpression;

template CombatBehaviorStack::ObjectPtr
CombatBehaviorStack::Allocate<CombatBehaviorFollowPath, AcquirePathExpression>(
    const AcquirePathExpression& arData1);
}   // namespace f4m_1410d3910

// @f4 0x1410d3ce0
namespace f4m_1410d3ce0 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle is cleared and the pointer points at nothing.
// src: PC_PDB_2019 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

template <class T>
class CombatHandlePtr;

// An object given either directly or by handle.  src: PC_PDB_2019 CombatHandlePtrProxy<Actor>
template <class T>
class CombatHandlePtrProxy {
public:
    operator T*() const;

    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

// An object held while it is used, looked up by handle when needed.  src: PC_PDB_2019 CombatHandlePtr<Actor>
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    NiPointer<T> spObject;
    T* pObject;
};

// The object: looked up by handle when there is one, else the pointer given.  src: PC_PDB_2019 0x14088bb10
template <class T>
CombatHandlePtrProxy<T>::operator T*() const
{
    return CombatHandlePtr<T>(*this).pObject;
}

// Combat helpers.  src: PC_PDB_2019 CombatUtilities
class CombatUtilities {
public:
    // A squared distance to compare with ranges.  src: PC_PDB_2019 CombatUtilities::CheckDistanceProxy (layout)
    class CheckDistanceProxy {
    public:
        CheckDistanceProxy(float afDistanceSquared) : fDistanceSquared(afDistanceSquared), fOffsetDistance(0.0f) {}

        float fDistanceSquared;
        float fOffsetDistance;
    };

    // src: PC_PDB_2019 0x1410b6a90 (CombatUtilities::CalculateDistanceSquared)
    static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);

    template <class T1, class T2>
    static CheckDistanceProxy CheckDistance(const T1& arArg1, const T2& arArg2);
};

// The squared distance between the two objects.
// src: PC_PDB_2019 0x1410d3ce0
template <class T1, class T2>
CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance(const T1& arArg1, const T2& arArg2)
{
    return CheckDistanceProxy(CalculateDistanceSquared(arArg1, arArg2));
}

template CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >, CombatHandlePtrProxy<Actor> >(
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& arArg1, const CombatHandlePtrProxy<Actor>& arArg2);
}   // namespace f4m_1410d3ce0

// @f4 0x1410d3e90
namespace f4m_1410d3e90 {
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};
class TESForm;
class BGSObjectInstance {
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
public:
    ~BGSObjectInstance() {
        TBO_InstanceData* instance = spInstanceData;
        if (instance && _InterlockedDecrement(&instance->refCount) == 0)
            delete instance;
    }
};
class CombatAcquireObject {
    unsigned hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};

class CombatBehaviorFindObject {
public:
    class ObjectData {
        CombatAcquireObject Object, SecondaryObject;
        float fScore;
    public:
        void FUN_1410d5c30(const CombatAcquireObject&, const CombatAcquireObject&, float);
    };
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2);
};

typedef CombatBehaviorFindObject::ObjectData ObjectData;
template<> template<>
// src: PC_PDB_2019 0x1410d3e90
void BSTArray<ObjectData, BSTArrayHeapAllocator>::ConstructItems<CombatAcquireObject, CombatAcquireObject, float>(
    unsigned aiStartIndex, unsigned aiCount, CombatAcquireObject aP0, CombatAcquireObject aP1, float aP2)
{
    ObjectData* next = static_cast<ObjectData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next) {
        if (next)
            next->FUN_1410d5c30(aP0, aP1, aP2);
    }
}
}   // namespace f4m_1410d3e90
