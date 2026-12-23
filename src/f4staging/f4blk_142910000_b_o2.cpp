// src/f4staging/f4blk_142910000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x14291b080
namespace f4m_14291b080 {
// Reference: FNV niquaternion.cpp; target normalizes a separate input, preserving zero length.
extern float FUN_142937ace(float);
extern const double DAT_142c5ac18;
struct Quaternion {float x,y,z,w;Quaternion(float a,float b,float c,float d):x(a),y(b),z(c),w(d){}Quaternion(const Quaternion& b):x(b.x),y(b.y),z(b.z),w(b.w){}Quaternion& operator=(const Quaternion& b){x=b.x;y=b.y;z=b.z;w=b.w;return *this;}Quaternion operator*(float scale)const{return Quaternion(scale*x,scale*y,scale*z,scale*w);}Quaternion& FUN_14291b080(const Quaternion&);};
Quaternion& Quaternion::FUN_14291b080(const Quaternion& other){Quaternion value(other);float length=FUN_142937ace(value.y*value.y+value.x*value.x+value.z*value.z+value.w*value.w);if(length!=0.0f){float scale=(float)(DAT_142c5ac18/(double)length);value=value*scale;}*this=value;return *this;}
}   // namespace f4m_14291b080

// @f4 0x14291b160
namespace f4m_14291b160 {
struct Object;

struct Object
{
	float f0;
	float f4;
	float f8;
	float fc;
};

extern "C" float __cdecl sqrtf(float);

Object* FUN_14291b160(Object* apThis, double afArg1)
{
	float r0 = sqrtf((((apThis->f0 * apThis->f0) + (apThis->f4 * apThis->f4)) + (apThis->f8 * apThis->f8)) + (apThis->fc * apThis->fc));
	if (r0 != 0.0f)
	{
	float v0 = (float)(afArg1 / (double)(r0)) * apThis->f4;
	apThis->f0 = (float)(afArg1 / (double)(r0)) * apThis->f0;
	apThis->f4 = v0;
	float v1 = (float)(afArg1 / (double)(r0)) * apThis->fc;
	apThis->f8 = (float)(afArg1 / (double)(r0)) * apThis->f8;
	apThis->fc = v1;
	}
	return apThis;
}
}   // namespace f4m_14291b160

// @f4 0x14291b200
namespace f4m_14291b200 {
// Reference: saved FNV plane normalization; vector value/assignment helpers from locally matched quaternion family. Target has no near-zero guard.
extern float FUN_142937ace(float);
struct Vector3 {float x,y,z;Vector3(float a,float b,float c):x(a),y(b),z(c){}Vector3(const Vector3& b):x(b.x),y(b.y),z(b.z){}Vector3& operator=(const Vector3& b){x=b.x;y=b.y;z=b.z;return *this;}Vector3 operator*(float s)const{return Vector3(s*x,s*y,s*z);}};
struct Plane {Vector3 normal;float w;Plane& FUN_14291b200(const Plane&);};
Plane& Plane::FUN_14291b200(const Plane& input){Vector3 value(input.normal);float scale=1.0f/FUN_142937ace(value.y*value.y+value.x*value.x+value.z*value.z);value=value*scale;normal=value;w=scale*input.w;return *this;}
}   // namespace f4m_14291b200

// @f4 0x14291b390
namespace f4m_14291b390 {
// Maps a small code (0 to 13) to a count: 4 for code 0, 2 for code 13, 1 for codes 2 and 5 to 9, 11 and 12, 0 for the rest.
uint32_t FUN_14291b390(uint32_t a_code)
{
	switch (a_code)
	{
	case 0: return 4;
	case 1: return 0;
	case 2: return 1;
	case 3: return 0;
	case 4: return 0;
	case 5: return 1;
	case 6: return 1;
	case 7: return 1;
	case 8: return 1;
	case 9: return 1;
	case 10: return 0;
	case 11: return 1;
	case 12: return 1;
	case 13: return 2;
	}
	return 0;
}
}   // namespace f4m_14291b390

// @f4 0x14291b400
namespace f4m_14291b400 {
extern const char DAT_1430a1300[];

const char* FUN_14291b400(uint32_t index)
{
    switch (index)
    {
    case 0: return "AlphaTestRef";
    case 1: return "RefractionPower";
    case 2: return "DebugColor";
    case 8: return "SplitDistances";
    case 3: return "ShadowMapProj";
    case 4: return "ShadowSampleParam";
    case 5: return "ShadowLightParam";
    case 6: return "ShadowFadeParam";
    case 7: return "VPOSOffset";
    }
    return DAT_1430a1300;
}
}   // namespace f4m_14291b400

