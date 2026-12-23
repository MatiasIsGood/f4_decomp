// src/f4staging/f4blk_140f50000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140f54900
namespace f4m_140f54900 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long iRefCount;
  void DecRefCount() {
    long count = _InterlockedDecrement(&iRefCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class Actor;
struct ActorMethods {
  void *precedingMethods[0xfe];
  bool (*IsInCombat)(Actor *);
};
class TESForm {
public:
  virtual ~TESForm();
  char formState[0x12];
  unsigned char cFormType;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
extern Actor *DAT_1459d6fd0;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->iRefCount);
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->iRefCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
struct AvoidArray : BSTArrayHeapAllocator, BSTArrayBase {};
class FleePackage {
  char packageState[0xc8];
  AvoidArray AvoidRefsA;
  float pFleePoint[3];
  float fFleeTimer;
  RefHandle hTeleportDoor, hRefFleeTo;
  bool bEvaluatePoint, bCombatMode;

public:
  bool ShouldShutDown();
};

// src: PC_PDB_2019 0x140f54900
bool FleePackage::ShouldShutDown() {
  bool shutDown = AvoidRefsA.size == 0;
  if (AvoidRefsA.size == 1) {
    NiPointer<TESObjectREFR> spref;
    RefManager::GetSmartPointer(*static_cast<RefHandle *>(AvoidRefsA.data),
                                spref);
    if (bCombatMode) {
      if (spref.ptr) {
        Actor *actor =
            spref.ptr->cFormType == 0x41 ? static_cast<Actor *>(spref.ptr) : 0;
        shutDown =
            actor == DAT_1459d6fd0 &&
            !(*reinterpret_cast<ActorMethods **>(actor))->IsInCombat(actor);
      } else
        shutDown = true;
    } else {
      NiPointer<TESObjectREFR> spfleeTo;
      RefManager::GetSmartPointer(hRefFleeTo, spfleeTo);
      shutDown = spref.ptr == spfleeTo.ptr;
    }
  }
  return shutDown;
}
}   // namespace f4m_140f54900

// @f4 0x140f54f10
namespace f4m_140f54f10 {
struct Reference_FUN_140f54f10;
struct Link_FUN_14047fee0 { void* vtable; Reference_FUN_140f54f10* destination; unsigned char flags; };
struct RefCount_FUN_140f54f10 { virtual void slot0(); virtual void Destroy(); long count; void Release() { if(!(_InterlockedDecrement(&count)&0x3ff)) Destroy(); } };
struct Reference_FUN_140f54f10 {
    char unknown00[16]; unsigned flags; char unknown14[12]; RefCount_FUN_140f54f10 ref; char unknown30[176]; void* base;
    bool Disabled() const { return (flags>>5)&1; }
    bool Deleted() const { return (flags>>14)&1; }
    bool Persistent() const { return (flags>>11)&1; }
    void* FUN_14047fc20(); bool FUN_14040f230();
    float FUN_14040f6f0(Reference_FUN_140f54f10*,int,int,bool);
    Link_FUN_14047fee0* FUN_14047fee0();
    bool FUN_14047f770(Reference_FUN_140f54f10*,bool,int);
    bool FUN_140d90410(Reference_FUN_140f54f10*,int,int,int,int*);
    void* FUN_14047fc40();
};
struct Location_FUN_1424891c0 { char data[48]; ~Location_FUN_1424891c0(); };
struct Query_FUN_140768570 {
    void FUN_140768570(Location_FUN_1424891c0*,Reference_FUN_140f54f10*);
    void FUN_140768700(Location_FUN_1424891c0*,void*,Reference_FUN_140f54f10*);
    bool FUN_14248ddb0(Location_FUN_1424891c0*,Location_FUN_1424891c0*,int);
};
extern void* DAT_1459d6f48;
extern Reference_FUN_140f54f10* DAT_145ad46d8;
extern Reference_FUN_140f54f10* DAT_145ad4708;
extern Query_FUN_140768570* DAT_1458cd038;
extern const float DAT_142c4cfe4, DAT_142cf41f8;
bool FUN_140f54f10(Reference_FUN_140f54f10* reference, Reference_FUN_140f54f10* other) {
    if(!reference || reference->Disabled() || reference->Deleted() || reference->Persistent()) return false;
    int status=0;
    if(!other) return false;
    if(reference->base==DAT_1459d6f48) return false;
    if(!reference->FUN_14047fc20()) return false;
    float limit=DAT_145ad46d8 && DAT_145ad46d8->FUN_14040f230()?DAT_142c4cfe4:DAT_142cf41f8;
    float distance=reference->FUN_14040f6f0(other,0,0,true);
    float playerDistance=reference->FUN_14040f6f0(DAT_145ad46d8,0,0,true);
    if(playerDistance>limit*limit || playerDistance>distance) {
        Link_FUN_14047fee0* link=reference->FUN_14047fee0();
        if(link && (link->flags&1) && !reference->FUN_14047f770(other,true,0)) {
            Reference_FUN_140f54f10* destination=link->destination;
            if(!destination) return false;
            if(!other->FUN_140d90410(destination,0,1,0,&status)) return false;
        }
        Location_FUN_1424891c0 target;
        DAT_1458cd038->FUN_140768570(&target,other);
        Location_FUN_1424891c0 origin;
        Query_FUN_140768570* query=DAT_1458cd038;
        void* process=reference->FUN_14047fc40();
        query->FUN_140768700(&origin,process,reference);
        if(!DAT_1458cd038->FUN_14248ddb0(&target,&origin,0)) return false;
        Reference_FUN_140f54f10* previous=DAT_145ad4708;
        if(previous!=reference) {
            _InterlockedIncrement(&reference->ref.count);
            DAT_145ad4708=reference;
            if(previous) previous->ref.Release();
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140f54f10
