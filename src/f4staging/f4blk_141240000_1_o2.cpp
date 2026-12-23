// src/f4staging/f4blk_141240000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141241140
namespace f4m_141241140 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_141241030(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_141241140(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_141241030(process, 0x2b, &slot);
}
}   // namespace f4m_141241140

// @f4 0x1412411d0
namespace f4m_1412411d0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412411d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412411d0

// @f4 0x141241220
namespace f4m_141241220 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141241220(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141241220

// @f4 0x141241270
namespace f4m_141241270 {
extern "C" void* FUN_140dfcb30();
extern "C" float FUN_14123ba30(float a, float b, float c);
extern "C" void FUN_141b12e50(float a, float b);
extern "C" float DAT_14371eab8;
extern "C" float DAT_14371eaa0;
extern "C" float DAT_14371eae8;
extern "C" float DAT_14371ead0;

struct Cls_141241270 {
    uint8_t unk00[0xb4];
    float unk_b4;
};

extern "C" void FUN_141241270()
{
    Cls_141241270* obj = static_cast<Cls_141241270*>(FUN_140dfcb30());
    float a = FUN_14123ba30(obj->unk_b4, DAT_14371eaa0, DAT_14371eab8);
    float b = FUN_14123ba30(obj->unk_b4, DAT_14371ead0, DAT_14371eae8);
    FUN_141b12e50(a, b);
}
}   // namespace f4m_141241270

// @f4 0x1412412e0
namespace f4m_1412412e0 {
extern "C" float DAT_14371ece0;
extern "C" float DAT_14371ecc8;
extern "C" float DAT_14371edb8;
extern "C" float FUN_141b12e50(float a, float b);
extern "C" float FUN_140d864d0(void* self);

extern "C" float FUN_1412412e0(void* self)
{
    float xmm7 = FUN_141b12e50(DAT_14371ecc8, DAT_14371ece0);
    float xmm6 = DAT_14371edb8;
    float xmm0 = FUN_140d864d0(self);
    xmm0 = xmm0 * xmm6;
    if (xmm7 > xmm0) {
        xmm0 = xmm7;
    }
    return xmm0;
}
}   // namespace f4m_1412412e0

// @f4 0x141241340
namespace f4m_141241340 {
extern float DAT_145adae30;
extern float DAT_145adae18;
extern float DAT_14371ed40;
extern float DAT_14371ed28;
extern float DAT_14371ed70;
extern float DAT_14371ed58;

float LerpByFactor(float t, float a, float b);

struct Stats_141241340
{
    char pad00[0xa8];
    float value;                // 0xa8
};

struct Target_141241340;

struct Subsystem_141241340
{
    char pad00[0x128];
    char field128[0x10];        // 0x128
};

struct Owner_141241340
{
    char pad00[0xd0];
    char position[0x10];        // 0xd0
    char pad_e0[0x128 - 0xe0];
    char field128[0x10];        // 0x128

    float FUN_141241340(Target_141241340* target);
};

bool FUN_1424cba60(void* field) throw();
bool FUN_140db76c0(Owner_141241340* owner, float* a, float* b) throw();
Stats_141241340* FUN_140dfcb30(Owner_141241340* owner) throw();
bool FUN_140dab700(Target_141241340* target, void* position, float radius) throw();

float Owner_141241340::FUN_141241340(Target_141241340* target)
{
    float a = 0.0f;
    float b = 0.0f;
    float result = 0.0f;
    if (FUN_1424cba60(&field128) || (FUN_140db76c0(this, &a, &b) && a >= DAT_145adae30 && b >= DAT_145adae30))
    {
        result = LerpByFactor(FUN_140dfcb30(this)->value, DAT_14371ed28, DAT_14371ed40);
        if (FUN_140dab700(target, position, DAT_145adae18 * DAT_14371ed70))
            result += DAT_14371ed58;
    }
    return result;
}
}   // namespace f4m_141241340

// @f4 0x141241430
namespace f4m_141241430 {
char* FUN_140dfcb30(void* object);
float FUN_14123ba30(float value, float low, float high);
extern float DAT_14371ede8;
extern float DAT_14371edd0;

// src: reasoned name (passes the float at offset 0xA8 of the object FUN_140dfcb30 returns, with the two global limits
// DAT_14371ede8 and DAT_14371edd0, on to FUN_14123ba30).
float FUN_141241430(void* object)
{
    return FUN_14123ba30(*reinterpret_cast<float*>(FUN_140dfcb30(object) + 0xA8), DAT_14371ede8, DAT_14371edd0);
}
}   // namespace f4m_141241430

// @f4 0x141241460
namespace f4m_141241460 {
char* FUN_140dfcb30(void* object);
float FUN_14123ba30(float value, float low, float high);
extern float DAT_14371f238;
extern float DAT_14371f250;

// src: reasoned name (passes the float at offset 0xAC of the object FUN_140dfcb30 returns, with the two global limits
// DAT_14371f238 and DAT_14371f250, on to FUN_14123ba30).
float FUN_141241460(void* object)
{
    return FUN_14123ba30(*reinterpret_cast<float*>(FUN_140dfcb30(object) + 0xAC), DAT_14371f238, DAT_14371f250);
}
}   // namespace f4m_141241460

// @f4 0x141241490
namespace f4m_141241490 {
char* FUN_140dfcb30(void* object);
float FUN_14123ba30(float value, float low, float high);
extern float DAT_14371f3e8;
extern float DAT_14371f3d0;

// src: reasoned name (passes the float at offset 0xAC of the object FUN_140dfcb30 returns, with the two global limits
// DAT_14371f3e8 and DAT_14371f3d0, on to FUN_14123ba30).
float FUN_141241490(void* object)
{
    return FUN_14123ba30(*reinterpret_cast<float*>(FUN_140dfcb30(object) + 0xAC), DAT_14371f3e8, DAT_14371f3d0);
}
}   // namespace f4m_141241490

// @f4 0x1412414c0
namespace f4m_1412414c0 {
extern "C" void* FUN_140dfcb30(void* self);
extern "C" float DAT_14371ee60;
extern "C" float DAT_14371ee48;
extern "C" float DAT_14371ee78;
extern "C" float DAT_142c48d60;

extern "C" float FUN_14123ba30(float, float, float);

struct Cls_1412414c0 {
    uint8_t unk00[0x134];
    uint32_t flags;
};

extern "C" float FUN_1412414c0(Cls_1412414c0* self)
{
    void* rax = FUN_140dfcb30(self);
    float f = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rax) + 0xb0);
    float lerped = FUN_14123ba30(f, DAT_14371ee48, DAT_14371ee60);
    if ((self->flags & 0x3800U) == 0x800U) {
        return DAT_14371ee78 * lerped;
    }
    return DAT_142c48d60 * lerped;
}
}   // namespace f4m_1412414c0

