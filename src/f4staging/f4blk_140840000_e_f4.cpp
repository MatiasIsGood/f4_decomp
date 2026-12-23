// src/f4staging/f4blk_140840000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x14084e000
namespace f4m_14084e000 {
class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};

class TESForm {
public:
  virtual ~TESForm() throw();
  char pad08[0x18];
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  operator T *() const throw() { return ptr; }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  float GetDistanceSqFromPoint(const NiPoint3 &aPt) const;
  char referenceState[0xc0 - 0x30];
};
class Actor : public TESObjectREFR {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw();
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.value;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut.Set(static_cast<T *>(rEntry.object));
    if (!(rEntry.state & 0x4000000) || (rEntry.state & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex) {
      spSmartPointerOut.Set(0);
    }
  } else {
    spSmartPointerOut.Set(0);
  }
  return spSmartPointerOut.ptr != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.value;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut.Set(static_cast<T *>(rEntry.object));
    if (!(rEntry.state & 0x4000000) || (rEntry.state & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex) {
      aHandle.value = 0;
      spSmartPointerOut.Set(0);
    }
  } else {
    spSmartPointerOut.Set(0);
  }
  return spSmartPointerOut.ptr != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ObjectManager;
extern const ActorHandle DAT_1438cce04;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

struct CombatController {
  char state[0x68];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorContextChargingMovement {
public:
  char movementState[0x38];
};
struct ContextEntry {
  unsigned __int64 node;
  unsigned offset, size;
};
struct ContextStore {
  char *data;
  unsigned __int64 capacity;
  unsigned entryCapacity;
  union {
    ContextEntry local[4];
    ContextEntry *heap;
  };
  ContextEntry *Entries() { return entryCapacity & 0x80000000u ? local : heap; }
};
struct CombatBehaviorThread {
  char stack[0x128];
  ContextStore *context;
  unsigned index;
  char nodeState[0x14];
  unsigned eState;
  char nodeState2[0xc];
  CombatBehaviorController *pController;
  CombatBehaviorContextChargingMovement *Context() throw() {
    return reinterpret_cast<CombatBehaviorContextChargingMovement *>(
        context->data + context->Entries()[index].offset);
  }
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;


extern const float DAT_14371ff10;
class CombatBehaviorFlipDynamicObject {
public:
  bool CheckInProximityForFlip() const;

  char base[0x24];
  ObjectHandle hRefToFlip;
  int ePhase;
  char pad[4];
  NiPoint3 FlipPoint;
};

// src: PC_PDB_2019 0x14084e000
bool CombatBehaviorFlipDynamicObject::CheckInProximityForFlip() const {
  bool bInProximity = false;
  ActorRef spattacker(DAT_146a8c8f0->pController->pCombatController->Attacker());
  NiPointer<TESObjectREFR> sprefToFlip;
  ObjectManager::GetSmartPointer(hRefToFlip, sprefToFlip);
  if (spattacker.actor) {
    if (sprefToFlip) {
      float fRadius = DAT_14371ff10;
      bInProximity = spattacker.actor->GetDistanceSqFromPoint(FlipPoint) <= fRadius * fRadius;
    }
  }
  return bInProximity;
}
}   // namespace f4m_14084e000

// @f4 0x14084e160
namespace f4m_14084e160 {
// src: PC_PDB_2019 0x14084e160 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method, parameter and enumeration names, bases, layouts, the save helpers'
// layering)

class TESObjectREFR;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

class HandleManager;

// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the reference the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (members; the size, 0x10)
class __declspec(align(16)) NiPoint3A
{
public:
    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID and the SaveFormID
// template for a handle with its local spForm, with their parameters); the handle overload resolves the handle and
// saves the form it names, as the game's own copies of them do (SaveFormID<TESObjectREFR, BSUntypedPointerHandle<21,5>
// > 0x140009fb0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const NiPoint3A* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class BGSLoadGameBuffer;
class CombatObject;
class CombatObjectSaveLoadManager;

template <class Object, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

// src: PDB 1.10.155 (Save and its parameters)
template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    static void Save(BGSSaveGameBuffer* apSaveGameBuffer, CombatObject* apCombatObject);
};

// src: PDB 1.10.155 (base)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// src: PDB 1.10.155 (base)
class CombatPath : public CombatObject
{
};

// src: PDB 1.10.155 (base: CombatAimControllerBase, itself a combat object)
class CombatAimController : public CombatObject
{
};

// src: PDB 1.10.155 (SaveGame; the size, 0x4)
class AITimeStamp
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x4];
};

// src: PDB 1.10.155 (members, the enumeration's name, SaveGame; the size, 0x40)
class CombatBehaviorFlipDynamicObject
{
public:
    enum FLIP_STATE
    {
    };

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x8];
    NiPointer<CombatPath> spPath;
    NiPointer<CombatAimController> spAimController;
    uint8_t unknown018[0x8];
    AITimeStamp AllowRecheckPath;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefToFlip;
    FLIP_STATE ePhase;
    NiPoint3A FlipPoint;
};

