// src/f4staging/f4blk_140c40000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140c4e040
namespace f4m_140c4e040 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class AccumulatingValueModifierEffect;

void FUN_140c4e550(AccumulatingValueModifierEffect* object);  // AccumulatingValueModifierEffect's destructor

// src: RTTI (slot 0 of AccumulatingValueModifierEffect's vtable, .?AVAccumulatingValueModifierEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AccumulatingValueModifierEffect* object, unsigned int flags)
{
    FUN_140c4e550(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c4e040

// @f4 0x140c4e190
namespace f4m_140c4e190 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c4e190(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c4e190

// @f4 0x140c4e1e0
namespace f4m_140c4e1e0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c4e1e0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c4e1e0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c4e1e0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c4e1e0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c4e1e0(void* context, Entry140c4e1e0** item)
{
    EntryManager140c4e1e0* manager = DAT_1458cd0a0;
    Entry140c4e1e0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c4e1e0

// @f4 0x140c4e550
namespace f4m_140c4e550 {
// The base of intrusively reference-counted scene objects.  src: modding community
class NiRefObject {
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();

    void DecRefCount() throw()
    {
        long count = _InterlockedDecrement(&refCount);
        if (IsZero(count)) {
            DeleteThis();
        }
    }

    // Whether a reference count has run out.
    static bool IsZero(const long& count) throw() { return count == 0; }

    volatile long refCount;
};

// A counted reference to a scene object.  src: modding community
template <class Type>
class NiPointer {
public:
    ~NiPointer() throw()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    Type* object;
};

// A handle to a playing sound.
struct SoundHandle {
    bool FUN_141ac81f0() const throw();
    void FUN_141ac8110() throw();
    void FUN_141ac88c0(bool flag) throw();

    uint64_t unk00;
    uint64_t unk08;
};

struct EffectList;
void FUN_140c7d770(EffectList* list) throw();

// The member at 0x10, destroyed by FUN_140c7d770.
struct EffectList {
    ~EffectList() throw() { FUN_140c7d770(this); }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct EffectSource {
    bool FUN_140153cc0() throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct PlayerState {
    // Whether bit 1 of the flags at 0x360 is set.
    bool HasFlag1() const { return (flags >> 1) & 1; }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint32_t flags;
};

extern PlayerState* DAT_145a73360;

struct SourceTracker {
    void FUN_140d14c30(EffectSource* source) throw();
};

extern SourceTracker* DAT_1458d0788;

// A magic effect that is active on a target.  src: RTTI
class ActiveEffect {
public:
    virtual ~ActiveEffect() throw();

    void FUN_140c4e610() throw();

    uint64_t unk08;
    EffectList unk10;
    SoundHandle sound;
    NiPointer<NiRefObject> unk40;
    EffectSource* source;
    uint64_t unk50;
    void* unk58;
};

// src: RTTI (the vtable this destructor installs)
ActiveEffect::~ActiveEffect() throw()
{
    if (unk58) {
        FUN_140c4e610();
    }
    if (sound.FUN_141ac81f0()) {
        sound.FUN_141ac8110();
        sound.FUN_141ac88c0(true);
    }
    if (source && source->formType == 0x30 && source->FUN_140153cc0()) {
        if (!(DAT_145a73360 && DAT_145a73360->HasFlag1())) {
            DAT_1458d0788->FUN_140d14c30(source);
        }
    }
}
}   // namespace f4m_140c4e550

// @f4 0x140c4e610
namespace f4m_140c4e610 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

class Unknown140c4e610Item;

// One node of a singly linked list; the head node is allocated too.
struct Unknown140c4e610Node {
    Unknown140c4e610Item* item;
    Unknown140c4e610Node* next;
};

void FUN_140656d60(Unknown140c4e610Node* node);

inline void Unknown140c4e610Free(void* block)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(block, false);
}

inline void Unknown140c4e610Delete(Unknown140c4e610Node* node)
{
    FUN_140656d60(node);
    Unknown140c4e610Free(node);
}

// Visits the items of a list.  src: RTTI (StopHitEffectsVisitor)
// The class lives in an anonymous namespace, so its vtable is referenced by address.
struct StopHitEffectsVisitor {
    typedef int (*VisitFunction)(StopHitEffectsVisitor* visitor, Unknown140c4e610Item* item);

    const void* const* vtable;
};

// StopHitEffectsVisitor vtable.
extern const void* DAT_142d2d4d0[];

inline void Unknown140c4e610Visit(Unknown140c4e610Node* node, StopHitEffectsVisitor& visitor)
{
    int result = 1;
    while (node && (node->next || node->item) && result == 1) {
        result = reinterpret_cast<StopHitEffectsVisitor::VisitFunction>(visitor.vtable[1])(&visitor, node->item);
        node = node->next;
    }
}

class Unknown140c4e610 {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    Unknown140c4e610Node* unk68;

    void FUN_140c4e610();
};

// Stops the hit effects of every item in the list at 0x68, then frees the list.
void Unknown140c4e610::FUN_140c4e610()
{
    StopHitEffectsVisitor visitor;
    visitor.vtable = DAT_142d2d4d0;
    Unknown140c4e610Visit(unk68, visitor);
    Unknown140c4e610Node* list = unk68;
    if (list) {
        if (list->next) {
            Unknown140c4e610Node* next;
            do {
                Unknown140c4e610Node* node = list->next;
                next = node->next;
                node->next = nullptr;
                if (list->next) {
                    Unknown140c4e610Delete(list->next);
                }
                list->next = next;
            } while (next);
        }
        list->item = nullptr;
        if (unk68) {
            Unknown140c4e610Delete(unk68);
        }
        unk68 = nullptr;
    }
}
}   // namespace f4m_140c4e610

// @f4 0x140c4e750
namespace f4m_140c4e750 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

unsigned __int64 FUN_140c6cc60(unsigned __int64);

unsigned char FUN_140c4e750(Object* apThis)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	unsigned __int64 r0 = FUN_140c6cc60(v0);
	unsigned __int64 v1 = r0;
	if (v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140c4e750

// @f4 0x140c4e860
namespace f4m_140c4e860 {
class TESForm;
class Actor;
class MagicTarget;
class MagicItem;
class PlayerCharacter;
class EffectItem;

class BSIntrusiveRefCounted {
public:
  long refCount;
  long DecRef() throw() { return _InterlockedDecrement(&refCount); }
};
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
  virtual ~TBO_InstanceData();
};
struct BSTSmartPointerIntrusiveRefCount {
  template <class T> static void Release(T *ptr) throw() {
    if (!ptr->DecRef())
      delete ptr;
  }
};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pointer;
  ~BSTSmartPointer() throw() {
    T *old = pointer;
    if (old)
      Policy::Release(old);
  }
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
};

class EffectSetting {
public:
  char pad[0x70];
  unsigned int uiFlags; // 0x70
  bool GetFlag(unsigned bit) const throw() { return ((uiFlags >> bit) & 1) != 0; }
};
class EffectItem {
public:
  char pad[0x10];
  EffectSetting *pEffectSetting; // 0x10
};

extern Actor *FUN_140c6cc60(MagicTarget *self) throw();
extern bool FUN_140560d00(int arg0, Actor *arg1, ...) throw();
extern bool FUN_14006d2f0(EffectItem *self) throw();
extern int FUN_140eb06b0(const PlayerCharacter *self) throw();
extern void FUN_140664d40(int aDifficulty, bool aHostile, float &arfMagnitudeMult, float &arfDurationMult) throw();
extern Actor *DAT_1459d6fd0;
extern PlayerCharacter *DAT_145aa4388;

class ActiveEffect {
public:
  virtual ~ActiveEffect();
  virtual void AdjustForPerks(Actor *apCaster, MagicTarget *apTarget);
  char pad08[0x48 - 8];
  MagicItem *pSpell;   // 0x48
  EffectItem *pEffect; // 0x50
  char pad58[0x7c - 0x58];
  float fDuration;  // 0x7c
  float fMagnitude; // 0x80
};

// src: PC_PDB_2019 0x140c4e860
void ActiveEffect::AdjustForPerks(Actor *apCaster, MagicTarget *apTarget) {
  Actor *ptarget = apTarget ? FUN_140c6cc60(apTarget) : 0;
  BGSObjectInstance spellInstance(reinterpret_cast<TESForm *>(pSpell), 0);
  BGSObjectInstance targetInstance(reinterpret_cast<TESForm *>(ptarget), 0);
  if (apCaster) {
    FUN_140560d00(0x1e, apCaster, &spellInstance, &targetInstance, &fDuration);
    FUN_140560d00(0x1d, apCaster, &spellInstance, &targetInstance, &fMagnitude);
  }
  if (ptarget) {
    FUN_140560d00(0x2a, ptarget, &spellInstance, &fDuration);
    FUN_140560d00(0x29, ptarget, &spellInstance, &fMagnitude);
    if (ptarget == DAT_1459d6fd0 &&
        (pEffect->pEffectSetting->GetFlag(19) || pEffect->pEffectSetting->GetFlag(20))) {
      float magnitudeMult = 1.0f;
      float durationMult = 1.0f;
      PlayerCharacter *pplayer = DAT_145aa4388;
      FUN_140664d40(FUN_140eb06b0(pplayer), FUN_14006d2f0(pEffect), magnitudeMult, durationMult);
      if (pEffect->pEffectSetting->GetFlag(19))
        fMagnitude *= magnitudeMult;
      if (pEffect->pEffectSetting->GetFlag(20))
        fDuration *= durationMult;
    }
  }
}
}   // namespace f4m_140c4e860

// @f4 0x140c4eb60
namespace f4m_140c4eb60 {
// Hands out a value.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void* Get() = 0;  // vtable +0x10
};

// An object with an optional part at +0x58.  src: reasoned name
struct Owner {
    char unknown000[0x58];
    Part* part;

    void* FUN_140c4eb60();
};

// The part's value, or null when there is no part.
void* Owner::FUN_140c4eb60()
{
    return part ? part->Get() : 0;
}
}   // namespace f4m_140c4eb60

// @f4 0x140c4eb80
namespace f4m_140c4eb80 {
// FUN_140c4eb80: returns the pointer at +0x10 of the object held at +0x50.
// src: reasoned (name unknown)
struct Inner_140c4eb80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};

struct Object_140c4eb80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    Inner_140c4eb80* inner;  // 50

    void* FUN_140c4eb80();
};

void* Object_140c4eb80::FUN_140c4eb80()
{
    return inner->value;
}
}   // namespace f4m_140c4eb80

