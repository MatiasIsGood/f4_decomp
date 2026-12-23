// src/f4staging/f4blk_1403f0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1403f33f0
namespace f4m_1403f33f0 {
void FUN_1403f33f0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg2 == 0)) {
        if (!(static_cast<uint32_t>(arg3) == 0)) {
            __stosd(reinterpret_cast<unsigned long*>(arg2), static_cast<unsigned long>(0), static_cast<uint64_t>(static_cast<uint32_t>(arg3)));
        }
    }
}
}   // namespace f4m_1403f33f0

// @f4 0x1403f3420
namespace f4m_1403f3420 {
class NiAVObject;

struct TESForm_1403f3420
{
    unsigned char pad[0x1a];
    unsigned char formType;
};

struct TESFormBase_1403f3420
{
    virtual ~TESFormBase_1403f3420();
    unsigned char pad[0x18];
};

struct HandleRefBase_1403f3420
{
    virtual void unk00();
    virtual void Release();
    long refCount;
};

struct TESFormPtr_1403f3420
{
    TESForm_1403f3420* form;
};

class TESObjectREFR : public TESFormBase_1403f3420, public HandleRefBase_1403f3420
{
public:
    unsigned char pad30[0xb0];
    TESFormPtr_1403f3420 typeInfo;

    static unsigned int GetLightingObjectType(NiAVObject* ap3D);
};

extern "C" TESObjectREFR* FUN_140408580(NiAVObject*);

// src: PC_PDB_2019 0x1403f3420
unsigned int TESObjectREFR::GetLightingObjectType(NiAVObject* ap3D)
{
    unsigned int result = 0;
    if (ap3D)
    {
        TESObjectREFR* ref = FUN_140408580(ap3D);
        if (ref)
        {
            _InterlockedIncrement(&ref->refCount);
            unsigned char formType = ref->typeInfo.form->formType;
            switch (formType)
            {
            case 0x1b:
            case 0x20:
            case 0x24:
            case 0x25:
                result = 1;
                break;
            case 0x1f:
            case 0x2a:
            case 0x37:
                result = 2;
                break;
            case 0x2d:
                result = 3;
                break;
            case 0x1d:
            case 0x2b:
            case 0x2c:
                result = 4;
                break;
            case 0x21:
            case 0x23:
            case 0x2f:
            case 0x8f:
                result = 5;
                break;
            default:
                result = 6;
                break;
            }

            HandleRefBase_1403f3420* handle = ref;
            long oldRefCount = _InterlockedExchangeAdd(&handle->refCount, -1) - 1;
            if ((oldRefCount & 0x3ff) == 0)
                handle->Release();
        }
    }
    return result;
}
}   // namespace f4m_1403f3420

// @f4 0x1403f3570
namespace f4m_1403f3570 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
class MemoryContext {
    unsigned previous;
public:
    explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

template<int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned iBits;
    BSUntypedPointerHandle() : iBits(0) {}
};
template<class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    template<class U> BSPointerHandle(const BSPointerHandle<U, Handle>& other) { this->iBits = other.iBits; }
};
class HandleManager;
template<class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apPtr) throw();
};