// @f4 0x14291b4a0
namespace f4m_14291b4a0 {
// Maps a node kind to its code.
// src: reasoned name
int MapKind(unsigned int kind)
{
    switch (kind) {
    case 0:
        return 1;
    case 2:
        return 1;
    case 3:
        return 4;
    case 4:
        return 1;
    case 5:
        return 1;
    case 6:
        return 1;
    case 7:
        return 1;
    case 8:
        return 0;
    default:
        return 0;
    }
}
}   // namespace f4m_14291b4a0

// @f4 0x14291b500
namespace f4m_14291b500 {
extern "C" const char DAT_1430a1340[];

extern "C" const char* FUN_14291b500(uint32_t index)
{
    switch (index) {
    case 0:
        return "BaseSampler";
    case 1:
        return "NormalSampler";
    case 2:
        return "DepthSampler";
    case 3:
        return "ShadowMapSampler";
    case 4:
        return "AdditionalAlphaMaskSampler";
    default:
        return DAT_1430a1340;
    }
}
}   // namespace f4m_14291b500

// @f4 0x14291b550
namespace f4m_14291b550 {
struct ShaderDefine
{
    const char* name;
    const char* definition;
};

extern const char* DAT_146733790;
extern unsigned DAT_146733798;
extern char DAT_1467337a0[20];
extern "C" int FUN_1428de600(char* buffer, unsigned __int64 count, const char* format, ...);

ShaderDefine* FUN_14291b550(unsigned flags, ShaderDefine* defines)
{
    unsigned count = 0;
    if (flags & (1u << 0)) {
        ShaderDefine& define = defines[count++];
        define.name = "VC";
        define.definition = "";
    }
    if (flags & (1u << 1)) {
        ShaderDefine& define = defines[count++];
        define.name = "TEXTURE";
        define.definition = "";
    }
    if (flags & (1u << 2)) {
        ShaderDefine& define = defines[count++];
        define.name = "SKINNED";
        define.definition = "";
    }
    if (flags & (1u << 3)) {
        ShaderDefine& define = defines[count++];
        define.name = "NORMALS";
        define.definition = "";
    }
    if (flags & (1u << 4)) {
        ShaderDefine& define = defines[count++];
        define.name = "BINORMAL_TANGENT";
        define.definition = "";
    }
    if (flags & (1u << 6)) {
        ShaderDefine& define = defines[count++];
        define.name = "EYE";
        define.definition = "";
    }
    if (flags & (1u << 7)) {
        ShaderDefine& define = defines[count++];
        define.name = "ALPHA_TEST";
        define.definition = "";
    }
    if ((flags & (1u << 9)) && !(flags & (1u << 12))) {
        ShaderDefine& define = defines[count++];
        define.name = "RENDER_NORMAL";
        define.definition = "";
    }
    if (flags & (1u << 10)) {
        ShaderDefine& define = defines[count++];
        define.name = "RENDER_NORMAL_FALLOFF";
        define.definition = "";
    }
    if (flags & (1u << 11)) {
        ShaderDefine& define = defines[count++];
        define.name = "RENDER_NORMAL_CLAMP";
        define.definition = "";
    }
    if ((flags & (1u << 12)) && !(flags & (1u << 9))) {
        ShaderDefine& define = defines[count++];
        define.name = "RENDER_NORMAL_CLEAR";
        define.definition = "";
    }
    if (flags & (1u << 13)) {
        ShaderDefine& define = defines[count++];
        define.name = "RENDER_DEPTH";
        define.definition = "";
    }
    if (flags & 0x1C000u) {
        ShaderDefine& define = defines[count++];
        define.name = "RENDER_SHADOWMAP";
        define.definition = "";
    }
    if (flags & (1u << 15)) {
        ShaderDefine& define = defines[count++];
        define.name = "RENDER_SHADOWMAP_CLAMPED";
        define.definition = "";
    }
    if (flags & (1u << 16)) {
        ShaderDefine& define = defines[count++];
        define.name = "RENDER_SHADOWMAP_PB";
        define.definition = "";
    }
    if ((flags & (1u << 17)) || (flags & (1u << 19)) || (flags & (1u << 22))) {
        ShaderDefine& define = defines[count++];
        define.name = "DEBUG_COLOR";
        define.definition = "";
    }
    if (flags & (1u << 18)) {
        ShaderDefine& define = defines[count++];
        define.name = "DEBUG_SHADOWSPLIT";
        define.definition = "";
    }
    if (flags & (1u << 20)) {
        ShaderDefine& define = defines[count++];
        define.name = "GRAYSCALE_MASK";
        define.definition = "";
    }
    if (flags & (1u << 25)) {
        ShaderDefine& define = defines[count++];
        define.name = "RENDER_BASE_TEXTURE";
        define.definition = "";
    }
    if (flags & (1u << 26)) {
        ShaderDefine& define = defines[count++];
        define.name = "TREE_ANIM";
        define.definition = "";
    }
    if (flags & (1u << 27)) {
        ShaderDefine& define = defines[count++];
        define.name = "LOD_OBJECT";
        define.definition = "";
    }
    if (flags & (1u << 24)) {
        ShaderDefine& define = defines[count++];
        define.name = "VATS_MASK";
        define.definition = "";
    }
    if ((flags & (1u << 9)) && (flags & (1u << 12))) {
        ShaderDefine& define = defines[count++];
        define.name = "STENCIL_ABOVE_WATER";
        define.definition = "";
    }
    if (flags & (1u << 30)) {
        ShaderDefine& define = defines[count++];
        define.name = "SPLINE";
        define.definition = "";
    }
    if (flags & (1u << 23)) {
        ShaderDefine& instance = defines[count++];
        instance.definition = "";
        if (flags & (1u << 21)) {
            instance.name = "MERGE_INSTANCED";
        } else {
            instance.name = "INSTANCED";
            const char* batchLimit;
            if ((DAT_146733798 & 1) == 0) {
                DAT_146733798 |= 1;
                FUN_1428de600(DAT_1467337a0, sizeof(DAT_1467337a0), "%u", 455u);
                batchLimit = DAT_1467337a0;
                DAT_146733790 = batchLimit;
            } else {
                batchLimit = DAT_146733790;
            }
            ShaderDefine& batch = defines[count++];
            batch.name = "WIN32_MAX_BATCH_INSTANCES";
            batch.definition = batchLimit;
        }
    } else if (flags & (1u << 21)) {
        ShaderDefine& define = defines[count++];
        define.name = "COMBINED";
        define.definition = "";
    }
    if (flags & (1u << 28)) {
        ShaderDefine& define = defines[count++];
        define.name = "ADDITIONAL_ALPHA_MASK";
        define.definition = "";
    }
    if (flags & (1u << 29)) {
        ShaderDefine& define = defines[count++];
        define.name = "VATS_DEBUG_COLOR";
        define.definition = "";
    }
    if (flags & (1u << 8)) {
        ShaderDefine& define = defines[count++];
        define.name = "CLIP_VOLUME";
        define.definition = "";
    }
    ShaderDefine& end = defines[count++];
    end.name = 0;
    end.definition = 0;
    return defines;
}
}   // namespace f4m_14291b550

