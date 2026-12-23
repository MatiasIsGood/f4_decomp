// src/f4staging/f4blk_142870000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x14287b130
namespace f4m_14287b130 {
extern "C" float powf(float, float);

struct SkyColor {
    float r, g, b, a;
    SkyColor linear() const {
        SkyColor result = {powf(r, 2.2f), powf(g, 2.2f), powf(b, 2.2f), a};
        return result;
    }
};
struct SkyMatrix {
    __m128 row[4];
    void storeTransposed3(__m128 *dst) const {
        __m128 loXY = _mm_shuffle_ps(row[0], row[1], 0x44);
        __m128 hiXY = _mm_shuffle_ps(row[0], row[1], 0xee);
        __m128 loZW = _mm_shuffle_ps(row[2], row[3], 0x44);
        __m128 hiZW = _mm_shuffle_ps(row[2], row[3], 0xee);
        SkyMatrix m;
        m.row[0] = _mm_shuffle_ps(loXY, loZW, 0x88);
        m.row[1] = _mm_shuffle_ps(loXY, loZW, 0xdd);
        m.row[2] = _mm_shuffle_ps(hiXY, hiZW, 0x88);
        m.row[3] = _mm_shuffle_ps(hiXY, hiZW, 0xdd);
        _mm_store_ps(dst[0].m128_f32, m.row[0]);
        _mm_store_ps(dst[1].m128_f32, m.row[1]);
        _mm_store_ps(dst[2].m128_f32, m.row[2]);
    }
};
extern const __m128 DAT_142c48f60;
struct SkyTransform {
    __m128 rotation[3], translationScale;
    SkyMatrix relativeTo(__m128 origin) const {
        __m128 scale = _mm_shuffle_ps(translationScale, translationScale, 0xff);
        __m128 pos = _mm_sub_ps(translationScale, origin);
        pos = _mm_shuffle_ps(pos, pos, 0x27);
        pos = _mm_move_ss(pos, DAT_142c48f60);
        pos = _mm_shuffle_ps(pos, pos, 0x27);
        __m128 basis0 = _mm_mul_ps(rotation[0], scale);
        __m128 basis1 = _mm_mul_ps(rotation[1], scale);
        __m128 basis2 = _mm_mul_ps(rotation[2], scale);
        SkyMatrix m = {{basis0, basis1, basis2, pos}};
        return m;
    }
};
struct __declspec(align(16)) SceneTransform {
    __m128 rotation[3];
    float x, y, z, scale;
    SceneTransform() : scale(1.0f) {}
    SceneTransform &operator=(const SceneTransform &rhs) {
        rotation[0] = rhs.rotation[0];
        rotation[1] = rhs.rotation[1];
        rotation[2] = rhs.rotation[2];
        _mm_store_ps(&x, _mm_load_ps(&rhs.x));
        return *this;
    }
    SkyTransform packed() const {
        SkyTransform t = {{rotation[0], rotation[1], rotation[2]}, _mm_load_ps(&x)};
        return t;
    }
};
struct SkyGeometry {
    char sceneAndLocal[0x70];
    SceneTransform world;
    float worldBound[4];
    SceneTransform previousWorld;
    SceneTransform getWorld() const { return world; }
    SceneTransform getPrevious() const { return previousWorld; }
};
struct SkyTexture {
    char textureInfo[0x38];
    void *rendererTexture;
};
struct SkyProperty {
    char shaderProperty[0x70];
    SkyColor color;
    SkyTexture *base, *blend;
    char textureState[0x10];
    float blendFactor;
    unsigned short layer;
    bool useBlend;
    int type;
};
struct BSRenderPass {
    char linkAndShader[0x10];
    SkyProperty *property;
    SkyGeometry *geometry;
};
struct BSSkyShader {
    char shaderData[0x118];
    unsigned technique;
    void SetupGeometry(BSRenderPass *pass);
};
struct SkySamplerMask {
    unsigned bits;
    void set(unsigned slot) { bits |= 1u << slot; }
};
struct SkyState {
    unsigned dirty;
    char shaderState[0x14];
    SkySamplerMask samplerDirty;
    char renderState[0xc8 - 0x1c];
    unsigned blendMode;
    char textures[0x360 - 0xcc];
    unsigned addressMode[16], filterMode[16];
    char resourceState[0x630 - 0x3e0];
    void *vertexConstants;
    void *otherBuffers[2];
    void *pixelConstants;
    char cameraState[0x6b0 - 0x650];
    __m128 origin, previousOrigin;
    char cameraMatrices[0x7a0 - 0x6d0];
    SkyMatrix viewProjection;
};
struct SkyRenderer {
    char deviceData[0x1b70];
    SkyState state;
};
struct SkyCamera {
    char cameraData[0x570];
    __m128 position;
};
struct SkySettings {
    char materialData[0x9c];
    float scale;
};
struct SkyLayout {
    unsigned char slots[0x80];
};
struct SkyGroup {
    void *buffer;
    float *data;
};
struct SkyMappedResource {
    void *data;
    unsigned rowPitch, depthPitch;
};
struct SkyDevice;
typedef void (*SkyBind)(SkyDevice *, unsigned, unsigned, void *const *);
struct SkyDeviceMethods {
    void *baseMethods[7];
    SkyBind VSSetConstantBuffers;
    void *drawMethods[6];
    long (*Map)(SkyDevice *, void *, unsigned, unsigned, unsigned, SkyMappedResource *);
    void (*Unmap)(SkyDevice *, void *, unsigned);
    SkyBind PSSetConstantBuffers;
};
struct SkyDevice {
    SkyDeviceMethods *methods;
};
struct SkyShaderManager;
struct SkyOffset { float x, y; };
extern SkyOffset DAT_146732a10[], DAT_146722200;
extern SkyShaderManager DAT_1461e0900;
extern SkyRenderer *DAT_1461ddc68;
extern __declspec(thread) SkyRenderer *DAT_146a8cb20;
extern __declspec(thread) SkyDevice *DAT_146a8cb18;
extern SkyLayout *DAT_146732e10, *DAT_146732e28;
extern SkyTexture *DAT_146541fc0, *DAT_146542000;
extern SkySettings *DAT_1467220e8;
extern SkyColor DAT_143848cb0, DAT_1467329d8, DAT_1467329e8, DAT_1467329f8;
extern void FUN_141d1ebb0();
extern SkyGroup *FUN_141d099e0(SkyRenderer *, SkyLayout *, unsigned);
extern SkyGroup *FUN_141d09a70(SkyRenderer *, SkyLayout *, unsigned);
extern SkyMatrix &FUN_14064bb00(SkyMatrix &, const SkyMatrix &, const SkyMatrix &);
extern SkyCamera *FUN_1427d6ff0();
extern void FUN_140aec4b0(SkyShaderManager *, unsigned, void *);
extern void FUN_141d20e30(SkyShaderManager *, unsigned, unsigned, unsigned);

static inline SkyState &currentState() {
    return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}
static inline void mapGroup(SkyGroup *group) {
    if (group->buffer) {
        SkyMappedResource mapped;
        DAT_146a8cb18->methods->Map(DAT_146a8cb18, group->buffer, 0, 4, 0, &mapped);
        group->data = static_cast<float *>(mapped.data);
    }
}
static inline void bindSkyTexture(unsigned slot, SkyTexture *texture) {
    FUN_140aec4b0(&DAT_1461e0900, slot, texture ? texture->rendererTexture : 0);
}

static inline void storeProjected(SkyMatrix *projected, SkyMatrix value, SkyState &viewState) {
    if (projected) {
        SkyMatrix productStorage;
        const SkyMatrix &product = FUN_14064bb00(productStorage, value, viewState.viewProjection);
        *projected = product;
    }
}

static inline void finishSkyState(int type) {
    if (type == 0 || type == 6) {
        SkyState &state = currentState();
        if (state.blendMode != 2) {
            state.blendMode = 2;
            state.dirty |= 16;
        }
    }
}

// src: RTTI BSSkyShader and BSShader virtual slot 7
void BSSkyShader::SetupGeometry(BSRenderPass *pass) {
    SkyLayout *layout = DAT_146732e10;
    FUN_141d1ebb0();
    SkyGroup *vertex = FUN_141d099e0(DAT_146a8cb20, layout, 2);
    mapGroup(vertex);
    layout = DAT_146732e28;
    FUN_141d1ebb0();
    SkyGroup *pixel = FUN_141d09a70(DAT_146a8cb20, layout, 2);
    mapGroup(pixel);
    unsigned mode = technique;
    SceneTransform worldSource, previousSource;
    worldSource = pass->geometry->getWorld();
    previousSource = pass->geometry->getPrevious();
    SkyTransform world = worldSource.packed();
    SkyTransform previous = previousSource.packed();
    SkyProperty *property = pass->property;
    SkyMatrix *projected = 0;
    __m128 *rows = 0;
    __m128 *oldRows = 0;
    if (DAT_146732e10->slots[0x68] != 255)
        projected = reinterpret_cast<SkyMatrix *>(vertex->data + DAT_146732e10->slots[0x68]);
    if (DAT_146732e10->slots[0x69] != 255)
        rows = reinterpret_cast<__m128 *>(vertex->data + DAT_146732e10->slots[0x69]);
    if (DAT_146732e10->slots[0x6d] != 255)
        oldRows = reinterpret_cast<__m128 *>(vertex->data + DAT_146732e10->slots[0x6d]);
    SkyMatrix relative = world.relativeTo(currentState().origin);
    storeProjected(projected, relative, currentState());
    if (rows)
        relative.storeTransposed3(rows);
    if (oldRows)
        previous.relativeTo(currentState().previousOrigin).storeTransposed3(oldRows);
    unsigned char eyeSlot = DAT_146732e10->slots[0x6b];
    if (eyeSlot != 255) {
        float *eye = vertex->data + eyeSlot;
        const __m128 &origin = currentState().origin;
        __m128 diff = _mm_sub_ps(FUN_1427d6ff0()->position, origin);
        eye[0] = diff.m128_f32[0];
        eye[1] = diff.m128_f32[1];
        eye[2] = diff.m128_f32[2];
    }
    int type = property->type;
    unsigned char paramsSlot = DAT_146732e28->slots[0x58];
    if (paramsSlot != 255) {
        float *params = pixel->data + paramsSlot;
        if (property->type == 3) {
            params[0] = property->blendFactor;
            if (mode == 7 && !property->useBlend)
                params[0] = 1.0f - params[0];
            unsigned char slot = DAT_146732e10->slots[0x6c];
            SkyOffset &offset = slot != 255 ? *reinterpret_cast<SkyOffset *>(vertex->data + slot) : DAT_146722200;
            offset = DAT_146732a10[property->layer];
        }
        if (type != 6 && type != 1)
            params[1] = DAT_1467220e8->scale;
        else
            params[1] = 0.0f;
    }
    unsigned char colorsSlot = DAT_146732e10->slots[0x6a];
    if (colorsSlot != 255) {
        SkyColor *colors = reinterpret_cast<SkyColor *>(vertex->data + colorsSlot);
        switch (type) {
        case 0: case 1: case 3: case 5: case 6: case 7:
            colors[0] = property->color.linear();
            colors[1] = DAT_143848cb0;
            colors[2] = DAT_143848cb0;
            break;
        case 2:
            colors[0] = DAT_1467329d8.linear();
            colors[1] = DAT_1467329e8.linear();
            colors[2] = DAT_1467329f8.linear();
            break;
        default:
            colors[0].r = 0.0f;
            colors[0].g = 0.0f;
            colors[0].b = 0.0f;
            colors[0].a = 1.0f;
            colors[1].r = 0.0f;
            colors[1].g = 0.0f;
            colors[1].b = 0.0f;
            colors[2].r = 0.0f;
            colors[2].g = 0.0f;
            colors[2].b = 0.0f;
            break;
        }
    }
    FUN_141d1ebb0();
    if (vertex->buffer)
        DAT_146a8cb18->methods->Unmap(DAT_146a8cb18, vertex->buffer, 0);
    if (pixel->buffer)
        DAT_146a8cb18->methods->Unmap(DAT_146a8cb18, pixel->buffer, 0);
    FUN_141d1ebb0();
    SkyState &bindings = currentState();
    if (vertex->buffer != bindings.vertexConstants) {
        DAT_146a8cb18->methods->VSSetConstantBuffers(DAT_146a8cb18, 2, 1, &vertex->buffer);
        bindings.vertexConstants = vertex->buffer;
    }
    if (pixel->buffer != bindings.pixelConstants) {
        DAT_146a8cb18->methods->PSSetConstantBuffers(DAT_146a8cb18, 2, 1, &pixel->buffer);
        bindings.pixelConstants = pixel->buffer;
    }
    bool applyPrimarySampler = false;
    switch (mode) {
    case 0: case 3:
        if (property->base)
            bindSkyTexture(0, property->base);
        else
            bindSkyTexture(0, DAT_146541fc0);
        applyPrimarySampler = true;
        break;
    case 2: case 4: case 5: case 6: case 8: {
        if (property->base)
            bindSkyTexture(0, property->base);
        else
            bindSkyTexture(0, DAT_146542000);
        SkyState &state = currentState();
        if (state.addressMode[0] != 3) {
            state.addressMode[0] = 3;
            state.samplerDirty.set(0);
        }
        if (state.filterMode[0] != 1) {
            state.samplerDirty.set(0);
            state.filterMode[0] = 1;
        }
        if (mode == 6) {
            SkyTexture *texture = property->blend ? property->blend : property->base;
            if (texture) {
                bindSkyTexture(1, texture);
                FUN_141d20e30(&DAT_1461e0900, 1, 3, 1);
            }
        }
        break;
    }
    case 7: {
        SkyTexture *texture = property->base;
        if (property->useBlend)
            texture = property->blend;
        if (texture)
            bindSkyTexture(0, texture);
        else
            bindSkyTexture(0, DAT_146542000);
        applyPrimarySampler = true;
        break;
    }
    default:
        finishSkyState(type);
        return;
    }
    if (applyPrimarySampler)
        FUN_141d20e30(&DAT_1461e0900, 0, 3, 1);
    finishSkyState(type);
}
}   // namespace f4m_14287b130

