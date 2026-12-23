// src/f4staging/f4blk_141c20000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141c25000
namespace f4m_141c25000 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a910;

class NiBlendTransformInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendTransformInterpolator::GetRTTI() const
{
    return &DAT_145c0a910;
}
}   // namespace f4m_141c25000

// @f4 0x141c25060
namespace f4m_141c25060 {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

void FUN_141c25060(Vector4* object, float x, float y, float z, float w)
{
    object->x = x;
    object->y = y;
    object->w = w;
    object->z = z;
}
}   // namespace f4m_141c25060

// @f4 0x141c25080
namespace f4m_141c25080 {
// src: PC_PDB_2019 0x141c25080
class NiObjectNET;

class NiInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, float& kValue);
};

class NiBlendInterpolator : public NiInterpolator
{
};

class NiBlendTransformInterpolator : public NiBlendInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue);
};

// src: PC_PDB_2019 0x141c25080
bool NiBlendTransformInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue)
{
    return NiInterpolator::Update(fTime, pkInterpTarget, kValue.x);
}
}   // namespace f4m_141c25080

// @f4 0x141c25090
namespace f4m_141c25090 {
void FUN_141c2bd80();

void FUN_141c25090(void)
{
    FUN_141c2bd80();
    return;
}
}   // namespace f4m_141c25090

// @f4 0x141c250a0
namespace f4m_141c250a0 {
void FUN_141c2bd70();

void FUN_141c250a0(void)
{
    FUN_141c2bd70();
    return;
}
}   // namespace f4m_141c250a0

// @f4 0x141c250b0
namespace f4m_141c250b0 {
void FUN_141c2bd60();

void FUN_141c250b0(void)
{
    FUN_141c2bd60();
    return;
}
}   // namespace f4m_141c250b0

// @f4 0x141c250c0
namespace f4m_141c250c0 {
void FUN_141c2bd40();

void FUN_141c250c0(void)
{
    FUN_141c2bd40();
    return;
}
}   // namespace f4m_141c250c0

// @f4 0x141c251b0
namespace f4m_141c251b0 {
// The helper initializes the destination object before its slot is copied.  src: reasoned name from call graph
extern "C" void FUN_141c298c0(void* destination, void* source);

// Both arguments point at objects carrying a 32-bit slot at offset 0x48.
struct SlotHolder {
    char before[0x48];
    int slot;
};

// Copies the slot from the source object into the destination object.
int FUN_141c251b0(SlotHolder* source, SlotHolder* destination) {
    FUN_141c298c0(source, destination);
    int value = source->slot;
    destination->slot = value;
    return value;
}
}   // namespace f4m_141c251b0

// @f4 0x141c251e0
namespace f4m_141c251e0 {
// Reads a float blend interpolator: its base data, then its value.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// Gamebryo's base object (only its size matters here).
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual size_t DoRead(void* buffer, size_t bytes);           // src: CommonLibF4 NiBinaryStream.h, slot 05
    virtual size_t DoWrite(const void* buffer, size_t bytes);    // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Reads the bytes and advances the stream's position by what was read.
    void Read(void* buffer, size_t bytes) { absoluteCurrentPos += DoRead(buffer, bytes); }

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiBlendInterpolator)
class NiBlendInterpolator : public NiObject
{
public:
    void FUN_141c29a90(NiStream& stream);   // NiBlendInterpolator::LoadBinary, the base class's own

    unsigned char unknown010[0x38];
};

// src: RTTI (NiBlendFloatInterpolator); the value as the NIF format names it (NifTools nif.xml).
class NiBlendFloatInterpolator : public NiBlendInterpolator
{
public:
    void FUN_141c251e0(NiStream& stream);

    float value;
};

void NiBlendFloatInterpolator::FUN_141c251e0(NiStream& stream)
{
    NiBlendInterpolator::FUN_141c29a90(stream);
    stream.istr->Read(&value, sizeof(value));
}
}   // namespace f4m_141c251e0

