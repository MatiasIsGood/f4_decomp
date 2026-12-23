// src/f4staging/f4blk_141c50000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x141c56050
namespace f4m_141c56050 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    Object3* m20; // +0x20
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142e25418[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141c2bd20(void*);

void* FUN_141c56050(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e25418;
    if (apArg1->m28 != 0)
    {
        Object2* value = apArg1->m28;
        long count0 = _InterlockedDecrement((long*)&apArg1->m28->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m20 != 0)
    {
        Object3* value3 = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m8) == 0)
        {
            value3->vf1();
        }
    }
    FUN_141c2bd20(apArg1);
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
}   // namespace f4m_141c56050

// @f4 0x141c56110
namespace f4m_141c56110 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bd08;

class NiBSplineInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineInterpolator::GetRTTI() const
{
    return &DAT_145c0bd08;
}
}   // namespace f4m_141c56110

// @f4 0x141c56120
namespace f4m_141c56120 {
// FUN_141c56120: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_141c56120 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_141c56120 {
    uint64_t unk00;  // 00

    void FUN_141c56120(Inner_141c56120* a_object);
};

void Object_141c56120::FUN_141c56120(Inner_141c56120* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_141c56120

// @f4 0x141c56140
namespace f4m_141c56140 {
void FUN_141c1f7e0();

void FUN_141c56140(void)
{
    FUN_141c1f7e0();
    return;
}
}   // namespace f4m_141c56140

// @f4 0x141c56150
namespace f4m_141c56150 {
void FUN_141c1f850();

void FUN_141c56150(void)
{
    FUN_141c1f850();
    return;
}
}   // namespace f4m_141c56150

// @f4 0x141c56160
namespace f4m_141c56160 {
void FUN_141c1f8b0();

void FUN_141c56160(void)
{
    FUN_141c1f8b0();
    return;
}
}   // namespace f4m_141c56160

// @f4 0x141c56170
namespace f4m_141c56170 {
void FUN_141c1f8c0();

void FUN_141c56170(void)
{
    FUN_141c1f8c0();
    return;
}
}   // namespace f4m_141c56170

// @f4 0x141c56180
namespace f4m_141c56180 {
void FUN_141c1f910();

void FUN_141c56180(void)
{
    FUN_141c1f910();
    return;
}
}   // namespace f4m_141c56180

// @f4 0x141c56190
namespace f4m_141c56190 {
void FUN_141c1f950();

void FUN_141c56190(void)
{
    FUN_141c1f950();
    return;
}
}   // namespace f4m_141c56190

// @f4 0x141c561a0
namespace f4m_141c561a0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct NiPoint3 {
    __forceinline NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    __forceinline NiPoint3() {}

    float x;
    float y;
    float z;
};

class PositionedObject {
public:
    PositionedObject* FUN_141c42d60(NiPoint3 position);
};

__forceinline PositionedObject* NewPositionedObject(const NiPoint3& position) {
    void* memory = GetMemoryManager()->Allocate(0x38, 0, false);
    return memory ? static_cast<PositionedObject*>(memory)->FUN_141c42d60(position) : 0;
}

class Source {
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
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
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
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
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
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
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
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual NiPoint3 GetPosition() const;

    PositionedObject* FUN_141c561a0() const;
};

// Creates an object at this source's position.
PositionedObject* Source::FUN_141c561a0() const {
    NiPoint3 position = GetPosition();
    return NewPositionedObject(position);
}
}   // namespace f4m_141c561a0

// @f4 0x141c56230
namespace f4m_141c56230 {
// src: PC_PDB_2019 0x141c56230 (function name)
// src: PDB 1.10.155 (class, method, parameter and local names, layouts, virtual slots)

// src: PDB 1.10.155 (members, GetBaseRTTI)
class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

private:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// src: PDB 1.10.155 (members, constructors, assignment)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (virtual slots 0 to 2, IsKindOf and DynamicCast with their parameters); an object is of a kind
// when its class or one of its bases has that RTTI
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        for (const NiRTTI* rtti = GetRTTI(); rtti; rtti = rtti->GetBaseRTTI())
        {
            if (rtti == pkRTTI)
            {
                return true;
            }
        }
        return false;
    }

    NiObject* DynamicCast(const NiRTTI* pkRTTI) const
    {
        return IsKindOf(pkRTTI) ? const_cast<NiObject*>(this) : 0;
    }

    static NiObject* DynamicCast(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)
        {
            return 0;
        }
        return pkObject->DynamicCast(pkRTTI);
    }
};

