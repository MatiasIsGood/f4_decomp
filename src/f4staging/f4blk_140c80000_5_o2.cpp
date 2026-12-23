// src/f4staging/f4blk_140c80000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"

// @f4 0x140c85120
namespace f4m_140c85120 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c85120(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c85120

// @f4 0x140c85170
namespace f4m_140c85170 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c85170(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c85170

// @f4 0x140c851c0
namespace f4m_140c851c0 {
void FUN_140c4e360(char*);
extern char DAT_142d32b38[];
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140c851c0(char* arg0)
{
    FUN_140c4e360(arg0);
    *reinterpret_cast<char**>(arg0) = DAT_142d32b38;
    *reinterpret_cast<uint32_t*>((arg0 + 0xB0)) = 0;
    *reinterpret_cast<char**>((arg0 + 0xB8)) = 0;
    *reinterpret_cast<uint16_t*>((arg0 + 0xC0)) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint8_t*>((arg0 + 0xC2)) = static_cast<uint8_t>(0);
    float value2 = DAT_145c08da0;
    *reinterpret_cast<float*>((arg0 + 0x98)) = value2;
    float value3 = DAT_145c08da4;
    *reinterpret_cast<float*>((arg0 + 0x9C)) = value3;
    float value4 = DAT_145c08da8;
    *reinterpret_cast<float*>((arg0 + 0xA0)) = value4;
    float value5 = DAT_145c08da0;
    *reinterpret_cast<float*>((arg0 + 0xA4)) = value5;
    float value6 = DAT_145c08da4;
    *reinterpret_cast<float*>((arg0 + 0xA8)) = value6;
    float value7 = DAT_145c08da8;
    *reinterpret_cast<float*>((arg0 + 0xAC)) = value7;
    return arg0;
}
}   // namespace f4m_140c851c0

// @f4 0x140c85270
namespace f4m_140c85270 {
extern const unsigned char DAT_142d32b38[];

// SummonPlacementEffect: reference-counted effect object held by NiPointer.
struct SummonPlacementEffect
{
    virtual void Unk00();      // vtable slot 0
    virtual void DeleteThis(); // vtable slot 1
    volatile long m_uiRefCount; // +0x08
};

// ActiveEffect: reference-counted magic effect base class.
// src: PDB 1.10.155
struct ActiveEffect
{
    void *__vftable;                       // +0x00
    char m_pad08[0xB0];                    // +0x08
    SummonPlacementEffect *spSummonVisual; // +0xB8 (NiPointer object pointer)
};

void FUN_140c50020(ActiveEffect *self); // ActiveEffect::ClearTarget
void FUN_140c4e550(ActiveEffect *self); // ActiveEffect::~ActiveEffect

// src: PDB 1.10.155
void FUN_140c85270(ActiveEffect *self) // SummonCreatureEffect::~SummonCreatureEffect
{
    self->__vftable = (void *)DAT_142d32b38;
    FUN_140c50020(self);
    SummonPlacementEffect *pObject = self->spSummonVisual;
    if (pObject != nullptr &&
        _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
        pObject->DeleteThis();
    FUN_140c4e550(self);
}
}   // namespace f4m_140c85270

// @f4 0x140c852c0
namespace f4m_140c852c0 {
void FUN_140c50070(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c852c0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0xB8));
    if (value1 != 0) {
        *reinterpret_cast<char**>((value1 + 0x30)) = 0;
    }
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x58));
    if (value2 != 0) {
        char* value3 = *reinterpret_cast<char**>(value2);
        (*reinterpret_cast<void (***)(char*, char*)>(value2))[5](value2, arg0);
    }
    FUN_140c50070(arg0);
}
}   // namespace f4m_140c852c0

// @f4 0x140c85310
namespace f4m_140c85310 {
// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The thread's current allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Switches the thread's allocation context for a scope.  src: reasoned name
struct AllocationContextScope {
    uint32_t saved;

    AllocationContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AllocationContextScope() { DAT_146a8c9c0 = saved; }
};

// src: reasoned name
struct Owner;
// src: reasoned name
struct Source;
// src: reasoned name
struct Settings;
// The created object (0xc8 bytes).  src: reasoned name
struct Created;

Created* FUN_140c851c0(void* memory, Owner* owner, Source* source, Settings* settings) throw();

// Creates the object in allocation context 0x5c.
Created* FUN_140c85310(Owner* owner, Source* source, Settings* settings)
{
    AllocationContextScope scope(0x5c);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xc8, 0, false);
    return memory ? FUN_140c851c0(memory, owner, source, settings) : 0;
}
}   // namespace f4m_140c85310

// @f4 0x140c85720
namespace f4m_140c85720 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
};
struct vc1 {
    virtual void s0();
    virtual void* s1();
};

extern unsigned char DAT_1458d0888[];
extern unsigned char DAT_145ac64f0[];
__int64 FUN_140023870(__int64, __int64);
__int64 FUN_14018c160(__int64, __int64, __int64, int);
__int64 FUN_140c6cc60(__int64);
void FUN_140d5b420(__int64, __int64);
void FUN_140d78330(__int64, int, float, unsigned char, unsigned char);
int FUN_140db8920(__int64);
void FUN_140e151d0(__int64, __int64);
void FUN_140e44c50(__int64, __int64);

void FUN_140c85720(__int64 a0)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1010;
    __int64 v1019;
    unsigned int v1020;
    __int64 v1036;
    unsigned int v1037;
    unsigned int v1038;
    __int64 v1039;
    unsigned int v1044;
    __int64 v1053;
    unsigned int v1054;
    __int64 v1055;
    unsigned char v1060;
    float v1069;
    unsigned char v1070;
    unsigned int v1071;
    __int64 v1072;
    __int64 v1086;
    __int64 v1087;
    __int64 v1101;
    __int64 v1102;
    __int64 v1116;
    __int64 v1117;
    __int64 v1131;
    unsigned char v1132;
    __int64 v1133;
    __int64 v1147;
    __int64 v1148;
    __int64 v1162;
    unsigned int v1163;
    __int64 v1164;
    __int64 v1165;
    __int64 v1178;
    __int64 v1194;
    unsigned char t7;
    __int64 t37;
    unsigned int t39;
    int count;
    v1004 = (__int64)((__int64)(a0));
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 88));
    if (v1005 != (__int64)0) {
        v1010 = (__int64)FUN_140c6cc60((__int64)(v1005));
        v1019 = (__int64)(v1010);
    } else {
        v1019 = (unsigned int)((unsigned int)0);
    }
    v1020 = (unsigned int)(*(int*)((char*)(v1004) + 176));
    {
        int v_lh0;
        __int64 v_lh1;
        __int64 v1021;
        __int64 v1022;
        v1021 = (__int64)((__int64)&v_lh1);
        v1022 = (__int64)((__int64)&v_lh0);
        v_lh0 = (int)(v1020);
        v_lh1 = (__int64)((__int64)0);
        FUN_140023870((__int64)(v1022), (__int64)(v1021));
        v1036 = (__int64)(v_lh1);
    }
    if (v1036 != (__int64)0) {
        if (v1019 != (__int64)0) {
            v1037 = (unsigned int)(*(int*)((char*)(v1036) + 16));
            v1038 = (unsigned int)(v1037 >> (unsigned char)5);
            t7 = (unsigned char)((unsigned char)(v1038) & (unsigned char)1);
            if (t7 == (unsigned char)0) {
                if ((__int64)*(__int64*)((char*)(v1036) + 768) != (__int64)0) {
                    v1039 = (__int64)(v1036);
                    v1044 = (int)FUN_140db8920((__int64)(v1039));
                    if (v1044 == (unsigned int)0) {
                        v1053 = (__int64)(*(__int64*)((char*)(v1036)));
                        v1054 = (unsigned int)((unsigned int)0);
                        v1055 = (__int64)(v1036);
                        v1060 = (unsigned char)((unsigned char (*)(__int64, int))(*(__int64*)((char*)(v1053) + 1536)))((__int64)(v1055), (int)((int)(v1054)));
                        if (v1060 == (unsigned char)0) {
                            v1069 = (float)((float)0);
                            v1070 = (unsigned char)((unsigned char)1);
                            v1071 = (unsigned int)((unsigned int)0);
                            v1072 = (__int64)(v1036);
                            FUN_140d78330((__int64)(v1072), (int)((int)(v1071)), (float)(v1069), (unsigned char)(v1070), (unsigned char)(v1060));
                        }
                        v1086 = (__int64)(*(__int64*)((char*)(v1036) + 768));
                        v1087 = (__int64)(v1036);
                        FUN_140e44c50((__int64)(v1086), (__int64)(v1087));
                        v1101 = (__int64)(v1004);
                        v1102 = (__int64)(v1036);
                        FUN_140e151d0((__int64)(v1102), (__int64)(v1101));
                        goto L140c8580f;
                    }
                }
                v1116 = (__int64)(v1004);
                v1117 = (__int64)(v1036);
                FUN_140e151d0((__int64)(v1117), (__int64)(v1116));
                v1131 = (__int64)(*(__int64*)((char*)(v1036)));
                v1132 = (unsigned char)((unsigned char)1);
                v1133 = (__int64)(v1036);
                ((void (*)(__int64, unsigned char))(*(__int64*)((char*)(v1131) + 320)))((__int64)(v1133), (unsigned char)(v1132));
                v1147 = (__int64)((__int64)(*(__int64*)DAT_145ac64f0));
                v1148 = (__int64)(v1036);
                FUN_140d5b420((__int64)(v1147), (__int64)(v1148));
            }
            L140c8580f:;
            v1162 = (__int64)((__int64)(*(__int64*)DAT_1458d0888));
            v1163 = (unsigned int)((unsigned int)0);
            v1164 = (__int64)(v1019);
            v1165 = (__int64)(v1036);
            FUN_14018c160((__int64)(v1162), (__int64)(v1165), (__int64)(v1164), (int)((int)(v1163)));
        }
    }
    v1178 = (__int64)(*(__int64*)((char*)(v1004) + 184));
    if (v1178 != (__int64)0) {
        ((vc0*)(v1178))->s42();
    }
    if (v1036 != (__int64)0) {
        v1194 = (__int64)(v1036 + (__int64)32);
        t37 = (__int64)((__int64)&*(int*)((char*)(v1194) + 8));
        count = _InterlockedDecrement((long*)(t37));
        t39 = (unsigned int)((unsigned int)(count) & (unsigned int)1023);
        if (t39 == (unsigned int)0) {
            ((void (*)(__int64))(*(void***)v1194)[1])(v1194);
        }
    }
}
}   // namespace f4m_140c85720

