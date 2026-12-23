// src/f4staging/f4blk_140bd0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"

// @f4 0x140bde3c0
namespace f4m_140bde3c0 {
struct OcclusionQueryFunctor {
  OcclusionQueryFunctor() {}
};

struct PartEntry {
  virtual void Update(uint32_t index) = 0;
  virtual void Finish(uint32_t index) = 0;
  virtual void Reset(uint32_t index) = 0;
};

struct PartArray {
  PartEntry** data;
  uint32_t capacity;
  uint32_t size;
};

struct VatsMenuObj {
  uint8_t pad0[0x310];
  uint8_t parts[0x129c];
  float totalTimer;
  float queryTimer;
};

extern float DAT_143782d90;

void FUN_140be1d50(void* rawArray, const OcclusionQueryFunctor&)
{
  PartArray* array = reinterpret_cast<PartArray*>(rawArray);
  for (uint32_t i = 0; i < array->size; ++i) {
    PartEntry* entry = array->data[i];
    if (!entry) {
      continue;
    }
    entry->Update(i);
    entry->Finish(i + 1);
    entry->Reset(i + 2);
    entry->Update(i + 3);
    entry->Finish(i + 4);
    entry->Reset(i + 5);
    entry->Update(i + 6);
    entry->Finish(i + 7);
    entry->Reset(i + 8);
    entry->Update(i + 9);
    entry->Finish(i + 10);
    entry->Reset(i + 11);
    entry->Update(i + 12);
    entry->Finish(i + 13);
    entry->Reset(i + 14);
    entry->Update(i + 15);
    entry->Finish(i + 16);
    entry->Reset(i + 17);
  }
}

void FUN_140bde3c0(VatsMenuObj* self, float deltaTime)
{
  self->totalTimer += deltaTime;
  self->queryTimer += deltaTime;
  if (self->queryTimer >= DAT_143782d90) {
    self->queryTimer = 0.0f;
    FUN_140be1d50(&self->parts, OcclusionQueryFunctor());
  }
}
}   // namespace f4m_140bde3c0

// @f4 0x140bde410
namespace f4m_140bde410 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x1c];
    unsigned char m20; // +0x20
    uint8_t pad21[0x100];
    unsigned char m121; // +0x121
};

struct Object3
{
    uint8_t pad0[0xc4];
    int mc4; // +0xc4
};


void FUN_1402bfcd0(void*);
unsigned char FUN_140699520(int);
void FUN_140bd5bf0(void*, void*, void*, unsigned char);
void FUN_140fbe050(Object3*, void*);

void FUN_140bde410(void* apArg1, Object2* apArg2, Object* apArg3, unsigned char apArg4)
{
    void* tmp;
    FUN_140bd5bf0(apArg2, apArg3, apArg3, apArg4);
    if (FUN_140699520(apArg3->m18) != 0)
    {
        if (apArg4 != 0)
        {
            apArg2->m121 |= -0x80;
        }
        tmp = apArg2;
        Object3* sub = (Object3*)&apArg2->m20;
        sub->mc4 |= 0x3000;
        if (apArg2 != 0)
        {
            _InterlockedIncrement((long*)&apArg2->m0);
        }
        FUN_140fbe050(sub, &tmp);
        FUN_1402bfcd0(tmp);
    }
}
}   // namespace f4m_140bde410