class TESObjectREFR {
public:
    static void* operator new(size_t blocksize) throw();
    static void operator delete(void*);
    TESObjectREFR() throw();
    static BSPointerHandle<TESObjectREFR> CreateReference(unsigned char aeType, bool abadd);
    char refrData[0x110];
};
class Actor : public TESObjectREFR {
public:
    Actor(bool abadd) throw();
    char actorData[0x490 - 0x110];
};
class MissileProjectile : public TESObjectREFR {
public:
    MissileProjectile() throw();
    char projectileData[0x2c0 - 0x110];
};
class ArrowProjectile : public TESObjectREFR {
public:
    ArrowProjectile() throw();
    char projectileData[0x2d0 - 0x110];
};
class GrenadeProjectile : public TESObjectREFR {
public:
    GrenadeProjectile() throw();
    char projectileData[0x280 - 0x110];
};
class BeamProjectile : public TESObjectREFR {
public:
    BeamProjectile() throw();
    char projectileData[0x380 - 0x110];
};
class FlameProjectile : public TESObjectREFR {
public:
    char projectileData[0x280 - 0x110];
};
extern FlameProjectile* FUN_140fb6e00(void* self) throw();  // FlameProjectile::FlameProjectile
class ConeProjectile : public TESObjectREFR {
public:
    ConeProjectile() throw();
    char projectileData[0x2b0 - 0x110];
};
class BarrierProjectile : public TESObjectREFR {
public:
    BarrierProjectile() throw();
    char projectileData[0x290 - 0x110];
};
class Hazard : public TESObjectREFR {
public:
    Hazard() throw();
    char hazardData[0x150 - 0x110];
};
namespace Workshop {
    void InitWorkshopItem(TESObjectREFR& arRefr) throw();
}

// src: PC_PDB_2019 0x1403f3570
BSPointerHandle<TESObjectREFR> TESObjectREFR::CreateReference(unsigned char aeType, bool abadd) {
    MemoryContext scope(100);
    BSPointerHandle<TESObjectREFR> result;
    TESObjectREFR* ref = 0;
    switch (aeType) {
    case 0x40: ref = new TESObjectREFR; break;
    case 0x41: {
        Actor* actor = new Actor(abadd);
        ref = actor;
        result = BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(actor);
        break;
    }
    case 0x42: ref = new MissileProjectile; break;
    case 0x43: ref = new ArrowProjectile; break;
    case 0x44: ref = new GrenadeProjectile; break;
    case 0x45: ref = new BeamProjectile; break;
    case 0x46: {
        void* memory = TESObjectREFR::operator new(sizeof(FlameProjectile));
        ref = memory ? FUN_140fb6e00(memory) : 0;
        break;
    }
    case 0x47: ref = new ConeProjectile; break;
    case 0x48: ref = new BarrierProjectile; break;
    case 0x49: ref = new Hazard; break;
    }
    if (!result.iBits)
        result = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(ref);
    Workshop::InitWorkshopItem(*ref);
    return result;
}
}   // namespace f4m_1403f3570

// @f4 0x1403f3770
namespace f4m_1403f3770 {
// FUN_1403f3770: passes the call on to the object held at +0xE0.
// src: reasoned (name unknown)
struct Inner_1403f3770 {
    uint64_t unk00;  // 00

    void FUN_1403f3790();
};

struct Object_1403f3770 {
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
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    Inner_1403f3770* inner;  // E0

    void FUN_1403f3770();
};

void Object_1403f3770::FUN_1403f3770()
{
    inner->FUN_1403f3790();
}
}   // namespace f4m_1403f3770

// @f4 0x1403f3790
namespace f4m_1403f3790 {
// Category codes; they continue from '@' (none).
enum ProjectileSourceCategory
{
    kCategory_None = 0x40,
    kCategory_Actor = 0x41,
    kCategory_Missile = 0x42,
    kCategory_Arrow = 0x43,
    kCategory_Lobber = 0x44,
    kCategory_Beam = 0x45,
    kCategory_Flame = 0x46,
    kCategory_Cone = 0x47,
    kCategory_Barrier = 0x48,
    kCategory_Hazard = 0x49
};

// Form types (TESForm::formType at +0x1A).
enum
{
    kFormType_NPC = 0x2D,
    kFormType_PROJ = 0x33,
    kFormType_HAZD = 0x34
};

// BGSProjectile data flags: the projectile type lives in bits 16-22.
enum
{
    kProjectileType_Mask = 0x7F0000,
    kProjectileType_Missile = 0x10000,
    kProjectileType_Lobber = 0x20000,
    kProjectileType_Beam = 0x40000,
    kProjectileType_Flame = 0x80000,
    kProjectileType_Cone = 0x100000,
    kProjectileType_Barrier = 0x200000,
    kProjectileType_Arrow = 0x400000
};

// Only the fields this function reads.
class TESForm
{
public:
    void* vtable;          // 00
    void* sourceFiles;     // 08
    uint32_t formFlags;    // 10
    uint32_t formID;       // 14
    uint16_t inGameFormFlags; // 18
    uint8_t formType;      // 1A
};

// BGSProjectile data flags (+0xC0).
inline int GetProjectileFlags(const TESForm* form)
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(form) + 0xc0);
}

