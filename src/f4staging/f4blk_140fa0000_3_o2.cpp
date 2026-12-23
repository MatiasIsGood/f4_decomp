// src/f4staging/f4blk_140fa0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"

// @f4 0x140fa3310
namespace f4m_140fa3310 {
struct NiPoint4
{
    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;

    NiTransform() : m_fScale(1.0f) {}
};

class bhkWorld;
struct NiNode;

struct TESObjectCELL
{
    bhkWorld* GetHavokWorld();
};

struct NiAVObject
{
    virtual void niav_slot00() {}
    virtual void niav_slot01() {}
    virtual void niav_slot02() {}
    virtual void niav_slot03() {}
    virtual NiNode* IsNode() { return 0; }
};

struct HavokExtraData
{
    void* vtable;
    uint64_t refCountAndName;
    void* nextExtra;
    uint32_t flags;
};

struct LOADED_REF_DATA
{
    void* handleListHead;
    void* spData3D;
    void* pCurrentWaterType;
    float fRelevantWaterHeight;
    float fCachedRadius;
    uint16_t iFlags;
    int16_t iUnderwaterCount;
};

struct InitHavokTagCreator
{
    InitHavokTagCreator() {}
};

extern "C" HavokExtraData* FUN_140fa3bf0(NiAVObject* obj, const void* tag, const InitHavokTagCreator& creator);
extern "C" uint8_t DAT_145fff0f8[];

struct TESObjectREFR
{
    uint64_t formField08;
    uint64_t formField10;
    uint64_t formField18;
    uint64_t formField20;
    uint64_t formField28;
    uint64_t formField30;
    uint64_t formField38;
    uint64_t formField40;
    uint64_t formField48;
    uint64_t formField50;
    uint64_t formField58;
    uint64_t formField60;
    uint64_t formField68;
    uint64_t formField70;
    uint64_t formField78;
    uint64_t formField80;
    uint64_t formField88;
    uint64_t formField90;
    uint64_t formField98;
    uint64_t formFieldA0;
    uint64_t formFieldA8;
    uint64_t formFieldB0;
    TESObjectCELL* pParentCell;
    uint64_t refFieldC0;
    uint64_t refFieldC8;
    uint64_t refFieldD0;
    uint64_t refFieldD8;
    uint64_t refFieldE0;
    uint64_t refFieldE8;
    LOADED_REF_DATA* pLoadedData;

    NiMatrix3& GetOrientation(NiMatrix3& out) const;

