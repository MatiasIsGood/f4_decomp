// src/f4staging/f4blk_140f00000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140f0d1d0
namespace f4m_140f0d1d0 {
// src: PC_PDB_2019 0x140f0d1d0

class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
	long DecRefCount() { long c = _InterlockedDecrement(&m_uiRefCount); if (c == 0) DeleteThis(); return c; }
	volatile long m_uiRefCount;  // 08
};

class NiAVObject : public NiRefObject
{
public:
};

extern float DAT_145b5b6d0;
class AIProcess
{
public:
	void CheckForExpiredDetectionEvent();
	void CalculateLightValue(class Actor* apActor, bool abFlag);
	void ResolveEquipmentQueue(class Actor* apActor);
};

class hknpBSWorld
{
public:
	static void DeferPhysicsCommands(bool abDefer);
};

class Actor
{
public:
	virtual void vf000();
	virtual void vf001();
	virtual void vf002();
	virtual void vf003();
	virtual void vf004();
	virtual void vf005();
	virtual void vf006();
	virtual void vf007();
	virtual void vf008();
	virtual void vf009();
	virtual void vf010();
	virtual void vf011();
	virtual void vf012();
	virtual void vf013();
	virtual void vf014();
	virtual void vf015();
	virtual void vf016();
	virtual void vf017();
	virtual void vf018();
	virtual void vf019();
	virtual void vf020();
	virtual void vf021();
	virtual void vf022();
	virtual void vf023();
	virtual void vf024();
	virtual void vf025();
	virtual void vf026();
	virtual void vf027();
	virtual void vf028();
	virtual void vf029();
	virtual void vf030();
	virtual void vf031();
	virtual void vf032();
	virtual void vf033();
	virtual void vf034();
	virtual void vf035();
	virtual void vf036();
	virtual void vf037();
	virtual void vf038();
	virtual void vf039();
	virtual void vf040();
	virtual void vf041();
	virtual void vf042();
	virtual void vf043();
	virtual void vf044();
	virtual void vf045();
	virtual void vf046();
	virtual void vf047();
	virtual void vf048();
	virtual void vf049();
	virtual void vf050();
	virtual void vf051();
	virtual void vf052();
	virtual void vf053();
	virtual void vf054();
	virtual void vf055();
	virtual void vf056();
	virtual void vf057();
	virtual void vf058();
	virtual void vf059();
	virtual void vf060();
	virtual void vf061();
	virtual void vf062();
	virtual void vf063();
	virtual void vf064();
	virtual void vf065();
	virtual void vf066();
	virtual void vf067();
	virtual void vf068();
	virtual void vf069();
	virtual void vf070();
	virtual void vf071();
	virtual void vf072();
	virtual void vf073();
	virtual void vf074();
	virtual void vf075();
	virtual void vf076();
	virtual void vf077();
	virtual void vf078();
	virtual void vf079();
	virtual void vf080();
	virtual void vf081();
	virtual void vf082();
	virtual void vf083();
	virtual void vf084();
	virtual void vf085();
	virtual void vf086();
	virtual void vf087();
	virtual void vf088();
	virtual void vf089();
	virtual void vf090();
	virtual void vf091();
	virtual void vf092();
	virtual void vf093();
	virtual void vf094();
	virtual void vf095();
	virtual void vf096();
	virtual void vf097();
	virtual void vf098();
	virtual void vf099();
	virtual void vf100();
	virtual void vf101();
	virtual void vf102();
	virtual void vf103();
	virtual void vf104();
	virtual void vf105();
	virtual void vf106();
	virtual void vf107();
	virtual void vf108();
	virtual void vf109();
	virtual void vf110();
	virtual void vf111();
	virtual void vf112();
	virtual void vf113();
	virtual void vf114();
	virtual void vf115();
	virtual void vf116();
	virtual void vf117();
	virtual void vf118();
	virtual void vf119();
	virtual void vf120();
	virtual void vf121();
	virtual void vf122();
	virtual void vf123();
	virtual void vf124();
	virtual void vf125();
	virtual void vf126();
	virtual void vf127();
	virtual void vf128();
	virtual void vf129();
	virtual void vf130();
	virtual void vf131();
	virtual void vf132();
	virtual void vf133();
	virtual void vf134();
	virtual void vf135();
	virtual void vf136();
	virtual void vf137();
	virtual void vf138();
	virtual void vf139();
	virtual NiAVObject* Get3D();
	virtual void vf141();
	virtual void vf142();
	virtual void vf143();
	virtual void vf144();
	virtual void vf145();
	virtual void vf146();
	virtual void vf147();
	virtual void vf148();
	virtual void vf149();
	virtual void vf150();
	virtual void vf151();
	virtual void vf152();
	virtual void vf153();
	virtual void vf154();
	virtual void vf155();
	virtual void vf156();
	virtual void vf157();
	virtual void vf158();
	virtual void vf159();
	virtual void vf160();
	virtual void vf161();
	virtual void vf162();
	virtual void vf163();
	virtual void vf164();
	virtual void vf165();
	virtual void vf166();
	virtual void vf167();
	virtual void vf168();
	virtual void vf169();
	virtual void vf170();
	virtual void vf171();
	virtual void vf172();
	virtual void vf173();
	virtual void vf174();
	virtual void vf175();
	virtual void vf176();
	virtual void vf177();
	virtual void vf178();
	virtual void vf179();
	virtual void vf180();
	virtual void vf181();
	virtual void vf182();
	virtual void vf183();
	virtual void vf184();
	virtual void vf185();
	virtual void vf186();
	virtual void vf187();
	virtual void vf188();
	virtual void vf189();
	virtual void vf190();
	virtual void vf191();
	virtual void vf192();
	virtual void vf193();
	virtual void vf194();
	virtual void vf195();
	virtual void vf196();
	virtual void vf197();
	virtual void vf198();
	virtual void vf199();
	virtual void vf200();
	virtual void vf201();
	virtual void vf202();
	virtual void vf203();
	virtual void vf204();
	virtual void vf205();
	virtual void vf206();
	virtual void vf207();
	virtual void vf208();
	virtual void vf209();
	virtual void vf210();
	virtual void vf211();
	virtual void UpdateNonRenderSafe(float afDelta);
	bool UpdateQueuedScenegraph();
	bool IsDeleted() const { return (formFlags >> 21) & 1; }
	unsigned int unk08;
	unsigned int unk0c;
	unsigned int formFlags;  // 10
	unsigned int unk14;
	unsigned long long unk18;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	unsigned long long unk38;
	unsigned long long unk40;
	unsigned long long unk48;
	unsigned long long unk50;
	unsigned long long unk58;
	unsigned long long unk60;
	unsigned long long unk68;
	unsigned long long unk70;
	unsigned long long unk78;
	unsigned long long unk80;
	unsigned long long unk88;
	unsigned long long unk90;
	unsigned long long unk98;
	unsigned long long unka0;
	unsigned long long unka8;
	unsigned long long unkb0;
	unsigned long long unkb8;
	unsigned long long unkc0;
	unsigned long long unkc8;
	unsigned long long unkd0;
	unsigned long long unkd8;
	unsigned long long unke0;
	unsigned long long unke8;
	unsigned long long unkf0;
	unsigned long long unkf8;
	unsigned long long unk100;
	unsigned long long unk108;
	unsigned long long unk110;
	unsigned long long unk118;
	unsigned long long unk120;
	unsigned long long unk128;
	unsigned long long unk130;
	unsigned long long unk138;
	unsigned long long unk140;
	unsigned long long unk148;
	unsigned long long unk150;
	unsigned long long unk158;
	unsigned long long unk160;
	unsigned long long unk168;
	unsigned long long unk170;
	unsigned long long unk178;
	unsigned long long unk180;
	unsigned long long unk188;
	unsigned long long unk190;
	unsigned long long unk198;
	unsigned long long unk1a0;
	unsigned long long unk1a8;
	unsigned long long unk1b0;
	unsigned long long unk1b8;
	unsigned long long unk1c0;
	unsigned long long unk1c8;
	unsigned long long unk1d0;
	unsigned long long unk1d8;
	unsigned long long unk1e0;
	unsigned long long unk1e8;
	unsigned long long unk1f0;
	unsigned long long unk1f8;
	unsigned long long unk200;
	unsigned long long unk208;
	unsigned long long unk210;
	unsigned long long unk218;
	unsigned long long unk220;
	unsigned long long unk228;
	unsigned long long unk230;
	unsigned long long unk238;
	unsigned long long unk240;
	unsigned long long unk248;
	unsigned long long unk250;
	unsigned long long unk258;
	unsigned long long unk260;
	unsigned long long unk268;
	unsigned long long unk270;
	unsigned long long unk278;
	unsigned long long unk280;
	unsigned long long unk288;
	unsigned long long unk290;
	unsigned long long unk298;
	unsigned long long unk2a0;
	unsigned long long unk2a8;
	unsigned long long unk2b0;
	unsigned long long unk2b8;
	unsigned long long unk2c0;
	unsigned long long unk2c8;
	unsigned long long unk2d0;
	unsigned long long unk2d8;
	unsigned long long unk2e0;
	unsigned long long unk2e8;
	unsigned long long unk2f0;
	unsigned long long unk2f8;
	AIProcess* currentProcess;  // 300
};

