// src/f4staging/f4blk_141240000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x1412472a0
namespace f4m_1412472a0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412472a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412472a0

// @f4 0x141247320
namespace f4m_141247320 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141247320(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141247320

// @f4 0x1412473b0
namespace f4m_1412473b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1412473b0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412473b0

// @f4 0x1412473d0
namespace f4m_1412473d0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1412473d0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412473d0

// @f4 0x141247420
namespace f4m_141247420 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141247420(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141247420

// @f4 0x141247470
namespace f4m_141247470 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141247470(ManagedObject* const& object)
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
}   // namespace f4m_141247470

// @f4 0x141247560
namespace f4m_141247560 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141247560(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141247560

// @f4 0x1412475b0
namespace f4m_1412475b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412475b0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1412475b0

// @f4 0x141247620
namespace f4m_141247620 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_141247620(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_141247620

// @f4 0x141247680
namespace f4m_141247680 {
// FUN_141247680: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_141247680;

class Checker_141247680 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_141247680* a_item);  // 20
};

struct Callback_141247680 {
    bool*              result;   // 00
    Checker_141247680* checker;  // 08

    uint32_t FUN_141247680(void* a_key, Item_141247680* a_item);
};

uint32_t Callback_141247680::FUN_141247680(void* a_key, Item_141247680* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_141247680

// @f4 0x1412476c0
namespace f4m_1412476c0 {
struct TESCamera;

// The default camera-state value.  src: reasoned name
extern "C" int DAT_1438cce04;

// The third-person camera state base.  src: RTTI
class ThirdPersonState
{
public:
    ThirdPersonState(TESCamera* aCamera, unsigned int a3);
    virtual void Slot00();

    char m_pad08[0x130];  // 0x08
};

// The horse camera state.  src: RTTI (??_7HorseCameraState@@6B@)
class HorseCameraState : public ThirdPersonState
{
public:
    HorseCameraState(TESCamera* aCamera, unsigned int a3);
    virtual void Slot00();

    volatile unsigned int m_138;    // 0x138
    volatile unsigned int m_13c;    // 0x13c
    volatile unsigned char m_b140;  // 0x140
};

// Initialises the horse camera state.
// src: reasoned name
HorseCameraState::HorseCameraState(TESCamera* aCamera, unsigned int a3)
    : ThirdPersonState(aCamera, a3)
{
    m_138 = DAT_1438cce04;
    m_13c = 0;
    m_b140 = 0;
}
}   // namespace f4m_1412476c0

// @f4 0x141247710
namespace f4m_141247710 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class HorseHandleRefObject {
public:
    virtual ~HorseHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct HorseReference {
    uint8_t unk00[0x20];
    HorseHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference: releasing it drops the handle reference count)
struct HorseReferencePointer {
    HorseReference* object;

};

// src: modding community (the reference's handle reference released)
inline void ReleaseHorse(HorseReference* horse) throw()
{
    if (horse) {
        HorseHandleRefObject* ref = &horse->handleRef;
        if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
            ref->DeleteThis();
        }
    }
}

bool FUN_140023740(const uint32_t& handle, HorseReferencePointer& reference) throw();  // looks the handle up (modding community: LookupREFRByHandle)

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

// src: RTTI (.?AVHorseCameraState@@, a ThirdPersonState); fields from this function
struct HorseCameraStateUpdateView {
    uint8_t unk000[0x138];
    uint32_t horseHandle;   // 138
    float unk13C;           // 13C (the horse's slot-199 value, 0 without a horse)
};

void FUN_141250d70(HorseCameraStateUpdateView* state) throw();  // ThirdPersonState's update

// src: RTTI (slot 9 of HorseCameraState's vtable); the function's name is not known. Runs the base update, then keeps
// the horse's slot-199 value (0 without a horse) at +0x13C.
void FUN_141247710(HorseCameraStateUpdateView* state)
{
    FUN_141250d70(state);
    HorseReferencePointer pointer;
    pointer.object = 0;
    FUN_140023740(state->horseHandle, pointer);
    HorseReference* horse = pointer.object;
    state->unk13C = horse ? reinterpret_cast<CameraTargetReference*>(horse)->v199() : 0.0f;
    ReleaseHorse(horse);
}
}   // namespace f4m_141247710

// @f4 0x141247790
namespace f4m_141247790 {
// An object with a byte flag at +0x140.  src: reasoned name
struct Object {
    char unknown000[0x140];
    uint8_t flag;

    void FUN_141247790();
};

void FUN_141250f60(Object* object);

// Runs the shared step, then sets the flag to 0.
void Object::FUN_141247790()
{
    FUN_141250f60(this);
    flag = 0;
}
}   // namespace f4m_141247790

// @f4 0x1412477c0
namespace f4m_1412477c0 {
// The horse camera rotates freely when the third-person state's free rotation is on or the player controls hold the
// toggle-POV state.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types; fields after CommonLibF4 TESCamera.h and PlayerControls.h.
class PlayerControls;
extern PlayerControls* DAT_1459da218;   // PlayerControls::singleton (src: CommonLibF4 PlayerControls.h, id 544871)

struct PlayerControlsData
{
    unsigned char unknown00[0x46];
    bool togglePOV;
};

class PlayerControls
{
public:
    static PlayerControls* GetSingleton() { return DAT_1459da218; }   // src: CommonLibF4 PlayerControls.h

    unsigned char unknown000[0x44];
    PlayerControlsData data;
};

// src: RTTI (ThirdPersonState)
class ThirdPersonState
{
public:
    virtual ~ThirdPersonState();

    unsigned char unknown008[0x120];
    bool freeRotationEnabled;
};

// src: RTTI (HorseCameraState)
class HorseCameraState : public ThirdPersonState
{
public:
    bool FUN_1412477c0() const;   // GetFreeRotationMode (src: CommonLibF4 TESCamera.h, slot 0x12)
};

bool HorseCameraState::FUN_1412477c0() const
{
    return freeRotationEnabled || PlayerControls::GetSingleton()->data.togglePOV;
}
}   // namespace f4m_1412477c0

// @f4 0x1412477f0
namespace f4m_1412477f0 {
class HorseCameraState;

void FUN_1412477f0(HorseCameraState*)
{
}
}   // namespace f4m_1412477f0

// @f4 0x141247990
namespace f4m_141247990 {
class HorseCameraStateLoadBuffer;
void FUN_140d06e20(HorseCameraStateLoadBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);  // reads raw bytes
void FUN_14001de60(HorseCameraStateLoadBuffer* buffer, uint32_t* handle);                                 // reads a reference handle

// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class HorseHandleRefObject {
public:
    virtual ~HorseHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct HorseReference {
    uint8_t unk00[0x20];
    HorseHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference: releasing it drops the handle reference count)
struct HorseReferencePointer {
    HorseReference* object;

};

// src: modding community (the reference's handle reference released)
inline void ReleaseHorse(HorseReference* horse) throw()
{
    if (horse) {
        HorseHandleRefObject* ref = &horse->handleRef;
        if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
            ref->DeleteThis();
        }
    }
}

class PlayerCamera;
extern PlayerCamera* DAT_1458ceb28;  // the player camera (modding community: PlayerCamera singleton)
bool FUN_140023740(const uint32_t& handle, HorseReferencePointer& reference) throw();  // looks the handle up (modding community: LookupREFRByHandle)
void FUN_14124d2f0(PlayerCamera* camera, HorseReference* horse) throw();             // sets the camera's horse

// src: RTTI (.?AVHorseCameraState@@, a ThirdPersonState); fields from this function
struct HorseCameraStateLoadView {
    uint8_t unk000[0x138];
    uint32_t horseHandle;   // 138
    uint32_t unk13C;        // 13C
    uint8_t unk140;         // 140
};

void FUN_1412529a0(HorseCameraStateLoadView* state, HorseCameraStateLoadBuffer* buffer);  // ThirdPersonState's load

// src: RTTI (slot 15 of HorseCameraState's vtable); the function's name is not known. Loads the base state, the byte
// at +0x140, the horse's handle at +0x138 and the field at +0x13C, then hands the horse (when the handle resolves)
// to the player camera.
void FUN_141247990(HorseCameraStateLoadView* state, HorseCameraStateLoadBuffer* buffer)
{
    FUN_1412529a0(state, buffer);
    FUN_140d06e20(buffer, &state->unk140, 1, 1);
    FUN_14001de60(buffer, &state->horseHandle);
    FUN_140d06e20(buffer, &state->unk13C, 4, 4);
    HorseReferencePointer pointer;
    pointer.object = 0;
    bool found = FUN_140023740(state->horseHandle, pointer);
    HorseReference* horse = pointer.object;
    if (found) {
        FUN_14124d2f0(DAT_1458ceb28, horse);
    }
    ReleaseHorse(horse);
}
}   // namespace f4m_141247990

// @f4 0x141247a60
namespace f4m_141247a60 {
// Stand-in for the horse camera state; only the fields this function touches are named.
// src: modding community (CommonLibF4) - BSUntypedPointerHandle: a 32-bit handle assigned from its raw value
struct BSUntypedPointerHandle {
    uint32_t value;
    BSUntypedPointerHandle& operator=(uint32_t handle) { value = handle; return *this; }
};

struct HorseCameraState {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    uint64_t field_68;
    uint64_t field_70;
    uint64_t field_78;
    uint64_t field_80;
    uint64_t field_88;
    uint64_t field_90;
    uint64_t field_98;
    uint64_t field_a0;
    uint64_t field_a8;
    uint64_t field_b0;
    uint64_t field_b8;
    uint64_t field_c0;
    uint64_t field_c8;
    uint64_t field_d0;
    uint64_t field_d8;
    uint64_t field_e0;
    uint64_t field_e8;
    uint64_t field_f0;
    uint64_t field_f8;
    uint64_t field_100;
    uint64_t field_108;
    uint64_t field_110;
    uint64_t field_118;
    uint64_t field_120;
    uint64_t field_128;
    uint64_t field_130;
    BSUntypedPointerHandle target;
    uint32_t field_13c;
    uint8_t field_140;
};

// src: modding community (F4SE) - g_invalidRefHandle
extern uint32_t DAT_1438cce04;
void FUN_141252a90(HorseCameraState* state);

// Resets the horse camera state: runs the base reset, then clears the flag byte and stores the invalid handle
// with a zeroed companion field.
void FUN_141247a60(HorseCameraState* state) {
    FUN_141252a90(state);
    state->field_140 = 0;
    state->target = DAT_1438cce04;
    state->field_13c = 0;
}
}   // namespace f4m_141247a60

// @f4 0x141247aa0
namespace f4m_141247aa0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};


