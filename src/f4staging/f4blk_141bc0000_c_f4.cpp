// src/f4staging/f4blk_141bc0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>

// @f4 0x141bcc810
namespace f4m_141bcc810 {
struct BinaryInput {
    struct Methods {
        void* unknown[5];
        size_t (*read)(BinaryInput*, void*, size_t);
    };

    const Methods* methods;
    size_t position;

    template<class T>
    void Read(T& value) {
        position += methods->read(this, &value, sizeof(value));
    }
};

struct NiStream {
    uint8_t streamHeader[0xc];
    char streamName[260];
    uint8_t headerState[0xf4];
    uint32_t userVersion;
    char sourceName[260];
    uint8_t objectState[0x8c];
    BinaryInput* input;
    uint8_t loadState[0x148];
    uint32_t error;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int*);

struct NiAllocator {
    static void* operator new[](size_t bytes) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(bytes, 0, false);
    }
};

struct NiObject { uint8_t objectState[0x10]; };
struct NiTransform { float rotation[3][4], translate[3], scale; };
struct NiBound { float center[3], radius; };

void FUN_141b94a40(NiObject*, NiStream&);
void FUN_141b90070(NiTransform*, NiStream&);
void FUN_141bb2520(NiBound*, NiStream&);
void FUN_141bb9910(NiStream*, uint32_t);
int FormatTextBuffer(char* out, size_t length, const char* format, ...);
extern const char DAT_142e190e8[], DAT_142e19108[], DAT_142e19148[], DAT_142e19180[];
extern void (*DAT_1438cc7e8)(const char* message, const char* caption, bool);

struct BoneVertexWeight : NiAllocator {
    uint16_t index;
    float weight;
    BoneVertexWeight() : index(0), weight(0.0f) {}
};
struct BoneData;
void FUN_141bcced0(BoneData*);
struct BoneData : NiAllocator {
    NiTransform skinToBone;
    NiBound bound;
    BoneVertexWeight* weights;
    uint16_t numVertices;
    BoneData() { FUN_141bcced0(this); }
};
struct NiSkinData : NiObject {
    NiTransform rootTransform;
    BoneData* bones;
    uint32_t numBones;
    void LoadBinary(NiStream& stream);
};

static_assert(sizeof(BoneData) == 0x60, "bone record stride");
static_assert(offsetof(NiStream, userVersion) == 0x204, "user version offset");
static_assert(offsetof(NiStream, input) == 0x398, "input offset");
static_assert(offsetof(NiStream, error) == 0x4e8, "stream error offset");

// src: NiSkinData RTTI and stream virtual slot. The legacy diagnostics reference
// a named mesh exception and two constant format strings in the image.
void NiSkinData::LoadBinary(NiStream& stream)
{
    FUN_141b94a40(this, stream);
    FUN_141b90070(&rootTransform, stream);
    stream.input->Read(numBones);
    bones = new BoneData[numBones];
    bool hasWeights;
    stream.input->Read(hasWeights);

    if (stream.userVersion < 11 && !stream.error && numBones &&
        _stricmp(stream.sourceName, DAT_142e190e8) != 0) {
        FUN_141bb9910(&stream, 3);
        char message[512];
        if (*stream.streamName)
            FormatTextBuffer(message, sizeof(message), DAT_142e19108, stream.streamName, stream.sourceName);
        else
            FormatTextBuffer(message, sizeof(message), DAT_142e19148, stream.sourceName);
        if (DAT_1438cc7e8)
            DAT_1438cc7e8(message, DAT_142e19180, false);
    }

    for (uint32_t i = 0; i < numBones; ++i) {
        BoneData& bone = bones[i];
        FUN_141b90070(&bone.skinToBone, stream);
        FUN_141bb2520(&bone.bound, stream);
        stream.input->Read(bone.numVertices);
        if (hasWeights) {
            bone.weights = new BoneVertexWeight[bone.numVertices];
            for (uint32_t j = 0; j < bone.numVertices; ++j) {
                BoneVertexWeight& vertex = bone.weights[j];
                stream.input->Read(vertex.index);
                stream.input->Read(vertex.weight);
            }
        } else {
            bone.weights = 0;
        }
    }
}
}   // namespace f4m_141bcc810
