// src/f4staging/f4blk_141c10000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "NiPoint3.h"

// @f4 0x141c1c000
namespace f4m_141c1c000 {
uint64_t FUN_141b8f960();
uint64_t FUN_141ba96e0(uint64_t, uint64_t);
class DispatchInterface141c1c000_38 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141c1c000(uint64_t arg1, uint64_t arg2)
{
    FUN_141b8f960();
    FUN_141ba96e0(arg1 + 0xc, arg2);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c1c000_38*>(value3)->Invoke(arg1 + 0x1c, 4);
    *reinterpret_cast<uint64_t*>(value3 + 0x8) = (*reinterpret_cast<const uint64_t*>(value3 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace f4m_141c1c000

// @f4 0x141c1c050
namespace f4m_141c1c050 {
struct Stream
{
    virtual ~Stream();
    virtual void Close();
    virtual void Flush();
    virtual void Seek();
    virtual void Tell();
    virtual void Write();
    virtual size_t Read(void* destination, uint32_t size);
    uint64_t position;
};

struct LoadContext
{
    uint8_t contextState[0x3a0];
    Stream* stream;
};

struct Position
{
    float x, y, z;
};

struct Rotation
{
    float x, y, z, w;
};

struct Transform
{
    Position position;
    Rotation rotation;
    float scale;
};

void FUN_141b8f9f0(Position* position, LoadContext* context);
void FUN_141ba9790(Rotation* rotation, LoadContext* context);

void FUN_141c1c050(Transform* transform, LoadContext* context)
{
    FUN_141b8f9f0(&transform->position, context);
    FUN_141ba9790(&transform->rotation, context);
    Stream* stream = context->stream;
    stream->position += stream->Read(&transform->scale, sizeof(transform->scale));
}
}   // namespace f4m_141c1c050

// @f4 0x141c1c1c0
namespace f4m_141c1c1c0 {
struct CloningProcess;

// One item of the list; it copies itself into another item.
struct ListItem {
    void FUN_141c248d0(ListItem* destination, CloningProcess* process);

    uint64_t storage[9];
};

struct ItemOwner {
    void FUN_141c1c1c0(ItemOwner* destination, CloningProcess* process);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    ListItem* items;
    uint64_t unk50;
    uint16_t itemCount;
};

void FUN_141c1b5f0(ItemOwner* owner, ItemOwner* destination, CloningProcess* process);
void FUN_141c1cfa0(ItemOwner* owner, uint16_t itemCount);

// Copies this object into a clone: the base members, then a list of the same length with every item copied.
void ItemOwner::FUN_141c1c1c0(ItemOwner* destination, CloningProcess* process)
{
    FUN_141c1b5f0(this, destination, process);
    FUN_141c1cfa0(destination, itemCount);
    for (uint16_t i = 0; i < itemCount; ++i) {
        items[i].FUN_141c248d0(&destination->items[i], process);
    }
}
}   // namespace f4m_141c1c1c0

// @f4 0x141c1c250
namespace f4m_141c1c250 {
// Loads a multi-target transform controller: its base controller's data, the count of extra targets (2 bytes), room
// for them (FUN_141c1cfa0), then each target's link; every target read gets bit 0x80 of its flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 NiBinaryStream.h (slots 00-06 and member)
class NiBinaryStream
{
public:
    struct BufferInfo;

    virtual ~NiBinaryStream();                                      // 00
    virtual operator bool() const = 0;                              // 01
    virtual void Seek(ptrdiff_t numBytes) = 0;                      // 02
    virtual size_t GetPosition() const;                             // 03
    virtual void GetBufferInfo(BufferInfo& info);                   // 04
    virtual size_t DoRead(void* buffer, size_t bytes) = 0;          // 05
    virtual size_t DoWrite(const void* buffer, size_t bytes) = 0;   // 06

    // Reads the bytes and advances the stream's position by what was read.
    void Read(void* buffer, size_t bytes) { absoluteCurrentPos += DoRead(buffer, bytes); }

    size_t absoluteCurrentPos;   // 08
};

class NiAVObject;

// src: RTTI (NiStream), istr after CommonLibF4 NiStream.h
class NiStream
{
public:
    virtual ~NiStream();

    NiAVObject* FUN_141bba130();   // reads one object link

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;   // 398
};

// src: CommonLibF4 NiFlags.h
template <class Integral, class Owner>
class NiTFlags
{
public:
    Integral flags;   // 00
};

// src: RTTI (NiAVObject), flags after CommonLibF4 NiAVObject.h
class NiAVObject
{
public:
    virtual ~NiAVObject();

    unsigned char unknown008[0x100];
    NiTFlags<uint64_t, NiAVObject> flags;   // 108
};

// src: RTTI (NiObject)
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiInterpController; NiObject's line first)
class NiInterpController : public NiObject
{
public:
    void FUN_141c1b600(NiStream& stream);   // NiInterpController::LoadBinary (src: CommonLibF4 NiObject.h, slot 1B)

    unsigned char unknown010[0x40];
};

// src: RTTI (NiMultiTargetTransformController; NiInterpController first)
class NiMultiTargetTransformController : public NiInterpController
{
public:
    void LoadBinary(NiStream& stream);   // src: CommonLibF4 NiObject.h (NiObject slot 1B; vtable from the f4decomp symbol map)
    void FUN_141c1cfa0(uint16_t count);   // makes room for the extra targets

    NiAVObject** extraTargets;     // 50, src: nif.xml (NifTools) Extra Targets
    uint16_t numExtraTargets;      // 58, src: nif.xml (NifTools) Num Extra Targets
};

void NiMultiTargetTransformController::LoadBinary(NiStream& stream)
{
    FUN_141c1b600(stream);
    stream.istr->Read(&numExtraTargets, 2);
    FUN_141c1cfa0(numExtraTargets);
    for (uint16_t i = 0; i < numExtraTargets; ++i)
    {
        NiAVObject* target = stream.FUN_141bba130();
        extraTargets[i] = target;
        if (target)
            target->flags.flags |= 0x80;
    }
}
}   // namespace f4m_141c1c250

// @f4 0x141c1c2f0
namespace f4m_141c1c2f0 {
struct NodeEntry
{
    uint8_t unk000[0x108];
    uint64_t flags;
};

struct NodeList
{
    uint8_t unk00[0x50];
    NodeEntry** items;
    uint16_t count;
};

struct Owner
{
    uint8_t unk00[0x58];
};

void FUN_141c1b610(void* self);

void FUN_141c1c2f0(void* self)
{
    FUN_141c1b610(self);

    NodeList* list = (NodeList*)self;
    for (uint16_t i = 0; i < list->count; ++i)
    {
        NodeEntry* entry = list->items[i];
        if (entry != 0)
            entry->flags |= 0x80;
    }
}
}   // namespace f4m_141c1c2f0

// @f4 0x141c1c340
namespace f4m_141c1c340 {
void FUN_141c1b620();

void FUN_141c1c340(void)
{
    FUN_141c1b620();
    return;
}
}   // namespace f4m_141c1c340

// @f4 0x141c1c350
namespace f4m_141c1c350 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

class NiObject;

// src: modding community (NiStream: SaveLinkID is vtable slot 11; its output stream at +0x3A0)
class MultiTargetSaveStream {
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
    virtual void SaveLinkID(NiObject* object);  // slot 11

    uint8_t unk008[0x3a0 - 8];
    PairBinaryStream* output;  // 3A0
};

// src: RTTI (.?AVNiMultiTargetTransformController@@); fields from this function, names from the modding community
struct MultiTargetTransformControllerSaveView {
    uint8_t unk00[0x50];
    NiObject** targets;     // 50
    uint16_t targetCount;   // 58
};

void FUN_141c1b630(MultiTargetTransformControllerSaveView* controller, MultiTargetSaveStream& stream);  // NiInterpController::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiMultiTargetTransformController) and RTTI.
// Saves the base controller, the target count, and a link to each target.
void SaveBinary(MultiTargetTransformControllerSaveView* controller, MultiTargetSaveStream& stream)
{
    FUN_141c1b630(controller, stream);
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&controller->targetCount, sizeof(controller->targetCount));
    for (unsigned short i = 0; i < controller->targetCount; ++i) {
        stream.SaveLinkID(controller->targets[i]);
    }
}
}   // namespace f4m_141c1c350

// @f4 0x141c1c3e0
namespace f4m_141c1c3e0 {
// src: modding community (Gamebryo NiObject: IsEqual is vtable slot 31)
class MultiTarget {
public:
    virtual ~MultiTarget();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual bool IsEqual(MultiTarget* other);
};

// src: RTTI (.?AVNiMultiTargetTransformController@@) seen through the members this function compares; a separate
// stand-in name because another function of this file declares the class for its update loop.
struct MultiTargetControllerView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    MultiTarget** targets;   // 50
    uint16_t targetCount;    // 58
};

bool FUN_141c1b640(MultiTargetControllerView* controller, MultiTargetControllerView* other);  // the base IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiMultiTargetTransformController) and RTTI. Equal
// when the base is equal, the target counts match and each target pair is equal or both are missing.
bool IsEqual(MultiTargetControllerView* controller, MultiTargetControllerView* other)
{
    if (!FUN_141c1b640(controller, other)) {
        return false;
    }
    if (other->targetCount != controller->targetCount) {
        return false;
    }
    for (uint16_t i = 0; i < controller->targetCount; ++i) {
        if ((controller->targets[i] && !other->targets[i]) || (!controller->targets[i] && other->targets[i])) {
            return false;
        }
        if (controller->targets[i] && !other->targets[i]->IsEqual(controller->targets[i])) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141c1c3e0

// @f4 0x141c1c560
namespace f4m_141c1c560 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142e1c758[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141ba6950(void*);
void FUN_141b3d920(void*);

struct Elem {
    virtual void Destroy(int flags);
};

struct NiMultiTargetTransformController {
    void* vtable;
    uint8_t pad8[0x40];
    Elem* targets;
    void* extra;
};

void FUN_141c1c560(NiMultiTargetTransformController* self)
{
    ((void**)self)[0] = (void*)DAT_142e1c758;
    Elem* t = self->targets;
    if (t)
    {
        int* hdr = (int*)((uint8_t*)t - 8);
        if (*hdr != 0)
        {
            ((void (**)(void*, int))*(void***)t)[0](t, 3);
        }
        else
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, hdr, 0);
        }
    }
    FUN_141b3d920(self->extra);
    FUN_141ba6950(self);
}
}   // namespace f4m_141c1c560

// @f4 0x141c1c7d0
namespace f4m_141c1c7d0 {
// NiMultiTargetTransformController is named by the game's RTTI. The shared
// headers do not define it yet, so only the layout this function reads is
// declared here, with the fields named by their offsets.
class NiMultiTargetTransformController {
public:
    void* vtable;          // 0x00
    unsigned int unk08;    // 0x08
    unsigned int unk0C;    // 0x0C
    void* unk10;           // 0x10
    void* unk18;           // 0x18
    void* unk20;           // 0x20
    void* unk28;           // 0x28
    void* unk30;           // 0x30
    void* unk38;           // 0x38
    void* unk40;           // 0x40
    void* unk48;           // 0x48
    void* unk50;           // 0x50
    unsigned short unk58;  // 0x58