// @f4 0x140c4eb90
namespace f4m_140c4eb90 {
class MagicFormulas {
public:
    static float CalcActiveEffectMagnitude(float afMagnitude, float afTimeRemaining, float afTaperCurve, float afTaperWeight, float afTaperDuration);
};class EffectSetting {
public:
    uint8_t pad00[0x70];
    uint32_t flags;
    uint8_t pad74[0x2c];
    float taperWeight;
    uint8_t pada4[0x20];
    float taperDuration;
    float taperCurve;
    float GetTaperWeight() const { if (!(flags & 0x600)) return taperWeight; return 0.0f; }
    float GetTaperDuration() const { if (!(flags & 0x600)) return taperDuration; return 0.0f; }
    float GetTaperCurve() const { if (!(flags & 0x600)) return taperCurve; return 0.0f; }
};
class EffectItem { public: uint8_t pad00[0x10]; EffectSetting* pEffectSetting; };
class ActiveEffect {
public:
    uint8_t pad00[0x50];
    EffectItem* pEffect;
    uint8_t pad58[0x20];
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    uint32_t uiFlags;
    float GetMagnitude() const;
};
// src: PC_PDB_2019 0x140c4eb90
float ActiveEffect::GetMagnitude() const {
    if (((uint8_t)(uiFlags >> 9) & 1) != 0) return fMagnitude;
    return MagicFormulas::CalcActiveEffectMagnitude(
        fMagnitude,
        fDuration - fElapsedSeconds,
        pEffect->pEffectSetting->GetTaperCurve(),
        pEffect->pEffectSetting->GetTaperWeight(),
        pEffect->pEffectSetting->GetTaperDuration());
}
}   // namespace f4m_140c4eb90