// Saves the behavior's path and aim controller, the reference it flips (none when the handle is stale), when it may
// check its path again, its phase and the point it flips at. The phase, an enumeration, goes through SaveDataEndian with
// its own size, as the game's code calls it. The metadata argument is unused by these writes and the game's code shows
// no value for it: written 0.
void CombatBehaviorFlipDynamicObject::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    CombatObject::Save(apSaveGameBuffer, spPath);
    CombatObject::Save(apSaveGameBuffer, spAimController);
    apSaveGameBuffer->SaveFormID(hRefToFlip, 0);
    AllowRecheckPath.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveDataEndian(&ePhase, sizeof(ePhase), sizeof(ePhase), 0);
    apSaveGameBuffer->SaveData(&FlipPoint, sizeof(FlipPoint), 0);
}
}   // namespace f4m_14084e160

// @f4 0x14084e490
namespace f4m_14084e490 {
// CombatBehaviorTreeChargingMovement, virtual function slot 0: builds the charging movement behavior tree.
// src: RTTI (node, expression and behavior class names), strings in the executable (node names)

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();

class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
    BSFixedString& FUN_141b41fc0(const BSFixedString& other) throw();
    const char* data;
};
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...) throw();

namespace CombatAnimation {
    enum ANIM {
        kAnimRoar = 0x19
    };
}
namespace CombatPath {
    enum SPEED {
        kSpeedRun = 5,
        kSpeedSprint = 7
    };
}
class CombatBlackboardFlag;
extern CombatBlackboardFlag DAT_145a59418;

// Time between roars.
extern float DAT_14371fcd0;

class CombatBehaviorContextCloseMovement {
public:
    bool FUN_1410f76e0() const;
};

// A second base, so that pointers to members of the charging context carry an adjustment.
class CombatBehaviorContextChargingTimer {
public:
    virtual void Unk00();
    float timer;
};

class CombatBehaviorContextChargingMovement : public CombatBehaviorContextCloseMovement, public CombatBehaviorContextChargingTimer {
public:
    float FUN_140847ef0() const;
    float DAT_1408480f0() const;
    float FUN_140847470();
    float FUN_140847160();
    float FUN_140847270() const;
    float FUN_140846f30() const;
    float DAT_1408480c0() const;
    float FUN_140847030() const;
    void DAT_140848260();
    void DAT_14087ddb0(float time);
    bool FUN_1408474a0(bool flag);
};

bool FUN_14087a320(float chance);

// Name of the node that goes back to close movement.
extern "C" const char DAT_142d09218[];

class CombatBehaviorTreeNode_FUN_1410cb900;
void FUN_1410cb9e0(CombatBehaviorTreeNode_FUN_1410cb900* parent, CombatBehaviorTreeNode_FUN_1410cb900* child) throw();

// The base tree node; its constructor is the function at 0x1410cb900.
class CombatBehaviorTreeNode_FUN_1410cb900 {
public:
    CombatBehaviorTreeNode_FUN_1410cb900() throw();
    virtual void Unk00();

    void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }

    BSFixedString name;
    CombatBehaviorTreeNode_FUN_1410cb900* parent;
    CombatBehaviorTreeNode_FUN_1410cb900** children;
    uint32_t childCount;
    uint32_t childCapacity;
};
typedef CombatBehaviorTreeNode_FUN_1410cb900 TreeNode;

class CombatBehaviorTree {};

class CombatBehaviorAnimate;
class CombatBehaviorWithdraw;
class CombatBehaviorSequence;
class CombatBehaviorSprintAway;
class CombatBehaviorSideswipe;
class CombatBehaviorChargePast;
class CombatBehaviorAOEAttack;
class CombatBehaviorFlipDynamicObject;
class CombatBehaviorSetBlackboardFlag;
class CombatBehaviorRepeat;
class NextChildSelector;
template <class S> class CombatBehaviorFallbackSelector;

