// src/f4staging/f4blk_141c50000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141c571a0
namespace f4m_141c571a0 {
struct ParticleTransform_141c571a0 {
    float rotation[3][4];
    float translation[3];
    float scale;
};

struct ParticleBinaryStream_141c571a0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual size_t Read(void* data, uint32_t size);

    size_t position;
};

struct ParticleStream_141c571a0 {
    char unknown[0x398];
    ParticleBinaryStream_141c571a0* binary;
};

struct NiParticleSystem {
    char unknown0[0x70];
    ParticleTransform_141c571a0 transform;
    char unknown1[0xee];
    bool resetTransform;

    void FUN_141c571a0(ParticleStream_141c571a0* stream);
};

void FUN_141bb6ac0(NiParticleSystem* system, ParticleStream_141c571a0* stream);
void FUN_141b8fdd0(ParticleTransform_141c571a0* transform);
void FUN_141bba070(ParticleStream_141c571a0* stream);

void NiParticleSystem::FUN_141c571a0(ParticleStream_141c571a0* stream)
{
    FUN_141bb6ac0(this, stream);
    uint8_t flag;
    ParticleBinaryStream_141c571a0* input = stream->binary;
    input->position += input->Read(&flag, sizeof(flag));
    resetTransform = flag != 0;
    if (resetTransform) {
        FUN_141b8fdd0(&transform);
    }
    FUN_141bba070(stream);
}
}   // namespace f4m_141c571a0

// @f4 0x141c57430
namespace f4m_141c57430 {
class BinaryStream;
class ParticleModifier {
public:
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
    virtual bool RegisterStreamables(BinaryStream* stream);
};

struct ParticleModifierEntry {
    ParticleModifierEntry* next;
    ParticleModifierEntry* prev;
    ParticleModifier* modifier;
};

struct ModifierList {
    ParticleModifierEntry* head;
    ParticleModifierEntry* GetHeadPos() const { return head; }
    ParticleModifier* const& GetNext(ParticleModifierEntry*& pos) const
    {
        ParticleModifier* const& element = pos->modifier;
        pos = pos->next;
        return element;
    }
};

struct ParticleSystem {
    char base[0x170];
    ModifierList modifiers;
};

extern bool FUN_141bb6d40(ParticleSystem*, BinaryStream*);
bool FUN_141c57430(ParticleSystem* system, BinaryStream* stream)
{
    if (!FUN_141bb6d40(system, stream))
        return false;

    ParticleModifierEntry* pos = system->modifiers.GetHeadPos();
    while (pos)
    {
        ParticleModifier* modifier = system->modifiers.GetNext(pos);
        modifier->RegisterStreamables(stream);
    }
    return true;
}
}   // namespace f4m_141c57430

// @f4 0x141c57490
namespace f4m_141c57490 {
struct Stream;
struct Serializer;

// Updates the writer before it is serialized.  src: reasoned name
extern "C" void FUN_141bb6d80(void* self);

// The stream's virtual table: the writer entry at 0x30.  src: reasoned name
struct StreamVTable {
    void* pad000[0x30 / 8];
    uint64_t (*write)(Stream* stream, const void* data, uint32_t size);  // 0x30
};

// The stream the object state is written to.  src: reasoned name
struct Stream {
    StreamVTable* vtable;  // 0x00
    uint64_t count;        // 0x08
};

// The serializer's virtual table: the child visitor at 0x58.  src: reasoned name
struct SerializerVTable {
    void* pad000[0x58 / 8];
    void (*visit)(Serializer* self, void* child);  // 0x58
};

// What the writer is attached to: its vtable, the state flag at 0x19e, the value at 0x180,
// the child list at 0x170 and the stream at 0x3a0.  src: reasoned name
struct Writer {
    void* vtable;      // 0x00
    uint8_t pad008[0x168];
    void* children;    // 0x170
    uint32_t pad178;   // 0x178
    uint32_t pad17c;   // 0x17c
    uint32_t value;    // 0x180
    uint8_t pad184[0x1a];
    uint8_t flag;      // 0x19e
};

// The owner of the stream: the vtable plus the stream at 0x3a0.  src: reasoned name
struct Serializer {
    SerializerVTable* vtable;  // 0x00
    uint8_t pad008[0x398];
    Stream* stream;            // 0x3a0
};

// A child list node: the next node at +0 and the child pointer at +0x10.  src: reasoned name
struct ChildNode {
    ChildNode* next;  // 0x00
    uint8_t pad008[8];
    void* child;      // 0x10
};

// Writes the writer's flag and value, then asks the serializer to visit every child.
// src: reasoned name
void FUN_141c57490(Writer* self, Serializer* serializer)
{
    FUN_141bb6d80(self);

    uint8_t flag = self->flag;
    Stream* stream = serializer->stream;
    stream->count += stream->vtable->write(stream, &flag, 1);

    uint32_t value = self->value;
    stream = serializer->stream;
    stream->count += stream->vtable->write(stream, &value, 4);

    ChildNode* node = (ChildNode*)self->children;
    while (node != NULL) {
        void*& child = node->child;
        node = node->next;
        serializer->vtable->visit(serializer, child);
    }
}
}   // namespace f4m_141c57490