// @f4 0x140c4ed30
namespace f4m_140c4ed30 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c4ed30(char* arg0, char* arg1, uint8_t arg2)
{
    *reinterpret_cast<char**>((arg0 + 0x60)) = arg1;
    if (arg2 != 0) {
        *reinterpret_cast<uint32_t*>((arg0 + 0x84)) |= 0x100;
        return;
    }
    *reinterpret_cast<uint32_t*>((arg0 + 0x84)) &= 0xFFFFFEFF;
}
}   // namespace f4m_140c4ed30

// @f4 0x140c4ed60
namespace f4m_140c4ed60 {
struct Result_140c4ed60 {
    uint8_t unk00[0x18];    
    uint8_t counter;        
};

struct Node_140c4ed60 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual Result_140c4ed60* unk38() = 0;
};

struct Owner_140c4ed60 {
    uint8_t unk00[0x48];        
    void* unk48;                
    uint8_t unk50[0x8];         
    Node_140c4ed60* unk58;      
    uint8_t unk60[0x10];        
    void* unk70;                
};

struct Local_140c4ed60 {
    void* unk00;    
    void* unk08;    
    bool unk10;     
};

void FUN_140c51200(Result_140c4ed60* result, Local_140c4ed60* local);

bool FUN_140c4ed60(Owner_140c4ed60* owner)
{
    Node_140c4ed60* node = owner->unk58;
    if (node)
    {
        Local_140c4ed60 local;
        local.unk00 = owner->unk70;
        local.unk08 = owner->unk48;
        bool flag = false;
        local.unk10 = flag;

        Result_140c4ed60* result = node->unk38();
        if (result)
        {
            ++result->counter;
            FUN_140c51200(result, &local);
            --result->counter;
            flag = local.unk10;
        }
        return flag;
    }
    return false;
}
}   // namespace f4m_140c4ed60

