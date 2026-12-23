// src/f4staging/f4blk_1410d0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <float.h>
#include <intrin.h>

// @f4 0x1410d74c0
namespace f4m_1410d74c0 {
class TESForm;
class TBO_InstanceData;
class BGSObjectInstance;
extern void FUN_1402f7b50(BGSObjectInstance*, TESForm*, TBO_InstanceData*);

class BGSObjectInstance {
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
public:
    BGSObjectInstance() { FUN_1402f7b50(this, 0, 0); }
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};
extern const NiPoint3 DAT_145c08da0;

class CombatAcquireObject {
    unsigned hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
public:
    CombatAcquireObject() : hRef(0), Object(), fRadius(-1.0f),
                            Location(DAT_145c08da0), fAngle(-FLT_MAX) {}
};

enum ACQUIRE_RESULT : int;
class CombatAcquireSearchDebugData {
public:
    struct ObjectData {
        CombatAcquireObject Object, SecondaryObject;
        float fScore;
        ACQUIRE_RESULT eResult;
        ObjectData() {}
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef CombatAcquireSearchDebugData::ObjectData ObjectData;
template<>
// src: PC_PDB_2019 0x1410d74c0
void BSTArray<ObjectData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    ObjectData* next = static_cast<ObjectData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ObjectData;
}
}   // namespace f4m_1410d74c0

// @f4 0x1410d75b0
namespace f4m_1410d75b0 {
class TESForm;
class TBO_InstanceData;
class BGSObjectInstance;
extern void FUN_1402f7b50(BGSObjectInstance*, TESForm*, TBO_InstanceData*);

class BGSObjectInstance {
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
public:
    BGSObjectInstance() { FUN_1402f7b50(this, 0, 0); }
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};
extern const NiPoint3 DAT_145c08da0;

class CombatAcquireObject {
    unsigned hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
public:
    CombatAcquireObject() : hRef(0), Object(), fRadius(-1.0f),
                            Location(DAT_145c08da0), fAngle(-FLT_MAX) {}
};

class CombatBehaviorFindObject {
public:
    class ObjectData {
        CombatAcquireObject Object, SecondaryObject;
        float fScore;
    public:
        ObjectData() {}
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef CombatBehaviorFindObject::ObjectData ObjectData;
template<>
// src: PC_PDB_2019 0x1410d75b0
void BSTArray<ObjectData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    ObjectData* next = static_cast<ObjectData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ObjectData;
}
}   // namespace f4m_1410d75b0

// @f4 0x1410d76a0
namespace f4m_1410d76a0 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned* apuiInitFence);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long DAT_145c08e70;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern void FUN_141b10d00(BSTArrayBase*);

template<class T, class A>
class BSTArray {
    A allocator;
    BSTArrayBase elements;
public:
    ~BSTArray();
    BSTArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&elements);
    }
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};
extern const NiPoint3 DAT_145c08da0;
struct CombatRange { float fMinRange, fMaxRange; };
extern const CombatRange DAT_145a5cd90;

class Actor {
public:
    const NiPoint3& GetPosition() const;
};

class CombatAcquireSearchDebugData : public CombatObject {
public:
    virtual ~CombatAcquireSearchDebugData();
    struct ObjectData;
    BSTArray<ObjectData, BSTArrayHeapAllocator> ObjectDataArray;
    NiPoint3 AttackerLocation, TargetLocation;
    CombatRange AcquireRange;
    CombatAcquireSearchDebugData(Actor* apAttacker = 0, Actor* apTarget = 0,
                                const CombatRange& arAcquireRange = DAT_145a5cd90)
        : AttackerLocation(apAttacker ? apAttacker->GetPosition() : DAT_145c08da0),
          TargetLocation(apTarget ? apTarget->GetPosition() : DAT_145c08da0), AcquireRange(arAcquireRange) {}
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x1410d76a0
CombatObjectBase* BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), sizeof(CombatAcquireSearchDebugData), 0, false);
    return new (storage) CombatAcquireSearchDebugData;
}
}   // namespace f4m_1410d76a0

