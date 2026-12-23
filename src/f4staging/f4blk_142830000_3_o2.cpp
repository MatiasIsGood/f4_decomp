// src/f4staging/f4blk_142830000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x142833440
namespace f4m_142833440 {
class BSRenderPass;

class BSBloodSplatterShader {
public:
    virtual void RestoreGeometry(BSRenderPass* currentPass);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSBloodSplatterShader::RestoreGeometry(BSRenderPass* currentPass)
{
}
}   // namespace f4m_142833440

// @f4 0x142833450
namespace f4m_142833450 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// src: RTTI (class name)
class BSBloodSplatterShader
{
public:
    void FUN_142833450(uint32_t technique, char* buffer, uint32_t bufferSize);
};

// Virtual slot 9: writes the technique's name ("BloodSplatter", plus "Flare" for technique 1).
void BSBloodSplatterShader::FUN_142833450(uint32_t technique, char* buffer, uint32_t bufferSize)
{
    FormatTextBuffer(buffer, bufferSize, "BloodSplatter");
    if (technique == 1)
        strcat_s(buffer, bufferSize, "Flare");
}
}   // namespace f4m_142833450

// @f4 0x1428337c0
namespace f4m_1428337c0 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1428337c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428337c0

// @f4 0x142833850
namespace f4m_142833850 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_142833850(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142833850

// @f4 0x142833870
namespace f4m_142833870 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_142833870(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142833870

// @f4 0x1428338a0
namespace f4m_1428338a0 {
// Reference: saved FNV nimaterialcolorcontroller.cpp retained-reference deleting cleanup. Target uses global retention and dual vtable ABI prefix.
struct Ref {virtual void slot0();virtual void DeleteThis();long count;};extern Ref* DAT_1467230b8;extern void* DAT_1467230a0;
struct MemoryManager {void FUN_141b0f450(int*);void Deallocate(void*,bool);};extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;
extern const unsigned char DAT_143096f28[],DAT_143096f98[];
// src: RTTI BSBloodSplatterShader primary and BSReloadShaderI groups. Explicit ABI prefix view.
struct BSBloodSplatterShader {const void* vtable0;void* field8;const void* vtable10;void FUN_142890d10();BSBloodSplatterShader* FUN_1428338a0(unsigned);};
BSBloodSplatterShader* BSBloodSplatterShader::FUN_1428338a0(unsigned flags){vtable0=DAT_143096f28;vtable10=DAT_143096f98;Ref* p=DAT_1467230b8;DAT_1467230a0=0;if(p){DAT_1467230b8=0;if(!_InterlockedDecrement(&p->count))p->DeleteThis();}FUN_142890d10();if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.Deallocate(this,false);}return this;}
}   // namespace f4m_1428338a0

// @f4 0x142833970
namespace f4m_142833970 {
struct NiTransform {
	__m128 m_Rotate[3];
	__m128 m_Translate; // translation xyz, scale in w
};

namespace DirectX {
struct XMMATRIX {
	__m128 r[4];
};
}

struct ShaderState {
	__m128 unk[0x6b];
	__m128 cameraPos;
};

struct RenderGlobals {
	char unk[0x1b70];
	ShaderState state;
};

struct BSShaderUtil {
	static DirectX::XMMATRIX GetXMFromNi(const NiTransform& kNi);
};

extern __declspec(align(16)) const __m128 DAT_142c48f60;
extern RenderGlobals* DAT_1461ddc68;
extern __declspec(thread) RenderGlobals* DAT_146a8cb20;

inline ShaderState* GetState()
{
	if (DAT_146a8cb20)
		return &DAT_146a8cb20->state;
	return &DAT_1461ddc68->state;
}

// src: PC_PDB_2019 0x142833970
DirectX::XMMATRIX BSShaderUtil::GetXMFromNi(const NiTransform& kNi)
{
	__m128 trans = kNi.m_Translate;
	ShaderState* s = GetState();
	__m128 scale = _mm_shuffle_ps(trans, trans, 0xff);
	DirectX::XMMATRIX m;
	__m128 t = _mm_sub_ps(trans, s->cameraPos);
	t = _mm_shuffle_ps(t, t, 0x27);
	t = _mm_move_ss(t, DAT_142c48f60);
	m.r[1] = _mm_mul_ps(kNi.m_Rotate[1], scale);
	m.r[0] = _mm_mul_ps(kNi.m_Rotate[0], scale);
	m.r[3] = _mm_shuffle_ps(t, t, 0x27);
	m.r[2] = _mm_mul_ps(kNi.m_Rotate[2], scale);
	return m;
}
}   // namespace f4m_142833970

// @f4 0x1428339f0
namespace f4m_1428339f0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1428339f0(Obj* self) { return (Obj*)((char*)self + 0x218); }
}   // namespace f4m_1428339f0

// @f4 0x142833a00
namespace f4m_142833a00 {
// An object with a pointer at +0x38.
struct Holder_142833a00
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* m_value;  // 38
};

// Returns the object's pointer at +0x38, or null when there is no object.
void* FUN_142833a00(const Holder_142833a00* a_holder)
{
	return a_holder ? a_holder->m_value : 0;
}
}   // namespace f4m_142833a00

// @f4 0x142833a10
namespace f4m_142833a10 {
// An object with a signed 32-bit value at +0x10.
struct Signed_142833a10
{
	void* unk00;
	void* unk08;
	int m_value;  // 10