// src: PDB 1.10.155 (base)
class NiInterpolator : public NiObject
{
};

// NiPoint3Interpolator::ms_RTTI (src: PDB 1.10.155), a static member the shared map does not name
extern const NiRTTI DAT_145c0baf0;

// src: PDB 1.10.155 (base, SetPoseValue and its parameter)
class NiPoint3Interpolator : public NiInterpolator
{
public:
    void SetPoseValue(NiPoint3 kPoseValue);
};

// src: PDB 1.10.155 (base, slot 64 GetTargetPoint3Value, SynchronizePoseInterpolator and its parameters); the slots this
// function does not call are named by their vtable offsets
class NiPoint3InterpController : public NiObject
{
public:
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void GetTargetPoint3Value(NiPoint3& kValue);

    void SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex);
};

// Sets the pose of the point interpolator pkInterp to the controller's present target value.
void NiPoint3InterpController::SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex)
{
    NiPoint3Interpolator* point3Interpolator =
        static_cast<NiPoint3Interpolator*>(NiObject::DynamicCast(&DAT_145c0baf0, pkInterp));

    NiPoint3 kValue;
    GetTargetPoint3Value(kValue);
    point3Interpolator->SetPoseValue(kValue);
}
}   // namespace f4m_141c56230

// @f4 0x141c562e0
namespace f4m_141c562e0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

struct Controller_141c3af90
{
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
    char data[0x58];
};

Controller_141c3af90* FUN_141c32640(void* memory, uint8_t flag, float value, uint8_t other);

Controller_141c3af90* FUN_141c562e0(void* self, void* unused, uint8_t flag, void* unused2, float value, uint8_t other)
{
    void* memory = new Controller_141c3af90;
    if (memory)
        return FUN_141c32640(memory, flag, value, other);
    return 0;
}
}   // namespace f4m_141c562e0

// @f4 0x141c56350
namespace f4m_141c56350 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e25668[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c56350();
};
// Base class constructor.
void FUN_141c1fb10(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c56350()
{
    FUN_141c1fb10(this);
    vftable = DAT_142e25668;
    return this;
}
}   // namespace f4m_141c56350

// @f4 0x141c56380
namespace f4m_141c56380 {
// FUN_141c56380: calls virtual function 49 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c56380 {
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
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();  // 188
};

struct Object_141c56380 {
    uint64_t unk00;  // 00

    void FUN_141c56380(Inner_141c56380* a_object);
};

void Object_141c56380::FUN_141c56380(Inner_141c56380* a_object)
{
    a_object->Unk31();
}
}   // namespace f4m_141c56380

// @f4 0x141c56390
namespace f4m_141c56390 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiInterpController;

void FUN_141ba6950(NiInterpController* object);  // NiInterpController's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiPoint3InterpControllerMemberRef {
public:
    virtual ~NiPoint3InterpControllerMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVNiPoint3InterpController@@); the reference it holds at +0x48
struct NiPoint3InterpControllerDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiPoint3InterpControllerMemberRef* member;  // 48
};

// src: RTTI (slot 0 of NiPoint3InterpController's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x48 (an NiPointer), runs NiInterpController's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiPoint3InterpControllerDtorView* object, unsigned int flags)
{
    NiPoint3InterpControllerMemberRef* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    FUN_141ba6950(reinterpret_cast<NiInterpController*>(object));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141c56390

// @f4 0x141c56400
namespace f4m_141c56400 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bd18;

class NiPoint3InterpController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPoint3InterpController::GetRTTI() const
{
    return &DAT_145c0bd18;
}
}   // namespace f4m_141c56400

// @f4 0x141c56410
namespace f4m_141c56410 {
void FUN_141c1f7e0();

void FUN_141c56410(void)
{
    FUN_141c1f7e0();
    return;
}
}   // namespace f4m_141c56410

// @f4 0x141c56420
namespace f4m_141c56420 {
void FUN_141c1f850();

void FUN_141c56420(void)
{
    FUN_141c1f850();
    return;
}
}   // namespace f4m_141c56420

// @f4 0x141c56430
namespace f4m_141c56430 {
void FUN_141c1f8b0();

void FUN_141c56430(void)
{
    FUN_141c1f8b0();
    return;
}
}   // namespace f4m_141c56430