template <class C, class F>
class CombatBehaviorMemberFunc {
public:
    CombatBehaviorMemberFunc(F f) : func(f) {}
    F func;
};
template <class C, class F, class A>
class CombatBehaviorMemberFunc1 {
public:
    CombatBehaviorMemberFunc1(F f, A a) : func(f), arg(a) {}
    F func;
    A arg;
};
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    CombatBehaviorFunc1(F f, const A& a) : func(f), arg(a) {}
    F func;
    A arg;
};
template <class E>
class CombatBehaviorExpression : public E {
public:
    CombatBehaviorExpression(const E& e) : E(e) {}
};

template <class T>
class CombatBehaviorTreeNodeObject : public TreeNode {
public:
    CombatBehaviorTreeNodeObject() {}
    virtual void Unk00();
};
template <class T, class A, class B>
class CombatBehaviorTreeNodeObject2 : public TreeNode {
public:
    CombatBehaviorTreeNodeObject2(A a, B b) : arg1(a), arg2(b) {}
    virtual void Unk00();
    A arg1;
    B arg2;
};
template <class T, class A, class B, class C>
class CombatBehaviorTreeNodeObject3 : public TreeNode {
public:
    CombatBehaviorTreeNodeObject3(A a, B b, C c) : arg1(a), arg2(b), arg3(c) {}
    virtual void Unk00();
    A arg1;
    B arg2;
    C arg3;
};
template <class C>
class CombatBehaviorTreeCreateContextNode : public TreeNode {
public:
    CombatBehaviorTreeCreateContextNode() {}
    virtual void Unk00();
};
template <class E>
class CombatBehaviorTreeNodeExecuteFunction : public TreeNode {
public:
    CombatBehaviorTreeNodeExecuteFunction(const E& e) : expr(e) {}
    virtual void Unk00();
    E expr;
};
// The part of a value node that does not depend on the value type.
class CombatBehaviorTreeValueNode : public TreeNode {
public:
    CombatBehaviorTreeValueNode(TreeNode* c) : child(c) {}
    TreeNode* child;
};
template <class V, class E>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeValueNode {
public:
    CombatBehaviorTreeValueNodeT(TreeNode* c, E e) : CombatBehaviorTreeValueNode(c), expr(e) {}
    virtual void Unk00();
    E expr;
};
template <class E>
class CombatBehaviorTreeConditionalNode : public TreeNode {
public:
    CombatBehaviorTreeConditionalNode(const E& e, bool f) : expr(e), flag(f) {}
    virtual void Unk00();
    E expr;
    bool flag;
};

void FUN_141b10fc0(BSTArrayBase* base) throw();
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();

// A tree under construction: the node plus the children collected so far.
// Its constructor is the function at 0x1410c95a0.
class TreeBuilder_FUN_1410c95a0 {
public:
    TreeBuilder_FUN_1410c95a0(const char* name, TreeNode* node) throw();
    ~TreeBuilder_FUN_1410c95a0() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
    TreeBuilder_FUN_1410c95a0& FUN_1410c9430(const TreeBuilder_FUN_1410c95a0& sibling) throw();
    TreeBuilder_FUN_1410c95a0& FUN_1410c94c0(const TreeBuilder_FUN_1410c95a0& children) throw();
    TreeNode* FUN_1410c94f0() throw();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
typedef TreeBuilder_FUN_1410c95a0 TreeBuilder;
void FUN_1410c96b0(CombatBehaviorTree* tree, TreeNode* root) throw();

// Makes a node that links to the tree with the given name.
TreeNode* FUN_1410c95f0(const char* name) throw();

template <class T>
inline TreeNode* CreateObject() {
    return new CombatBehaviorTreeNodeObject<T>;
}

class NodeHolder {
public:
    NodeHolder(TreeNode* n) : node(n) {}
    operator TreeNode*() const { return node; }
    TreeNode* node;
};

template <class T, class A, class B>
inline NodeHolder CreateObject2(A a, B b) {
    return NodeHolder(new CombatBehaviorTreeNodeObject2<T, A, B>(a, b));
}

template <class T, class A, class B, class C>
inline NodeHolder CreateObject3(A a, B b, C c) {
    return NodeHolder(new CombatBehaviorTreeNodeObject3<T, A, B, C>(a, b, c));
}

template <class C>
inline TreeNode* CreateContext() {
    return new CombatBehaviorTreeCreateContextNode<C>;
}

template <class E>
inline TreeNode* CreateExecute(const E& e) {
    return new CombatBehaviorTreeNodeExecuteFunction<E>(e);
}

template <class T, class V, class E>
inline TreeBuilder CreateValueNode(const char* name, const E& e, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeValueNodeT<V, E>(child, e);
    child->name.FUN_141b41fc0(BSFixedString(name));
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ValueNode - %s", name);
    return TreeBuilder(buffer, node);
}

template <class T, class E>
inline TreeBuilder CreateRandom(const char* name, const E& e, bool flag, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeConditionalNode<E>(e, flag);
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "RandomNode - %s", name);
    node->name.FUN_141b41fc0(BSFixedString(buffer));
    FUN_1410cb9e0(node, child);
    return TreeBuilder(name, child);
}