// @f4 0x141c57540
namespace f4m_141c57540 {
// src: modding community (Gamebryo NiPSysModifier: a NiObject, IsEqual is vtable slot 31; its name at +0x10)
class NiPSysModifier {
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
    virtual bool IsEqual(NiPSysModifier* other);  // slot 31

    void* unk08;
    const char* name;  // 10 (a pooled string: equal names share one pointer)
};

// src: modding community (Gamebryo NiTPointerList node: next, previous, element)
struct PSysModifierNode {
    PSysModifierNode* next;      // 00
    PSysModifierNode* previous;  // 08
    NiPSysModifier* element;     // 10
};

// src: modding community (Gamebryo NiTPointerList::GetNext: the element at the position, then step to the next node)
inline NiPSysModifier* const& GetNext(PSysModifierNode*& position)
{
    NiPSysModifier* const& element = position->element;
    position = position->next;
    return element;
}

// src: RTTI (.?AVNiParticleSystem@@); fields from this function, names from the modding community (Gamebryo)
struct ParticleSystemView {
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
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    PSysModifierNode* modifiers;  // 170
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    uint8_t unk198[5];
    bool worldSpace;              // 19D
    bool unk19E;                  // 19E
};

bool FUN_141bb6e50(ParticleSystemView* system, ParticleSystemView* other);  // the base class's IsEqual

// src: modding community (Gamebryo NiParticleSystem::GetModifierByName, inlined)
inline NiPSysModifier* GetModifierByName(ParticleSystemView* system, const char* const& name)
{
    PSysModifierNode* position = system->modifiers;
    while (position) {
        NiPSysModifier* modifier = GetNext(position);
        if (modifier && modifier->name == name) {
            return modifier;
        }
    }
    return 0;
}

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiParticleSystem) and RTTI. Equal when the base
// part, two flags and every modifier (against the other's modifier of the same name) are equal.
bool IsEqual(ParticleSystemView* system, ParticleSystemView* other)
{
    if (!FUN_141bb6e50(system, other) || system->unk19E != other->unk19E || system->worldSpace != other->worldSpace) {
        return false;
    }
    PSysModifierNode* position = system->modifiers;
    while (position) {
        NiPSysModifier* modifier = GetNext(position);
        if (!modifier->IsEqual(GetModifierByName(other, modifier->name))) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141c57540

// @f4 0x141c577b0
namespace f4m_141c577b0 {
extern uint8_t DAT_142e25b18[];
void FUN_141bb6f50();

uint64_t * FUN_141c577b0(uint64_t *argument1,uint64_t argument2,uint8_t argument3)

{
  FUN_141bb6f50();
  *argument1 = (uint64_t)DAT_142e25b18;
  *(uint32_t *)(argument1 + 0x30) = 0;
  argument1[0x2e] = 0;
  argument1[0x2f] = 0;
  *(uint16_t *)((int64_t)argument1 + 0x19c) = 0;
  *(uint32_t *)(argument1 + 0x31) = 0x3f800000;
  *(uint32_t *)((int64_t)argument1 + 0x18c) = 0x3f800000;
  *(uint32_t *)(argument1 + 0x32) = 0x3f800000;
  *(uint32_t *)((int64_t)argument1 + 0x194) = 0x3f800000;
  *(uint32_t *)(argument1 + 0x33) = 0xff7fffff;
  *(uint8_t *)((int64_t)argument1 + 0x19e) = argument3;
  return argument1;
}
}   // namespace f4m_141c577b0

// @f4 0x141c57840
namespace f4m_141c57840 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
};


void FUN_141c57840(Object* apArg1)
{
    apArg1->vf67();
}
}   // namespace f4m_141c57840

