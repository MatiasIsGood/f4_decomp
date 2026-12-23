// src/f4staging/f4blk_1427c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1427cb450
namespace f4m_1427cb450 {
// src: PC_PDB_2019 0x1427cb450

struct BSFixedString
{
    const char* data;
};
struct BSEffectShaderData
{
    uint8_t unk00[0x58];
    void* link;
    uint8_t unk60[0x28];
    BSFixedString textureName;
};
struct BSShaderProperty
{
    uint8_t unk00[0x28];
    float alpha;
    uint64_t flags;
    uint8_t unk38[0x20];
    BSEffectShaderData* data;
};
class BSGeometry
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void* unk88();
};
struct BSGeometryTypeView
{
    virtual void unk00();
    virtual void unk08();
    virtual void* type();
};

class BSRenderPass;

extern uint8_t DAT_145c0be48;
extern void* DAT_146542000;
extern void* DAT_1467331b0;

extern "C" uint32_t FUN_141b42170(BSFixedString* str);
extern "C" void* FUN_14287d5b0(uint64_t size);
extern "C" void* FUN_14287d2e0(void* pass, void* shader, void* property, void* geometry, uint32_t flags, uint8_t param, void** lights);

class BSEffectShaderProperty
{
public:
    // src: PC_PDB_2019 0x1427cb450
    virtual BSRenderPass* CreateVatsMaskRenderPass(BSGeometry* geometry);
};

BSRenderPass* BSEffectShaderProperty::CreateVatsMaskRenderPass(BSGeometry* geometry)
{
    BSShaderProperty* property = (BSShaderProperty*)this;
    bool highFlag = (property->flags & 0x2000000000ULL) > 0;
    bool linked = FUN_141b42170(&property->data->textureName) != 0
        || (property->data->link != 0 && property->data->link != DAT_146542000);
    bool lowFlag = (property->flags & 2) > 0;

    bool differentType;
    if (geometry != 0 && geometry->unk88() != 0 && geometry->unk10() != &DAT_145c0be48)
        differentType = true;
    else
        differentType = false;

    bool isTagType;
    if (geometry == 0)
        isTagType = false;
    else
        isTagType = ((BSGeometryTypeView*)geometry)->type() == &DAT_145c0be48;

    if (differentType || isTagType || property->alpha <= 0.0f)
        return 0;

    uint32_t flags = 0x1000000;
    if (highFlag)
        flags = 0x1000001;
    if (linked)
        flags |= 2;
    if (lowFlag)
        flags |= 4;

    void* allocated = FUN_14287d5b0(0x58);
    void* result;
    if (allocated != 0)
    {
        result = FUN_14287d2e0(allocated, DAT_1467331b0, property, geometry, flags | 8, 0, 0);
    }
    else
    {
        result = 0;
    }
    return (BSRenderPass*)result;
}
}   // namespace f4m_1427cb450

// @f4 0x1427cb710
namespace f4m_1427cb710 {
// Sink object whose second virtual slot receives one effect value.  src: vtable
struct EffectValueSink {
    virtual void firstSlot() = 0;
    virtual int consume(uint64_t value) = 0;
};

// Block of effect values carried by the shader property.  src: RTTI
struct EffectShaderData {
    char padding[0x58];
    uint64_t values[5];
};

// BSEffectShaderProperty, virtual function slot 53.  src: RTTI
struct EffectShaderProperty {
    char padding[0x58];
    EffectShaderData* data;
};

int FUN_1427cb710(EffectShaderProperty* property, EffectValueSink* sink) {
    uint64_t firstValue = property->data->values[0];
    int changed = sink->consume(firstValue);
    if (changed == 1) {
        sink->consume(property->data->values[1]);
        sink->consume(property->data->values[2]);
        sink->consume(property->data->values[3]);
        sink->consume(property->data->values[4]);
    }
    return changed;
}
}   // namespace f4m_1427cb710

// @f4 0x1427cb7a0
namespace f4m_1427cb7a0 {
struct Part;
void FUN_142884cc0(Part* part);

// An object with an optional part at +0x58.  src: reasoned name
struct Owner {
    char unknown000[0x58];
    Part* part;

    void FUN_1427cb7a0();
};

// Hands the part on when there is one.
void Owner::FUN_1427cb7a0()
{
    if (part)
        FUN_142884cc0(part);
}
}   // namespace f4m_1427cb7a0

// @f4 0x1427cb7c0
namespace f4m_1427cb7c0 {
// Second argument points at an 8-byte value the callee reads.
void FUN_1427cbc90(void* owner, void* value);

void FUN_1427cb7c0(void* owner, void* value)
{
    void* saved = value;
    FUN_1427cbc90(owner, &saved);
}
}   // namespace f4m_1427cb7c0

