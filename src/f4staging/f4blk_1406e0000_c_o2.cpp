// src/f4staging/f4blk_1406e0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>

// @f4 0x1406ec000
namespace f4m_1406ec000 {
// src: RTTI .?AVBGSProcedurePatrol@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedurePatrol {
public:
    virtual uint32_t FUN_1406ec000();  // vtable slot 17
};

// Returns the constant 7 for this class.
uint32_t BGSProcedurePatrol::FUN_1406ec000()
{
    return 7;
}
}   // namespace f4m_1406ec000

// @f4 0x1406ec220
namespace f4m_1406ec220 {
// A form; bit 13 of its flags is tested here.
class TESForm {
public:
    virtual void Unk00() throw();

    bool IsDisabled() const throw() { return (flags >> 13) & 1; }

    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    uint64_t unk18;
};

// The counted part of an object that handles can refer to; the low ten bits of the count are the holders.
class BSHandleRefObject {
public:
    virtual void Unk00() throw();
    virtual void DeleteThis() throw();

    void DecRef() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

// src: RTTI
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A handle to a reference.
struct ObjectRefHandle {
    ObjectRefHandle() throw() {}
    ObjectRefHandle(const ObjectRefHandle& other) throw() : value(other.value) {}

    uint32_t value;
};

// What a patrol is walking.
struct PatrolTarget {
    bool FUN_140f57860() throw();
    ObjectRefHandle FUN_140f57870() throw();
};

struct PatrolState {
    uint64_t unk00;
    uint64_t unk08;
    PatrolTarget* target;
};

struct ProcedureData {
    uint64_t unk00;
    PatrolState* state;
};

// Where the procedure reports what it will act on.
struct ProcedureResult {
    void FUN_140716f90(ObjectRefHandle handle) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    bool usable;
};

bool FUN_14000ab60(const ObjectRefHandle* handle, TESObjectREFR** reference) throw();

// The reference a handle stands for, with one count taken on it; null when it is gone.
inline TESObjectREFR* Resolve(const ObjectRefHandle& handle) throw()
{
    TESObjectREFR* reference = 0;
    FUN_14000ab60(&handle, &reference);
    return reference;
}
bool FUN_14040ee40(TESObjectREFR* reference) throw();

// src: RTTI
class BGSProcedurePatrol {
public:
    virtual void Slot00() throw();
    virtual void Slot01() throw();
    virtual void Slot02() throw();
    virtual void Slot03() throw();
    virtual void Slot04() throw();
    virtual void Slot05() throw();
    virtual void Slot06() throw();
    virtual void Slot07() throw();
    virtual void Slot08() throw();
    virtual void Prepare(ProcedureData* data) throw();
    virtual void FUN_1406ec220(ProcedureData* data, ProcedureResult* result) throw();
};

// Reports the reference the patrol is at; it counts as unusable when it is disabled.
void BGSProcedurePatrol::FUN_1406ec220(ProcedureData* data, ProcedureResult* result) throw()
{
    PatrolState* state = data->state;
    if (!state->target->FUN_140f57860()) {
        Prepare(data);
    }
    ObjectRefHandle handle = state->target->FUN_140f57870();
    TESObjectREFR* reference = Resolve(handle);
    if (reference) {
        result->FUN_140716f90(handle);
        if (FUN_14040ee40(reference) && reference->IsDisabled()) {
            result->usable = false;
        }
        reference->DecRef();
    }
}
}   // namespace f4m_1406ec220

// @f4 0x1406ec2e0
namespace f4m_1406ec2e0 {
class Actor;
class BGSPackageDataList;
class BGSProcessContext;
class TESObjectCELL : public TESForm {
public:
  bool TestFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
};
class TESFurniture : public TESForm {
public:
  bool CanSleepOn();
};
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0x88];
  TESObjectCELL *pParentCell;
  char transform[0x20];
  TESForm *pObjectReference;
  bool TestFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
  bool IsMarker() const;
  bool IsFurniture() const;
  unsigned SetFirstFreeMarkerUsed(Actor &, bool);
};
template <int I, int A> class BSUntypedPointerHandle {};
template <class T, class Base = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle(const BSPointerHandle &rhs) : value(rhs.value) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  explicit NiPointer(const RefHandle &handle);
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void reset() {
    if (ptr) {
      NiPointer previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  T *operator->() const { return ptr; }
  operator T *() const { return ptr; }
  NiPointer &operator=(T *apObject) {
    T *pold = ptr;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      ptr = apObject;
      if (pold)
        pold->Release();
    }
    return *this;
  }
};
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];
// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->m_uiRefCount) >> 11) !=
            iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.ptr != 0;
}
template <>
inline NiPointer<TESObjectREFR>::NiPointer(const RefHandle &handle) : ptr(0) {
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(handle,
                                                                  *this);
}
class AIProcess {
public:
  RefHandle FUN_140e75370() const;
};
extern bool FUN_14000aef0(const RefHandle &);
enum FLY_STATE { kFlyCruising = 2 };
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0xe8];
  AIProcess *pCurrentProcess;
  bool CanUseMount() const;
  void FindHorsetoRideOnLoad();
  void StartFlight(FLY_STATE);
  void UseFurniture(TESObjectREFR *furniture, unsigned index) {
    struct Methods {
      void *preceding[205];
      void (*useFurniture)(Actor *, TESObjectREFR *, unsigned);
    };
    (*reinterpret_cast<Methods **>(this))->useFurniture(this, furniture, index);
  }
};
extern bool FUN_140d71a40(const Actor *);
extern bool FUN_140daf800(const Actor *);
class PatrolActorPackageData {
public:
  RefHandle GetCurrentReference();
  bool QHasPatrolPoints() const;
};
struct PackageTarget;
class IAITarget {
public:
  char policy[0x18];
  PackageTarget *pTarget;
};
extern void FUN_140729620(PackageTarget *, int);
extern void FUN_1407296a0(PackageTarget *, TESObjectREFR *);
class IProcedureTreeExecState {};
class BGSProcedureSitSleepExecState : public IProcedureTreeExecState {
public:
  void InitSleep(IAITarget *);
  void InitSit(IAITarget *);
};
extern void FUN_1406be890(IProcedureTreeExecState *);
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
struct ExecStateCreator {
  virtual void dummy();
  virtual IProcedureTreeExecState *Create();
};

