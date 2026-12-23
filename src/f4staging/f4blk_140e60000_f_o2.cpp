// src/f4staging/f4blk_140e60000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140e6f100
namespace f4m_140e6f100 {
struct Object_140e6f100;
struct Object2_140e6f100;
struct Object3_140e6f100;

struct Object_140e6f100
{
    uint8_t pad0[0x40];
    Object3_140e6f100* m40; // +0x40
};

struct Object2_140e6f100
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

struct Object3_140e6f100
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1416afe80(void*);
void FUN_141b111f0(Object2_140e6f100*);

void FUN_140e6f100(Object_140e6f100* apArg1)
{
    void* value7 = apArg1->m40;
    Object2_140e6f100* value8 = (Object2_140e6f100*)&apArg1->m40;
    if (apArg1->m40 != 0)
    {
        Object2_140e6f100* sub = (Object2_140e6f100*)&apArg1->m40;
        void* value6 = apArg1->m40;
        if (sub->m10 != 0)
        {
            void* value2 = &apArg1->m40->m8;
            int value3 = sub->m10;
            void* cur = value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                FUN_1416afe80(cur);
                cur = (uint8_t*)cur + 0x30;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        FUN_141b111f0(sub);
        sub->m10 = 0;
        value7 = value6;
        value8 = sub;
    }
}
}   // namespace f4m_140e6f100

// @f4 0x140e6f2c0
namespace f4m_140e6f2c0 {
class ScrapHeap;                       // src: PDB 1.10.155
class BGSKeyword;                      // src: PDB 1.10.155
class Actor;                           // src: PDB 1.10.155
class TESObjectWEAP;                   // src: PDB 1.10.155
struct BGSSoundKeywordMapping;         // src: PDB 1.10.155

extern "C" const unsigned char DAT_142c49db8[];  // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable  // src: PDB 1.10.155
extern "C" unsigned __int64 DAT_1459d6fd0;       // TESObjectREFR::pPlayerRefr  // src: PDB 1.10.155

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator {
    ScrapHeap* pScrapHeap;   // +0x00
    void* pBuffer;           // +0x08
    uint32_t uiAllocSize;    // +0x10
};

// BSScrapArray<BGSKeyword const*>  // src: PDB 1.10.155
struct BSScrapArray_BGSKeyword {
    BSScrapArrayAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x18
};

// Allocation functor for BSScrapArrayAllocator-backed arrays  // src: PDB 1.10.155
struct BSScrapAllocatorFunctor {
    const unsigned char* vftable;
    BSScrapArrayAllocator* pAllocator;