// @f4 0x14287bad0
namespace f4m_14287bad0 {
extern uint64_t volatile DAT_1461ddc68;
extern __declspec(thread) bool DAT_146a8cb20[];

static __forceinline void Help_1(__int64 v1001)
{
    if ((unsigned int)*(int*)(200 + (char*)(v1001)) != (int)0)
    {
        *(unsigned int*)((char*)(v1001)) |= (unsigned int)16;
        *(int*)((char*)(v1001) + 200u) = (unsigned int)((unsigned int)0);
    }
}

static __forceinline char Cond_1(int v1002)
{
    return v1002 != (unsigned int)0;
}

static inline void Help_2(__int64& v1001, __int64 v1007)
{
    v1001 = (__int64)(v1007 + (__int64)7024);
}

__int64 FUN_14287bad0(__int64 a0, __int64 a1)
{
    __int64 v1007;
    __int64 v1001;
    v1001 = ((*(__int64*)((char*)((__int64)(a1)) + 0x10)));
    unsigned int v1002 = (unsigned int)((*(int*)((char*)(v1001) + 168)));
    if (Cond_1(v1002))
    {
        if (v1002 != (unsigned int)0x6u)
        {
            goto tail_p2;
        }
    }
    v1007 = (__int64)(((__int64)(*(__int64*)DAT_146a8cb20)));
    if (v1007 == (__int64)0)
    {
        v1007 = (__int64)DAT_1461ddc68;
    }
    Help_2(v1001, v1007);
    Help_1(v1001);
tail_p2:
    return (__int64)((v1001));
}
}   // namespace f4m_14287bad0