    virtual void vslot_000() {}
    virtual void vslot_001() {}
    virtual void vslot_002() {}
    virtual void vslot_003() {}
    virtual void vslot_004() {}
    virtual void vslot_005() {}
    virtual void vslot_006() {}
    virtual void vslot_007() {}
    virtual void vslot_008() {}
    virtual void vslot_009() {}
    virtual void vslot_010() {}
    virtual void vslot_011() {}
    virtual void vslot_012() {}
    virtual void vslot_013() {}
    virtual void vslot_014() {}
    virtual void vslot_015() {}
    virtual void vslot_016() {}
    virtual void vslot_017() {}
    virtual void vslot_018() {}
    virtual void vslot_019() {}
    virtual void vslot_020() {}
    virtual void vslot_021() {}
    virtual void vslot_022() {}
    virtual void vslot_023() {}
    virtual void vslot_024() {}
    virtual void vslot_025() {}
    virtual void vslot_026() {}
    virtual void vslot_027() {}
    virtual void vslot_028() {}
    virtual void vslot_029() {}
    virtual void vslot_030() {}
    virtual void vslot_031() {}
    virtual void vslot_032() {}
    virtual void vslot_033() {}
    virtual void vslot_034() {}
    virtual void vslot_035() {}
    virtual void vslot_036() {}
    virtual void vslot_037() {}
    virtual void vslot_038() {}
    virtual void vslot_039() {}
    virtual void vslot_040() {}
    virtual void vslot_041() {}
    virtual void vslot_042() {}
    virtual void vslot_043() {}
    virtual void vslot_044() {}
    virtual void vslot_045() {}
    virtual void vslot_046() {}
    virtual void vslot_047() {}
    virtual void vslot_048() {}
    virtual void vslot_049() {}
    virtual void vslot_050() {}
    virtual void vslot_051() {}
    virtual void vslot_052() {}
    virtual void vslot_053() {}
    virtual void vslot_054() {}
    virtual void vslot_055() {}
    virtual void vslot_056() {}
    virtual void vslot_057() {}
    virtual void vslot_058() {}
    virtual void vslot_059() {}
    virtual void vslot_060() {}
    virtual void vslot_061() {}
    virtual void vslot_062() {}
    virtual void vslot_063() {}
    virtual void vslot_064() {}
    virtual void vslot_065() {}
    virtual void vslot_066() {}
    virtual void vslot_067() {}
    virtual void vslot_068() {}
    virtual void vslot_069() {}
    virtual void vslot_070() {}
    virtual void vslot_071() {}
    virtual void vslot_072() {}
    virtual void vslot_073() {}
    virtual void vslot_074() {}
    virtual void vslot_075() {}
    virtual void vslot_076() {}
    virtual void vslot_077() {}
    virtual void vslot_078() {}
    virtual void vslot_079() {}
    virtual void vslot_080() {}
    virtual void vslot_081() {}
    virtual void vslot_082() {}
    virtual void vslot_083() {}
    virtual void vslot_084() {}
    virtual void vslot_085() {}
    virtual void vslot_086() {}
    virtual void vslot_087() {}
    virtual void vslot_088() {}
    virtual void vslot_089() {}
    virtual void vslot_090() {}
    virtual void vslot_091() {}
    virtual void vslot_092() {}
    virtual void vslot_093() {}
    virtual void vslot_094() {}
    virtual void vslot_095() {}
    virtual void vslot_096() {}
    virtual void vslot_097() {}
    virtual void vslot_098() {}
    virtual void vslot_099() {}
    virtual void vslot_100() {}
    virtual void vslot_101() {}
    virtual void vslot_102() {}
    virtual void vslot_103() {}
    virtual void vslot_104() {}
    virtual void vslot_105() {}
    virtual void vslot_106() {}
    virtual void vslot_107() {}
    virtual void vslot_108() {}
    virtual void vslot_109() {}
    virtual void vslot_110() {}
    virtual void vslot_111() {}
    virtual void vslot_112() {}
    virtual void vslot_113() {}
    virtual void vslot_114() {}
    virtual void vslot_115() {}
    virtual void vslot_116() {}
    virtual void vslot_117() {}
    virtual void vslot_118() {}
    virtual void vslot_119() {}
    virtual void vslot_120() {}
    virtual void vslot_121() {}
    virtual void vslot_122() {}
    virtual void vslot_123() {}
    virtual void vslot_124() {}
    virtual void vslot_125() {}
    virtual void vslot_126() {}
    virtual void vslot_127() {}
    virtual void vslot_128() {}
    virtual void vslot_129() {}
    virtual void vslot_130() {}
    virtual void vslot_131() {}
    virtual void vslot_132() {}
    virtual void InitHavok() {}
    virtual void vslot_134() {}
    virtual void vslot_135() {}
    virtual void vslot_136() {}
    virtual void vslot_137() {}
    virtual void vslot_138() {}
    virtual void vslot_139() {}
    virtual NiAVObject* Get3D() { return 0; }
};

class BarrierProjectile : public TESObjectREFR
{
public:
    virtual void InitHavok();
};

// src: PC_PDB_2019 0x140fa3310
void BarrierProjectile::InitHavok()
{
    bhkWorld* world;
    if (pParentCell != 0)
        world = pParentCell->GetHavokWorld();
    else
        world = 0;

    NiNode* node = Get3D()->IsNode();
    if (world != 0 && node != 0)
    {
        NiTransform trn;
        GetOrientation(trn.m_Rotate);
        trn.m_fScale = 1.0f;
        HavokExtraData* extra = FUN_140fa3bf0(Get3D(), DAT_145fff0f8, InitHavokTagCreator());
        extra->flags |= 2;
    }

    if (pLoadedData != 0)
        pLoadedData->iFlags |= 1;
}
}   // namespace f4m_140fa3310

// @f4 0x140fa33c0
namespace f4m_140fa33c0 {
// Processes the barrier's impacts through the projectile's version, then FUN_140fa4060, and clears bit 0x400000 of
// the flags; returns the projectile's result.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

// src: RTTI (Projectile), flags after CommonLibF4 Projectiles.h
class Projectile
{
public:
    virtual ~Projectile();

    bool FUN_140fcc660();   // Projectile::ProcessImpacts (src: CommonLibF4 Projectiles.h, slot D0)
    unsigned char unknown008[0x258];
    uint64_t flags;   // 260
};

// src: RTTI (BarrierProjectile; Projectile first)
class BarrierProjectile : public Projectile
{
public:
    bool ProcessImpacts();   // src: CommonLibF4 Projectiles.h (Projectile slot D0; vtable from the f4decomp symbol map)
    void FUN_140fa4060();
};

bool BarrierProjectile::ProcessImpacts()
{
    bool result = FUN_140fcc660();
    FUN_140fa4060();
    flags &= ~0x400000ull;
    return result;
}
}   // namespace f4m_140fa33c0

