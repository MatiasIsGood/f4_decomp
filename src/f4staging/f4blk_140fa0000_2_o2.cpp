// src/f4staging/f4blk_140fa0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSTArray.h"

// @f4 0x140fa2030
namespace f4m_140fa2030 {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	void** pVtable20;
	char pad28[0x8];
	void** pVtable30;
	void** pVtable38;
	void** pVtable40;
	void** pVtable48;
	void** pVtable50;
	void** pVtable58;
	char pad60[0x260];
	unsigned __int64 u2c0;
};
extern void* DAT_142d51fb8[];
void FUN_140fc3130(Object* apThis);
extern void* DAT_142d52718[];
extern void* DAT_142d52730[];
extern void* DAT_142d52748[];
extern void* DAT_142d52760[];
extern void* DAT_142d52778[];
extern void* DAT_142d52850[];
extern void* DAT_142d52878[];

Object* FUN_140fa2030(Object* apThis)
{
	FUN_140fc3130(apThis);
	apThis->pVtable = DAT_142d51fb8;
	apThis->u2c0 = 0;
	apThis->pVtable20 = DAT_142d52718;
	apThis->u1a = 0x43;
	apThis->pVtable30 = DAT_142d52730;
	apThis->pVtable38 = DAT_142d52748;
	apThis->pVtable40 = DAT_142d52760;
	apThis->pVtable48 = DAT_142d52778;
	apThis->pVtable50 = DAT_142d52850;
	apThis->pVtable58 = DAT_142d52878;
	return apThis;
}
}   // namespace f4m_140fa2030

// @f4 0x140fa20c0
namespace f4m_140fa20c0 {
class ProjectileLaunchData {
public:
    char pad0[0x20];        // 0x00
    void* pShooter;         // 0x20
    char pad1[0x18];        // 0x28
    void* pFromAmmo;        // 0x40
    char pad2[0x30];        // 0x48
    void* pPoison;          // 0x78
};

class TESBoundObject {
public:
    char pad0[0x1a];        // 0x00
    unsigned char formType; // 0x1a
};

class AlchemyItem;
class MissileProjectile;
struct GlobalSettings {
    char pad0[0x360];       // 0x000
    uint32_t flags;         // 0x360
};

extern "C" {
    TESBoundObject* FUN_140fd3680(void* self, const ProjectileLaunchData& data);
    bool FUN_140153cc0(const void* form);
    void FUN_140d14a80(void* mgr, AlchemyItem* item);

    extern void* DAT_1459d6fd0;
    extern void* DAT_1458e32c8;
    extern GlobalSettings* DAT_145a73360;
    extern void* DAT_1458d0788;

    extern char DAT_142d51fb8[1];
    extern char DAT_142d52718[1];
    extern char DAT_142d52730[1];
    extern char DAT_142d52748[1];
    extern char DAT_142d52760[1];
    extern char DAT_142d52778[1];
    extern char DAT_142d52850[1];
    extern char DAT_142d52878[1];
}

class MissileProjectile {
public:
    MissileProjectile(const ProjectileLaunchData& data);
};

class ArrowProjectile : public MissileProjectile {
public:
    ArrowProjectile(const ProjectileLaunchData& arLaunchData); // src: PC_PDB_2019 0x140fa20c0
private:
    void* vtable0;          // 0x000
    char pad0[0x12];        // 0x008
    unsigned char formType; // 0x01a
    char pad1[0x5];         // 0x01b
    void* vtable1;          // 0x020
    char pad2[0x8];         // 0x028
    void* vtable2;          // 0x030
    void* vtable3;          // 0x038
    void* vtable4;          // 0x040
    void* vtable5;          // 0x048
    void* vtable6;          // 0x050
    void* vtable7;          // 0x058
    char pad3[0x260];       // 0x060
    AlchemyItem* pPoison;   // 0x2c0
};

ArrowProjectile::ArrowProjectile(const ProjectileLaunchData& arLaunchData)
    : MissileProjectile(arLaunchData)
{
    vtable0 = DAT_142d51fb8;
    formType = 0x43;
    vtable1 = DAT_142d52718;
    vtable2 = DAT_142d52730;
    vtable3 = DAT_142d52748;
    vtable4 = DAT_142d52760;
    vtable5 = DAT_142d52778;
    vtable6 = DAT_142d52850;
    vtable7 = DAT_142d52878;

    void* shooter = arLaunchData.pShooter;
    if (shooter && shooter == DAT_1459d6fd0) {
        void* ammo = arLaunchData.pFromAmmo;
        if (ammo && ammo == DAT_1458e32c8) {
            TESBoundObject* obj = FUN_140fd3680(this, arLaunchData);
            pPoison = (obj && obj->formType == 0x30) ? (AlchemyItem*)obj : nullptr;
        } else {
            pPoison = (AlchemyItem*)arLaunchData.pPoison;
        }
    } else {
        pPoison = (AlchemyItem*)arLaunchData.pPoison;
    }

    if (pPoison && FUN_140153cc0(pPoison)) {
        GlobalSettings* gs = DAT_145a73360;
        if (!gs || (((uint8_t)(gs->flags >> 1)) & 1) == 0)
            FUN_140d14a80(DAT_1458d0788, pPoison);
    }
}
}   // namespace f4m_140fa20c0