template<class T> class NiPointer
{
public:
	T* m_pObject;
};

bool TestVisibility(NiAVObject* apObject);

class ProcessLists
{
public:
	static void UpdateActorAnimScenegraph(const NiPointer<Actor>& aspActor);
};

void ProcessLists::UpdateActorAnimScenegraph(const NiPointer<Actor>& aspActor)
{
	if (aspActor.m_pObject && !aspActor.m_pObject->IsDeleted()) {
		NiAVObject* sp3D = aspActor.m_pObject->Get3D();
		if (sp3D)
			sp3D->IncRefCount();
		bool bVisible = TestVisibility(sp3D);
		AIProcess* pProcess = aspActor.m_pObject->currentProcess;
		if (pProcess) {
			pProcess->CheckForExpiredDetectionEvent();
			aspActor.m_pObject->UpdateNonRenderSafe(DAT_145b5b6d0);
			if (pProcess != aspActor.m_pObject->currentProcess)
				pProcess = aspActor.m_pObject->currentProcess;
			else if (bVisible)
				pProcess->CalculateLightValue(aspActor.m_pObject, false);
			pProcess->ResolveEquipmentQueue(aspActor.m_pObject);
			hknpBSWorld::DeferPhysicsCommands(true);
			aspActor.m_pObject->UpdateQueuedScenegraph();
			hknpBSWorld::DeferPhysicsCommands(false);
		}
		if (sp3D)
			sp3D->DecRefCount();
	}
}
}   // namespace f4m_140f0d1d0

