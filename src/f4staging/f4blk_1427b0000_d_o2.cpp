// src/f4staging/f4blk_1427b0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"

// @f4 0x1427bd000
namespace f4m_1427bd000 {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);

struct Vtbl_1427bd000 {
    uint8_t unk00[0x148];
    const char* (__fastcall* get)(void* self, uint32_t id);
};

struct Cls_1427bd000 {
    Vtbl_1427bd000* vtable;
};

extern "C" bool FUN_1427bd000(Cls_1427bd000* self, Cls_1427bd000* other, uint32_t id)
{
    const char* a = self->vtable->get(self, id);
    const char* b = other->vtable->get(other, id);
    if (a != b) {
        if (a == nullptr || b == nullptr) {
            return false;
        }
        if (_stricmp(a, b) != 0) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1427bd000

// @f4 0x1427bd080
namespace f4m_1427bd080 {
struct BSFixedString_1427bd080
{
    const char* data;
};

// The binary input of a stream.
struct StreamInput_1427bd080
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual uint64_t Read(void* buffer, uint32_t size); // slot 5

    uint64_t position; // 0x08
};

// src: RTTI
class NiStream
{
public:
    void FUN_141bb9b80(BSFixedString_1427bd080* string); // reads a string

    uint8_t                unk000[0x398];
    StreamInput_1427bd080* input; // 0x398
};

// src: RTTI
class BSShaderTextureSet
{
public:
    void FUN_1427bd080(NiStream* stream);

    uint8_t                 unk00[0x10];
    BSFixedString_1427bd080 textures[1]; // 0x10
};

void FUN_141b94a40(BSShaderTextureSet* object, NiStream* stream); // base class load

// Loads the texture paths: a count, then one string per texture.
void BSShaderTextureSet::FUN_1427bd080(NiStream* stream)
{
    FUN_141b94a40(this, stream);
    StreamInput_1427bd080* in = stream->input;
    int32_t count = 0;
    in->position += in->Read(&count, 4);
    for (int32_t i = 0; i < count; ++i)
    {
        stream->FUN_141bb9b80(&textures[i]);
    }
}
}   // namespace f4m_1427bd080

// @f4 0x1427bd110
namespace f4m_1427bd110 {
void FUN_141b94a50();

void FUN_1427bd110(void)
{
    FUN_141b94a50();
    return;
}
}   // namespace f4m_1427bd110

// @f4 0x1427bd120
namespace f4m_1427bd120 {
void FUN_141b94a60();

void FUN_1427bd120(void)
{
    FUN_141b94a60();
    return;
}
}   // namespace f4m_1427bd120

// @f4 0x1427bd130
namespace f4m_1427bd130 {
// src: modding community (NiBinaryStream: Write is slot 6, the count so far at +8)
class TextureSetBinaryStream {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05();
    virtual size_t Write(const void* buffer, size_t bytes);   // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its output stream at +0x3A0)
struct TextureSetStream {
    uint8_t unk000[0x3a0];
    TextureSetBinaryStream* output;   // 3A0
};

// src: modding community (NiStreamSaveBinary, inlined)
template <class T>
inline void TextureSetSaveBinary(TextureSetStream& stream, const T& value)
{
    TextureSetBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSShaderTextureSet@@); the fields this function saves
struct BSShaderTextureSetView {
    uint8_t unk00[0x10];
    uint8_t textures[10][8];   // 10 (ten BSFixedString paths)
};

void FUN_141b94a80(BSShaderTextureSetView* set, TextureSetStream& stream);   // NiObject::SaveBinary
const char* FUN_141b41fe0(const void* path);                                // BSFixedString::c_str
void FUN_141bb99c0(TextureSetStream& stream, const char* text);             // NiStream::SaveCString

// src: RTTI (slot 30 of BSShaderTextureSet's vtable) and Gamebryo (SaveBinary): the base object, the texture count
// (10), then each texture path.
void SaveBinary(BSShaderTextureSetView* set, TextureSetStream& stream)
{
    FUN_141b94a80(set, stream);
    uint32_t count = 10;
    TextureSetSaveBinary(stream, count);
    for (uint32_t i = 0; i < 10; ++i) {
        FUN_141bb99c0(stream, FUN_141b41fe0(set->textures[i]));
    }
}
}   // namespace f4m_1427bd130

// @f4 0x1427bd1c0
namespace f4m_1427bd1c0 {
class BSShaderTextureSet;

bool FUN_1427bd1c0(const BSShaderTextureSet*)
{
    return false;
}
}   // namespace f4m_1427bd1c0

// @f4 0x1427bd2b0
namespace f4m_1427bd2b0 {
// Pooled string handle (one pointer).
struct TexturePath {
    const char* data;
};

// Texture set of a shader property: reference-counted object with one path per texture slot.  src: RTTI
class BSShaderTextureSet {
public:
    TexturePath* FUN_1427bd2b0(int texture);

    const void* const* vtable;
    uint32_t refCount;
    TexturePath textures[10];
};

// Returns the path stored for a texture slot.
TexturePath* BSShaderTextureSet::FUN_1427bd2b0(int texture)
{
    return &textures[texture];
}
}   // namespace f4m_1427bd2b0

// @f4 0x1427bd2d0
namespace f4m_1427bd2d0 {
struct Object_1427bd2d0 {
    char pad00[0x10];
    char entries[1][8];  // 10
};
void FUN_141b41fe0(void* entry);

// Calls FUN_141b41fe0 on 8-byte entry index of the array at +0x10.
void FUN_1427bd2d0(Object_1427bd2d0* object, int32_t index)
{
    FUN_141b41fe0(object->entries[index]);
}
}   // namespace f4m_1427bd2d0

// @f4 0x1427bd2f0
namespace f4m_1427bd2f0 {
// src: PDB 1.10.155 (NiPointer: the member m_pObject and the member Acquire; the constructors, assignment and destructor are the library's usual bodies)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject) { if (apObject) apObject->IncRefCount(); }
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject) {
            T* pkPrevious = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            if (pkPrevious)
                pkPrevious->DecRefCount();
        }
        return *this;
    }
    bool operator==(const NiPointer& arPtr) const { return m_pObject == arPtr.m_pObject; }
    bool operator!=(const NiPointer& arPtr) const { return m_pObject != arPtr.m_pObject; }

    T* Acquire(T* apObject) { if (apObject) apObject->IncRefCount(); return apObject; }

    T* m_pObject;
};