    unsigned short FUN_141c1c7d0();
};

static_assert(offsetof(NiMultiTargetTransformController, unk58) == 0x58, "");

// Returns the 16-bit field at 0x58 (virtual slot 50).
unsigned short NiMultiTargetTransformController::FUN_141c1c7d0()
{
    return unk58;
}
}   // namespace f4m_141c1c7d0

// @f4 0x141c1c7e0
namespace f4m_141c1c7e0 {
// The ID of the interpolator at an index: the name of the extra target at that index.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: CommonLibF4 BSFixedString.h (RTTI names it as a template argument)
class BSFixedString
{
public:
    const char* FUN_141b41fe0() const;   // the string's text

    void* data;
};

// src: RTTI (NiAVObject; base NiObjectNET); the name field after CommonLibF4 NiObjectNET.h
class NiAVObject : public NiObject
{
public:
    BSFixedString name;   // 010
};

// src: RTTI (NiMultiTargetTransformController); the targets as the NIF format names them (src: nif.xml (NifTools),
// Extra Targets).
class NiMultiTargetTransformController : public NiObject
{
public:
    const char* FUN_141c1c7e0(uint16_t index);

    unsigned char unknown010[0x40];
    NiAVObject** extraTargets;   // 050
};

const char* NiMultiTargetTransformController::FUN_141c1c7e0(uint16_t index)
{
    return extraTargets[index]->name.FUN_141b41fe0();
}
}   // namespace f4m_141c1c7e0

// @f4 0x141c1c800
namespace f4m_141c1c800 {
struct StringEntry;
struct FixedString {
    StringEntry* entry;
};

struct NamedTarget {
    void* dispatch;
    uint32_t referenceCount;
    FixedString name;
};

extern const uint16_t DAT_142e1cc04;
const char* FUN_141b41fe0(const FixedString* name);

struct NiMultiTargetTransformController {
    unsigned char controllerState[0x50];
    NamedTarget** targets;
    uint16_t targetCount;