// @f4 0x140f0d420
namespace f4m_140f0d420 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();  // MemoryManager::UpdateInitState

static __forceinline void* MemoryManagerAllocate(size_t aSize) throw()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(aSize, 0, false);
}

template <int A, int B> class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};
template <class T, class H> class BSPointerHandle : public H {
public:
    BSPointerHandle() throw() { this->uiHandle = 0; }
    BSPointerHandle(const BSPointerHandle& o) throw() { this->uiHandle = o.uiHandle; }
    bool operator==(const BSPointerHandle& o) const throw() { return this->uiHandle == o.uiHandle; }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
class TESObjectREFR {
public:
    ObjectRefHandle GetHandle() throw();
};
extern void FUN_1403f4c10(TESObjectREFR* self, bool abVal) throw();  // TESObjectREFR::SetBypassHavokSettleOnLoad

class BGSProjectile;
class TESObjectWEAP;
class TESForm;
class Projectile {
public:
    BGSProjectile* GetProjectileBase() const throw();
    char pad00[0x238];
    TESForm* pWeaponSource;
};

class MuzzleFlash {
public:
    MuzzleFlash(Projectile* apProjectile, TESObjectREFR* apParentRef) throw();
    void Enable() throw();
    static void* operator new(size_t aSize) throw() { return MemoryManagerAllocate(aSize); }
    static void operator delete(void*) throw();
    bool bEnabled, bMPSEnabled, bUpdateLight;
    float fEnableTimer, fDurationTimer;
    void* spAVObject;
    void* spFireNode;
    void* spLight;
    BGSProjectile* pProjectile;
    TESForm* pWeaponSource;
    ObjectRefHandle hParentReference;
};

template <> class BSSimpleList<MuzzleFlash*> {
public:
    BSSimpleList(MuzzleFlash* item) throw() : m_item(item), m_pkNext(0) {}
    static void* operator new(size_t aSize) throw() { return MemoryManagerAllocate(aSize); }
    static void operator delete(void*) throw();
    bool IsEmpty() const { return !m_pkNext && !m_item; }
    __forceinline void AddHead(MuzzleFlash* item) throw()
    {
        if (m_item) {
            BSSimpleList* pNode = new BSSimpleList(m_item);
            pNode->m_pkNext = m_pkNext;
            m_pkNext = pNode;
        }
        m_item = item;
    }
    MuzzleFlash* m_item;
    BSSimpleList<MuzzleFlash*>* m_pkNext;
};
typedef BSSimpleList<MuzzleFlash*> FlashList;

class ProcessLists {
public:
    char data[0x158];
    FlashList ReferenceMuzzleFlashList;
    void SpawnReferenceMuzzleFlash(Projectile* apProjectile, TESObjectREFR* apParentRef);
};

// src: PC_PDB_2019 0x140f0d420
void ProcessLists::SpawnReferenceMuzzleFlash(Projectile* apProjectile, TESObjectREFR* apParentRef)
{
    if (apParentRef && apProjectile) {
        ObjectRefHandle pparenthandle = apParentRef->GetHandle();
        MuzzleFlash* pFound = 0;
        FlashList* pIter = &ReferenceMuzzleFlashList;
        while (!pFound) {
            if (!pIter || pIter->IsEmpty())
                break;
            MuzzleFlash* pFlash = pIter->m_item;
            if (pFlash) {
                BGSProjectile* pBase = pFlash->pProjectile;
                if (pBase == apProjectile->GetProjectileBase()
                    && pFlash->pWeaponSource == apProjectile->pWeaponSource
                    && pFlash->hParentReference == pparenthandle)
                    pFound = pFlash;
            }
            pIter = pIter->m_pkNext;
        }
        if (!pFound) {
            pFound = new MuzzleFlash(apProjectile, apParentRef);
            FUN_1403f4c10(apParentRef, true);
            if (pFound)
                ReferenceMuzzleFlashList.AddHead(pFound);
        }
        if (pFound)
            pFound->Enable();
    }
}
}   // namespace f4m_140f0d420

