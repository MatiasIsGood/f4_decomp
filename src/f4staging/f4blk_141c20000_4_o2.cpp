// src/f4staging/f4blk_141c20000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c24250
namespace f4m_141c24250 {
extern bool DAT_145c0a8f8;
extern void FUN_141bba3c0(const char* typeName);
extern void FUN_141c30190();
extern void FUN_141bba410(void (*callback)());
extern unsigned DAT_145c0bc30;
extern unsigned DAT_145c0bc38;
extern unsigned DAT_145c0bc40;
extern unsigned DAT_145c0bc54;
extern unsigned DAT_145c0b838;
extern unsigned DAT_145c0bc5c;
extern unsigned DAT_145c0b82c;
extern unsigned DAT_145c0bc6c;
extern unsigned DAT_145c0bc74;
extern unsigned DAT_145c0bc7c;
extern unsigned DAT_145c0bc84;
extern unsigned DAT_145c0b880;
extern unsigned DAT_145c0b858;
extern unsigned DAT_145c0bc94;
extern unsigned DAT_145c0bc9c;
extern unsigned DAT_145c0bca4;
extern unsigned DAT_145c0bcac;
extern unsigned DAT_145c0bcb4;
extern unsigned DAT_145c0bcc4;
extern unsigned DAT_145c0bccc;
extern unsigned DAT_145c0bcd4;

void FUN_141c24250()
{
    if (!DAT_145c0a8f8)
        return;

    DAT_145c0a8f8 = false;
    FUN_141bba3c0("NiAlphaController");
    FUN_141bba3c0("NiBlendAccumTransformInterpolator");
    FUN_141bba3c0("NiBlendBoolInterpolator");
    FUN_141bba3c0("NiBlendColorInterpolator");
    FUN_141bba3c0("NiBlendFloatInterpolator");
    FUN_141bba3c0("NiBlendPoint3Interpolator");
    FUN_141bba3c0("NiBlendQuaternionInterpolator");
    FUN_141bba3c0("NiBlendTransformInterpolator");
    FUN_141bba3c0("NiBoolData");
    FUN_141bba3c0("NiBoolInterpolator");
    FUN_141bba3c0("NiBoolTimelineInterpolator");
    FUN_141bba3c0("NiBSplineBasisData");
    FUN_141bba3c0("NiBSplineData");
    FUN_141bba3c0("NiBSplineColorInterpolator");
    FUN_141bba3c0("NiBSplineCompColorInterpolator");
    FUN_141bba3c0("NiBSplineCompFloatInterpolator");
    FUN_141bba3c0("NiBSplineCompPoint3Interpolator");
    FUN_141bba3c0("NiBSplineCompTransformInterpolator");
    FUN_141bba3c0("NiBSplineFloatInterpolator");
    FUN_141bba3c0("NiBSplinePoint3Interpolator");
    FUN_141bba3c0("NiBSplineTransformInterpolator");
    FUN_141bba3c0("NiColorData");
    FUN_141bba3c0("NiColorExtraDataController");
    FUN_141bba3c0("NiColorInterpolator");
    FUN_141bba3c0("NiControllerManager");
    FUN_141bba3c0("NiControllerSequence");
    FUN_141bba3c0("NiFloatData");
    FUN_141bba3c0("NiFloatExtraDataController");
    FUN_141bba3c0("NiFloatInterpolator");
    FUN_141bba3c0("NiFloatsExtraDataController");
    FUN_141bba3c0("NiFloatsExtraDataPoint3Controller");
    FUN_141bba3c0("NiKeyframeController");
    FUN_141bba3c0("NiKeyframeData");
    FUN_141bba3c0("NiKeyframeManager");
    FUN_141bba3c0("NiLightColorController");
    FUN_141bba3c0("NiLightDimmerController");
    FUN_141bba3c0("NiLightRadiusController");
    FUN_141bba3c0("NiLookAtController");
    FUN_141bba3c0("NiLookAtInterpolator");
    FUN_141bba3c0("NiMaterialColorController");
    FUN_141bba3c0("NiMorphData");
    FUN_141bba3c0("NiMultiTargetTransformController");
    FUN_141bba3c0("NiPathController");
    FUN_141bba3c0("NiPathInterpolator");
    FUN_141bba3c0("NiPoint3Interpolator");
    FUN_141bba3c0("NiPosData");
    FUN_141bba3c0("NiQuaternionInterpolator");
    FUN_141bba3c0("NiRollController");
    FUN_141bba3c0("NiRotData");
    FUN_141bba3c0("NiSequence");
    FUN_141bba3c0("NiSequenceStreamHelper");
    FUN_141bba3c0("NiStringPalette");
    FUN_141bba3c0("NiTextKeyExtraData");
    FUN_141bba3c0("NiTransformController");
    FUN_141bba3c0("NiTransformData");
    FUN_141bba3c0("NiTransformInterpolator");
    FUN_141bba3c0("NiUVData");
    FUN_141bba3c0("NiVisController");
    FUN_141bba3c0("BSAnimNotes");
    FUN_141bba3c0("BSGrabIKNote");
    FUN_141bba3c0("BSLookIKNote");
    FUN_141bba3c0("BSRotAccumTransfInterpolator");
    FUN_141bba3c0("BSTreadTransfInterpolator");
    FUN_141bba3c0("BSBlendTreadTransfInterpolator");
    FUN_141bba3c0("BSMultiTargetTreadTransfController");
    FUN_141bba3c0("BSFrustumFOVController");
    FUN_141bba3c0("NiVisData");
    FUN_141bba410(FUN_141c30190);

    ++DAT_145c0bc30;
    ++DAT_145c0bc38;
    ++DAT_145c0bc40;
    ++DAT_145c0bc54;
    ++DAT_145c0b838;
    ++DAT_145c0bc5c;
    ++DAT_145c0b82c;
    ++DAT_145c0bc6c;
    ++DAT_145c0bc74;
    ++DAT_145c0bc7c;
    ++DAT_145c0bc84;
    ++DAT_145c0b880;
    ++DAT_145c0b858;
    ++DAT_145c0bc94;
    ++DAT_145c0bc9c;
    ++DAT_145c0bca4;
    ++DAT_145c0bcac;
    ++DAT_145c0bcb4;
    ++DAT_145c0bcc4;
    ++DAT_145c0bccc;
    ++DAT_145c0bcd4;
}
}   // namespace f4m_141c24250

