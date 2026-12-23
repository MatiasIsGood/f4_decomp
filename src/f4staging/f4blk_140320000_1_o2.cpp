// src/f4staging/f4blk_140320000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140321510
namespace f4m_140321510 {
struct SceneNode;
struct FixedString
{
    const char* text;
};

struct SceneOwner
{
    virtual ~SceneOwner();
    virtual void Update();
    virtual void Attach();
    virtual void Detach();
    virtual SceneNode* GetRoot();

    SceneNode* FUN_140321510();
};

struct FindNode
{
    SceneNode*& found;
    const FixedString& name;
    SceneOwner*& owner;
};

extern FixedString DAT_1458d4f38;
extern FixedString DAT_1458d4f30;

void FUN_140322b20(SceneOwner* owner, const FindNode& visitor);

inline SceneNode* FindNamedNode(SceneOwner* owner, const FixedString& name)
{
    SceneNode* found = 0;
    FindNode visitor = { found, name, owner };
    FUN_140322b20(owner, visitor);
    return found;
}

SceneNode* SceneOwner::FUN_140321510()
{
    SceneNode* found = FindNamedNode(this, DAT_1458d4f38);
    if (!found)
        found = FindNamedNode(this, DAT_1458d4f30);
    if (!found)
        return GetRoot();
    return found;
}
}   // namespace f4m_140321510

// @f4 0x1403215c0
namespace f4m_1403215c0 {
struct NiRTTI;
struct NiNode;
struct Geometry;

struct NiObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual void* AsObjectGroup();
    virtual NiNode* AsNode();
    virtual void* AsSwitchNode();
    virtual void* AsFadeNode();
    virtual void* AsMultiBoundNode();
    virtual Geometry* AsGeometry();
};

struct Color
{
    float red;
    float green;
    float blue;
};

struct ShaderProperty : NiObject
{
    uint8_t propertyState[0xb0];
    Color* color;
};

struct NiAVObject : NiObject
{
    uint8_t sceneObjectState[0x120];
};

struct NiNode : NiAVObject
{
    struct ChildPointer
    {
        NiAVObject* object;
        NiAVObject* Get() const { return object; }
    };

    ChildPointer* children;
    uint16_t childCapacity;
    uint16_t childLimit;
    uint16_t childCount;
    uint16_t growthIncrement;
};

struct Geometry : NiAVObject
{
    void* vertexData;
    void* effectProperty;
    ShaderProperty* shaderProperty;
};

extern NiRTTI DAT_146721908;
extern Color DAT_145c0a048;

void FUN_1403215c0(NiNode* node)
{
    for (uint32_t index = 0; index < node->childLimit; ++index)
    {
        NiAVObject* child = node->children[index].Get();
        if (child)
        {
            if (child->AsNode())
            {
                FUN_1403215c0(static_cast<NiNode*>(child));
            }
            else if (child->AsGeometry())
            {
                ShaderProperty* property = static_cast<Geometry*>(child)->shaderProperty;
                if (property && property->GetRTTI() == &DAT_146721908)
                {
                    *property->color = DAT_145c0a048;
                }
            }
        }
    }
}
}   // namespace f4m_1403215c0

// @f4 0x140321690
namespace f4m_140321690 {
// Does nothing (an empty override or callback).
void FUN_140321690()
{
}
}   // namespace f4m_140321690

// @f4 0x1403216a0
namespace f4m_1403216a0 {
void FUN_1403216b0();

void FUN_1403216a0(void)
{
    FUN_1403216b0();
    return;
}
}   // namespace f4m_1403216a0

// @f4 0x140321b70
namespace f4m_140321b70 {
struct Actor;
struct Target;
struct Context;

void FUN_140142c10(Actor* actor, Target* target);

struct CombatController {
    bool FUN_140321b70(Actor* actor, Target* target, Context* context, uint32_t flags);
    bool FUN_140325660(Actor* actor, Target* target, Context* context, uint32_t flags);

    uint8_t unk000[0x154];
    bool IsEnabled() const { return (flags >> 1) & 1; }

    uint32_t flags;
};

// Prepares the target and evaluates it when enabled.
bool CombatController::FUN_140321b70(Actor* actor, Target* target, Context* context, uint32_t flags) {
    FUN_140142c10(actor, target);
    if (!IsEnabled()) {
        return false;
    }
    return FUN_140325660(actor, target, context, flags);
}
}   // namespace f4m_140321b70

// @f4 0x140321d50
namespace f4m_140321d50 {
struct Object;

struct Membere0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xe0];
	Membere0_Object ke0;
};

void FUN_140152a00();
void FUN_140169cc0(void*, unsigned __int64);

void FUN_140321d50(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140152a00();
	FUN_140169cc0(&apThis->ke0, auiArg1);
}
}   // namespace f4m_140321d50

// @f4 0x140321d90
namespace f4m_140321d90 {
struct Object;

struct Membere0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xe0];
	Membere0_Object ke0;
};

void FUN_140152a90();
void FUN_140169d20(void*, unsigned __int64);

void FUN_140321d90(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140152a90();
	FUN_140169d20(&apThis->ke0, auiArg1);
}
}   // namespace f4m_140321d90

// @f4 0x140321dd0
namespace f4m_140321dd0 {
extern void* DAT_1458e37c0;

void* FUN_140321dd0()
{
    return DAT_1458e37c0;
}
}   // namespace f4m_140321dd0

// @f4 0x140321de0
namespace f4m_140321de0 {
// Does nothing (an empty override or callback).
void FUN_140321de0()
{
}
}   // namespace f4m_140321de0

// @f4 0x140321df0
namespace f4m_140321df0 {
float FUN_140321df0()
{
    return 1e+02f;
}
}   // namespace f4m_140321df0

// @f4 0x140321e00
namespace f4m_140321e00 {
// Does nothing (an empty override or callback).
void FUN_140321e00()
{
}
}   // namespace f4m_140321e00