// @f4 0x140f0d5b0
namespace f4m_140f0d5b0 {
namespace BSJobs {
class JobList;
}
class MuzzleFlash {
public:
  bool bEnabled;
};
template <> class BSSimpleList<MuzzleFlash *> {
public:
  MuzzleFlash *m_item;
  BSSimpleList<MuzzleFlash *> *m_pkNext;
  bool IsEmpty() const { return !m_pkNext && !m_item; }
  void RemoveAll(void (*apDeallocateFn)(BSSimpleList<MuzzleFlash *> *, void *), void *apArg) throw();
};
namespace ProcessListJobs {
void AddMuzzleFlashJob(BSJobs::JobList &arJobList, MuzzleFlash *apFlash, float afDeltaTime, bool abRemoved) throw();
}
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence) throw();

typedef BSSimpleList<MuzzleFlash *> FlashList;
static __forceinline void FreeNode(FlashList *node) {
  node->m_pkNext = 0;
  node->RemoveAll(0, 0);
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  reinterpret_cast<MemoryManager *>(DAT_1438cc980)->Deallocate(node, false);
}
static __forceinline void RemoveFlash(FlashList *head, MuzzleFlash *ref) {
  if (!head->IsEmpty()) {
    FlashList *node = head;
    FlashList *previous = head;
    while (node) {
      if (node->m_item == ref) {
        if (node == head) {
          FlashList *second = head->m_pkNext;
          if (second) {
            head->m_pkNext = second->m_pkNext;
            head->m_item = second->m_item;
            FreeNode(second);
          } else {
            head->m_item = 0;
          }
        } else {
          previous->m_pkNext = node->m_pkNext;
          FreeNode(node);
        }
        return;
      }
      previous = node;
      node = node->m_pkNext;
    }
  }
}

class ProcessLists {
public:
  char data[0x158];
  FlashList ReferenceMuzzleFlashList;
  void UpdateReferenceMuzzleFlashes(BSJobs::JobList &arJobList, float afDeltaTime);
};

// src: PC_PDB_2019 0x140f0d5b0
void ProcessLists::UpdateReferenceMuzzleFlashes(BSJobs::JobList &arJobList, float afDeltaTime) {
  if (!ReferenceMuzzleFlashList.IsEmpty()) {
    FlashList *pIter = &ReferenceMuzzleFlashList;
    bool bFirst = true;
    while (pIter) {
      MuzzleFlash *pFlash = pIter->m_item;
      if (!bFirst)
        pIter = pIter->m_pkNext;
      bool bRemove = pFlash != 0;
      if (pFlash) {
        bRemove = !pFlash->bEnabled;
        ProcessListJobs::AddMuzzleFlashJob(arJobList, pFlash, afDeltaTime, bRemove);
        if (bRemove)
          RemoveFlash(&ReferenceMuzzleFlashList, pFlash);
      }
      if (!bRemove && bFirst) {
        pIter = pIter->m_pkNext;
        bFirst = false;
      }
    }
  }
}
}   // namespace f4m_140f0d5b0