// @f4 0x141c56440
namespace f4m_141c56440 {
void FUN_141c1f8c0();

void FUN_141c56440(void)
{
    FUN_141c1f8c0();
    return;
}
}   // namespace f4m_141c56440

// @f4 0x141c56450
namespace f4m_141c56450 {
void FUN_141c1f910();

void FUN_141c56450(void)
{
    FUN_141c1f910();
    return;
}
}   // namespace f4m_141c56450

// @f4 0x141c56460
namespace f4m_141c56460 {
void FUN_141c1f950();

void FUN_141c56460(void)
{
    FUN_141c1f950();
    return;
}
}   // namespace f4m_141c56460

// @f4 0x141c56470
namespace f4m_141c56470 {
class LightDimmerController {
public:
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
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void ReadIntensity(float* value);
};

class FloatInterpolator_FUN_141c1df30 {
public:
    explicit FloatInterpolator_FUN_141c1df30(float value) throw();
    char data[0x30];
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, unsigned int*);

FloatInterpolator_FUN_141c1df30* FUN_141c56470(LightDimmerController* controller)
{
    float intensity;
    controller->ReadIntensity(&intensity);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = DAT_1438cc980.Allocate(sizeof(FloatInterpolator_FUN_141c1df30), 0, false);
    if (memory)
        return new (memory) FloatInterpolator_FUN_141c1df30(intensity);

    return NULL;
}
}   // namespace f4m_141c56470

// @f4 0x141c56570
namespace f4m_141c56570 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* pool, int* state);
void* FUN_141b0efd0(MemoryManager* pool, int size, int flags, int reserved);
void FUN_141c253a0(void* slot, uint8_t flag, float value, uint8_t extra);

void FUN_141c56570(void* object, uint32_t index, uint8_t flag, void* context, float value, uint8_t extra)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* slot = FUN_141b0efd0(&DAT_1438cc980, 0x50, 0, 0);
    if (slot != NULL)
        FUN_141c253a0(slot, flag, value, extra);
}
}   // namespace f4m_141c56570

// @f4 0x141c565e0
namespace f4m_141c565e0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e258a8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c565e0();
};
// Base class constructor.
void FUN_141c1fb10(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c565e0()
{
    FUN_141c1fb10(this);
    vftable = DAT_142e258a8;
    return this;
}
}   // namespace f4m_141c565e0

// @f4 0x141c56610
namespace f4m_141c56610 {
// FUN_141c56610: calls virtual function 47 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c56610 {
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
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();  // 178
};

struct Object_141c56610 {
    uint64_t unk00;  // 00

    void FUN_141c56610(Inner_141c56610* a_object);
};

void Object_141c56610::FUN_141c56610(Inner_141c56610* a_object)
{
    a_object->Unk2F();
}
}   // namespace f4m_141c56610

// @f4 0x141c56620
namespace f4m_141c56620 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiInterpController;

void FUN_141ba6950(NiInterpController* object);  // NiInterpController's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiFloatInterpControllerMemberRef {
public:
    virtual ~NiFloatInterpControllerMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVNiFloatInterpController@@); the reference it holds at +0x48
struct NiFloatInterpControllerDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiFloatInterpControllerMemberRef* member;  // 48
};

// src: RTTI (slot 0 of NiFloatInterpController's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x48 (an NiPointer), runs NiInterpController's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiFloatInterpControllerDtorView* object, unsigned int flags)
{
    NiFloatInterpControllerMemberRef* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    FUN_141ba6950(reinterpret_cast<NiInterpController*>(object));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141c56620

// @f4 0x141c56690
namespace f4m_141c56690 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bd28;

class NiFloatInterpController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiFloatInterpController::GetRTTI() const
{
    return &DAT_145c0bd28;
}
}   // namespace f4m_141c56690