    uint16_t FUN_141c1c800(const char* name) const;
};

uint16_t NiMultiTargetTransformController::FUN_141c1c800(const char* name) const
{
    if (!name)
        return DAT_142e1cc04;

    for (uint16_t index = 0; index < targetCount; ++index)
    {
        const NamedTarget* target = targets[index];
        if (target && strcmp(FUN_141b41fe0(&target->name), name) == 0)
            return index;
    }
    return DAT_142e1cc04;
}
}   // namespace f4m_141c1c800

// @f4 0x141c1c8b0
namespace f4m_141c1c8b0 {
// The index of the interpolator with an ID: the first extra target with that name, or the invalid index.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 BSFixedString.h (RTTI names it as a template argument); compared by its data pointer
class BSFixedString
{
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const char* data;
};

extern uint16_t DAT_142e1cc04;   // the invalid interpolator index

// src: RTTI (NiObject)
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiAVObject; base NiObjectNET); name after CommonLibF4 NiObjectNET.h
class NiAVObject : public NiObject
{
public:
    BSFixedString name;   // 010
};

// src: RTTI (NiMultiTargetTransformController); the targets as the NIF format names them (src: nif.xml (NifTools),
// Num Extra Targets, Extra Targets).
class NiMultiTargetTransformController : public NiObject
{
public:
    uint16_t FUN_141c1c8b0(const BSFixedString& id) const;