// src: RTTI (NiObject)
class NiObject : public NiRefObject {
};
class NiGeometry : public NiObject {
};
class BSTriShape : public NiObject {
};

// src: RTTI (NiTNewInterface)
template <class T>
class NiTNewInterface {
};

// src: RTTI (NiTexture)
class NiTexture : public NiObject {
};

// src: PDB 1.10.155 (BSShaderProperty::TextureTypeEnum)
class BSShaderProperty {
public:
    enum TextureTypeEnum { TEXTYPE_DIFFUSE = 0, TEXTYPE_NORMAL = 1, TEXTYPE_GLOW = 2, TEXTYPE_HEIGHT = 3, TEXTYPE_ENV = 4 };
};

// src: PDB 1.10.155 (BSShaderTextureSet: size 0x60, GetTextureFilename at vtable offset 0x148, GetTexture at 0x158; the texture-name array at +0x10 is left as a gap)
class BSShaderTextureSet : public NiObject {
public:
    virtual ~BSShaderTextureSet();
    virtual void unknown010();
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
    virtual const char* GetTextureFilename(BSShaderProperty::TextureTypeEnum aiType) const;
    virtual void unknown150();
    virtual void GetTexture(BSShaderProperty::TextureTypeEnum aiType, NiPointer<NiTexture>& aspTexture, bool abSRGB) const;

    unsigned char unknownData010[0x50];
};

// src: PDB 1.10.155 (BSShaderManager::GetTexture, static: const char*, bool, NiPointer<NiTexture>&, bool, bool, bool)
class BSShaderManager {
public:
    static void GetTexture(const char*, bool, NiPointer<NiTexture>&, bool, bool, bool);
};