// @f4 0x141c57bc0
namespace f4m_141c57bc0 {
class Node
{
public:
    virtual void unknown000();
    virtual void unknown008();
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
    virtual void unknown148(Node* node, uint16_t kind, void* context);
};

struct ListNode
{
    ListNode* next;
    uint8_t unknown008[0x8];
    Node* node;
};

struct Owner
{
    uint8_t unknown000[0x160];
    Node* node;
    uint8_t unknown168[0x8];
    ListNode* list;
};

void FUN_141c57bc0(Owner* object, uint16_t kind, void* context)
{
    Node* node = object->node;
    ListNode* current = object->list;
    while (current)
    {
        Node** slot = &current->node;
        ListNode* next = current->next;
        (*slot)->unknown148(node, kind, context);
        current = next;
    }
}
}   // namespace f4m_141c57bc0

// @f4 0x141c57c30
namespace f4m_141c57c30 {
uint64_t FUN_141c581b0(uint64_t, uint64_t);
uint64_t FUN_141bb0d80(uint64_t, uint64_t, uint32_t);

uint64_t FUN_141c57c30(uint64_t arg1, uint64_t arg2, uint32_t arg3)
{
    const uint32_t value181 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if (!((static_cast<uint8_t>((value181 >> 1)) & 1) == 0)) {
        *reinterpret_cast<uint32_t*>(arg2 + 0x10) = (value181 | (1u << 16));
    } else {
        FUN_141c581b0(arg1, arg2);
        FUN_141bb0d80(arg1, arg2, arg3);
    }
    const uint64_t value661 = *reinterpret_cast<const uint64_t*>(arg1 + 0x138);
    if (!(value661 == 0)) {
        const uint64_t value881 = *reinterpret_cast<const uint64_t*>(value661 + 0x30);
        if (!((value881 & 0x4000000000000000ULL) <= 0)) {
            *reinterpret_cast<uint32_t*>(arg2 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x10) | 0x200000);
        }
    }
    return value661;
}
}   // namespace f4m_141c57c30

// @f4 0x141c57cb0
namespace f4m_141c57cb0 {
// The particle system's selective downward update. When the update data's bit 1 is set, only its bit 16 is set;
// otherwise the system's transform is updated first when the object's flag bit 2 asks for it, then the geometry's
// own pass runs. Either way, a shader property with the effect-lighting flag sets the update data's bit 21.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class NiCamera;

// src: PDB 1.10.155 (type, member and method names)
class NiUpdateData
{
public:
    bool GetFlag(uint32_t bit) const
    {
        return ((Flags >> bit) & 1) != 0;
    }

    void SetFlag(uint32_t bit, bool value)
    {
        if (value) {
            Flags |= 1u << bit;
        } else {
            Flags &= ~(1u << bit);
        }
    }

    float fTime;            // 00
    uint8_t unknown004[0x4];
    NiCamera* pCamera;      // 08
    uint32_t Flags;         // 10
    uint32_t RenderObjects; // 14
    uint32_t FadeNodeDepth; // 18
};

// src: CommonLibF4 NiFlags.h
template <class Integral, class Owner>
class NiTFlags
{
public:
    bool TestBit(uint32_t bit) const
    {
        return ((flags >> bit) & 1) != 0;
    }

    Integral flags;  // 00
};

// src: RTTI (NiProperty)
class NiProperty
{
public:
    virtual ~NiProperty();
};

// src: RTTI (BSShaderProperty); the member and the flag's name from the PDB 1.10.155
class BSShaderProperty : public NiProperty
{
public:
    enum EShaderPropertyFlag
    {
        BSSP_FLAG_EFFECT_LIGHTING = 0x3E
    };

    uint8_t unknown008[0x28];
    uint64_t ulFlags;  // 30
};

// src: CommonLibF4 NiSmartPointer.h (NiPointer: one pointer)
template <class T>
class NiPointer
{
public:
    T* get() const
    {
        return _ptr;
    }

    T* _ptr;
};

// src: RTTI (NiAVObject), flags after CommonLibF4 NiAVObject.h
class NiAVObject
{
public:
    virtual ~NiAVObject();

    uint8_t unknown008[0x100];
    NiTFlags<uint64_t, NiAVObject> flags;  // 108
};

// src: RTTI (BSGeometry); the shader property in the second property slot (PDB 1.10.155: spProperties)
class BSGeometry : public NiAVObject
{
public:
    void FUN_141bb0df0(NiUpdateData& updateData, uint32_t updateFlags);  // BSGeometry::UpdateSelectedDownwardPass (src: PDB 1.10.155)