    unsigned char unknown010[0x40];
    NiAVObject** extraTargets;   // 050
    uint16_t numExtraTargets;    // 058
};

uint16_t NiMultiTargetTransformController::FUN_141c1c8b0(const BSFixedString& id) const
{
    for (uint16_t i = 0; i < numExtraTargets; ++i)
    {
        NiAVObject* target = extraTargets[i];
        if (target && target->name == id)
            return i;
    }
    return DAT_142e1cc04;
}
}   // namespace f4m_141c1c8b0

// @f4 0x141c1c8f0
namespace f4m_141c1c8f0 {
struct TargetEntry_141c1c8f0
{
    uint8_t data[0x48];
};

struct Controller_141c1c8f0
{
    uint8_t pad[0x48];
    TargetEntry_141c1c8f0* entries; // 0x48
};

TargetEntry_141c1c8f0* FUN_141c1c8f0(Controller_141c1c8f0* self, uint16_t index)
{
    return &self->entries[index];
}
}   // namespace f4m_141c1c8f0

// @f4 0x141c1c910
namespace f4m_141c1c910 {
// Does nothing (an empty override or callback).
void FUN_141c1c910()
{
}
}   // namespace f4m_141c1c910

// @f4 0x141c1cb30
namespace f4m_141c1cb30 {
// FUN_141c1cb30 - NiMultiTargetTransformController::CreatePoseInterpolator  // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern void FUN_141b0f450(void* aBuffer, void* aFence);
extern void* FUN_141b0efd0(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
extern void FUN_141ba94c0(void* aQuaternion, const void* aMatrix);
extern void* FUN_141c20190(void* aInterpolator, const void* aPoseValue);

struct NiQuaternion
{
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

struct NiQuatTransform
{
    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};

struct NiMatrix3
{
    float pad[12];
};

struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

struct NiAVObject
{
    char pad[0x30];
    NiTransform m_kLocal;
};

struct NiMultiTargetTransformController
{
    char pad[0x50];
    NiAVObject** m_ppkTargets;
    unsigned __int16 m_usNumInterps;
};

void* FUN_141c1cb30(NiMultiTargetTransformController* aController, unsigned __int16 aIndex)
{
    NiAVObject* target = aController->m_ppkTargets[aIndex];

    NiQuaternion rotate;
    FUN_141ba94c0(&rotate, &target->m_kLocal.m_Rotate);

    float x = target->m_kLocal.m_Translate.x;
    float y = target->m_kLocal.m_Translate.y;
    float z = target->m_kLocal.m_Translate.z;
    float w = rotate.m_fW;
    float rx = rotate.m_fX;
    float ry = rotate.m_fY;
    float rz = rotate.m_fZ;
    float scale = target->m_kLocal.m_fScale;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    void* result = FUN_141b0efd0(DAT_1438cc980, 0x48, 0, false);
    if (result != nullptr)
    {
        NiQuatTransform pose;
        pose.m_kTranslate.x = x;
        pose.m_kTranslate.y = y;
        pose.m_kTranslate.z = z;
        pose.m_kRotate.m_fW = w;
        pose.m_kRotate.m_fX = rx;
        pose.m_kRotate.m_fY = ry;
        pose.m_kRotate.m_fZ = rz;
        pose.m_fScale = scale;
        return FUN_141c20190(result, &pose);
    }
    return result;
}
}   // namespace f4m_141c1cb30

// @f4 0x141c1cc70
namespace f4m_141c1cc70 {
// Does nothing (an empty override or callback).
void FUN_141c1cc70()
{
}
}   // namespace f4m_141c1cc70

// @f4 0x141c1cc80
namespace f4m_141c1cc80 {
// The blend interpolator for an index: the controller's own one at that index, whatever the other arguments.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiBlendTransformInterpolator)
class NiBlendTransformInterpolator : public NiObject
{
public:
    unsigned char unknown010[0x38];
};

// src: RTTI (NiMultiTargetTransformController); the array is named in our own words.
class NiMultiTargetTransformController : public NiObject
{
public:
    NiBlendTransformInterpolator* FUN_141c1cc80(uint16_t index, bool, bool, float, uint8_t) const;

    unsigned char unknown010[0x38];
    NiBlendTransformInterpolator* blendInterpolators;   // 048
};

NiBlendTransformInterpolator* NiMultiTargetTransformController::FUN_141c1cc80(uint16_t index, bool, bool, float,
                                                                               uint8_t) const
{
    return &blendInterpolators[index];
}
}   // namespace f4m_141c1cc80

// @f4 0x141c1cca0
namespace f4m_141c1cca0 {
// src: reasoned. One interpolator held inline by the controller (72 bytes); vtable slot 53 updates it with the time
// and weight the controller was given.
class MultiTargetInterpolator {
public:
    virtual ~MultiTargetInterpolator();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Update(float time, float weight);

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};

// src: RTTI (.?AVNiMultiTargetTransformController@@); fields from this function
class NiMultiTargetTransformController {
public:
    virtual ~NiMultiTargetTransformController();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    MultiTargetInterpolator* interpolators;  // 48
    void* unk50;
    uint16_t interpolatorCount;  // 58
};

// src: RTTI (slot 61 of NiMultiTargetTransformController's vtable) and a reasoned name. Passes the update on to every interpolator it holds.
void UpdateInterpolators(NiMultiTargetTransformController* controller, float time, float weight)
{
    for (uint16_t i = 0; i < controller->interpolatorCount; ++i) {
        controller->interpolators[i].Update(time, weight);
    }
}
}   // namespace f4m_141c1cca0

// @f4 0x141c1cd20
namespace f4m_141c1cd20 {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node DAT_145c08f38;

bool FUN_141c1cd20(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &DAT_145c08f38)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace f4m_141c1cd20

// @f4 0x141c1cd70
namespace f4m_141c1cd70 {
class NiObject;
class NiAVObject;
class NiCloningProcess;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The engine's hash map (BSTScatterTable): buckets of { key, value, next }, chains end at a sentinel.
// src: PC_PDB_2019 (class name).  Reasoned layout of the members used here.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    bool GetAt(K akKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound) {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t uiUnk00;
    unsigned int uiSize;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class and member names)
class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
};

// src: PC_PDB_2019 (class name)
class NiBlendTransformInterpolator {
public:
    virtual ~NiBlendTransformInterpolator();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void ProcessClone(NiCloningProcess& kCloning);   // slot 32

    uint8_t unk08[0x48 - 0x08];
};

// src: PC_PDB_2019 (class name)
class NiTimeController {
public:
    virtual ~NiTimeController();
    virtual void ProcessClone(NiCloningProcess& kCloning);

    uint8_t unk08[0x28 - 0x08];
};

// src: PC_PDB_2019 (class name)
class NiInterpController : public NiTimeController {
};

// src: PC_PDB_2019 (class and member names)
class NiMultiTargetTransformController : public NiInterpController {
public:
    virtual void ProcessClone(NiCloningProcess& kCloning);

    uint8_t unk28[0x48 - 0x28];
    NiBlendTransformInterpolator* m_pkBlendInterps;
    NiAVObject** m_ppkTargets;
    unsigned short m_usNumInterps;
};

// src: PC_PDB_2019 0x141c1cd70
void NiMultiTargetTransformController::ProcessClone(NiCloningProcess& kCloning)
{
    NiTimeController::ProcessClone(kCloning);

    NiObject* pkClone = nullptr;
    kCloning.m_kCloneMap.GetAt(reinterpret_cast<NiObject*>(this), pkClone);
    NiMultiTargetTransformController* pkDest = reinterpret_cast<NiMultiTargetTransformController*>(pkClone);

    for (unsigned short us = 0; us < m_usNumInterps; us++) {
        m_pkBlendInterps[us].ProcessClone(kCloning);
        NiAVObject* pkTarget = m_ppkTargets[us];
        if (pkTarget) {
            pkDest->m_ppkTargets[us] = (kCloning.m_kCloneMap.GetAt(reinterpret_cast<NiObject*>(pkTarget), pkClone)) ? reinterpret_cast<NiAVObject*>(pkClone) : nullptr;
        }
    }
}
}   // namespace f4m_141c1cd70

// @f4 0x141c1cee0
namespace f4m_141c1cee0 {
extern "C" void* memcpy(void* dst, const void* src, size_t n);
void NiFree(void* p);
void FUN_140021bd0(void* block) throw();

class Element_141c1cee0
{
public:
    virtual void* Destroy(uint32_t flags);   // slot 0: vector deleting destructor
};

class Array_141c1cee0
{
public:
    void FUN_141c1cee0(uint16_t newSize);
    void FUN_141c1cfa0(uint16_t newSize);