// @f4 0x140f0d770
namespace f4m_140f0d770 {
template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle() throw() { this->uiHandle = 0; }
  BSPointerHandle(const BSPointerHandle &o) throw() { this->uiHandle = o.uiHandle; }
  bool operator==(const BSPointerHandle &o) const throw() { return this->uiHandle == o.uiHandle; }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
class TESObjectREFR {
public:
  ObjectRefHandle GetHandle() throw();
};

class MuzzleFlash {
public:
  char pad00[0x38];
  ObjectRefHandle hParentRef;
};
template <> class BSSimpleList<MuzzleFlash *> {
public:
  MuzzleFlash *m_item;
  BSSimpleList<MuzzleFlash *> *m_pkNext;
  bool IsEmpty() const { return !m_pkNext && !m_item; }
  void RemoveAll(void (*apDeallocateFn)(BSSimpleList<MuzzleFlash *> *, void *), void *apArg) throw();
};
namespace DeferredDeleter {
void Add(const MuzzleFlash *apFlash) throw();
}
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence) throw();

typedef BSSimpleList<MuzzleFlash *> FlashList;
static __forceinline void FreeNode(FlashList *node) {
  node->m_pkNext = 0;
  node->RemoveAll(0, 0);
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  reinterpret_cast<MemoryManager *>(DAT_1438cc980)->Deallocate(node, false);
}
static __forceinline void RemoveFlash(FlashList *head, MuzzleFlash *ref) {
  if (!head->IsEmpty()) {
    FlashList *node = head;
    FlashList *previous = head;
    while (node) {
      if (node->m_item == ref) {
        if (node == head) {
          FlashList *second = head->m_pkNext;
          if (second) {
            head->m_pkNext = second->m_pkNext;
            head->m_item = second->m_item;
            FreeNode(second);
          } else {
            head->m_item = 0;
          }
        } else {
          previous->m_pkNext = node->m_pkNext;
          FreeNode(node);
        }
        return;
      }
      previous = node;
      node = node->m_pkNext;
    }
  }
}

class ProcessLists {
public:
  char data[0x158];
  FlashList ReferenceMuzzleFlashList;
  void RemoveReferenceMuzzleFlash(TESObjectREFR *apParentRef);
};

// src: PC_PDB_2019 0x140f0d770
void ProcessLists::RemoveReferenceMuzzleFlash(TESObjectREFR *apParentRef) {
  if (!ReferenceMuzzleFlashList.IsEmpty()) {
    FlashList *pIter = &ReferenceMuzzleFlashList;
    bool bFirst = true;
    ObjectRefHandle pparenthandle = apParentRef->GetHandle();
    while (pIter) {
      MuzzleFlash *pFlash = pIter->m_item;
      if (!bFirst)
        pIter = pIter->m_pkNext;
      if (pFlash && pFlash->hParentRef == pparenthandle) {
        RemoveFlash(&ReferenceMuzzleFlashList, pFlash);
        DeferredDeleter::Add(pFlash);
      } else if (bFirst) {
        pIter = pIter->m_pkNext;
        bFirst = false;
      }
    }
  }
}
}   // namespace f4m_140f0d770

// @f4 0x140f0d920
namespace f4m_140f0d920 {
extern void* DAT_145ac64f0;
void FUN_140d5d4b0(void*);

void FUN_140f0d920()
{
    FUN_140d5d4b0(DAT_145ac64f0);
}
}   // namespace f4m_140f0d920

// @f4 0x140f0d940
namespace f4m_140f0d940 {
extern void* DAT_145ac64f0;
void FUN_140d5d570(void*);

void FUN_140f0d940()
{
    FUN_140d5d570(DAT_145ac64f0);
}
}   // namespace f4m_140f0d940