// @f4 0x141c25230
namespace f4m_141c25230 {
void FUN_141c29d10();

void FUN_141c25230(void)
{
    FUN_141c29d10();
    return;
}
}   // namespace f4m_141c25230

// @f4 0x141c25240
namespace f4m_141c25240 {
void FUN_141c29d20();

void FUN_141c25240(void)
{
    FUN_141c29d20();
    return;
}
}   // namespace f4m_141c25240

// @f4 0x141c25250
namespace f4m_141c25250 {
// Writes a float blend interpolator: its base data, then its value.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// Gamebryo's base object (only its size matters here).
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual size_t DoRead(void* buffer, size_t bytes);           // src: CommonLibF4 NiBinaryStream.h, slot 05
    virtual size_t DoWrite(const void* buffer, size_t bytes);    // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Reads the bytes and advances the stream's position by what was read.
    void Read(void* buffer, size_t bytes) { absoluteCurrentPos += DoRead(buffer, bytes); }

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiBlendInterpolator)
class NiBlendInterpolator : public NiObject
{
public:
    void FUN_141c29da0(NiStream& stream);   // NiBlendInterpolator::SaveBinary, the base class's own

    unsigned char unknown010[0x38];
};

// src: RTTI (NiBlendFloatInterpolator); the value as the NIF format names it (NifTools nif.xml).
class NiBlendFloatInterpolator : public NiBlendInterpolator
{
public:
    void FUN_141c25250(NiStream& stream);

    float value;
};

void NiBlendFloatInterpolator::FUN_141c25250(NiStream& stream)
{
    NiBlendInterpolator::FUN_141c29da0(stream);
    stream.ostr->Write(&value, sizeof(value));
}
}   // namespace f4m_141c25250

// @f4 0x141c253a0
namespace f4m_141c253a0 {
uint64_t FUN_141c2a960();

extern unsigned char DAT_142e1e388[];
extern float DAT_142e1f30c;

uint64_t FUN_141c253a0(uint64_t arg1)
{
    FUN_141c2a960();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e1e388);
    const float value3 = DAT_142e1f30c;
    *reinterpret_cast<float*>(arg1 + 0x48) = value3;
    return arg1;
}
}   // namespace f4m_141c253a0

// @f4 0x141c253e0
namespace f4m_141c253e0 {
class NiObjectNET;

// src: RTTI (.?AVNiBlendFloatInterpolator@@, a NiBlendInterpolator); fields from this function, names from the modding community (Gamebryo)
struct NiBlendFloatInterpolatorUpdateView {
    void* vtable;
    void* unk08;
    float lastTime;          // 10
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t interpCount;     // 1A
};

bool FUN_141c254d0(NiBlendFloatInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, float& value);  // StoreSingleValue
void FUN_141c2a4c0(NiBlendFloatInterpolatorUpdateView* interpolator);                                                  // NiBlendInterpolator::ComputeNormalizedWeights
bool FUN_141c25560(NiBlendFloatInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, float& value);  // BlendValues

// src: modding community (NiInterpolator::Update, slot 44, overridden by NiBlendFloatInterpolator) and RTTI. One interpolator
// stores its value directly; several are weighted and blended; the time is remembered either way.
bool Update(NiBlendFloatInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, float& value)
{
    bool result = false;
    if (interpolator->interpCount == 1) {
        result = FUN_141c254d0(interpolator, time, target, value);
    } else if (interpolator->interpCount > 0) {
        FUN_141c2a4c0(interpolator);
        result = FUN_141c25560(interpolator, time, target, value);
    }
    interpolator->lastTime = time;
    return result;
}
}   // namespace f4m_141c253e0

// @f4 0x141c25460
namespace f4m_141c25460 {
class NiBlendFloatInterpolator;

bool FUN_141c25460(const NiBlendFloatInterpolator*)
{
    return true;
}
}   // namespace f4m_141c25460