// @f4 0x140c85880
namespace f4m_140c85880 {
class HandleManager;
class BSHandleRefObject : public NiRefObject {
public:
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  T* operator->() const { return ptr; }
  operator T*() const { return ptr; }
  NiPointer() throw() : ptr(0) {}

  void Release() throw() {
    T* old = ptr;
    ptr = 0;
    if (old) old->Release();
  }
  void Set(T *value) throw() {
    if (ptr != value) {
      T *old = ptr;
      if (value)
        value->IncRefCount();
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

class Actor;
class ActiveEffect;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
class NiNode;
class TESObjectCELL { public: NiNode* Get3D() const throw(); };
class TESObjectREFR : public TESForm, public BSHandleRefObject {
    char eventSources[0xb8 - 0x30];
public:
    TESObjectCELL* pParentCell;
    char referenceData[0x10a - 0xc0];
    unsigned char eModelState;
    bool IsDead(bool notEssential) throw() {
        struct Methods { void* earlierSlots[192]; bool (*IsDead)(TESObjectREFR*, bool) throw(); };
        return (*reinterpret_cast<Methods**>(this))->IsDead(this, notEssential);
    }
};
class AIProcess { public: void SetCommandingActor(ActorHandle, Actor*, ActiveEffect*) throw(); };
class Actor : public TESObjectREFR {
    char actorData[0x300 - sizeof(TESObjectREFR)];
public:
    AIProcess* pCurrentProcess;
    void UpdateCommandedActor(Actor*, ActiveEffect*) throw();
    bool IsBeingRidden() const throw();
    ActorHandle GetCommandingActor() const throw();
    ActorHandle GetActorHandle() throw();
    void StartBeingSummoned() throw();
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  // @f4-second-body 0x140023870
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;

class NiNode {
    char sceneGraphData[0x120];
public:
    struct ChildArray {
        void* vtable;
        NiNode** data;
        unsigned short capacity, size;
        NiNode* GetAt(unsigned short index) const { return index < size ? data[index] : 0; }
    } m_kChildren;
};
class SummonPlacementEffect : public NiRefObject {
    char referenceEffect[0x80 - sizeof(NiRefObject)];
public:
    class NiAVObject* spArtObject3D;
    void* LoadedDataSubBuffer;
    class BGSArtObjectCloneTask* spCloneTask;
    bool bAnimationComplete;
    void Release() throw() { DecRefCount(); }
};
extern void FUN_140c87320(SummonPlacementEffect*, NiNode*) throw();
extern float DAT_14372deb0;
class MagicTarget { public: Actor* GetTargetAsActor() throw(); };
class ActiveEffect {
public:
    virtual ~ActiveEffect();
    char effectControllerAndSource[0x58 - 8];
    MagicTarget* pTarget;
    class TESBoundObject* pSource;
    void* pHitEffects;
    class MagicItem* pDisplacementSpell;
    float fElapsedSeconds, fDuration, fMagnitude;
    unsigned uiFlags, eConditionStatus;
    unsigned short usUniqueID;
    int eCastingSource;
    void Dispel(bool) throw();
    bool IsExpired() const throw();
};
class SummonCreatureEffect : public ActiveEffect {
    NiPoint3 AppearLocation, AppearRotation;
    ActorHandle hSummonedCreature;
    NiPointer<SummonPlacementEffect> spSummonVisual;
    bool bPlacement, bSummonStarted, bSummonVisualPlaced;
public:
    virtual void Update(float);
    void DoSummon() throw();
};
// src: PC_PDB_2019 0x140c85880
void SummonCreatureEffect::Update(float) {
    Actor* owner = pTarget ? pTarget->GetTargetAsActor() : 0;
    if (!spSummonVisual.ptr && !bSummonVisualPlaced) {
        Dispel(false);
        return;
    }
    if (spSummonVisual.ptr && !spSummonVisual.ptr->spArtObject3D && !bSummonVisualPlaced)
        return;
    if (!bSummonVisualPlaced) {
        bSummonVisualPlaced = true;
        NiNode* root = owner->pParentCell->Get3D();
        NiNode* parent = root ? root->m_kChildren.GetAt(4) : 0;
        FUN_140c87320(spSummonVisual.ptr, parent);
    } else if (spSummonVisual.ptr && spSummonVisual.ptr->bAnimationComplete) {
        spSummonVisual.Set(0);
    }

    NiPointer<Actor> spsummonedCreature;
    ActorManager::GetSmartPointer(ActorHandle(hSummonedCreature), spsummonedCreature);

    if (owner && (!bPlacement || (spsummonedCreature && !spsummonedCreature->IsDead(false)))) {
        if (!(fElapsedSeconds < DAT_14372deb0) && !bPlacement)
            DoSummon();
        if (spsummonedCreature && !spsummonedCreature->IsDead(false)) {
            if (bSummonStarted) {
                spsummonedCreature->UpdateCommandedActor(owner, this);
                if (spsummonedCreature->IsBeingRidden() && IsExpired())
                    fElapsedSeconds *= 0.9f;
            } else {
                if (spsummonedCreature->pCurrentProcess &&
                    spsummonedCreature->GetCommandingActor().value == DAT_1438cce04.value) {
                    ActorHandle hownerActor = owner->GetActorHandle();
                    spsummonedCreature->pCurrentProcess->SetCommandingActor(
                        hownerActor, spsummonedCreature, this);
                }
                if (spsummonedCreature->eModelState == 2) {
                    spsummonedCreature->StartBeingSummoned();
                    bSummonStarted = true;
                }
            }
        }
    } else {
        Dispel(false);
    }
    spsummonedCreature.Release();
}
}   // namespace f4m_140c85880
