// src/f4staging/f4blk_1423b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1423b06e0
namespace f4m_1423b06e0 {
struct LinkedState
{
    uint8_t pad00[0x58];
    uint8_t settings[0x10];  // 0x58
};

struct StateHolder
{
    uint8_t pad00[0x28];
    LinkedState* state;  // 0x28

    void* FUN_1423b06e0();
};

// Returns the linked state's settings block, or null when there is no state.
void* StateHolder::FUN_1423b06e0()
{
    return state ? state->settings : 0;
}
}   // namespace f4m_1423b06e0

// @f4 0x1423b06f0
namespace f4m_1423b06f0 {
extern char DAT_142f01060;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1423b06f0() const;
};

const void* BGSProcedureRangeExecState::FUN_1423b06f0() const
{
    return &DAT_142f01060;
}
}   // namespace f4m_1423b06f0

// @f4 0x1423b0700
namespace f4m_1423b0700 {
extern char DAT_142f010c0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1423b0700() const;
};

const void* BGSProcedureRangeExecState::FUN_1423b0700() const
{
    return &DAT_142f010c0;
}
}   // namespace f4m_1423b0700

// @f4 0x1423b0710
namespace f4m_1423b0710 {
__int64 FUN_1423b0710(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1423b0710

// @f4 0x1423b0720
namespace f4m_1423b0720 {
__int64 FUN_1423b0720(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1423b0720

// @f4 0x1423b0730
namespace f4m_1423b0730 {
__int64 FUN_1423b0730(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1423b0730

// @f4 0x1423b0740
namespace f4m_1423b0740 {
// FUN_1423b0740: passes the call on to the object held at +0xE0.
// src: reasoned (name unknown)
struct Inner_1423b0740 {
    uint64_t unk00;  // 00

    void FUN_14228a800();
};

struct Object_1423b0740 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    Inner_1423b0740* inner;  // E0

    void FUN_1423b0740();
};

void Object_1423b0740::FUN_1423b0740()
{
    inner->FUN_14228a800();
}
}   // namespace f4m_1423b0740

// @f4 0x1423b0750
namespace f4m_1423b0750 {
struct Object
{
    void *field00;
    void *field08;
    void *field10;
    void *field18;
    void *field20;
    void *value;
};

int FUN_1423b0750(Object *object)
{
    return object->value != 0;
}
}   // namespace f4m_1423b0750

// @f4 0x1423b0760
namespace f4m_1423b0760 {
struct FUN_1423b0760_Data
{
    uint8_t  unk000[0x13c];
    volatile uint32_t flags; // 0x13c, updated by other threads
};

// Reasoned: whether the top byte of the data's flags is nonzero.
struct FUN_1423b0760_Owner
{
    bool FUN_1423b0760() const;

    uint8_t             unk00[0xe0];
    FUN_1423b0760_Data* data; // 0xe0
};

bool FUN_1423b0760_Owner::FUN_1423b0760() const
{
    return (uint8_t)(data->flags >> 24) != 0;
}
}   // namespace f4m_1423b0760

// @f4 0x1423b0780
namespace f4m_1423b0780 {
// src: reasoned
struct Data_1423b0780
{
    uint8_t  unk000[0x138];
    volatile uint32_t packed; // 0x138, shared state; the top byte is a count
};

// src: reasoned
struct Owner_1423b0780
{
    bool FUN_1423b0780() const;

    uint8_t         unk00[0xE0];
    Data_1423b0780* data; // 0xE0
};

// Whether the data's top-byte count is non-zero.
bool Owner_1423b0780::FUN_1423b0780() const
{
    return (uint8_t)(data->packed >> 24) != 0;
}
}   // namespace f4m_1423b0780

// @f4 0x1423b07a0
namespace f4m_1423b07a0 {
struct FUN_1423b07a0_Data
{
    uint8_t  unk00[0xc8];
    uint32_t count; // 0xc8
};

// Reasoned: whether the data at 0xe0 has a nonzero count.
struct FUN_1423b07a0_Owner
{
    bool FUN_1423b07a0() const;

    uint8_t             unk00[0xe0];
    FUN_1423b07a0_Data* data; // 0xe0
};

bool FUN_1423b07a0_Owner::FUN_1423b07a0() const
{
    return data->count != 0;
}
}   // namespace f4m_1423b07a0

// @f4 0x1423b07c0
namespace f4m_1423b07c0 {
extern bool FUN_1423af550(void* context);

void FUN_1423b07c0(void* context, bool enabled)
{
    if (!enabled)
        FUN_1423af550(context);
}
}   // namespace f4m_1423b07c0

// @f4 0x1423b07d0
namespace f4m_1423b07d0 {
void FUN_1423af6f0(void* self);
void FUN_142299a50(void* target, const char* name, uint8_t flag, uint8_t value);
extern const char DAT_142c4bb83[];
extern double DAT_142c68008;

struct Node_1423b07d0
{
    unsigned char unk00[0x60];
    struct Target_1423b07d0* target;
};

struct Target_1423b07d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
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
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168(double value) = 0;
    virtual void unk170();
    virtual void unk178(double value) = 0;
};

void FUN_1423b07d0(Node_1423b07d0* node, uint8_t flag)
{
    if (flag != 0)
        return;
    FUN_1423af6f0(node);
    Target_1423b07d0* target = node->target;
    target->unk168(DAT_142c68008);
    target->unk178(DAT_142c68008);
    FUN_142299a50(target, DAT_142c4bb83, 1, 1);
}
}   // namespace f4m_1423b07d0

// @f4 0x1423b0910
namespace f4m_1423b0910 {
namespace Scaleform {
template <class T>
class Pickable_3b0910
{
public:
    Pickable_3b0910(T* p) : pV(p) {}
    T* pV;
};

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_text {
class CSMSettings;
}
}

namespace InstanceTraits {
class Traits
{
public:
    void* Alloc() const;
};

namespace fl_text {
class CSMSettings : public Traits
{
public:
    static Pickable_3b0910<Instances::fl_text::CSMSettings> MakeInstance(CSMSettings& t);
};
}
}
}
}
}

extern char DAT_142f03af0;

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_text {
class CSMSettings
{
public:
    void* vtable;
    uint8_t pad08[0x38];
    void* m40;
    void* m48;
    void* m50;
};
}
}
}
}
}