// @f4 0x140fa3400
namespace f4m_140fa3400 {
// Updates a barrier projectile: once its age reaches the lifetime its base projectile form gives, it is killed.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types; fields after CommonLibF4 TESObjectREFRs.h, Projectiles.h and
// TESBoundObjects.h.
// src: RTTI (TESBoundObject)
class TESBoundObject
{
public:
    virtual ~TESBoundObject();
};

struct BGSProjectileData
{
    unsigned char unknown00[0x68];
    float lifetime;
};

// src: RTTI (BGSProjectile)
class BGSProjectile : public TESBoundObject
{
public:
    unsigned char unknown008[0xB8];
    BGSProjectileData data;
};

struct OBJ_REFR
{
    unsigned char unknown00[0x20];
    TESBoundObject* objectReference;
};

// src: RTTI (Projectile)
class Projectile
{
public:
    void FUN_140fcb600();   // ends the projectile (Skyrim SE counterpart: Projectile::Kill, skyrim_decomp)

    unsigned char unknown000[0xC0];
    OBJ_REFR data;
    unsigned char unknown0E8[0x13C];
    float age;
};

// src: RTTI (BarrierProjectile)
class BarrierProjectile : public Projectile
{
public:
    void FUN_140fa3400(float delta);
};

void BarrierProjectile::FUN_140fa3400(float delta)
{
    BGSProjectile* base = static_cast<BGSProjectile*>(data.objectReference);
    if (!(base->data.lifetime > age))
        FUN_140fcb600();
}
}   // namespace f4m_140fa3400

// @f4 0x140fa3430
namespace f4m_140fa3430 {
// Growable byte buffer used when saving.
struct SaveBuffer
{
    void* unk00;
    uint8_t* data;      // 0x08
    uint32_t capacity;  // 0x10
    uint32_t size;      // 0x14
};

void FUN_140d0a110(SaveBuffer* buffer, uint32_t newCapacity);

struct BarrierProjectile
{
    uint8_t unk000[0x270];
    float barrierValue;  // 0x270

    void FUN_140fa3430(SaveBuffer* buffer);
};

void FUN_140fcd580(BarrierProjectile* projectile, SaveBuffer* buffer);

// Saves the base projectile data, then appends the barrier value.
void BarrierProjectile::FUN_140fa3430(SaveBuffer* buffer)
{
    FUN_140fcd580(this, buffer);
    float value = barrierValue;
    uint32_t newSize = buffer->size + sizeof(float);
    if (newSize > buffer->capacity)
        FUN_140d0a110(buffer, newSize);
    *reinterpret_cast<float*>(buffer->data + buffer->size) = value;
    buffer->size = newSize;
}
}   // namespace f4m_140fa3430

// @f4 0x140fa3490
namespace f4m_140fa3490 {
// Loads a barrier projectile from a save: the projectile's own state, then its width.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class BGSLoadFormBuffer
{
public:
    void FUN_140d06e20(void* data, uint32_t size, uint32_t elementSize);
};

// src: RTTI (Projectile)
class Projectile
{
public:
    void FUN_140fcdaa0(BGSLoadFormBuffer* buffer);   // Projectile::LoadGame, the base class's own

    unsigned char unknown000[0x270];
};

// src: RTTI (BarrierProjectile); width after CommonLibF4 Projectiles.h.
class BarrierProjectile : public Projectile
{
public:
    void FUN_140fa3490(BGSLoadFormBuffer* buffer);

    float width;
};

void BarrierProjectile::FUN_140fa3490(BGSLoadFormBuffer* buffer)
{
    Projectile::FUN_140fcdaa0(buffer);
    buffer->FUN_140d06e20(&width, sizeof(width), sizeof(width));
}
}   // namespace f4m_140fa3490

// @f4 0x140fa34d0
namespace f4m_140fa34d0 {
void FUN_140fcdf10();

void FUN_140fa34d0(void)
{
    FUN_140fcdf10();
    return;
}
}   // namespace f4m_140fa34d0

// @f4 0x140fa34e0
namespace f4m_140fa34e0 {
void FUN_140fcdf70();

void FUN_140fa34e0(void)
{
    FUN_140fcdf70();
    return;
}
}   // namespace f4m_140fa34e0

