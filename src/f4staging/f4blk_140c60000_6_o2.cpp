// src/f4staging/f4blk_140c60000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x140c66130
namespace f4m_140c66130 {
// The base caster's cast check: nothing stops the cast, so the effect strength is full (1.0) and the reason is
// none (0), each written only where the caller asked for it.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


class MagicItem;

// Private stand-in until include/ has the type.
// src: RTTI (MagicCaster)
class MagicCaster
{
public:
    virtual ~MagicCaster();
    // reason: MagicSystem::CannotCastReason (src: CommonLibF4 Actor.h), 0 when the cast may go ahead
    bool FUN_140c66130(MagicItem* spell, bool dualCast, float* effectStrength, uint32_t* reason);
};

bool MagicCaster::FUN_140c66130(MagicItem* spell, bool dualCast, float* effectStrength, uint32_t* reason)
{
    if (effectStrength)
        *effectStrength = 1.0f;
    if (reason)
        *reason = 0;
    return true;
}
}   // namespace f4m_140c66130

// @f4 0x140c66160
namespace f4m_140c66160 {
class ExtraMagicCaster;

int FUN_140c66160(const ExtraMagicCaster*)
{
    return 0;
}
}   // namespace f4m_140c66160

// @f4 0x140c66170
namespace f4m_140c66170 {
struct ResourceProvider
{
    virtual void Reserved00();
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void* GetPrimaryResource();
    virtual void* GetFallbackResource();

    void* FUN_140c66170(void** fallback);
};

void* ResourceProvider::FUN_140c66170(void** fallback)
{
    void* primary = GetPrimaryResource();
    if (fallback)
    {
        *fallback = GetFallbackResource();
    }
    if (!primary)
    {
        return GetFallbackResource();
    }
    return primary;
}
}   // namespace f4m_140c66170

// @f4 0x140c661e0
namespace f4m_140c661e0 {
class DispatchInterface140c661e0_9 {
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
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_140c661e0(uint64_t arg1)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140c661e0_9*>(arg1)->Invoke(0);
    if (!(callResult1 == 0)) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x14);
        return static_cast<uint64_t>(value3);
    }
    return callResult1;
}
}   // namespace f4m_140c661e0

// @f4 0x140c66210
namespace f4m_140c66210 {
class FUN_140c66210_Target
{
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
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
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
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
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
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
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
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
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
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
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
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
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
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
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
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void* GetValue(int32_t which); // 0x3e0
};

class FUN_140c66210_Holder
{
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
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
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
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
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
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual FUN_140c66210_Target* GetTarget(); // 0x198
};

FUN_140c66210_Holder* FUN_140152c90(); // the current holder

// Reasoned: value 4 of the current holder's target, or NULL.
void* FUN_140c66210()
{
    FUN_140c66210_Holder* holder = FUN_140152c90();
    if (holder)
    {
        FUN_140c66210_Target* target = holder->GetTarget();
        if (target)
            return target->GetValue(4);
    }
    return NULL;
}
}   // namespace f4m_140c66210

// @f4 0x140c66260
namespace f4m_140c66260 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c66260(char* arg0, char* arg1)
{
    *reinterpret_cast<char**>((arg0 + 0x28)) = arg1;
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg0);
        (*reinterpret_cast<void (***)(char*)>(arg0))[21](arg0);
    } else {
        *reinterpret_cast<uint32_t*>((arg0 + 0x40)) = 0;
        *reinterpret_cast<uint32_t*>((arg0 + 0x34)) = 0;
        *reinterpret_cast<uint32_t*>((arg0 + 0x38)) = 0x3F800000;
    }
    char* value3 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint32_t*>((arg0 + 0x30)) = 0;
    (*reinterpret_cast<void (***)(char*, char*)>(arg0))[17](arg0, arg1);
}
}   // namespace f4m_140c66260

// @f4 0x140c662c0
namespace f4m_140c662c0 {
class NonActorMagicCaster;

// src: RTTI (slot 17 of NonActorMagicCaster's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c662c0(NonActorMagicCaster* object)
{
}
}   // namespace f4m_140c662c0