// @f4 0x14291b990
namespace f4m_14291b990 {
uint32_t FUN_14291b990(uint32_t value)
{
    return value & 0xf7a5ffdf;
}
}   // namespace f4m_14291b990

// @f4 0x14291b9a0
namespace f4m_14291b9a0 {
uint32_t FUN_14291b9a0(uint32_t flags)
{
    flags &= 0xfffffffb;
    if ((flags & 0x20000000) != 0)
        flags &= 0xfffffff7;
    flags &= 0xfffffb8f;
    if ((flags & 0x800000) != 0 && (flags & 0x200000) != 0)
    {
        flags &= 0xff5fffff;
        return flags;
    }
    flags &= 0xff7fffff;
    return flags;
}
}   // namespace f4m_14291b9a0

// @f4 0x14291b9e0
namespace f4m_14291b9e0 {
// src: reasoned - constant getter
int FUN_14291b9e0()
{
    return 0x25;
}
}   // namespace f4m_14291b9e0

// @f4 0x14291b9f0
namespace f4m_14291b9f0 {
extern unsigned char DAT_1467337a0[];
void FUN_1428de600(void*, int, const char*, int);

void* FUN_14291b9f0()
{
    FUN_1428de600(DAT_1467337a0, 0x14, "%u", 0x1c7);
    return DAT_1467337a0;
}
}   // namespace f4m_14291b9f0

