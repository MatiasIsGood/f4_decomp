// src/f4staging/f4blk_140fc0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x140fc3090
namespace f4m_140fc3090 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fc3090(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fc3090

// @f4 0x140fc30e0
namespace f4m_140fc30e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fc30e0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fc30e0

// @f4 0x140fc3130
namespace f4m_140fc3130 {
// src: PC_PDB_2019 0x140fc3130

class BSHandleRefObject : public NiRefObject {};
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); virtual int ProcessEvent(const Event&, void*); };
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };

class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner
{
public:
    char pad_0060[0x110 - 0x60];
};

class Projectile : public TESObjectREFR
{
public:
    Projectile();
    char pad_0110[0x270 - 0x110];
};

class NiMatrix3 { public: NiMatrix3(const NiMatrix3& m) { _mm_store_ps(entry[0], _mm_load_ps(m.entry[0])); _mm_store_ps(entry[1], _mm_load_ps(m.entry[1])); _mm_store_ps(entry[2], _mm_load_ps(m.entry[2])); } __declspec(align(16)) float entry[3][4]; };
class bhkNPCollisionObject;
template<class T> class NiPointer { public: NiPointer() {} NiPointer& operator=(T* p) { m_pObject = p; return *this; } T* m_pObject; };
enum ImpactResult { IR_NONE = 0 };

extern NiMatrix3 DAT_143848810;
extern NiPoint3 DAT_145c08da0;

inline void Assign(NiPoint3& d, const NiPoint3& s) { d.x = s.x; d.y = s.y; d.z = s.z; }
class MissileProjectile : public Projectile
{
public:
    MissileProjectile();
    NiMatrix3 DismemberedLimbRotation;      // 0x270
    NiPoint3 DismemberedLimbOffset;         // 0x2a0
    NiPointer<bhkNPCollisionObject> spModelCollision; // 0x2b0
    ImpactResult eImpactResult;             // 0x2b8
    bool bWaitingToInitialize3D;            // 0x2bc
    bool bDeferProcessImpale;               // 0x2bd
};

MissileProjectile::MissileProjectile()
    : DismemberedLimbRotation(DAT_143848810)
{
    Assign(DismemberedLimbOffset, DAT_145c08da0);
    spModelCollision = 0; eImpactResult = IR_NONE; bWaitingToInitialize3D = false; bDeferProcessImpale = false;
    cFormType = 0x42;
}
}   // namespace f4m_140fc3130

// @f4 0x140fc33a0
namespace f4m_140fc33a0 {
// src: RTTI (FlameProjectile vtables: TESForm, BSHandleRefObject, event sinks, IAnimationGraphManagerHolder,
// IKeywordFormBase, ActorValueOwner)
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BGSInventoryListEvent { struct Event; };

class TESForm
{
public:
    virtual void FormSlot0() = 0;
    char pad08[0x1a - 8];
    uint8_t formType;                   // 0x1a
    char pad1b[0x20 - 0x1b];
};

class BSHandleRefObject
{
public:
    virtual void RefSlot0() = 0;
    uint32_t refCount;                  // 0x28
    uint32_t pad2c;
};

template <class Event>
class BSTEventSink
{
public:
    virtual void SinkSlot0() = 0;
};

class IAnimationGraphManagerHolder
{
public:
    virtual void HolderSlot0() = 0;
};

class IKeywordFormBase
{
public:
    virtual void KeywordSlot0() = 0;
};

class ActorValueOwner
{
public:
    virtual void ValueSlot0() = 0;
};

class Projectile_FUN_140fc9df0 : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner
{
public:
    ~Projectile_FUN_140fc9df0() throw();
    char pad60[0xe0 - 0x60];
    void* data0e0;                      // 0xe0
    char pade8[0x2b0 - 0xe8];
};

struct Counted_140fc33a0
{
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;             // 0x08
};

struct Settings_140fc33a0
{
    char pad00[0xc0];
    uint32_t flags;                     // 0xc0
    bool IsBit8() const { return (flags >> 8) & 1; }
};

struct Owner_140fc33a0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Notify(void* item);    // 0x1e8
};

struct Item_140fc33a0
{
    char pad00[0x28];
    Owner_140fc33a0* owner;             // 0x28
};

class MissileProjectile;
extern const char DAT_1458d4f78[];
Settings_140fc33a0* FUN_140fce280(Projectile_FUN_140fc9df0* self) throw();
void* FUN_140405e50(Projectile_FUN_140fc9df0* self) throw();
Item_140fc33a0* FUN_141c93980(void* owner, const char* name, bool a, bool b) throw();
void FUN_1403eb950(Projectile_FUN_140fc9df0* self) throw();

class MissileProjectile : public Projectile_FUN_140fc9df0
{
public:
    virtual ~MissileProjectile() throw();
    Counted_140fc33a0* held;            // 0x2b0
};