// @f4 0x141c24620
namespace f4m_141c24620 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e1e178[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void FUN_141c2aaa0(void* mem);
void FUN_141c298c0(void* self, void* prop, void* arg);
}

struct _141c24620_Tls {
    uint32_t prev;
    _141c24620_Tls(uint32_t v) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = v;
    }
    ~_141c24620_Tls() {
        DAT_146a8c9c0 = prev;
    }
};

struct _141c24620_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty_141c24620(void* self, void* arg) {
    _141c24620_Tls guard(0x74);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    _141c24620_Obj* obj = (_141c24620_Obj*)FUN_141b0efd0(DAT_1438cc980, 0x48, 0, false);
    if (obj) {
        FUN_141c2aaa0(obj);
        obj->vtbl = DAT_142e1e178;
    } else {
        obj = 0;
    }
    FUN_141c298c0(self, obj, arg);
    return obj;
}
}   // namespace f4m_141c24620

// @f4 0x141c24700
namespace f4m_141c24700 {
void FUN_141c29a90();

void FUN_141c24700(void)
{
    FUN_141c29a90();
    return;
}
}   // namespace f4m_141c24700

// @f4 0x141c24710
namespace f4m_141c24710 {
void FUN_141c29d10();

void FUN_141c24710(void)
{
    FUN_141c29d10();
    return;
}
}   // namespace f4m_141c24710

// @f4 0x141c24720
namespace f4m_141c24720 {
void FUN_141c29d20();

void FUN_141c24720(void)
{
    FUN_141c29d20();
    return;
}
}   // namespace f4m_141c24720

// @f4 0x141c24730
namespace f4m_141c24730 {
void FUN_141c29da0();

void FUN_141c24730(void)
{
    FUN_141c29da0();
    return;
}
}   // namespace f4m_141c24730

// @f4 0x141c24740
namespace f4m_141c24740 {
unsigned char FUN_141c29f70();

bool FUN_141c24740()
{
    unsigned char result = FUN_141c29f70();
    return result != 0;
}
}   // namespace f4m_141c24740

// @f4 0x141c24760
namespace f4m_141c24760 {
class NiBlendInterpolator
{
public:
    virtual void vm00();
};

class NiBlendTransformInterpolator
{
public:
    virtual void vm00();
};

// Per-thread heap guard: .tls + 0x9c0 (template VA 0x146a8c9c0).
extern __declspec(thread) int DAT_146a8c9c0[1];

extern unsigned char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

void FUN_141b0f450(void* heap, unsigned int* state);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int align, unsigned int flags);
void FUN_141c2aaa0(void* self);