// @f4 0x141c25470
namespace f4m_141c25470 {
uint64_t FUN_141c2aaa0();

extern unsigned char DAT_142e1e388[];
extern float DAT_142e1f30c;

uint64_t FUN_141c25470(uint64_t arg1)
{
    FUN_141c2aaa0();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e1e388);
    const float value3 = DAT_142e1f30c;
    *reinterpret_cast<float*>(arg1 + 0x48) = value3;
    return arg1;
}
}   // namespace f4m_141c25470

// @f4 0x141c254b0
namespace f4m_141c254b0 {
// FUN_141c254b0: calls virtual function 47 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c254b0 {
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

struct Object_141c254b0 {
    uint64_t unk00;  // 00

    void FUN_141c254b0(Inner_141c254b0* a_object);
};

void Object_141c254b0::FUN_141c254b0(Inner_141c254b0* a_object)
{
    a_object->Unk2F();
}
}   // namespace f4m_141c254b0

// @f4 0x141c256d0
namespace f4m_141c256d0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c252f0();

void FUN_141c256d0(void)
{
    FUN_141c252f0();
    return;
}
}   // namespace f4m_141c256d0

// @f4 0x141c256f0
namespace f4m_141c256f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c2a070(void*, int);

void* FUN_141c256f0(void* apArg1, int apArg2)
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
}   // namespace f4m_141c256f0

// @f4 0x141c25750
namespace f4m_141c25750 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a920;

class NiBlendFloatInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendFloatInterpolator::GetRTTI() const
{
    return &DAT_145c0a920;
}
}   // namespace f4m_141c25750

// @f4 0x141c25760
namespace f4m_141c25760 {
void FUN_141c2bd80();

void FUN_141c25760(void)
{
    FUN_141c2bd80();
    return;
}
}   // namespace f4m_141c25760

// @f4 0x141c25770
namespace f4m_141c25770 {
void FUN_141c2bd70();

void FUN_141c25770(void)
{
    FUN_141c2bd70();
    return;
}
}   // namespace f4m_141c25770

// @f4 0x141c25780
namespace f4m_141c25780 {
void FUN_141c2bd90();

void FUN_141c25780(void)
{
    FUN_141c2bd90();
    return;
}
}   // namespace f4m_141c25780

// @f4 0x141c25790
namespace f4m_141c25790 {
void FUN_141c2bd60();

void FUN_141c25790(void)
{
    FUN_141c2bd60();
    return;
}
}   // namespace f4m_141c25790

// @f4 0x141c257a0
namespace f4m_141c257a0 {
void FUN_141c2bd40();

void FUN_141c257a0(void)
{
    FUN_141c2bd40();
    return;
}
}   // namespace f4m_141c257a0

// @f4 0x141c257b0
namespace f4m_141c257b0 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e1e598[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void FUN_141c553b0(void* mem);
void FUN_141c54f00(void* self, void* prop, void* arg);
}

struct _141c257b0_Tls {
    uint32_t prev;
    _141c257b0_Tls(uint32_t v) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = v;
    }
    ~_141c257b0_Tls() {
        DAT_146a8c9c0 = prev;
    }
};

struct _141c257b0_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty_141c257b0(void* self, void* arg) {
    _141c257b0_Tls guard(0x74);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    _141c257b0_Obj* obj = (_141c257b0_Obj*)FUN_141b0efd0(DAT_1438cc980, 0x60, 0, false);
    if (obj) {
        FUN_141c553b0(obj);
        obj->vtbl = DAT_142e1e598;
    } else {
        obj = 0;
    }
    FUN_141c54f00(self, obj, arg);
    return obj;
}
}   // namespace f4m_141c257b0

// @f4 0x141c25890
namespace f4m_141c25890 {
void FUN_141c54f40();

void FUN_141c25890(void)
{
    FUN_141c54f40();
    return;
}
}   // namespace f4m_141c25890

