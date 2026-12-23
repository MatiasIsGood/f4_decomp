// src/f4staging/f4blk_140fa0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "BSSimpleList.h"

// @f4 0x140faf910
namespace f4m_140faf910 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x300];
	unsigned __int64 u300;
};

struct Memberd0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xd0];
	Memberd0_Object kd0;
};

void FUN_140e73f40(unsigned __int64, Arg1*, void*, float);

void FUN_140faf910(Object* apThis, Arg1* apArg1, float afArg2)
{
	if (apArg1)
	{
	unsigned __int64 v0 = apArg1->u300;
	if (v0)
	{
	if (afArg2 > 0.15f)
	{
	FUN_140e73f40(v0, apArg1, &apThis->kd0, 0.0f);
	return;
	}
	}
	}
}
}   // namespace f4m_140faf910

// @f4 0x140faf950
namespace f4m_140faf950 {
extern const unsigned char DAT_142c62ea8[];

struct NiAVObject {
    char pad[0xa0];
    NiPoint3 position;  // 0xa0
};
struct BGSSoundDescriptorForm;
struct BSISoundDescriptor;

// A sound handle: id, assumed-success flag and state.  src: PDB 1.10.155
struct BSSoundHandle {
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

struct TESObjectREFR {
    char vftable[8];
};

// The 31-bit allocation size and the internal-buffer flag.  src: PDB 1.10.155
struct SmallArrayCore {
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
};

// The allocator callback handed to AddUninitialized.  src: PDB 1.10.155
struct AllocatorFunctor {
    const unsigned char* vftable;
    void* allocator;

    explicit AllocatorFunctor(void* a) : vftable(DAT_142c62ea8), allocator(a) {}
};

// BSTSmallArray<BSSoundHandle, 4> as embedded in an Explosion.  src: PDB 1.10.155
struct SoundHandleArray {
    SmallArrayCore core;   // 0x00
    char pad0[4];          // 0x04
    void* buffer;          // 0x08
    char pad1[0x18];       // 0x10
    BSTArrayBase base;     // 0x28
};

struct Explosion : TESObjectREFR {
    char pad[0x550];
    SoundHandleArray SoundHandleA;  // 0x558
};

extern "C" void* FUN_140405e50(void* object);
extern "C" void* FUN_141ac9a70();
extern "C" float FUN_141accf10(void* manager, const void* point);
extern "C" unsigned int FUN_141b10d80(void* array, void* functor, unsigned int capacity, unsigned int itemSize);
extern "C" void FUN_141aca5d0(void* manager, void* handle, const void* descriptor, float distance, unsigned int flags, void* extra);
extern "C" bool FUN_141ac81f0(void* handle);
extern "C" void FUN_141ac8720(void* handle, void* object);
extern "C" void FUN_141ac8040(void* handle);

// Explosion::AddSound  // src: PC_PDB_2019 0x140faf950
bool FUN_140faf950(Explosion* self, const BGSSoundDescriptorForm& arSound)
{
    NiAVObject* object3D = (NiAVObject*)FUN_140405e50(self);
    float listenerDistance;
    if (object3D != nullptr) {
        const NiPoint3* point = &object3D->position;
        listenerDistance = FUN_141accf10(FUN_141ac9a70(), point);
    } else {
        listenerDistance = 0.0f;
    }

    BSSoundHandle newHandle;
    newHandle.iSoundID = 0xFFFFFFFF;
    newHandle.bAssumeSuccess = false;
    newHandle.eState = 0;

    const BGSSoundDescriptorForm* sound = &arSound;
    if (sound != nullptr)
        sound = (const BGSSoundDescriptorForm*)((const char*)sound + 0x20);

    FUN_141aca5d0(FUN_141ac9a70(), &newHandle, sound, listenerDistance, 0x10, nullptr);

    bool isValid = FUN_141ac81f0(&newHandle);
    if (isValid) {
        if (object3D != nullptr)
            FUN_141ac8720(&newHandle, object3D);
        FUN_141ac8040(&newHandle);

        SoundHandleArray* array = &self->SoundHandleA;
        AllocatorFunctor functor(array);
        unsigned int index = FUN_141b10d80(&array->base, &functor, array->core.uiAllocSize, 8);
        if (index != 0xFFFFFFFFu) {
            BSSoundHandle* buffer;
            if (array->core.uiUsingInternalBuffer)
                buffer = (BSSoundHandle*)&array->buffer;
            else
                buffer = (BSSoundHandle*)array->buffer;
            BSSoundHandle* slot = buffer + (unsigned __int64)index;
            if (slot != nullptr)
                *slot = newHandle;
        }
    }
    return isValid;
}
}   // namespace f4m_140faf950

// @f4 0x140fafa90
namespace f4m_140fafa90 {
struct Unk140fafa90Object;

struct Unk140fafa90Pair
{
    void* first;   // 0xE0
    void* second;  // 0xE8
};

struct Unk140fafa90Owner
{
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
    Unk140fafa90Pair pair;  // 0xE0
};

extern Unk140fafa90Owner* DAT_1459d6f88;

void FUN_140fafba0(Unk140fafa90Object* self);
bool FUN_140faf950(Unk140fafa90Object* self, void* entry);

struct Unk140fafa90Object
{
    bool FUN_140fafa90();

