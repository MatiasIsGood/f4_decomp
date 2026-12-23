// src/f4staging/f4blk_1428d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1428d8190
namespace f4m_1428d8190 {
struct LightTriple {
    float x, y, z;
    void scale(float factor) {
        x *= factor;
        y *= factor;
        z *= factor;
    }
    LightTriple linear() const {
        LightTriple result;
        result.x = powf(x, 2.2f);
        result.y = powf(y, 2.2f);
        result.z = powf(z, 2.2f);
        return result;
    }
};
struct ShaderVector {
    float x, y, z, w;
    void set(const LightTriple &v, float a) { set(v.x, v.y, v.z, a); }
    void set(const float *v) { set(v[0], v[1], v[2], v[3]); }
    void set(float a, float b, float c, float d) {
        x = a;
        y = b;
        z = c;
        w = d;
    }
};

struct ShaderMatrix {
    __m128 rows[4];

    ShaderMatrix transpose() const {
        __m128 a = _mm_shuffle_ps(rows[0], rows[1], 0x44);
        __m128 b = _mm_shuffle_ps(rows[0], rows[1], 0xee);
        __m128 c = _mm_shuffle_ps(rows[2], rows[3], 0x44);
        __m128 d = _mm_shuffle_ps(rows[2], rows[3], 0xee);
        ShaderMatrix transposed = {{_mm_shuffle_ps(a, c, 0x88), _mm_shuffle_ps(a, c, 0xdd),
                                    _mm_shuffle_ps(b, d, 0x88), _mm_shuffle_ps(b, d, 0xdd)}};
        return transposed;
    }
    __m128 apply(__m128 v) const {
        __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), rows[0]);
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), rows[1]);
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), rows[2]);
        __m128 w = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), rows[3]);
        return _mm_add_ps(_mm_add_ps(w, y), _mm_add_ps(z, x));
    }
    ShaderMatrix multiplyTranspose(ShaderMatrix right) const {
        ShaderMatrix result = {
            {right.apply(rows[0]), right.apply(rows[1]), right.apply(rows[2]), right.apply(rows[3])}};
        return result.transpose();
    }
    __m128 point(__m128 v) const {
        __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), rows[0]);
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), rows[1]);
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), rows[2]);
        return _mm_add_ps(_mm_add_ps(y, x), _mm_add_ps(z, rows[3]));
    }
};

struct __declspec(align(16)) StoredMatrix {
    float cells[4][4];
    ShaderMatrix load() const {
        ShaderMatrix matrix;
        matrix.rows[0] = _mm_load_ps(cells[0]);
        matrix.rows[1] = _mm_load_ps(cells[1]);
        matrix.rows[2] = _mm_load_ps(cells[2]);
        matrix.rows[3] = _mm_load_ps(cells[3]);
        return matrix;
    }
    void store(const ShaderMatrix &matrix) {
        _mm_store_ps(cells[0], matrix.rows[0]);
        _mm_store_ps(cells[1], matrix.rows[1]);
        _mm_store_ps(cells[2], matrix.rows[2]);
        _mm_store_ps(cells[3], matrix.rows[3]);
    }
};
struct LightShape {
    char header[0x30];
    ShaderMatrix projection;
    LightTriple direction;
    float directionW;
    LightTriple coefficients;
    float coefficientW;
    char settings[0x12c - 0x90];
    LightTriple color;
    float radius;
    float attenuation[2];
    float intensity;
};

struct LightVolume;
struct LightMethods {
    void *baseMethods[4];
    void (*getTransform)(LightVolume *, unsigned, StoredMatrix *);
};

struct LightVolume {
    const LightMethods *methods;
    char sceneData[0x88];
    __m128 position;
    float settings[2];
    char geometry[0x10];
    LightShape *shape;
    char lightData[0x1d8 - 0xc0];
    float alpha;
    char falloff[0x200 - 0x1dc];
    float rangeEnd, rangeStart;
};