// @f4 0x141241530
namespace f4m_141241530 {
extern "C" {
    void* FUN_140dfcb30();
    float FUN_14123ba30(float a, float b, float c);
    float FUN_141b12e50(float a, float b);
}

extern "C" float DAT_14371eea8;
extern "C" float DAT_14371ee90;

struct FUN_140dfcb30_Result {
    uint8_t unk00[0xb0];
    float val;
};

float FUN_141241530() {
    FUN_140dfcb30_Result* res = static_cast<FUN_140dfcb30_Result*>(FUN_140dfcb30());
    float lerp_res = FUN_14123ba30(res->val, DAT_14371ee90, DAT_14371eea8);
    return FUN_141b12e50(DAT_14371ee90, lerp_res);
}
}   // namespace f4m_141241530

// @f4 0x141241830
namespace f4m_141241830 {
struct Pair141241830 {
    Pair141241830() : first(0.0f), second(0.0f) {}
    float first;
    float second;
};
void FUN_141241570(void* a, void* b, Pair141241830* out);

float FUN_141241830(void* a, void* b)
{
    Pair141241830 pair;
    FUN_141241570(a, b, &pair);
    return pair.second;
}
}   // namespace f4m_141241830

// @f4 0x141241860
namespace f4m_141241860 {
extern "C" float FUN_14123b730();
extern "C" void FUN_14123ba90(float, float, float, float);

extern float DAT_1437227f0;
extern float DAT_143722808;
extern float DAT_143722820;

void FUN_141241860()
{
    FUN_14123ba90(FUN_14123b730(), DAT_1437227f0, DAT_143722808, DAT_143722820);
}
}   // namespace f4m_141241860

// @f4 0x1412418a0
namespace f4m_1412418a0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412418a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412418a0