    bool HasFlag20() const { return (flags >> 5) & 1; }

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
    void* unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    Unk140fafa90Owner* owner;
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
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint32_t flags;
};

bool Unk140fafa90Object::FUN_140fafa90()
{
    FUN_140fafba0(this);
    bool found = false;
    if (owner)
    {
        void* first = owner->pair.first;
        void* second = owner->pair.second;
        found = first && FUN_140faf950(this, first);
        found = (second && FUN_140faf950(this, second)) || found;
    }
    if (unkB8 && HasFlag20() && DAT_1459d6f88)
    {
        void* first = DAT_1459d6f88->pair.first;
        void* second = DAT_1459d6f88->pair.second;
        found = (first && FUN_140faf950(this, first)) || found;
        found = (second && FUN_140faf950(this, second)) || found;
    }
    return found;
}
}   // namespace f4m_140fafa90

// @f4 0x140fafba0
namespace f4m_140fafba0 {
extern "C" bool FUN_141ac81f0(void* self);
extern "C" void FUN_141ac8110(void* self);

struct Cls_140fafba0 {
    uint8_t unk00[0x558];
    uint32_t flags;
    uint8_t unk55c[4];
    void* data;
    uint8_t unk568[0x18];
    uint32_t count;
};

extern "C" void FUN_140fafba0(Cls_140fafba0* self)
{
    uint32_t eax = self->count;
    void* rbx;
    if (eax == 0) {
        rbx = nullptr;
    } else if (self->flags & 0x80000000U) {
        rbx = &self->data;
    } else {
        rbx = self->data;
    }
    void* rdi = nullptr;
    if (eax != 0) {
        void* rcx;
        if (self->flags & 0x80000000U) {
            rcx = &self->data;
        } else {
            rcx = self->data;
        }
        rdi = reinterpret_cast<uint8_t*>(rcx) + static_cast<uint64_t>(eax) * 8;
    }
    if (rbx != rdi) {
        do {
            if (FUN_141ac81f0(rbx)) {
                FUN_141ac8110(rbx);
            }
            rbx = reinterpret_cast<uint8_t*>(rbx) + 8;
        } while (rbx != rdi);
    }
}
}   // namespace f4m_140fafba0

// @f4 0x140fafc30
namespace f4m_140fafc30 {
struct TrackedItem;

// Small array of item pointers: up to four inline (flag bit 31 set), otherwise on the heap.
struct ItemSmallArray
{
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        TrackedItem** heapItems;
        TrackedItem* localItems[4];
    };                  // 0x08
    uint32_t size;      // 0x28