void* FUN_142080150(void* source);
void FUN_142166f40(Scaleform::GFx::AS3::Instances::fl_text::CSMSettings* created, void* source);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
namespace fl_text {
// src: PC_PDB_2019 0x1423b0910
Pickable_3b0910<Instances::fl_text::CSMSettings> CSMSettings::MakeInstance(CSMSettings& t)
{
    void* mem = FUN_142080150(&t);
    Instances::fl_text::CSMSettings* created = (Instances::fl_text::CSMSettings*)mem;
    if (mem != 0)
    {
        FUN_142166f40(created, &t);
        created->vtable = &DAT_142f03af0;
        created->m40 = 0;
        created->m48 = 0;
        created->m50 = 0;
    }
    return Pickable_3b0910<Instances::fl_text::CSMSettings>(created);
}
}
}
}
}
}
}   // namespace f4m_1423b0910

// @f4 0x1423b0990
namespace f4m_1423b0990 {
void* FUN_142080150(void* object);
void* FUN_1423ab390(void* object, void* source);

struct ResultHolder
{
    void* unknown000;
};

ResultHolder* FUN_1423b0990(ResultHolder* output, void* source)
{
    void* found = FUN_142080150(source);
    if (found)
    {
        output->unknown000 = FUN_1423ab390(found, source);
        return output;
    }
    output->unknown000 = 0;
    return output;
}
}   // namespace f4m_1423b0990

// @f4 0x1423b09e0
namespace f4m_1423b09e0 {
extern unsigned char DAT_142f042f0[];

struct CreatedObject
{
    unsigned char* unknown000;
};

struct ObjectOutput
{
    CreatedObject* object;
};

CreatedObject* FUN_142080150(void* source);
void FUN_142246ed0(CreatedObject* object, void* source);

ObjectOutput* FUN_1423b09e0(ObjectOutput* output, void* source)
{
    CreatedObject* object = FUN_142080150(source);
    if (object != NULL)
    {
        FUN_142246ed0(object, source);
        output->object = object;
        object->unknown000 = DAT_142f042f0;
        return output;
    }
    output->object = NULL;
    return output;
}
}   // namespace f4m_1423b09e0