// @f4 0x141241920
namespace f4m_141241920 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141241920(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141241920

// @f4 0x1412419b0
namespace f4m_1412419b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1412419b0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412419b0

// @f4 0x1412419d0
namespace f4m_1412419d0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1412419d0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412419d0

// @f4 0x141241a20
namespace f4m_141241a20 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141241a20 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141241a20 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141241a20* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry141241a20* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_141241a20(void* context, Entry141241a20** item)
{
    EntryManager141241a20* manager = DAT_1438ccfd0;
    Entry141241a20* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141241a20

// @f4 0x141241a70
namespace f4m_141241a70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141241a70(ManagedObject* const& object)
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
}   // namespace f4m_141241a70

// @f4 0x141241b50
namespace f4m_141241b50 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141241b50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141241b50

// @f4 0x141241ba0
namespace f4m_141241ba0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141241ba0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141241ba0

// @f4 0x141241bf0
namespace f4m_141241bf0 {
// src: RTTI
class BSInputEventUser
{
public:
    BSInputEventUser() {}
    virtual ~BSInputEventUser();

    void FUN_141241bf0();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSInputEventUser::FUN_141241bf0()
{
    this->BSInputEventUser::BSInputEventUser();
}
}   // namespace f4m_141241bf0

// @f4 0x141241c10
namespace f4m_141241c10 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class CameraTargetHandleRefObject {
public:
    virtual ~CameraTargetHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: vtable slot 199 gives a float; its BSHandleRefObject base at +0x20)
class CameraTargetReference {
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
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual float v199();

    uint8_t unk08[0x18];
    CameraTargetHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference, released by hand)
struct CameraTargetPointer {
    CameraTargetReference* object;

    void Release() throw()
    {
        if (object) {
            CameraTargetHandleRefObject* ref = &object->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

class PlayerCamera;
bool FUN_14124d2e0(PlayerCamera* camera, CameraTargetPointer* target) throw();  // the camera's target reference
class PlayerCharacter;
extern PlayerCharacter* DAT_145aa4388;                   // the player character (modding community: PlayerCharacter singleton)
void FUN_140ea0cc0(PlayerCharacter* player, bool flag) throw();  // a player update
void FUN_140ae2180(bool flag) throw();                    // a global update

// src: RTTI (.?AVAutoVanityState@@, a TESCameraState); fields from this function
struct AutoVanityStateView {
    uint8_t unk00[0x18];
    PlayerCamera* camera;   // 18
    uint8_t unk20[8];
    float unk28;            // 28
};

// src: RTTI (slot 9 of AutoVanityState's vtable); the function's name is not known. When the camera has a target,
// updates the player, keeps the target's slot-199 value at +0x28 and runs FUN_140ae2180.
void FUN_141241c10(AutoVanityStateView* state)
{
    CameraTargetPointer target;
    target.object = 0;
    if (FUN_14124d2e0(state->camera, &target)) {
        FUN_140ea0cc0(DAT_145aa4388, false);
        state->unk28 = target.object->v199();
        FUN_140ae2180(true);
    }
    target.Release();
}
}   // namespace f4m_141241c10

// @f4 0x141241e40
namespace f4m_141241e40 {
extern void FUN_140ae2180(unsigned int value);
void FUN_141241e40()
{
    FUN_140ae2180(0);
}
}   // namespace f4m_141241e40

// @f4 0x141241e50
namespace f4m_141241e50 {
// The auto-vanity camera's rotation: a quaternion from the angles 0, 0 and the value at +0x28.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 NiQuaternion.h
class NiQuaternion
{
public:
    void FUN_141ba9370(float, float, float);   // sets the quaternion from three angles

    float w;
    float x;
    float y;
    float z;
};

class TESCamera;

// src: RTTI (TESCameraState); camera after CommonLibF4 TESCamera.h
class TESCameraState
{
public:
    virtual ~TESCameraState();

    unsigned char unknown008[0x10];
    TESCamera* camera;   // 018
};

// src: RTTI (AutoVanityState)
class AutoVanityState : public TESCameraState
{
public:
    void FUN_141241e50(NiQuaternion& rotation) const;   // AutoVanityState's GetRotation (src: CommonLibF4 TESCamera.h, slot 0C)

    unsigned char unknown020[0x8];
    float unknown028;   // 028
};

void AutoVanityState::FUN_141241e50(NiQuaternion& rotation) const
{
    rotation.FUN_141ba9370(0.0f, 0.0f, unknown028);
}
}   // namespace f4m_141241e50

// @f4 0x141241e70
namespace f4m_141241e70 {
extern "C" void FUN_1401a27b0(void* self, void* out);
extern "C" void FUN_141241ec0(void* self, void* arg, void* out);

struct VTable_141241e70 {
    uint64_t unk_field_1[12];
    void (*func60)(void* self, void* out);
};

struct Object_141241e70 {
    VTable_141241e70* vtable;
};

extern "C" void FUN_141241e70(Object_141241e70* self, void* arg)
{
    uint8_t buf20[0x10];
    uint8_t buf30[0x30];
    self->vtable->func60(self, buf20);
    FUN_1401a27b0(buf20, buf30);
    FUN_141241ec0(self, arg, buf30);
}
}   // namespace f4m_141241e70

// @f4 0x141241ec0
namespace f4m_141241ec0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  void operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
  }
};
class NiMatrix3 {
public:
  __m128 rows[3];
  NiPoint3 operator*(const NiPoint3 &p) const {
    NiPoint3 out = {p.x * rows[0].m128_f32[0] + p.y * rows[1].m128_f32[0] +
                        p.z * rows[2].m128_f32[0],
                    p.x * rows[0].m128_f32[1] + p.y * rows[1].m128_f32[1] +
                        p.z * rows[2].m128_f32[1],
                    p.x * rows[0].m128_f32[2] + p.y * rows[1].m128_f32[2] +
                        p.z * rows[2].m128_f32[2]};
    return out;
  }
};
struct HandleBase {
  virtual ~HandleBase();
  virtual void DeleteThis();
  long references;
  void release() {
    if (!(_InterlockedDecrement(&references) & 0x3ff))
      DeleteThis();
  }
};
struct CameraNode {
  virtual ~CameraNode();
  virtual void DeleteThis();
  long references;
  char nodeState[0xa0 - 12];
  NiPoint3 translation;
};
struct Actor;
struct ActorMethods {
  void *formMethods[139];
  CameraNode *(*getNode)(Actor *, bool);
};
struct Actor {
  ActorMethods *methods;
  char formState[0x18];
  HandleBase handle;
  float FUN_140d896e0();
};
struct ActorPointer {
  Actor *actor;
  ActorPointer() : actor(0) {}
  Actor *operator->() const { return actor; }
  operator Actor *() const { return actor; }
  void release() {
    if (actor) {
      actor->handle.release();
    }
  }
};
struct PlayerCamera {
  bool FUN_14124d2e0(ActorPointer &);
  bool FUN_14124c210(const NiPoint3 &, NiPoint3 &, Actor *&, void *);
  void FUN_14124c5d0(NiPoint3 &, Actor *&, bool);
};

extern Actor *DAT_1459d6fd0;
extern NiPoint3 DAT_145c08da0;
extern float DAT_143804620, DAT_143804638;
class AutoVanityState {
  char state[0x18];
  PlayerCamera *camera;

protected:
  void GetTranslation(NiPoint3 &, const NiMatrix3 &) const;
};
// src: PC_PDB_2019 0x141241ec0
void AutoVanityState::GetTranslation(NiPoint3 &arTranslation,
                                     const NiMatrix3 &arRotation) const {
  ActorPointer spTarget;
  if (camera->FUN_14124d2e0(spTarget)) {
    CameraNode *node = spTarget->methods->getNode(spTarget, false);
    if (node) {
      _InterlockedIncrement(&node->references);
      arTranslation = node->translation;
      arTranslation.z += spTarget->FUN_140d896e0();
      NiPoint3 casterOrigin = {arTranslation.x, arTranslation.y,
                               arTranslation.z};
      NiPoint3 offset;
      offset = DAT_145c08da0;
      if (spTarget == DAT_1459d6fd0)
        offset.y -= DAT_143804620;
      else
        offset.y -= DAT_143804638;
      arTranslation += arRotation * offset;
      Actor *pcollideActor = 0;
      camera->FUN_14124c210(casterOrigin, arTranslation, pcollideActor, 0);
      camera->FUN_14124c5d0(arTranslation, pcollideActor, true);
      long count = _InterlockedDecrement(&node->references);
      if (!count)
        node->DeleteThis();
    }
  } else {
    arTranslation = DAT_145c08da0;
  }
  spTarget.release();
}
}   // namespace f4m_141241ec0
