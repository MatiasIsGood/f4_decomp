// src/f4staging/f4blk_142820000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142825230
namespace f4m_142825230 {
struct Object_142825230 {
    void* a;         // 00
    void* b;         // 08
    void* c;         // 10
    uint32_t d;      // 18
    float scale;     // 1C
    uint32_t e;      // 20
};

// Initializes to zero with a scale of 1.
Object_142825230* FUN_142825230(Object_142825230* object)
{
    *reinterpret_cast<uint64_t*>(&object->scale) = 0x3F800000;
    object->b = 0;
    object->c = 0;
    object->a = 0;
    object->d = 0;
    return object;
}
}   // namespace f4m_142825230

// @f4 0x142825260
namespace f4m_142825260 {
struct ShaderDefine {
    const char* name;
    const char* definition;
};
ShaderDefine* FUN_142825260(unsigned technique, ShaderDefine* defines)
{
    unsigned count = 0;
    switch (technique) {
    case 0:
        defines[count].name = "VERTLIT";
        defines[count++].definition = "";
        break;
    case 2:
        defines[count].name = "SLOPE";
        defines[count++].definition = "";
        break;
    case 3:
        defines[count].name = "VERTLIT";
        defines[count++].definition = "";
        defines[count].name = "SLOPE";
        defines[count++].definition = "";
        break;
    case 4:
        defines[count].name = "VERTLIT";
        defines[count++].definition = "";
        defines[count].name = "SLOPE";
        defines[count++].definition = "";
        defines[count].name = "BILLBOARD";
        defines[count++].definition = "";
        break;
    case 5:
        defines[count].name = "BILLBOARD";
        defines[count++].definition = "";
        break;
    case 6:
        defines[count].name = "SLOPE";
        defines[count++].definition = "";
        defines[count].name = "BILLBOARD";
        defines[count++].definition = "";
        break;
    case 7:
        defines[count].name = "VERTLIT";
        defines[count++].definition = "";
        defines[count].name = "SLOPE";
        defines[count++].definition = "";
        defines[count].name = "BILLBOARD";
        defines[count++].definition = "";
    case 8:
        defines[count].name = "RENDER_DEPTH";
        defines[count++].definition = "";
        break;
    }
    defines[count].name = 0;
    defines[count].definition = 0;
    return defines;
}
}   // namespace f4m_142825260

// @f4 0x142825470
namespace f4m_142825470 {
int FUN_142825470(int value)
{
    return value;
}
}   // namespace f4m_142825470

// @f4 0x142825480
namespace f4m_142825480 {
int FUN_142825480(int value)
{
    return value;
}
}   // namespace f4m_142825480

// @f4 0x142825490
namespace f4m_142825490 {
int FUN_142825490(void* self) { return 9; }
}   // namespace f4m_142825490

// @f4 0x142825580
namespace f4m_142825580 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0xf0];
	unsigned int uf0;
	unsigned int uf4;
};

struct Arg1
{
	char pad00[0xf0];
	unsigned int uf0;
	unsigned int uf4;
};

void FUN_1427cc240();

void FUN_142825580(Object* apThis, Arg1* apArg1)
{
	FUN_1427cc240();
	apArg1->uf0 = apThis->uf0;
	unsigned int v0 = apThis->uf4;
	apArg1->uf4 = v0;
}
}   // namespace f4m_142825580

// @f4 0x1428255c0
namespace f4m_1428255c0 {
void FUN_1427cc390();

void FUN_1428255c0(void)
{
    FUN_1427cc390();
    return;
}
}   // namespace f4m_1428255c0

// @f4 0x1428255d0
namespace f4m_1428255d0 {
void FUN_1427bb7c0();

void FUN_1428255d0(void)
{
    FUN_1427bb7c0();
    return;
}
}   // namespace f4m_1428255d0

// @f4 0x1428255e0
namespace f4m_1428255e0 {
void FUN_1427bb7d0();

void FUN_1428255e0(void)
{
    FUN_1427bb7d0();
    return;
}
}   // namespace f4m_1428255e0

// @f4 0x1428255f0
namespace f4m_1428255f0 {
void FUN_1427bb7e0();

void FUN_1428255f0(void)
{
    FUN_1427bb7e0();
    return;
}
}   // namespace f4m_1428255f0