// src: reasoned name: maps an actor, hazard or projectile (by its BGSProjectile type bits) to a
// category code; anything else (or no form) gives kCategory_None.
int GetProjectileSourceCategory(const TESForm* form)
{
    int category = kCategory_None;
    if (form) {
        switch (form->formType) {
        case kFormType_NPC:
            category = kCategory_Actor;
            break;
        case kFormType_PROJ:
            switch (GetProjectileFlags(form) & kProjectileType_Mask) {
            case kProjectileType_Missile: category = kCategory_Missile; break;
            case kProjectileType_Lobber: category = kCategory_Lobber; break;
            case kProjectileType_Beam: category = kCategory_Beam; break;
            case kProjectileType_Flame: category = kCategory_Flame; break;
            case kProjectileType_Cone: category = kCategory_Cone; break;
            case kProjectileType_Barrier: category = kCategory_Barrier; break;
            case kProjectileType_Arrow: category = kCategory_Arrow; break;
            }
            break;
        case kFormType_HAZD:
            category = kCategory_Hazard;
            break;
        }
    }
    return category;
}
}   // namespace f4m_1403f3790

// @f4 0x1403f3850
namespace f4m_1403f3850 {
// True when the value lies in 0x40 to 0x49.
bool FUN_1403f3850(int a_value)
{
	switch (a_value)
	{
	case 0x40: case 0x41: case 0x42: case 0x43: case 0x44:
	case 0x45: case 0x46: case 0x47: case 0x48: case 0x49:
		return true;
	default:
		return false;
	}
}
}   // namespace f4m_1403f3850

// @f4 0x1403f3860
namespace f4m_1403f3860 {
struct FUN_1403f3860_Form
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

// Reasoned: flag bit 8 (0x10), always false for form types 0x20 and 0x22.
struct FUN_1403f3860_Object
{
    bool FUN_1403f3860() const;
    bool IsFlag() const { return flag ? true : false; }

    uint8_t             unk00[0x10];
    uint32_t            unkLow : 8;
    uint32_t            flag   : 1;
    uint32_t            unkHigh : 23;
    uint8_t             unk14[0xcc];
    FUN_1403f3860_Form* form; // 0xe0
};

bool FUN_1403f3860_Object::FUN_1403f3860() const
{
    uint8_t type = form->formType;
    if (type == 0x20 || type == 0x22)
        return false;
    return IsFlag();
}
}   // namespace f4m_1403f3860

// @f4 0x1403f3890
namespace f4m_1403f3890 {
struct Object
{
    uint8_t unknown000[0x10];
    uint32_t flags;
    uint8_t unknown014[0xcc];
    struct Field* field;
};

struct Field
{
    uint8_t unknown000[0x1a];
    uint8_t value;
};

void FUN_1403f3890(Object* object, bool enable)
{
    uint8_t value = object->field->value;
    value -= 0x20;
    if ((value & 0xfd) == 0)
        return;
    if (enable)
        object->flags |= 0x100;
    else
        object->flags &= 0xfffffeff;
}
}   // namespace f4m_1403f3890

// @f4 0x1403f38d0
namespace f4m_1403f38d0 {
// Reasoned: false for actors (form type 0x41), else bit 20 of the flags at 0x10.
struct FUN_1403f38d0_Form
{
    bool FUN_1403f38d0();
    bool IsBit20() const { return bit20 ? true : false; }