// @f4 0x140c66310
namespace f4m_140c66310 {
// addr: 0x140c66310
// src: reasoned; PC_PDB_2019 0x140c66310 (MagicCaster::SetDesiredTarget)

struct TESObjectREFR_140c66310;

// null handle value
extern uint32_t DAT_1438cce04;

// BSPointerHandle<TESObjectREFR>
struct ObjectRefHandle_140c66310 {
    uint32_t iBits;

    // the null handle object
    static const ObjectRefHandle_140c66310 DAT_1438cce04;

    ObjectRefHandle_140c66310() : iBits(f4m_140c66310::DAT_1438cce04) {}
    ObjectRefHandle_140c66310(const ObjectRefHandle_140c66310& arHandle) : iBits(arHandle.iBits) {}
    ObjectRefHandle_140c66310& operator=(const ObjectRefHandle_140c66310& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }
};

struct HandleManagerInterface_140c66310 {
    // BSPointerHandleManagerInterface<TESObjectREFR>::CreateHandle
    static ObjectRefHandle_140c66310 FUN_14000a8a0(TESObjectREFR_140c66310* apObject);
};

struct TESObjectREFR_140c66310 {
    uint8_t pad00[0x28];
    uint32_t uiRefCount;

    ObjectRefHandle_140c66310 GetHandle()
    {
        if (!(uiRefCount & 0x3ff)) {
            return ObjectRefHandle_140c66310::DAT_1438cce04;
        }
        const ObjectRefHandle_140c66310& rHandle = HandleManagerInterface_140c66310::FUN_14000a8a0(this);
        return rHandle;
    }
};

struct MagicCaster_140c66310 {
    virtual ~MagicCaster_140c66310();
    uint8_t pad08[0x18];
    ObjectRefHandle_140c66310 hDesiredTarget;

    void FUN_140c66310(TESObjectREFR_140c66310* apDesiredTarget);
};

void MagicCaster_140c66310::FUN_140c66310(TESObjectREFR_140c66310* apDesiredTarget)
{
    hDesiredTarget = apDesiredTarget ? apDesiredTarget->GetHandle() : ObjectRefHandle_140c66310();
}
}   // namespace f4m_140c66310

// @f4 0x140c66390
namespace f4m_140c66390 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
};


void FUN_140c66390(Object* apArg1)
{
    apArg1->vf18();
}
}   // namespace f4m_140c66390

// @f4 0x140c663a0
namespace f4m_140c663a0 {
class NonActorMagicCaster;

// src: RTTI (slot 18 of NonActorMagicCaster's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c663a0(NonActorMagicCaster* object)
{
}
}   // namespace f4m_140c663a0

// @f4 0x140c663b0
namespace f4m_140c663b0 {
class DispatchInterface140c663b0_6a {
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
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface140c663b0_15 {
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
    virtual uint64_t Invoke(uint8_t) = 0;
};
uint64_t FUN_141ac8110(uint64_t);
class DispatchInterface140c663b0_54 {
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
    virtual uint64_t Invoke(uint32_t, uint32_t, uint32_t) = 0;
};
uint64_t FUN_140c66750(uint64_t);

uint64_t FUN_140c663b0(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value61 == 0)) {
        const uint64_t value161 = *reinterpret_cast<const uint64_t*>(arg1);
        reinterpret_cast<DispatchInterface140c663b0_15*>(arg1)->Invoke(1);
        const uint64_t value241 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        FUN_141ac8110((value241 + 8));
        const uint64_t value371 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        FUN_141ac8110((value371 + 16));
        const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        FUN_141ac8110((value501 + 0x20));
        const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint32_t*>(arg1 + 0x30) = 9;
        reinterpret_cast<DispatchInterface140c663b0_54*>(arg1)->Invoke(0, 0, 0);
        FUN_140c66750(arg1);
    }
    return reinterpret_cast<DispatchInterface140c663b0_6a*>(arg1)->Invoke();
}
}   // namespace f4m_140c663b0

// @f4 0x140c66430
namespace f4m_140c66430 {
class NonActorMagicCaster;

// src: RTTI (slot 19 of NonActorMagicCaster's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c66430(NonActorMagicCaster* object)
{
}
}   // namespace f4m_140c66430