// @f4 0x140f0db00
namespace f4m_140f0db00 {
extern "C" void FUN_140f15030(void*, void**, int);

struct LockGuard {
    BSSpinLock* m_lock;
    LockGuard(BSSpinLock* lock) : m_lock(lock) {
        m_lock->Lock(0);
    }
    ~LockGuard() {
        if (m_lock) {
            m_lock->Unlock();
        }
    }
};

void FUN_140f0db00(char* a1, void* a2) {
    LockGuard lock((BSSpinLock*)(a1 + 0x110));
    if (a2 && *(uint32_t*)(a1 + 0x108)) {
        void* p = &a2;
        FUN_140f15030(a1 + 0xf8, &p, 0);
    }
}
}   // namespace f4m_140f0db00

// @f4 0x140f0db90
namespace f4m_140f0db90 {
extern const unsigned char DAT_142c4a948[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();  // kernel32.dll

// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct TempEffectArray : BSTArrayHeapAllocator, BSTArrayBase {};

// The callback passed to ConditionalRemove: a pointer to the captured delta time.  // src: PDB 1.10.155
struct UpdateAndRemoveFunctor {
    float* deltaTime;
};

// The allocator callback object used by BSTArrayBase::SetAllocSize.
struct AllocatorFunctor {
    const unsigned char* vftable;
    void* allocator;
};

extern "C" {
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ConditionalRemove  // src: PDB 1.10.155
void FUN_140f155f0(TempEffectArray* array, UpdateAndRemoveFunctor* functor, char clearRemoved);

// BSTArrayBase::SetAllocSize  // src: PDB 1.10.155
void FUN_141b10f40(BSTArrayBase* base, AllocatorFunctor& functor, uint32_t allocSize, uint32_t size, uint32_t itemSize);
}

// ProcessLists  // src: PDB 1.10.155
struct ProcessLists {
    char pad0[0xf8];                    // 0x000
    TempEffectArray GlobalTempEffectA;  // 0x0f8
    BSSpinLock GlobalEffectsLock;       // 0x110

    void UpdateGlobalEffects(float afDeltaTime);  // src: PDB 1.10.155
};

// ProcessLists::UpdateGlobalEffects  // src: PDB 1.10.155
void ProcessLists::UpdateGlobalEffects(float afDeltaTime)
{
    float deltaTime = afDeltaTime;
    unsigned long currentThreadId = GetCurrentThreadId();

    if (this->GlobalEffectsLock.owningThread == currentThreadId)
    {
        _InterlockedIncrement((long*)&this->GlobalEffectsLock.lockCount);
    }
    else
    {
        bool acquired = _InterlockedCompareExchange((long*)&this->GlobalEffectsLock.lockCount, 1, 0) == 0;
        if (!acquired)
            return;
        this->GlobalEffectsLock.owningThread = currentThreadId;
        _mm_mfence();
    }

    TempEffectArray* effects = &this->GlobalTempEffectA;
    UpdateAndRemoveFunctor functor;
    functor.deltaTime = &deltaTime;
    FUN_140f155f0(effects, &functor, 1);

    uint32_t iSize = effects->size;
    uint32_t iAllocSize = effects->capacity;
    if (iAllocSize >= 2 * iSize)
    {
        AllocatorFunctor arFunctor;
        arFunctor.vftable = DAT_142c4a948;
        arFunctor.allocator = effects;
        FUN_141b10f40((BSTArrayBase*)effects, arFunctor, iAllocSize, iSize, 8u);
    }

    uint32_t lockCount = this->GlobalEffectsLock.lockCount;
    uint32_t newCount = lockCount - 1;
    if (newCount == 0)
    {
        this->GlobalEffectsLock.owningThread = newCount;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&this->GlobalEffectsLock.lockCount, newCount, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&this->GlobalEffectsLock.lockCount);
    }
}
}   // namespace f4m_140f0db90

// @f4 0x140f0dc80
namespace f4m_140f0dc80 {
extern uint32_t (__stdcall *const DAT_142c175c0)();

void FUN_140f155f0(void* array, float* const* value, bool always);
void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t size, uint32_t itemSize);

extern uint8_t DAT_145a6ac70;
extern const void* const DAT_142c4a948;

struct ValueList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ThreadOwnedList {
    uint8_t pad0[0x118];
    ValueList list;
    BSSpinLock lock;
};

