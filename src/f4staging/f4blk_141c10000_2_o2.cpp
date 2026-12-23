// src/f4staging/f4blk_141c10000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"

// @f4 0x141c125c0
namespace f4m_141c125c0 {
struct SeqRefObj {
    virtual ~SeqRefObj() {}
    virtual void DeleteThis() {}
    uint32_t refCount; // +8
};

struct SeqSource {
    uint8_t pad[8];
    uint32_t type; // +8
};

struct SeqTarget {
    uint8_t pad0[0x38];
    SeqRefObj* first;      // +0x38
    uint8_t pad1[0x20];
    SeqRefObj* second;     // +0x60
    uint8_t pad2[0x40];
    SeqRefObj** list;      // +0xa8
    uint16_t listCount;    // +0xb0
};

extern void FUN_141b94a50(SeqTarget* self, SeqSource* src);
extern SeqRefObj* FUN_141bba1a0(SeqSource* src);

void FUN_141c125c0(SeqTarget* self, SeqSource* src)
{
    FUN_141b94a50(self, src);
    SeqRefObj* obj = FUN_141bba1a0(src);
    SeqRefObj* old = self->first;
    if (old != obj) {
        if (obj) _InterlockedIncrement((long*)&obj->refCount);
        self->first = obj;
        if (old) {
            uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
            if (remaining == 0) old->DeleteThis();
        }
    }
    self->second = FUN_141bba1a0(src);
    uint16_t i = 0;
    if (src->type - 0x16 <= 6) {
        FUN_141bba1a0(src);
        self->list = 0;
        self->listCount = i;
    }
    if (src->type > 0x1c && i < self->listCount) {
        do {
            SeqRefObj* item = FUN_141bba1a0(src);
            SeqRefObj** slot = &self->list[i];
            SeqRefObj* cur = *slot;
            if (cur != item) {
                if (item) _InterlockedIncrement((long*)&item->refCount);
                *slot = item;
                if (cur) {
                    uint32_t remaining = _InterlockedDecrement((long*)&cur->refCount);
                    if (remaining == 0) cur->DeleteThis();
                }
            }
            ++i;
        } while (i < self->listCount);
    }
}
}   // namespace f4m_141c125c0

// @f4 0x141c126b0
namespace f4m_141c126b0 {
class NiRTTI;
class NiCloningProcess;
class NiBinaryStream;
class NiObject;

class NiStream
{
public:
    // Virtual names and order: src: modding community (CommonLibF4 layout); slot positions confirmed by the match.
    virtual ~NiStream();
    virtual bool Load(NiBinaryStream* a_stream);
    virtual bool Load(char* a_buffer, uint64_t a_size);
    virtual bool Load(const char* a_fileName);
    virtual bool Save(NiBinaryStream* a_stream);
    virtual bool Save(char*& a_buffer, uint64_t& a_size);
    virtual bool Save(const char* a_fileName);
    virtual bool RegisterFixedString(const BSFixedString& a_string);
    virtual bool RegisterSaveObject(NiObject* a_object);
    virtual void ChangeObject(NiObject* a_object);
};

class NiObject : public NiRefObject
{
public:
    // Virtual names and order: src: modding community (CommonLibF4 layout); slot positions confirmed by the match.
    virtual const NiRTTI* GetRTTI() const;
    virtual void* IsNode();
    virtual const void* IsNode() const;
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriStrips();
    virtual void* IsTriShape();
    virtual void* IsDynamicTriShape();
    virtual void* IsSegmentedTriShape();
    virtual void* IsSubIndexTriShape();
    virtual void* IsNiGeometry();
    virtual void* IsNiTriBasedGeom();
    virtual void* IsNiTriShape();
    virtual void* IsParticlesGeom();
    virtual void* IsParticleSystem();
    virtual void* IsLinesGeom();
    virtual void* IsLight();
    virtual void* IsBhkNiCollisionObject();
    virtual void* IsBhkBlendCollisionObject();
    virtual void* IsBhkRigidBody();
    virtual void* IsBhkLimitedHingeConstraint();
    virtual void* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& a_cloning);
    virtual void LoadBinary(NiStream& a_stream);
    virtual void LinkObject(NiStream& a_stream);
    virtual bool RegisterStreamables(NiStream& a_stream);
    virtual void SaveBinary(NiStream& a_stream);
    virtual bool IsEqual(NiObject* a_object);
};

class NiInterpolator : public NiObject
{
};

class NiInterpController : public NiObject
{
};

class NiBlendInterpolator;
class NiTextKeyExtraData : public NiObject
{
};

class NiControllerSequence : public NiObject
{
public:
    class InterpArrayItem
    {
    public:
        NiInterpolator* interpolator;       // 00
        NiInterpController* interpCtlr;     // 08
        NiBlendInterpolator* blendInterp;   // 10
        uint8_t blendIdx;                   // 18
        uint8_t priority;                   // 19
    };

    class IDTag
    {
    public:
        BSFixedString avObjectName;     // 00
        BSFixedString propertyType;     // 08
        BSFixedString ctlrType;         // 10
        BSFixedString ctlrID;           // 18
        BSFixedString interpolatorID;   // 20
    };

    virtual bool RegisterStreamables(NiStream& a_stream);

    BSFixedString name;                 // 10
    uint32_t arraySize;                 // 18
    uint32_t arrayGrowBy;               // 1C
    InterpArrayItem* interpArray;       // 20
    IDTag* idTagArray;                  // 28
    float seqWeight;                    // 30
    NiTextKeyExtraData* textKeys;       // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    BSFixedString accumRootName;        // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unkA0;                     // A0
    NiObject** unkA8;                   // A8
    uint16_t unkB0;                     // B0
};