// @f4 0x14287bb30
namespace f4m_14287bb30 {
int FUN_1400431d0(char* buffer, size_t bufferSize, const char* format, ...);

class BSSkyShader {
public:
    virtual void GetTechniqueName(uint32_t techniqueID, char* buffer, uint32_t bufferSize);
};

// src: reasoned name from the technique name strings; stand-in class declaration
void BSSkyShader::GetTechniqueName(uint32_t techniqueID, char* buffer, uint32_t bufferSize) {
    switch (techniqueID) {
        case 0:
            FUN_1400431d0(buffer, bufferSize, "BSSkySunOcclude");
            break;
        case 8:
            FUN_1400431d0(buffer, bufferSize, "BSSkySunGlare");
            break;
        case 2:
            FUN_1400431d0(buffer, bufferSize, "BSSkyMoonAndStarsMask");
            break;
        case 3:
            FUN_1400431d0(buffer, bufferSize, "BSSkyStars");
            break;
        case 5:
            FUN_1400431d0(buffer, bufferSize, "BSSkyClouds");
            break;
        case 6:
            FUN_1400431d0(buffer, bufferSize, "BSSkyCloudsLerp");
            break;
        case 7:
            FUN_1400431d0(buffer, bufferSize, "BSSkyCloudsFade");
            break;
        case 4:
            FUN_1400431d0(buffer, bufferSize, "BSSkyTexture");
            break;
        case 1:
            FUN_1400431d0(buffer, bufferSize, "BSSky");
            break;
    }
}
}   // namespace f4m_14287bb30