// @f4 0x1427cb7e0
namespace f4m_1427cb7e0 {
extern "C" void FUN_1427cbd60(void* self, float* vec);

extern "C" void FUN_1427cb7e0(void* self, float val)
{
    float vec[1];
    vec[0] = val;
    FUN_1427cbd60(self, vec);
}
}   // namespace f4m_1427cb7e0

// @f4 0x1427cb800
namespace f4m_1427cb800 {
struct EffectTexture;
struct TextureNameEntry;
struct TextureName {
  const TextureNameEntry *entry;
};
extern unsigned FUN_141b42170(const TextureName *);
extern EffectTexture *DAT_146542000;
struct EffectMaterial {
  char baseMaterial[0x58];
  EffectTexture *baseTexture;
  char textureState[0x28];
  TextureName baseTextureName, paletteTextureName, normalTextureName,
      environmentTextureName, maskTextureName;
};
struct EffectController {
  char state[0x18];
  unsigned short type;
};
struct BSEffectShaderProperty {
  char property[0x30];
  unsigned __int64 flags;
  char shaderData[0x20];
  EffectMaterial *material;
  char effectData[0x10];
  EffectController *controller;
  bool has(unsigned bit) const { return (flags & (1ull << bit)) > 0; }
};
struct EffectType;
extern const EffectType DAT_145c0be48; // RTTI for BSStripParticleSystem.
struct EffectParticleData {
  char layout[0x78];
  unsigned count;
};
struct EffectParticles;
struct EffectGeometry {
  virtual ~EffectGeometry();
  virtual void DeleteThis();
  virtual const EffectType *GetRTTI() const;
  virtual void *AsNode() const;
  virtual void *AsNode();
  virtual void *AsSwitchNode();
  virtual void *AsFadeNode();
  virtual void *AsMultiBoundNode();
  virtual void *AsGeometry();
  virtual void *AsTriStrips();
  virtual void *AsTriShape();
  virtual void *AsDynamicTriShape();
  virtual void *AsSegmentedTriShape();
  virtual void *AsSubIndexTriShape();
  virtual void *AsNiGeometry();
  virtual void *AsNiTriBasedGeom();
  virtual void *AsNiTriShape();
  virtual EffectParticles *AsParticles();
  char sceneData[0x158];
};
struct EffectParticles : EffectGeometry {
  EffectParticleData *particleData;
};
struct EffectAlpha {
  enum BlendFunction {
    One = 0,
    SourceColor = 2,
    DestinationColor = 4,
    InverseSourceAlpha = 7
  };
  char property[0x28];
  unsigned short mode;
};

unsigned FUN_1427cb800(BSEffectShaderProperty *property,
                       EffectGeometry *geometry, EffectAlpha *alpha) {
  bool vertexColors = property->has(37);
  bool environment = property->has(7);
  bool textured = FUN_141b42170(&property->material->baseTextureName) ||
                  (property->material->baseTexture &&
                   property->material->baseTexture != DAT_146542000);
  bool skinned = property->has(1);
  bool falloff = property->has(6);
  bool rgbFalloff = property->has(8);
  bool ordinaryParticles = geometry && geometry->AsParticles() &&
                           geometry->GetRTTI() != &DAT_145c0be48;
  bool stripParticles;
  if (!geometry)
    stripParticles = false;
  else
    stripParticles = geometry->GetRTTI() == &DAT_145c0be48;
  bool particleTexture = false;
  bool multiply = false;
  bool multiplyInverseAlpha = false;
  bool additive = false;
  bool effectLighting = property->has(62);
  bool projectedUV = property->has(23);
  bool softEffect = property->has(30);
  bool grayscaleColor = property->has(4) &&
                        FUN_141b42170(&property->material->paletteTextureName);
  bool grayscaleAlpha = property->has(5) &&
                        FUN_141b42170(&property->material->paletteTextureName);
  bool billboard = property->has(45);
  bool screenEffect =
      (property->has(60) && !property->has(61)) || property->has(55);
  bool reflection = ordinaryParticles &&
                    FUN_141b42170(&property->material->maskTextureName) &&
                    FUN_141b42170(&property->material->environmentTextureName);
  bool eyeReflect = property->has(17);
  bool controlled = false, animated = false;
  if (property->controller) {
    if (property->controller->type == 3)
      animated = true;
    else
      controlled = true;
  }
  if (ordinaryParticles) {
    falloff = false;
    rgbFalloff = false;
  }
  if (geometry && geometry->AsParticles())
    particleTexture =
        static_cast<EffectParticles *>(geometry)->particleData->count > 0;
  if (alpha) {
    unsigned dest = (alpha->mode >> 5) & 15;
    unsigned source = (alpha->mode >> 1) & 15;
    if (dest == EffectAlpha::One)
      additive = true;
    if (source == EffectAlpha::DestinationColor &&
        dest == EffectAlpha::InverseSourceAlpha)
      multiplyInverseAlpha = true;
    else if (dest == EffectAlpha::SourceColor ||
             source == EffectAlpha::DestinationColor)
      multiply = true;
  }
  if (!textured)
    particleTexture = false;
  unsigned mask = 0;
  if (vertexColors)
    mask |= 1;
  if (textured)
    mask |= 4;
  if (particleTexture)
    mask |= 8;
  if (skinned)
    mask |= 2;
  if (falloff)
    mask |= 16;
  if (rgbFalloff)
    mask |= 1u << 21;
  if (ordinaryParticles)
    mask |= 1u << 7;
  if (stripParticles)
    mask |= 1u << 8;
  if (additive)
    mask |= 32;
  if (multiply)
    mask |= 64;
  if (multiplyInverseAlpha)
    mask |= 1u << 16;
  if (effectLighting)
    mask |= 1u << 10;
  if (projectedUV)
    mask |= 1u << 11;
  if (softEffect)
    mask |= 1u << 12;
  if (grayscaleColor)
    mask |= 1u << 13;
  if (grayscaleAlpha)
    mask |= 1u << 14;
  if (billboard)
    mask |= 1u << 18;
  if (environment)
    mask |= 1u << 19;
  if (screenEffect)
    mask |= 1u << 20;
  if (reflection)
    mask |= 1u << 22;
  if ((falloff || rgbFalloff || projectedUV || environment) && !controlled &&
      !animated)
    mask |= 1u << 23;
  if (controlled)
    mask |= 1u << 24;
  if (animated)
    mask |= 1u << 25;
  if (eyeReflect)
    mask |= 1u << 26;
  return mask;
}
}   // namespace f4m_1427cb800

