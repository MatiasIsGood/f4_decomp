// src/f4staging/f4blk_141c30000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x141c3f1d0
namespace f4m_141c3f1d0 {
// src: modding community, interned string wrapper.
class BSFixedString
{
public:
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
    const char* data;
};

// src: RTTI and modding community, reference-counted object base.
struct NiObject
{
    void* vtable;
    uint32_t referenceCount;
};

// src: modding community, interpolation time cached by the base class.
struct NiInterpolator : NiObject
{
    float lastTime;
};

// src: modding community, named scene object.
struct NiAVObject : NiObject
{
    BSFixedString name;
};

// src: RTTI, interpolator that tracks a named scene object.
struct NiLookAtInterpolator : NiInterpolator
{
    uint16_t flags;
    NiAVObject* lookAt;
    BSFixedString lookAtName;
    bool ResolveLookAtName();
};

extern const char* FUN_141b41fe0(const BSFixedString* name);
extern BSFixedString* FUN_141b41ed0(BSFixedString* destination, const BSFixedString* source);

extern BSFixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern void FUN_142b57d10();
extern int FUN_142936bcc(void (*cleanup)());

// src: reasoned name, stores the tracked object's name before clearing its pointer.
bool NiLookAtInterpolator::ResolveLookAtName()
{
    const char* name = FUN_141b41fe0(&lookAt->name);
    if (name)
    {
        FUN_141b41ed0(&lookAtName, &BSFixedString(name));
        lookAt = 0;
        return true;
    }
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_141b41ed0(&lookAtName, &DAT_1458d4170);
    return false;
}
}   // namespace f4m_141c3f1d0

// @f4 0x141c3f690
namespace f4m_141c3f690 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// src: reasoned name, a binary input stream with a running byte position
class BinaryInputStream
{
public:
    virtual ~BinaryInputStream();
    virtual void Seek(int offset);
    virtual void GetPosition();
    virtual void SetPosition();
    virtual void SetEndianSwap();
    virtual size_t Read(void* buffer, unsigned int size);

    size_t position;
};

class NiStream;

// src: reasoned name, a stream that loads serialized scene objects
class NiStream
{
public:
    void Read(void* buffer, unsigned int size)
    {
        BinaryInputStream* input = binaryInput;
        input->position += input->Read(buffer, size);
    }

private:
    // src: reasoned names for the stream state preceding its binary input
    void* vtable;
    void* streamState[114];
    BinaryInputStream* binaryInput;
};

// src: reasoned name, a member initialized separately within each morph target
class MorphTargetName;
void FUN_141b41ca0(MorphTargetName* name) throw();

class MorphTargetName
{
public:
    MorphTargetName() throw() { FUN_141b41ca0(this); }

private:
    const char* string;
};

// src: reasoned name, one set of vertex data and animation keys for a morph
struct MorphTarget
{
    void* vertices;
    MorphTargetName name;
    unsigned int keyCount;
    void* keys;

    MorphTarget() throw() : vertices(NULL), keyCount(0), keys(NULL) {}
    ~MorphTarget();

    static void* operator new[](size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
};

// src: RTTI
class NiMorphData
{
public:
    // src: reasoned name, loads the morph data from a binary stream
    virtual void LoadBinary(NiStream& stream);

private:
    uint32_t refCount;
    uint32_t objectFlags;
    unsigned int targetCount;
    unsigned int vertexCount;
    MorphTarget* targets;
    bool relativeTargets;
};

void FUN_141b94a40(NiMorphData* data, NiStream* stream);
void FUN_141c3fcd0(MorphTarget* target, NiStream* stream, unsigned int vertexCount);

void NiMorphData::LoadBinary(NiStream& stream)
{
    FUN_141b94a40(this, &stream);
    stream.Read(&targetCount, sizeof(targetCount));
    stream.Read(&vertexCount, sizeof(vertexCount));

    uint8_t relative;
    stream.Read(&relative, sizeof(relative));
    relativeTargets = relative == 1;

    targets = new MorphTarget[targetCount];
    for (unsigned int i = 0; i < targetCount; ++i)
        FUN_141c3fcd0(&targets[i], &stream, vertexCount);
}
}   // namespace f4m_141c3f690
