// src/f4staging/f4blk_140d90000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"

// @f4 0x140d94090
namespace f4m_140d94090 {
struct RelatedObject_140d94090 {
    uint8_t unk00[0xb0];   
    void* unkB0;           
    uint32_t flags;        
};

struct FlagsObject_140d94090 {
    uint8_t unk00[0x28];   
    uint32_t flags;        
};

struct Object_140d94090 {
    virtual void unk00();   
    virtual void unk08();   
    virtual void unk10();   
    virtual void unk18();   
    virtual void unk20();   
    virtual void unk28();   
    virtual void unk30();   
    virtual void unk38();   
    virtual void unk40();   
    virtual void unk48();   
    virtual void unk50();   
    virtual void unk58();   
    virtual void unk60();   
    virtual void unk68();   
    virtual void unk70();   
    virtual void unk78();   
    virtual void unk80();   
    virtual void unk88();   
    virtual void unk90();   
    virtual void unk98();   
    virtual void unka0();   
    virtual void unka8();   
    virtual void unkb0();   
    virtual void unkb8();   
    virtual void unkc0();   
    virtual void unkc8();   
    virtual void unkd0();   
    virtual void unkd8();   
    virtual void unke0();   
    virtual void unke8();   
    virtual void unkf0();   
    virtual void unkf8();   
    virtual void unk100();  
    virtual void unk108();  
    virtual void unk110();  
    virtual void unk118();  
    virtual void unk120();  
    virtual void unk128();  
    virtual void unk130();  
    virtual void unk138();  
    virtual void unk140();  
    virtual void unk148();  
    virtual void unk150();  
    virtual void unk158();  
    virtual void unk160();  
    virtual void unk168();  
    virtual void unk170();  
    virtual void unk178();  
    virtual void unk180();  
    virtual void unk188();  
    virtual void unk190();  
    virtual void unk198();  
    virtual void unk1a0();  
    virtual void unk1a8();  
    virtual void unk1b0();  
    virtual void unk1b8();  
    virtual void unk1c0();  
    virtual void unk1c8();  
    virtual void unk1d0();  
    virtual void unk1d8();  
    virtual void unk1e0();  
    virtual void unk1e8();  
    virtual void unk1f0();  
    virtual void unk1f8();  
    virtual void unk200();  
    virtual void unk208();  
    virtual void unk210();  
    virtual void unk218();  
    virtual void unk220();  
    virtual void unk228();  
    virtual void unk230();  
    virtual void unk238();  
    virtual void unk240();  
    virtual void unk248();  
    virtual void unk250();  
    virtual void unk258();  
    virtual void unk260();  
    virtual void unk268();  
    virtual bool unk270();                     
    virtual void unk278();  
    virtual void unk280();  
    virtual void unk288();  
    virtual void unk290();  
    virtual void unk298();  
    virtual void unk2a0();  
    virtual void unk2a8();  
    virtual void unk2b0();  
    virtual void unk2b8();  
    virtual void unk2c0();  
    virtual void unk2c8();  
    virtual void unk2d0();  
    virtual void unk2d8();  
    virtual RelatedObject_140d94090* unk2e0(); 

    uint8_t unused08[0x2c8];  
    uint32_t flags;           
    uint8_t unused2d4[0x2c];  
    void* target;             
};

extern void* DAT_1459d6fd0;
extern void* DAT_145aa4388;

bool FUN_1402c21f0(void* arg);
bool FUN_140eb99d0(void* arg, uint32_t value);
FlagsObject_140d94090* FUN_140eb99b0(void* arg);
void FUN_140e3a7d0(void* target, Object_140d94090* self, uint32_t a, uint32_t b, uint64_t c, uint64_t d);

void FUN_140d94090(Object_140d94090* self, uint32_t arg, bool flag)
{
    if (self->unk2e0() != 0)
    {
        RelatedObject_140d94090* related = self->unk2e0();
        bool blocked;
        if (related->unkB0 != 0)
            blocked = FUN_1402c21f0(related->unkB0);
        else
            blocked = ((uint8_t)(related->flags >> 5) & 1) != 0;
        if (blocked)
            return;
    }

    if (self == DAT_1459d6fd0)
    {
        if (FUN_140eb99d0(DAT_145aa4388, 0))
        {
            FlagsObject_140d94090* flagsObj = FUN_140eb99b0(DAT_145aa4388);
            if (((uint8_t)(flagsObj->flags >> 2) & 1) == 0)
                return;
        }
    }

    self->flags |= 0x1000000;
    if (self->target != 0)
    {
        if (!self->unk270() || flag)
            FUN_140e3a7d0(self->target, self, 7, arg, 0, 0);
    }
}
}   // namespace f4m_140d94090

// @f4 0x140d94650
namespace f4m_140d94650 {
extern "C" void* FUN_140e72d50(void* self);

extern "C" void FUN_140d94650(void* self, uint8_t flag)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x300);
    if (obj == nullptr) {
        return;
    }
    uint8_t* result = static_cast<uint8_t*>(FUN_140e72d50(obj));
    if (result == nullptr) {
        return;
    }
    uint32_t* field = reinterpret_cast<uint32_t*>(result + 0x300);
    if (flag != 0) {
        *field |= 0x800U;
    } else {
        *field &= 0xFFFFF7FFU;
    }
}
}   // namespace f4m_140d94650

