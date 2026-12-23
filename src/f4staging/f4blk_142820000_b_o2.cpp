// src/f4staging/f4blk_142820000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14282b050
namespace f4m_14282b050 {
int FUN_14282b050(void* self) { return 11; }
}   // namespace f4m_14282b050

// @f4 0x14282b060
namespace f4m_14282b060 {
// A stream of bytes the engine saves to.  src: modding community (NiBinaryStream)
class NiBinaryStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual size_t DoWrite(const void* buffer, size_t bytes);

    void Write(const void* buffer, size_t bytes) { position += DoWrite(buffer, bytes); }

    uint64_t position;
};

struct NiStream;

// Returns the binary stream a NiStream writes to.
inline NiBinaryStream* GetOutput(NiStream* stream) {
    return *reinterpret_cast<NiBinaryStream**>(reinterpret_cast<char*>(stream) + 0x3A0);
}

// The lighting material.  src: RTTI
class BSLightingShaderMaterial {
public:
    void SaveBinary(NiStream* stream);
};

// The multi-layer parallax lighting material.  src: RTTI
class BSLightingShaderMaterialMultiLayerParallax : public BSLightingShaderMaterial {
public:
    void SaveBinary(NiStream* stream);
    const float* Parallax() const { return reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0xD8); }
};

// Saves the base material, then the five parallax values.  src: modding community (NiObject::SaveBinary)
void BSLightingShaderMaterialMultiLayerParallax::SaveBinary(NiStream* stream) {
    BSLightingShaderMaterial::SaveBinary(stream);
    GetOutput(stream)->Write(Parallax() + 0, 4);
    GetOutput(stream)->Write(Parallax() + 1, 4);
    GetOutput(stream)->Write(Parallax() + 2, 4);
    GetOutput(stream)->Write(Parallax() + 3, 4);
    GetOutput(stream)->Write(Parallax() + 4, 4);
}
}   // namespace f4m_14282b060