// src: PC_PDB_2019 (TESRace: the horse camera offset at 0x1f4; field name assumed)
class TESRace
{
public:
    char cRaceData[0x1f4];
    NiPoint3 kHorseCameraOffset;   // 0x1f4
};

// src: PC_PDB_2019 (Actor: a handle-reachable reference, its BSHandleRefObject at 0x20, the race at 0x418)
class Actor
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cActorData[0x418 - 0x30];
    TESRace* pRace;                       // 0x418
};

extern SettingT<INISettingCollection> fOverShoulderHorsePosX_G;
extern SettingT<INISettingCollection> DAT_143804a98;   // fOverShoulderHorsePosZ (the map does not name it)
extern SettingT<INISettingCollection> fOverShoulderHorseAddY_G;
extern SettingT<GameSettingCollection> fOverShoulderRangedMountedPosX_G;
extern SettingT<GameSettingCollection> fOverShoulderRangedMountedPosZ_G;
extern SettingT<GameSettingCollection> fOverShoulderRangedMountedAddY_G;

// src: PC_PDB_2019 (ThirdPersonState: the camera position offsets at 0x60 and 0x6c; field names assumed)
class ThirdPersonState
{
public:
    virtual ~ThirdPersonState();
    virtual void ProcessWeaponDrawnChange(bool abDrawn);