// @f4 0x140d946a0
namespace f4m_140d946a0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned saved;
  MemoryContext(unsigned id) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
  ~MemoryContext() { DAT_146a8c9c0 = saved; }
};
class Actor;
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  template <class H>
  explicit NiPointer(
      const H &handle) throw(); // Q14: nonthrowing during dialogue cleanup
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &rhs) { value = rhs.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class HandleManager;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
class TESPackage : public TESForm {
public:
  struct {
    unsigned iFlags;
    char cPackType;
  } PackData;
};
class DialoguePackage : public TESPackage {
public:
  ActorHandle
  FUN_140f52fe0() throw(); // Q14: nonthrowing during dialogue cleanup
  ActorHandle
  FUN_140f53000() throw(); // Q14: nonthrowing during dialogue cleanup
};
class AIProcess {
public:
  char state[0x18];
  struct {
    void *data;
    TESPackage *pPackage;
  } CurrentPackage;
  void ClearDialogHeadTrackTarget(
      Actor *, bool) throw(); // Q14: nonthrowing during dialogue cleanup
  void
  ClearLipAnim(Actor *) throw(); // Q14: nonthrowing during dialogue cleanup
  bool
  StopCurrentIdle(Actor &, bool,
                  bool) throw(); // Q14: nonthrowing during dialogue cleanup
  void ClearRunOncePackage(
      Actor &) throw(); // Q14: nonthrowing during dialogue cleanup
  void LoadPackageFromExtraData(
      Actor *) throw(); // Q14: nonthrowing during dialogue cleanup
  enum HEAD_TRACK_TYPE { DialogueTarget = 3 };
  ObjectRefHandle GetCurrentHeadTrackTarget(HEAD_TRACK_TYPE) const
      throw(); // Q14: nonthrowing during dialogue cleanup
  void SetDefaultHeadTrackTarget(
      Actor *,
      TESObjectREFR *) throw(); // Q14: nonthrowing during dialogue cleanup
};
extern TESPackage *
FUN_140e72bb0(AIProcess *) throw(); // Q14: nonthrowing during dialogue cleanup
class Actor : public TESObjectREFR {
public:
  char actorState[0x2d4 - sizeof(TESObjectREFR)];
  float fUpdateTargetTimer;
  char packageState[0x300 - 0x2d8];
  AIProcess *pCurrentProcess;
  char processState[0x43c - 0x308];
  unsigned uiFlags;
  bool TestBit(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
  virtual void EndDialogue();
};
class PlayerCharacter : public Actor {
public:
  char playerState[0x9f8 - sizeof(Actor)];
  DialoguePackage *pClosestConversation;
};
template <class T>
template <class H>
NiPointer<T>::NiPointer(const H &handle) throw() : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                     *this);
}
extern PlayerCharacter *DAT_145aa4388;
// src: PC_PDB_2019 0x140d946a0
void Actor::EndDialogue() {
  MemoryContext context(0x72);
  if (!pCurrentProcess)
    return;
  bool runOnce = true;
  TESPackage *package = FUN_140e72bb0(pCurrentProcess);
  if (!package || package->PackData.cPackType != 0x1c) {
    runOnce = false;
    package = pCurrentProcess->CurrentPackage.pPackage;
  }
  if (package && package->PackData.cPackType == 0x1c) {
    DialoguePackage *dialogue = static_cast<DialoguePackage *>(package);
    ActorHandle htaract = dialogue->FUN_140f52fe0();
    ActorHandle hconact = dialogue->FUN_140f53000();
    NiPointer<Actor> sptaract;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
        htaract, sptaract);
    NiPointer<Actor> spconact;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
        hconact, spconact);
    if (this == spconact.ptr && sptaract.ptr->pCurrentProcess &&
        sptaract.ptr->pCurrentProcess->CurrentPackage.pPackage == package)
      return;
    if (package == DAT_145aa4388->pClosestConversation)
      DAT_145aa4388->pClosestConversation = 0;
    pCurrentProcess->ClearDialogHeadTrackTarget(this, true);
    if (TestBit(4))
      uiFlags &= ~16u;
    fUpdateTargetTimer = 1.0f;
    pCurrentProcess->ClearLipAnim(this);
    pCurrentProcess->StopCurrentIdle(*this, false, true);
    if (runOnce)
      pCurrentProcess->ClearRunOncePackage(*this);
    else
      pCurrentProcess->LoadPackageFromExtraData(this);
  } else if (pCurrentProcess) {
    NiPointer<TESObjectREFR> spdialogHeadTarget(
        pCurrentProcess->GetCurrentHeadTrackTarget(AIProcess::DialogueTarget));
    pCurrentProcess->ClearDialogHeadTrackTarget(this, true);
    pCurrentProcess->SetDefaultHeadTrackTarget(this, spdialogHeadTarget.ptr);
    fUpdateTargetTimer = 1.0f;
  }
}
}   // namespace f4m_140d946a0

// @f4 0x140d94950
namespace f4m_140d94950 {
void FUN_14000a8a0(uint32_t*, char*);
void FUN_140e2a2a0(char*, char*, uint32_t*);
extern uint32_t DAT_1438cce04;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140d94950(char* arg0, char* arg1)
{
    uint32_t out1;
    char* value1 = *reinterpret_cast<char**>(arg1);
    (*reinterpret_cast<void (***)(char*, uint32_t)>(arg1))[13](arg1, 0x80000000);
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg1 + 0x28));
    if ((value3 & 0x3FF) == 0) {
        uint32_t value5 = DAT_1438cce04;
        out1 = value5;
    } else {
        FUN_14000a8a0(&out1, arg1);
    }
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x300));
    FUN_140e2a2a0(value7, arg0, &out1);
    return arg1;
}
}   // namespace f4m_140d94950