typedef CombatBehaviorContextChargingMovement Context;
typedef CombatBehaviorMemberFunc<Context, float (Context::*)() const> ConstFloatFunc;
typedef CombatBehaviorExpression<ConstFloatFunc> ConstFloat;
typedef CombatBehaviorMemberFunc<Context, float (Context::*)()> FloatFunc;
typedef CombatBehaviorExpression<FloatFunc> Float;
typedef CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), ConstFloat> > ConstChance;
typedef CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), Float> > Chance;
typedef CombatBehaviorMemberFunc<Context, void (Context::*)()> ActionFunc;
typedef CombatBehaviorExpression<ActionFunc> Action;
typedef CombatBehaviorMemberFunc1<Context, void (Context::*)(float), float> TimedActionFunc;
typedef CombatBehaviorExpression<TimedActionFunc> TimedAction;
typedef CombatBehaviorMemberFunc1<Context, bool (Context::*)(bool), bool> FlagTestFunc;
typedef CombatBehaviorExpression<FlagTestFunc> FlagTest;
typedef CombatBehaviorFallbackSelector<NextChildSelector> NextFallback;
typedef CombatAnimation::ANIM Anim;
typedef CombatPath::SPEED Speed;

// Makes the sequence that runs while the flag test holds; the function at 0x140854910.
TreeBuilder FUN_140854910(const char* name, const FlagTest& test, TreeNode* child) throw();

inline ConstFloat ConstValue(float (Context::*func)() const) {
    return ConstFloatFunc(func);
}

inline Float Value(float (Context::*func)()) {
    return FloatFunc(func);
}

inline FlagTest FlagCall(bool (Context::*func)(bool), bool flag) {
    return FlagTestFunc(func, flag);
}

inline TimedAction TimedCall(void (Context::*func)(float), float time) {
    return TimedActionFunc(func, time);
}

template <class A>
inline CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), A> > ChanceTest(bool (*func)(float), const A& arg) {
    return CombatBehaviorFunc1<bool (*)(float), A>(func, arg);
}

