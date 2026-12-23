// src/f4staging/f4blk_140330000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14033d320
namespace f4m_14033d320 {
// src: PC_PDB_2019 0x14033d320

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern void* DAT_142c7dee0[];
extern void* DAT_142c7dee1[];
extern float DAT_1436e4a40;
extern float DAT_1436e4a58;
class TESObjectREFR;
extern TESObjectREFR* DAT_1459d6fd0;
class TaskQueueInterface;
extern TaskQueueInterface* DAT_145ac64f0;

void* AllocateDefaultAlignedBytes(uint64_t auiSize);
class TaskQueueInterface;
void FUN_140d5fe90(TaskQueueInterface* apQueue, TESObjectREFR* apRef);

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

template<int A, int B> class BSUntypedPointerHandle;

template<class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle
{
public:
    BSPointerHandle() : uiHandle(0) {}
    BSPointerHandle(const BSPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}
    BSPointerHandle& operator=(const BSPointerHandle& aRhs) { uiHandle = aRhs.uiHandle; return *this; }
    uint32_t uiHandle;
};

class NiAVObject;

class DoorTeleportData
{
public:
    void* pLinkedDoor;
    char pad08[0x24 - 0x08];
    uint8_t cFlags;
};

class TESForm
{
public:
    char pad00[0x10];
    uint32_t iFormFlags;
    uint32_t iFormID;
};

class TESObjectREFR
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v00a();
    virtual void v00b();
    virtual void v00c();
    virtual void v00d();
    virtual void v00e();
    virtual void v00f();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v01a();
    virtual void v01b();
    virtual void v01c();
    virtual void v01d();
    virtual void v01e();
    virtual void v01f();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v02a();
    virtual void v02b();
    virtual void v02c();
    virtual void v02d();
    virtual void v02e();
    virtual void v02f();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v03a();
    virtual void v03b();
    virtual void v03c();
    virtual void v03d();
    virtual void v03e();
    virtual void v03f();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v04a();
    virtual void v04b();
    virtual void v04c();
    virtual void v04d();
    virtual void v04e();
    virtual void v04f();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v05a();
    virtual void v05b();
    virtual void v05c();
    virtual void v05d();
    virtual void v05e();
    virtual void v05f();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v06a();
    virtual void v06b();
    virtual void v06c();
    virtual void v06d();
    virtual void v06e();
    virtual void v06f();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v07a();
    virtual void v07b();
    virtual void v07c();
    virtual void v07d();
    virtual void v07e();
    virtual void v07f();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v08a();
    virtual void v08b();
    virtual NiAVObject* Get3D() const;

    DoorTeleportData* GetTeleport() const;
    BSPointerHandle<TESObjectREFR> GetHandle();

    char pad08[0x14 - 0x08];
    uint32_t iFormID;
    char pad18[0xe0 - 0x18];
    TESForm* pObjectReference;
};

class TaskQueueInterface
{
public:
    void QueueAlertActorsToDoorOpen(TESObjectREFR* apDoor);
};

class IFadeDoneCallback;

namespace SendUIMessage
{
    void StartLoadingScreenFade(bool abFadeIn, float afFadeTime, IFadeDoneCallback* apCallback, float afDelay);
}

namespace BSPrecomputedVisibility
{
    namespace DoorStateData
    {
        void SetDoorIDOpen(uint32_t auiDoorID, bool abOpen);
    }
}

class BGSOpenCloseForm
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void HandleOpenFinish(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef);
    static void HandleActivate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef);
};

class TESObjectDOORBase
{
public:
    virtual ~TESObjectDOORBase();
    char pad08[0xc8 - 0x08];
};

class TESObjectDOOR;

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    uint32_t uiRefCount;
};

struct FadeVtable
{
    FadeVtable() {}
    void** pVtable;
};

class IFadeDoneCallback : public FadeVtable, public BSIntrusiveRefCounted
{
public:
    static void* operator new(size_t auiSize) { return AllocateDefaultAlignedBytes(auiSize); }
    IFadeDoneCallback(void** apVtable) { pVtable = apVtable; }
};