// @f4 0x140fa21d0
namespace f4m_140fa21d0 {
uint64_t FUN_140fc33a0(uint64_t);
uint64_t FUN_140153cc0(uint64_t);
uint64_t FUN_140d14c30(uint64_t, uint64_t);

extern unsigned char DAT_142d51fb8[];
extern unsigned char DAT_142d52718[];
extern unsigned char DAT_142d52730[];
extern unsigned char DAT_142d52748[];
extern unsigned char DAT_142d52760[];
extern unsigned char DAT_142d52778[];
extern unsigned char DAT_142d52850[];
extern unsigned char DAT_142d52878[];
extern uint64_t DAT_145a73360;
extern uint64_t DAT_1458d0788;

uint64_t FUN_140fa21d0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d51fb8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_142d52718);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = reinterpret_cast<uintptr_t>(DAT_142d52730);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = reinterpret_cast<uintptr_t>(DAT_142d52748);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = reinterpret_cast<uintptr_t>(DAT_142d52760);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = reinterpret_cast<uintptr_t>(DAT_142d52778);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = reinterpret_cast<uintptr_t>(DAT_142d52850);
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = reinterpret_cast<uintptr_t>(DAT_142d52878);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x2c0);
    if (value9 == 0) {
        return FUN_140fc33a0(arg1);
    }
    const uint64_t callResult1 = FUN_140153cc0(value9);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return FUN_140fc33a0(arg1);
    }
    const uint64_t value11 = DAT_145a73360;
    if (value11 == 0) {
        const uint64_t value12 = *reinterpret_cast<const uint64_t*>(arg1 + 0x2c0);
        const uint64_t value13 = DAT_1458d0788;
        const uint64_t callResult2 = FUN_140d14c30(value13, value12);
        return FUN_140fc33a0(arg1);
    }
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(value11 + 0x360);
    if ((static_cast<uint8_t>((value12 >> 1)) & 1) != 0) {
        return FUN_140fc33a0(arg1);
    }
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(arg1 + 0x2c0);
    const uint64_t value14 = DAT_1458d0788;
    const uint64_t callResult2 = FUN_140d14c30(value14, value13);
    return FUN_140fc33a0(arg1);
}
}   // namespace f4m_140fa21d0

// @f4 0x140fa2290
namespace f4m_140fa2290 {
// src: RTTI (.?AVArrowProjectile@@, a Projectile); fields from this function
struct ArrowProjectileImpactView {
    uint8_t unk000[0x120];
    uint32_t unk120;     // 120
    uint8_t unk124[0x13c];
    uint64_t flags;      // 260 (bit 22 skips the impact work, bit 25 skips the notification)
    uint8_t unk268[0x50];
    uint32_t unk2B8;     // 2B8 (4 notifies)