// @f4 0x141c566a0
namespace f4m_141c566a0 {
uint64_t FUN_141ba6410();
class DispatchInterface141c566a0_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c566a0_56 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141c566a0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult241 = FUN_141ba6410();
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    if (!(value291 == 0)) {
        const uint64_t value381 = *reinterpret_cast<const uint64_t*>(value291);
        const uint64_t callResult441 = reinterpret_cast<DispatchInterface141c566a0_2c*>(value291)->Invoke(arg3);
        const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg2 + 0x50);
        if (!(value501 == callResult441)) {
            if (!(callResult441 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult441)->value);
            }
            *reinterpret_cast<uint64_t*>(arg2 + 0x50) = callResult441;
            if (!(value501 == 0)) {
                const uint32_t atomicValue771 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value501)->value));
                if (!(atomicValue771 != 0)) {
                    const uint64_t value831 = *reinterpret_cast<const uint64_t*>(value501);
                    const uint64_t callResult861 = reinterpret_cast<DispatchInterface141c566a0_56*>(value501)->Invoke();
                    return callResult861;
                } else {
                    return callResult441;
                }
            } else {
                return callResult441;
            }
        } else {
            return callResult441;
        }
    } else {
        return callResult241;
    }
}
}   // namespace f4m_141c566a0

// @f4 0x141c56710
namespace f4m_141c56710 {
void FUN_141ba6580(void*, void*);
void FUN_141bb9fe0(void*);

void FUN_141c56710(void* apArg1, void* apArg2)
{
    FUN_141ba6580(apArg1, apArg2);
    FUN_141bb9fe0(apArg2);
}
}   // namespace f4m_141c56710

// @f4 0x141c56740
namespace f4m_141c56740 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct LoadSource;

NiRefObject* FUN_141bba1a0(LoadSource* a_source);

class LoadedObject_141c56740;

void FUN_141ba6680(LoadedObject_141c56740* a_object, LoadSource* a_source);

// Loads the first part through FUN_141ba6680, then the object pointer at +0x50 from the source.
class LoadedObject_141c56740
{
public:
	void FUN_141c56740(LoadSource* a_source);

	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	void*                  unk28;     // 28
	void*                  unk30;     // 30
	void*                  unk38;     // 38
	void*                  unk40;     // 40
	void*                  unk48;     // 48
	NiPointer<NiRefObject> m_object;  // 50
};