// @f4 0x140fa34f0
namespace f4m_140fa34f0 {
// Reverts a barrier projectile: the projectile's own revert, then its width goes back to zero.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

class BGSLoadFormBuffer;

// Private stand-ins until include/ has the types.
// src: RTTI (Projectile)
class Projectile
{
public:
    void FUN_140fce030(BGSLoadFormBuffer* buffer);   // Projectile::Revert, the base class's own

    unsigned char unknown000[0x270];
};

// src: RTTI (BarrierProjectile); width after CommonLibF4 Projectiles.h.
class BarrierProjectile : public Projectile
{
public:
    void FUN_140fa34f0(BGSLoadFormBuffer* buffer);

    float width;
};

void BarrierProjectile::FUN_140fa34f0(BGSLoadFormBuffer* buffer)
{
    Projectile::FUN_140fce030(buffer);
    width = 0.0f;
}
}   // namespace f4m_140fa34f0

// @f4 0x140fa36a0
namespace f4m_140fa36a0 {
class BarrierProjectile;

bool FUN_140fa36a0(const BarrierProjectile*)
{
    return false;
}
}   // namespace f4m_140fa36a0

// @f4 0x140fa36b0
namespace f4m_140fa36b0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140fa36b0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140fa36b0

// @f4 0x140fa36c0
namespace f4m_140fa36c0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fa36c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa36c0