    bool TestFlag(uint32_t bit) const throw() { return (flags >> bit) & 1; }
};

class ProjectileManager;
class ProjectileImpactManager;
extern ProjectileManager* DAT_1458d32f0;         // notified for state 4
extern ProjectileImpactManager* DAT_1458d3478;   // told about every handled impact
void FUN_140fceb40(ArrowProjectileImpactView* arrow, bool flag);                       // the projectile's impact step
void FUN_140fc9700(ProjectileManager* manager, ArrowProjectileImpactView* arrow);       // the state-4 notification
void FUN_1410a7d50(ProjectileImpactManager* manager, ArrowProjectileImpactView* arrow);  // the impact notification
void FUN_140fc4110(ArrowProjectileImpactView* arrow);                                  // the base projectile's step

// src: RTTI (slot 208 of ArrowProjectile's vtable); the function's name is not known. Unless flag bit 22 is set or
// +0x120 is clear, runs the impact step and the notifications, then the base step.
void FUN_140fa2290(ArrowProjectileImpactView* arrow)
{
    if (!arrow->TestFlag(22) && arrow->unk120) {
        FUN_140fceb40(arrow, true);
        if (arrow->unk2B8 == 4 && !arrow->TestFlag(25)) {
            FUN_140fc9700(DAT_1458d32f0, arrow);
        }
        FUN_1410a7d50(DAT_1458d3478, arrow);
    }
    FUN_140fc4110(arrow);
}
}   // namespace f4m_140fa2290

// @f4 0x140fa2300
namespace f4m_140fa2300 {
// The gravity to fly under: the base gravity, scaled towards the unit gravity by the power (full power keeps
// the base gravity, none gives the unit value).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

extern float DAT_143728958;   // the unit gravity the arrow's power scales from

// Private stand-ins until include/ has the types; power after CommonLibF4 Projectiles.h.
// src: RTTI (Projectile)
class Projectile
{
public:
    virtual ~Projectile();
    float FUN_140fceec0();   // the projectile's own gravity

    unsigned char unknown008[0x210];
    float power;
};

// src: RTTI (ArrowProjectile)
class ArrowProjectile : public Projectile
{
public:
    float FUN_140fa2300();
};

float ArrowProjectile::FUN_140fa2300()
{
    float gravity = FUN_140fceec0();
    float unit = DAT_143728958;
    return unit - (unit - gravity) * power;
}
}   // namespace f4m_140fa2300

// @f4 0x140fa2340
namespace f4m_140fa2340 {
// src: reasoned name

void FUN_140fce820();
void* FUN_140660790();

void* FUN_140fa2340()
{
    FUN_140fce820();
    return FUN_140660790();
}
}   // namespace f4m_140fa2340

// @f4 0x140fa2360
namespace f4m_140fa2360 {
struct Source_140fa2360
{
    char pad[0xc8];
    float ratio;          // 0xc8
};

struct Weapon_140fa2360
{
    char pad[0x260];
    float value;          // 0x260
};

float FUN_1406607d0(float value, void* arg);

class ArrowProjectile
{
public:
    float FUN_140fa2360();

    char pad[0x238];
    Weapon_140fa2360* weapon;   // 0x238
    Source_140fa2360* source;   // 0x240
};

float ArrowProjectile::FUN_140fa2360()
{
    Weapon_140fa2360* w = weapon;
    if (w) {
        float value = source ? source->ratio : w->value;
        return FUN_1406607d0(value, w);
    }
    return 1.0f;
}
}   // namespace f4m_140fa2360

// @f4 0x140fa23b0
namespace f4m_140fa23b0 {
class ArrowProjectile;

bool FUN_140fa23b0(const ArrowProjectile*)
{
    return true;
}
}   // namespace f4m_140fa23b0