// @f4 0x140c66440
namespace f4m_140c66440 {
extern "C" float FUN_140666100(void* self, float value);

struct Cls_140c66440 {
    void* vtable;
    uint8_t unk08[0x20];
    void* ptr28;
    uint8_t unk30[0x4];
    float f34;
};

extern "C" void FUN_140c66440(Cls_140c66440* self)
{
    void* p = self->ptr28;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef float (*Fn3c0)(void*);
        float v = reinterpret_cast<Fn3c0>(vt[0x3c0 / 8])(p);
        self->f34 = v;
        void** svt = *reinterpret_cast<void***>(self);
        typedef bool (*Fnb8)(void*);
        if (reinterpret_cast<Fnb8>(svt[0xb8 / 8])(self)) {
            void** svt2 = *reinterpret_cast<void***>(self);
            typedef void* (*Fn68)(void*);
            void* r = reinterpret_cast<Fn68>(svt2[0x68 / 8])(self);
            void* arg;
            if (r != nullptr) {
                arg = reinterpret_cast<uint8_t*>(r) + 0x58;
            } else {
                arg = nullptr;
            }
            float v2 = FUN_140666100(arg, self->f34);
            self->f34 = v2;
        }
    }
}
}   // namespace f4m_140c66440

// @f4 0x140c664b0
namespace f4m_140c664b0 {
float FUN_14007ba80();

float FUN_140c664b0(uint64_t arg1)
{
    const float value111 = *reinterpret_cast<const float*>(arg1 + 0x34);
    const float callResult191 = FUN_14007ba80();
    *reinterpret_cast<float*>(arg1 + 0x40) = (callResult191 + value111);
    return (callResult191 + value111);
}
}   // namespace f4m_140c664b0

// @f4 0x140c664f0
namespace f4m_140c664f0 {
class NonActorMagicCaster;

int FUN_140c664f0(const NonActorMagicCaster*)
{
    return 0;
}
}   // namespace f4m_140c664f0

// @f4 0x140c66500
namespace f4m_140c66500 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];       // 18 BGSSaveLoadFormHeader
    TESForm* pForm;             // 28
};

class MagicItem;

// src: PC_PDB_2019
class MagicCaster
{
public:
    // src: PC_PDB_2019
    enum State
    {
        STATE_NONE = 0,
    };

    virtual ~MagicCaster();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual void vm12();
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);    // slot 25

    uint8_t hSounds[0x20 - 0x08];               // 08 BSTArray<BSSoundHandle>
    ObjectRefHandle hDesiredTarget;             // 20
    MagicItem* pCurrentSpell;                   // 28
    State eState;                               // 30
    float fCastingTimer;                        // 34
    float fCurrentSpellCost;                    // 38
    float fMagnitudeOverride;                   // 3c
    float fNextTargetUpdate;                    // 40
    float fProjectileTimer;                     // 44
};

// src: PC_PDB_2019 0x140c66500
void MagicCaster::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveDataEndian(&eState, 4, 4, 0);
    apSaveGameBuffer->SaveFormID((const TESForm*)pCurrentSpell, 0);
    apSaveGameBuffer->Write(fCastingTimer);
    apSaveGameBuffer->Write(fCurrentSpellCost);
    HandlePointer<TESObjectREFR> spdesiredTarget = LookupHandle(hDesiredTarget);
    apSaveGameBuffer->SaveFormID(spdesiredTarget.m_pointer, 0);
    if (spdesiredTarget.m_pointer)
        spdesiredTarget.m_pointer->DecRefCount();
    apSaveGameBuffer->Write(fProjectileTimer);
}
}   // namespace f4m_140c66500

// @f4 0x140c66630
namespace f4m_140c66630 {
class MagicItem : public TESForm {};

struct Buffer_140c66630
{
    bool FUN_140d06e20(void* data, unsigned size, unsigned align) throw();
    void FUN_140d06bc0(unsigned* value) throw();
    void FUN_140009f10(unsigned* value) throw();
};

TESForm* FUN_140152c90(unsigned formId) throw();

struct Owner_140c66630
{
    void* field00;
    void* field08;
    unsigned field10, field14;
    unsigned field18, field1c;
    unsigned field20, field24;
    MagicItem* magic;               // 0x28
    unsigned field30;
    unsigned field34;
    unsigned field38;
    unsigned pad3c, pad40;
    unsigned field44;