class NormalDoorFadeCallback : public IFadeDoneCallback
{
public:
    NormalDoorFadeCallback(TESObjectDOOR* apDoor, const BSPointerHandle<TESObjectREFR>& ahRef) : IFadeDoneCallback(DAT_142c7dee0), pDoor(apDoor), hRef(ahRef) {}
    TESObjectDOOR* pDoor;
    BSPointerHandle<TESObjectREFR> hRef;
};

class TESObjectDOOR : public TESObjectDOORBase, public BGSOpenCloseForm
{
public:
    virtual void HandleOpenFinish(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef);
    void HandlePlayerTeleport(BSPointerHandle<TESObjectREFR> ahRef);

    char padd0[0x130 - 0xd0];
    uint8_t cFlags;
};

inline bool IsFlagSet4(uint32_t auiFlags) { return (auiFlags >> 4) & 1; }

void TESObjectDOOR::HandleOpenFinish(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef)
{
    MemoryContextScope ctx(0x66);
    if (!apItemActivated)
        return;
    if (apItemActivated->GetTeleport() && !apItemActivated->GetTeleport()->pLinkedDoor) {
        BGSOpenCloseForm::HandleActivate(apItemActivated, apActionRef);
        if (apActionRef && apActionRef == DAT_1459d6fd0) {
            BSPointerHandle<TESObjectREFR> href = apItemActivated->GetHandle();
            if (!(cFlags & 2) && !(apItemActivated->GetTeleport()->cFlags & 2)) {
                SendUIMessage::StartLoadingScreenFade(true, DAT_1436e4a58, new NormalDoorFadeCallback(this, href), DAT_1436e4a40);
            } else {
                HandlePlayerTeleport(href);
            }
        } else if (apItemActivated->Get3D()) {
            FUN_140d5fe90(DAT_145ac64f0, apItemActivated);
        }
    }
    if (apItemActivated->Get3D() && !IsFlagSet4(apItemActivated->pObjectReference->iFormFlags))
        BSPrecomputedVisibility::DoorStateData::SetDoorIDOpen(apItemActivated->iFormID, true);
}
}   // namespace f4m_14033d320