extern __declspec(thread) bool DAT_146a8d540;
extern NiPointer<NiTexture> DAT_146541ff8;
extern NiPointer<NiTexture> DAT_146542000;

// src: PC_PDB_2019 0x1427bd2f0
void BSShaderTextureSet::GetTexture(BSShaderProperty::TextureTypeEnum aiType, NiPointer<NiTexture>& aspTexture, bool abSRGB) const
{
    const char* pcName = GetTextureFilename(aiType);
    if (pcName && *pcName) {
        BSShaderManager::GetTexture(pcName, true, aspTexture, aiType == BSShaderProperty::TEXTYPE_ENV, abSRGB, DAT_146a8d540);
        return;
    }
    aspTexture = abSRGB ? DAT_146542000 : DAT_146541ff8;
}
}   // namespace f4m_1427bd2f0

// @f4 0x1427bd3c0
namespace f4m_1427bd3c0 {
struct FixedTexturePath
{
    const char* text;
};

struct ShaderTextureSet
{
    void* dispatch;
    uint64_t referenceState;
    FixedTexturePath paths[8];

    void FUN_1427bd3c0(int32_t slot, const char* path);
};

extern FixedTexturePath DAT_1458d4170;
extern uint32_t DAT_1458d4178;

void FUN_141b41d40(FixedTexturePath* path, const char* text);
void FUN_141b41e70(FixedTexturePath* path, const char* text);
void FUN_141b41ed0(FixedTexturePath* path, const FixedTexturePath* source);
void DAT_142b57d10();
void FUN_142936bcc(void (*cleanup)());

void ShaderTextureSet::FUN_1427bd3c0(int32_t slot, const char* path)
{
    if (path && *path)
        return FUN_141b41e70(&paths[slot], path);

    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, "");
        FUN_142936bcc(DAT_142b57d10);
    }
    return FUN_141b41ed0(&paths[slot], &DAT_1458d4170);
}
}   // namespace f4m_1427bd3c0

// @f4 0x1427bd450
namespace f4m_1427bd450 {
// Refcounted slot assignment: *dst = *src (src: callee at 0x141b41ed0).
void FUN_141b41ed0(void** dst, void** src);

struct TargetData {
    uint64_t m_header[2];
    void* m_slots[10];
};

void FUN_1427bd450(TargetData* self, TargetData* other)
{
    for (int i = 0; i < 10; ++i) {
        FUN_141b41ed0(&self->m_slots[i], &other->m_slots[i]);
    }
}
}   // namespace f4m_1427bd450

// @f4 0x1427bd4a0
namespace f4m_1427bd4a0 {
// The thread-local byte written by the setter.  src: reasoned name
extern "C" __declspec(thread) uint8_t DAT_146a8d540;

// Stores the flag in this thread's slot.  src: reasoned name
void ThreadFlag_Set(uint8_t value)
{
    DAT_146a8d540 = value;
}
}   // namespace f4m_1427bd4a0

// @f4 0x1427bd4d0
namespace f4m_1427bd4d0 {
void FUN_1427bd1d0();

void FUN_1427bd4d0(void)
{
    FUN_1427bd1d0();
    return;
}
}   // namespace f4m_1427bd4d0

// @f4 0x1427bd4e0
namespace f4m_1427bd4e0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1427bd4e0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1427bd4e0

// @f4 0x1427bd4f0
namespace f4m_1427bd4f0 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1427bd4f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1427bd4f0