    BSScrapAllocatorFunctor(BSScrapArrayAllocator* apAllocator)
        : vftable(DAT_142c49db8), pAllocator(apAllocator) {}
};

// BGSObjectInstanceT<TESObjectWEAP>  // src: PDB 1.10.155
struct BGSObjectInstance {
    TESObjectWEAP* pObject;    // +0x00
    void* pInstanceData;       // +0x08
};

// EquippedWeaponData: the sound data slot used here  // src: PDB 1.10.155
struct EquippedWeaponData {
    char pad0[0x98];
    const BGSSoundKeywordMapping* pAttackSoundData;  // +0x98
};

extern "C" void FUN_14034cab0(TESObjectWEAP* pWeapon, BSScrapArray_BGSKeyword* pKeywords, void* pInstanceData);  // TESObjectWEAP::CollectSoundKeywords
extern "C" void FUN_14082f330(BSScrapArray_BGSKeyword* pKeywords, const BGSSoundKeywordMapping** appMapping);     // BGSAudio::KeywordListToSoundData
extern "C" BGSKeyword* FUN_14082fdc0();                                                                         // BGSAudio::QPlayerSoundKeyword
extern "C" void FUN_141b10d00(__int64 aBase);                                                                   // BSTArrayBase::BSTArrayBase
extern "C" void FUN_141b10fc0(__int64 aBase);                                                                   // BSTArrayBase::~BSTArrayBase
extern "C" void FUN_141b114b0(__int64 aAllocator);                                                              // BSScrapArrayAllocator::Deallocate

// Builds the attack sound data from the weapon's sound keywords.  // src: PDB 1.10.155
extern "C" void FUN_140e6f2c0(
    EquippedWeaponData* thisPtr,
    const Actor* arFiringActor,
    const BGSObjectInstance* arWeapon)
{
    BSScrapArray_BGSKeyword keywordA;

    keywordA.allocator.pScrapHeap = nullptr;
    keywordA.allocator.pBuffer = nullptr;
    keywordA.allocator.uiAllocSize = 0;
    FUN_141b10d00((__int64)&keywordA.base);

    FUN_14034cab0(arWeapon->pObject, &keywordA, arWeapon->pInstanceData);

    if ((unsigned __int64)arFiringActor == DAT_1459d6fd0) {
        BGSKeyword* pKeyword = FUN_14082fdc0();
        if (pKeyword != nullptr) {
            BSScrapAllocatorFunctor functor(&keywordA.allocator);
            uint32_t capacity = keywordA.allocator.uiAllocSize;
            uint32_t index = keywordA.base.AddUninitialized(
                *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
                capacity, 8u);
            if (index != 0xFFFFFFFF) {
                BGSKeyword** pSlot =
                    (BGSKeyword**)keywordA.allocator.pBuffer + index;
                if (pSlot != nullptr) {
                    *pSlot = pKeyword;
                }
            }
        }
    }

    const BGSSoundKeywordMapping* pMapping = nullptr;
    FUN_14082f330(&keywordA, &pMapping);
    thisPtr->pAttackSoundData = pMapping;

    if (keywordA.allocator.pBuffer != nullptr) {
        FUN_141b114b0((__int64)&keywordA.allocator);
        keywordA.base.size = 0;
    }
    FUN_141b10fc0((__int64)&keywordA.base);
}
}   // namespace f4m_140e6f2c0

// @f4 0x140e6f3c0
namespace f4m_140e6f3c0 {
class BGSSoundDescriptorForm;
class BGSSoundKeywordMapping;
class BSCloneReserver;
class MuzzleFlash;
class NiCollisionObject;
class NiExtraData;
class NiNode;
class NiTimeController;
class QueuedFile;
class TESAmmo;
class TESObjectWEAP;
class AimModel;
template <class T> class BGSObjectInstanceT;

// src: reasoned scene graph layout
class NiObjectNET : public NiRefObject {
    BSFixedString name;
    NiTimeController* controllers;
    NiExtraData** extraData;
    uint16_t extraDataSize;
    uint16_t extraDataCapacity;
};

class NiTransform {
public:
    float rotation[3][3];
    NiPoint3 translate;
    float scale;
};

class NiAVObject : public NiObjectNET {
    NiNode* parent;
    uint32_t parentIndex;
    NiCollisionObject* collisionObject;
    NiTransform local;
    NiTransform world;

public:
    const NiPoint3& GetWorldTranslate() const { return world.translate; }
};

// src: TESObjectREFR::Get3D symbols and virtual dispatch
class TESObjectREFR : public TESForm {
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();

public:
    virtual NiAVObject* Get3D() const;
    bool IsPlayerRef() const;
};

class Actor : public TESObjectREFR {};

// src: RTTI and the singleton comparison
class PlayerCharacter : public Actor {
public:
    static const PlayerCharacter* GetSingleton();
};

// src: reasoned name for a reference-counted scene or form pointer
template <class T>
class NiPointer {
public:
    T* get() const { return object; }

private:
    T* object;
};

extern "C" NiPointer<PlayerCharacter> DAT_1459d6fd0;

inline const PlayerCharacter* PlayerCharacter::GetSingleton()
{
    return DAT_1459d6fd0.get();
}

inline bool TESObjectREFR::IsPlayerRef() const
{
    const TESObjectREFR* player = PlayerCharacter::GetSingleton();
    const TESObjectREFR* reference = this;
    // Q14: Compare the stored representations of the two reference pointers.
    return memcmp(&reference, &player, sizeof(reference)) == 0;
}

class VATS {
public:
    float GetUpdateMult(const TESObjectREFR* reference) const;
};

class BSAudioManager {
public:
    float GetListenerDistance(const NiPoint3& position) const;
};

// src: BSSoundHandle symbols and handle initialization
class BSSoundHandle {
public:
    bool IsPlaying() const;
    bool FadeOutAndRelease(uint16_t milliseconds);
    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;