    bool FUN_140c66630(Buffer_140c66630* b);
};

bool Owner_140c66630::FUN_140c66630(Buffer_140c66630* b)
{
    b->FUN_140d06e20(&field30, 4, 4);
    {
        unsigned id = 0;
        b->FUN_140d06bc0(&id);
        magic = dynamic_cast<MagicItem*>(FUN_140152c90(id));
    }
    b->FUN_140d06e20(&field34, 4, 4);
    b->FUN_140d06e20(&field38, 4, 4);
    b->FUN_140009f10(&field20);
    return b->FUN_140d06e20(&field44, 4, 4);
}
}   // namespace f4m_140c66630

// @f4 0x140c66700
namespace f4m_140c66700 {
// After a game load: when the caster holds a magic item, runs the virtual at +0xE0 for each of the indices 0 to 4
// with that item.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// src: RTTI (MagicItem)
class MagicItem;

// src: RTTI (BGSLoadGameBuffer)
class BGSLoadGameBuffer;

// src: RTTI (MagicCaster); virtual slots by their vtable offset
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknownVirtual028();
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
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void FUN_140c66700(BGSLoadGameBuffer* buffer);
    virtual void unknown0E0(int32_t index, MagicItem* item);

    unsigned char unknown008[0x20];
    MagicItem* unknown028;   // 028
};

void MagicCaster::FUN_140c66700(BGSLoadGameBuffer* buffer)
{
    MagicItem* item = unknown028;
    if (item)
    {
        for (int32_t i = 0; i <= 4; ++i)
        {
            unknown0E0(i, item);
        }
    }
}
}   // namespace f4m_140c66700

// @f4 0x140c668d0
namespace f4m_140c668d0 {
struct Object_140c668d0
{
    uint64_t* FUN_140c668d0(uint32_t index) const;

    uint8_t unk00[0x8];
    uint64_t* items; // 0x08
};

// The address of the item at the index.
uint64_t* Object_140c668d0::FUN_140c668d0(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_140c668d0

// @f4 0x140c668f0
namespace f4m_140c668f0 {
extern "C" void FUN_140c668f0(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    for (int i = 0; i <= 4; ++i) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void (*VFunc)(void*, int, void*);
        VFunc func = reinterpret_cast<VFunc>(vtable[0xE0 / 8]);
        func(p, i, arg);
    }
}
}   // namespace f4m_140c668f0

// @f4 0x140c66940
namespace f4m_140c66940 {
struct Object;
struct Type1_8;

struct Object
{
	char pad00[0x8];
	Type1_8* p8;
};

struct Type1_8
{
	char pad00[0x8];
};

void FUN_141ac8110(Type1_8*);

void FUN_140c66940(Object* apThis)
{
	unsigned int v0;
	v0 = 0;
	do
	{
	FUN_141ac8110(&apThis->p8[(unsigned __int64)v0]);
	v0 = v0 + 1;
	} while ((int)(v0) <= 4);
}
}   // namespace f4m_140c66940

// @f4 0x140c66980
namespace f4m_140c66980 {
// src: PC_PDB_2019 0x140c66980
//
// MagicCaster::PrepareSound: looks up the sound the current spell makes for one
// of the magic system's sound ids, releases the handle the caster kept for that
// id, and starts the sound on the caster's reference so it follows it.
//
// Only the engine types this function touches are declared below, with the
// layouts the pack gives and the virtual tables of the executable.

namespace MagicSystem
{
enum SoundID
{
	kSoundID_None = 0
};
}

class NiAVObject;
class BGSSoundDescriptorForm;
class EffectSetting;
class MagicTarget;
class TESObjectREFR;

// The interface the audio manager starts a sound from. The per-playback data it
// can carry along is nested in it.
class BSISoundDescriptor
{
public:
	struct ExtraResolutionData;

	virtual void Reserved00();
	virtual void Reserved01();
	virtual void Reserved02();
};

// A running sound: the handle id plus its flags.
class BSSoundHandle
{
public:
	bool Release(bool abFadeOut);
	void SetObjectToFollow(NiAVObject* apObject);