// @f4 0x1427bd580
namespace f4m_1427bd580 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1427bd580(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1427bd580

// @f4 0x1427bd5a0
namespace f4m_1427bd5a0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_1427bd5a0(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1427bd5a0

// @f4 0x1427bd5d0
namespace f4m_1427bd5d0 {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// src: RTTI
class BSShaderProperty {
public:
    // src: modding community (Buffout 4 PDB)
    enum TextureTypeEnum {
    };
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamSave<BSShaderProperty::TextureTypeEnum>(NiBinaryStream& stream, BSShaderProperty::TextureTypeEnum* values, uint32_t count)
{
    uint32_t elementSize = sizeof(BSShaderProperty::TextureTypeEnum);
    stream.Write(values, count * elementSize);
}
}   // namespace f4m_1427bd5d0

// @f4 0x1427bd600
namespace f4m_1427bd600 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    Stream* stream;

    void FUN_1427bd600(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::FUN_1427bd600(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 4);
}
}   // namespace f4m_1427bd600

// @f4 0x1427bd630
namespace f4m_1427bd630 {
extern "C" void FUN_141b10d00(void* self) throw();
extern "C" void FUN_141b10fd0(void* self) throw();

class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString(const char* text) throw();
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();

    void* handle;
};

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}

    uint32_t refCount;
};

struct NiColor {
    NiColor() {}
    NiColor(float rr, float gg, float bb) : r(rr), g(gg), b(bb) {}

    float r;
    float g;
    float b;
};

struct NiColorA {
    NiColorA() {}
    NiColorA(float rr, float gg, float bb, float aa) : r(rr), g(gg), b(bb), a(aa) {}

    float r;
    float g;
    float b;
    float a;
};

struct NiPoint2 {
    NiPoint2() {}
    NiPoint2(float xx, float yy) : x(xx), y(yy) {}

    float x;
    float y;
};

extern "C" NiColor DAT_145c0a048;
extern "C" NiColorA DAT_143848cb0;
extern "C" NiColor DAT_143848c30;

struct NiAlphaProperty {
    enum AlphaFunction : int {};
    enum TestFunction : int {};
};

struct BSGraphics {
    enum TextureAddressMode : int {};
};

class BSShaderTextureSet;
class BSLightingShaderPropertyFloatController;
class BSLightingShaderPropertyUShortController;
class BSLightingShaderPropertyColorController;
class BSEffectShaderPropertyFloatController;
class BSEffectShaderPropertyColorController;
class BSNiAlphaPropertyTestRefController;

template <class T, class Allocator>
struct BSTArray {
    BSTArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

inline const BSFixedString& BSShaderDataEmptyPath() {
    static BSFixedString empty("");
    return empty;
}

class BSShaderData : public BSIntrusiveRefCounted {
public:
    enum LightingShaderEnum : int {};

    BSShaderData();