    uint8_t  unk00[0x10];
    uint32_t unkLow : 20; // 0x10
    uint32_t bit20 : 1;
    uint32_t unkHigh : 11;
    uint8_t  unk14[6];
    uint8_t  formType;    // 0x1a
};

inline FUN_1403f38d0_Form* FUN_1403f38d0_AsActor(FUN_1403f38d0_Form* form)
{
    return form->formType == 0x41 ? form : NULL;
}

bool FUN_1403f38d0_Form::FUN_1403f38d0()
{
    if (FUN_1403f38d0_AsActor(this))
        return false;
    return IsBit20();
}
}   // namespace f4m_1403f38d0

// @f4 0x1403f3900
namespace f4m_1403f3900 {
struct Form1403f3900 {
    uint8_t unk00[0x10];
    uint32_t flags;
    uint8_t unk14[6];
    uint8_t formType;
};

// Sets or clears flag 0x100000, except on forms of type 0x41.
void FUN_1403f3900(Form1403f3900* form, bool set)
{
    Form1403f3900* typed = form->formType == 0x41 ? form : nullptr;
    if (typed)
        return;
    if (set)
        form->flags |= 0x100000;
    else
        form->flags &= ~0x100000;
}
}   // namespace f4m_1403f3900

// @f4 0x1403f3930
namespace f4m_1403f3930 {
struct FUN_1403f3930_Form
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

// Reasoned: for a base form of type 0x22, bit 9 of the flags at 0x10; else false.
struct FUN_1403f3930_Ref
{
    bool FUN_1403f3930() const;
    bool IsBit() const { return ((flags >> 9) & 1) ? true : false; }

    uint8_t         unk00[0x10];
    uint32_t        flags; // 0x10
    uint8_t         unk14[0xcc];
    FUN_1403f3930_Form* base;  // 0xe0
};

bool FUN_1403f3930_Ref::FUN_1403f3930() const
{
    if (base->formType != 0x22)
        return false;
    return IsBit();
}
}   // namespace f4m_1403f3930

// @f4 0x1403f3950
namespace f4m_1403f3950 {
// An object shared through a reference count; the second virtual function destroys it.
class NiRefObject {
public:
    virtual void Unk00() throw();
    virtual void DeleteThis() throw();

    void DecRefCount() throw()
    {
        long count = _InterlockedDecrement(&refCount);
        if (IsZero(count)) {
            DeleteThis();
        }
    }

    volatile long refCount;

private:
    static bool IsZero(const long& count) throw() { return count == 0; }
};

// Holds one reference to a counted object; starts out null.
struct NiPointer {
    NiPointer() throw() : object(0) {}
    ~NiPointer() throw()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    NiRefObject* object;
};

// The two objects the extra data hands out together.
struct ObjectPair {
    NiPointer first;
    NiPointer second;
    uint64_t unk10;
};

struct TESForm {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct ExtraDataList;
bool FUN_14008ae40(ExtraDataList* list, ObjectPair* pair) throw();
void FUN_1427d70d0() throw();

struct TESObjectREFR {
    void FUN_1403f3950(bool set) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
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
    TESForm* baseForm;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    ExtraDataList* extraList;
};

// For references whose base form has type 0x22: sets or clears flag 0x200; clearing it while the extra data
// still has its pair of objects also calls FUN_1427d70d0.
void TESObjectREFR::FUN_1403f3950(bool set) throw()
{
    if (baseForm->formType == 0x22) {
        ObjectPair pair;
        if (FUN_14008ae40(extraList, &pair) && !set) {
            FUN_1427d70d0();
        }
        if (set) {
            flags |= 0x200;
        } else {
            flags &= ~0x200;
        }
    }
}
}   // namespace f4m_1403f3950

// @f4 0x1403f39f0
namespace f4m_1403f39f0 {
class TESFileArray;
struct TESForm
{
    virtual ~TESForm();
    const TESFileArray* sourceFiles;
    union
    {
        uint32_t formFlags;
        struct
        {
            uint16_t lowFlags;
            bool neverFades : 1;
            bool doesNotLightLandscape : 1;
        } lightFlags;
    };
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

bool FUN_1403f39f0(const TESForm* reference)
{
    const char* data = reinterpret_cast<const char*>(reference);
    const TESForm* baseObject = *reinterpret_cast<const TESForm* const*>(data + 0xE0);
    const uint8_t light = 0x22;
    if (baseObject->formType == light)
        return reference->lightFlags.neverFades;
    return false;
}
}   // namespace f4m_1403f39f0

// @f4 0x1403f3a10
namespace f4m_1403f3a10 {
uint64_t FUN_1403f3a10(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
    if (!(value2 != 0x22)) {
        if (!(static_cast<uint8_t>(arg2) == 0)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) | 0x10000);
            return value1;
        }
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) & 0xfffeffffu);
        return value1;
    }
    return value1;
}
}   // namespace f4m_1403f3a10