// @f4 0x140fa23c0
namespace f4m_140fa23c0 {
// Whether the projectile counts against the limit: bit 22 of its flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (Projectile); flags after CommonLibF4 Projectiles.h, with a bit test of our own
class Projectile
{
public:
    virtual ~Projectile();

    bool IsFlagSet(uint32_t bit) const { return static_cast<bool>((flags >> bit) & 1); }

    unsigned char unknown008[0x258];
    uint64_t flags;   // 260
};

// src: RTTI (ArrowProjectile)
class ArrowProjectile : public Projectile
{
public:
    bool FUN_140fa23c0() const;   // ArrowProjectile's ShouldBeLimited (src: CommonLibF4 Projectiles.h, slot DD)
};

bool ArrowProjectile::FUN_140fa23c0() const
{
    return IsFlagSet(22);
}
}   // namespace f4m_140fa23c0

// @f4 0x140fa23e0
namespace f4m_140fa23e0 {
// src: RTTI (.?AVArrowProjectile@@, a Projectile); fields from this function
struct ArrowProjectileHitView {
    uint8_t unk000[0x260];
    uint64_t flags;      // 260 (bit 22 skips the check, bit 18 is set by it)

    bool TestFlag(uint32_t bit) const throw() { return (flags >> bit) & 1; }
};

// src: reasoned layout from this function: the object hit (slot 4 gives the value passed on)
class ArrowHitObject {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void* v04();
};

extern float DAT_143728970;  // the threshold
void FUN_140fcc280(ArrowProjectileHitView* arrow, ArrowHitObject* object);  // the base projectile's step
void FUN_1403f6940(void* value, bool flag);                                 // applied to the hit object's value
float FUN_140fce7d0(ArrowProjectileHitView* arrow);                          // the value compared with the threshold

// src: RTTI (slot 206 of ArrowProjectile's vtable); the function's name is not known. Runs the base step; for a hit
// object, applies FUN_1403f6940 to its slot-4 value and, unless flag bit 22 is set, sets bit 18 when FUN_140fce7d0
// reaches the threshold.
void FUN_140fa23e0(ArrowProjectileHitView* arrow, ArrowHitObject* object)
{
    FUN_140fcc280(arrow, object);
    if (object) {
        FUN_1403f6940(object->v04(), true);
        if (!arrow->TestFlag(22)) {
            float threshold = DAT_143728970;
            if (FUN_140fce7d0(arrow) >= threshold) {
                arrow->flags |= 0x40000;
            }
        }
    }
}
}   // namespace f4m_140fa23e0

// @f4 0x140fa2460
#pragma push_macro("V8")
namespace f4m_140fa2460 {
extern float DAT_143728988;

struct Handle_140fa2460
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Handle_140fa2460* v4();   // 0x20
};

void FUN_1403f6940(Handle_140fa2460* h, int arg) throw();

class ArrowProjectile
{
public:
    virtual void d0();
#define V8(n) virtual void n##_a(); virtual void n##_b(); virtual void n##_c(); virtual void n##_d(); virtual void n##_e(); virtual void n##_f(); virtual void n##_g(); virtual void n##_h();
    V8(za) V8(zb) V8(zc) V8(zd) V8(ze) V8(zf) V8(zg) V8(zh) V8(zi) V8(zj) V8(zk) V8(zl) V8(zm) V8(zn) V8(zo) V8(zp) V8(zq)
    // 1 + 17*8 = 137 so far
    virtual void x0(); virtual void x1(); virtual void x2();
    virtual Handle_140fa2460* GetHandle();  // slot 140 (0x460)
    void FUN_140fa2460();
    void FUN_140fc3510() throw();

    char pad[0x254 - 8];
    float timer;      // 0x254
    char pad2[8];
    uint64_t flags;   // 0x260
};

void ArrowProjectile::FUN_140fa2460()
{
    FUN_140fc3510();
    bool set = (flags >> 18) & 1;
    if (set && !(DAT_143728988 > timer)) {
        Handle_140fa2460* h = GetHandle();
        if (h) {
            Handle_140fa2460* r = h->v4();
            FUN_1403f6940(r, 0);
        }
        flags &= ~0x40000ull;
    }
}
}   // namespace f4m_140fa2460
#pragma pop_macro("V8")