// @f4 0x1410d79b0
namespace f4m_1410d79b0 {
struct Buffer_1410d79b0
{
    char* data;         // 0x00
    uint32_t pad;       // 0x08
    uint32_t used;      // 0x0c
};

struct Info_1410d79b0
{
    char pad[0x18];
    uint32_t size;
};

struct Handle_1410d79b0
{
    Buffer_1410d79b0* buffer;
    uint32_t offset;
};

struct PlacementTag_1410d79b0;
inline void* operator new(size_t, PlacementTag_1410d79b0* p) { return p; }
inline void operator delete(void*, PlacementTag_1410d79b0*) {}

struct Node_FUN_1410d5a20
{
    Node_FUN_1410d5a20();
};

struct Owner_1410d79b0
{
    virtual void v0();
    virtual void v1();
    virtual void FUN_1410d79b0(Buffer_1410d79b0* buf);
};

Info_1410d79b0* FUN_1410d8d10(Owner_1410d79b0* self) throw();
void FUN_14086c050(Buffer_1410d79b0* buf, uint32_t newSize) throw();
void FUN_1410d7ce0(Owner_1410d79b0* self, Buffer_1410d79b0* buf, Handle_1410d79b0 handle) throw();

void Owner_1410d79b0::FUN_1410d79b0(Buffer_1410d79b0* buf)
{
    uint32_t size = ((FUN_1410d8d10(this)->size + 3) & 0xfffffffc) + 0x68;
    uint32_t total = (size & 0xfffffffc) + buf->used;
    FUN_14086c050(buf, total);
    Handle_1410d79b0 handle;
    handle.buffer = buf;
    handle.offset = buf->used;
    buf->used = total;
    new ((PlacementTag_1410d79b0*)(buf->data + handle.offset)) Node_FUN_1410d5a20();
    FUN_1410d7ce0(this, buf, handle);
}
}   // namespace f4m_1410d79b0

// @f4 0x1410d7a90
namespace f4m_1410d7a90 {
// src: PC_PDB_2019 0x1410d7a90
// CombatBehaviorTreeNodeObject1<CombatBehaviorFollowPath,
//     CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,
//         NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)(void)> > >::Enter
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
class CombatBehaviorThread;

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

    template <class T, class TArg1>
    __forceinline
    ObjectPtr Allocate(const TArg1& arArg1)
    {
        const unsigned int uiNewSize = uiSize + static_cast<unsigned int>(sizeof(T));
        CheckBuffer(uiNewSize);

        ObjectPtr kPtr(this, uiSize);
        uiSize = uiNewSize;

        new (pBuffer + kPtr.uiPosition) T(arArg1);

        return kPtr;
    }

    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    CombatBehaviorStack Stack;
    unsigned char StackFrameArray[0x110];
    unsigned int uiStackPosition;
};

// game/ai/combat/combatbehaviortree.h
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void Validate() const;
    virtual void Enter(CombatBehaviorThread* apThread) const;

    unsigned char unk08[0x20];
};

template <class TObject>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode
{
public:
    TObject* GetObject(CombatBehaviorThread* apThread) const
    {
        return reinterpret_cast<TObject*>(apThread->Stack.pBuffer + apThread->uiStackPosition);
    }
};

template <class TObject, class TArg1>
class CombatBehaviorTreeNodeObject1 : public CombatBehaviorTreeNodeObjectBase<TObject>
{
public:
    virtual void Enter(CombatBehaviorThread* apThread) const;

    TArg1 kArg1;
};

template <class TObject, class TArg1>
void CombatBehaviorTreeNodeObject1<TObject, TArg1>::Enter(CombatBehaviorThread* apThread) const
{
    apThread->Stack.Allocate<TObject>(kArg1);

    this->GetObject(apThread)->Enter();
}

typedef CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,
    NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)(void)> > AcquirePathExpression;

template void CombatBehaviorTreeNodeObject1<CombatBehaviorFollowPath,
    AcquirePathExpression>::Enter(CombatBehaviorThread* apThread) const;
}   // namespace f4m_1410d7a90