// @f4 0x1403f3a40
namespace f4m_1403f3a40 {
struct FUN_1403f3a40_Form
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

// Reasoned: for a base form of type 0x22, bit 18 of the flags at 0x10; else false.
struct FUN_1403f3a40_Ref
{
    bool FUN_1403f3a40() const;
    bool IsBit() const { return ((flags >> 18) & 1) ? true : false; }

    uint8_t         unk00[0x10];
    uint32_t        flags; // 0x10
    uint8_t         unk14[0xcc];
    FUN_1403f3a40_Form* base;  // 0xe0
};

bool FUN_1403f3a40_Ref::FUN_1403f3a40() const
{
    if (base->formType == 0x22)
        return IsBit();
    return false;
}
}   // namespace f4m_1403f3a40

// @f4 0x1403f3a60
namespace f4m_1403f3a60 {
uint64_t FUN_1403f3a60(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
    if (!(value2 != 0x22)) {
        if (!(static_cast<uint8_t>(arg2) == 0)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) | 0x40000);
            return value1;
        }
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) & 0xfffbffffu);
        return value1;
    }
    return value1;
}
}   // namespace f4m_1403f3a60

// @f4 0x1403f3a90
namespace f4m_1403f3a90 {
// The base form whose type byte says what kind of object a reference points at.
struct ReferenceBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;   // 0x1a
};

// A reference: a word of flags at 0x10 and the base form pointer at 0xe0.
struct Reference
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags;         // 0x10
    uint32_t unk14;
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
    ReferenceBase* base;    // 0xe0
};

// True when the base form is a movable static (0x26) and the reference's motion blur bit is set.
bool FUN_1403f3a90(const Reference* reference)
{
    if (reference->base->formType != 0x26)
        return false;
    return ((reference->flags >> 9) & 1) ? true : false;
}
}   // namespace f4m_1403f3a90

// @f4 0x1403f3ab0
namespace f4m_1403f3ab0 {
uint64_t FUN_1403f3ab0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
    if (!(value2 != 0x26)) {
        if (!(static_cast<uint8_t>(arg2) == 0)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) | 0x200);
            return value1;
        }
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) & 0xfffffdffu);
        return value1;
    }
    return value1;
}
}   // namespace f4m_1403f3ab0

// @f4 0x1403f3ae0
namespace f4m_1403f3ae0 {
// A form whose first 0x1c bytes this function looks at: a word of flags at 0x10
// and the type byte that says what kind of form it is at 0x1a.
struct TaggedForm
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags;     // 0x10
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;   // 0x1a
};

// True when the form is of type 0x41 and has flag bit 9 set.
bool FUN_1403f3ae0(TaggedForm* form)
{
    bool hasFlag = false;
    TaggedForm* typed = form->formType == 0x41 ? form : 0;
    if (typed)
        hasFlag = ((form->flags >> 9) & 1) ? true : false;
    return hasFlag;
}
}   // namespace f4m_1403f3ae0