MissileProjectile::~MissileProjectile() throw()
{
    Settings_140fc33a0* settings = FUN_140fce280(this);
    if (settings->IsBit8())
    {
        if (FUN_140405e50(this))
        {
            bool one = true;
            Item_140fc33a0* item = FUN_141c93980(FUN_140405e50(this), DAT_1458d4f78, one, one);
            if (item)
                item->owner->Notify(item);
        }
    }
    FUN_1403eb950(this);
    Counted_140fc33a0* p = held;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        p->Destroy();
}
}   // namespace f4m_140fc33a0

// @f4 0x140fc3490
namespace f4m_140fc3490 {
class ArrowProjectile;

bool FUN_140fc3490(const ArrowProjectile*)
{
    return true;
}
}   // namespace f4m_140fc3490

// @f4 0x140fc34a0
namespace f4m_140fc34a0 {
// src: RTTI (NiRTTI: a name and the parent class's RTTI)
struct NiRTTI_140fc34a0
{
    const char*             name;   // 0x00
    const NiRTTI_140fc34a0* parent; // 0x08
};

extern const NiRTTI_140fc34a0 DAT_145c08ec0; // the RTTI the object must derive from

// src: modding community (NiObject: GetRTTI is virtual slot 2)
struct NiObject_140fc34a0
{
    virtual void unk00();
    virtual void unk01();
    virtual const NiRTTI_140fc34a0* GetRTTI() const; // slot 2
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void unk1D();
    virtual void unk1E();
    virtual void unk1F();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk2A();
    virtual void unk2B();
    virtual void unk2C();
    virtual void Update(uint32_t flags); // slot 45
};

// The reference whose 3D is checked.
struct Reference_140fc34a0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void unk1D();
    virtual void unk1E();
    virtual void unk1F();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk2A();
    virtual void unk2B();
    virtual void unk2C();
    virtual void unk2D();
    virtual void unk2E();
    virtual void unk2F();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void unk33();
    virtual void unk34();
    virtual void unk35();
    virtual void unk36();
    virtual void unk37();
    virtual void unk38();
    virtual void unk39();
    virtual void unk3A();
    virtual void unk3B();
    virtual void unk3C();
    virtual void unk3D();
    virtual void unk3E();
    virtual void unk3F();
    virtual void unk40();
    virtual void unk41();
    virtual void unk42();
    virtual void unk43();
    virtual void unk44();
    virtual void unk45();
    virtual void unk46();
    virtual void unk47();
    virtual void unk48();
    virtual void unk49();
    virtual void unk4A();
    virtual void unk4B();
    virtual void unk4C();
    virtual void unk4D();
    virtual void unk4E();
    virtual void unk4F();
    virtual void unk50();
    virtual void unk51();
    virtual void unk52();
    virtual void unk53();
    virtual void unk54();
    virtual void unk55();
    virtual void unk56();
    virtual void unk57();
    virtual void unk58();
    virtual void unk59();
    virtual void unk5A();
    virtual void unk5B();
    virtual void unk5C();
    virtual void unk5D();
    virtual void unk5E();
    virtual void unk5F();
    virtual void unk60();
    virtual void unk61();
    virtual void unk62();
    virtual void unk63();
    virtual void unk64();
    virtual void unk65();
    virtual void unk66();
    virtual void unk67();
    virtual void unk68();
    virtual void unk69();
    virtual void unk6A();
    virtual void unk6B();
    virtual void unk6C();
    virtual void unk6D();
    virtual void unk6E();
    virtual void unk6F();
    virtual void unk70();
    virtual void unk71();
    virtual void unk72();
    virtual void unk73();
    virtual void unk74();
    virtual void unk75();
    virtual void unk76();
    virtual void unk77();
    virtual void unk78();
    virtual void unk79();
    virtual void unk7A();
    virtual void unk7B();
    virtual void unk7C();
    virtual void unk7D();
    virtual void unk7E();
    virtual void unk7F();
    virtual void unk80();
    virtual void unk81();
    virtual void unk82();
    virtual void unk83();
    virtual void unk84();
    virtual void unk85();
    virtual void unk86();
    virtual void unk87();
    virtual void unk88();
    virtual void unk89();
    virtual void unk8A();
    virtual void unk8B();
    virtual NiObject_140fc34a0* Get3D() const; // slot 140

    void FUN_140fc34a0();
};

// Updates the reference's 3D when it derives from the wanted class.
void Reference_140fc34a0::FUN_140fc34a0()
{
    NiObject_140fc34a0* object = Get3D();
    if (object)
    {
        for (const NiRTTI_140fc34a0* rtti = object->GetRTTI(); rtti; rtti = rtti->parent)
        {
            if (rtti == &DAT_145c08ec0)
            {
                object->Update(0);
                return;
            }
        }
    }
}
}   // namespace f4m_140fc34a0