void LoadedObject_141c56740::FUN_141c56740(LoadSource* a_source)
{
	FUN_141ba6680(this, a_source);
	NiRefObject* object = FUN_141bba1a0(a_source);
	NiRefObject* old = m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace f4m_141c56740

// @f4 0x141c567a0
namespace f4m_141c567a0 {
struct NiStream;

class ControlledInterpolator {
public:
    virtual void UnusedSlot0();
    virtual void UnusedSlot1();
    virtual void UnusedSlot2();
    virtual void UnusedSlot3();
    virtual void UnusedSlot4();
    virtual void UnusedSlot5();
    virtual void UnusedSlot6();
    virtual void UnusedSlot7();
    virtual void UnusedSlot8();
    virtual void UnusedSlot9();
    virtual void UnusedSlot10();
    virtual void UnusedSlot11();
    virtual void UnusedSlot12();
    virtual void UnusedSlot13();
    virtual void UnusedSlot14();
    virtual void UnusedSlot15();
    virtual void UnusedSlot16();
    virtual void UnusedSlot17();
    virtual void UnusedSlot18();
    virtual void UnusedSlot19();
    virtual void UnusedSlot20();
    virtual void UnusedSlot21();
    virtual void UnusedSlot22();
    virtual void UnusedSlot23();
    virtual void UnusedSlot24();
    virtual void UnusedSlot25();
    virtual void UnusedSlot26();
    virtual void UnusedSlot27();
    virtual void UnusedSlot28();
    virtual bool RegisterStreamables(NiStream* stream);
};

struct NiFloatController {
    char base[0x50];
    ControlledInterpolator* interpolator;
};

bool FUN_141ba66e0(NiFloatController* controller, NiStream* stream);

bool FUN_141c567a0(NiFloatController* controller, NiStream* stream) {
    if (!FUN_141ba66e0(controller, stream)) {
        return false;
    }
    controller->interpolator->RegisterStreamables(stream);
    return true;
}
}   // namespace f4m_141c567a0

// @f4 0x141c567f0
namespace f4m_141c567f0 {
class BinaryStream {
public:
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
    virtual void WriteControllerData(const void* data);
};

struct FloatController {
    char base[0x50];
    const void* controllerData;
};

extern void FUN_141ba6730(FloatController* controller, BinaryStream* stream);

void FUN_141c567f0(FloatController* controller, BinaryStream* stream)
{
    FUN_141ba6730(controller, stream);
    stream->WriteControllerData(controller->controllerData);
}
}   // namespace f4m_141c567f0

// @f4 0x141c56830
namespace f4m_141c56830 {
class ControlledInterpolator {
public:
    virtual void UnusedSlot0();
    virtual void UnusedSlot1();
    virtual void UnusedSlot2();
    virtual void UnusedSlot3();
    virtual void UnusedSlot4();
    virtual void UnusedSlot5();
    virtual void UnusedSlot6();
    virtual void UnusedSlot7();
    virtual void UnusedSlot8();
    virtual void UnusedSlot9();
    virtual void UnusedSlot10();
    virtual void UnusedSlot11();
    virtual void UnusedSlot12();
    virtual void UnusedSlot13();
    virtual void UnusedSlot14();
    virtual void UnusedSlot15();
    virtual void UnusedSlot16();
    virtual void UnusedSlot17();
    virtual void UnusedSlot18();
    virtual void UnusedSlot19();
    virtual void UnusedSlot20();
    virtual void UnusedSlot21();
    virtual void UnusedSlot22();
    virtual void UnusedSlot23();
    virtual void UnusedSlot24();
    virtual void UnusedSlot25();
    virtual void UnusedSlot26();
    virtual void UnusedSlot27();
    virtual void UnusedSlot28();
    virtual void UnusedSlot29();
    virtual void UnusedSlot30();
    virtual bool IsEqual(const ControlledInterpolator* other) const;
};

struct NiFloatController {
    char base[0x50];
    ControlledInterpolator* interpolator;
};

bool FUN_141ba6840(const NiFloatController* controller, const NiFloatController* other);

bool FUN_141c56830(const NiFloatController* controller, const NiFloatController* other) {
    if (!FUN_141ba6840(controller, other)) {
        return false;
    }
    return controller->interpolator->IsEqual(other->interpolator) != false;
}
}   // namespace f4m_141c56830

// @f4 0x141c56880
namespace f4m_141c56880 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// src: RTTI (??_7NiFloatController@@6B@ at DAT_142e23738, the vtable this teardown installs).
extern const void* DAT_142e23738;

// A NiFloatController: the base part (torn down by FUN_141ba6950) up to +0x50, then a reference-counted pointer of its own.
struct NiFloatController
{
	const void* m_vtable;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50

	void* FUN_141c56880();
	void* FUN_141ba6950();
};

// The destructor written out: installs the class's vtable, sets the pointer at +0x50 to null (releasing what it
// held), the member's own release (now of null), then the base part's teardown.
void* NiFloatController::FUN_141c56880()
{
	m_vtable = &DAT_142e23738;
	NiRefObject* old = m_object50.m_object;
	if (old) {
		m_object50.m_object = 0;
		old->DecRefCount();
	}
	m_object50.Release();
	return FUN_141ba6950();
}
}   // namespace f4m_141c56880

// @f4 0x141c568f0
namespace f4m_141c568f0 {
uint64_t FUN_141c568f0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x10);
        *reinterpret_cast<uint32_t*>(arg2) = value2;
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
        *reinterpret_cast<uint32_t*>(arg3) = value4;
        const uint8_t value6 = *reinterpret_cast<const uint8_t*>(value1 + 0x24);
        *reinterpret_cast<uint8_t*>(arg4) = static_cast<uint8_t>(static_cast<uint32_t>(value6));
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
        return value8;
    }
    *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(value1);
    *reinterpret_cast<uint32_t*>(arg3) = static_cast<uint32_t>(value1);
    *reinterpret_cast<uint8_t*>(arg4) = static_cast<uint8_t>(value1);
    return value1;
}
}   // namespace f4m_141c568f0

// @f4 0x141c56920
namespace f4m_141c56920 {
struct NiFloatKey {
    uint32_t m_type;
};

struct NiFloatData {
    void** vtable;
    volatile long refCount;
    uint8_t pad0c[0x4];
    uint32_t m_numKeys;
    uint8_t pad14[0x4];
    void* m_keys;
    uint32_t field20;
    uint8_t field24;
};

struct NiFloatController {
    uint8_t pad0[0x1c];
    uint32_t field1c;
    uint32_t field20;
    uint8_t pad24[0x24];
    uint32_t m_uiLastIdx;
    uint8_t pad4c[0x4];
    NiFloatData* m_spFloatData;