// @f4 0x142825600
namespace f4m_142825600 {
bool FUN_142825600(const void* left, const void* right)
{
    return left == right;
}
}   // namespace f4m_142825600

// @f4 0x142825610
namespace f4m_142825610 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_1428256b0(void* obj);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag_142825610 {
    uint32_t prev;

    AutoTag_142825610(uint32_t v)
    {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }

    ~AutoTag_142825610()
    {
        DAT_146a8c9c0 = prev;
    }
};

static inline void* GetMemMgr_142825610()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and constructs a 0x138-byte object under TLS tag 0x3b.
// src: reasoned name
void* AllocWithTag_142825610()
{
    AutoTag_142825610 guard(0x3b);
    void* obj = FUN_141b0efd0(GetMemMgr_142825610(), 0x138, 0, false);
    if (obj) {
        return FUN_1428256b0(obj);
    }
    return 0;
}
}   // namespace f4m_142825610

// @f4 0x1428256a0
namespace f4m_1428256a0 {
// src: PC_PDB_2019 0x1428256a0
class NiStream;

class NiObjectNET
{
public:
    virtual void PostLinkObject(NiStream& kStream);
};

class BSLightingShaderProperty : public NiObjectNET
{
};

class BSGrassShaderProperty : public BSLightingShaderProperty
{
public:
    virtual void PostLinkObject(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x1428256a0
void BSGrassShaderProperty::PostLinkObject(NiStream& kStream)
{
    NiObjectNET::PostLinkObject(kStream);
}
}   // namespace f4m_1428256a0

// @f4 0x142825820
namespace f4m_142825820 {
int FUN_142825820(void* self) { return 4; }
}   // namespace f4m_142825820

// @f4 0x142825830
namespace f4m_142825830 {
// Globals holding the two stored float intervals.
extern "C" {
extern float DAT_146722d80;
extern float DAT_146722d84;
extern float DAT_146722d88;
extern float DAT_146722d8c;
}

// FUN_142825830: stores two float intervals (start, size) to globals.
// src: reasoned name from the store pattern and float bounds layout
void FUN_142825830(float a, float b, float c, float d)
{
    DAT_146722d80 = a;
    DAT_146722d84 = b - a;
    DAT_146722d8c = d - c;
    DAT_146722d88 = c;
}
}   // namespace f4m_142825830

// @f4 0x142825860
namespace f4m_142825860 {
void FUN_142825610();

void FUN_142825860(void)
{
    FUN_142825610();
    return;
}
}   // namespace f4m_142825860

// @f4 0x142825870
namespace f4m_142825870 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_142825870(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_142825870

// @f4 0x142825880
namespace f4m_142825880 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_142825880(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_142825880

// @f4 0x142825910
namespace f4m_142825910 {
extern void* DAT_1458d0800;

void FUN_1400ee6d0(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_142825910(void* context, void* const& item)
{
    FUN_1400ee6d0(DAT_1458d0800, item);
    return true;
}
}   // namespace f4m_142825910

// @f4 0x142825930
namespace f4m_142825930 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_142825930(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142825930

// @f4 0x142825960
namespace f4m_142825960 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142825790(void*, int);

void* FUN_142825960(void* apArg1, int apArg2)
{
    FUN_142825790(apArg1, apArg2);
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
}   // namespace f4m_142825960

// @f4 0x1428259c0
namespace f4m_1428259c0 {
struct NiRTTI;
extern const NiRTTI DAT_146722d90;

class BSGrassShaderProperty {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSGrassShaderProperty::GetRTTI() const
{
    return &DAT_146722d90;
}
}   // namespace f4m_1428259c0

// @f4 0x1428259d0
namespace f4m_1428259d0 {
struct Obj {
    char m_pad_0x0[0xf0];
    int m_value;
};

int FUN_1428259d0(Obj* self) { return self->m_value; }
}   // namespace f4m_1428259d0

// @f4 0x1428259e0
namespace f4m_1428259e0 {
// BSGrassShaderProperty: stand-in for the grass shader property whose 32-bit
// flag at offset 0xf0 this setter writes.  src: RTTI (class key), virtual slot 65.
class BSGrassShaderProperty {
public:
    void FUN_1428259e0(uint32_t value);

    uint64_t unk000;        // 0x000
    uint64_t unk008;        // 0x008
    uint64_t unk010;        // 0x010
    uint64_t unk018;        // 0x018
    uint64_t unk020;        // 0x020
    uint64_t unk028;        // 0x028
    uint64_t unk030;        // 0x030
    uint64_t unk038;        // 0x038
    uint64_t unk040;        // 0x040
    uint64_t unk048;        // 0x048
    uint64_t unk050;        // 0x050
    uint64_t unk058;        // 0x058
    uint64_t unk060;        // 0x060
    uint64_t unk068;        // 0x068
    uint64_t unk070;        // 0x070
    uint64_t unk078;        // 0x078
    uint64_t unk080;        // 0x080
    uint64_t unk088;        // 0x088
    uint64_t unk090;        // 0x090
    uint64_t unk098;        // 0x098
    uint64_t unk0A0;        // 0x0a0
    uint64_t unk0A8;        // 0x0a8
    uint64_t unk0B0;        // 0x0b0
    uint64_t unk0B8;        // 0x0b8
    uint64_t unk0C0;        // 0x0c0
    uint64_t unk0C8;        // 0x0c8
    uint64_t unk0D0;        // 0x0d0
    uint64_t unk0D8;        // 0x0d8
    uint64_t unk0E0;        // 0x0e0
    uint64_t unk0E8;        // 0x0e8
    uint32_t unk0F0;        // 0x0f0
};

void BSGrassShaderProperty::FUN_1428259e0(uint32_t value)
{
    unk0F0 = value;
}
}   // namespace f4m_1428259e0

// @f4 0x1428259f0
namespace f4m_1428259f0 {
// Always true (a trivial override).
bool FUN_1428259f0()
{
    return true;
}
}   // namespace f4m_1428259f0

// @f4 0x142825a00
namespace f4m_142825a00 {
struct RefObject_142825a00
{
    void* vtable;                              
    long refCount;                             
};

struct LightingMaterial_142825a00
{
    void* vtable;                              
    uint64_t unk08;                            
    uint64_t unk10;                            
    uint64_t unk18;                            
    uint64_t unk20;                            
    uint64_t unk28;                            
    uint64_t unk30;                            
    uint32_t unk38;                            
    uint32_t unk3c;                            
    uint32_t unk40;                            
    uint32_t unk44;                            
    RefObject_142825a00* unk48;                
    RefObject_142825a00* unk50;                
    RefObject_142825a00* unk58;                
    RefObject_142825a00* unk60;                
    uint64_t unk68;                            
    uint32_t unk70;                            
    uint32_t unk74;                            
    uint64_t unk78;                            
    uint64_t unk80;                            
    uint32_t unk88;                            
    uint32_t unk8c;                            
    uint32_t unk90;                            
    uint32_t unk94;                            
    uint32_t unk98;                            
    uint32_t unk9c;                            
    uint32_t unka0;                            
    uint32_t unka4;                            
    uint32_t unka8;                            
    uint32_t unkac;                            
    uint32_t unkb0;                            
    uint32_t unkb4;                            
    uint64_t unkb8;                            
};

extern "C" uint32_t DAT_143848c20;
extern "C" uint32_t DAT_143848c24;
extern "C" uint32_t DAT_143848c28;
extern "C" RefObject_142825a00* DAT_146542000;
extern "C" RefObject_142825a00* DAT_146541ff8;
extern "C" RefObject_142825a00* DAT_146541fa8;
extern "C" char DAT_143095dc8;

// src: PC_PDB_2019 0x142825a00
class BSLightingShaderMaterialBase;
extern "C" void FUN_14283ab50(void* material);
struct LightingMaterialCtor : LightingMaterial_142825a00 {};

class BSLightingShaderMaterialBase
{
public:
    BSLightingShaderMaterialBase();
};

BSLightingShaderMaterialBase::BSLightingShaderMaterialBase()
{
    LightingMaterial_142825a00* material = (LightingMaterial_142825a00*)this;
    FUN_14283ab50(material);
    material->vtable = &DAT_143095dc8;
    material->unk38 = DAT_143848c20;
    material->unk3c = DAT_143848c24;
    material->unk40 = DAT_143848c28;

    {
        material->unk48 = DAT_146542000;
        RefObject_142825a00* value = DAT_146542000;
        if (value)
            _InterlockedIncrement(&value->refCount);
        material->unk48 = value;
    }

    {
        material->unk50 = DAT_146541ff8;
        RefObject_142825a00* value = DAT_146541ff8;
        if (value)
            _InterlockedIncrement(&value->refCount);
        material->unk50 = value;
    }

    {
        material->unk58 = DAT_146541ff8;
        RefObject_142825a00* value = DAT_146541ff8;
        if (value)
            _InterlockedIncrement(&value->refCount);
        material->unk58 = value;
    }

    {
        material->unk60 = DAT_146541fa8;
        RefObject_142825a00* value = DAT_146541fa8;
        if (value)
            _InterlockedIncrement(&value->refCount);
        material->unk60 = value;
    }

    uint32_t* clampMode = &material->unk70;
    material->unk68 = 0;
    *clampMode = 3;
    material->unk78 = 0;
    material->unk88 = 0;
    material->unkac = 0;
    material->unkb0 = 0;
    material->unkb4 = 0;

    LightingMaterial_142825a00* result = material;
    material->unk80 = 0x3f800000;
    material->unk8c = 0x3f800000;
    material->unk90 = 0x40a00000;
    material->unk94 = 0xbf800000;
    material->unk98 = 0xbf800000;
    material->unk9c = 0xbf800000;
    material->unka0 = 0xbf800000;
    material->unka4 = 0xbf800000;
    material->unka8 = 0xbf800000;
    material->unkb8 = 0x3f800000;
}
}   // namespace f4m_142825a00

// @f4 0x142825b50
namespace f4m_142825b50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    Object2* m48; // +0x48
    Object3* m50; // +0x50
    Object4* m58; // +0x58
    Object5* m60; // +0x60
    Object7* m68; // +0x68
    uint8_t pad70[0x8];
    Object6* m78; // +0x78
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern unsigned char DAT_143095dc8[];
void FUN_14283aba0(void*);

void FUN_142825b50(Object* apArg1)
{
    apArg1->m0 = DAT_143095dc8;
    if (apArg1->m48 != 0)
    {
        Object2* value = apArg1->m48;
        apArg1->m48 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m50 != 0)
    {
        Object3* value3 = apArg1->m50;
        apArg1->m50 = 0;
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            value3->vf1();
        }
    }
    if (apArg1->m58 != 0)
    {
        Object4* value5 = apArg1->m58;
        apArg1->m58 = 0;
        if (_InterlockedDecrement((long*)&value5->m8) == 0)
        {
            value5->vf1();
        }
    }
    if (apArg1->m60 != 0)
    {
        Object5* value7 = apArg1->m60;
        apArg1->m60 = 0;
        if (_InterlockedDecrement((long*)&value7->m8) == 0)
        {
            value7->vf1();
        }
    }
    if (apArg1->m78 != 0)
    {
        Object6* value9 = apArg1->m78;
        if (_InterlockedDecrement((long*)&apArg1->m78->m8) == 0)
        {
            value9->vf1();
        }
    }
    if (apArg1->m68 != 0)
    {
        Object7* value11 = apArg1->m68;
        if (_InterlockedDecrement((long*)&apArg1->m68->m8) == 0)
        {
            value11->vf1();
        }
    }
    if (apArg1->m60 != 0)
    {
        Object5* value13 = apArg1->m60;
        if (_InterlockedDecrement((long*)&apArg1->m60->m8) == 0)
        {
            value13->vf1();
        }
    }
    if (apArg1->m58 != 0)
    {
        Object4* value15 = apArg1->m58;
        if (_InterlockedDecrement((long*)&apArg1->m58->m8) == 0)
        {
            value15->vf1();
        }
    }
    if (apArg1->m50 != 0)
    {
        Object3* value17 = apArg1->m50;
        if (_InterlockedDecrement((long*)&apArg1->m50->m8) == 0)
        {
            value17->vf1();
        }
    }
    if (apArg1->m48 != 0)
    {
        Object2* value19 = apArg1->m48;
        if (_InterlockedDecrement((long*)&apArg1->m48->m8) == 0)
        {
            value19->vf1();
        }
    }
    FUN_14283aba0(apArg1);
}
}   // namespace f4m_142825b50

// @f4 0x142825c70
namespace f4m_142825c70 {
// Copies a lighting material's members from another: the shader material's members, the five textures, the texture
// clamp mode and the texture set, then the material values, the wetness control values, the specular colour and the
// lighting values.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// Gamebryo's reference-counted base (after CommonLibF4 NiRefObject.h).
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    // src: CommonLibF4 NiRefObject.h
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t refCount;
};

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h).
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = _ptr;
        T* object = other._ptr;
        if (previous != object)
        {
            if (object)
                object->IncRefCount();
            _ptr = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* _ptr;
};

// src: RTTI (NiTexture, BSTextureSet)
class NiTexture : public NiRefObject
{
};

class BSTextureSet : public NiRefObject
{
};

// src: CommonLibF4 NiColor.h
class NiColor
{
public:
    float r;
    float g;
    float b;
};

// src: RTTI (BSShaderMaterial)
class BSShaderMaterial
{
public:
    virtual ~BSShaderMaterial();

    void FUN_14283ad60(const BSShaderMaterial* source);   // BSShaderMaterial::CopyMembers (src: PDB 1.10.155)

    uint8_t unknown008[0x30];
};

// src: RTTI (BSLightingShaderMaterialBase); the members as F4SE 0.6.23 NiMaterials.h names them.
class BSLightingShaderMaterialBase : public BSShaderMaterial
{
public:
    void CopyMembers(const BSShaderMaterial* source);

    NiColor kSpecularColor;                        // 38
    uint8_t unknown044[0x4];
    NiPointer<NiTexture> spDiffuseTexture;         // 48
    NiPointer<NiTexture> spNormalTexture;          // 50
    NiPointer<NiTexture> spRimSoftLightingTexture; // 58
    NiPointer<NiTexture> spSmoothnessSpecMaskTexture;  // 60
    NiPointer<NiTexture> spLookupTexture;          // 68
    uint32_t eTextureClampMode;                    // 70
    uint8_t unknown074[0x4];
    NiPointer<BSTextureSet> spTextureSet;          // 78
    float fMaterialAlpha;                          // 80
    float fRefractionPower;                        // 84
    float fSmoothness;                             // 88
    float fSpecularColorScale;                     // 8C
    float fFresnelPower;                           // 90
    float fWetnessControl_SpecScale;               // 94
    float fWetnessControl_SpecPowerScale;          // 98
    float fWetnessControl_SpecMin;                 // 9C
    float fWetnessControl_EnvMapScale;             // A0
    float fWetnessControl_FresnelPower;            // A4
    float fWetnessControl_Metalness;               // A8
    float fSubsurfaceLightRolloff;                 // AC
    float fRimLightPower;                          // B0
    float fBackLightPower;                         // B4
    float fLookupScale;                            // B8
    uint8_t unknown0BC[0x4];
};

// src: PDB 1.10.155 (function name)
void BSLightingShaderMaterialBase::CopyMembers(const BSShaderMaterial* source)
{
    BSShaderMaterial::FUN_14283ad60(source);
    const BSLightingShaderMaterialBase* other = static_cast<const BSLightingShaderMaterialBase*>(source);
    spDiffuseTexture = other->spDiffuseTexture;
    spNormalTexture = other->spNormalTexture;
    spRimSoftLightingTexture = other->spRimSoftLightingTexture;
    spSmoothnessSpecMaskTexture = other->spSmoothnessSpecMaskTexture;
    spLookupTexture = other->spLookupTexture;
    eTextureClampMode = other->eTextureClampMode;
    spTextureSet = other->spTextureSet;
    fMaterialAlpha = other->fMaterialAlpha;
    fSmoothness = other->fSmoothness;
    fFresnelPower = other->fFresnelPower;
    fWetnessControl_SpecScale = other->fWetnessControl_SpecScale;
    fWetnessControl_SpecPowerScale = other->fWetnessControl_SpecPowerScale;
    fWetnessControl_SpecMin = other->fWetnessControl_SpecMin;
    fWetnessControl_EnvMapScale = other->fWetnessControl_EnvMapScale;
    fWetnessControl_FresnelPower = other->fWetnessControl_FresnelPower;
    fWetnessControl_Metalness = other->fWetnessControl_Metalness;
    kSpecularColor = other->kSpecularColor;
    fSpecularColorScale = other->fSpecularColorScale;
    fRefractionPower = other->fRefractionPower;
    fSubsurfaceLightRolloff = other->fSubsurfaceLightRolloff;
    fRimLightPower = other->fRimLightPower;
    fBackLightPower = other->fBackLightPower;
    fLookupScale = other->fLookupScale;
}
}   // namespace f4m_142825c70

// @f4 0x142825e70
namespace f4m_142825e70 {
struct TextureSet;
struct TextureSetMethods {
    void* precedingMethods[41];
    const char* (*getPath)(const TextureSet*, uint32_t);
};
struct TextureSet { TextureSetMethods* methods; };
struct MaterialColor { float red, green, blue; };
struct BSLightingShaderMaterial {
    unsigned char materialBase[0x38];
    MaterialColor specular;
    void* loadedTextures[5];
    uint32_t textureFlags;
    TextureSet* textureSet;
    float alpha;
    float refractionPower;
    float smoothness;
    float specularMultiplier;
    float fresnelPower;
    float wetSpecularScale;
    float wetSpecularPower;
    float wetSpecularMinimum;
    float wetEnvironmentScale;
    float wetFresnelPower;
    float wetMetalness;
    float subsurfaceScale;
    float rimPower;
    float backLightPower;
    float grayscaleScale;
};
uint32_t FUN_14283ad90(const BSLightingShaderMaterial*, uint32_t, bool);
void FUN_141b10470(uint32_t*, const char*, uint32_t, uint32_t);
void FUN_141b10740(uint32_t*, const void*, uint32_t, uint32_t);

inline uint32_t Quantize(float value) {
    int32_t integral = static_cast<int32_t>(value);
    return static_cast<uint32_t>(static_cast<float>(integral + (value - integral >= 0.5f)));
}

inline void HashPath(uint32_t& hash, const TextureSet* textures, uint32_t slot) {
    const char* name = textures->methods->getPath(textures, slot);
    FUN_141b10470(&hash, name, 2, hash);
}

uint32_t FUN_142825e70(const BSLightingShaderMaterial* material, uint32_t seed, bool ignoreGrayscale) {
    uint32_t hash = FUN_14283ad90(material, seed, ignoreGrayscale);
    if (material->textureSet) {
        HashPath(hash, material->textureSet, 0);
        HashPath(hash, material->textureSet, 1);
        HashPath(hash, material->textureSet, 2);
        HashPath(hash, material->textureSet, 7);
        HashPath(hash, material->textureSet, 3);
    }
    uint32_t values[19];
    values[0] = material->textureFlags;
    values[1] = Quantize(material->alpha * 100.0f);
    values[2] = Quantize(material->smoothness);
    values[3] = Quantize(material->fresnelPower);
    values[4] = Quantize(material->wetSpecularScale * 100.0f);
    values[5] = Quantize(material->wetSpecularPower);
    values[6] = Quantize(material->wetSpecularMinimum * 100.0f);
    values[7] = Quantize(material->wetEnvironmentScale);
    values[8] = Quantize(material->wetFresnelPower * 100.0f);
    values[9] = Quantize(material->wetMetalness * 100.0f);
    values[10] = Quantize(material->specular.red * 100.0f);
    values[11] = Quantize(material->specular.green * 100.0f);
    values[12] = Quantize(material->specular.blue * 100.0f);
    values[13] = Quantize(material->specularMultiplier * 100.0f);
    values[14] = Quantize(material->refractionPower * 100.0f);
    values[15] = Quantize(material->subsurfaceScale * 100.0f);
    values[16] = Quantize(material->rimPower);
    values[17] = Quantize(material->backLightPower);
    if (ignoreGrayscale)
        values[18] = 0;
    else
        values[18] = Quantize(material->grayscaleScale * 100.0f);
    uint32_t result;
    FUN_141b10740(&result, values, sizeof(values), hash);
    return result;
}
}   // namespace f4m_142825e70