// @f4 0x141c258a0
namespace f4m_141c258a0 {
void FUN_141c54f80();

void FUN_141c258a0(void)
{
    FUN_141c54f80();
    return;
}
}   // namespace f4m_141c258a0

// @f4 0x141c258b0
namespace f4m_141c258b0 {
void FUN_141c54f90();

void FUN_141c258b0(void)
{
    FUN_141c54f90();
    return;
}
}   // namespace f4m_141c258b0

// @f4 0x141c258c0
namespace f4m_141c258c0 {
void FUN_141c54fe0();

void FUN_141c258c0(void)
{
    FUN_141c54fe0();
    return;
}
}   // namespace f4m_141c258c0

// @f4 0x141c258d0
namespace f4m_141c258d0 {
void FUN_141c55020();

void FUN_141c258d0(void)
{
    FUN_141c55020();
    return;
}
}   // namespace f4m_141c258d0

// @f4 0x141c258e0
namespace f4m_141c258e0 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_142e1e598[];
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void FUN_141c553b0(void* obj);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

struct AutoTag_141c258e0 {
    uint32_t prev;
    AutoTag_141c258e0(uint32_t v) {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }
    ~AutoTag_141c258e0() {
        DAT_146a8c9c0 = prev;
    }
};

struct CreatedObj_141c258e0 {
    void* vtbl;
};

static inline void* GetMemMgr_141c258e0() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a NiFloatExtraDataController instance under TLS tag 0x74.
// src: reasoned name
void* Create_NiFloatExtraDataController_141c258e0()
{
    AutoTag_141c258e0 guard(0x74);
    CreatedObj_141c258e0* obj = (CreatedObj_141c258e0*)FUN_141b0efd0(GetMemMgr_141c258e0(), 0x60, 0, false);
    if (obj) {
        FUN_141c553b0(obj);
        obj->vtbl = DAT_142e1e598;
        return obj;
    }
    return 0;
}
}   // namespace f4m_141c258e0

// @f4 0x141c25990
namespace f4m_141c25990 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e1e598[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c25990();
};
// Base class constructor.
void FUN_141c55350(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c25990()
{
    FUN_141c55350(this);
    vftable = DAT_142e1e598;
    return this;
}
}   // namespace f4m_141c25990

// @f4 0x141c259c0
namespace f4m_141c259c0 {
class NiObjectNET;

// src: Gamebryo (NiInterpolator: slot 44 Update for a float, slot 57 IsFloatValueSupported)
class NiFloatExtraInterpolator {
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
    virtual bool v44(float time, NiObjectNET* target, float* value);
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual bool v57();
};

// src: modding community (NiFloatExtraData: the value at +0x18)
struct NiFloatExtraDataView {
    uint8_t unk00[0x18];
    float value;   // 18
};

// src: RTTI (.?AVNiFloatExtraDataController@@, an NiTimeController); the fields this function uses
struct NiFloatExtraDataControllerView {
    uint8_t unk00[0x10];
    uint16_t flags;                         // 10 (bit 5: use the fixed time)
    uint8_t unk12[0x1e];
    float lastTime;                         // 30
    uint8_t unk34[4];
    NiObjectNET* target;                    // 38
    uint8_t unk40[8];
    NiFloatExtraInterpolator* interpolator; // 48
    uint8_t unk50[8];
    NiFloatExtraDataView* data;             // 58