// @f4 0x140bde4a0
namespace f4m_140bde4a0 {
namespace BGSBodyPartDefs { enum LIMB_ENUM { Torso, LimbCount = 26 }; }
class ActorValueInfo {
public:
    char valueData[0x170];
    int eAVType;
};
class BGSBodyPart {
public:
    char nodeAndPartData[0x100];
    ActorValueInfo *pActorValue;
    char damageData[0xf];
    unsigned char ucToHitChance;
};
class BGSBodyPartData {
public:
    BGSBodyPart *GetBodyPart(BGSBodyPartDefs::LIMB_ENUM) const;
};
class Actor;
class TESObjectREFR : public TESForm {
public:
    Actor *AsActor();
};
class Actor : public TESObjectREFR {
public:
    BGSBodyPartData *GetBodyPartData() const;
};
inline Actor *TESObjectREFR::AsActor() { return cFormType == 0x41 ? static_cast<Actor*>(this) : 0; }
class VATSCommand;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
public:
    T *ptr;
    BSTSmartPointer(T *p) : ptr(p) { if (p) _InterlockedIncrement(&p->uiRefCount); }
    ~BSTSmartPointer();
};
extern void FUN_1402bfcd0(VATSCommand*);
template<> inline BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer() { FUN_1402bfcd0(ptr); }
class HitData {
public:
    char hitFields[0xe0];
    void InitializeHitData(const BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>&);
};
class VATSCommand {
public:
    long uiRefCount;
    unsigned eAction, hTarget;
    BGSBodyPartDefs::LIMB_ENUM eLimb;
    char aimFields[16];
    HitData hitData;
    char commandState[0x22];
    unsigned char bShotFired : 1, bCriticalAttack : 1, bSyncedAnim : 1, bAttemptChain : 1, bAllowWarp : 1;
};
namespace BSRandom { unsigned UnsignedInt(unsigned); }
class ActionPoints { public: enum Action {}; };
extern bool FUN_140699530(ActionPoints::Action);
extern bool FUN_140699520(ActionPoints::Action);

template<class T, unsigned Capacity> struct WeightedChooser {
    T values[Capacity];
    unsigned weights[Capacity], total, count;
    WeightedChooser() : total(0), count(0) {}
    void Add(T value, unsigned weight) {
        if (count < Capacity) {
            total += weight;
            weights[count] = weight;
            values[count] = value;
            ++count;
        }
    }
    T Choose(T fallback) const {
        unsigned roll = BSRandom::UnsignedInt(total);
        for (unsigned i = 0; i < count; ++i) {
            if (roll < weights[i])
                return values[i];
            roll -= weights[i];
        }
        return fallback;
    }
};
template<class T, unsigned N> struct BSTSmallArray {
    unsigned capacity;
    union { T local[N]; T *heap; } buffer;
    BSTArrayBase count;
    T &operator[](unsigned i) { return (capacity & 0x80000000 ? buffer.local : buffer.heap)[i]; }
};
namespace VATSMenuPrivate {
struct ActionInfo {
    TESObjectREFR *spTarget;
    const BGSBodyPart *pPart;
    void *spAimObj;
    ActionPoints::Action eAction;
};
void SetVATSCommandValues(VATSCommand&, const ActionInfo&);
class VatsMenuObj {
    char menuState[0x250];
    BSTSmallArray<bool,26> BodyPartTargetableA;
    void InitializeVATSPlaybackCommand(VATSCommand&, const ActionInfo&) throw();
};
// src: PC_PDB_2019 0x140bde4a0
void VatsMenuObj::InitializeVATSPlaybackCommand(VATSCommand &arCommand, const ActionInfo &arAction) throw() {
    using namespace BGSBodyPartDefs;
    SetVATSCommandValues(arCommand, arAction);
    if (FUN_140699530(arAction.eAction)) {
        Actor *target = arAction.spTarget->AsActor();
        BGSBodyPartData *parts = target ? target->GetBodyPartData() : 0;
        LIMB_ENUM limb = Torso;
        if (parts) {
            WeightedChooser<LIMB_ENUM,LimbCount> limbChooser;
            for (unsigned i = 0; i < LimbCount; ++i) {
                if (BodyPartTargetableA[i]) {
                    BGSBodyPart *part = parts->GetBodyPart(static_cast<LIMB_ENUM>(i));
                    if (part && part->pActorValue && part->pActorValue->eAVType == 5)
                        limbChooser.Add(static_cast<LIMB_ENUM>(i), part->ucToHitChance);
                }
            }
            limb = limbChooser.Choose(Torso);
        }
        arCommand.bAllowWarp = true;
        arCommand.eLimb = limb;
    }
    if (FUN_140699520(arAction.eAction))
        arCommand.hitData.InitializeHitData(&arCommand);
}
}
}   // namespace f4m_140bde4a0