// @f4 0x1423b0a50
namespace f4m_1423b0a50 {
extern "C" const void* const DAT_142f044c0[];
extern "C" const void* const DAT_142f044a0[];
extern "C" void FUN_1421236f0(void* self);

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace Text
{
struct StyleManagerBase
{
    const void* const* baseState;
};

struct StyleKey
{
    int kind;
    char keyState[4];
    char name[8];
    char keyTail[8];
};

struct StyleManager
{
    StyleManagerBase base;
    void* styles;
    StyleKey tempKey;
    int state;
    char managerTail[4];
};
}

namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
namespace fl_events
{
class Event : public fl::Object {};
class EventDispatcher : public Event {};
}
}

namespace Instances
{
namespace fl_events
{
class EventDispatcher
{
public:
protected:
    __declspec(nothrow) explicit EventDispatcher(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x50];
};
}
namespace fl_text
{
class StyleSheet : public fl_events::EventDispatcher
{
public:
    explicit StyleSheet(InstanceTraits::Traits& traits) : EventDispatcher(traits)
    {
        ((const void**)this)[0] = DAT_142f044c0;
        const void* const** base = &cssBase;
        *base = DAT_142f044a0;
        cssStyles = 0;
        cssKind = 2;
        FUN_1421236f0(cssName);
        cssState = 0;
    }

private:
    const void* const* cssBase;
    void* cssStyles;
    int cssKind;
    char cssPad[4];
    char cssName[8];
    char cssKeyTail[8];
    int cssState;
};
}
}