    void Reset()
    {
        soundID = UINT32_MAX;
        assumeSuccess = false;
        state = 0;
    }
};

extern "C" BSAudioManager* FUN_141ac9a70();
extern "C" bool FUN_1404bf080(const BGSSoundDescriptorForm* descriptor);
extern "C" uint8_t FUN_141ac81f0(const BSSoundHandle* handle);

extern "C" VATS* DAT_1458e2a30;
extern "C" const float DAT_1438457d4;

namespace TESAudio {
bool GetAttackDescriptor(const BGSSoundKeywordMapping& mapping, float updateMult,
                         const BGSSoundDescriptorForm*& descriptor, bool& altSound);
}

// src: RTTI and the derived class layout
class EquippedItemData {
public:
    virtual ~EquippedItemData();

private:
    const TESForm* equippedForm;
};

// src: PC_PDB_2019 class layout
class EquippedWeaponData : public EquippedItemData {
public:
    void PlayFireSounds(const Actor& arFiringActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);

protected:
    void RefreshAttackHandle(const BGSSoundDescriptorForm& descriptor, float distance, NiAVObject* node,
                             const BGSObjectInstanceT<TESObjectWEAP>& weapon);
    void RefreshReverbHandle(float distance, NiAVObject* node, const BGSObjectInstanceT<TESObjectWEAP>& weapon);
    void PlayAttackHandle();
    void PlayReverbHandle();

private:
    TESAmmo* pAmmo;
    unsigned int uiAmmoCount;
    AimModel* pAimModel;
    MuzzleFlash* pMuzzleFlash;
    NiAVObject* pFireNode;
    int eAttackState;
    struct FireLocations : BSTArrayHeapAllocator, BSTArrayBase {} FireLocationArray;
    QueuedFile* spWeaponPreload;
    QueuedFile* spProjectilePreload;
    BSCloneReserver* spReserveProjectileClones;
    BSSoundHandle hIdleSound;
    BSSoundHandle hAttackSound;
    BSSoundHandle hReverbSound;
    BSSoundHandle hPrevAttack;
    BSSoundHandle hPrevReverb;
    const BGSSoundKeywordMapping* pAttackSoundData;
    bool bReverbSoundIsTail;
};

// src: PC_PDB_2019 0x140e6f3c0
void EquippedWeaponData::PlayFireSounds(const Actor& arFiringActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    if (!pAttackSoundData) {
        return;
    }

    const float updateScale = DAT_1438457d4;
    bool baltSound = false;
    const BGSSoundDescriptorForm* pattackDesc = nullptr;
    if (!TESAudio::GetAttackDescriptor(*pAttackSoundData, DAT_1458e2a30->GetUpdateMult(&arFiringActor) * updateScale,
                                      pattackDesc, baltSound)) {
        return;
    }

    NiAVObject* fireNode = pFireNode;
    if (!fireNode || arFiringActor.IsPlayerRef()) {
        fireNode = arFiringActor.Get3D();
    }

    float listenerDistance;
    if (!arFiringActor.IsPlayerRef() && fireNode) {
        listenerDistance = FUN_141ac9a70()->GetListenerDistance(fireNode->GetWorldTranslate());
    } else {
        listenerDistance = 0.0f;
    }

    if (FUN_1404bf080(pattackDesc)) {
        if (!FUN_141ac81f0(&hAttackSound)) {
            RefreshAttackHandle(*pattackDesc, listenerDistance, fireNode, arWeapon);
        }
        if (!baltSound && !FUN_141ac81f0(&hReverbSound)) {
            RefreshReverbHandle(listenerDistance, fireNode, arWeapon);
        }
        if (!hAttackSound.IsPlaying()) {
            PlayAttackHandle();
        }
        if (baltSound) {
            hPrevReverb.FadeOutAndRelease(500);
        } else if (!bReverbSoundIsTail && !hReverbSound.IsPlaying()) {
            PlayReverbHandle();
        }
    } else {
        RefreshAttackHandle(*pattackDesc, listenerDistance, fireNode, arWeapon);
        if (!baltSound) {
            RefreshReverbHandle(listenerDistance, fireNode, arWeapon);
        }
        PlayAttackHandle();
        if (baltSound) {
            hPrevReverb.FadeOutAndRelease(500);
        } else {
            PlayReverbHandle();
        }
        hAttackSound.Reset();
        hReverbSound.Reset();
    }
}
}   // namespace f4m_140e6f3c0

// @f4 0x140e6f5d0
namespace f4m_140e6f5d0 {
struct HandleSlot_140e6f5d0 {
    uint32_t value;
    uint8_t unk04;
    uint8_t unk04_hi;
};

struct Object_140e6f5d0 {
    uint8_t unk00[0x78];
    HandleSlot_140e6f5d0 slots[5];
    uint8_t flagA0;
};

extern uint64_t DAT_143841aa8;

extern "C" bool FUN_141ac8150(HandleSlot_140e6f5d0* slot);
extern "C" uint32_t FUN_141ac8250(HandleSlot_140e6f5d0* slot);
extern "C" void FUN_141ac8110(HandleSlot_140e6f5d0* slot);
extern "C" void FUN_141ac8040(HandleSlot_140e6f5d0* slot);
extern "C" void FUN_141ac8a60(HandleSlot_140e6f5d0* slot, uint32_t count);

void FUN_140e6f5d0(Object_140e6f5d0* object)
{
    if (!FUN_141ac8150(&object->slots[0]))
        return;
    if (!FUN_141ac8250(&object->slots[0]))
        return;
    FUN_141ac8110(&object->slots[0]);

    object->slots[0].value = 0xffffffff;
    object->slots[0].unk04 = 0x0; object->slots[0].unk04_hi = 0x0;

    uint64_t global = DAT_143841aa8;
    HandleSlot_140e6f5d0* slot = &object->slots[1];

    if ((uint32_t)global == slot->value)
        return;

    if (object->flagA0)
    {
        if ((uint32_t)global != object->slots[3].value)
            FUN_141ac8a60(&object->slots[3], 500);
        FUN_141ac8040(slot);
        object->slots[3] = *slot;
    }
    else
    {
        FUN_141ac8110(slot);
    }

    slot->unk04 = 0x0; slot->unk04_hi = 0x0;
    slot->value = 0xffffffff;
}
}   // namespace f4m_140e6f5d0

// @f4 0x140e6f680
namespace f4m_140e6f680 {
extern "C" int DAT_143841aa8;
extern "C" bool FUN_141ac8150(void* self);
extern "C" void FUN_141ac8a60(void* self, int value);
extern "C" void FUN_141ac88c0(void* self, bool flag);

struct Cls_140e6f680 {
    uint8_t unk00[0x70];
    int field70;
};

extern "C" void FUN_140e6f680(Cls_140e6f680* self, uint8_t flag)
{
    int* field = &self->field70;
    if (DAT_143841aa8 != *field) {
        if (FUN_141ac8150(field) && flag == 0) {
            FUN_141ac8a60(field, 0x1f4);
            return;
        }
        FUN_141ac88c0(field, true);
    }
}
}   // namespace f4m_140e6f680

// @f4 0x140e6f6e0
namespace f4m_140e6f6e0 {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct EquippedWeaponSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void FUN_140d0a110(EquippedWeaponSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void EquippedWeaponWrite(EquippedWeaponSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        FUN_140d0a110(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

void FUN_140d09aa0(EquippedWeaponSaveBuffer* buffer, void* form, int unk);  // writes a form reference
void FUN_140d09eb0(EquippedWeaponSaveBuffer* buffer, const void* data, uint32_t size, uint32_t writeSize, int unk);  // writes raw bytes

// src: RTTI (.?AVEquippedWeaponData@@); fields from this function
struct EquippedWeaponDataSaveView {
    void* vtable;
    void* unk08;
    void* form;        // 10
    uint32_t unk18;    // 18
    uint8_t unk1C[0x38 - 0x1c];
    uint32_t unk38;    // 38
};

// src: RTTI (slot 2 of EquippedWeaponData's vtable); the function's name is not known. Saves the weapon form, the
// value at +0x18 and the value at +0x38.
void FUN_140e6f6e0(EquippedWeaponDataSaveView* data, EquippedWeaponSaveBuffer* buffer)
{
    FUN_140d09aa0(buffer, data->form, 0);
    EquippedWeaponWrite(buffer, data->unk18);
    FUN_140d09eb0(buffer, &data->unk38, 4, 4, 0);
}
}   // namespace f4m_140e6f6e0

// @f4 0x140e6f8b0
namespace f4m_140e6f8b0 {
extern unsigned int DAT_145ac7a04;
extern unsigned int DAT_145ac7a00;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// A EquippedWeaponData type object's CRC getter (it does not use the object).
struct EquippedWeaponData_140e6f8b0 {
    unsigned int GetTypeCRC() const;
};

// src: string (CRC32 of "EquippedWeaponData", cached in a function-local static)
unsigned int EquippedWeaponData_140e6f8b0::GetTypeCRC() const
{
    if (!(DAT_145ac7a04 & 1))
    {
        DAT_145ac7a04 |= 1;
        unsigned int crc;
        FUN_141b10470(&crc, "EquippedWeaponData", 0, 0);
        DAT_145ac7a00 = crc;
    }
    return DAT_145ac7a00;
}
}   // namespace f4m_140e6f8b0

// @f4 0x140e6f900
namespace f4m_140e6f900 {
struct Object;

struct Member78_Object
{
	char data[0x4];
};

struct Object
{
	char pad00[0x78];
	Member78_Object k78;
	unsigned char u7c;
};

void FUN_1402cb3e0(void*, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);
void FUN_141ac8720(void*, unsigned __int64);

void FUN_140e6f900(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	FUN_1402cb3e0(&apThis->k78, auiArg1, auiArg2, 0x10, auiArg4);
	apThis->u7c = 1;
	FUN_141ac8720(&apThis->k78, auiArg3);
}
}   // namespace f4m_140e6f900

// @f4 0x140e6f960
namespace f4m_140e6f960 {
struct Owner {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
    void* field70;
    void* field78;
    uint32_t field80; bool enabled; uint8_t f85; uint16_t f86;
    void* field88; void* field90; void* source; bool pending;
};
bool FUN_140c8d990(void*, void**, bool*);
void FUN_1402cb3e0(void*, void*, float, int, void*);
void FUN_141ac8720(void*, void*);
void FUN_140e6f960(Owner* owner, float value, void* arg, void* extra)
{
    owner->pending = false;
    void* result = 0;
    if (owner->source && FUN_140c8d990(owner->source, &result, &owner->pending)) {
        FUN_1402cb3e0(&owner->field80, result, value, 16, extra);
        owner->enabled = true;
        FUN_141ac8720(&owner->field80, arg);
    }
}
}   // namespace f4m_140e6f960

// @f4 0x140e6fa10
namespace f4m_140e6fa10 {
extern "C" uint64_t DAT_143841aa8;
extern "C" void FUN_141ac8a60(void* self, int value);
extern "C" void FUN_141ac8040(void* self);

struct Cls_140e6fa10 {
    uint8_t unk00[0x78];
    uint64_t field78;
    uint8_t unk80[0x8];
    uint64_t field88;
};

extern "C" void FUN_140e6fa10(Cls_140e6fa10* self)
{
    uint64_t value = DAT_143841aa8;
    uint64_t* p78 = &self->field78;
    if (static_cast<uint32_t>(value) == *reinterpret_cast<uint32_t*>(p78)) {
        return;
    }
    uint64_t* p88 = &self->field88;
    if (static_cast<uint32_t>(value) != *reinterpret_cast<uint32_t*>(p88)) {
        FUN_141ac8a60(p88, 0x1f4);
    }
    FUN_141ac8040(p78);
    *p88 = *p78;
}
}   // namespace f4m_140e6fa10

// @f4 0x140e6fa70
namespace f4m_140e6fa70 {
extern "C" uint64_t DAT_143841aa8;
extern "C" void FUN_141ac8a60(void* self, int value);
extern "C" void FUN_141ac8040(void* self);

struct Cls_140e6fa70 {
    uint8_t unk00[0x80];
    uint64_t field80;
    uint8_t unk88[0x8];
    uint64_t field90;
};

extern "C" void FUN_140e6fa70(Cls_140e6fa70* self)
{
    uint64_t id = DAT_143841aa8;
    if (static_cast<uint32_t>(id) == *reinterpret_cast<uint32_t*>(&self->field80)) {
        return;
    }
    if (static_cast<uint32_t>(id) != *reinterpret_cast<uint32_t*>(&self->field90)) {
        FUN_141ac8a60(&self->field90, 0x1f4);
    }
    FUN_141ac8040(&self->field80);
    self->field90 = self->field80;
}
}   // namespace f4m_140e6fa70

// @f4 0x140e6fb00
namespace f4m_140e6fb00 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalQwordAt8Offset3B0(const uint64_t* const* fields) {
    const uint64_t* values = fields[1];
    if (values && values[118]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e6fb00

// @f4 0x140e6fb20
namespace f4m_140e6fb20 {
// The part's value at +0x3d0.  src: reasoned name
struct Part {
    char unknown000[0x3d0];
    void* value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void* FUN_140e6fb20() const;
};

// The part's value, or null when there is no part.
void* Owner::FUN_140e6fb20() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e6fb20

// @f4 0x140e6fb40
namespace f4m_140e6fb40 {
// The part's setting at +0x3d0.  src: reasoned name
struct Part {
    char unknown000[0x3d0];
    void* setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e6fb40(void* value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e6fb40(void* value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e6fb40

// @f4 0x140e6fb60
namespace f4m_140e6fb60 {
struct FUN_140e6fb60_Target
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" void FUN_140e6fb60(FUN_140e6fb60_Target* self)
{
    uint64_t rax_val = self->unk08;

    if (rax_val != 0)
    {
        uint64_t* target = (uint64_t*)rax_val;
        target[0x3c8 / 8] = 0;
    }
}
}   // namespace f4m_140e6fb60

// @f4 0x140e6fb80
namespace f4m_140e6fb80 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x49e.  src: reasoned name
struct Part {
    char unknown000[0x49e];
    bool flag;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    bool FUN_140e6fb80() const;
};

// The part's value, or the default when there is no part.
bool Owner::FUN_140e6fb80() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e6fb80

// @f4 0x140e6fba0
namespace f4m_140e6fba0 {
// The part's byte setting at +0x49e.  src: reasoned name
struct Part {
    char unknown000[0x49e];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e6fba0(bool value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e6fba0(bool value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e6fba0

// @f4 0x140e6fe70
namespace f4m_140e6fe70 {
class TESForm
{
public:
	virtual ~TESForm();

	bool IsDeleted() const { return (formFlags >> 5) & 1; }
	bool IsFlag21() const { return (formFlags >> 21) & 1; }

	void* sourceFiles;
	uint32_t formFlags;
	uint32_t formID;
	uint16_t inGameFormFlags;
	uint8_t formType;
};

class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
	uint32_t QRefCount() const { return refCount & 0x3FF; }
	void DecRefCount()
	{
		if ((_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) & 0x3FF) == 0)
		{
			DeleteThis();
		}
	}
};

class ExtraDataList;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
	uint8_t pad30[0xd0 - 0x30];
	NiPoint3 location;
	uint8_t padDC[0x100 - 0xdc];
	ExtraDataList* extraList;
};

class Actor;

extern uint32_t DAT_1438cce04;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() { handle.handle = DAT_1438cce04; }
	BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
	operator bool() const { return handle.handle != 0; }

	Handle handle;
};

template <class T>
class NiPointer
{
public:
	NiPointer() : object(0) {}
	T* get() const { return object; }

	T* object;
};

class HandleManager;

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface
{
public:
	static BSPointerHandle<T> CreateHandle(T* ptr);
	static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& ptr);
	static BSPointerHandle<T> GetHandle(T* ptr)
	{
		if (ptr && ptr->QRefCount() == 0)
		{
			return BSPointerHandle<T>();
		}
		return CreateHandle(ptr);
	}
};

class ExtraDataList
{
public:
	BSPointerHandle<TESObjectREFR> GetContainerReferenceHandle() const;
};

class TESPackage
{
public:
	uint8_t pad00[0x24];
	uint8_t packageType;
	uint8_t pad25[0x40 - 0x25];
	void* packData;
};

class MiddleHighProcessData
{
public:
	uint8_t pad00[0xe8];
	NiPoint3 targetLocation;
};

class AIProcess
{
public:
	void ClearTarget();
	void SetTarget(Actor* actor, BSPointerHandle<TESObjectREFR> target);
	bool SetTargetForPackage(Actor* actor);

private:
	void GetTargetForPackage(Actor* actor, TESPackage* package, NiPointer<TESObjectREFR>& target);

public:
	void* middleLow;
	MiddleHighProcessData* middleHigh;
	void* high;
	void* packageLock;
	TESPackage* package;
};

TESPackage* FUN_140e2a710(AIProcess* process);
void FUN_1403f4c10(TESObjectREFR* ref, bool update);

// src: PC_PDB_2019 0x140e6fe70
bool AIProcess::SetTargetForPackage(Actor* actor)
{
	if (middleHigh)
	{
		ClearTarget();
		TESPackage* currentPackage = FUN_140e2a710(this);
		if (currentPackage && (currentPackage->packData || currentPackage->packageType == 12 || currentPackage->packageType == 13))
		{
			BSPointerHandle<TESObjectREFR> handle;
			NiPointer<TESObjectREFR> target;
			BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer(handle, target);
			GetTargetForPackage(actor, currentPackage, target);
			TESObjectREFR* ref = target.get();
			SetTarget(actor, BSPointerHandleManagerInterface<TESObjectREFR>::GetHandle(ref));
			bool result;
			if (ref)
			{
				if (ref->IsFlag21())
				{
					ClearTarget();
					result = false;
				}
				else
				{
					if (ref->IsDeleted())
					{
						BSPointerHandle<TESObjectREFR> container = ref->extraList->GetContainerReferenceHandle();
						if (container)
						{
							SetTarget(actor, container);
						}
					}
					middleHigh->targetLocation = ref->location;
					FUN_1403f4c10(ref, true);
					result = true;
				}
				ref->DecRefCount();
			}
			else
			{
				result = false;
			}
			return result;
		}
	}
	else
	{
		TESPackage* currentPackage = package;
		BSPointerHandle<TESObjectREFR> handle;
		NiPointer<TESObjectREFR> target;
		BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer(handle, target);
		GetTargetForPackage(actor, currentPackage, target);
		TESObjectREFR* ref = target.get();
		SetTarget(actor, BSPointerHandleManagerInterface<TESObjectREFR>::GetHandle(ref));
		if (ref)
		{
			ref->DecRefCount();
			return true;
		}
		return false;
	}
	return false;
}
}   // namespace f4m_140e6fe70