    char pad00[0x48];
    Element_141c1cee0* elements;    // 0x48
    void** data;                    // 0x50
    uint16_t capacity;              // 0x58
};

void Array_141c1cee0::FUN_141c1cee0(uint16_t newSize)
{
    uint16_t oldSize = capacity;
    if (oldSize < newSize)
    {
        void** oldData = data;
        if (elements)
        {
            uint32_t count = ((uint32_t*)elements)[-2];
            if (count)
                elements->Destroy(3);
            else
                FUN_140021bd0((char*)elements - 8);
        }
        elements = 0;
        data = 0;
        FUN_141c1cfa0(newSize);
        memcpy(data, oldData, (size_t)oldSize << 3);
        NiFree(oldData);
    }
}
}   // namespace f4m_141c1cee0

// @f4 0x141c1cf80
namespace f4m_141c1cf80 {
// Tells whether an interpolator suits this controller: asks the interpolator whether it supports transform
// values.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);
    // Slots 0x100-0x190 are not used here; named by their offsets.
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual bool unknown198() const;   // whether the interpolator supports transform values

    unsigned char unknown008[0x8];
};

// src: RTTI (NiInterpolator)
class NiInterpolator : public NiObject
{
};

// src: RTTI (NiMultiTargetTransformController)
class NiMultiTargetTransformController : public NiObject
{
public:
    bool FUN_141c1cf80(const NiInterpolator* interpolator, uint16_t index) const;
};

bool NiMultiTargetTransformController::FUN_141c1cf80(const NiInterpolator* interpolator, uint16_t index) const
{
    return interpolator->unknown198();
}
}   // namespace f4m_141c1cf80