    bool TestFlag(uint32_t bit) const throw() { return (flags >> bit) & 1; }
};

extern float DAT_142e1cc08;   // the fixed time
bool FUN_141c25c70(NiFloatExtraDataControllerView* controller, float time);   // NiTimeController::DontDoUpdate

// src: RTTI (slot 42 of NiFloatExtraDataController's vtable) and Gamebryo (Update): updates the extra data's float
// from the interpolator at the controller's time.
void Update(NiFloatExtraDataControllerView* controller, const float& time)
{
    if (controller->TestFlag(5)) {
        controller->lastTime = DAT_142e1cc08;
    } else if (FUN_141c25c70(controller, time)) {
        if (!controller->interpolator || !controller->interpolator->v57()) {
            return;
        }
    }
    if (controller->interpolator) {
        float value;
        if (controller->interpolator->v44(controller->lastTime, controller->target, &value) && controller->data) {
            controller->data->value = value;
        }
    }
}
}   // namespace f4m_141c259c0

// @f4 0x141c25a50
namespace f4m_141c25a50 {
struct Object;
struct Type1_58;

struct Object
{
	char pad00[0x58];
	Type1_58* p58;
};

struct Type1_58
{
	char pad00[0x18];
	float f18;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
void FUN_141c1df30(unsigned __int64, float);

void FUN_141c25a50(Object* apThis)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x30, 0, false);
	if (r1)
	{
	FUN_141c1df30(r1, apThis->p58->f18);
	return;
	}
}
}   // namespace f4m_141c25a50

// @f4 0x141c25ac0
namespace f4m_141c25ac0 {
struct NiRTTI {
    const char* name;
    const NiRTTI* baseRTTI;
};

extern const NiRTTI DAT_145c0a880;

class NiObject {
public:
    virtual ~NiObject();
    virtual void v01();
    virtual const NiRTTI* GetRTTI() const;
};

__forceinline bool IsKindOf(const NiRTTI* rtti, const NiRTTI* target) {
    for (; rtti; rtti = rtti->baseRTTI) {
        if (rtti == target) {
            return true;
        }
    }
    return false;
}

__forceinline NiObject* DynamicCast(NiObject* object) {
    if (!object) {
        return 0;
    }
    bool isKind = IsKindOf(object->GetRTTI(), &DAT_145c0a880);
    return isKind ? object : 0;
}

void FUN_141c1e040(NiObject* extraData, float value);

struct FloatInterpolatorData {
    uint8_t unk00[0x18];
    float value;
};

struct FloatExtraDataController {
    void FUN_141c25ac0(NiObject* target);

    uint8_t unk00[0x58];
    FloatInterpolatorData* data;
};

// Applies the controller's value to the target's float extra data.
void FloatExtraDataController::FUN_141c25ac0(NiObject* target) {
    FUN_141c1e040(DynamicCast(target), data->value);
}
}   // namespace f4m_141c25ac0

// @f4 0x141c25b30
namespace f4m_141c25b30 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* pool, int* state);
void* FUN_141b0efd0(MemoryManager* pool, int size, int flags, int reserved);
void FUN_141c253a0(void* slot, uint8_t flag, float value, uint8_t extra);

void FUN_141c25b30(void* object, uint32_t index, uint8_t flag, void* context, float value, uint8_t extra)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* slot = FUN_141b0efd0(&DAT_1438cc980, 0x50, 0, 0);
    if (slot != NULL)
        FUN_141c253a0(slot, flag, value, extra);
}
}   // namespace f4m_141c25b30

// @f4 0x141c25ba0
namespace f4m_141c25ba0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e1e598[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c25ba0();
};
// Base class constructor.
void FUN_141c553b0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c25ba0()
{
    FUN_141c553b0(this);
    vftable = DAT_142e1e598;
    return this;
}
}   // namespace f4m_141c25ba0

// @f4 0x141c25bd0
namespace f4m_141c25bd0 {
// FUN_141c25bd0: calls virtual function 47 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c25bd0 {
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

struct Object_141c25bd0 {
    uint64_t unk00;  // 00

    void FUN_141c25bd0(Inner_141c25bd0* a_object);
};

void Object_141c25bd0::FUN_141c25bd0(Inner_141c25bd0* a_object)
{
    a_object->Unk2F();
}
}   // namespace f4m_141c25bd0