// @f4 0x14287bc30
namespace f4m_14287bc30 {
// src: PC_PDB_2019 0x14287bc30

extern volatile __int64 DAT_146732a10[32];

class BSSkyShader
{
public:
	static void ResetCloudTexcoordOffsets();
};

void BSSkyShader::ResetCloudTexcoordOffsets()
{
	for (int i = 0; i < 32; ++i)
	{
		DAT_146732a10[i] = 0;
	}
}
}   // namespace f4m_14287bc30

// @f4 0x14287bc60
namespace f4m_14287bc60 {
// Returns argument 1 unchanged.
int FUN_14287bc60(int value) { return value; }
}   // namespace f4m_14287bc60

// @f4 0x14287bc70
namespace f4m_14287bc70 {
int FUN_14287bc70(void* self) { return 9; }
}   // namespace f4m_14287bc70

// @f4 0x14287bc80
namespace f4m_14287bc80 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14287bc80(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14287bc80

// @f4 0x14287bc90
namespace f4m_14287bc90 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14287bc90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14287bc90

// @f4 0x14287bd20
namespace f4m_14287bd20 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_14287bd20(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14287bd20

// @f4 0x14287bd40
namespace f4m_14287bd40 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_14287bd40(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14287bd40

// @f4 0x14287bd70
namespace f4m_14287bd70 {
extern const unsigned char DAT_1430990c8[];
extern const unsigned char DAT_143099138[];
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void* DAT_1467329c0;

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f450(void* cbuffer, unsigned int* initFence);

// MemoryManager::Deallocate  // src: PDB 1.10.155
extern void FUN_141b0f2e0(void* cbuffer, void* ptr, bool zero);

// BSShader::~BSShader  // src: PDB 1.10.155
extern void FUN_142890d10(void* self);

struct BSSkyShader {
    const void* vftableNiRefObject;     // 0x00 // src: PDB 1.10.155
    char pad08[0x08];                   // 0x08
    const void* vftableBSReloadShaderI; // 0x10 // src: PDB 1.10.155
};

// BSSkyShader::`scalar deleting destructor'  // src: PDB 1.10.155
BSSkyShader* FUN_14287bd70(BSSkyShader* self, unsigned int flags)
{
    self->vftableNiRefObject = DAT_1430990c8;
    self->vftableBSReloadShaderI = DAT_143099138;
    DAT_1467329c0 = nullptr;
    FUN_142890d10(self);

    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }

    return self;
}
}   // namespace f4m_14287bd70

// @f4 0x14287beb0
namespace f4m_14287beb0 {
class MemoryManager;
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiCloningProcess;

// src: RTTI (.?AVBSSkyShaderProperty@@); the fields this function copies
struct BSSkyShaderPropertyCloneView {
    uint8_t unk00[8];
};

BSSkyShaderPropertyCloneView* FUN_14287c260(void* memory);   // the constructor; returns the object
void FUN_14287bf40(BSSkyShaderPropertyCloneView* object, BSSkyShaderPropertyCloneView* clone, NiCloningProcess& process);  // copies the members

// src: RTTI (slot 26 of BSSkyShaderProperty's vtable) and Gamebryo (CreateClone): a new BSSkyShaderProperty on the engine heap (0xb0 bytes) with the base members copied.
BSSkyShaderPropertyCloneView* CreateClone(BSSkyShaderPropertyCloneView* object, NiCloningProcess& process)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    BSSkyShaderPropertyCloneView* clone = memory ? FUN_14287c260(memory) : 0;
    FUN_14287bf40(object, clone, process);
    return clone;
}
}   // namespace f4m_14287beb0

// @f4 0x14287bf40
namespace f4m_14287bf40 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};