	uint32_t uiHandle;   // +0
	uint32_t uiFlags;    // +4
};

// The audio manager. Only the one query this function makes is declared.
class BSAudioManager
{
public:
	float GetListenerDistance(const NiPoint3& arPosition) const;
	bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor,
	                    float afDistance, unsigned int auiType, BSISoundDescriptor::ExtraResolutionData* apExtraData);
};

// BSAudioManager::QPlatformInstance
BSAudioManager* FUN_141ac9a70();

// The header every game object starts with: the virtual table, the form id, the
// type and flags, and the file the form came from.
class TESForm
{
public:
	virtual void Reserved00();
	virtual void Reserved01();
	virtual void Reserved02();

	uint32_t m_formID;        // +8
	uint32_t m_formType;      // +0xc
	uint32_t m_formFlags;     // +0x10
	void*    m_pParentFile;   // +0x18
};

// A sound descriptor that is also a form: the descriptor interface sits after
// the form header.
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
};

// The magic item's effect setting; its sound table is what PrepareSound reads.
class EffectSetting
{
public:
	BGSSoundDescriptorForm* GetSound(MagicSystem::SoundID aeID) const;
};

// The spell being cast.
class MagicItem
{
public:
	EffectSetting* GetAVEffect();
};

// The engine's dynamic array: the allocator's block comes first, the element
// count last. Only the element access this function makes is declared here; the
// shared header owns the allocator and the count.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// A pointer handle the caster keeps for its desired target.
struct BSPointerHandle
{
	uint64_t m_handle;
};

// A reference in the world. The table is walked by the reference's own
// interface; the node accessor this function calls sits at 0x460, and the
// position its 3D is measured from at 0xd0.
class TESObjectREFR
{
public:
	virtual void Reserved000();
	virtual void Reserved001();
	virtual void Reserved002();
	virtual void Reserved003();
	virtual void Reserved004();
	virtual void Reserved005();
	virtual void Reserved006();
	virtual void Reserved007();
	virtual void Reserved008();
	virtual void Reserved009();
	virtual void Reserved010();
	virtual void Reserved011();
	virtual void Reserved012();
	virtual void Reserved013();
	virtual void Reserved014();
	virtual void Reserved015();
	virtual void Reserved016();
	virtual void Reserved017();
	virtual void Reserved018();
	virtual void Reserved019();
	virtual void Reserved020();
	virtual void Reserved021();
	virtual void Reserved022();
	virtual void Reserved023();
	virtual void Reserved024();
	virtual void Reserved025();
	virtual void Reserved026();
	virtual void Reserved027();
	virtual void Reserved028();
	virtual void Reserved029();
	virtual void Reserved030();
	virtual void Reserved031();
	virtual void Reserved032();
	virtual void Reserved033();
	virtual void Reserved034();
	virtual void Reserved035();
	virtual void Reserved036();
	virtual void Reserved037();
	virtual void Reserved038();
	virtual void Reserved039();
	virtual void Reserved040();
	virtual void Reserved041();
	virtual void Reserved042();
	virtual void Reserved043();
	virtual void Reserved044();
	virtual void Reserved045();
	virtual void Reserved046();
	virtual void Reserved047();
	virtual void Reserved048();
	virtual void Reserved049();
	virtual void Reserved050();
	virtual void Reserved051();
	virtual void Reserved052();
	virtual void Reserved053();
	virtual void Reserved054();
	virtual void Reserved055();
	virtual void Reserved056();
	virtual void Reserved057();
	virtual void Reserved058();
	virtual void Reserved059();
	virtual void Reserved060();
	virtual void Reserved061();
	virtual void Reserved062();
	virtual void Reserved063();
	virtual void Reserved064();
	virtual void Reserved065();
	virtual void Reserved066();
	virtual void Reserved067();
	virtual void Reserved068();
	virtual void Reserved069();
	virtual void Reserved070();
	virtual void Reserved071();
	virtual void Reserved072();
	virtual void Reserved073();
	virtual void Reserved074();
	virtual void Reserved075();
	virtual void Reserved076();
	virtual void Reserved077();
	virtual void Reserved078();
	virtual void Reserved079();
	virtual void Reserved080();
	virtual void Reserved081();
	virtual void Reserved082();
	virtual void Reserved083();
	virtual void Reserved084();
	virtual void Reserved085();
	virtual void Reserved086();
	virtual void Reserved087();
	virtual void Reserved088();
	virtual void Reserved089();
	virtual void Reserved090();
	virtual void Reserved091();
	virtual void Reserved092();
	virtual void Reserved093();
	virtual void Reserved094();
	virtual void Reserved095();
	virtual void Reserved096();
	virtual void Reserved097();
	virtual void Reserved098();
	virtual void Reserved099();
	virtual void Reserved100();
	virtual void Reserved101();
	virtual void Reserved102();
	virtual void Reserved103();
	virtual void Reserved104();
	virtual void Reserved105();
	virtual void Reserved106();
	virtual void Reserved107();
	virtual void Reserved108();
	virtual void Reserved109();
	virtual void Reserved110();
	virtual void Reserved111();
	virtual void Reserved112();
	virtual void Reserved113();
	virtual void Reserved114();
	virtual void Reserved115();
	virtual void Reserved116();
	virtual void Reserved117();
	virtual void Reserved118();
	virtual void Reserved119();
	virtual void Reserved120();
	virtual void Reserved121();
	virtual void Reserved122();
	virtual void Reserved123();
	virtual void Reserved124();
	virtual void Reserved125();
	virtual void Reserved126();
	virtual void Reserved127();
	virtual void Reserved128();
	virtual void Reserved129();
	virtual void Reserved130();
	virtual void Reserved131();
	virtual void DetachHavok();
	virtual void InitHavok();
	virtual NiAVObject* Load3D(bool abBackground);
	virtual void Release3DRelatedData();
	virtual void Set3D(NiAVObject* apNode, bool abBackground);
	virtual bool ShouldBackgroundClone() const;
	virtual void Reserved138();
	virtual NiAVObject* Get3D() const;
	virtual NiAVObject* Get3D(bool abBackground) const;
};