namespace InstanceTraits
{
namespace fl_text
{
class StyleSheet : public fl_events::EventDispatcher
{
public:
    static Pickable<Instances::fl_text::StyleSheet> MakeInstance(StyleSheet& t);
};

// src: PC_PDB_2019 0x1423b0a50
Pickable<Instances::fl_text::StyleSheet> StyleSheet::MakeInstance(StyleSheet& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_text::StyleSheet>(
        storage ? new (storage) Instances::fl_text::StyleSheet(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_1423b0a50

// @f4 0x1423b0ae0
namespace f4m_1423b0ae0 {
extern unsigned char DAT_142f04b70[];

struct CreatedObject
{
    unsigned char* unknown000;
};

struct ObjectOutput
{
    CreatedObject* object;
};

CreatedObject* FUN_142080150(void* source);
void FUN_142247550(CreatedObject* object, void* source);

ObjectOutput* FUN_1423b0ae0(ObjectOutput* output, void* source)
{
    CreatedObject* object = FUN_142080150(source);
    if (object != NULL)
    {
        FUN_142247550(object, source);
        output->object = object;
        object->unknown000 = DAT_142f04b70;
        return output;
    }
    output->object = NULL;
    return output;
}
}   // namespace f4m_1423b0ae0

// @f4 0x1423b0b50
namespace f4m_1423b0b50 {
void *FUN_142080150(void *key);
void *FUN_1423abac0(void *parent, void *key);

void **FUN_1423b0b50(void **slot, void *key)
{
    void *parent = FUN_142080150(key);
    if (parent)
        *slot = FUN_1423abac0(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1423b0b50

// @f4 0x1423b0ba0
namespace f4m_1423b0ba0 {
struct TargetObj {
    void* vtable;
    uint8_t unk_08[0x38];
    uint64_t unk_40;
    uint64_t unk_48;
    uint64_t unk_50;
    uint64_t unk_58;
    uint64_t unk_60;
    uint64_t unk_68;
};

struct OutHolder {
    TargetObj* ptr;
    OutHolder(TargetObj* p) : ptr(p) {}
};

extern void* DAT_142f04d00;
TargetObj* FUN_142080150(void* arg);
void FUN_142166f40(TargetObj* obj, void* arg);

OutHolder FUN_1423b0ba0(void* arg) {
    TargetObj* obj = FUN_142080150(arg);
    if (obj) {
        FUN_142166f40(obj, arg);
        obj->vtable = &DAT_142f04d00;
        obj->unk_40 = 0;
        obj->unk_48 = 0;
        obj->unk_50 = 0;
        obj->unk_58 = 0;
        obj->unk_60 = 0;
        obj->unk_68 = 0;
    }
    return OutHolder(obj);
}
}   // namespace f4m_1423b0ba0

// @f4 0x1423b0c20
namespace f4m_1423b0c20 {
// src: PDB 1.10.155

// Head of an AS3 instance object: the vtable pointer and the traits pointer come
// from the AS3 object base; the dynamic-attribute hash and the user-data holder
// follow it. The derived instance data starts right after this part.
struct AS3ObjectHeader
{
    const void *__vftable;
    void *pTraits;
    int64_t dynAttrs[5];
    void *pUserDataHolder;
};

void *FUN_142080150(void *traits);                     // Scaleform::GFx::AS3::Traits::Alloc
void FUN_142166f40(void *object, void *traits);        // Scaleform::GFx::AS3::Instances::fl::Object::Object
void FUN_1422fe140(void *snapshotData);                // Scaleform::GFx::StaticTextSnapshotData::StaticTextSnapshotData

extern const void *DAT_142f05590[];                    // TextSnapshot vtable

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_text
{
struct TextSnapshot;
}
}

template <class T>
struct Pickable
{
    T *pV;
};

namespace InstanceTraits
{
namespace fl_text
{
struct TextSnapshot
{
    static Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot> *
    MakeInstance(Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot> *result,
                 TextSnapshot *t);
};
}
}
}
}
}

Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot> *
Scaleform::GFx::AS3::InstanceTraits::fl_text::TextSnapshot::MakeInstance(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot> *result,
    Scaleform::GFx::AS3::InstanceTraits::fl_text::TextSnapshot *t)
{
    AS3ObjectHeader *instance = (AS3ObjectHeader *)FUN_142080150(t);

    if (instance != nullptr)
    {
        FUN_142166f40(instance, t);
        instance->__vftable = DAT_142f05590;
        FUN_1422fe140((char *)instance + sizeof(AS3ObjectHeader));
        result->pV = (Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot *)instance;
    }
    else
    {
        result->pV = nullptr;
    }
    return result;
}
}   // namespace f4m_1423b0c20

// @f4 0x1423b0ca0
namespace f4m_1423b0ca0 {
struct Traits;

extern const void* DAT_142f03af0[];

struct Instance
{
    const void* const* vtable;
    uint8_t unk08[0x38];
    void* unk40;
    void* unk48;
    void* unk50;
};

void* FUN_142080150(Traits& traits);
void FUN_142166f40(Instance* object, Traits& traits);

struct InstancePointer
{
    Instance* object;

    void FUN_1420be0d0(Instance* other);
};

struct InstanceTraits
{
    void FUN_1423b0ca0(InstancePointer& result, Traits& traits);
};

void InstanceTraits::FUN_1423b0ca0(InstancePointer& result, Traits& traits)
{
    void* memory = FUN_142080150(traits);
    Instance* object;
    if (memory)
    {
        object = static_cast<Instance*>(memory);
        FUN_142166f40(object, traits);
        object->vtable = DAT_142f03af0;
        object->unk40 = 0;
        object->unk48 = 0;
        object->unk50 = 0;
    }
    else
    {
        object = 0;
    }
    result.FUN_1420be0d0(object);
}
}   // namespace f4m_1423b0ca0

// @f4 0x1423b0d10
namespace f4m_1423b0d10 {
void* FUN_142080150(void* object);
void* FUN_1423ab390(void* object, void* source);
void* FUN_1420be0d0(void* destination, void* value);

void* FUN_1423b0d10(void* object, void* destination, void* source)
{
    void* found = FUN_142080150(source);
    if (found)
        found = FUN_1423ab390(found, source);
    return FUN_1420be0d0(destination, found);
}
}   // namespace f4m_1423b0d10

// @f4 0x1423b0d50
namespace f4m_1423b0d50 {
extern unsigned char DAT_142f042f0[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* FUN_142080150(void* source);
void FUN_142246ed0(CreatedObject* object, void* source);
void* FUN_1420be0d0(void* output, CreatedObject* object);

void* FUN_1423b0d50(void* object, void* output, void* source)
{
    CreatedObject* created = FUN_142080150(source);
    if (created != NULL)
    {
        FUN_142246ed0(created, source);
        created->unknown000 = DAT_142f042f0;
    }
    else
    {
        created = NULL;
    }
    return FUN_1420be0d0(output, created);
}
}   // namespace f4m_1423b0d50

// @f4 0x1423b0db0
namespace f4m_1423b0db0 {
// src: PC_PDB_2019 0x1423b0db0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142f044a0[];
extern uint8_t DAT_142f044c0[];
uint8_t* FUN_142080150(uint8_t*);
void FUN_1420be0d0(uint8_t*, uint8_t*);
void FUN_1421236f0(uint8_t*);
void FUN_142216e20(uint8_t*, uint8_t*);

void FUN_1423b0db0(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* r0;
    r0 = FUN_142080150(a2);
    if (((uint64_t)r0 != (uint64_t)0)) {
        FUN_142216e20(r0, a2);
        *(uint64_t*)(r0) = (uint64_t)DAT_142f044c0;
        *(uint64_t*)(r0 + 0x58) = (uint64_t)DAT_142f044a0;
        ((uint64_t*)(r0 + 0x60))[0] = (uint64_t)0;
        *(uint32_t*)(r0 + 0x68) = 2;
        FUN_1421236f0((r0 + 0x70));
        *(uint32_t*)(r0 + 0x80) = 0;
        v0 = r0;
    } else {
        v0 = 0;
    }
    FUN_1420be0d0(a1, v0);
}
}   // namespace f4m_1423b0db0

// @f4 0x1423b0e40
namespace f4m_1423b0e40 {
extern unsigned char DAT_142f04b70[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* FUN_142080150(void* source);
void FUN_142247550(CreatedObject* object, void* source);
void* FUN_1420be0d0(void* output, CreatedObject* object);

void* FUN_1423b0e40(void* object, void* output, void* source)
{
    CreatedObject* created = FUN_142080150(source);
    if (created != NULL)
    {
        FUN_142247550(created, source);
        created->unknown000 = DAT_142f04b70;
    }
    else
    {
        created = NULL;
    }
    return FUN_1420be0d0(output, created);
}
}   // namespace f4m_1423b0e40

// @f4 0x1423b0ea0
namespace f4m_1423b0ea0 {
struct Owner;
struct Target;
struct Node;

Node* FUN_142080150(Target* target);
Node* FUN_1423abac0(Node* node, Target* target);
void* FUN_1420be0d0(Owner* owner, Node* node);

// Finds the target's node, resolves it against the target, and hands the result to the owner.
void* FUN_1423b0ea0(void* context, Owner* owner, Target* target)
{
    Node* node = FUN_142080150(target);
    if (node)
    {
        node = FUN_1423abac0(node, target);
    }
    return FUN_1420be0d0(owner, node);
}
}   // namespace f4m_1423b0ea0

// @f4 0x1423b0ee0
namespace f4m_1423b0ee0 {
extern unsigned char DAT_142f04d00[];

struct CreatedObject
{
    unsigned char* unknown000;
    uint8_t unknown008[0x38];
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
};

CreatedObject* FUN_142080150(void* context);
void FUN_142166f40(CreatedObject* object, void* context);
void* FUN_1420be0d0(void* source, CreatedObject* object);

void* FUN_1423b0ee0(void* output, void* source, void* context)
{
    CreatedObject* created = FUN_142080150(context);
    if (created != NULL)
    {
        FUN_142166f40(created, context);
        created->unknown000 = DAT_142f04d00;
        created->unknown040 = 0;
        created->unknown048 = 0;
        created->unknown050 = 0;
        created->unknown058 = 0;
        created->unknown060 = 0;
        created->unknown068 = 0;
    }
    else
    {
        created = NULL;
    }
    return FUN_1420be0d0(source, created);
}
}   // namespace f4m_1423b0ee0

// @f4 0x1423b0f60
namespace f4m_1423b0f60 {
struct Result0;

struct Member40_Result0
{
	char data[0x8];
};

struct Result0
{
	char* p0;
	char pad08[0x38];
	Member40_Result0 k40;
};

extern char DAT_142f05590[];
Result0* FUN_142080150(unsigned __int64);
void FUN_142166f40(Result0*, unsigned __int64);
void FUN_1422fe140(void*);
void FUN_1420be0d0(unsigned __int64, Result0*);

void FUN_1423b0f60(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = FUN_142080150(auiArg2);
	Result0* v0;
	if (r0)
	{
	FUN_142166f40(r0, auiArg2);
	r0->p0 = DAT_142f05590;
	FUN_1422fe140(&r0->k40);
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	FUN_1420be0d0(auiArg1, v0);
}
}   // namespace f4m_1423b0f60