void FUN_1427bb730();

int FUN_14287bf40(__int64 obj, __int64 obj2)
{
    __int64 ptr2;
    __int64 ptr3;
    int value;
    FUN_1427bb730();
    __int64 cursor = obj + 128;
    __int64 count = 3;
    __int64 ptr = obj2 - obj;
    do {
        ptr2 = *(__int64*)cursor;
        ptr3 = *(__int64*)((char*)ptr + cursor);
        if (ptr2 != ptr3) {
            if (ptr3 != 0) {
                _InterlockedIncrement((long*)((char*)ptr3 + 8));
            }
            *(__int64*)cursor = ptr3;
            if (ptr2 != 0) {
                value = _InterlockedDecrement((long*)((char*)ptr2 + 8));
                if (value == 0) {
                    ((VObject*)ptr2)->Unk_01();
                }
            }
        }
        cursor = cursor + 8;
        count = count - 1;
    } while (count != 0);
    *(int*)((char*)obj2 + 0xa0) = (unsigned int)*(int*)((char*)obj + 0xa0);
    unsigned int result = *(int*)((char*)obj + 0xa8);
    *(int*)((char*)obj2 + 0xa8) = result;
    return result;
}
}   // namespace f4m_14287bf40

// @f4 0x14287bfe0
namespace f4m_14287bfe0 {
// src: modding community (NiBinaryStream: Read is slot 5, the count so far at +8)
class SkyShaderBinaryStream {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);   // slot 5

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398)
struct SkyShaderStream {
    uint8_t unk000[0x398];
    SkyShaderBinaryStream* input;   // 398
};