// @f4 0x1403f3b00
namespace f4m_1403f3b00 {
// A form: flags at +0x10, form type at +0x1A.
struct Form_1403f3b00
{
	void* m_vtable;              // 00
	void* m_08;                  // 08
	unsigned int m_flags;        // 10
	unsigned int m_14;           // 14
	unsigned short m_18;         // 18
	unsigned char m_formType;    // 1A

	void FUN_1403f3b00(bool a_set);
};

// For a form of type 0x41: sets or clears flag 0x200.
void Form_1403f3b00::FUN_1403f3b00(bool a_set)
{
	Form_1403f3b00* form = m_formType == 0x41 ? this : 0;
	if (form)
	{
		if (a_set)
			m_flags |= 0x200;
		else
			m_flags &= ~0x200u;
	}
}
}   // namespace f4m_1403f3b00

// @f4 0x1403f3b30
namespace f4m_1403f3b30 {
struct Form
{
    void* vtable;
    void* unk08;
    uint32_t flags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
};

// True when the form is of type 0x41 and has flag bit 13 set.
bool FUN_1403f3b30(Form* form)
{
    Form* typed = form->formType == 0x41 ? form : 0;
    bool result = false;
    if (typed != 0)
        result = (form->flags >> 13) & 1;
    return result;
}
}   // namespace f4m_1403f3b30

// @f4 0x1403f3b50
namespace f4m_1403f3b50 {
// Reasoned: sets or clears flag 0x2000 (0x10) on forms of type 0x41.
struct FUN_1403f3b50_Form
{
    void FUN_1403f3b50(bool set);
    FUN_1403f3b50_Form* AsType41() { return formType == 0x41 ? this : NULL; }

    uint8_t  unk00[0x10];
    uint32_t flags;    // 0x10
    uint8_t  unk14[6];
    uint8_t  formType; // 0x1a
};

void FUN_1403f3b50_Form::FUN_1403f3b50(bool set)
{
    if (AsType41())
    {
        if (set)
            flags |= 0x2000;
        else
            flags &= ~0x2000;
    }
}
}   // namespace f4m_1403f3b50