// @f4 0x14291ba30
namespace f4m_14291ba30 {
extern unsigned char DAT_1467337a0[];
void FUN_1428de600(void*, int, const char*, int);

void* FUN_14291ba30()
{
    FUN_1428de600(DAT_1467337a0, 0x14, "%u", 0x1c7);
    return DAT_1467337a0;
}
}   // namespace f4m_14291ba30

// @f4 0x14291ba80
namespace f4m_14291ba80 {
extern const char DAT_14309ea38[];

const char* FUN_14291ba80(uint32_t index)
{
    switch (index)
    {
    case 0: return "Particles";
    case 1: return "ParticlesGryColor";
    case 2: return "ParticlesGryAlpha";
    case 3: return "ParticlesGryColorAlpha";
    case 4: return "EnvCubeSnow";
    case 5: return "EnvCubeRain";
    default: return DAT_14309ea38;
    }
}
}   // namespace f4m_14291ba80

// @f4 0x14291bb00
namespace f4m_14291bb00 {
extern const char DAT_142e7e0b0[];  // "Velocity"
extern const char DAT_1430959f0[];  // "WorldViewProj"
extern const char DAT_14309be70[];  // "Add-your-constant-to-BSLightingShaderVertexConstants::GetString()"
extern const char DAT_14309fc70[];  // "ScaleAdjust"
extern const char DAT_1430a1514[];  // "fVars0"
extern const char DAT_1430a151c[];  // "fVars1"
extern const char DAT_1430a1524[];  // "fVars2"
extern const char DAT_1430a152c[];  // "fVars3"
extern const char DAT_1430a1534[];  // "fVars4"
extern const char DAT_1430a153c[];  // "Color1"
extern const char DAT_1430a1544[];  // "Color2"
extern const char DAT_1430a154c[];  // "Color3"
extern const char DAT_1430a1558[];  // "Acceleration"
extern const char DAT_1430a1568[];  // "Wind"

// BSLightingShaderVertexConstants::GetString  // src: STRING "Add-your-constant-to-BSLightingShaderVertexConstants::GetString()"
const char* BSLightingShaderVertexConstants_GetString(uint32_t index)
{
    switch (index) {
    case 0: return DAT_1430959f0;
    case 1: return DAT_1430a1514;
    case 2: return DAT_1430a151c;
    case 3: return DAT_1430a1524;
    case 4: return DAT_1430a152c;
    case 5: return DAT_1430a1534;
    case 6: return DAT_1430a153c;
    case 7: return DAT_1430a1544;
    case 8: return DAT_1430a154c;
    case 9: return DAT_142e7e0b0;
    case 10: return DAT_1430a1558;
    case 11: return DAT_14309fc70;
    case 12: return DAT_1430a1568;
    default: return DAT_14309be70;
    }
}
}   // namespace f4m_14291bb00

// @f4 0x14291bbd0
namespace f4m_14291bbd0 {
// src: reasoned name unknown; kept as the placeholder.
// Maps a 13-value kind to a category: kind 0 -> 4, kinds 1-12 -> 1, anything else -> 0.

uint32_t FUN_14291bbd0(uint32_t kind)
{
    switch (kind)
    {
    case 0:
        return 4;
    case 1:
        return 1;
    case 2:
        return 1;
    case 3:
        return 1;
    case 4:
        return 1;
    case 5:
        return 1;
    case 6:
        return 1;
    case 7:
        return 1;
    case 8:
        return 1;
    case 9:
        return 1;
    case 10:
        return 1;
    case 11:
        return 1;
    case 12:
        return 1;
    default:
        return 0;
    }
}
}   // namespace f4m_14291bbd0

// @f4 0x14291bc40
namespace f4m_14291bc40 {
// FUN_14291bc40: returns the name of a shader constant by its index; an index without a name gets the text asking
// for the constant to be added.

const char* FUN_14291bc40(uint32_t index)
{
    switch (index)
    {
    case 0:
        return "ColorScale";
    default:
        return "Add-your-constant-to-BSLightingShaderPixelConstants::GetString()";
    }
}
}   // namespace f4m_14291bc40

// @f4 0x14291bc60
namespace f4m_14291bc60 {
// Returns 1 when the given value is zero, 0 otherwise.
int FUN_14291bc60(int value)
{
    return value == 0;
}
}   // namespace f4m_14291bc60

// @f4 0x14291bc70
namespace f4m_14291bc70 {
extern const char DAT_14309ead0[];

// The name of texture slot index (0 "SourceTexture", 1 "GrayscaleTexture").
const char* FUN_14291bc70(uint32_t index)
{
    switch (index) {
    case 0:
        return "SourceTexture";
    case 1:
        return "GrayscaleTexture";
    }
    return DAT_14309ead0;
}
}   // namespace f4m_14291bc70