// src: modding community (NiStreamLoadBinary, inlined)
template <class T>
inline void SkyShaderLoadBinary(SkyShaderStream& stream, T& value)
{
    SkyShaderBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

// src: reasoned layout from this function: the load-time scratch data (built by FUN_14283ab50, destroyed by
// FUN_14283aba0)
struct SkyShaderLoadData {
    uint8_t unk00[0x40];
};

// src: RTTI (.?AVBSSkyShaderProperty@@, a BSShaderProperty); the fields this function loads
struct BSSkyShaderPropertyView {
    uint8_t unk00[0x98];
    uint8_t name[8];        // 98 (a BSFixedString)
    uint8_t unkA0[4];
    uint16_t cloudIndex;    // A4
    uint8_t unkA6[2];
    uint32_t skyType;       // A8 (3: clouds, numbered as they load)
};

extern uint32_t DAT_146732b10;   // the next cloud number
void FUN_14283ab50(SkyShaderLoadData* data) throw();                                                 // builds the scratch data
void FUN_14283aba0(SkyShaderLoadData* data) throw();                                                 // destroys it
void FUN_1427bb860(BSSkyShaderPropertyView* property, SkyShaderStream& stream, SkyShaderLoadData* data) throw();  // BSShaderProperty's load
void FUN_141bb9b80(SkyShaderStream& stream, void* name) throw();                                     // loads a fixed string
void FUN_1427bc560(BSSkyShaderPropertyView* property, SkyShaderLoadData* data, uint32_t flags) throw();  // finishes the load

// src: RTTI (slot 27 of BSSkyShaderProperty's vtable) and Gamebryo (LoadBinary): the base property, the texture
// name and the sky type; clouds get the next cloud number.
void LoadBinary(BSSkyShaderPropertyView* property, SkyShaderStream& stream)
{
    SkyShaderLoadData data;
    FUN_14283ab50(&data);
    FUN_1427bb860(property, stream, &data);
    FUN_141bb9b80(stream, property->name);
    SkyShaderLoadBinary(stream, property->skyType);
    if (property->skyType == 3) {
        property->cloudIndex = static_cast<uint16_t>(DAT_146732b10++);
    }
    FUN_1427bc560(property, &data, 0);
    FUN_14283aba0(&data);
}
}   // namespace f4m_14287bfe0