// The position a reference's 3D sits at; the members before it are not part of
// what this function reads.
inline NiPoint3& PositionOf(TESObjectREFR* apRefr)
{
	return *(NiPoint3*)((char*)apRefr + 0xd0);
}

class MagicCaster
{
public:
	virtual ~MagicCaster();
	virtual void Update(float afTime);
	virtual void Reserved02();
	virtual MagicTarget* FindTouchTarget();
	virtual void RequestCastImpl();
	virtual void Reserved05();
	virtual void StartReadyImpl();
	virtual void Reserved07();
	virtual void Reserved08();
	virtual void Reserved09();
	virtual void Reserved10();
	virtual void Reserved11();
	virtual TESObjectREFR* GetCasterRefr();
	virtual void PrepareSound(MagicSystem::SoundID aeID, MagicItem* apSpell);

	BSTArray<BSSoundHandle, BSTArrayHeapAllocator> hSounds;   // +8
	BSPointerHandle hDesiredTarget;                           // +0x20
	MagicItem* pCurrentSpell;                                 // +0x28
};

void MagicCaster::PrepareSound(MagicSystem::SoundID aeID, MagicItem* apSpell)
{
	MagicItem* pSpell = apSpell ? apSpell : pCurrentSpell;
	EffectSetting* pEffect = pSpell ? pSpell->GetAVEffect() : NULL;
	BGSSoundDescriptorForm* pSound = pEffect ? pEffect->GetSound(aeID) : NULL;

	BSSoundHandle& hSound = hSounds[aeID];
	hSound.Release(true);

	TESObjectREFR* pRefr = GetCasterRefr();
	if (pSound && pRefr)
	{
		float fDistance = FUN_141ac9a70()->GetListenerDistance(PositionOf(pRefr));
		FUN_141ac9a70()->GetSoundHandle(hSound, *pSound, fDistance, 0, NULL);
		hSound.SetObjectToFollow(pRefr->Get3D());
	}
}
}   // namespace f4m_140c66980