// @f4 0x140c4ede0
namespace f4m_140c4ede0 {
struct ActiveEffect; // src: PDB 1.10.155

extern "C" {
char FUN_140c4f0f0(ActiveEffect *pEffect); // src: PDB 1.10.155 (ShouldUpdate)
void FUN_140c50190(ActiveEffect *pEffect, float afValue); // reasoned (UpdateEffect)
extern unsigned __int64 DAT_1458d0898;
}

struct ActiveEffect // src: PDB 1.10.155
{
    void *vtable;
    char pad8[0x7C];
    unsigned int uiFlags; // offset 0x84
};

void FUN_140c4ede0(ActiveEffect *pEffect, char abForceNow) // src: PDB 1.10.155 (Dispel)
{
    unsigned int uiFlags = pEffect->uiFlags;
    if (((unsigned char)((unsigned int)uiFlags >> 0x12) & 1) == 0)
    {
        uiFlags |= 0x40000;
        pEffect->uiFlags = uiFlags;
        if (abForceNow
            || *(unsigned int *)((unsigned __int64)DAT_1458d0898 + 0x1E0) > 0
            || !FUN_140c4f0f0(pEffect))
        {
            FUN_140c50190(pEffect, 0.0f);
        }
    }
}
}   // namespace f4m_140c4ede0