// @f4 0x140fa24d0
namespace f4m_140fa24d0 {
class ArrowProjectile;

bool FUN_140fa24d0(const ArrowProjectile*)
{
    return true;
}
}   // namespace f4m_140fa24d0

// @f4 0x140fa24e0
namespace f4m_140fa24e0 {
extern "C" void FUN_140fc46f0(void* self);
extern "C" bool FUN_140153cc0(void* self);
extern "C" void FUN_140d09aa0(void* self, void* a, uint32_t b);

extern "C" void FUN_140fa24e0(void* self, void* arg)
{
    FUN_140fc46f0(self);
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x2C0);
    if (p != nullptr) {
        if (FUN_140153cc0(p)) {
            p = nullptr;
        }
    }
    FUN_140d09aa0(arg, p, 0);
}
}   // namespace f4m_140fa24e0

// @f4 0x140fa2530
namespace f4m_140fa2530 {
class AlchemyItem : public TESForm
{
};

struct RecordReader;
struct AlchemyRecord;

struct AlchemyReference
{
    AlchemyItem* item;
};

void FUN_140fc47c0(AlchemyRecord* record, RecordReader* reader);
void FUN_140d06bc0(RecordReader* reader, uint32_t* formId);
TESForm* FUN_140152c90(uint32_t formId);
bool FUN_140153cc0(AlchemyItem* item);

void FUN_140fa2530(AlchemyRecord* record, RecordReader* reader)
{
    FUN_140fc47c0(record, reader);
    uint32_t formId = 0;
    FUN_140d06bc0(reader, &formId);

    AlchemyReference& reference = *reinterpret_cast<AlchemyReference*>(
        reinterpret_cast<unsigned char*>(record) + 0x2c0);
    AlchemyItem* resolved = dynamic_cast<AlchemyItem*>(FUN_140152c90(formId));
    reference.item = resolved;
    if (resolved && FUN_140153cc0(resolved))
        reference.item = 0;
}
}   // namespace f4m_140fa2530

// @f4 0x140fa25c0
namespace f4m_140fa25c0 {
class BSFixedString;

class NiAVObject
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void SetAppCulled(bool abCulled);
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryShortcut, bool abSearchCollision);
};

extern BSFixedString DAT_1458d4f18;

class MissileProjectile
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
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual NiAVObject* Get3D();
protected:
    virtual void Handle3DLoaded();
public:
    char pad8[0x260 - 8];
    uint64_t uiFlags;
};

class ArrowProjectile : public MissileProjectile
{
protected:
    virtual void Handle3DLoaded();
};

// src: PC_PDB_2019 0x140fa25c0
void ArrowProjectile::Handle3DLoaded()
{
    MissileProjectile::Handle3DLoaded();
    NiAVObject* p3D = Get3D();
    if (p3D)
    {
        NiAVObject* pObj = BSUtilities::GetObjectByName(p3D, DAT_1458d4f18, true, true);
        if (pObj)
            pObj->SetAppCulled(true);
    }
    uiFlags |= 0x4000000;
}
}   // namespace f4m_140fa25c0

// @f4 0x140fa28f0
namespace f4m_140fa28f0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fa28f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa28f0