// @f4 0x141c25bf0
namespace f4m_141c25bf0 {
void FUN_141c258e0();

void FUN_141c25bf0(void)
{
    FUN_141c258e0();
    return;
}
}   // namespace f4m_141c25bf0

// @f4 0x141c25c00
namespace f4m_141c25c00 {
void FUN_141c550a0();

void FUN_141c25c00(void)
{
    FUN_141c550a0();
    return;
}
}   // namespace f4m_141c25c00

// @f4 0x141c25c10
namespace f4m_141c25c10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c550a0(void*, int);

void* FUN_141c25c10(void* apArg1, int apArg2)
{
    FUN_141c550a0(apArg1, apArg2);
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
}   // namespace f4m_141c25c10

// @f4 0x141c25d00
namespace f4m_141c25d00 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a930;

class NiFloatExtraDataController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiFloatExtraDataController::GetRTTI() const
{
    return &DAT_145c0a930;
}
}   // namespace f4m_141c25d00

// @f4 0x141c25d10
namespace f4m_141c25d10 {
struct Self141c25d10 {
    void* f000; void* f008; void* f010;
    float value;
};

// src: reasoned - float accessor at offset 0x18
float FUN_141c25d10(Self141c25d10* self)
{
    return self->value;
}
}   // namespace f4m_141c25d10

// @f4 0x141c25d20
namespace f4m_141c25d20 {
struct Self141c25d20 {
    void* f000; void* f008; void* f010;
    float value;
};

// src: reasoned - float accessor at offset 0x18
void FUN_141c25d20(Self141c25d20* self, float value)
{
    self->value = value;
}
}   // namespace f4m_141c25d20

// @f4 0x141c25d30
namespace f4m_141c25d30 {
struct Object_141c25d30
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_141c25d30(const Object_141c25d30* object)
{
    return object->value;
}
}   // namespace f4m_141c25d30

// @f4 0x141c25d40
namespace f4m_141c25d40 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e1e7c8[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void FUN_141c55830(void* mem);
void FUN_141c55660(void* self, void* prop, void* arg);
}

struct _141c25d40_Tls {
    uint32_t prev;
    _141c25d40_Tls(uint32_t v) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = v;
    }
    ~_141c25d40_Tls() {
        DAT_146a8c9c0 = prev;
    }
};

struct _141c25d40_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty_141c25d40(void* self, void* arg) {
    _141c25d40_Tls guard(0x74);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    _141c25d40_Obj* obj = (_141c25d40_Obj*)FUN_141b0efd0(DAT_1438cc980, 0x50, 0, false);
    if (obj) {
        FUN_141c55830(obj);
        obj->vtbl = DAT_142e1e7c8;
    } else {
        obj = 0;
    }
    FUN_141c55660(self, obj, arg);
    return obj;
}
}   // namespace f4m_141c25d40

// @f4 0x141c25e20
namespace f4m_141c25e20 {
void FUN_141c55670();

void FUN_141c25e20(void)
{
    FUN_141c55670();
    return;
}
}   // namespace f4m_141c25e20

// @f4 0x141c25e30
namespace f4m_141c25e30 {
void FUN_141c55680();

void FUN_141c25e30(void)
{
    FUN_141c55680();
    return;
}
}   // namespace f4m_141c25e30

// @f4 0x141c25e40
namespace f4m_141c25e40 {
void FUN_141c55690();

void FUN_141c25e40(void)
{
    FUN_141c55690();
    return;
}
}   // namespace f4m_141c25e40

// @f4 0x141c25e50
namespace f4m_141c25e50 {
void FUN_141c556a0();

void FUN_141c25e50(void)
{
    FUN_141c556a0();
    return;
}
}   // namespace f4m_141c25e50

// @f4 0x141c25e60
namespace f4m_141c25e60 {
void FUN_141c556b0();

void FUN_141c25e60(void)
{
    FUN_141c556b0();
    return;
}
}   // namespace f4m_141c25e60