    TrackedItem** data() { return (capacityAndFlags & 0x80000000) ? localItems : heapItems; }
    TrackedItem** begin() { return size == 0 ? 0 : data(); }
    TrackedItem** end() { return size == 0 ? 0 : data() + size; }
};

// Visitor that clears allValid when an item fails.
struct ValidityVisitor
{
    bool* allValid;
};

// Owner of the tracked items and the timing derived from them.
struct ItemTracker
{
    uint8_t headerData[0x528];
    float baseDelay;          // 0x528
    uint8_t pad52c[4];
    float delay;              // 0x530
    uint8_t pad534[0x24];
    ItemSmallArray items;     // 0x558
    uint8_t pad588[0x70];
    uint32_t flags;           // 0x5f8
};

void FUN_140fb4100(ItemSmallArray* items, ValidityVisitor* visitor);
uint64_t FUN_141ac8600(TrackedItem* const* item);

// When every item is valid, marks the tracker ready and sets the delay from the longest item time (in ms).
void FUN_140fafc30(ItemTracker* tracker)
{
    bool allValid = true;
    ValidityVisitor visitor = { &allValid };
    FUN_140fb4100(&tracker->items, &visitor);
    if (allValid)
    {
        tracker->flags |= 0x200;
        uint64_t longest = 0;
        TrackedItem** item = tracker->items.begin();
        TrackedItem** end = tracker->items.end();
        for (; item != end; ++item)
        {
            if (FUN_141ac8600(item) > longest)
                longest = FUN_141ac8600(item);
        }
        tracker->delay = (float)longest * 0.001f + tracker->baseDelay;
    }
}
}   // namespace f4m_140fafc30

// @f4 0x140fafe70
namespace f4m_140fafe70 {
// A reference-counted scene object (refcount after the vtable, deleted through DeleteThis).
class SharedSceneObject
{
public:
    virtual ~SharedSceneObject();
    virtual void DeleteThis();

    volatile long refCount;
};

struct SceneObjectOwner {
    uint8_t unknown000[0x588];
    SharedSceneObject* attachedObject;
};

extern void* DAT_146721b70;
void FUN_14280fd90(void* manager, SharedSceneObject* object);

// src: reasoned name (unregisters the attached object from its manager and drops the owner's reference)
void FUN_140fafe70(SceneObjectOwner* owner)
{
    if (owner->attachedObject) {
        FUN_14280fd90(DAT_146721b70, owner->attachedObject);
        SharedSceneObject* object = owner->attachedObject;
        if (object) {
            owner->attachedObject = nullptr;
            if (_InterlockedDecrement(&object->refCount) == 0) {
                object->DeleteThis();
            }
        }
    }
}
}   // namespace f4m_140fafe70

// @f4 0x140fafed0
namespace f4m_140fafed0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

struct BSPointerHandle {
    uint32_t iBits;
};

extern "C" {
extern uint32_t DAT_1438cce04;
void FUN_14000a8a0(BSPointerHandle* ahTarget, TESObjectREFR* apTarget);
}

class Explosion {
public:
    struct ExplodedLimb {
        uint8_t pad00[0x10];
    };

    struct ExplosionTarget {
        BSPointerHandle hRef;
        uint8_t pad04[0x0c];
        BSTArray<ExplodedLimb, BSTArrayHeapAllocator> LimbArray;
    };

    uint8_t pad00[0x548];
    BSSimpleList<ExplosionTarget*> TargetList;

    BSTArray<ExplodedLimb, BSTArrayHeapAllocator> const* GetAffectedLimbArray(TESObjectREFR* apTarget);
};

// src: PC_PDB_2019 0x140fafed0
BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator> const* Explosion::GetAffectedLimbArray(TESObjectREFR* apTarget)
{
    BSTArray<ExplodedLimb, BSTArrayHeapAllocator>* p_LimbArray = 0;
    BSPointerHandle hTarget;
    if (apTarget != 0 && (apTarget->m_uiRefCount & 0x3FF) == 0) {
        hTarget.iBits = DAT_1438cce04;
    } else {
        BSPointerHandle ahTarget;
        FUN_14000a8a0(&ahTarget, apTarget);
        hTarget = ahTarget;
    }

    BSSimpleList<ExplosionTarget*>* p_TargetList = &TargetList;
    do {
        if (p_TargetList == 0 || (p_TargetList->m_pkNext == 0 && p_TargetList->m_item == 0))
            break;
        ExplosionTarget* m_item = p_TargetList->m_item;
        if (m_item != 0 && m_item->hRef.iBits == hTarget.iBits)
            p_LimbArray = &m_item->LimbArray;
        p_TargetList = p_TargetList->m_pkNext;
    } while (p_LimbArray == 0);

    return p_LimbArray;
}
}   // namespace f4m_140fafed0