// @f4 0x140fa2970
namespace f4m_140fa2970 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fa2970(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa2970

// @f4 0x140fa29f0
namespace f4m_140fa29f0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fa29f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa29f0

// @f4 0x140fa2a80
namespace f4m_140fa2a80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fa2a80(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fa2a80

// @f4 0x140fa2ad0
namespace f4m_140fa2ad0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fa2ad0(ManagedObject* const& object)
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
}   // namespace f4m_140fa2ad0

// @f4 0x140fa2b50
namespace f4m_140fa2b50 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140fa2b50(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fa2b50

// @f4 0x140fa2b70
namespace f4m_140fa2b70 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140fa2b70(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fa2b70

// @f4 0x140fa2ba0
namespace f4m_140fa2ba0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fa2ba0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fa2ba0

// @f4 0x140fa2bf0
namespace f4m_140fa2bf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fa2bf0(ManagedObject* const& object)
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
}   // namespace f4m_140fa2bf0

// @f4 0x140fa2c60
namespace f4m_140fa2c60 {
struct ArrowProjectilePrimaryBase_140fa2c60 {
    virtual ~ArrowProjectilePrimaryBase_140fa2c60();
    char pad[0x18];
};

struct ArrowProjectileSecondaryBase_140fa2c60 {
    virtual ~ArrowProjectileSecondaryBase_140fa2c60();
};

class ArrowProjectile : public ArrowProjectilePrimaryBase_140fa2c60, public ArrowProjectileSecondaryBase_140fa2c60 {
public:
    // src: RTTI 0x140fa2c60
    virtual ~ArrowProjectile();
};


template <class T>
void InstantiateVtable_140fa2c60() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fa2c60<ArrowProjectile>();
}   // namespace f4m_140fa2c60

// @f4 0x140fa2c6c
namespace f4m_140fa2c6c {
struct BSActiveGraphIfInactiveEvent;

// src: RTTI ArrowProjectile, primary form and graph event sink
// Only the reference prefix preceding the graph event sink is needed here.
class ProjectileForm : public TESForm
{
public:
    BSHandleRefObject handle;
};

class Projectile : public ProjectileForm, public BSTEventSink<BSActiveGraphIfInactiveEvent>
{
public:
    Projectile();
    virtual ~Projectile();
};

class ArrowProjectile : public Projectile
{
public:
    ArrowProjectile();
    virtual ~ArrowProjectile();
};

ArrowProjectile::ArrowProjectile()
{
}
}   // namespace f4m_140fa2c6c

// @f4 0x140fa2c78
namespace f4m_140fa2c78 {
struct ArrowProjectilePrimaryBase_140fa2c78 {
    virtual ~ArrowProjectilePrimaryBase_140fa2c78();
    char pad[0x30];
};

struct ArrowProjectileSecondaryBase_140fa2c78 {
    virtual ~ArrowProjectileSecondaryBase_140fa2c78();
};

class ArrowProjectile : public ArrowProjectilePrimaryBase_140fa2c78, public ArrowProjectileSecondaryBase_140fa2c78 {
public:
    // src: RTTI 0x140fa2c78
    virtual ~ArrowProjectile();
};


template <class T>
void InstantiateVtable_140fa2c78() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fa2c78<ArrowProjectile>();
}   // namespace f4m_140fa2c78

// @f4 0x140fa2c84
namespace f4m_140fa2c84 {
struct ArrowProjectilePrimaryBase_140fa2c84 {
    virtual ~ArrowProjectilePrimaryBase_140fa2c84();
    char pad[0x38];
};

struct ArrowProjectileSecondaryBase_140fa2c84 {
    virtual ~ArrowProjectileSecondaryBase_140fa2c84();
};

class ArrowProjectile : public ArrowProjectilePrimaryBase_140fa2c84, public ArrowProjectileSecondaryBase_140fa2c84 {
public:
    // src: RTTI 0x140fa2c84
    virtual ~ArrowProjectile();
};


template <class T>
void InstantiateVtable_140fa2c84() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fa2c84<ArrowProjectile>();
}   // namespace f4m_140fa2c84

// @f4 0x140fa2c90
namespace f4m_140fa2c90 {
struct ArrowProjectilePrimaryBase_140fa2c90 {
    virtual ~ArrowProjectilePrimaryBase_140fa2c90();
    char pad[0x40];
};

struct ArrowProjectileSecondaryBase_140fa2c90 {
    virtual ~ArrowProjectileSecondaryBase_140fa2c90();
};

class ArrowProjectile : public ArrowProjectilePrimaryBase_140fa2c90, public ArrowProjectileSecondaryBase_140fa2c90 {
public:
    // src: RTTI 0x140fa2c90
    virtual ~ArrowProjectile();
};


template <class T>
void InstantiateVtable_140fa2c90() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fa2c90<ArrowProjectile>();
}   // namespace f4m_140fa2c90

// @f4 0x140fa2c9c
namespace f4m_140fa2c9c {
struct ArrowProjectilePrimaryBase_140fa2c9c {
    virtual ~ArrowProjectilePrimaryBase_140fa2c9c();
    char pad[0x48];
};

struct ArrowProjectileSecondaryBase_140fa2c9c {
    virtual ~ArrowProjectileSecondaryBase_140fa2c9c();
};

class ArrowProjectile : public ArrowProjectilePrimaryBase_140fa2c9c, public ArrowProjectileSecondaryBase_140fa2c9c {
public:
    // src: RTTI 0x140fa2c9c
    virtual ~ArrowProjectile();
};


template <class T>
void InstantiateVtable_140fa2c9c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fa2c9c<ArrowProjectile>();
}   // namespace f4m_140fa2c9c

// @f4 0x140fa2ca8
namespace f4m_140fa2ca8 {
// src: RTTI and TESObjectREFR layout. Only the primary and ActorValueOwner
// vtables participate in this destructor adjustment. Keep the intervening
// subobjects in their original order.
class ProjectileForm : public TESForm
{
    BSHandleRefObject handle;
    BSTEventSink<BSActiveGraphIfInactiveEvent> activeGraphSink;
    BSTEventSink<BSAnimationGraphEvent> animationSink;
    BSTEventSink<BGSInventoryListEvent::Event> inventorySink;
    IAnimationGraphManagerHolder graphHolder;
    IKeywordFormBase keywordForm;
};

static_assert(sizeof(ProjectileForm) == 0x58, "ActorValueOwner base offset");

// src: RTTI, ArrowProjectile scalar deleting destructor for ActorValueOwner.
class ArrowProjectile : public ProjectileForm, public ActorValueOwner
{
public:
    ArrowProjectile();
    virtual ~ArrowProjectile();
};

// The constructor installs the secondary vtable with its adjusting destructor.
ArrowProjectile::ArrowProjectile()
{}
}   // namespace f4m_140fa2ca8

// @f4 0x140fa2cc0
namespace f4m_140fa2cc0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ArrowProjectile;

void FUN_140fa21d0(ArrowProjectile* object);  // ArrowProjectile's destructor

// src: RTTI (slot 0 of ArrowProjectile's vtable, .?AVArrowProjectile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ArrowProjectile* object, unsigned int flags)
{
    FUN_140fa21d0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, true);
    }
    return object;
}
}   // namespace f4m_140fa2cc0