// @f4 0x1403f3b80
namespace f4m_1403f3b80 {
uint8_t FUN_1403f3b80(uint64_t arg1)
{
    uint8_t result;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint8_t value71 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
    if (!(static_cast<uint8_t>(static_cast<uint32_t>(value71)) != 0x22)) {
        const uint32_t value161 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
        result = (static_cast<uint8_t>((value161 >> 2)) & 1);
    } else {
        const uint8_t value271 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1a);
        if (!((value271 == 0x41) ? arg1 : static_cast<uint64_t>(0) != 0)) {
            if (!(static_cast<uint8_t>(static_cast<uint32_t>(value71)) == 0x1f)) {
                const uint8_t value451 = *reinterpret_cast<const uint8_t*>(arg1 + 0x12);
                result = (static_cast<uint8_t>(static_cast<uint32_t>(value451)) & 1);
            } else {
                result = 0;
            }
        } else {
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_1403f3b80

// @f4 0x1403f3bc0
namespace f4m_1403f3bc0 {
struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

struct ExtraLight {
    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0x87];
    void* light;
};

class TESObjectREFR {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00a();
    virtual void Unk00b();
    virtual void Unk00c();
    virtual void Unk00d();
    virtual void Unk00e();
    virtual void Unk00f();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01a();
    virtual void Unk01b();
    virtual void Unk01c();
    virtual void Unk01d();
    virtual void Unk01e();
    virtual void Unk01f();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02a();
    virtual void Unk02b();
    virtual void Unk02c();
    virtual void Unk02d();
    virtual void Unk02e();
    virtual void Unk02f();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03a();
    virtual void Unk03b();
    virtual void Unk03c();
    virtual void Unk03d();
    virtual void Unk03e();
    virtual void Unk03f();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04a();
    virtual void Unk04b();
    virtual void Unk04c();
    virtual void Unk04d();
    virtual void Unk04e();
    virtual void Unk04f();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05a();
    virtual void Unk05b();
    virtual void Unk05c();
    virtual void Unk05d();
    virtual void Unk05e();
    virtual void Unk05f();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06a();
    virtual void Unk06b();
    virtual void Unk06c();
    virtual void Unk06d();
    virtual void Unk06e();
    virtual void Unk06f();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07a();
    virtual void Unk07b();
    virtual void Unk07c();
    virtual void Unk07d();
    virtual void Unk07e();
    virtual void Unk07f();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08a();
    virtual void Unk08b();
    virtual void Unk08c();
    virtual void Unk08d();
    virtual void Unk08e();
    virtual void Unk08f();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk09a();
    virtual void Unk09b();
    virtual void Unk09c();
    virtual void Unk09d();
    virtual void Unk09e();
    virtual void Unk09f();
    virtual void Unk0a0();
    virtual void Unk0a1();
    virtual void Unk0a2();
    virtual void Unk0a3();
    virtual void Unk0a4();
    virtual void Unk0a5();
    virtual void Unk0a6();
    virtual void Unk0a7();
    virtual void Unk0a8();
    virtual void Unk0a9();
    virtual void Unk0aa();
    virtual void Unk0ab();
    virtual void Unk0ac();
    virtual void Unk0ad();
    virtual void Unk0ae();
    virtual void Unk0af();
    virtual void Unk0b0();
    virtual void Unk0b1();
    virtual void Unk0b2();
    virtual void Unk0b3();
    virtual void Unk0b4();
    virtual void Unk0b5();
    virtual void Unk0b6();
    virtual void Unk0b7();
    virtual void Unk0b8();
    virtual void Unk0b9();
    virtual void Unk0ba();
    virtual void Unk0bb();
    virtual void Unk0bc();
    virtual void Unk0bd();
    virtual ExtraLight* GetLightData();

    uint8_t unk08[8];
    uint32_t flags;
    uint8_t unk14[6];
    uint8_t formType;
    uint8_t unk1b[0x9d];
    ExtraLight* lightData;
    uint8_t unkc0[0x20];
    TESForm* baseForm;
};

void FUN_1403f4e00(TESObjectREFR* ref, bool update);

// Turns the reference's light on or off.
void FUN_1403f3bc0(TESObjectREFR* ref, bool enable) {
    TESObjectREFR* actor = ref->formType == 0x41 ? ref : 0;
    if (actor) {
        return;
    }
    ExtraLight* light = ref->lightData;
    if (!light) {
        light = ref->GetLightData();
        if (!light) {
            return;
        }
    }
    if ((light->flags & 1) || !light->light) {
        return;
    }
    uint8_t type = ref->baseForm->formType;
    if (type == 0x1f) {
        return;
    }
    if (type == 0x22) {
        if (enable) {
            ref->flags |= 4;
            FUN_1403f4e00(ref, true);
        } else {
            ref->flags &= ~4u;
        }
    } else {
        if (enable) {
            ref->flags |= 0x10000;
            FUN_1403f4e00(ref, true);
        } else {
            ref->flags &= ~0x10000u;
        }
    }
}
}   // namespace f4m_1403f3bc0

// @f4 0x1403f3c90
namespace f4m_1403f3c90 {
// FUN_1403f3c90: calls virtual function 32 of the object held at +0xE0.
// src: reasoned (name unknown)
class Inner_1403f3c90 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();  // 100
};

struct Object_1403f3c90 {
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
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    Inner_1403f3c90* inner;  // E0

    void FUN_1403f3c90();
};

void Object_1403f3c90::FUN_1403f3c90()
{
    inner->Unk20();
}
}   // namespace f4m_1403f3c90

// @f4 0x1403f3cb0
namespace f4m_1403f3cb0 {
// The base object a reference places; only the obstacle query is used here.
class TESBoundObject {
public:
    virtual void FormSlot00();
    virtual void FormSlot01();
    virtual void FormSlot02();
    virtual void FormSlot03();
    virtual void FormSlot04();
    virtual void FormSlot05();
    virtual void FormSlot06();
    virtual void FormSlot07();
    virtual void FormSlot08();
    virtual void FormSlot09();
    virtual void FormSlot10();
    virtual void FormSlot11();
    virtual void FormSlot12();
    virtual void FormSlot13();
    virtual void FormSlot14();
    virtual void FormSlot15();
    virtual void FormSlot16();
    virtual void FormSlot17();
    virtual void FormSlot18();
    virtual void FormSlot19();
    virtual void FormSlot20();
    virtual void FormSlot21();
    virtual void FormSlot22();
    virtual void FormSlot23();
    virtual void FormSlot24();
    virtual void FormSlot25();
    virtual void FormSlot26();
    virtual void FormSlot27();
    virtual void FormSlot28();
    virtual void FormSlot29();
    virtual void FormSlot30();
    virtual void FormSlot31();
    virtual void FormSlot32();
    virtual void FormSlot33();
    virtual bool GetObstacle() const;
};

// A placed reference.
class TESObjectREFR {
public:
    virtual bool GetObstacle() const;