// src: PC_PDB_2019 0x140f0dc80
void FUN_140f0dc80(ThreadOwnedList* self, float afDeltaTime)
{
    float localValue = afDeltaTime;
    const uint32_t tid = DAT_142c175c0();
    if (self->lock.owningThread == tid)
    {
        _InterlockedIncrement((long*)&self->lock.lockCount);
    }
    else
    {
        const bool acquired = _InterlockedCompareExchange((long*)&self->lock.lockCount, 1, 0) == 0;
        if (acquired)
        {
            self->lock.owningThread = tid;
            _mm_mfence();
        }
        else
        {
            return;
        }
    }

    DAT_145a6ac70 = 1;

    ValueList* list = &self->list;
    float* valuePtr = &localValue;
    FUN_140f155f0(list, &valuePtr, true);

    const uint32_t size = list->base.size;
    if (list->allocator.capacity >= size * 2)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&list->allocator);
        FUN_141b10f40(&list->base, functor, list->allocator.capacity, size, 8);
    }

    self->lock.Unlock();
    DAT_145a6ac70 = 0;
}
}   // namespace f4m_140f0dc80

// @f4 0x140f0dd80
namespace f4m_140f0dd80 {
// A heap-backed pointer array in the engine's array layout: the heap allocator
// first, then the element count.  src: reasoned name
struct PointerArray
{
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// The owner of the pointer array and the spin lock that guards it.
// src: reasoned name
struct Owner
{
    char pad00[0x138];   // +0x000
    PointerArray array;  // +0x138
    BSSpinLock lock;     // +0x150
};

extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t mode);
extern "C" void FUN_140f155f0(PointerArray* array, const float** key, bool remove);
extern "C" bool FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                              uint32_t capacity, uint32_t count, uint32_t itemSize);

// Releases the lock, handing the owning-thread field to the last holder.
// src: reasoned name (the layout matches BSSpinLock.h)
static __forceinline void Unlock(BSSpinLock* lock)
{
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0)
    {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    }
    else
    {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds the spin lock for the duration of the call.  src: reasoned name
struct ScopedLock
{
    explicit ScopedLock(BSSpinLock* lock)
        : m_pLock(lock)
    {
        FUN_1400244d0(lock, 0);
    }

    ~ScopedLock()
    {
        if (m_pLock)
            Unlock(m_pLock);
    }

    BSSpinLock* m_pLock;
};

// Removes the entries matching the value from the guarded array and shrinks the
// backing store when it is at least twice the used size.  src: reasoned name
extern "C" void FUN_140f0dd80(Owner* self, float value)
{
    float v = value;
    ScopedLock guard(&self->lock);

    const float* key = &v;
    PointerArray* array = &self->array;
    FUN_140f155f0(array, &key, true);

    if (array->allocator.capacity >= 2 * array->base.size)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        FUN_141b10f40(&array->base, functor, array->allocator.capacity,
                      array->base.size, sizeof(void*));
    }
}
}   // namespace f4m_140f0dd80

// @f4 0x140f0de40
namespace f4m_140f0de40 {
// addr: 0x140f0de40

// src: PC_PDB_2019 0x140f0de40
// src: public symbol name, PC_PDB_2019 0x140f0de40 ProcessLists::SuspendReferenceTempEffects
// ProcessLists::SuspendReferenceTempEffects: suspend every reference effect of this reference.

struct RefHandle_140f0de40 {
    RefHandle_140f0de40(const RefHandle_140f0de40& other) throw() : m_Handle(other.m_Handle) {}
    bool operator==(const RefHandle_140f0de40& other) const { return m_Handle == other.m_Handle; }
    uint32_t m_Handle;
};

class BSTempEffect_140f0de40 {
public:
    virtual void Unk_000();
    virtual void Unk_008();
    virtual void Unk_010();
    virtual void Unk_018();
    virtual void Unk_020();
    virtual void Unk_028();
    virtual void Unk_030();
    virtual void Unk_038();
    virtual void Unk_040();
    virtual void Unk_048();
    virtual void Unk_050();
    virtual void Unk_058();
    virtual void Unk_060();
    virtual void Unk_068();
    virtual void Unk_070();
    virtual void Unk_078();
    virtual void Unk_080();
    virtual void Unk_088();
    virtual void Unk_090();
    virtual void Unk_098();
    virtual void Unk_0A0();
    virtual void Unk_0A8();
    virtual void Unk_0B0();
    virtual void Unk_0B8();
    virtual void Unk_0C0();
    virtual void Unk_0C8();
    virtual void Unk_0D0();
    virtual void Unk_0D8();
    virtual void Unk_0E0();
    virtual void Unk_0E8();
    virtual void Unk_0F0();
    virtual void Unk_0F8();
    virtual void Unk_100();
    virtual void Unk_108();
    virtual void Unk_110();
    virtual void Unk_118();
    virtual void Unk_120();
    virtual void Unk_128();
    virtual void Unk_130();
    virtual void Unk_138();
    virtual void Unk_140();
    virtual void Unk_148();
    virtual void Unk_150();
    virtual void Unk_158();
    virtual void Unk_160();
    virtual void Unk_168();
    virtual void Unk_170();
    virtual int GetType();
    virtual void Unk_180();
    virtual void Unk_188();
    virtual void Unk_190();
    virtual void Unk_198();
    virtual void Unk_1A0();
    virtual void Unk_1A8();
    virtual void Unk_1B0();
    virtual void Unk_1B8();
    virtual void Unk_1C0();
    virtual void Unk_1C8();
    virtual void Unk_1D0();
    virtual void Suspend();