    char cStateData[0x60 - 8];
    NiPoint3 kPosOffsetActual;          // 0x60
    NiPoint3 kPosOffsetExpected;        // 0x6c
    char cStateData2[0x138 - 0x78];
};

// src: PC_PDB_2019 (HorseCameraState, 328 bytes: hMount at 0x138)
class HorseCameraState : public ThirdPersonState
{
public:
    void Init();
    virtual void ProcessWeaponDrawnChange(bool abDrawn);

    BSPointerHandle<Actor> hMount;      // 0x138
    float fLastHorseHeading;            // 0x13c
    bool bAtMaxHorseAngle;              // 0x140
};

// Moves the camera over the shoulder for a drawn weapon, else back to the mount race's (or the default) offset.
// src: PC_PDB_2019 0x141247aa0
void HorseCameraState::ProcessWeaponDrawnChange(bool abDrawn)
{
    if (abDrawn)
    {
        const float fY = fOverShoulderRangedMountedAddY_G.uValue.f;
        const float fZ = fOverShoulderRangedMountedPosZ_G.uValue.f;
        kPosOffsetActual.x = fOverShoulderRangedMountedPosX_G.uValue.f;
        kPosOffsetActual.y = fY;
        kPosOffsetActual.z = fZ;
        return;
    }
    NiPointer<Actor> spmount;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hMount, spmount);
    if (spmount && spmount->pRace)
        kPosOffsetActual = spmount->pRace->kHorseCameraOffset;
    else
    {
        const float fY = fOverShoulderHorseAddY_G.uValue.f;
        const float fZ = DAT_143804a98.uValue.f;
        kPosOffsetActual.x = fOverShoulderHorsePosX_G.uValue.f;
        kPosOffsetActual.y = fY;
        kPosOffsetActual.z = fZ;
    }
}
}   // namespace f4m_141247aa0