// @f4 0x140faff50
namespace f4m_140faff50 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x18.  src: reasoned name
struct Part {
    char unknown000[0x18];
    Member member;
};

// An object with an optional part at +0x5a8.  src: reasoned name
struct Owner {
    char unknown000[0x5a8];
    Part* part;

    Member* FUN_140faff50() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_140faff50() const
{
    return part ? &part->member : 0;
}
}   // namespace f4m_140faff50

// @f4 0x140faff70
namespace f4m_140faff70 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

class bhkWorld;

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

struct Counted {
    virtual void Unk00();
    virtual void Destroy();
    uint32_t refCount;
};

struct ExplosionRef {
    void** vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    TESObjectCELL* cell;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1a0;
    void* unk1a8;
    void* unk1b0;
    void* unk1b8;
    void* unk1c0;
    void* unk1c8;
    void* unk1d0;
    void* unk1d8;
    void* unk1e0;
    void* unk1e8;
    void* unk1f0;
    void* unk1f8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2a0;
    void* unk2a8;
    void* unk2b0;
    void* unk2b8;
    void* unk2c0;
    void* unk2c8;
    void* unk2d0;
    void* unk2d8;
    void* unk2e0;
    void* unk2e8;
    void* unk2f0;
    void* unk2f8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3a0;
    void* unk3a8;
    void* unk3b0;
    void* unk3b8;
    void* unk3c0;
    void* unk3c8;
    void* unk3d0;
    void* unk3d8;
    void* unk3e0;
    void* unk3e8;
    void* unk3f0;
    void* unk3f8;
    void* unk400;
    void* unk408;
    void* unk410;
    void* unk418;
    void* unk420;
    void* unk428;
    void* unk430;
    void* unk438;
    void* unk440;
    void* unk448;
    void* unk450;
    void* unk458;
    void* unk460;
    void* unk468;
    void* unk470;
    void* unk478;
    void* unk480;
    void* unk488;
    void* unk490;
    void* unk498;
    void* unk4a0;
    void* unk4a8;
    void* unk4b0;
    void* unk4b8;
    void* unk4c0;
    void* unk4c8;
    void* unk4d0;
    void* unk4d8;
    void* unk4e0;
    void* unk4e8;
    void* unk4f0;
    void* unk4f8;
    void* unk500;
    void* unk508;
    void* unk510;
    void* unk518;
    void* unk520;
    void* unk528;
    void* unk530;
    void* unk538;
    void* unk540;
    void* unk548;
    void* unk550;
    void* unk558;
    void* unk560;
    void* unk568;
    void* unk570;
    void* unk578;
    void* unk580;
    Counted* held;
};

extern void* DAT_146721b70;
void FUN_140404710(ExplosionRef* self);
bool FUN_1403f6880(void* p);
void FUN_1403f6440(void* p);
void FUN_14280fd90(void* a, void* b);
void FUN_140fafba0(ExplosionRef* self);
void* FUN_1403c2980(TESObjectCELL* cell);
void FUN_141cbcb60(void* a, void* b);
void FUN_141d70d60(void* p, bool a, uint32_t b);

void FUN_140faff70(ExplosionRef* self)
{
    FUN_140404710(self);
    void* target = ((void* (*)(ExplosionRef*))self->vtable[0x460 / 8])(self);
    if (target) {
        ContextSave context(0x5d);
        void* part = ((void* (*)(void*))(*(void***)target)[4])(target);
        if (part && FUN_1403f6880(part))
            FUN_1403f6440(part);
        if (self->held) {
            FUN_14280fd90(DAT_146721b70, self->held);
            if (self->held) {
                Counted* old = self->held;
                self->held = 0;
                uint32_t n = _InterlockedDecrement((long*)&old->refCount);
                if (n == 0)
                    old->Destroy();
            }
        }
        FUN_140fafba0(self);
        TESObjectCELL* cell = self->cell;
        if (cell) {
            void* thing = FUN_1403c2980(cell);
            if (thing)
                FUN_141cbcb60(thing, target);
            if (cell->GetHavokWorld())
                FUN_141d70d60(target, true, 0);
        }
        context.Restore();
    }
}
}   // namespace f4m_140faff70