// @f4 0x140bdeaf0
namespace f4m_140bdeaf0 {
struct RefCounted_140bdeaf0 {
    virtual void Unk00();
    virtual void Unk08();
    long refCount;
};

struct Holder_140bdeaf0 {
    RefCounted_140bdeaf0** ptr;
};

extern "C" bool FUN_140bdeaf0(Holder_140bdeaf0* self, void* src)
{
    RefCounted_140bdeaf0** slot = self->ptr;
    RefCounted_140bdeaf0* incoming = *reinterpret_cast<RefCounted_140bdeaf0**>(reinterpret_cast<uint8_t*>(src) + 0x10);
    RefCounted_140bdeaf0* old = *slot;
    if (old != incoming) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *slot = incoming;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                old->Unk08();
            }
        }
    }
    return *self->ptr == nullptr;
}
}   // namespace f4m_140bdeaf0

// @f4 0x140bdeb90
namespace f4m_140bdeb90 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    float Length() const;

    float w;
};

extern const __m128 DAT_142c4a520;   // four +infinity floats (no map name)

inline float Length3(const NiPoint3A& arV)
{
    __m128 V = _mm_load_ps(&arV.x);
    __m128 V1 = _mm_mul_ps(V, V);
    __m128 vTemp = _mm_shuffle_ps(V1, V1, _MM_SHUFFLE(1, 2, 1, 2));
    V1 = _mm_add_ss(V1, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
    V1 = _mm_add_ss(V1, vTemp);
    __m128 vLen = _mm_sqrt_ps(_mm_shuffle_ps(V1, V1, _MM_SHUFFLE(0, 0, 0, 0)));
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(_mm_load_ps((const float*)&DAT_142c4a520), vLen), vLen));
}

inline float NiPoint3A::Length() const { return Length3(*this); }

class Actor
{
public:
    const NiPoint3& GetLocationOnActor() const;
};

extern Actor* DAT_145aa4388;   // the player
extern SettingT<GameSettingCollection> sVATSMsgRemoveMeleeCommand;

namespace SendHUDMessage
{
void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
}

// A VATS command (only the target location is modelled; name reasoned).
class VATSCommand
{
public:
    char cPad000[0xd0];
    NiPoint3 kTargetLocation;   // 0xd0
};

// An action group: a small array of commands (local storage of 21 pointers).
class VATSActionGroup
{
public:
    unsigned int GetSize() const { return uiSize; }
    VATSCommand* const& operator[](unsigned int auiIndex) const { return GetData()[auiIndex]; }
    VATSCommand* const* GetData() const { return (uiCapacityAndFlags & 0x80000000) ? kLocal : pHeap; }

    unsigned int uiCapacityAndFlags;   // 0x00 (bit 31: local storage)
    union
    {
        VATSCommand** pHeap;           // 0x08
        VATSCommand* kLocal[21];       // 0x08
    };
    unsigned int uiSize;               // 0xb0
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    int Find(const T& akItem) const
    {
        int iFound = -1;
        for (unsigned int i = 0; i < size && iFound == -1; ++i)
        {
            if (static_cast<const T*>(this->data)[i] == akItem)
                iFound = i;
        }
        return iFound;
    }
};

class VATSMenu
{
public:
    char cPad000[0x220];
    BSTArray<VATSCommand*> kSelectedCommands;   // 0x220
    char cPad238[0x1388];
    float fMeleeRange;            // 0x15c0
    char cPad15c4[0xb];
    bool bCheckMeleeRange;        // 0x15cf
};

// The closure of the VATSMenu.cpp lambda (captures the menu and a "removed any" flag by reference).
struct lambda_4f0f5dedbf81ee8a9b4d04d19f6a670a
{
    BSContainer::ForEachResult operator()(VATSActionGroup& arActionGroup, bool& arShouldRemove) const;

    VATSMenu* pThis;
    bool& rbRemovedAny;
};