    LightingShaderEnum eLightingShader;
    bool bSpecularEnabled;
    NiColor SpecularColor;
    float fSpecularMult;
    NiColor EmittanceColor;
    float fEmittanceColorScale;
    float fLightingInfluence;
    unsigned char ucEnvmapMinLOD;
    float fSmoothness;
    float fFresnelPower_ShaderDataEntry;
    float fWetnessControl_SpecScale_ShaderDataEntry;
    float fWetnessControl_SpecPowerScale_ShaderDataEntry;
    float fWetnessControl_SpecMin_ShaderDataEntry;
    float fWetnessControl_EnvMapScale_ShaderDataEntry;
    float fWetnessControl_FresnelPower_ShaderDataEntry;
    float fWetnessControl_Metalness_ShaderDataEntry;
    bool bWetnessControl_ScreenSpaceReflections;
    BSFixedString rootMaterialPath;
    float fAlpha;
    float fEmittanceMult;
    float fLookupScale;
    bool bEmitEnabled;
    BSFixedString materialPath;
    bool bAlphaBlend;
    NiAlphaProperty::AlphaFunction eAlphaSrcBlendMode;
    NiAlphaProperty::AlphaFunction eAlphaDestBlendMode;
    bool bAlphaTest;
    NiAlphaProperty::TestFunction eAlphaTestFunction;
    unsigned char ucAlphaTestRef;
    bool bEnableEditorAlphaRef;
    bool bVertexColors;
    bool bVertexAlpha;
    bool bModelSpaceNormals;
    bool bDecal;
    bool bExternalEmittance;
    bool bHideSecret;
    bool bNoFade;
    bool bDismemberment;
    bool bFacegen;
    bool SkinTint;
    bool bHair;
    bool bTwoSided;
    bool bTree;
    bool bBloodEnabled;
    bool bUniqueAlphaProperty;
    bool bEffectLightingEnabled;
    bool bCastShadows;
    bool bReceiveShadows;
    bool bDissolveFade;
    bool bGlowmap;
    bool bAssumeShadowmask;
    bool bScreenSpaceReflections;
    bool bNonOccluder;
    bool bSkewSpecularAlpha;
    bool Tessellate;
    bool bBackLighting;
    bool bSubSurfaceLighting;
    bool bRimLighting;
    float fSubSurfaceRolloff;
    float fRimPower;
    float fBackLightPower;
    bool bAnisoLighting;
    bool bZBufferWrite;
    bool bZBufferTest;
    bool bRefraction;
    float fRefractionPower;
    bool bRefractionFalloff;
    BSTArray<BSLightingShaderPropertyFloatController*, BSTArrayHeapAllocator> pLightingFloatControllerA;
    BSTArray<BSLightingShaderPropertyUShortController*, BSTArrayHeapAllocator> pLightingUShortControllerA;
    BSTArray<BSLightingShaderPropertyColorController*, BSTArrayHeapAllocator> pLightingColorControllerA;
    BSTArray<BSEffectShaderPropertyFloatController*, BSTArrayHeapAllocator> pEffectFloatControllerA;
    BSTArray<BSEffectShaderPropertyColorController*, BSTArrayHeapAllocator> pEffectColorControllerA;
    BSNiAlphaPropertyTestRefController* pAlphaRefTestController;
    bool bParallax;
    bool bParallaxOcclusion;
    bool bMultiLayerParallax;
    float fParallaxOcclusionHeightScale;
    float fParallaxOcclusionMaxPasses;
    float fParallaxLayerThickness;
    float fParallaxRefractionScale;
    float fParallaxInnerLayerUScale;
    float fParallaxInnerLayerVScale;
    float fDisplacementTextureBias;
    float fDisplacementTextureScale;
    float fTessellationPNScale;
    float fTessellationFadeDistance;
    float fTessellationBaseFactor;
    bool bTessellationNeedsDominantUVs;
    bool bTessellationNeedsCrackFreeNormals;
    bool bEnvironmentMapping;
    bool bEnvironmentMappingEye;
    bool bEnvironmentMappingWindow;
    float fEnvironmentMappingMaskScale;
    int iSkyTYpe;
    bool bReflectionsEnabled;
    bool bSilhouetteReflectionsEnabled;
    bool bRefractionsEnabled;
    bool bDepthEnabled;
    bool bVertexUVEnabled;
    bool bVertexAlphaDepthEnabled;
    bool bFoggingEnabled;
    bool bFalloffEnabled;
    bool bRGBFalloffEnabled;
    NiColorA FalloffData;
    bool bSoftEnabled;
    float fSoftDepth;
    NiPoint2 UVoffset;
    NiPoint2 UVScale;
    bool bGrayscaleToPaletteColor;
    bool bGrayscaleToPaletteAlpha;
    NiColor HairTintColor;
    BSShaderTextureSet* spTextureSet;
    BSGraphics::TextureAddressMode eClampMode;
};

// src: PC_PDB_2019 0x1427bd630
BSShaderData::BSShaderData()
    : BSIntrusiveRefCounted(),
      eLightingShader(static_cast<LightingShaderEnum>(0)),
      bSpecularEnabled(false),
      SpecularColor(DAT_145c0a048),
      fSpecularMult(0.0f),
      EmittanceColor(DAT_145c0a048),
      fEmittanceColorScale(1.0f),
      fLightingInfluence(1.0f),
      ucEnvmapMinLOD(0),
      fSmoothness(1.0f),
      fFresnelPower_ShaderDataEntry(5.0f),
      fWetnessControl_SpecScale_ShaderDataEntry(-1.0f),
      fWetnessControl_SpecPowerScale_ShaderDataEntry(-1.0f),
      fWetnessControl_SpecMin_ShaderDataEntry(-1.0f),
      fWetnessControl_EnvMapScale_ShaderDataEntry(-1.0f),
      fWetnessControl_FresnelPower_ShaderDataEntry(-1.0f),
      fWetnessControl_Metalness_ShaderDataEntry(-1.0f),
      bWetnessControl_ScreenSpaceReflections(false),
      rootMaterialPath(),
      fAlpha(1.0f),
      fEmittanceMult(1.0f),
      fLookupScale(1.0f),
      bEmitEnabled(false),
      materialPath(BSShaderDataEmptyPath()),
      bAlphaBlend(false),
      eAlphaSrcBlendMode(static_cast<NiAlphaProperty::AlphaFunction>(6)),
      eAlphaDestBlendMode(static_cast<NiAlphaProperty::AlphaFunction>(7)),
      bAlphaTest(false),
      eAlphaTestFunction(static_cast<NiAlphaProperty::TestFunction>(4)),
      ucAlphaTestRef(0),
      bEnableEditorAlphaRef(false),
      bVertexColors(true),
      bVertexAlpha(false),
      bModelSpaceNormals(false),
      bDecal(false),
      bExternalEmittance(false),
      bHideSecret(false),
      bNoFade(false),
      bDismemberment(false),
      bFacegen(false),
      SkinTint(false),
      bHair(false),
      bTwoSided(false),
      bTree(false),
      bBloodEnabled(false),
      bUniqueAlphaProperty(false),
      bEffectLightingEnabled(false),
      bCastShadows(false),
      bReceiveShadows(false),
      bDissolveFade(false),
      bGlowmap(false),
      bAssumeShadowmask(false),
      bScreenSpaceReflections(false),
      bNonOccluder(false),
      bSkewSpecularAlpha(false),
      Tessellate(false),
      bBackLighting(false),
      bSubSurfaceLighting(false),
      bRimLighting(false),
      fSubSurfaceRolloff(0.0f),
      fRimPower(0.0f),
      fBackLightPower(0.0f),
      bAnisoLighting(false),
      bZBufferWrite(true),
      bZBufferTest(true),
      bRefraction(false),
      fRefractionPower(0.0f),
      bRefractionFalloff(false),
      pLightingFloatControllerA(),
      pLightingUShortControllerA(),
      pLightingColorControllerA(),
      pEffectFloatControllerA(),
      pEffectColorControllerA(),
      pAlphaRefTestController(nullptr),
      bParallax(false),
      bParallaxOcclusion(false),
      bMultiLayerParallax(false),
      fParallaxOcclusionHeightScale(1.0f),
      fParallaxOcclusionMaxPasses(4.0f),
      fParallaxLayerThickness(5.0f),
      fParallaxRefractionScale(1.0f),
      fParallaxInnerLayerUScale(1.0f),
      fParallaxInnerLayerVScale(1.0f),
      fDisplacementTextureBias(0.0f),
      fDisplacementTextureScale(0.0f),
      fTessellationPNScale(0.0f),
      fTessellationFadeDistance(0.0f),
      fTessellationBaseFactor(0.0f),
      bTessellationNeedsDominantUVs(false),
      bTessellationNeedsCrackFreeNormals(false),
      bEnvironmentMapping(false),
      bEnvironmentMappingEye(false),
      bEnvironmentMappingWindow(false),
      fEnvironmentMappingMaskScale(1.0f),
      iSkyTYpe(0),
      bReflectionsEnabled(false),
      bSilhouetteReflectionsEnabled(false),
      bRefractionsEnabled(false),
      bDepthEnabled(false),
      bVertexUVEnabled(false),
      bVertexAlphaDepthEnabled(false),
      bFoggingEnabled(false),
      bFalloffEnabled(false),
      bRGBFalloffEnabled(false),
      FalloffData(DAT_143848cb0),
      bSoftEnabled(false),
      fSoftDepth(100.0f),
      UVoffset(0.0f, 0.0f),
      UVScale(1.0f, 1.0f),
      bGrayscaleToPaletteColor(false),
      bGrayscaleToPaletteAlpha(false),
      HairTintColor(DAT_143848c30),
      spTextureSet(nullptr),
      eClampMode(static_cast<BSGraphics::TextureAddressMode>(0))
{
}
}   // namespace f4m_1427bd630