// @f4 0x141247b80
namespace f4m_141247b80 {
// src: reasoned - copy int from arg2 into 0x138
void FUN_141247b80(void* self, void* other)
{
    *(int*)((char*)self + 0x138) = *(int*)other;
}
}   // namespace f4m_141247b80

// @f4 0x141247b90
namespace f4m_141247b90 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};


// src: PC_PDB_2019 (TESRace: the horse camera offset at 0x1f4; field name assumed)
class TESRace
{
public:
    char cRaceData[0x1f4];
    NiPoint3 kHorseCameraOffset;   // 0x1f4
};

// src: PC_PDB_2019 (Actor: a handle-reachable reference, its BSHandleRefObject at 0x20, the race at 0x418)
class Actor
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cActorData[0x418 - 0x30];
    TESRace* pRace;                       // 0x418
};

extern SettingT<INISettingCollection> fOverShoulderHorsePosX_G;
extern SettingT<INISettingCollection> DAT_143804a98;   // fOverShoulderHorsePosZ (the map does not name it)
extern SettingT<INISettingCollection> fOverShoulderHorseAddY_G;

// src: PC_PDB_2019 (ThirdPersonState: the camera position offsets at 0x60 and 0x6c; field names assumed)
class ThirdPersonState
{
public:
    char cStateData[0x60];
    NiPoint3 kPosOffsetActual;          // 0x60
    NiPoint3 kPosOffsetExpected;        // 0x6c
    char cStateData2[0x138 - 0x78];
};

// src: PC_PDB_2019 (HorseCameraState, 328 bytes: hMount at 0x138)
class HorseCameraState : public ThirdPersonState
{
public:
    void Init();

    BSPointerHandle<Actor> hMount;      // 0x138
    float fLastHorseHeading;            // 0x13c
    bool bAtMaxHorseAngle;              // 0x140
};

// Starts the camera at the mount race's camera offset, or at the default offset from the settings.
// src: PC_PDB_2019 0x141247b90
void HorseCameraState::Init()
{
    NiPointer<Actor> spmount;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hMount, spmount);
    if (spmount && spmount->pRace)
        kPosOffsetExpected = spmount->pRace->kHorseCameraOffset;
    else
    {
        const float fY = fOverShoulderHorseAddY_G.uValue.f;
        const float fZ = DAT_143804a98.uValue.f;
        kPosOffsetExpected.x = fOverShoulderHorsePosX_G.uValue.f;
        kPosOffsetExpected.y = fY;
        kPosOffsetExpected.z = fZ;
    }
    kPosOffsetActual = kPosOffsetExpected;
}
}   // namespace f4m_141247b90