// src: PC_PDB_2019 0x140bdeb90
BSContainer::ForEachResult lambda_4f0f5dedbf81ee8a9b4d04d19f6a670a::operator()(VATSActionGroup& arActionGroup, bool& arShouldRemove) const
{
    arShouldRemove = arActionGroup.GetSize() == 0 || pThis->kSelectedCommands.Find(arActionGroup[0]) == -1;
    if (!arShouldRemove && pThis->bCheckMeleeRange)
    {
        VATSCommand* pCommand = arActionGroup[0];
        const NiPoint3& kLocation = DAT_145aa4388->GetLocationOnActor();
        NiPoint3A kDelta;
        kDelta.x = kLocation.x - pCommand->kTargetLocation.x;
        kDelta.y = kLocation.y - pCommand->kTargetLocation.y;
        kDelta.z = kLocation.z - pCommand->kTargetLocation.z;
        if (kDelta.Length() > pThis->fMeleeRange)
        {
            SendHUDMessage::ShowHUDMessage(sVATSMsgRemoveMeleeCommand.uValue.str, 0, true, true);
            arShouldRemove = true;
        }
    }
    rbRemovedAny = rbRemovedAny || arShouldRemove;
    return BSContainer::kContinue;
}
}   // namespace f4m_140bdeb90

// @f4 0x140bded60
namespace f4m_140bded60 {
void FUN_140be1b90(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140bded60(char* arg0, char* arg1)
{
    struct Local20 {
        char* f0;
        void* f8;
    };
    Local20 out1;
    uint8_t out2;
    char* value1 = *reinterpret_cast<char**>(arg0);
    out1.f0 = arg1;
    out2 = 0x0;
    out1.f8 = &out2;
    FUN_140be1b90((value1 + 0x6A0), &out1);
    uint8_t value3 = out2;
    return value3;
}
}   // namespace f4m_140bded60

// @f4 0x140bdedc0
namespace f4m_140bdedc0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x18];
    unsigned char m1c; // +0x1c
};

struct Object2
{
    Object3* m0; // +0x0
    Object4* m8; // +0x8
    Object7* m10; // +0x10
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    Object5* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x6a0];
    unsigned char m6a0; // +0x6a0
};

struct Object6
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};

struct Object7
{
    uint8_t pad0[0x220];
    unsigned char m220; // +0x220
};

struct Object8
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object9
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};


void* FUN_14000ac90(void*, void*);
unsigned char FUN_140bd48b0(void*, int);
void* FUN_140be0370(void*, void*);
void* FUN_140be1b90(void*, void*, int);

int FUN_140bdedc0(Object2* apArg1, Object* apArg2)
{
    void* tmp;
    unsigned char tmp2;
    StackObj20 tmp3;
    void* tmp4;
    Object8* value12;
    void* result;
    Object6* value6;
    int value2;
    Object4* __restrict value3;
    void* value4;
    void* result2;
    unsigned char result3;
    void* value11;
    void* value8;
    Object7* value9;
    void* result4;
    Object9* sub;
    long result5;
    void* result6;
    tmp = 0;
    result = FUN_14000ac90(apArg2, &tmp);
    value6 = (Object6*)tmp;
    if (apArg2->m1c == 0 && apArg2->m0 != apArg1->m0->m0)
    {
        if (tmp == 0)
        {
            return 1;
        }
        value2 = apArg1->m0->m0;
        tmp2 = 0;
        tmp3.m8 = &tmp2;
        value3 = apArg1->m8;
        tmp3.m0 = tmp;
        value4 = tmp;
        result2 = FUN_140be1b90(&value3->m0->m6a0, &tmp3, value2);
        if (tmp2 == 0)
        {
            value12 = (Object8*)value4;
            goto L_ac;
        }
        value6 = (Object6*)value4;
    }
    result3 = FUN_140bd48b0(apArg2, 0);
    value11 = value6;
    if (result3 != 0)
    {
        value8 = value6;
        if (value6 != 0)
        {
            _InterlockedIncrement((long*)&value6->m28);
            value8 = tmp;
        }
        value9 = apArg1->m10;
        tmp4 = value8;
        result4 = FUN_140be0370(&value9->m220, &tmp4);
        value11 = value8;
    }
    value12 = (Object8*)value11;
    L_ac: ;
    if (value12 != 0)
    {
        sub = (Object9*)&value12->m20;
        result5 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result5 - 1) & 0x3ff) == 0)
        {
            result6 = sub->vf1();
        }
    }
    return 1;
}
}   // namespace f4m_140bdedc0