// @f4 0x141c25e70
namespace f4m_141c25e70 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_142e1e7c8[];
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void FUN_141c55830(void* obj);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

struct AutoTag_141c25e70 {
    uint32_t prev;
    AutoTag_141c25e70(uint32_t v) {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }
    ~AutoTag_141c25e70() {
        DAT_146a8c9c0 = prev;
    }
};

struct CreatedObj_141c25e70 {
    void* vtbl;
};

static inline void* GetMemMgr_141c25e70() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a NiVisController instance under TLS tag 0x74.
// src: reasoned name
void* Create_NiVisController_141c25e70()
{
    AutoTag_141c25e70 guard(0x74);
    CreatedObj_141c25e70* obj = (CreatedObj_141c25e70*)FUN_141b0efd0(GetMemMgr_141c25e70(), 0x50, 0, false);
    if (obj) {
        FUN_141c55830(obj);
        obj->vtbl = DAT_142e1e7c8;
        return obj;
    }
    return 0;
}
}   // namespace f4m_141c25e70

// @f4 0x141c25f20
namespace f4m_141c25f20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e1e7c8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c25f20();
};
// Base class constructor.
void FUN_141c55830(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c25f20()
{
    FUN_141c55830(this);
    vftable = DAT_142e1e7c8;
    return this;
}
}   // namespace f4m_141c25f20

// @f4 0x141c25f50
namespace f4m_141c25f50 {
// src: Gamebryo (NiAVObject: slot 45 SetAppCulled; the flags word at +0x108, bit 0 app-culled)
class NiVisTarget {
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
    virtual void v45(bool culled);

    uint8_t unk008[0x100];
    uint64_t flags;   // 108
};

// src: Gamebryo (NiInterpolator: slot 45 Update for a bool, slot 57 IsBoolValueSupported)
class NiVisInterpolator {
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
    virtual bool v45(float time, NiVisTarget* target, bool* value);
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual bool v57();
};

// src: reasoned layout from this function: the update data (the time first, flags at +0x10)
struct NiVisUpdateData {
    float time;          // 00
    uint8_t unk04[0xc];
    uint32_t flags;      // 10 (bit 18: something became visible)
};

// src: RTTI (.?AVNiVisController@@, an NiTimeController); the fields this function uses
struct NiVisControllerView {
    uint8_t unk00[0x10];
    uint16_t flags;                   // 10 (bit 5: use the fixed time)
    uint8_t unk12[0x1e];
    float lastTime;                   // 30
    uint8_t unk34[4];
    NiVisTarget* target;              // 38
    uint8_t unk40[8];
    NiVisInterpolator* interpolator;  // 48

    bool TestFlag(uint32_t bit) const throw() { return (flags >> bit) & 1; }
};

extern float DAT_142e1cc08;   // the fixed time
bool FUN_141c25c70(NiVisControllerView* controller, float time);   // NiTimeController::DontDoUpdate

// src: RTTI (slot 42 of NiVisController's vtable) and Gamebryo (Update): shows or hides the target from the
// interpolator's value and flags the update data when a hidden target became visible.
void Update(NiVisControllerView* controller, NiVisUpdateData& data)
{
    if (controller->TestFlag(5)) {
        controller->lastTime = DAT_142e1cc08;
    } else if (FUN_141c25c70(controller, data.time)) {
        if (!controller->interpolator || !controller->interpolator->v57()) {
            return;
        }
    }
    if (controller->interpolator) {
        bool visible;
        if (controller->interpolator->v45(controller->lastTime, controller->target, &visible)) {
            NiVisTarget* target = controller->target;
            bool wasCulled = target->flags & 1;
            target->v45(!visible);
            if (wasCulled && visible) {
                data.flags |= 0x40000;
            }
        }
    }
}
}   // namespace f4m_141c25f50
