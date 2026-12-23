// src/f4staging/f4blk_1401d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1401d5040
namespace f4m_1401d5040 {
// FUN_1401d5040: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1401d5040;

class Checker_1401d5040 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1401d5040* a_item);  // 20
};

struct Callback_1401d5040 {
    bool*              result;   // 00
    Checker_1401d5040* checker;  // 08

    uint32_t FUN_1401d5040(void* a_key, Item_1401d5040* a_item);
};

uint32_t Callback_1401d5040::FUN_1401d5040(void* a_key, Item_1401d5040* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1401d5040

// @f4 0x1401d5080
namespace f4m_1401d5080 {
extern void* DAT_1458d55b8;

void* FUN_1401d5080()
{
    return DAT_1458d55b8;
}
}   // namespace f4m_1401d5080

// @f4 0x1401d5090
namespace f4m_1401d5090 {
struct UnknownData
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

extern UnknownData* DAT_1458d55f0;

UnknownData* FUN_1401d5090()
{
    UnknownData* object = DAT_1458d55f0;
    if (object != NULL && object->unknown01a == 6)
        return object;
    return NULL;
}
}   // namespace f4m_1401d5090

// @f4 0x1401d50b0
namespace f4m_1401d50b0 {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 6)
class BGSAction;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* DAT_1458d5628;

namespace JetpackUtils {

// The default object's form when it is a BGSAction, else null.  src: modding community (Buffout 4 PDB)
BGSAction* GetActionPostJetpack()
{
    TESForm* form = DAT_1458d5628;
    if (form && form->formType == 6) {
        return reinterpret_cast<BGSAction*>(form);
    }
    return 0;
}
}
}   // namespace f4m_1401d50b0

// @f4 0x1401d5180
namespace f4m_1401d5180 {
extern float DAT_1458d5640[];
extern const float DAT_142c48d60;

// src: REASONED copies and clamps one row in a grouped sample table.
void UpdateClampedSampleRow(uint32_t row, const float* samples, int group) {
    const int rowsPerGroup = 43;
    const int samplesPerRow = 54;
    if (row >= rowsPerGroup || !samples) {
        return;
    }
    const ptrdiff_t index = static_cast<ptrdiff_t>(group) * rowsPerGroup + row;
    auto destination = DAT_1458d5640 + index * samplesPerRow;
    const auto end = destination + samplesPerRow;
    for (; destination != end; ++destination, ++samples) {
        float sample = *samples;
        if (!(sample >= DAT_142c48d60)) {
            if (!(sample >= 0.0f)) {
                sample = 0.0f;
            }
        } else {
            sample = DAT_142c48d60;
        }
        *destination = sample;
    }
}
}   // namespace f4m_1401d5180

// @f4 0x1401d5480
namespace f4m_1401d5480 {
extern unsigned char DAT_1438cc980[];      // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;         // MemoryManager initFence

extern void FUN_141b0f450(void *cbuffer, void *initFence);          // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f2e0(void *cbuffer, void *ptr, bool release);  // MemoryManager::Deallocate  // src: PDB 1.10.155

// LipSynchAnim  // src: PDB 1.10.155
struct LipSynchAnim
{
    unsigned int iNumFrames;            // 0x00
    int iStartingFrame;                 // 0x04
    unsigned int uiNumPhonemeTargets;   // 0x08
    float **ppPhonemes;                 // 0x10
    float **ppModifiers;                // 0x18
    float *pPhonemes;                   // 0x20
    bool bHasGestures;                  // 0x28
    unsigned int uiVersionNumber;       // 0x2c
    // BSExternalAudioIO::ExternalLoad VoiceData;  // 0x30
    struct
    {
        unsigned int uiRefCount;        // 0x30
        unsigned int uiBufferSize;      // 0x34
        unsigned int uiSourceSize;      // 0x38
        unsigned int uiStreamOffset;    // 0x3c
        void *pBuffer;                  // 0x40
    } VoiceData;
};

// LipSynchAnim::~LipSynchAnim  // src: PDB 1.10.155
void FUN_1401d5480(LipSynchAnim *self)
{
    float *data = self->ppPhonemes ? *self->ppPhonemes : nullptr;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, data, false);

    float *phonemes = self->pPhonemes;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, phonemes, false);

    float **pp = self->ppPhonemes;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, pp, false);

    float **ppMods = self->ppModifiers;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, ppMods, false);

    void *pBuffer = self->VoiceData.pBuffer;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, pBuffer, false);
}
}   // namespace f4m_1401d5480

// @f4 0x1401d55b0
namespace f4m_1401d55b0 {
struct Iter_1401d55b0 {
    char pad00[0x10];
    uint8_t valid;
    char pad11[0x0f];
};

void* FUN_141cc5b30(Iter_1401d55b0* it, void* key, void* a, void* b);
void* FUN_1401d5600(Iter_1401d55b0* it);
void FUN_141cc5dc0(Iter_1401d55b0* it);

void* FUN_1401d55b0(void* key)
{
    Iter_1401d55b0 it;
    FUN_141cc5b30(&it, key, 0, 0);
    void* result = 0;
    if (it.valid)
        result = FUN_1401d5600(&it);
    FUN_141cc5dc0(&it);
    return result;
}
}   // namespace f4m_1401d55b0

// @f4 0x1401d5ab0
namespace f4m_1401d5ab0 {
// Resource locator; slot 8 prepares a path for reading.
class ResourceLocator
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Prepare(const char* path);
};

// A file path built in place: the text buffer and the resulting path.
struct PathBuffer
{
    char text[0x108];
    const char* path;  // 0x108
};

// Readable resource stream; good is set when the file opened.
struct ResourceStream
{
    uint64_t unknown00[2];
    bool good;  // 0x10
    uint8_t unknown11[0x17];
};

const char* FUN_141b7cd40(char* buffer, uint32_t size, const char* name, const char* folder);
void FUN_141b7d160(ResourceLocator** locator, uint32_t flags);
void FUN_141cc5e60(ResourceStream* stream, const char* path, ResourceLocator* locator) throw();
void FUN_141cc60c0(ResourceStream* stream) throw();

// Owns a ResourceStream for the lifetime of a scope.
struct ScopedResourceStream : ResourceStream
{
    ScopedResourceStream(const char* path, ResourceLocator* locator) { FUN_141cc5e60(this, path, locator); }
    ~ScopedResourceStream() { FUN_141cc60c0(this); }
};

struct SoundLoader
{
    bool FUN_1401d5ab0(const char* name, uint32_t options, bool streaming, bool looping);
};

bool FUN_1401d6300(SoundLoader* loader, ResourceStream& stream, bool streaming, uint32_t options, bool looping) throw();

// Opens the named file under the sound folder and loads it; returns false when it cannot be read.
bool SoundLoader::FUN_1401d5ab0(const char* name, uint32_t options, bool streaming, bool looping)
{
    bool loaded = false;
    PathBuffer buffer;
    buffer.path = FUN_141b7cd40(buffer.text, 0x104, name, "sound\\");
    ResourceLocator* locator;
    FUN_141b7d160(&locator, 0);
    locator->Prepare(buffer.path);
    ScopedResourceStream stream(buffer.path, locator);
    if (stream.good)
        loaded = FUN_1401d6300(this, stream, streaming, options, looping);
    return loaded;
}
}   // namespace f4m_1401d5ab0

// @f4 0x1401d5b80
namespace f4m_1401d5b80 {
bool FUN_1401d5b80(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x2c) != 0x334d4f54u;
}
}   // namespace f4m_1401d5b80