    uint8_t unknown110[0x20];
    NiPointer<NiProperty> spProperties[2];  // 130
};

// src: RTTI (NiParticles)
class NiParticles : public BSGeometry
{
};

// src: RTTI (NiParticleSystem)
class NiParticleSystem : public NiParticles
{
public:
    void FUN_141c581b0(NiUpdateData& updateData);  // NiParticleSystem::UpdateSystemTransform (src: PDB 1.10.155)

    void UpdateSelectedDownwardPass(NiUpdateData& updateData, uint32_t updateFlags);
};

// src: PDB 1.10.155 (function name; slot 49 of NiParticleSystem's vtable in the shared symbol map)
void NiParticleSystem::UpdateSelectedDownwardPass(NiUpdateData& updateData, uint32_t updateFlags)
{
    if (updateData.GetFlag(1)) {
        updateData.SetFlag(16, true);
    } else {
        if (flags.TestBit(2)) {
            FUN_141c581b0(updateData);
        }
        BSGeometry::FUN_141bb0df0(updateData, updateFlags);
    }
    BSShaderProperty* shaderProperty = static_cast<BSShaderProperty*>(spProperties[1].get());
    if (shaderProperty && (shaderProperty->ulFlags & (1ull << BSShaderProperty::BSSP_FLAG_EFFECT_LIGHTING)) > 0) {
        updateData.Flags |= 0x200000;
    }
}
}   // namespace f4m_141c57cb0

// @f4 0x141c57d40
namespace f4m_141c57d40 {
class NiCamera;

class NiUpdateData {
public:
    bool TestFlag(unsigned int uiBit) const { return ((Flags >> uiBit) & 1) != 0; }

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();

    bool TestFlag(unsigned int uiBit) const { return ((m_uFlags >> uiBit) & 1) != 0; }

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* m_pkParent;
    float m_kLocal[16];
    float m_kWorld[16];
    float m_kWorldBound[4];
    float m_kPreviousWorld[16];
    void* m_spCollisionObject;
    unsigned __int64 m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class BSShaderProperty {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    unsigned __int64 uiShaderFlags;
};

class BSGeometry : public NiAVObject {
public:
    virtual void UpdateRigidDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags);

    float kModelBound[4];
    void* pUnknown130;
    BSShaderProperty* spShaderProperty;
};

class NiParticles : public BSGeometry {
};

class NiParticleSystem : public NiParticles {
public:
    virtual void UpdateRigidDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags);

protected:
    void UpdateSystemTransform(NiUpdateData& UpdateData);
};

// src: PC_PDB_2019 0x141c57d40
void NiParticleSystem::UpdateRigidDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags)
{
    if (UpdateData.TestFlag(1)) {
        UpdateData.Flags |= 0x10000;
        return;
    }

    if (TestFlag(2))
        UpdateSystemTransform(UpdateData);

    BSGeometry::UpdateRigidDownwardPass(UpdateData, uFlags);

    BSShaderProperty* pProperty = spShaderProperty;
    if (pProperty && (pProperty->uiShaderFlags & 0x4000000000000000ULL) > 0)
        UpdateData.Flags |= 0x200000;
}
}   // namespace f4m_141c57d40

// @f4 0x141c57de0
namespace f4m_141c57de0 {
// Gamebryo scene graph object; only the flag word this function touches.
class NiParticleSystem
{
public:
    enum
    {
        SELECTIVE_UPDATE = 0x2,
        SELECTIVE_UPDATE_TRANSFORMS = 0x4,
        SELECTIVE_UPDATE_PROPERTY_CONTROLLER = 0x8,
        SELECTIVE_UPDATE_RIGID = 0x10
    };

    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid);

    void SetBit(bool bVal, unsigned long long uMask)
    {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }

    char m_pad[0x100];
    unsigned long long m_uFlags;  // +0x108
};

// src: Gamebryo NiAVObject virtual SetSelectiveUpdateFlags (NiParticleSystem override, RTTI slot 47).
// Particle systems always update selectively and are never rigid.
void NiParticleSystem::SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid)
{
    bSelectiveUpdate = true;
    bRigid = false;
    SetBit(bSelectiveUpdate, SELECTIVE_UPDATE);
    m_uFlags |= SELECTIVE_UPDATE_TRANSFORMS | SELECTIVE_UPDATE_PROPERTY_CONTROLLER;
    SetBit(bRigid, SELECTIVE_UPDATE_RIGID);
}
}   // namespace f4m_141c57de0