template <class T> struct Entry {
  BSStringPool::Entry *key;
  T *value;
  Entry *next;
};
template <class T, unsigned N> struct FactoryManager {
  char pad0[0xc];
  unsigned capacity;
  char pad10[8];
  Entry<T> *sentinel;
  Entry<T> local[N];
  Entry<T> *entries;

  __forceinline Entry<T> *Find(const BSFixedString &name) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, (unsigned __int64)name.pData, 0);
    Entry<T> *found = 0;
    if (entries) {
      Entry<T> *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key == name.pData) {
            found = e;
            break;
          }
          e = e->next;
          if (!e)
            break;
        } while (e != sentinel);
      }
    }
    return found;
  }
};
extern FactoryManager<ExecStateCreator, 256> &FUN_1406bf130();
extern BSFixedString DAT_145a031f8;
struct BGSProcedurePatrolExecState {
  char treeState[0x10];
  PatrolActorPackageData *pPatrolData;
  void *pIdleMarkerState;
  BGSProcedureSitSleepExecState *pSitSleepState;
  IAITarget furniture;
  char travelState[0x32];
  bool bStartFlight;
};
struct BGSProcessContextData {
  Actor *pActor;
  void *pPackage;
  BGSPackageDataList *pPackageDataList;
  char processState[0x1c];
  bool initPose;
};
class BGSProcessContext {
public:
  BGSProcessContextData *pData;
  BGSProcedurePatrolExecState *pExecState;
  Actor &GetActor() const { return *pData->pActor; }
  BGSPackageDataList &GetPackageDataList() const {
    return *pData->pPackageDataList;
  }
};
struct IPackageData {
  virtual ~IPackageData();
  bool bInitialized : 1;
  bool bValue : 1;
};
class BGSProcedureBase {
public:
  class ParameterArray {
  public:
    void *pParams;
  };
  virtual ~BGSProcedureBase();
  virtual void procVf1();
  virtual void procVf2();
  virtual void procVf3();
  virtual void procVf4();
  virtual void procVf5();
  virtual void procVf6();
  virtual void procVf7();
  virtual void procVf8();
  virtual void StartProcedure(BGSProcessContext &arContext) const;
  ParameterArray Params;
};
extern IPackageData *FUN_1406c09e0(const BGSProcedureBase::ParameterArray *,
                                   unsigned, BGSPackageDataList &);
class BGSProcedurePatrol : public BGSProcedureBase {
public:
  virtual void InitActorAnimPose(BGSProcessContext &) const throw();
};