// @f4 0x14033dbb0
namespace f4m_14033dbb0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class AIProcess {
public:
  void SetLastTimeProcessed(float afTime, bool aAffectMovement) throw();
};
class TESForm {
public:
  virtual ~TESForm();
  virtual void Unk1();
  virtual void Unk2();
  virtual void Unk3();
  virtual void Unk4();
  virtual void Unk5();
  virtual void Unk6();
  virtual void Unk7();
  virtual void Unk8();
  virtual void Unk9();
  virtual void Unk10();
  virtual void Unk11();
  virtual void Unk12();
  virtual void Unk13();
  virtual void Unk14();
  virtual void Unk15();
  virtual void Unk16();
  virtual void Unk17();
  virtual void Unk18();
  virtual void Unk19();
  virtual void Unk20();
  virtual void Unk21();
  virtual void Unk22();
  virtual void Unk23();
  virtual void Unk24();
  virtual void Unk25();
  virtual void Unk26();
  virtual void Unk27();
  virtual void Unk28();
  virtual void Unk29();
  virtual void Unk30();
  virtual void Unk31();
  virtual void Unk32();
  virtual void Unk33();
  virtual void Unk34();
  virtual void Unk35();
  virtual void Unk36();
  virtual void Unk37();
  virtual void Unk38();
  virtual void Unk39();
  virtual void Unk40();
  virtual void Unk41();
  virtual void Unk42();
  virtual void Unk43();
  virtual void Unk44();
  virtual void Unk45();
  virtual void Unk46();
  virtual void Unk47();
  virtual void Unk48();
  virtual void Unk49();
  virtual void Unk50();
  virtual void Unk51();
  virtual void Unk52();
  virtual void Unk53();
  virtual void Unk54();
  virtual void Unk55();
  virtual void Unk56();
  virtual void Unk57();
  virtual void Unk58();
  virtual void Unk59();
  virtual void Unk60();
  virtual void Unk61();
  virtual void Unk62();
  virtual void Unk63();
  virtual void Unk64();
  virtual void Unk65();
  virtual void Unk66();
  virtual void Unk67();
  virtual void Unk68();
  virtual void Unk69();
  virtual void Unk70();
  virtual void Unk71();
  virtual void Unk72();
  virtual void Unk73();
  virtual void Unk74();
  virtual void Unk75();
  virtual void Unk76();
  virtual void Unk77();
  virtual void Unk78();
  virtual void Unk79();
  virtual void Unk80();
  virtual void Unk81();
  virtual void Unk82();
  virtual void Unk83();
  virtual void Unk84();
  virtual void Unk85();
  virtual void Unk86();
  virtual void Unk87();
  virtual void Unk88();
  virtual void Unk89();
  virtual void Unk90();
  virtual void Unk91();
  virtual void Unk92();
  virtual void Unk93();
  virtual void Unk94();
  virtual void Unk95();
  virtual void Unk96();
  virtual void Unk97();
  virtual void Unk98();
  virtual void Unk99();
  virtual void Unk100();
  virtual void Unk101();
  virtual void Unk102();
  virtual void Unk103();
  virtual void Unk104();
  virtual void Unk105();
  virtual void Unk106();
  virtual void Unk107();
  virtual void Unk108();
  virtual void Unk109();
  virtual void Unk110();
  virtual void Unk111();
  virtual void Unk112();
  virtual void Unk113();
  virtual void Unk114();
  virtual void Unk115();
  virtual void Unk116();
  virtual void Unk117();
  virtual void Unk118();
  virtual void Unk119();
  virtual void Unk120();
  virtual void Unk121();
  virtual void Unk122();
  virtual void Unk123();
  virtual void Unk124();
  virtual void Unk125();
  virtual void Unk126();
  virtual void Unk127();
  virtual void Unk128();
  virtual void Unk129();
  virtual void Unk130();
  virtual void Unk131();
  virtual void Unk132();
  virtual void Unk133();
  virtual void Unk134();
  virtual void Unk135();
  virtual void Unk136();
  virtual void Unk137();
  virtual void Unk138();
  virtual void Unk139();
  virtual void Unk140();
  virtual void Unk141();
  virtual void Unk142();
  virtual void Unk143();
  virtual void Unk144();
  virtual void Unk145();
  virtual void Unk146();
  virtual void Unk147();
  virtual void Unk148();
  virtual void Unk149();
  virtual void Unk150();
  virtual void Unk151();
  virtual void Unk152();
  virtual void Unk153();
  virtual void Unk154();
  virtual void Unk155();
  virtual void Unk156();
  virtual void Unk157();
  virtual void Unk158();
  virtual void Unk159();
  virtual void Unk160();
  virtual void Unk161();
  virtual void Unk162();
  virtual void Unk163();
  virtual void Unk164();
  virtual void Unk165();
  virtual void Unk166();
  virtual void Unk167();
  virtual void Unk168();
  virtual void Unk169();
  virtual void Unk170();
  virtual void Unk171();
  virtual void Unk172();
  virtual void Unk173();
  virtual void Unk174();
  virtual void Unk175();
  virtual void Unk176();
  virtual void Unk177();
  virtual void Unk178();
  virtual void Unk179();
  virtual void Unk180();
  virtual void Unk181();
  virtual void Unk182();
  virtual void Unk183();
  virtual void Unk184();
  virtual void Unk185();
  virtual void Unk186();
  virtual void Unk187();
  virtual void Unk188();
  virtual void Unk189();
  virtual void Unk190();
  virtual void Unk191();
  virtual void Unk192();
  virtual void Unk193();
  virtual void Unk194();
  virtual void Unk195();
  virtual void Unk196();
  virtual void Unk197();
  virtual void Unk198();
  virtual void Unk199();
  virtual void Unk200();
  virtual void Unk201();
  virtual void Unk202();
  virtual void Unk203();
  virtual void Unk204();
  virtual void Unk205();
  virtual void Unk206();
  virtual void Unk207();
  virtual void Unk208();
  virtual void Unk209();
  virtual void Unk210();
  virtual void Unk211();
  virtual void Unk212();
  virtual void Unk213();
  virtual void Unk214();
  virtual void Unk215();
  virtual void Unk216();
  virtual void Unk217();
  virtual void Unk218();
  virtual void Unk219();
  virtual void Unk220();
  virtual void Unk221();
  virtual void Unk222();
  virtual void Unk223();
  virtual void Unk224();
  virtual void Unk225();
  virtual void Unk226();
  virtual void Unk227();
  virtual void Unk228();
  virtual void Unk229();
  virtual void Unk230();
  virtual void Unk231();
  virtual void Unk232();
  virtual void Unk233();
  virtual void Unk234();
  virtual void Unk235();
  virtual void Unk236();
  virtual void Unk237();
  virtual void Unk238();
  virtual void Unk239();
  virtual void Unk240();
  virtual void Unk241();
  virtual void Unk242();
  virtual void Unk243();
  virtual void Unk244();
  virtual void Unk245();
  virtual void Unk246();
  virtual void Unk247();
  virtual void Unk248();
  virtual void Unk249();
  virtual void Unk250();
  virtual void Unk251();
  virtual void Unk252();
  virtual void Unk253();
  virtual bool IsInCombat() const;
  virtual void UpdateCombat();
  virtual void StopCombat();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refrData[0x300 - 0x30];
};
class Actor : public TESObjectREFR {
public:
  AIProcess *currentProcess;
  void StopMoving(float afDecelerationMult) throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  T *operator->() const { return ptr; }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = ptr;
    if (pold != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->refCount);
      ptr = apObject;
      if (pold)
        pold->Release();
    }
    return *this;
  }
  operator T *() const { return ptr; }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &h) : value(h.value) {}
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
};
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex) {
      aHandle.value = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}
