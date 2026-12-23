// src/f4staging/f4blk_142810000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14281cb70
namespace f4m_14281cb70 {
struct PreviewObject;
struct PreviewManager;
struct PreviewWindow;

struct PreviewDispatch {
    void (*otherMethods[40])();
    void (*setObject)(PreviewWindow*, PreviewObject*);
    void (*windowMethods[5])();
    void (*refresh)(PreviewWindow*);
};

struct PreviewWindow {
    const PreviewDispatch* dispatch;
};

extern PreviewManager DAT_146541ef0;
extern PreviewObject* DAT_146721ae0;

void FUN_141d215c0(PreviewManager*, PreviewObject*, bool, float, float);
void FUN_1427d7000(PreviewWindow*);

void FUN_14281cb70(PreviewObject* object, PreviewWindow* window, bool update)
{
    if (object) {
        FUN_141d215c0(&DAT_146541ef0, object, update, 0.0f, 1.0f);
        DAT_146721ae0 = object;
        FUN_1427d7000(window);
        window->dispatch->setObject(window, object);
        window->dispatch->refresh(window);
    }
}
}   // namespace f4m_14281cb70

// @f4 0x14281cc10
namespace f4m_14281cc10 {
struct Message_14281cc10 {
    uint32_t id;
    bool flag;
};
void* FUN_1428235d0(void* object, Message_14281cc10* message);

// Sends message 26 with the flag.
void* FUN_14281cc10(void* object, bool flag)
{
    Message_14281cc10 message;
    message.id = 26;
    message.flag = flag;
    return FUN_1428235d0(object, &message);
}
}   // namespace f4m_14281cc10

// @f4 0x14281cc40
namespace f4m_14281cc40 {
void FUN_142823770(void* object, void** value);

// Asks FUN_142823770 for a pointer, starting from null.
void* FUN_14281cc40(void* object)
{
    void* value = 0;
    FUN_142823770(object, &value);
    return value;
}
}   // namespace f4m_14281cc40

// @f4 0x14281cc70
namespace f4m_14281cc70 {
extern "C" float DAT_142c48d60;
extern "C" float DAT_142c75d78;
extern "C" void* DAT_142822860;
extern "C" void FUN_1428236a0(void* self, void* param);

struct FUN_14281cc70_Struct {
    void* unk00;
    uint32_t unk08;
    uint8_t unk0c;
};

extern "C" void FUN_14281cc70(void* self, float value)
{
    FUN_14281cc70_Struct local;
    local.unk00 = &DAT_142822860;
    local.unk08 = static_cast<uint32_t>(static_cast<int64_t>((DAT_142c48d60 - value) * DAT_142c75d78));
    local.unk0c = 1;
    FUN_1428236a0(self, &local);
}
}   // namespace f4m_14281cc70

// @f4 0x14281ccc0
namespace f4m_14281ccc0 {
uint64_t FUN_1428236a0(uint64_t, uint64_t);

extern unsigned char DAT_142822830[];

uint64_t FUN_14281ccc0(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint8_t value3;
    };
    LocalHelperState1 localState1;
    localState1.value3 = 0;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142822830);
    localState1.value2 = static_cast<uint32_t>(static_cast<uint16_t>(arg2));
    const uint64_t callResult1 = FUN_1428236a0(arg1, reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace f4m_14281ccc0

// @f4 0x14281cd00
namespace f4m_14281cd00 {
struct FUN_14281cd00_Object;
void FUN_142823a80(FUN_14281cd00_Object* object, int16_t* value);

// Reasoned: reads a 16-bit value (0xffff when not provided).
struct FUN_14281cd00_Object
{
    uint16_t FUN_14281cd00();
};

uint16_t FUN_14281cd00_Object::FUN_14281cd00()
{
    int16_t value = -1;
    FUN_142823a80(this, &value);
    return value;
}
}   // namespace f4m_14281cd00

// @f4 0x14281cd30
namespace f4m_14281cd30 {
class NiAVObject;
class BSFadeNode;

// Vtable of the local visitor class SetTexturesCanDegrade builds (derived from BSShaderProperty::ForEachVisitor).
extern const void* DAT_143095770[];

class BSShaderProperty {
public:
    class ForEachVisitor;
};

// Image of the stack visitor: vtable plus the flag it applies to every texture.
struct CanDegradeVisitor {
    const void* const* vtable;
    bool canDegrade;
};

struct ShaderPropertyStandIn {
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
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void ForEachTexture(CanDegradeVisitor& visitor);
};

class BSGeometry {
public:
    uint8_t unk000[0x138];
    ShaderPropertyStandIn* shaderProperty; // +0x138
};

struct GeometryEntry {
    void* unk00;
    void* unk08;
    BSGeometry* geometry; // +0x10
    void* unk18;
};

struct GeometryArray {
    GeometryEntry* data; // +0x00
    uint32_t capacity;   // +0x08
    uint32_t pad0C;
    uint32_t size;       // +0x10

    GeometryEntry* begin()
    {
        GeometryEntry* first = 0;
        if (size) first = data;
        return first;
    }
    GeometryEntry* end()
    {
        GeometryEntry* last = 0;
        if (size) last = data + size;
        return last;
    }
};

class BSFadeNode {
public:
    uint8_t unk000[0x168];
    GeometryArray geometries; // +0x168
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual void* IsNode() const;
    virtual void* IsNode();
    virtual void* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
};

// Closure handed to the scene-graph walk: captures the visitor by reference.
struct CanDegradeClosure {
    CanDegradeVisitor* visitor;
};

int FUN_1428239c0(NiAVObject* root, CanDegradeClosure& closure);

class BSShaderUtil {
public:
    static void SetTexturesCanDegrade(NiAVObject* apRoot, bool aCanDegrade);
};

// Marks every texture under apRoot as allowed (or not) to drop mip levels.
void BSShaderUtil::SetTexturesCanDegrade(NiAVObject* apRoot, bool aCanDegrade)
// src: PC_PDB_2019 0x14281cd30
{
    CanDegradeVisitor visitor;
    visitor.canDegrade = aCanDegrade;
    visitor.vtable = DAT_143095770;
    BSFadeNode* fadeNode = apRoot->IsFadeNode();
    if (fadeNode) {
        for (GeometryEntry& entry : fadeNode->geometries) {
            ShaderPropertyStandIn* property = entry.geometry->shaderProperty;
            if (property) property->ForEachTexture(visitor);
        }
    } else {
        CanDegradeClosure closure = { &visitor };
        FUN_1428239c0(apRoot, closure);
    }
}
}   // namespace f4m_14281cd30