// src: PC_PDB_2019 0x1406ec2e0
void BGSProcedurePatrol::InitActorAnimPose(BGSProcessContext &arContext) const
    throw() {
  BGSProcedurePatrolExecState *state = arContext.pExecState;
  Actor *actor = arContext.pData->pActor;
  if (!arContext.pData->initPose)
    return;
  if (!state->pPatrolData->QHasPatrolPoints())
    StartProcedure(arContext);
  IPackageData *ride =
      FUN_1406c09e0(&Params, 4, arContext.GetPackageDataList());
  if ((ride ? ride->bValue : false) && actor->CanUseMount())
    actor->FindHorsetoRideOnLoad();
  state->bStartFlight = false;
  NiPointer<TESObjectREFR> sppatrolDestination(
      state->pPatrolData->GetCurrentReference());
  if (sppatrolDestination.ptr) {
    TESObjectREFR *destination = sppatrolDestination.ptr;
    TESObjectCELL *cell = actor->pParentCell;
    AIProcess *process = actor->pCurrentProcess;
    bool skyCell = FUN_140d71a40(actor) && cell ? cell->TestFlag(13) : false;
    bool inFurniture = FUN_140d71a40(actor) && process
                           ? FUN_14000aef0(process->FUN_140e75370())
                           : false;
    if ((destination->IsMarker() && destination->TestFlag(13)) ||
        (skyCell && !inFurniture)) {
      state->bStartFlight = true;
      actor->StartFlight(kFlyCruising);
    } else if (destination->IsFurniture() && !FUN_140daf800(actor)) {
      unsigned marker =
          destination->SetFirstFreeMarkerUsed(arContext.GetActor(), true);
      if (marker != ~0u) {
        FUN_1406be890(state->pSitSleepState);
        TESFurniture *furniture =
            static_cast<TESFurniture *>(destination->pObjectReference);
        IProcedureTreeExecState *newState = 0;
        Entry<ExecStateCreator> *entry = FUN_1406bf130().Find(DAT_145a031f8);
        if (entry && entry->value)
          newState = entry->value->Create();
        state->pSitSleepState =
            static_cast<BGSProcedureSitSleepExecState *>(newState);
        PackageTarget *target = state->furniture.pTarget;
        FUN_140729620(target, 0);
        FUN_1407296a0(target, destination);
        if (furniture->CanSleepOn())
          state->pSitSleepState->InitSleep(&state->furniture);
        else
          state->pSitSleepState->InitSit(&state->furniture);
        arContext.pData->pActor->UseFurniture(destination, marker);
      }
    }
  }
}
}   // namespace f4m_1406ec2e0

// @f4 0x1406ec590
namespace f4m_1406ec590 {
struct Result_1406ec590
{
    uint64_t unk00;
    uint8_t flags;
};

struct Worker_1406ec590
{
    uint8_t unk00[0x300];
    uint64_t unk300;
};

struct Inner_1406ec590
{
    Worker_1406ec590* worker;
    uint8_t unk08[8];
    void* selector;
};

struct Other_1406ec590
{
    uint8_t unk00[0x79];
    uint8_t flag79;
};

struct Context_1406ec590
{
    Inner_1406ec590* inner;
    Other_1406ec590* other;
};

struct Source_1406ec590
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" Result_1406ec590* FUN_1406c09e0(void* buffer, int type, void* selector);
extern "C" int FUN_140db8920(Worker_1406ec590* worker);
extern "C" void FUN_1406ef080(Source_1406ec590* source, Context_1406ec590* context);
extern "C" void FUN_1406ec780(Source_1406ec590* source, Context_1406ec590* context);
extern "C" void FUN_1406efd40(Source_1406ec590* source, Context_1406ec590* context);

// src: PC_PDB_2019 0x1406ec590
void FUN_1406ec590(Source_1406ec590* source, Context_1406ec590* context)
{
    Inner_1406ec590* inner = context->inner;
    void* selector = inner->selector;
    Worker_1406ec590* worker = inner->worker;

    Result_1406ec590* result = FUN_1406c09e0(&source->unk08, 5, selector);
    uint8_t flag;
    if (result != 0)
        flag = (result->flags >> 1) & 1;
    else
        flag = 0;

    Other_1406ec590* other = context->other;
    if (flag == 0) {
        if (worker->unk300 == 0)
            return;
        int kind = FUN_140db8920(worker);
        if (kind < 0)
            return;
        if (kind > 1) {
            if (kind > 3)
                return;
            if (other->flag79 != 0)
                return;
            FUN_1406ef080(source, context);
        } else {
            FUN_1406ec780(source, context);
        }
    } else {
        if (other->flag79 != 0)
            return;
        FUN_1406efd40(source, context);
    }
}
}   // namespace f4m_1406ec590

// @f4 0x1406ec650
namespace f4m_1406ec650 {
class BGSProcedurePatrol; // src: RTTI
class IProcedure;         // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* FUN_141b41d40( BSFixedString* outStr, const char* text );
extern "C" void           FUN_141b41fc0( BSFixedString* dst, const BSFixedString* src );
extern "C" void           FUN_141b41e60( BSFixedString* str );
extern "C" void           FUN_141b10830( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           FUN_140010200(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void FUN_140012400( ProcedureFactoryTable* table );
extern "C" int  FUN_142936bcc( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    FUN_141b41fc0( this, FUN_141b41d40( &temp, text ) );
    FUN_141b41e60( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedurePatrol, IProcedure>       ProcedurePatrolCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a031c0;
extern "C" uint64_t      DAT_145a05700;
extern "C" uint32_t      DAT_145a05708;
extern "C" void          DAT_142bbb390();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedurePatrolFactory() // src: RTTI
{
    DAT_145a031c0.Assign( "Patrol" );

    if ( ( DAT_145a05708 & 1 ) == 0 )
    {
        DAT_145a05708 |= 1;
        void* self = new ( &DAT_145a05700 )
            AutoRegisterFactory<ProcedurePatrolCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a031c0.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a031c0, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a05700 ) AutoRegisterCreator<BGSProcedurePatrol, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bbb390 );
    }
}
}   // namespace f4m_1406ec650