class Calendar;
extern float FUN_140d1dae0(const Calendar *self) throw();
class ProcessLists;
extern void FUN_140f0b9b0(ProcessLists *self, Actor *apActor, void *aReturnArray) throw();
extern void FUN_141b111f0(BSTArrayHeapAllocator *) throw();
extern void FUN_141b10fd0(BSTArrayHeapAllocator *) throw();
extern void FUN_141b10d00(BSTArrayBase *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator *) throw();
extern ProcessLists *DAT_1458cee98;
extern Actor *DAT_145aa4388;
extern Calendar *DAT_1458d0ac0;
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct ScopedMemoryContext {
  unsigned previous;
  ScopedMemoryContext(unsigned context) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = previous; }
};

struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() throw() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *current;
  explicit BSTArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  BSTArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return current != other.current;
  }
};
template <class T> struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
  typedef BSTArrayIterator<T> Iterator;
  HeapArray() throw() {
    FUN_141b10fd0(this);
    FUN_141b10d00(this);
  }
  ~HeapArray() throw() {
    if (data) {
      FUN_141b111f0(this);
      size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
  }
  Iterator begin() const {
    T *first = static_cast<T *>(data);
    if (!size)
      first = nullptr;
    return Iterator(first);
  }
  Iterator end() const {
    T *last;
    if (!size)
      last = nullptr;
    else
      last = static_cast<T *>(data) + size;
    return Iterator(last);
  }
};

class TESObjectDOOR {
public:
  static void PlayerPullFollower();
};

// src: PC_PDB_2019 0x14033dbb0
void TESObjectDOOR::PlayerPullFollower() {
  ScopedMemoryContext context(102);
  HeapArray<BSPointerHandle<Actor> > followersA;
  FUN_140f0b9b0(DAT_1458cee98, DAT_145aa4388, &followersA);
  for (BSPointerHandle<Actor> it : followersA) {
    NiPointer<Actor> spfollower;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(it, spfollower);
    if (spfollower) {
      if (spfollower->IsInCombat())
        spfollower->StopCombat();
      spfollower->StopMoving(1.0f);
      AIProcess *process = spfollower->currentProcess;
      if (process)
        process->SetLastTimeProcessed(FUN_140d1dae0(DAT_1458d0ac0) - 1.0f, true);
    }
  }
}
}   // namespace f4m_14033dbb0