// @f4 0x14291bca0
namespace f4m_14291bca0 {
// A preprocessor define handed to the shader compiler (the layout of D3D_SHADER_MACRO): name and value.
struct ShaderMacro
{
	const char* m_name;        // 00
	const char* m_definition;  // 08

	ShaderMacro() {}
	ShaderMacro(const char* a_name, const char* a_definition) : m_name(a_name), m_definition(a_definition) {}
};

// Fills the defines of one shader variant (1 to 5) and ends the list with an empty entry; returns the list.
// Fills the defines of one shader variant (1 to 5) and ends the list with an empty entry; returns the list.
ShaderMacro* FUN_14291bca0(unsigned int a_variant, ShaderMacro* a_defines)
{
	unsigned int count = 0;
	switch (a_variant)
	{
	case 1:
		count = 1;
		a_defines[0].m_name = "GRAYSCALE_TO_COLOR";
		a_defines[0].m_definition = "";
		break;
	case 2:
		count = 1;
		a_defines[0].m_name = "GRAYSCALE_TO_ALPHA";
		a_defines[0].m_definition = "";
		break;
	case 3:
		a_defines[count].m_name = "GRAYSCALE_TO_COLOR";
		a_defines[count++].m_definition = "";
		a_defines[count].m_name = "GRAYSCALE_TO_ALPHA";
		a_defines[count++].m_definition = "";
		break;
	case 4:
		a_defines[count++] = ShaderMacro("ENVCUBE", "");
		a_defines[count++] = ShaderMacro("SNOW", "");
		break;
	case 5:
		a_defines[count++] = ShaderMacro("ENVCUBE", "");
		a_defines[count++] = ShaderMacro("RAIN", "");
		break;
	}
	a_defines[count].m_name = 0;
	a_defines[count].m_definition = 0;
	return a_defines;
}
}   // namespace f4m_14291bca0

// @f4 0x14291bdb0
namespace f4m_14291bdb0 {
uint32_t FUN_14291bdb0(uint32_t value)
{
    uint32_t result = value;
    if (value - 1 <= 2)
    {
        result = 0;
    }
    return result;
}
}   // namespace f4m_14291bdb0

// @f4 0x14291bdd0
namespace f4m_14291bdd0 {
// Returns argument 1 unchanged.
int FUN_14291bdd0(int value) { return value; }
}   // namespace f4m_14291bdd0

// @f4 0x14291bde0
namespace f4m_14291bde0 {
// mov eax, 7. // src: reasoned name

int FUN_14291bde0(void)
{
    return 7;
}
}   // namespace f4m_14291bde0

// @f4 0x14291bdf0
namespace f4m_14291bdf0 {
extern void (*DAT_142c17318)(void);

void FUN_14291bdf0(void)
{
    DAT_142c17318();
    return;
}
}   // namespace f4m_14291bdf0

// @f4 0x14291be00
namespace f4m_14291be00 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* apHandle);

int FUN_14291be00(void** apThis)
{
	return CloseHandle(*apThis);
}
}   // namespace f4m_14291be00

// @f4 0x14291be10
namespace f4m_14291be10 {
class Allocator_14291be10 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Free(void* block);  // slot 2
};
struct Object_14291be10 {
    char pad00[0x28];
    Allocator_14291be10* allocator;  // 28
    CRITICAL_SECTION* lock;          // 30
};
void FUN_14291cd20(Object_14291be10* object, int32_t timeout);

// Waits for the object (FUN_14291cd20, no timeout), then destroys and frees its lock.
void FUN_14291be10(Object_14291be10* object)
{
    FUN_14291cd20(object, -1);
    if (object->lock) {
        DeleteCriticalSection(object->lock);
        object->allocator->Free(object->lock);
    }
}
}   // namespace f4m_14291be10

// @f4 0x14291be50
namespace f4m_14291be50 {
extern "C" void FUN_14291cd20(void* self, uint32_t flags);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* cs);
extern "C" void* DAT_142c17318;

struct Cls_14291be50 {
    void* unk00;
    void* unk08;
};

struct Node_14291be50 {
    uint8_t unk00[0x28];
    void* unk28;
    void* unk30;
};