// @f4 0x140fa2db0
namespace f4m_140fa2db0 {
// src: PC_PDB_2019 0x140fa2db0
// BarrierProjectile::BarrierProjectile() (Game/AI/Combat/BarrierProjectile.cpp): builds the projectile, clears
// the barrier width and the collision list, and tags the form with the barrier projectile form type.

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void FUN_141b10d00(BSTArrayBase* base) throw();                 // BSTArrayBase::BSTArrayBase

// src: RTTI (base classes and their subobject offsets in TESObjectREFR)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();

    void* sourceFiles;              // 08
    uint32_t formFlags;             // 10
    uint32_t formID;                // 14
    uint16_t inGameFormFlags;       // 18
    uint8_t formType;               // 1A
};

class BSHandleRefObject : public NiRefObject
{
public:
    virtual ~BSHandleRefObject();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

// src: RTTI (TESObjectREFR base order)
class TESObjectREFR :
    public TESForm,                                          // 00
    public BSHandleRefObject,                                // 20
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,       // 30
    public BSTEventSink<BSAnimationGraphEvent>,              // 38
    public BSTEventSink<BGSInventoryListEvent::Event>,       // 40
    public IAnimationGraphManagerHolder,                     // 48
    public IKeywordFormBase,                                 // 50
    public ActorValueOwner                                   // 58
{
public:
    virtual ~TESObjectREFR();
};

// src: PC_PDB_2019 (Projectile, 0x270 bytes)
class Projectile : public TESObjectREFR
{
public:
    Projectile();
    virtual ~Projectile();