// @f4 0x140bdeec0
namespace f4m_140bdeec0 {
struct Element_140bdeec0
{
    uint64_t key;                       // 0x00
    char pad08[0x30];
};

struct Container_140bdeec0
{
    uint32_t capacityAndFlags;          // 0x00
    uint32_t pad04;
    Element_140bdeec0* heapData;        // 0x08 (inline storage when flag set)
    char pad10[0xb0 - 0x10];
    uint32_t count;                     // 0xb0
};

struct Finder_140bdeec0
{
    uint64_t key;                       // 0x00
    bool* found;                        // 0x08

    int FUN_140bdeec0(Container_140bdeec0* c);
};

int Finder_140bdeec0::FUN_140bdeec0(Container_140bdeec0* c)
{
    uint32_t i = 0;
    while (!*found && i < c->count)
    {
        Element_140bdeec0* data = (c->capacityAndFlags & 0x80000000) ? (Element_140bdeec0*)&c->heapData : c->heapData;
        *found = data[i].key == key;
        ++i;
    }
    return !*found;
}
}   // namespace f4m_140bdeec0

// @f4 0x140bdef50
namespace f4m_140bdef50 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*) throw();
extern void FUN_141b0f2e0(MemoryManager*, void*, bool) throw();

class NiAVObject {
public:
    virtual ~NiAVObject() throw();
    virtual void DeleteThis();
    long refCount;
};

template <class T>
class NiPointer {
public:
    T* ptr;
    NiPointer(T* value) : ptr(value) {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~NiPointer() {
        if (ptr && !_InterlockedDecrement(&ptr->refCount))
            ptr->DeleteThis();
    }
};

class TESForm;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long IncRef() { return _InterlockedIncrement(&refCount); }
    long DecRef() { return _InterlockedDecrement(&refCount); }
    long refCount;
};

class VatsEffectTarget;
extern void* FUN_1400030d0(unsigned __int64) throw();
extern VatsEffectTarget* FUN_1401e7d70(void*, NiAVObject*) throw();
extern void FUN_1401e7e60(VatsEffectTarget*) throw();
extern void FUN_14054f280(VatsEffectTarget*, unsigned) throw();
extern void FUN_1401e7f40(VatsEffectTarget*, const NiPointer<NiAVObject>&) throw();

class VatsEffectTarget {
    long refCount;
public:
    long IncRef() {
        return _InterlockedIncrement(&refCount);
    }
    long DecRef() {
        return _InterlockedDecrement(&refCount);
    }
    ~VatsEffectTarget() { FUN_1401e7e60(this); }
    static __forceinline VatsEffectTarget* Create() {
        void* mem = FUN_1400030d0(0xa8);
        return mem ? FUN_1401e7d70(mem, 0) : 0;
    }
    static void operator delete(void* object) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() {}
    BSTSmartPointer(T* value) : ptr(value) {
        if (ptr)
            ptr->IncRef();
    }
    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        T* newPtr = other.ptr;
        if (newPtr != ptr) {
            T* old = ptr;
            if (newPtr)
                newPtr->IncRef();
            ptr = newPtr;
            if (old && old->DecRef() == 0)
                delete old;
        }
        return *this;
    }
    ~BSTSmartPointer() {
        T* old = ptr;
        if (old && old->DecRef() == 0)
            delete old;
    }
};

class BGSBodyPart {
public:
    class Target {
    public:
        char pad[0x170];
        int kind;
    };
    char pad0[8];
    BSFixedString name;
    char pad1[0x40 - 0x10];
    char key[0x100 - 0x40];
    Target* pTarget;
    char pad2[0x115 - 0x108];
    unsigned char eLimb;
    char pad3[0x120 - 0x116];
    unsigned char ucPartNumber;
};