	int FUN_142833a10();
};

// Is the value zero or more?
int Signed_142833a10::FUN_142833a10()
{
	return m_value >= 0;
}
}   // namespace f4m_142833a10

// @f4 0x142833a20
namespace f4m_142833a20 {
// Replaces the w component of a with the x component of b.
__m128 FUN_142833a20(const __m128* a, const __m128* b)
{
    __m128 r = _mm_shuffle_ps(*a, *a, 0x27);
    r = _mm_move_ss(r, *b);
    return _mm_shuffle_ps(r, r, 0x27);
}
}   // namespace f4m_142833a20

// @f4 0x142833a40
namespace f4m_142833a40 {
struct Object
{
	void** pVtable;
	char pad08[0xa8];
	unsigned __int64 ub0;
	unsigned __int64 ub8;
};
extern void* DAT_143096ff8[];
void FUN_1428ce0b0(Object* apThis);

Object* FUN_142833a40(Object* apThis)
{
	FUN_1428ce0b0(apThis);
	apThis->pVtable = DAT_143096ff8;
	apThis->ub0 = 0;
	apThis->ub8 = 0;
	return apThis;
}
}   // namespace f4m_142833a40

// @f4 0x142833a80
namespace f4m_142833a80 {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount; // 0x08
};

struct Owned_142833a80
{
    virtual ~Owned_142833a80();
};

// src: Gamebryo (NiTArray)
struct ObjectArray_142833a80
{
    void SetAt(uint16_t index, Owned_142833a80* element)
    {
        if (index >= highWater)
        {
            highWater = index + 1;
            if (element)
            {
                ++count;
            }
        }
        else if (element)
        {
            if (!items[index])
            {
                ++count;
            }
        }
        else if (items[index])
        {
            --count;
        }
        items[index] = element;
    }

    void*             vtable;    // 0x00
    Owned_142833a80** items;     // 0x08
    uint16_t          capacity;  // 0x10
    uint16_t          highWater; // 0x12
    uint16_t          count;     // 0x14
    uint16_t          growBy;    // 0x16
};

// src: RTTI
struct ImageSpaceEffectVatsTarget
{
    // Only installs the vtable: the base class is constructed and destroyed by address.
    ImageSpaceEffectVatsTarget() {}
    virtual void unk00();

    void FUN_1428ce190(); // base class destructor
    void FUN_142833a80();

    uint8_t               unk08[0x20];
    ObjectArray_142833a80 effects;  // 0x28
    uint8_t               unk40[0x70];
    NiRefObject*          texture0; // 0xB0
    NiRefObject*          texture1; // 0xB8
};

inline void Release_142833a80(NiRefObject* object)
{
    if (object)
    {
        long count = _InterlockedDecrement(&object->refCount);
        if (count == 0)
        {
            object->DeleteThis();
        }
    }
}

// Destructor, written out by hand: deletes the first effect, releases the two textures, then destroys
// the base class.
void ImageSpaceEffectVatsTarget::FUN_142833a80()
{
    this->ImageSpaceEffectVatsTarget::ImageSpaceEffectVatsTarget();
    if (effects.items[0])
    {
        delete effects.items[0];
        effects.SetAt(0, NULL);
    }
    Release_142833a80(texture1);
    Release_142833a80(texture0);
    FUN_1428ce190();
}
}   // namespace f4m_142833a80

// @f4 0x142833f00
namespace f4m_142833f00 {
struct ModeEntry {
    uint32_t width;
    uint32_t height;
    char pad[24];
};

struct Vec3f {
    float x, y, z;
};

struct RenderTarget;
struct RenderSource {
    char pad[8];
    void* unused;
};
struct ViewHolder {
    void* mode;
    RenderSource* source;
};

extern ModeEntry DAT_14384fd30[];
extern float DAT_142c48d60;
extern float DAT_143850cb8;
extern float DAT_143850cbc;
extern float DAT_1438c8330;
extern float DAT_1438c8334;
extern float DAT_1438c8350;
extern Vec3f DAT_1438c8338;
extern Vec3f DAT_1467230d8;
extern float DAT_1467230d0;
extern bool DAT_1467230d4;

void FUN_1428cdab0(RenderSource* source, int flag);
int FUN_1428cda60(void* mode);
void FUN_14282c460(void* stage, int slot, float a, float b, float c, float d);

struct ViewSetup {
    char pad0[0x30];
    void** stagePtr;
    char pad1[0x10];
    ViewHolder* holder;

    bool FUN_142833f00();
};

bool ViewSetup::FUN_142833f00() {
    FUN_1428cdab0(holder->source, 1);
    void* stage = *stagePtr;
    int index = FUN_1428cda60(holder->mode);
    float one = DAT_142c48d60;
    uint32_t h = (uint32_t)((float)DAT_14384fd30[index].height * DAT_143850cbc);
    uint32_t w = (uint32_t)((float)DAT_14384fd30[index].width * DAT_143850cb8);
    float invH = one / (float)h;
    float invW = one / (float)w;
    FUN_14282c460(stage, 0, invW, invH, 0.0f, 0.0f);
    const Vec3f* color = DAT_1467230d4 ? &DAT_1467230d8 : &DAT_1438c8338;
    void* stage2 = *stagePtr;
    FUN_14282c460(stage2, 1, DAT_1467230d0, DAT_1438c8330, DAT_1438c8334, DAT_1438c8350);
    FUN_14282c460(stage2, 2, color->x, color->y, color->z, one);
    return true;
}
}   // namespace f4m_142833f00