void FUN_14084e490(CombatBehaviorTree* tree) {
    float roarTime = DAT_14371fcd0;
    FUN_1410c96b0(tree,
        TreeBuilder("Charging Movement Context", CreateContext<Context>()).FUN_1410c94c0(
            TreeBuilder("Charging Movement Repeat", CreateObject<CombatBehaviorRepeat>()).FUN_1410c94c0(
                TreeBuilder("Action Selector", CreateObject<NextFallback>()).FUN_1410c94c0(
                    CreateRandom<CombatBehaviorSequence, ConstChance>("Initial Stomp-Roar", ChanceTest(FUN_14087a320, ConstValue(&Context::FUN_140847ef0)), true, CreateObject<CombatBehaviorSequence>()).FUN_1410c94c0(
                        TreeBuilder("Stomp-Roar", CreateObject3<CombatBehaviorAnimate, Anim, int, bool>(CombatAnimation::kAnimRoar, 1, false)).FUN_1410c9430(
                            TreeBuilder("Set Stomp Roar Flag", CreateObject2<CombatBehaviorSetBlackboardFlag, CombatBlackboardFlag*, bool>(&DAT_145a59418, true))))
                    .FUN_1410c9430(
                        CreateRandom<CombatBehaviorSequence, ConstChance>(DAT_142d09218, ChanceTest(FUN_14087a320, ConstValue(&Context::DAT_1408480f0)), true, CreateObject<CombatBehaviorSequence>()).FUN_1410c94c0(
                            TreeBuilder("Reset Timer", CreateExecute<Action>(ActionFunc(&Context::DAT_140848260))).FUN_1410c9430(
                                TreeBuilder("ChargingCloseMovement", FUN_1410c95f0("ChargingCloseMovement")))))
                    .FUN_1410c9430(
                        CreateRandom<CombatBehaviorFlipDynamicObject, Chance>("Flip-Throw Nearby Dynamic Object", ChanceTest(FUN_14087a320, Value(&Context::FUN_140847470)), true, CreateObject<CombatBehaviorFlipDynamicObject>()))
                    .FUN_1410c9430(
                        CreateRandom<CombatBehaviorFlipDynamicObject, Chance>("Flip-Throw Dynamic Object", ChanceTest(FUN_14087a320, Value(&Context::FUN_140847160)), true, CreateObject<CombatBehaviorFlipDynamicObject>()))
                    .FUN_1410c9430(
                        CreateRandom<CombatBehaviorAOEAttack, ConstChance>("CombatBehaviorAOEAttack", ChanceTest(FUN_14087a320, ConstValue(&Context::FUN_140847270)), true, CreateObject<CombatBehaviorAOEAttack>()))
                    .FUN_1410c9430(
                        CreateRandom<CombatBehaviorSequence, ConstChance>("Charge Past Sequence", ChanceTest(FUN_14087a320, ConstValue(&Context::FUN_140846f30)), true, CreateObject<CombatBehaviorSequence>()).FUN_1410c94c0(
                            TreeBuilder("Withdraw (Before Charge)", CreateObject<CombatBehaviorWithdraw>()).FUN_1410c9430(
                                CreateRandom<CombatBehaviorSequence, ConstChance>("Potential Roar (Before Charge)", ChanceTest(FUN_14087a320, ConstValue(&Context::DAT_1408480c0)), false, CreateObject<CombatBehaviorSequence>()).FUN_1410c94c0(
                                    TreeBuilder("Reset Roar Timer", CreateExecute<TimedAction>(TimedCall(&Context::DAT_14087ddb0, roarTime))).FUN_1410c9430(
                                        TreeBuilder("Roar (Before Charge)", CreateObject3<CombatBehaviorAnimate, Anim, int, bool>(CombatAnimation::kAnimRoar, 1, true)))))
                            .FUN_1410c9430(
                                TreeBuilder("Charge", CreateObject<CombatBehaviorChargePast>()))
                            .FUN_1410c9430(
                                TreeBuilder("Sprint Away (After Charge)", CreateObject<CombatBehaviorSprintAway>()))
                            .FUN_1410c9430(
                                TreeBuilder("Withdraw (After Charge)", CreateObject2<CombatBehaviorWithdraw, Speed, Speed>(CombatPath::kSpeedSprint, CombatPath::kSpeedRun)))))
                    .FUN_1410c9430(
                        CreateRandom<CombatBehaviorSequence, ConstChance>("Sideswipe Sequence", ChanceTest(FUN_14087a320, ConstValue(&Context::FUN_140847030)), true, CreateObject<CombatBehaviorSequence>()).FUN_1410c94c0(
                            TreeBuilder("Withdraw (Before Sideswipe)", CreateObject<CombatBehaviorWithdraw>()).FUN_1410c9430(
                                TreeBuilder("Sideswipe", CreateObject<CombatBehaviorSideswipe>())).FUN_1410c9430(
                                TreeBuilder("Sprint Away (After Sideswipe)", CreateObject<CombatBehaviorSprintAway>())).FUN_1410c9430(
                                TreeBuilder("Withdraw (After Sideswipe)", CreateObject2<CombatBehaviorWithdraw, Speed, Speed>(CombatPath::kSpeedSprint, CombatPath::kSpeedRun)))))
                    .FUN_1410c9430(
                        FUN_140854910("Relent Sequence", FlagCall(&Context::FUN_1408474a0, true), CreateObject<CombatBehaviorSequence>()).FUN_1410c94c0(
                            TreeBuilder("Relent", CreateObject3<CombatBehaviorWithdraw, Speed, Speed, bool>(CombatPath::kSpeedRun, CombatPath::kSpeedRun, true)).FUN_1410c9430(
                                TreeBuilder("Roar (After Relent)", CreateObject3<CombatBehaviorAnimate, Anim, int, bool>(CombatAnimation::kAnimRoar, 0, true)))))
                    .FUN_1410c9430(
                        CreateValueNode<TreeNode, unsigned int, int>("Charging Close Movement Link", 1, FUN_1410c95f0("ChargingCloseMovement"))))))
        .FUN_1410c94f0());
}
}   // namespace f4m_14084e490