class PartInfo {
public:
    const BGSBodyPart* pPart;
    NiAVObject* spPartObj;
    BSTSmartPointer<VatsEffectTarget> spVatsEffectTarget;
    char rest[0x38 - 0x18];
};

template <unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
    void* QBuffer() {
        return capacityAndLocalFlag & 0x80000000u ? localStorage : heapStorage;
    }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->QBuffer())[i]; }
};

class VATSMenu {
public:
    char pad0[0x250];
    BSTArray<unsigned char, BSTSmallArrayHeapAllocator<0x48> > limbs;
    char pad1[0x310 - 0x250 - sizeof(BSTArray<unsigned char, BSTSmallArrayHeapAllocator<0x48> >)];
    BSTArray<PartInfo, BSTSmallArrayHeapAllocator<896> > parts;
    char pad2[0x15cf - 0x310 - sizeof(BSTArray<PartInfo, BSTSmallArrayHeapAllocator<896> >)];
    bool bFlag;
};

class TESObjectWEAP;

class BGSObjectInstance {
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstance;
};
extern void FUN_1402f7b50(BGSObjectInstance*, TESForm*, TBO_InstanceData*) throw();

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT() { FUN_1402f7b50(this, 0, 0); }
};

class BGSEquipIndex {
public:
    BGSEquipIndex() : index(0xffffffff) {}
    unsigned index;
};

class Actor : public TESObjectREFR {
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const throw();
};

extern unsigned FUN_141b42170(const BSFixedString*) throw();
extern bool FUN_1404099d0(TESObjectREFR*, int) throw();
extern NiAVObject* FUN_141c93980(NiAVObject*, const BSFixedString&, bool, bool) throw();
extern unsigned FUN_140be0260(void*, const BGSBodyPart*, NiAVObject*) throw();
extern unsigned FUN_140be1500(void*, const void*, unsigned, unsigned char*) throw();

class lambda_eef387d645cbda73c6cac67e00eaf5b4 {
public:
    VATSMenu* pMenu;
    bool* pbFlag;
    Actor** ppActor;
    NiPointer<NiAVObject>* pspScene;
    bool operator()(const BGSBodyPart& arPart) const;
};

// src: PC_PDB_2019 0x140bdef50
bool lambda_eef387d645cbda73c6cac67e00eaf5b4::operator()(const BGSBodyPart& arPart) const {
    VATSMenu* menu = pMenu;
    if (menu->limbs[arPart.eLimb] && FUN_141b42170(&arPart.name)) {
        if ((arPart.pTarget && arPart.pTarget->kind == 5) || *pbFlag) {
            if (!FUN_1404099d0(*ppActor, arPart.eLimb)) {
                bool bOk = arPart.eLimb == 0x11
                    ? (*ppActor)->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>()).index != 0xffffffff
                    : true;
                if (bOk) {
                    unsigned idx;
                    unsigned char uiOut;
                    if (!pMenu->bFlag && !*pbFlag)
                        idx = FUN_140be1500(&pMenu->parts, arPart.key, 0, &uiOut);
                    else
                        idx = pMenu->parts.size == 0 ? 0xffffffff : 0;
                    if (idx < 0xffffffff && pMenu->parts[idx].spVatsEffectTarget.ptr) {
                        FUN_14054f280(pMenu->parts[idx].spVatsEffectTarget.ptr, arPart.ucPartNumber);
                    } else {
                        NiAVObject* pScene = pspScene->ptr;
                        NiAVObject* pObj = FUN_141c93980(pScene, arPart.name, true, true);
                        if (pObj) {
                            unsigned i = FUN_140be0260(&pMenu->parts, &arPart, pObj);
                            BSTSmartPointer<VatsEffectTarget> spTarget(VatsEffectTarget::Create());
                            FUN_14054f280(spTarget.ptr, pMenu->parts[i].pPart->ucPartNumber);
                            FUN_1401e7f40(spTarget.ptr, *pspScene);
                            pMenu->parts[i].spVatsEffectTarget = spTarget;
                        }
                    }
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_140bdef50