// src: PC_PDB_2019 0x141c126b0
bool NiControllerSequence::RegisterStreamables(NiStream& a_stream)
{
    if (!NiObject::RegisterStreamables(a_stream)) {
        return false;
    }

    for (uint32_t i = 0; i < arraySize; ++i) {
        InterpArrayItem& item = interpArray[i];
        if (item.interpolator) {
            item.interpolator->RegisterStreamables(a_stream);
        }
        if (item.interpCtlr) {
            item.interpCtlr->RegisterStreamables(a_stream);
        }

        IDTag& tag = idTagArray[i];
        a_stream.RegisterFixedString(tag.avObjectName);
        a_stream.RegisterFixedString(tag.propertyType);
        a_stream.RegisterFixedString(tag.ctlrType);
        a_stream.RegisterFixedString(tag.ctlrID);
        a_stream.RegisterFixedString(tag.interpolatorID);
    }

    if (textKeys) {
        textKeys->RegisterStreamables(a_stream);
    }

    a_stream.RegisterFixedString(name);
    a_stream.RegisterFixedString(accumRootName);

    for (uint16_t i = 0; i < unkB0; ++i) {
        unkA8[i]->RegisterStreamables(a_stream);
    }

    return true;
}
}   // namespace f4m_141c126b0

// @f4 0x141c12810
namespace f4m_141c12810 {
struct BinaryOutput {
    struct Methods {
        void* unknown[6];
        size_t (*write)(BinaryOutput*, const void*, size_t);
    };

    const Methods* methods;
    size_t position;

    template<class T>
    void Write(const T& value) {
        position += methods->write(this, &value, sizeof(value));
    }
};

class NiObject;
struct NiStream {
    struct Methods {
        void* preceding[11];
        void (*saveLink)(NiStream*, const NiObject*);
    };
    const Methods* methods;
    uint8_t unknown08[0x398];
    BinaryOutput* output;

    void SaveLink(const NiObject* object) { methods->saveLink(this, object); }
};

void FUN_141bb9af0(NiStream&, const BSFixedString&);
void FUN_141b94a80(NiObject*, NiStream&);

class NiObject {
public:
    uint8_t objectData[0x10];
};

class NiControllerSequence : public NiObject {
public:
    struct InterpArrayItem {
        NiObject* interpolator;
        NiObject* controller;
        NiObject* blendInterpolator;
        uint8_t blendIndex, priority;
    };
    struct IDTag {
        BSFixedString objectName, propertyType, controllerType, controllerID, interpolatorID;
    };
    BSFixedString name;
    uint32_t arraySize, growBy;
    InterpArrayItem* items;
    IDTag* tags;
    float weight;
    NiObject* textKeys;
    uint32_t cycleType;
    float frequency, beginKeyTime, endKeyTime;
    uint8_t timingState[0x10];
    NiObject* owner;
    uint8_t playbackState[0x20];
    BSFixedString accumRootName;
    uint8_t rootState[0x18];
    NiObject** animNotes;
    uint16_t numNotes;

    void SaveBinary(NiStream& stream);
};

static_assert(sizeof(NiControllerSequence::InterpArrayItem) == 0x20, "interpolator slot");
static_assert(sizeof(NiControllerSequence::IDTag) == 0x28, "identifier tag");

// src: NiControllerSequence RTTI and CommonLibF4's sequence and IDTag layouts.
void NiControllerSequence::SaveBinary(NiStream& stream)
{
    FUN_141b94a80(this, stream);
    FUN_141bb9af0(stream, name);
    stream.output->Write(arraySize);
    stream.output->Write(growBy);

    for (uint32_t i = 0; i < arraySize; ++i) {
        const InterpArrayItem& item = items[i];
        stream.SaveLink(item.interpolator);
        stream.SaveLink(item.controller);
        stream.output->Write(item.priority);
        const IDTag& tag = tags[i];
        FUN_141bb9af0(stream, tag.objectName);
        FUN_141bb9af0(stream, tag.propertyType);
        FUN_141bb9af0(stream, tag.controllerType);
        FUN_141bb9af0(stream, tag.controllerID);
        FUN_141bb9af0(stream, tag.interpolatorID);
    }
    stream.output->Write(weight);
    stream.SaveLink(textKeys);
    stream.output->Write(cycleType);
    stream.output->Write(frequency);
    stream.output->Write(beginKeyTime);
    stream.output->Write(endKeyTime);
    stream.SaveLink(owner);
    FUN_141bb9af0(stream, accumRootName);
    stream.output->Write(numNotes);
    for (uint16_t i = 0; i < numNotes; ++i)
        stream.SaveLink(animNotes[i]);
}
}   // namespace f4m_141c12810

// @f4 0x141c12c70
namespace f4m_141c12c70 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141c16f50(void* obj);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag_141c12c70 {
    uint32_t prev;

    AutoTag_141c12c70(uint32_t v)
    {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }

    ~AutoTag_141c12c70()
    {
        DAT_146a8c9c0 = prev;
    }
};

static inline void* GetMemMgr_141c12c70()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and constructs a 0xb8-byte object under TLS tag 0x74.
// src: reasoned name
void* AllocWithTag_141c12c70()
{
    AutoTag_141c12c70 guard(0x74);
    void* obj = FUN_141b0efd0(GetMemMgr_141c12c70(), 0xb8, 0, false);
    if (obj) {
        return FUN_141c16f50(obj);
    }
    return 0;
}
}   // namespace f4m_141c12c70