    void ReplaceAnim(uint32_t uiNumKeys, NiFloatKey* pkKeys, int eType);
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_145c0b7e0[];
extern char DAT_142c85658[];

void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b94ee0(void*) throw();
void FUN_141c1d5a0(void*, NiFloatKey*, uint32_t, int);

void NiFloatController::ReplaceAnim(uint32_t uiNumKeys, NiFloatKey* pkKeys, int eType)
{
    NiFloatData* newData = 0;
    if (m_spFloatData == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        NiFloatData* allocated = (NiFloatData*)FUN_141b0efd0(DAT_1438cc980, 0x28, 0, 0);
        if (allocated)
        {
            FUN_141b94ee0(allocated);
            allocated->m_numKeys = 0;
            allocated->vtable = (void**)DAT_142c85658;
            allocated->m_keys = 0;
            allocated->field20 = 0;
            allocated->field24 = 0;
            newData = allocated;
        }
        else
        {
            newData = 0;
        }
        NiFloatData* oldData = m_spFloatData;
        if (oldData != newData)
        {
            if (newData)
            {
                NiFloatData* saved = m_spFloatData;
                _InterlockedIncrement(&newData->refCount);
                oldData = saved;
            }
            m_spFloatData = newData;
            if (oldData)
            {
                long count0 = _InterlockedDecrement(&oldData->refCount);
                if (count0 == 0)
                {
                    ((void(__fastcall*)(NiFloatData*))oldData->vtable[1])(oldData);
                }
            }
        }
    }
    FUN_141c1d5a0(m_spFloatData, pkKeys, uiNumKeys, eType);
    uint8_t keySize = DAT_145c0b7e0[eType];
    uint32_t lastKeyIdx = uiNumKeys - 1;
    m_uiLastIdx = 0;
    field1c = pkKeys->m_type;
    field20 = *(uint32_t*)((uint8_t*)pkKeys + lastKeyIdx * keySize);
}
}   // namespace f4m_141c56920

// @f4 0x141c56a30
namespace f4m_141c56a30 {
struct ControllerContext_141c56a30;

struct ControllerInterpolator_141c56a30 {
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
    virtual void Visit(ControllerContext_141c56a30* context);
};

struct NiFloatController {
    char unknown[0x50];
    ControllerInterpolator_141c56a30* interpolator;

    void FUN_141c56a30(ControllerContext_141c56a30* context);
};

void FUN_141ba6f70(NiFloatController* controller, ControllerContext_141c56a30* context);

void NiFloatController::FUN_141c56a30(ControllerContext_141c56a30* context)
{
    FUN_141ba6f70(this, context);
    if (interpolator) {
        interpolator->Visit(context);
    }
}
}   // namespace f4m_141c56a30

// @f4 0x141c56aa0
namespace f4m_141c56aa0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	float f0;
	char pad04[0x4];
	Member8_Object k8;
};

void FUN_141b41ca0(void*);
void FUN_141b41ed0(void*, unsigned __int64);

Object* FUN_141c56aa0(Object* apThis, float afArg1, unsigned __int64 auiArg2)
{
	FUN_141b41ca0(&apThis->k8);
	apThis->f0 = afArg1;
	FUN_141b41ed0(&apThis->k8, auiArg2);
	return apThis;
}
}   // namespace f4m_141c56aa0

// @f4 0x141c56b00
namespace f4m_141c56b00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141b41e60(void*);

void FUN_141c56b00(Object* apArg1)
{
    FUN_141b41e60(&apArg1->m8);
}
}   // namespace f4m_141c56b00

// @f4 0x141c56b10
namespace f4m_141c56b10 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141b41ed0(void*);

void FUN_141c56b10(Object* apArg1)
{
    FUN_141b41ed0(&apArg1->m8);
}
}   // namespace f4m_141c56b10

// @f4 0x141c56b20
namespace f4m_141c56b20 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

class BSFixedString
{
public:
    BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& other) throw();
    void* pData;
};

class NiTextKey
{
public:
    NiTextKey* Copy();

    static void* operator new(size_t aSize) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, aSize, 0, false);
    }

    float m_fTime;              // 0x00
    BSFixedString m_kText;      // 0x08
};

// src: PC_PDB_2019 0x141c56b20
NiTextKey* NiTextKey::Copy()
{
    NiTextKey* pCopy = new NiTextKey;
    pCopy->m_fTime = m_fTime;
    pCopy->m_kText = m_kText;
    return pCopy;
}
}   // namespace f4m_141c56b20