// @f4 0x140c66a70
namespace f4m_140c66a70 {
// One stored element (8 bytes).  src: reasoned name
struct Element {
    char bytes[8];
};

// The object returned by the owner's getter.  src: reasoned name
struct Value {
    char pad00[0xD0];
    char fieldD0;  // +0xD0
};

// The owner with the two virtual slots.  src: reasoned name
struct Owner {
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual Value* Get();                 // slot 0x60
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Reset(uint32_t index, int zero);  // slot 0xE0
    Element* elements;  // +0x08
};

// Tests the element.  src: reasoned name
extern "C" bool FUN_141ac81f0(Element* element);

// Tests the element's state.  src: reasoned name
extern "C" bool FUN_141ac8150(Element* element);

// Releases the element's state.  src: reasoned name
extern "C" void FUN_141ac8110(Element* element);

// Binds the value's payload to the element.  src: reasoned name
extern "C" void FUN_141ac8680(Element* element, void* payload);

// Finishes the element.  src: reasoned name
extern "C" void FUN_141ac8040(Element* element);

// Refreshes the element at the index.  src: reasoned name
void FUN_140c66a70(Owner* self, uint32_t index)
{
    Element* element = &self->elements[index];

    if (!FUN_141ac81f0(element))
        self->Reset(index, 0);

    if (FUN_141ac81f0(element))
    {
        if (FUN_141ac8150(element))
            FUN_141ac8110(element);

        Value* value = self->Get();
        FUN_141ac8680(element, &value->fieldD0);
        FUN_141ac8040(element);
    }
}
}   // namespace f4m_140c66a70

// @f4 0x140c66b20
namespace f4m_140c66b20 {
struct IndexedHandles {
    uintptr_t header;
    uint64_t* handles;
};

extern bool FUN_141ac81f0(const uint64_t* handle);
extern bool FUN_141ac88c0(uint64_t* handle, bool release);

void FUN_140c66b20(IndexedHandles* table, uint32_t index)
{
    if (FUN_141ac81f0(&table->handles[index])) {
        FUN_141ac88c0(&table->handles[index], true);
    }
}
}   // namespace f4m_140c66b20

// @f4 0x140c66b90
namespace f4m_140c66b90 {
void FUN_140c66a70(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c66b90(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint32_t*>((arg0 + 0x30)) = 2;
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[5](arg0);
    if (result2 != 0) {
        FUN_140c66a70(arg0, 1);
    }
}
}   // namespace f4m_140c66b90

// @f4 0x140c66bd0
namespace f4m_140c66bd0 {
void FUN_140c66a70(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c66bd0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint32_t*>((arg0 + 0x30)) = 3;
    (*reinterpret_cast<void (***)(char*)>(arg0))[6](arg0);
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 + 0x30));
    if (value3 == 3) {
        FUN_140c66a70(arg0, 2);
    }
}
}   // namespace f4m_140c66bd0

// @f4 0x140c66c10
namespace f4m_140c66c10 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c66c10(char* arg0)
{
    *reinterpret_cast<uint32_t*>((arg0 + 0x30)) = 4;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x28));
    char* value2 = *reinterpret_cast<char**>(value1);
    uint32_t result3 = (*reinterpret_cast<uint32_t (***)(char*)>(value1))[105](value1);
    if (result3 == 2) {
        *reinterpret_cast<uint32_t*>((arg0 + 0x44)) = 0;
    }
    char* value4 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*)>(arg0))[7](arg0);
}
}   // namespace f4m_140c66c10

// @f4 0x140c66dd0
namespace f4m_140c66dd0 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t);

void FUN_140c66dd0(int64_t *argument1,uint32_t *argument2,int64_t argument3)



{

  int64_t value1;

  

  if (argument3 == 0) {

    argument3 = (*reinterpret_cast<const StoredCallback1*>((*argument1 + 0x70)))((uint64_t)(argument1), (uint64_t)(0));

  }

  value1 = (*reinterpret_cast<const StoredCallback2*>((*argument1 + 0x78)))((uint64_t)(argument1));

  if (value1 != 0) {

    *argument2 = *(uint32_t *)(value1 + 0xa0);

    argument2[1] = *(uint32_t *)(value1 + 0xa4);

    argument2[2] = *(uint32_t *)(value1 + 0xa8);

    return;

  }

  if (argument3 != 0) {

    *argument2 = *(uint32_t *)(argument3 + 0xd0);

    argument2[1] = *(uint32_t *)(argument3 + 0xd4);

    argument2[2] = *(uint32_t *)(argument3 + 0xd8);

  }

  return;

}
}   // namespace f4m_140c66dd0