extern "C" void FUN_14291be50(Cls_14291be50* self)
{
    Node_14291be50* node = static_cast<Node_14291be50*>(self->unk08);
    if (node != nullptr) {
        FUN_14291cd20(node, 0xFFFFFFFF);
        void* cs = node->unk30;
        if (cs != nullptr) {
            DeleteCriticalSection(cs);
            void* a = node->unk28;
            void* b = node->unk30;
            void** vt = *reinterpret_cast<void***>(a);
            reinterpret_cast<void(*)(void*, void*)>(vt[2])(a, b);
        }
        void* p = self->unk00;
        void* q = self->unk08;
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, void*)>(vt[2])(p, q);
    }
}
}   // namespace f4m_14291be50

// @f4 0x14291beb0
namespace f4m_14291beb0 {
namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
 public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

Allocator* FUN_1428e39d0();

class CriticalSection
{
 public:
    CriticalSection(Allocator* allocator);

 private:
    struct Imp
    {
        CRITICAL_SECTION m_cs;
        int m_lockCount;
    };

    Allocator* m_allocator;
    Imp* m_imp;
};

// src: reasoned name (Umbra mutex-style wrapper: InitializeCriticalSection on memory from the Umbra allocator)
CriticalSection::CriticalSection(Allocator* allocator) : m_allocator(allocator)
{
    if (!m_allocator)
        m_allocator = FUN_1428e39d0();
    Imp* imp = (Imp*)m_allocator->allocate(sizeof(Imp), 0);
    if (!imp)
        throw OutOfMemoryException();
    InitializeCriticalSection(&imp->m_cs);
    imp->m_lockCount = 0;
    m_imp = imp;
}
}
}   // namespace f4m_14291beb0

// @f4 0x14291bf20
namespace f4m_14291bf20 {
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;  // 00
    long LockCount;  // 08
    long RecursionCount;  // 0C
    void* OwningThread;  // 10
    void* LockSemaphore;  // 18
    unsigned __int64 SpinCount;  // 20
};

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION* section);

// A critical section with a nesting counter.
struct CriticalSectionLock
{
    _RTL_CRITICAL_SECTION section;  // 00
    uint32_t lockCount;  // 28

    CriticalSectionLock* FUN_14291bf20();
};

// Constructs the lock: initialises the critical section and clears the counter.
CriticalSectionLock* CriticalSectionLock::FUN_14291bf20()
{
    InitializeCriticalSection(&section);
    lockCount = 0;
    return this;
}
}   // namespace f4m_14291bf20

// @f4 0x14291bf40
namespace f4m_14291bf40 {
extern "C" {
    __declspec(dllimport) void* __stdcall CreateMutexA(void* lpThreadSecurityAttributes, int bInitialOwner, const char* lpName);
}

struct MutexContainer {
    void* mutexHandle;
};

MutexContainer* FUN_14291bf40(MutexContainer* self) {
    self->mutexHandle = CreateMutexA(nullptr, 0, nullptr);
    return self;
}
}   // namespace f4m_14291bf40

// @f4 0x14291bf70
namespace f4m_14291bf70 {
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* attributes, int32_t initialCount, int32_t maximumCount, const char* name);

struct SemaphoreName_14291bf70 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void** FUN_14291bf70(void** out, SemaphoreName_14291bf70* name, int32_t initialCount, int32_t maximumCount)
{
    const char* namePtr = nullptr;
    if (name->unk10 != reinterpret_cast<uint64_t>(&name->unk08)) {
        namePtr = reinterpret_cast<const char*>(name->unk10);
    }
    *out = CreateSemaphoreA(nullptr, initialCount, maximumCount, namePtr);
    return out;
}
}   // namespace f4m_14291bf70

// @f4 0x14291bfc0
namespace f4m_14291bfc0 {
// Creates the semaphore with the given counts.
HANDLE* FUN_14291bfc0(HANDLE* semaphore, LONG initial, LONG maximum)
{
    *semaphore = CreateSemaphoreA(0, initial, maximum, 0);
    return semaphore;
}
}   // namespace f4m_14291bfc0

// @f4 0x14291bfe0
namespace f4m_14291bfe0 {
struct Member28
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned int u20;
	unsigned int u24;
	Member28 k28;
};
void FUN_14291beb0(void* apThis);

Object* FUN_14291bfe0(Object* apThis)
{
	FUN_14291beb0(&apThis->k28);
	apThis->u20 = 0xffffffff;
	apThis->u8 = 0;
	apThis->u18 = 0;
	apThis->u10 = 0;
	apThis->u0 = 0;
	apThis->u24 = 0;
	return apThis;
}
}   // namespace f4m_14291bfe0