struct ColorChannels {
    LightTriple rgb;
    float alpha;
};
union CameraPosition {
    ColorChannels channels;
    __m128 simd;
    ShaderVector values;
};
struct DrawState {
    char rendererState[0x6b0];
    CameraPosition eye;
    char cameraMatrices[0x720 - 0x6c0];
    ShaderMatrix view;
};
struct ScatterRenderContext {
    char renderer[0x1b70];
    DrawState state;
};
extern __declspec(thread) ScatterRenderContext *DAT_146a8cb20;
extern ScatterRenderContext *DAT_1461ddc68;
struct ScatterPlane;
extern void FUN_141baac60(ScatterPlane *);
struct ScatterPlane {
    float x, y, z, distance;
    ScatterPlane() { FUN_141baac60(this); }
};
struct ClipVolume {
    ScatterPlane planes[6];
    unsigned active, mask;
};
extern void FUN_1428040e0(LightVolume *, unsigned, ClipVolume *);

static inline DrawState &drawState() {
    return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}

extern float DAT_1438cbb80;

struct LightParameters {
    char header[0xc0];
    ShaderVector relative, positionType, reserved, coefficients, samplingMode, direction, range;
    ShaderVector projected[4], sampling, transform[4], color;
};

void FUN_1428d8190(LightParameters *out, LightVolume *light) {
    StoredMatrix storage;
    light->methods->getTransform(light, 0, &storage);
    StoredMatrix projected;
    projected.store(light->shape->projection);
    CameraPosition position;
    position.simd = light->position;
    ShaderMatrix view = drawState().view.transpose();
    const CameraPosition &camera = drawState().eye;
    ShaderMatrix object = storage.load();
    ShaderMatrix adjusted;
    adjusted.rows[0] = object.rows[0];
    adjusted.rows[1] = object.rows[1];
    adjusted.rows[2] = object.rows[2];
    adjusted.rows[3] = object.point(camera.simd);
    ShaderMatrix projection = view.multiplyTranspose(adjusted);
    projected.store(projection);
    const ShaderVector &eye = camera.values;
    const float x = position.simd.m128_f32[0] - eye.x;
    const float y = position.simd.m128_f32[1] - eye.y;
    const float z = position.simd.m128_f32[2] - eye.z;
    out->relative.set(x, y, z, 0.0f);
    out->relative.w = light->shape->radius;
    out->positionType.set(x, y, z, 0.0f);
    out->positionType.w = 2.0f;
    const LightShape *shape = light->shape;
    ShaderVector coefficients = {shape->coefficients.x, shape->coefficients.y, shape->coefficients.z,
                                 light->settings[1]};
    out->coefficients = coefficients;
    shape = light->shape;
    ShaderVector direction = {shape->direction.x, shape->direction.y, shape->direction.z, 0.0f};
    out->direction = direction;
    out->direction.w = 1.0f;
    out->samplingMode.set(1.0f, 1.0f, 0.0f, 2.0f);
    out->projected[0].set(projected.cells[0]);
    out->projected[1].set(projected.cells[1]);
    out->projected[2].set(projected.cells[2]);
    out->projected[3].set(projected.cells[3]);
    ShaderMatrix transposed = adjusted.transpose();
    out->transform[0].set(transposed.rows[0].m128_f32);
    out->transform[1].set(transposed.rows[1].m128_f32);
    out->transform[2].set(transposed.rows[2].m128_f32);
    out->transform[3].set(transposed.rows[3].m128_f32);
    ClipVolume clip;
    clip.active = 63;
    clip.mask = 63;
    FUN_1428040e0(light, 0, &clip);
    const float nearPlane = light->rangeStart;
    const float farPlane = light->rangeEnd;
    out->range.x = 32.0f;
    out->range.w = 1250000.0f;
    out->range.y = nearPlane;
    const float density = DAT_1438cbb80;
    out->range.z = farPlane;
    out->sampling.x = 0.01f;
    out->sampling.y = density;
    out->sampling.z = 0.0f;
    out->sampling.w = 0.0f;
    shape = light->shape;
    const float intensity = shape->intensity;
    const LightTriple &source = shape->color;
    ColorChannels &converted = position.channels;
    converted.rgb = source.linear();
    converted.rgb.scale(intensity);
    out->color.set(converted.rgb, converted.alpha);
    out->transform[3].set(converted.rgb, light->alpha);
}
}   // namespace f4m_1428d8190