// @f4 0x141c56ba0
namespace f4m_141c56ba0 {
class Object;

class Interface
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(Object* object, uint32_t count);

    uint64_t counter;
};

class NiStream
{
public:
    void FUN_141bb9a50(BSFixedString& string);

    uint8_t unknown000[0x398];
    Interface* interface398;
};

class Object
{
public:
    void FUN_141c56ba0(NiStream* stream);

    uint8_t unknown000[0x8];
    BSFixedString string008;
    uint8_t unknown010[0x388];
    Interface* interface398;
};

void Object::FUN_141c56ba0(NiStream* stream)
{
    Interface* reader = stream->interface398;
    uint64_t result = reader->unknown028(this, 4);
    reader->counter += result;
    stream->FUN_141bb9a50(string008);
}
}   // namespace f4m_141c56ba0

// @f4 0x141c56c00
namespace f4m_141c56c00 {
struct Result
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

struct Accumulator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(Result* result, int count);

    uint64_t total;
};

struct Source
{
    uint8_t unknown000[0x3a0];
    Accumulator* unknown3a0;
};

void FUN_141bb9af0(Source* source, uint8_t* data);

void FUN_141c56c00(Result* result, Source* source)
{
    Accumulator* accumulator = source->unknown3a0;
    uint64_t added = accumulator->unknown030(result, 4);
    accumulator->total += added;
    FUN_141bb9af0(source, &result->unknown008);
}
}   // namespace f4m_141c56c00

// @f4 0x141c56c60
namespace f4m_141c56c60 {
class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038(uint8_t* value);
};

struct Source
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

void FUN_141c56c60(Source* source, Object* object)
{
    object->unknown038(&source->unknown008);
}
}   // namespace f4m_141c56c60

// @f4 0x141c56c80
namespace f4m_141c56c80 {
float FUN_141c56c80(float afArg0, float afArg1, float afArg2)
{

	return ((1.0f - afArg0) * afArg1) + (afArg0 * afArg2);
}
}   // namespace f4m_141c56c80

// @f4 0x141c56cb0
namespace f4m_141c56cb0 {
float FUN_141c56cb0(float arg1, float arg2, float arg3, float arg4, float arg5)
{
    const float value331 = 2.0f;
    const float value491 = 3.0f;
    const float value631 = 2.0f;
    return ((((((((arg3 + arg5) - ((arg4 - arg2) * value631)) * arg1) + (((arg4 - arg2) * value491) - ((arg3 * value331) + arg5))) * arg1) + arg3) * arg1) + arg2);
}
}   // namespace f4m_141c56cb0

// @f4 0x141c56d30
namespace f4m_141c56d30 {
float FUN_141c56d30(float arg1, float arg2, float arg3, float arg4, float arg5)
{
    const float value331 = 2.0f;
    const float value491 = 3.0f;
    const float value631 = 2.0f;
    return ((((((((arg3 + arg5) - ((arg4 - arg2) * value631)) * arg1) + (((arg4 - arg2) * value491) - ((arg3 * value331) + arg5))) * arg1) + arg3) * arg1) + arg2);
}
}   // namespace f4m_141c56d30

// @f4 0x141c56ec0
namespace f4m_141c56ec0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext_141c56ec0
{
    explicit ScopedMemoryContext_141c56ec0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141c56ec0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class NiCloningProcess;

// neutral stand-in: NiParticleSystem (ctor 0x141c57f20)
class ParticleSystem_FUN_141c57f20
{
public:
    ParticleSystem_FUN_141c57f20() throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0x10, true);
    }

    void FUN_141c56f90(ParticleSystem_FUN_141c57f20* clone, NiCloningProcess& cloning) throw();   // CopyMembers
    ParticleSystem_FUN_141c57f20* FUN_141c56ec0(NiCloningProcess& cloning);                      // CreateClone

    char data[0x1a0];
};

ParticleSystem_FUN_141c57f20* ParticleSystem_FUN_141c57f20::FUN_141c56ec0(NiCloningProcess& cloning)
{
    ScopedMemoryContext_141c56ec0 context(0x3e);
    ParticleSystem_FUN_141c57f20* clone = new ParticleSystem_FUN_141c57f20;
    FUN_141c56f90(clone, cloning);
    return clone;
}
}   // namespace f4m_141c56ec0