// @f4 0x14282b140
namespace f4m_14282b140 {
uint64_t FUN_142826a20();
class DispatchInterface14282b140_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface14282b140_55 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface14282b140_76 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface14282b140_97 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface14282b140_be {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_14282b140(uint64_t arg1, uint64_t arg2)
{
    FUN_142826a20();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface14282b140_34*>(value2)->Invoke(arg1 + 0xd8, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface14282b140_55*>(value6)->Invoke(arg1 + 0xdc, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface14282b140_76*>(value10)->Invoke(arg1 + 0xe0, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface14282b140_97*>(value14)->Invoke(arg1 + 0xe4, 4);
    *reinterpret_cast<uint64_t*>(value14 + 0x8) = (*reinterpret_cast<const uint64_t*>(value14 + 0x8) + callResult5);
    const uint32_t value18 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    if (!(value18 <= 0x4a)) {
        const uint64_t value19 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
        const uint64_t value20 = *reinterpret_cast<const uint64_t*>(value19);
        const uint64_t callResult6 = reinterpret_cast<DispatchInterface14282b140_be*>(value19)->Invoke(arg1 + 0xe8, 4);
        *reinterpret_cast<uint64_t*>(value19 + 0x8) = (*reinterpret_cast<const uint64_t*>(value19 + 0x8) + callResult6);
        return callResult6;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0xe8) = 0;
    return callResult5;
}
}   // namespace f4m_14282b140

// @f4 0x14282b240
namespace f4m_14282b240 {
extern uint8_t DAT_1430967d8[]; // the layer texture slots
extern uint8_t DAT_143096858[]; // the parallax texture slots

void FUN_1427bce40(void* textures, void* source, void* slots, uint32_t count, uint32_t flags);

// src: RTTI
class BSLightingShaderMaterialMultiLayerParallax
{
public:
    void FUN_14282b240(void* source, void* textures);
};

// Virtual slot 14: fills the five layer slots and the two parallax slots from the source.
void BSLightingShaderMaterialMultiLayerParallax::FUN_14282b240(void* source, void* textures)
{
    FUN_1427bce40(textures, source, DAT_1430967d8, 5, 0);
    FUN_1427bce40(textures, source, DAT_143096858, 2, 0);
}
}   // namespace f4m_14282b240

// @f4 0x14282b2a0
namespace f4m_14282b2a0 {
struct NiTexture;
struct BSTextureSet;
struct BSLightingShaderMaterialMultiLayerParallax;

void FUN_14282bff0(BSLightingShaderMaterialMultiLayerParallax* material, BSTextureSet* textureSet);

// Counted texture pointer (NiPointer<NiTexture>).
struct TexturePointer
{
    NiTexture* texture;
};

// Set of texture paths a material loads from.
struct BSTextureSet
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void LoadTexture(uint32_t index, TexturePointer& texture, bool srgb);  // slot 43
};

// Multi-layer parallax lighting material.
struct BSLightingShaderMaterialMultiLayerParallax
{
    uint8_t pad00[0xc0];
    TexturePointer layerTexture;     // 0xc0 (texture set slot 6)
    TexturePointer envMaskTexture;   // 0xc8 (texture set slot 4)

    void FUN_14282b2a0(BSTextureSet* textureSet);
};

// Loads the base textures, then the layer (slot 6) and environment mask (slot 4) textures.
void BSLightingShaderMaterialMultiLayerParallax::FUN_14282b2a0(BSTextureSet* textureSet)
{
    FUN_14282bff0(this, textureSet);
    textureSet->LoadTexture(6, layerTexture, true);
    textureSet->LoadTexture(4, envMaskTexture, true);
}
}   // namespace f4m_14282b2a0

// @f4 0x14282b300
namespace f4m_14282b300 {
// src: reasoned layout from this function: the texture set (texture paths at +0x20 and +0x30)
struct MultiLayerTextureSet {
    uint8_t unk00[0x20];
    uint8_t texture4[0x10];  // 20
    uint8_t texture6[0x10];  // 30
};

class NiTexture;

// src: reasoned layout: the loader the material gets its textures from (slot 42 loads one)
class MultiLayerTextureLoader {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void LoadTexture(const void* path, int index, NiTexture** texture, bool unk);  // slot 42
};

// src: RTTI (.?AVBSLightingShaderMaterialMultiLayerParallax@@, a BSLightingShaderMaterialBase); fields from this function
struct MultiLayerParallaxMaterialView {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    NiTexture* unkC0;              // C0 (texture set slot 6)
    NiTexture* unkC8;              // C8 (texture set slot 4)
};

void FUN_14282c0c0(MultiLayerParallaxMaterialView* material, MultiLayerTextureLoader* loader, MultiLayerTextureSet* textures);  // the base material's version

// src: RTTI (slot 15 of BSLightingShaderMaterialMultiLayerParallax's vtable); the function's name is not known. Loads
// the base material's textures, then the two extra ones (set slots 6 and 4).
void FUN_14282b300(MultiLayerParallaxMaterialView* material, MultiLayerTextureLoader* loader, MultiLayerTextureSet* textures)
{
    FUN_14282c0c0(material, loader, textures);
    loader->LoadTexture(textures->texture6, 6, &material->unkC0, true);
    loader->LoadTexture(textures->texture4, 4, &material->unkC8, true);
}
}   // namespace f4m_14282b300

// @f4 0x14282b390
namespace f4m_14282b390 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14282b390(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14282b390

// @f4 0x14282b410
namespace f4m_14282b410 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14282b410(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14282b410

// @f4 0x14282b4a0
namespace f4m_14282b4a0 {
extern void* DAT_1458d0800;

void FUN_1400ee6d0(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_14282b4a0(void* context, void* const& item)
{
    FUN_1400ee6d0(DAT_1458d0800, item);
    return true;
}
}   // namespace f4m_14282b4a0

// @f4 0x14282b4c0
namespace f4m_14282b4c0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_14282b4c0(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14282b4c0

// @f4 0x14282b510
namespace f4m_14282b510 {
extern void* DAT_1458cf070;

void FUN_140109b50(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_14282b510(void* context, void* const& item)
{
    FUN_140109b50(DAT_1458cf070, item);
    return true;
}
}   // namespace f4m_14282b510

// @f4 0x14282b530
namespace f4m_14282b530 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458cf070;

void FUN_140109b50(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_14282b530(void* item)
{
    FUN_140109b50(DAT_1458cf070, item);
    return true;
}
}   // namespace f4m_14282b530

// @f4 0x14282b560
namespace f4m_14282b560 {
void FUN_141b10740(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x4C-byte object, continuing from seed.
uint32_t FUN_14282b560(const void* object, uint32_t seed)
{
    uint32_t result;
    FUN_141b10740(&result, object, 0x4C, seed);
    return result;
}
}   // namespace f4m_14282b560

// @f4 0x14282b590
namespace f4m_14282b590 {
void FUN_141b10740(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x4C-byte object, continuing from seed.
uint32_t FUN_14282b590(const void* object, uint32_t seed, void* unused)
{
    uint32_t result;
    FUN_141b10740(&result, object, 0x4C, seed);
    return result;
}
}   // namespace f4m_14282b590

// @f4 0x14282b5c0
namespace f4m_14282b5c0 {
void FUN_141b10740(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x1C-byte object, continuing from seed.
uint32_t FUN_14282b5c0(const void* object, uint32_t seed)
{
    uint32_t result;
    FUN_141b10740(&result, object, 0x1C, seed);
    return result;
}
}   // namespace f4m_14282b5c0

// @f4 0x14282b5f0
namespace f4m_14282b5f0 {
void FUN_141b10740(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x1C-byte object, continuing from seed.
uint32_t FUN_14282b5f0(const void* object, uint32_t seed, void* unused)
{
    uint32_t result;
    FUN_141b10740(&result, object, 0x1C, seed);
    return result;
}
}   // namespace f4m_14282b5f0

// @f4 0x14282b620
namespace f4m_14282b620 {
void FUN_141b10740(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x14-byte object, continuing from seed.
uint32_t FUN_14282b620(const void* object, uint32_t seed)
{
    uint32_t result;
    FUN_141b10740(&result, object, 0x14, seed);
    return result;
}
}   // namespace f4m_14282b620

// @f4 0x14282b650
namespace f4m_14282b650 {
void FUN_141b10740(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x14-byte object, continuing from seed.
uint32_t FUN_14282b650(const void* object, uint32_t seed, void* unused)
{
    uint32_t result;
    FUN_141b10740(&result, object, 0x14, seed);
    return result;
}
}   // namespace f4m_14282b650

// @f4 0x14282b680
namespace f4m_14282b680 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_14282b680: hash a 64-bit value with the supplied seed.
uint32_t FUN_14282b680(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_14282b680

// @f4 0x14282b6a0
namespace f4m_14282b6a0 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_14282b6a0(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_14282b6a0

// @f4 0x14282b6c0
namespace f4m_14282b6c0 {
void FUN_141b10740(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0xC-byte object, continuing from seed.
uint32_t FUN_14282b6c0(const void* object, uint32_t seed)
{
    uint32_t result;
    FUN_141b10740(&result, object, 0xC, seed);
    return result;
}
}   // namespace f4m_14282b6c0

// @f4 0x14282b6f0
namespace f4m_14282b6f0 {
void FUN_141b10740(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0xC-byte object, continuing from seed.
uint32_t FUN_14282b6f0(const void* object, uint32_t seed, void* unused)
{
    uint32_t result;
    FUN_141b10740(&result, object, 0xC, seed);
    return result;
}
}   // namespace f4m_14282b6f0

// @f4 0x14282b720
namespace f4m_14282b720 {
void FUN_141b10740(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x10-byte object, continuing from seed.
uint32_t FUN_14282b720(const void* object, uint32_t seed)
{
    uint32_t result;
    FUN_141b10740(&result, object, 0x10, seed);
    return result;
}
}   // namespace f4m_14282b720

// @f4 0x14282b750
namespace f4m_14282b750 {
void FUN_141b10740(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x10-byte object, continuing from seed.
uint32_t FUN_14282b750(const void* object, uint32_t seed, void* unused)
{
    uint32_t result;
    FUN_141b10740(&result, object, 0x10, seed);
    return result;
}
}   // namespace f4m_14282b750

// @f4 0x14282b780
namespace f4m_14282b780 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(uint64_t value, uint64_t count);
    uint64_t total;
};

void FUN_14282b780(Object* object, uint64_t value, uint32_t count)
{
    object->total += object->unknown028(value, (uint64_t)count << 2);
}
}   // namespace f4m_14282b780

// @f4 0x14282b7a0
namespace f4m_14282b7a0 {
// The same machine code as NiBinaryStreamSave<uint>(NiBinaryStream&,uint*,uint) (0x140541140); the declarations below are named after that copy's types.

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
void FUN_14282b7a0(NiBinaryStream& stream, uint32_t* values, uint32_t count)
{
    uint32_t elementSize = sizeof(uint32_t);
    stream.Write(values, count * elementSize);
}
}   // namespace f4m_14282b7a0

// @f4 0x14282b7d0
namespace f4m_14282b7d0 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void FUN_14282b7d0(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace f4m_14282b7d0

// @f4 0x14282b800
namespace f4m_14282b800 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(void* context, int count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x3a0];
    VirtualObject* unknown3a0;
};

void FUN_14282b800(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace f4m_14282b800

// @f4 0x14282b870
namespace f4m_14282b870 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_14282b870(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_14282b870

// @f4 0x14282b8c0
namespace f4m_14282b8c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142825b50(void*, int);

void* FUN_14282b8c0(void* apArg1, int apArg2)
{
    FUN_142825b50(apArg1, apArg2);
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
}   // namespace f4m_14282b8c0

// @f4 0x14282b920
namespace f4m_14282b920 {
struct TriggerEnterEventSink;

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern "C" {
extern const void* const DAT_143096188[];
}

struct RefCountedHandle_14282b920
{
    virtual void unk00();
    virtual void unk08();
    long refCount;
};

struct ShaderMaterial_14282b920
{
    const void* const* vtable;              
    uint64_t unk08;                         
    uint64_t unk10;                         
    uint64_t unk18;                         
    uint64_t unk20;                         
    uint64_t unk28;                         
    uint64_t unk30;                         
    uint64_t unk38;                         
    uint64_t unk40;                         
    uint64_t unk48;                         
    uint64_t unk50;                         
    uint64_t unk58;                         
    uint64_t unk60;                         
    uint64_t unk68;                         
    uint64_t unk70;                         
    uint64_t unk78;                         
    uint64_t unk80;                         
    uint64_t unk88;                         
    uint64_t unk90;                         
    uint64_t unk98;                         
    uint64_t unkA0;                         
    uint64_t unkA8;                         
    uint64_t unkB0;                         
    uint64_t unkB8;                         
    RefCountedHandle_14282b920* handle;     
};

void FUN_142825b50(ShaderMaterial_14282b920* object);
void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t*,TriggerEnterEventSink*,int);

void* FUN_14282b920(ShaderMaterial_14282b920* object, uint32_t flags)
{
    object->vtable = DAT_143096188;

    RefCountedHandle_14282b920* handle = object->handle;
    if (handle) {
        object->handle = 0;
        long count0 = _InterlockedDecrement(&handle->refCount);
        if (count0 == 0)
            handle->unk08();
    }

    handle = object->handle;
    if (handle) {
        if (_InterlockedDecrement(&handle->refCount) == 0)
            handle->unk08();
    }

    FUN_142825b50(object);

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, (TriggerEnterEventSink*)object, 0);
    }

    return object;
}
}   // namespace f4m_14282b920

// @f4 0x14282b9d0
namespace f4m_14282b9d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428274c0(void*, int);

void* FUN_14282b9d0(void* apArg1, int apArg2)
{
    FUN_1428274c0(apArg1, apArg2);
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
}   // namespace f4m_14282b9d0

// @f4 0x14282ba30
namespace f4m_14282ba30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142827c40(void*, int);

void* FUN_14282ba30(void* apArg1, int apArg2)
{
    FUN_142827c40(apArg1, apArg2);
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
}   // namespace f4m_14282ba30

// @f4 0x14282ba90
namespace f4m_14282ba90 {
struct ShaderMaterial_14282b920;
struct TriggerEnterEventSink;

extern const void* const DAT_143096228[];
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct RefCountedHandle_14282ba90
{
    virtual void unk00();
    virtual void unk08();

    long refCount;              
};

struct MaterialFace_14282ba90
{
    const void* const* vtable;  
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    uint64_t unk28;             
    uint64_t unk30;             
    uint64_t unk38;             
    uint64_t unk40;             
    uint64_t unk48;             
    uint64_t unk50;             
    uint64_t unk58;             
    uint64_t unk60;             
    uint64_t unk68;             
    uint64_t unk70;             
    uint64_t unk78;             
    uint64_t unk80;             
    uint64_t unk88;             
    uint64_t unk90;             
    uint64_t unk98;             
    uint64_t unkA0;             
    uint64_t unkA8;             
    uint64_t unkB0;             
    uint64_t unkB8;             
    RefCountedHandle_14282ba90* unkC0; 
};
void FUN_142825b50(ShaderMaterial_14282b920*);
void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t*,TriggerEnterEventSink*,int);

void* FUN_14282ba90(MaterialFace_14282ba90* object, uint32_t flags)
{
    object->vtable = DAT_143096228;

    RefCountedHandle_14282ba90* handle = object->unkC0;
    if (handle) {
        object->unkC0 = 0;
        long count0 = _InterlockedDecrement(&handle->refCount);
        if (count0 == 0)
            handle->unk08();
    }

    handle = object->unkC0;
    if (handle) {
        if (_InterlockedDecrement(&handle->refCount) == 0)
            handle->unk08();
    }

    FUN_142825b50((ShaderMaterial_14282b920*)object);

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, (TriggerEnterEventSink*)object, 0);
    }

    return object;
}
}   // namespace f4m_14282ba90

// @f4 0x14282bb40
namespace f4m_14282bb40 {
struct ShaderMaterial_14282b920;
struct TriggerEnterEventSink;

extern const void* const DAT_143095fa8[];
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct RefCountedHandle_14282bb40
{
    virtual void unk00();
    virtual void unk08();

    long refCount;                       
};

struct MaterialObject_14282bb40
{
    const void* const* vtable;           
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
    uint64_t unk38;                      
    uint64_t unk40;                      
    uint64_t unk48;                      
    uint64_t unk50;                      
    uint64_t unk58;                      
    uint64_t unk60;                      
    uint64_t unk68;                      
    uint64_t unk70;                      
    uint64_t unk78;                      
    uint64_t unk80;                      
    uint64_t unk88;                      
    uint64_t unk90;                      
    uint64_t unk98;                      
    uint64_t unkA0;                      
    uint64_t unkA8;                      
    uint64_t unkB0;                      
    uint64_t unkB8;                      
    RefCountedHandle_14282bb40* unkC0;   
};
void FUN_142825b50(ShaderMaterial_14282b920*);
void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t*,TriggerEnterEventSink*,int);

void* FUN_14282bb40(MaterialObject_14282bb40* object, uint32_t flags)
{
    object->vtable = DAT_143095fa8;

    RefCountedHandle_14282bb40* first = object->unkC0;
    if (first)
    {
        object->unkC0 = 0;
        long count0 = _InterlockedDecrement(&first->refCount);
        if (count0 == 0)
            first->unk08();
    }

    RefCountedHandle_14282bb40* second = object->unkC0;
    if (second)
    {
        if (_InterlockedDecrement(&second->refCount) == 0)
            second->unk08();
    }

    FUN_142825b50((ShaderMaterial_14282b920*)object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, (TriggerEnterEventSink*)object, 0);
    }
    return object;
}
}   // namespace f4m_14282bb40

// @f4 0x14282bbf0
namespace f4m_14282bbf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142825b50(void*, int);

void* FUN_14282bbf0(void* apArg1, int apArg2)
{
    FUN_142825b50(apArg1, apArg2);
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
}   // namespace f4m_14282bbf0

// @f4 0x14282bc50
namespace f4m_14282bc50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14282a560(void*, int);

void* FUN_14282bc50(void* apArg1, int apArg2)
{
    FUN_14282a560(apArg1, apArg2);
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
}   // namespace f4m_14282bc50

// @f4 0x14282bcb0
namespace f4m_14282bcb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142829ea0(void*, int);

void* FUN_14282bcb0(void* apArg1, int apArg2)
{
    FUN_142829ea0(apArg1, apArg2);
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
}   // namespace f4m_14282bcb0

// @f4 0x14282bd10
namespace f4m_14282bd10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14282abf0(void*, int);

void* FUN_14282bd10(void* apArg1, int apArg2)
{
    FUN_14282abf0(apArg1, apArg2);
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
}   // namespace f4m_14282bd10

// @f4 0x14282bd70
namespace f4m_14282bd70 {
struct ShaderMaterial_14282b920;
struct TriggerEnterEventSink;

extern const void* const DAT_143096048[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct RefCountedHandle_14282bd70
{
    virtual void unk00();
    virtual void unk08();

    long refCount;              
};

struct ShaderMaterial_14282bd70
{
    const void* const* vtable;  
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    uint64_t unk28;             
    uint64_t unk30;             
    uint64_t unk38;             
    uint64_t unk40;             
    uint64_t unk48;             
    uint64_t unk50;             
    uint64_t unk58;             
    uint64_t unk60;             
    uint64_t unk68;             
    uint64_t unk70;             
    uint64_t unk78;             
    uint64_t unk80;             
    uint64_t unk88;             
    uint64_t unk90;             
    uint64_t unk98;             
    uint64_t unkA0;             
    uint64_t unkA8;             
    uint64_t unkB0;             
    uint64_t unkB8;             
    RefCountedHandle_14282bd70* unkC0; 
};
void FUN_142825b50(ShaderMaterial_14282b920*);
void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t*,TriggerEnterEventSink*,int);

void* FUN_14282bd70(ShaderMaterial_14282bd70* object, uint32_t flags)
{
    object->vtable = DAT_143096048;

    RefCountedHandle_14282bd70* handle = object->unkC0;
    if (handle != 0) {
        object->unkC0 = 0;
        long count0 = _InterlockedDecrement(&handle->refCount);
        if (count0 == 0)
            handle->unk08();
    }

    handle = object->unkC0;
    if (handle != 0) {
        if (_InterlockedDecrement(&handle->refCount) == 0)
            handle->unk08();
    }

    FUN_142825b50((ShaderMaterial_14282b920*)object);

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, (TriggerEnterEventSink*)object, 0);
    }

    return object;
}
}   // namespace f4m_14282bd70

// @f4 0x14282be20
namespace f4m_14282be20 {
struct ShaderMaterial_14282b920;
struct TriggerEnterEventSink;

extern "C" const void* const DAT_1430960e8[];
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct RefCountedHandle_14282be20
{
    virtual void unk00();
    virtual void unk08();

    long refCount;                                    
};

struct Object_14282be20
{
    const void* const* vtable;                        
    uint64_t unk08;                                   
    uint64_t unk10;                                   
    uint64_t unk18;                                   
    uint64_t unk20;                                   
    uint64_t unk28;                                   
    uint64_t unk30;                                   
    uint64_t unk38;                                   
    uint64_t unk40;                                   
    uint64_t unk48;                                   
    uint64_t unk50;                                   
    uint64_t unk58;                                   
    uint64_t unk60;                                   
    uint64_t unk68;                                   
    uint64_t unk70;                                   
    uint64_t unk78;                                   
    uint64_t unk80;                                   
    uint64_t unk88;                                   
    uint64_t unk90;                                   
    uint64_t unk98;                                   
    uint64_t unkA0;                                   
    uint64_t unkA8;                                   
    uint64_t unkB0;                                   
    uint64_t unkB8;                                   
    RefCountedHandle_14282be20* unkC0;                
};
void FUN_142825b50(ShaderMaterial_14282b920*);
void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t*,TriggerEnterEventSink*,int);

void* FUN_14282be20(Object_14282be20* object, uint32_t flags)
{
    object->vtable = DAT_1430960e8;

    RefCountedHandle_14282be20* previous = object->unkC0;
    if (previous) {
        object->unkC0 = 0;
        long count0 = _InterlockedDecrement(&previous->refCount);
        if (count0 == 0)
            previous->unk08();
    }

    RefCountedHandle_14282be20* current = object->unkC0;
    if (current) {
        if (_InterlockedDecrement(&current->refCount) == 0)
            current->unk08();
    }

    FUN_142825b50((ShaderMaterial_14282b920*)object);

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, (TriggerEnterEventSink*)object, 0);
    }

    return object;
}
}   // namespace f4m_14282be20

// @f4 0x14282bed0
namespace f4m_14282bed0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_142825b50(void* object);

// src: RTTI (BSLightingShaderMaterialSkinTint, vtable slot 0 is its scalar deleting destructor)
class BSLightingShaderMaterialSkinTint
{
public:
	virtual ~BSLightingShaderMaterialSkinTint() { FUN_142825b50(this); }

	void* FUN_14282bed0(unsigned int flags);
};

void* BSLightingShaderMaterialSkinTint::FUN_14282bed0(unsigned int flags)
{
	this->BSLightingShaderMaterialSkinTint::~BSLightingShaderMaterialSkinTint();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14282bed0

// @f4 0x14282bf30
namespace f4m_14282bf30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142825b50(void*, int);

void* FUN_14282bf30(void* apArg1, int apArg2)
{
    FUN_142825b50(apArg1, apArg2);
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
}   // namespace f4m_14282bf30

// @f4 0x14282bfe0
namespace f4m_14282bfe0 {
void* FUN_14282bfe0(void* self) {
    return self;
}
}   // namespace f4m_14282bfe0

// @f4 0x14282bff0
namespace f4m_14282bff0 {
typedef uint64_t (*MemberCallback14282bff0_24)(uint64_t, uint32_t, uint64_t, uint8_t);
typedef uint64_t (*MemberCallback14282bff0_3b)(uint64_t, uint32_t, uint64_t, uint32_t);
typedef uint64_t (*MemberCallback14282bff0_52)(uint64_t, uint32_t, uint64_t, uint32_t);
typedef uint64_t (*MemberCallback14282bff0_69)(uint64_t, uint32_t, uint64_t, uint32_t);
typedef uint64_t (*MemberCallback14282bff0_81)(uint64_t, uint32_t, uint64_t, uint8_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface14282bff0_bb {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t DAT_146541ff8;
extern uint64_t DAT_146541fb0;

void FUN_14282bff0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg2);
    (*reinterpret_cast<const MemberCallback14282bff0_24*>(value151 + 0x158))(arg2, 0, arg1 + 0x48, 1);
    const uint64_t value421 = *reinterpret_cast<const uint64_t*>(arg2);
    (*reinterpret_cast<const MemberCallback14282bff0_3b*>(value421 + 0x158))(arg2, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1), arg1 + 0x50, 0);
    const uint64_t value651 = *reinterpret_cast<const uint64_t*>(arg2);
    (*reinterpret_cast<const MemberCallback14282bff0_52*>(value651 + 0x158))(arg2, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x2), arg1 + 0x58, 0);
    const uint64_t value881 = *reinterpret_cast<const uint64_t*>(arg2);
    (*reinterpret_cast<const MemberCallback14282bff0_69*>(value881 + 0x158))(arg2, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x7), arg1 + 0x60, 0);
    const uint64_t value1111 = *reinterpret_cast<const uint64_t*>(arg2);
    (*reinterpret_cast<const MemberCallback14282bff0_81*>(value1111 + 0x158))(arg2, 3, arg1 + 0x68, 1);
    const uint64_t value1351 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint64_t value1391 = DAT_146541ff8;
    if (!(value1351 != value1391)) {
        const uint64_t value1481 = DAT_146541fb0;
        if (!(value1351 == value1481)) {
            if (!(value1481 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value1481)->value);
            }
            *reinterpret_cast<uint64_t*>(arg1 + 0x60) = value1481;
            if (!(value1351 == 0)) {
                const uint32_t atomicValue1781 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value1351)->value));
                if (!(atomicValue1781 != 0)) {
                    const uint64_t value1841 = *reinterpret_cast<const uint64_t*>(value1351);
                    reinterpret_cast<DispatchInterface14282bff0_bb*>(value1351)->Invoke();
                }
            }
        }
    }
}
}   // namespace f4m_14282bff0