    bool IsObstacle() const { return ((iFormFlags >> 25) & 1) != 0; }

    uint8_t formHeader[0x10 - 8];
    uint32_t iFormFlags;
    uint8_t referenceState[0xe0 - 0x14];
    TESBoundObject* pObjectReference;
};

// src: PC_PDB_2019 0x1403f3cb0
bool TESObjectREFR::GetObstacle() const
{
    bool bObstacle = true;
    if (!IsObstacle())
    {
        if (!pObjectReference || !pObjectReference->GetObstacle())
            bObstacle = false;
    }
    return bObstacle;
}
}   // namespace f4m_1403f3cb0

// @f4 0x1403f3ff0
namespace f4m_1403f3ff0 {
// Returns the value (+0x18) of the reference's extra data of type 0x8d (ExtraDataList at +0x100, looked up under its
// lock by FUN_140080680), or null when there is none. Real names unknown.

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock1403f3ff0
{
    uint32_t writerThread;   // 00
    uint32_t lockCount;      // 04
};

void FUN_141b10930(BSReadWriteLock1403f3ff0* lock) throw();   // BSReadWriteLock::LockForWrite
void FUN_141b10bf0(BSReadWriteLock1403f3ff0* lock) throw();   // BSReadWriteLock::UnlockWrite

// src: modding community (BSAutoWriteLock)
struct BSAutoWriteLock1403f3ff0
{
    BSAutoWriteLock1403f3ff0(BSReadWriteLock1403f3ff0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~BSAutoWriteLock1403f3ff0()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }

    BSReadWriteLock1403f3ff0* lock;
};

struct BSExtraData1403f3ff0
{
    char unk00[0x18];
    void* value;   // 18
};

// src: modding community (BaseExtraList: the extra data chain)
struct BaseExtraList1403f3ff0
{
    BSExtraData1403f3ff0* FUN_140080680(uint8_t type) const throw();   // GetByType

    void* head;   // 00
};

// src: modding community (ExtraDataList)
struct ExtraDataList1403f3ff0
{
    BSExtraData1403f3ff0* GetByType(uint8_t type)
    {
        BSAutoWriteLock1403f3ff0 locker(&lock);
        return list.FUN_140080680(type);
    }

    void* vtable;                        // 00
    BaseExtraList1403f3ff0 list;         // 08
    char unk10[0x20 - 0x10];
    BSReadWriteLock1403f3ff0 lock;       // 20
};

struct Reference1403f3ff0
{
    void* GetExtraValue();

    char unk000[0x100];
    ExtraDataList1403f3ff0* extraList;   // 100
};

void* Reference1403f3ff0::GetExtraValue()
{
    BSExtraData1403f3ff0* extra = extraList->GetByType(0x8d);
    if (extra)
        return extra->value;
    return 0;
}
}   // namespace f4m_1403f3ff0