// @f4 0x141c57e40
namespace f4m_141c57e40 {
class NiParticleSystem;

void FUN_141c57e40(NiParticleSystem*)
{
}
}   // namespace f4m_141c57e40

// @f4 0x141c57e50
namespace f4m_141c57e50 {
class NiCloningProcess;

class NiObject
{
public:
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
    virtual void ProcessClone(NiCloningProcess& kCloning);
};

class NiPSysModifier : public NiObject
{
};

class BSGeometry : public NiObject
{
public:
    virtual void ProcessClone(NiCloningProcess& kCloning);
    char pad08[0x160 - 0x8];
    NiObject* pModelData;               // 0x160
    char pad168[0x8];
};

struct CloneEntry_141c57e50
{
    void* key;                          // 0x00
    NiObject* value;                    // 0x08
    CloneEntry_141c57e50* next;         // 0x10
};

class NiCloningProcess
{
public:
    char pad00[0xc];
    uint32_t capacity;                  // 0x0C
    char pad10[0x8];
    CloneEntry_141c57e50* sentinel;     // 0x18
    char pad20[0x8];
    CloneEntry_141c57e50* entries;      // 0x28
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);

static inline CloneEntry_141c57e50* Find_141c57e50(NiCloningProcess* map, CloneEntry_141c57e50* entries, uint32_t hash, void* key)
{
    CloneEntry_141c57e50* result = 0;
    if (entries)
    {
        CloneEntry_141c57e50* entry = &entries[hash & (map->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    return result;
}

static inline bool GetAt_141c57e50(NiCloningProcess* map, void* key, NiObject*& value)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    CloneEntry_141c57e50* entry = Find_141c57e50(map, map->entries, hash, key);
    if (!entry)
        return false;
    value = entry->value;
    return true;
}

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

typedef void* NiTListIterator;

template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;              // 0x00
    NiTListItem* m_pkPrev;              // 0x08
    T m_element;                        // 0x10
};

template <class T>
class NiTPointerList
{
public:
    NiTListIterator GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListIterator& kPos) const
    {
        T& element = ((NiTListItem<T>*)kPos)->m_element;
        kPos = ((NiTListItem<T>*)kPos)->m_pkNext;
        return element;
    }

    NiTListItem<T>* m_pkHead;           // 0x00
    NiTListItem<T>* m_pkTail;           // 0x08
    uint32_t m_uiCount;                 // 0x10
};

class NiParticleSystem : public BSGeometry
{
public:
    virtual void ProcessClone(NiCloningProcess& kCloning);

    NiTPointerList<NiPointer<NiPSysModifier> > m_kModifierList;   // 0x170
};

// src: PC_PDB_2019 0x141c57e50
void NiParticleSystem::ProcessClone(NiCloningProcess& kCloning)
{
    BSGeometry::ProcessClone(kCloning);
    NiObject* pkClone = 0;
    GetAt_141c57e50(&kCloning, this, pkClone);
    NiTListIterator kIter = m_kModifierList.GetHeadPos();
    while (kIter)
    {
        NiPSysModifier* pkModifier = m_kModifierList.GetNext(kIter);
        pkModifier->ProcessClone(kCloning);
    }
    pModelData->ProcessClone(kCloning);
}
}   // namespace f4m_141c57e50

// @f4 0x141c57f20
namespace f4m_141c57f20 {
extern uint8_t DAT_142e25b18[];
void FUN_141bb7200();

uint64_t * FUN_141c57f20(uint64_t *argument1)

{
  FUN_141bb7200();
  *argument1 = (uint64_t)DAT_142e25b18;
  *(uint32_t *)(argument1 + 0x30) = 0;
  argument1[0x2e] = 0;
  argument1[0x2f] = 0;
  *(uint16_t *)((int64_t)argument1 + 0x19c) = 0;
  *(uint32_t *)(argument1 + 0x31) = 0x3f800000;
  *(uint32_t *)((int64_t)argument1 + 0x18c) = 0x3f800000;
  *(uint32_t *)(argument1 + 0x32) = 0x3f800000;
  *(uint32_t *)((int64_t)argument1 + 0x194) = 0x3f800000;
  *(uint32_t *)(argument1 + 0x33) = 0xff7fffff;
  *(uint8_t *)((int64_t)argument1 + 0x19e) = 1;
  return argument1;
}
}   // namespace f4m_141c57f20