// The saved guard value kept in a holder object.
struct Holder
{
    int saved;
};

NiBlendTransformInterpolator* FUN_141c24760()
{
    Holder holder;
    holder.saved = DAT_146a8c9c0[0];
    DAT_146a8c9c0[0] = 0x74;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x48, 0, 0);
    if (mem != 0)
    {
        FUN_141c2aaa0(mem);
        ((NiBlendTransformInterpolator*)mem)
            ->NiBlendTransformInterpolator::NiBlendTransformInterpolator();
        DAT_146a8c9c0[0] = holder.saved;
        return (NiBlendTransformInterpolator*)mem;
    }
    DAT_146a8c9c0[0] = holder.saved;
    return 0;
}
}   // namespace f4m_141c24760

// @f4 0x141c24810
namespace f4m_141c24810 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_141c2a960(ConstructedObject* object);

extern const char DAT_142e1e178;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141c24810(ConstructedObject* object)
{
    FUN_141c2a960(object);
    object->vtable = &DAT_142e1e178;
    return object;
}
}   // namespace f4m_141c24810

// @f4 0x141c24840
namespace f4m_141c24840 {
class NiObjectNET;
struct NiQuatTransform;

// src: RTTI (.?AVNiBlendTransformInterpolator@@, a NiBlendInterpolator); fields from this function, names from the modding community (Gamebryo)
struct NiBlendTransformInterpolatorUpdateView {
    void* vtable;
    void* unk08;
    float lastTime;          // 10
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t interpCount;     // 1A
};

bool FUN_141c24930(NiBlendTransformInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuatTransform& value);  // StoreSingleValue
void FUN_141c2a4c0(NiBlendTransformInterpolatorUpdateView* interpolator);                                                  // NiBlendInterpolator::ComputeNormalizedWeights
bool FUN_141c24a40(NiBlendTransformInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuatTransform& value);  // BlendValues

// src: modding community (NiInterpolator::Update, slot 40, overridden by NiBlendTransformInterpolator) and RTTI. One interpolator
// stores its value directly; several are weighted and blended; the time is remembered either way.
bool Update(NiBlendTransformInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuatTransform& value)
{
    bool result = false;
    if (interpolator->interpCount == 1) {
        result = FUN_141c24930(interpolator, time, target, value);
    } else if (interpolator->interpCount > 0) {
        FUN_141c2a4c0(interpolator);
        result = FUN_141c24a40(interpolator, time, target, value);
    }
    interpolator->lastTime = time;
    return result;
}
}   // namespace f4m_141c24840

// @f4 0x141c248c0
namespace f4m_141c248c0 {
class NiBlendTransformInterpolator;

bool FUN_141c248c0(const NiBlendTransformInterpolator*)
{
    return true;
}
}   // namespace f4m_141c248c0

// @f4 0x141c248d0
namespace f4m_141c248d0 {
void FUN_141c298c0();

void FUN_141c248d0(void)
{
    FUN_141c298c0();
    return;
}
}   // namespace f4m_141c248d0

// @f4 0x141c248e0
namespace f4m_141c248e0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e1e178[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c248e0();
};
// Base class constructor.
void FUN_141c2aaa0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c248e0()
{
    FUN_141c2aaa0(this);
    vftable = DAT_142e1e178;
    return this;
}
}   // namespace f4m_141c248e0

// @f4 0x141c24910
namespace f4m_141c24910 {
// FUN_141c24910: calls virtual function 51 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c24910 {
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
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();  // 198
};

struct Object_141c24910 {
    uint64_t unk00;  // 00

    void FUN_141c24910(Inner_141c24910* a_object);
};

void Object_141c24910::FUN_141c24910(Inner_141c24910* a_object)
{
    a_object->Unk33();
}
}   // namespace f4m_141c24910

// @f4 0x141c24f60
namespace f4m_141c24f60 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c24760();

void FUN_141c24f60(void)
{
    FUN_141c24760();
    return;
}
}   // namespace f4m_141c24f60

// @f4 0x141c24f70
namespace f4m_141c24f70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c2a070(void*, int);

void* FUN_141c24f70(void* apArg1, int apArg2)
{
    FUN_141c2a070(apArg1, apArg2);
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
}   // namespace f4m_141c24f70