// @f4 0x140fa3740
namespace f4m_140fa3740 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fa3740(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa3740

// @f4 0x140fa37c0
namespace f4m_140fa37c0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fa37c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa37c0

// @f4 0x140fa3850
namespace f4m_140fa3850 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fa3850(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fa3850

// @f4 0x140fa38a0
namespace f4m_140fa38a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fa38a0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fa38a0

// @f4 0x140fa3920
namespace f4m_140fa3920 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140fa3920(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fa3920

// @f4 0x140fa3940
namespace f4m_140fa3940 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140fa3940(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fa3940

// @f4 0x140fa39b0
namespace f4m_140fa39b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fa39b0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fa39b0

// @f4 0x140fa3a00
namespace f4m_140fa3a00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fa3a00(ManagedObject* const& object)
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
}   // namespace f4m_140fa3a00

// @f4 0x140fa3a60
namespace f4m_140fa3a60 {
class MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* FUN_141cade40(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* FUN_140fa3a60()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_141cade40(storage);
    }
    return nullptr;
}
}   // namespace f4m_140fa3a60

// @f4 0x140fa3ac0
namespace f4m_140fa3ac0 {
class MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* FUN_141cade40(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* FUN_140fa3ac0()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_141cade40(storage);
    }
    return nullptr;
}
}   // namespace f4m_140fa3ac0

// @f4 0x140fa3bf0
namespace f4m_140fa3bf0 {
struct SubMap_140fa3bf0 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void FUN_141b0f2e0(void* mgr, void* ptr, bool zero);
extern "C" SubMap_140fa3bf0* FUN_1401cdab0(void* ptr, uint32_t arg);
extern "C" void FUN_1401cdb60(SubMap_140fa3bf0* sub);
extern "C" void FUN_141b109b0(void* lock);
extern "C" void FUN_141b10c00(void* lock);
extern "C" void FUN_140fa3b30(SubMap_140fa3bf0* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

static inline void* GetMemMgr_140fa3bf0() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AutoWriteLock_140fa3bf0 {
    void* lock;
    AutoWriteLock_140fa3bf0(void* l) : lock(l) {
        FUN_141b109b0(l);
    }
    ~AutoWriteLock_140fa3bf0() {
        if (lock) {
            FUN_141b10c00(lock);
        }
    }
};

struct AutoTag_140fa3bf0 {
    uint32_t prev;
    AutoTag_140fa3bf0(uint32_t v) { prev = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~AutoTag_140fa3bf0() { DAT_146a8c9c0 = prev; }
};

struct Handler_140fa3bf0 {
    uint64_t unk00[4];
    SubMap_140fa3bf0* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void Handler_140fa3bf0::Dispatch(void* a2, void* a3) {
    AutoTag_140fa3bf0 tag(0x3c);
    if (!subMap) {
        void* mem = FUN_141b0efd0(GetMemMgr_140fa3bf0(), sizeof(SubMap_140fa3bf0), 0, false);
        SubMap_140fa3bf0* created = mem ? FUN_1401cdab0(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock_140fa3bf0 guard(&created->lock);
            }
            FUN_1401cdb60(created);
            FUN_141b0f2e0(GetMemMgr_140fa3bf0(), created, false);
        }
    }
    FUN_140fa3b30(subMap, a2, a3);
}
}   // namespace f4m_140fa3bf0

// @f4 0x140fa3d30
namespace f4m_140fa3d30 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140fa3d30(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140fa3d30

// @f4 0x140fa3d50
namespace f4m_140fa3d50 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140fa3d50(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140fa3d50

// @f4 0x140fa3de4
namespace f4m_140fa3de4 {
// src: RTTI BarrierProjectile, ActorValueOwner secondary virtual table
// src: PC_PDB_2019 0x140fa3de4
// The suggested QLifetime name conflicts with the deleting destructor target.
// Q14: Model the deleting destructor slot explicitly in both interfaces.
// The primary view ends where the ActorValueOwner subobject begins.
class ProjectilePrimaryView : public TESForm
{
public:
    virtual void* FUN_140fa3df0(unsigned int flags);
    BSHandleRefObject handle;
    BSTEventSink<BSActiveGraphIfInactiveEvent> activeGraphSink;
    BSTEventSink<BSAnimationGraphEvent> animationSink;
    BSTEventSink<BGSInventoryListEvent::Event> inventorySink;
    IAnimationGraphManagerHolder graphHolder;
    IKeywordFormBase keywords;
};

class ActorValueOwnerDeletionSlot
{
public:
    virtual void* FUN_140fa3df0(unsigned int flags) = 0;
};

template<class Secondary>
class BarrierProjectileDeletionView : public ProjectilePrimaryView, public Secondary
{
public:
    BarrierProjectileDeletionView() {}
    virtual void* FUN_140fa3df0(unsigned int flags);
};

template BarrierProjectileDeletionView<ActorValueOwnerDeletionSlot>::BarrierProjectileDeletionView();
}   // namespace f4m_140fa3de4

// @f4 0x140fa3df0
namespace f4m_140fa3df0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BarrierProjectile;

void FUN_140fa2f20(BarrierProjectile* object);  // BarrierProjectile's destructor

// src: RTTI (slot 0 of BarrierProjectile's vtable, .?AVBarrierProjectile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BarrierProjectile* object, unsigned int flags)
{
    FUN_140fa2f20(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, true);
    }
    return object;
}
}   // namespace f4m_140fa3df0

// @f4 0x140fa3e50
namespace f4m_140fa3e50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140fc8320(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140fa3e50(void* apArg1, int apArg2)
{
    FUN_140fc8320(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140fa3e50

// @f4 0x140fa3eb0
namespace f4m_140fa3eb0 {
struct BarrierProjectile_CollisionData;  // BarrierProjectile::CollisionData

// BSTArray<BarrierProjectile::CollisionData, BSTArrayHeapAllocator>
struct BarrierProjectile_CollisionDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BarrierProjectile_CollisionDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140fa3eb0

// @f4 0x140fa3ee0
namespace f4m_140fa3ee0 {
extern "C" void FUN_140fc8320(void*);
extern "C" void FUN_141b111f0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
    uint64_t v9;
    uint64_t v10;
    uint64_t v11;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_140fa3ee0(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_140fc8320(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b111f0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140fa3ee0

// @f4 0x140fa3f60
namespace f4m_140fa3f60 {
// Projectile::ImpactData (96 bytes)
struct Projectile_ImpactData {
    // Projectile::ImpactData::~ImpactData  // src: modding community (Buffout 4 PDB)
    void FUN_140fc8320();

    uint8_t bytes[96];
};

// BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>
struct Projectile_ImpactDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void Projectile_ImpactDataArray::DestructItems(uint32_t start, uint32_t count)
{
    Projectile_ImpactData* item = &static_cast<Projectile_ImpactData*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->FUN_140fc8320();
        ++item;
    }
}
}   // namespace f4m_140fa3f60

// @f4 0x140fa3fa0
namespace f4m_140fa3fa0 {
class BarrierProjectile;

// src: RTTI (slot 232 of BarrierProjectile's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140fa3fa0(BarrierProjectile* object)
{
}
}   // namespace f4m_140fa3fa0

// @f4 0x140fa3fb0
namespace f4m_140fa3fb0 {
class BarrierProjectile;

bool FUN_140fa3fb0(const BarrierProjectile*)
{
    return true;
}
}   // namespace f4m_140fa3fb0

// @f4 0x140fa3fc0
namespace f4m_140fa3fc0 {
struct BarrierProjectile_CollisionData;  // BarrierProjectile::CollisionData

// BSTArray<BarrierProjectile::CollisionData, BSTArrayHeapAllocator>
struct BarrierProjectile_CollisionDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BarrierProjectile_CollisionDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BarrierProjectile::CollisionData) */);
}
}   // namespace f4m_140fa3fc0