// @f4 0x1428d8870
namespace f4m_1428d8870 {
extern unsigned char DAT_1438cbb7f;

void FUN_1428d8870()
{
    DAT_1438cbb7f = 1;
}
}   // namespace f4m_1428d8870

// @f4 0x1428d8880
namespace f4m_1428d8880 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x38];
	Member40_Object k40;
};

extern void* DAT_14309e338[];
void FUN_1428ce0b0();
void FUN_142805d00(void*, unsigned int);

Object* FUN_1428d8880(Object* apThis)
{
	FUN_1428ce0b0();
	apThis->pVtable = DAT_14309e338;
	FUN_142805d00(&apThis->k40, 3);
	return apThis;
}
}   // namespace f4m_1428d8880

// @f4 0x1428d88c0
namespace f4m_1428d88c0 {
// An object held in an image space effect's array, deleted through its virtual destructor.  src: reasoned
class ImageSpaceEffectItem {
public:
    virtual ~ImageSpaceEffectItem();
};

// NiTArray<ImageSpaceEffectItem*> (Gamebryo array: base, max size, size, used size, grow-by).  src: reasoned (layout)
struct ImageSpaceEffectItemArray {
    void SetAt(uint16_t index, ImageSpaceEffectItem* element)
    {
        if (index >= m_usSize) {
            m_usSize = index + 1;
            if (element) ++m_usESize;
        } else if (element) {
            if (!m_pBase[index]) ++m_usESize;
        } else if (m_pBase[index]) {
            --m_usESize;
        }
        m_pBase[index] = element;
    }

    const void* const* vtable;
    ImageSpaceEffectItem** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// ImageSpaceEffectVLS over its ImageSpaceEffect base.  src: RTTI
struct ImageSpaceEffectVLS_Object {
    const void* const* vtable;
    uint8_t base[0x20];
    ImageSpaceEffectItemArray items;
};

// vtable of ImageSpaceEffectVLS (src: RTTI)
extern const void* const DAT_14309e338[];
// ImageSpaceEffect destructor
void FUN_1428ce190(void* effect);

// src: RTTI (ImageSpaceEffectVLS vtable): its destructor
void DestroyImageSpaceEffectVLS(ImageSpaceEffectVLS_Object* effect)
{
    effect->vtable = DAT_14309e338;
    if (ImageSpaceEffectItem* item = effect->items.m_pBase[0]) {
        delete item;
        effect->items.SetAt(0, nullptr);
    }
    FUN_1428ce190(effect);
}
}   // namespace f4m_1428d88c0

// @f4 0x1428d8930
namespace f4m_1428d8930 {
extern uint8_t DAT_1467334a8;

uint32_t FUN_1428d8930()
{
    return DAT_1467334a8;
}
}   // namespace f4m_1428d8930

// @f4 0x1428d8940
namespace f4m_1428d8940 {
extern uint8_t DAT_1467334a8;

uint32_t FUN_1428d8940(uint8_t value)
{
    uint8_t previous = DAT_1467334a8;
    DAT_1467334a8 = value;
    return previous;
}
}   // namespace f4m_1428d8940

// @f4 0x1428d8cc0
namespace f4m_1428d8cc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428d88c0(void*, int);

void* FUN_1428d8cc0(void* apArg1, int apArg2)
{
    FUN_1428d88c0(apArg1, apArg2);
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
}   // namespace f4m_1428d8cc0

// @f4 0x1428d8d20
namespace f4m_1428d8d20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428d7a40(void*, int);

void* FUN_1428d8d20(void* apArg1, int apArg2)
{
    FUN_1428d7a40(apArg1, apArg2);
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
}   // namespace f4m_1428d8d20

// @f4 0x1428d8da0
namespace f4m_1428d8da0 {
struct Object
{
	void** pVtable;
	unsigned char u8;
	char pad09[0x9f];
	unsigned char ua8;
};
extern void* DAT_14309e3a8[];
void FUN_1428ce0b0(Object* apThis);

Object* FUN_1428d8da0(Object* apThis)
{
	FUN_1428ce0b0(apThis);
	apThis->pVtable = DAT_14309e3a8;
	apThis->ua8 = 0;
	apThis->u8 = 1;
	return apThis;
}
}   // namespace f4m_1428d8da0

// @f4 0x1428d8de0
namespace f4m_1428d8de0 {
// An object held in an image space effect's array, deleted through its virtual destructor.  src: reasoned
class ImageSpaceEffectItem {
public:
    virtual ~ImageSpaceEffectItem();
};

// NiTArray<ImageSpaceEffectItem*> (Gamebryo array: base, max size, size, used size, grow-by).  src: reasoned (layout)
struct ImageSpaceEffectItemArray {
    void SetAt(uint16_t index, ImageSpaceEffectItem* element)
    {
        if (index >= m_usSize) {
            m_usSize = index + 1;
            if (element) ++m_usESize;
        } else if (element) {
            if (!m_pBase[index]) ++m_usESize;
        } else if (m_pBase[index]) {
            --m_usESize;
        }
        m_pBase[index] = element;
    }