// @f4 0x1427cbbf0
namespace f4m_1427cbbf0 {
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

// class key unknown (no RTTI)
class NiColorA {
public:
    uint8_t bytes[0x10];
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

// Reads count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamLoad<NiColorA>(NiBinaryStream& stream, NiColorA* values, uint32_t count)
{
    stream.Read(values, count * sizeof(NiColorA));
}
}   // namespace f4m_1427cbbf0

// @f4 0x1427cbc10
namespace f4m_1427cbc10 {
class Stream_1427cbc10 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual size_t Write(const void* data, uint32_t size);  // slot 6
    size_t written;  // 08
};

// Writes count 16-byte records and adds the bytes written to the total at +8.
void FUN_1427cbc10(Stream_1427cbc10* stream, const void* data, uint32_t count)
{
    stream->written += stream->Write(data, count << 4);
}
}   // namespace f4m_1427cbc10

// @f4 0x1427cbc30
namespace f4m_1427cbc30 {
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

// class key unknown (no RTTI)
class NiColorA {
public:
    uint8_t bytes[0x10];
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

// Reads one value from the object file's input stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamLoadBinary<NiColorA>(NiStream& stream, NiColorA& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}
}   // namespace f4m_1427cbc30

// @f4 0x1427cbc60
namespace f4m_1427cbc60 {
// Binary output with a running byte position.
struct NiBinaryWriter
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual uint64_t Write(const void* data, uint32_t size);  // slot 6

    uint64_t position;  // 0x08
};

// Stream that objects save themselves into.
struct NiStream
{
    uint8_t pad000[0x3a0];
    NiBinaryWriter* writer;  // 0x3a0
};

// Four-float colour.
struct NiColorA
{
    float r;
    float g;
    float b;
    float a;
};

// Writes the colour's 16 bytes to the stream.
void FUN_1427cbc60(NiStream& stream, const NiColorA& color)
{
    NiBinaryWriter* writer = stream.writer;
    writer->position += writer->Write(&color, sizeof(NiColorA));
}
}   // namespace f4m_1427cbc60