    unsigned char ucUnused08[0x30];
    RefHandle_140f0de40 hRef;
};


class TempEffectArray_140f0de40 {
public:
    class Iterator_140f0de40 {
    public:
        Iterator_140f0de40(BSTempEffect_140f0de40** apPtr) : pPtr(apPtr) {}
        BSTempEffect_140f0de40*& operator*() const { return *pPtr; }
        Iterator_140f0de40& operator++() { ++pPtr; return *this; }
        bool operator!=(const Iterator_140f0de40& arOther) const { return pPtr != arOther.pPtr; }
        BSTempEffect_140f0de40** pPtr;
    };
    BSTempEffect_140f0de40** data;
    uint32_t uiCapacity;
    uint32_t uiUnused;
    uint32_t size;
    bool empty() const { return size == 0; }
    Iterator_140f0de40 begin() { return empty() ? 0 : data; }
    Iterator_140f0de40 end() { return empty() ? 0 : data + size; }
};

class ProcessLists_140f0de40 {
public:
    void FUN_140f0de40(RefHandle_140f0de40 ahReference);

    unsigned char ucUnused[0x118];
    TempEffectArray_140f0de40 MagicEffectA;
    BSSpinLock MagicEffectsLock;
};

extern const uint32_t DAT_1438cce04;

// Suspends one effect when it is a reference effect on the captured reference.
struct SuspendIfReference_140f0de40 {
    explicit SuspendIfReference_140f0de40(const RefHandle_140f0de40& arRef) throw() : hRef(arRef) {}
    void operator()(BSTempEffect_140f0de40* apEffect) const
    {
        if (apEffect && (apEffect->GetType() == 9 || apEffect->GetType() == 10) && apEffect->hRef == hRef)
            apEffect->Suspend();
    }
    RefHandle_140f0de40 hRef;
};

void ProcessLists_140f0de40::FUN_140f0de40(RefHandle_140f0de40 ahReference) throw()
{
    if (ahReference.m_Handle != DAT_1438cce04)
    {
        SuspendIfReference_140f0de40 functor(ahReference);
        BSAutoLock<BSSpinLock> lock(MagicEffectsLock);
        TempEffectArray_140f0de40::Iterator_140f0de40 it = MagicEffectA.begin();
        TempEffectArray_140f0de40::Iterator_140f0de40 itEnd = MagicEffectA.end();
        for (; it != itEnd; ++it)
        {
            if (*it)
                functor(*it);
        }
    }
}
}   // namespace f4m_140f0de40

// @f4 0x140f0df50
namespace f4m_140f0df50 {
struct Arg1;
struct Local10;

struct Arg1
{
	char pad00[0x28];
	unsigned int u28;
};

struct Local10
{
	unsigned int u0;
	char pad04[0x4];
};

extern unsigned int DAT_1438cce04;
void FUN_14000a8a0(void*);
void FUN_140f0de40(unsigned __int64, void*);

void FUN_140f0df50(unsigned __int64 auiArg0, Arg1* apArg1)
{
	Local10 kLocal10;
	if (apArg1)
	{
	unsigned int v0;
	if (!(apArg1->u28 & 0x3ff))
	{
	v0 = DAT_1438cce04;
	}
	else
	{
	FUN_14000a8a0(&kLocal10);
	v0 = kLocal10.u0;
	}
	kLocal10.u0 = v0;
	FUN_140f0de40(auiArg0, &kLocal10);
	}
}
}   // namespace f4m_140f0df50