    const void* const* vtable;
    ImageSpaceEffectItem** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// ImageSpaceEffectUpsampleDynamicResolution over its ImageSpaceEffect base.  src: RTTI
struct ImageSpaceEffectUpsampleDynamicResolution_Object {
    const void* const* vtable;
    uint8_t base[0x20];
    ImageSpaceEffectItemArray items;
};

// vtable of ImageSpaceEffectUpsampleDynamicResolution (src: RTTI)
extern const void* const DAT_14309e3a8[];
// ImageSpaceEffect destructor
void FUN_1428ce190(void* effect);

// src: RTTI (ImageSpaceEffectUpsampleDynamicResolution vtable): its destructor
void DestroyImageSpaceEffectUpsampleDynamicResolution(ImageSpaceEffectUpsampleDynamicResolution_Object* effect)
{
    effect->vtable = DAT_14309e3a8;
    if (ImageSpaceEffectItem* item = effect->items.m_pBase[0]) {
        delete item;
        effect->items.SetAt(0, nullptr);
    }
    FUN_1428ce190(effect);
}
}   // namespace f4m_1428d8de0

// @f4 0x1428d8fa0
namespace f4m_1428d8fa0 {
// src: PC_PDB_2019 0x1428d8fa0 (declaration types; members are read and written at byte offsets)

extern float DAT_143850cb8;
extern float DAT_143850cbc;
extern uint32_t DAT_14384fd50;
extern uint32_t DAT_14384fd54;
void FUN_14282c460(uint8_t*, int32_t, float, float, float, float);

bool FUN_1428d8fa0(uint8_t* self, uint8_t* a1)
{
    FUN_14282c460((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x30)), 0, DAT_143850cb8, DAT_143850cbc, ((float)(int64_t)((uint32_t)(int64_t)((float)(int64_t)DAT_14384fd50 * DAT_143850cb8) - 1) / (float)(int64_t)DAT_14384fd50), ((float)(int64_t)((uint32_t)(int64_t)((float)(int64_t)DAT_14384fd54 * DAT_143850cbc) - 1) / (float)(int64_t)DAT_14384fd54));
    return true;
}
}   // namespace f4m_1428d8fa0