// @f4 0x1427cbc90
namespace f4m_1427cbc90 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_1427cbe60(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_1427cbc90(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_1427cbe60(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_1427cbc90(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427cbc90

// @f4 0x1427cbd60
namespace f4m_1427cbd60 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_1427cbef0(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_1427cbd60(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_1427cbef0(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_1427cbd60(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427cbd60

// @f4 0x1427cbe60
namespace f4m_1427cbe60 {
class DispatchInterface1427cbe60_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1427cbe60_2d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_1427bc560(uint64_t, uint64_t, uint8_t);

extern unsigned char DAT_1467218f8[];

uint32_t FUN_1427cbe60(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult221 = reinterpret_cast<DispatchInterface1427cbe60_16*>(arg2)->Invoke();
    if (!(callResult221 == 0)) {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg2 + 0x138);
        if (!(value301 == 0)) {
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value301);
            const uint64_t callResult451 = reinterpret_cast<DispatchInterface1427cbe60_2d*>(value301)->Invoke();
            if (!(callResult451 != reinterpret_cast<uintptr_t>(DAT_1467218f8))) {
                const uint64_t value601 = *reinterpret_cast<const uint64_t*>(arg2 + 0x138);
                if (!(value601 == 0)) {
                    const uint64_t value721 = *reinterpret_cast<const uint64_t*>(value601 + 0x58);
                    const uint32_t value761 = *reinterpret_cast<const uint32_t*>(value721 + 0x30);
                    if (!(value761 != 0)) {
                        FUN_1427bc560(value601, value721, 1);
                    }
                    const uint64_t value931 = *reinterpret_cast<const uint64_t*>(arg1);
                    const uint64_t value961 = *reinterpret_cast<const uint64_t*>(value601 + 0x58);
                    const uint32_t value1001 = *reinterpret_cast<const uint32_t*>(value931);
                    *reinterpret_cast<uint32_t*>(value961 + 0x48) = value1001;
                    const uint32_t value1051 = *reinterpret_cast<const uint32_t*>(value931 + 0x4);
                    *reinterpret_cast<uint32_t*>(value961 + 0x4c) = value1051;
                    const uint32_t value1111 = *reinterpret_cast<const uint32_t*>(value931 + 0x8);
                    *reinterpret_cast<uint32_t*>(value961 + 0x50) = value1111;
                    const uint32_t value1171 = *reinterpret_cast<const uint32_t*>(value931 + 0xc);
                    *reinterpret_cast<uint32_t*>(value961 + 0x54) = value1171;
                }
            }
        }
    }
    return 0;
}
}   // namespace f4m_1427cbe60

// @f4 0x1427cbef0
namespace f4m_1427cbef0 {
class DispatchInterface1427cbef0_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1427cbef0_2d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_1427bc560(uint64_t, uint64_t, uint8_t);

extern unsigned char DAT_1467218f8[];

uint32_t FUN_1427cbef0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult221 = reinterpret_cast<DispatchInterface1427cbef0_16*>(arg2)->Invoke();
    if (!(callResult221 == 0)) {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg2 + 0x138);
        if (!(value301 == 0)) {
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value301);
            const uint64_t callResult451 = reinterpret_cast<DispatchInterface1427cbef0_2d*>(value301)->Invoke();
            if (!(callResult451 != reinterpret_cast<uintptr_t>(DAT_1467218f8))) {
                const uint64_t value601 = *reinterpret_cast<const uint64_t*>(arg2 + 0x138);
                if (!(value601 == 0)) {
                    const uint64_t value721 = *reinterpret_cast<const uint64_t*>(value601 + 0x58);
                    const uint32_t value761 = *reinterpret_cast<const uint32_t*>(value721 + 0x30);
                    if (!(value761 != 0)) {
                        FUN_1427bc560(value601, value721, 1);
                    }
                    const uint64_t value931 = *reinterpret_cast<const uint64_t*>(value601 + 0x58);
                    const uint32_t value971 = *reinterpret_cast<const uint32_t*>(arg1);
                    *reinterpret_cast<uint32_t*>(value931 + 0x54) = value971;
                }
            }
        }
    }
    return 0;
}
}   // namespace f4m_1427cbef0

// @f4 0x1427cbf70
namespace f4m_1427cbf70 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1427bb9d0(void* object);

// src: RTTI (BSEffectShaderProperty, vtable slot 0 is its scalar deleting destructor)
class BSEffectShaderProperty
{
public:
	virtual ~BSEffectShaderProperty() { FUN_1427bb9d0(this); }

	void* FUN_1427cbf70(unsigned int flags);
};

void* BSEffectShaderProperty::FUN_1427cbf70(unsigned int flags)
{
	this->BSEffectShaderProperty::~BSEffectShaderProperty();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1427cbf70

// @f4 0x1427cbfe0
namespace f4m_1427cbfe0 {
struct Inner_1427cbfe0
{
    uint8_t unk00[0x58];
    void* value; // 0x58
};

struct Object_1427cbfe0
{
    void* FUN_1427cbfe0() const;

    uint8_t unk00[0x58];
    Inner_1427cbfe0* inner; // 0x58
};

// Returns the inner object's value.
void* Object_1427cbfe0::FUN_1427cbfe0() const
{
    return inner->value;
}
}   // namespace f4m_1427cbfe0

// @f4 0x1427cbff0
namespace f4m_1427cbff0 {
struct Obj {
    char m_pad_0x0[0x48];
    char* m_value;
};

float FUN_1427cbff0(Obj* self) { return *(float*)(self->m_value + 0x1a0); }
}   // namespace f4m_1427cbff0