    char unk060[0x270 - 0x60];
};

// src: PC_PDB_2019 (BarrierProjectile)
class BarrierProjectile : public Projectile
{
public:
    struct CollisionData;

    // BSTArray<CollisionData, BSTArrayHeapAllocator>: the allocator part, then the shared base
    struct CollisionDataAllocator : public BSTArrayHeapAllocator
    {
        CollisionDataAllocator() { FUN_141b10fd0(this); }
    };

    struct CollisionDataArrayBase : public BSTArrayBase
    {
        CollisionDataArrayBase() { FUN_141b10d00(this); }
    };

    struct CollisionDataArray : public CollisionDataAllocator, public CollisionDataArrayBase
    {
    };

    BarrierProjectile();
    virtual ~BarrierProjectile();

    float fWidth;                        // 270
    CollisionDataArray CollisionDataA;   // 278
};

BarrierProjectile::BarrierProjectile() : fWidth(0.0f)
{
    formType = 0x48;   // barrier projectile form type
}
}   // namespace f4m_140fa2db0

// @f4 0x140fa2e60
namespace f4m_140fa2e60 {
extern void* DAT_142d529e8[];    // ??_7BarrierProjectile@@6B@
extern void* DAT_142d53140[]; // the vtables of the secondary bases
extern void* DAT_142d53158[];
extern void* DAT_142d53170[];
extern void* DAT_142d53188[];
extern void* DAT_142d531a8[];
extern void* DAT_142d53280[];
extern void* DAT_142d532a8[];
extern float DAT_14372d328;   // the scale applied to the strength

void FUN_141b10fd0(void* allocator); // BSTArrayHeapAllocator constructor
void FUN_141b10d00(void* base);      // BSTArrayBase constructor

// src: RTTI
class BarrierProjectile
{
public:
    BarrierProjectile* FUN_140fa2e60(void* data, int32_t strength);
    void               FUN_140fc9bc0(void* data); // the Projectile constructor
    void               FUN_14040be70(float value);

    void**  vtable;        // 0x000
    uint8_t unk008[0x12];
    uint8_t formType;      // 0x01A
    uint8_t unk01B[5];
    void**  vtable20;      // 0x020
    uint64_t unk028;
    void**  vtable30;      // 0x030
    void**  vtable38;      // 0x038
    void**  vtable40;      // 0x040
    void**  vtable48;      // 0x048
    void**  vtable50;      // 0x050
    void**  vtable58;      // 0x058
    uint8_t unk060[0x210];
    float   strength;      // 0x270
    uint32_t unk274;
    uint8_t collisionBlock[0x10]; // 0x278
    uint8_t collisionSize[0x10];  // 0x288
};

// Constructor: the projectile part, this class's vtables, the scaled strength, the empty collision array, form
// type 0x48.
BarrierProjectile* BarrierProjectile::FUN_140fa2e60(void* data, int32_t value)
{
    FUN_140fc9bc0(data);
    vtable = DAT_142d529e8;
    vtable20 = DAT_142d53140;
    vtable30 = DAT_142d53158;
    vtable38 = DAT_142d53170;
    vtable40 = DAT_142d53188;
    vtable48 = DAT_142d531a8;
    vtable50 = DAT_142d53280;
    vtable58 = DAT_142d532a8;
    strength = (float)value * DAT_14372d328;
    FUN_141b10fd0(collisionBlock);
    FUN_141b10d00(collisionSize);
    formType = 0x48;
    FUN_14040be70(0.0f);
    return this;
}
}   // namespace f4m_140fa2e60
