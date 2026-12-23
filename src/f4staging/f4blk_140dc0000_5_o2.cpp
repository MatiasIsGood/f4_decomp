// src/f4staging/f4blk_140dc0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "AIProcess.h"
#include "Actor.h"
#include "hkPlanarPrelude.h"
#include <DirectXMath.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140dc55c0
namespace f4m_140dc55c0 {
class Actor;

class AIProcess
{
public:
    enum FADE_STATE
    {
        FADE_STATE_NORMAL = 2
    };

    FADE_STATE GetFadeState() const;
    void ForceFadeToNormal(Actor* apActor);

    uint8_t unk000[0xDF];
    uint8_t cProcessLevel;
};

extern bool HasOptionalByteAt10Offset57F(const uint8_t* const* apValue);

class Actor
{
protected:
    void CancelTeleportPathFadeOut();

public:
    int GetProcessLevel() const
    {
        return pCurrentProcess ? pCurrentProcess->cProcessLevel : -1;
    }

    uint64_t unk000[0x60];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140dc55c0
void Actor::CancelTeleportPathFadeOut()
{
    if (GetProcessLevel() == 0 &&
        pCurrentProcess->GetFadeState() == AIProcess::FADE_STATE_NORMAL &&
        HasOptionalByteAt10Offset57F((const uint8_t* const*)pCurrentProcess))
    {
        pCurrentProcess->ForceFadeToNormal(this);
    }
}
}   // namespace f4m_140dc55c0

// @f4 0x140dc5780
namespace f4m_140dc5780 {
// src: PDB 1.10.155
class NiPoint4
{
public:
    void SetXMVector(DirectX::FXMVECTOR vector) { _mm_store_ps(m_pt, vector); }

    float m_pt[4];
};

// src: PC_PDB_2019 layout and PDB 1.10.155 matrix entries
class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 layout and PDB 1.10.155 translation accessors
class NiTransform
{
public:
    __m128 QTranslateScale() const { return _mm_load_ps(&m_Translate.x); }
    void SetTranslateScale(DirectX::FXMVECTOR vector) { _mm_store_ps(&m_Translate.x, vector); }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PDB 1.10.155 position and transform accessors
class bhkCharacterController
{
public:
    virtual ~bhkCharacterController();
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
    virtual void GetPositionImpl(hkVector4f& arPos, bool abApplyCenterOffset) const;
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void GetTransformImpl(hkTransformf& arTransform) const;
};

bhkCharacterController* FUN_140e72d50(AIProcess* process);
float FUN_1403f8540(const TESObjectREFR* reference);
void FUN_1404088a0(const TESObjectREFR* reference, NiTransform& arOutTransform);

// src: PC_PDB_2019 g_XMMask3 and PDB 1.10.155 vHk2BSScaleSC
extern const __m128 DAT_142c49380;
extern __m128 DAT_145ac67c0;

// src: PC_PDB_2019 0x140dc5780
void FUN_140dc5780(const Actor* actor, NiTransform& arOutTransform)
{
    AIProcess* process = actor->pCurrentProcess;
    bhkCharacterController* controller;
    if (process && (controller = FUN_140e72d50(process)))
    {
        hkTransformf hkworldFromModel;
        controller->GetTransformImpl(hkworldFromModel);
        hkVector4f pos;
        controller->GetPositionImpl(pos, true);
        hkworldFromModel.setTranslation(pos);

        using namespace DirectX;
        const hkRotationf& rotation = hkworldFromModel.getRotation();
        // Q14: The first column uses the mask as the first operand.
        arOutTransform.m_Rotate.m_pEntry[0].SetXMVector(_mm_and_ps(DAT_142c49380, rotation.getColumn<0>().getQuad()));
        arOutTransform.m_Rotate.m_pEntry[1].SetXMVector(XMVectorAndInt(rotation.getColumn<1>().getQuad(), g_XMMask3));
        arOutTransform.m_Rotate.m_pEntry[2].SetXMVector(XMVectorAndInt(rotation.getColumn<2>().getQuad(), g_XMMask3));
        arOutTransform.SetTranslateScale(XMVectorOrInt(
            XMVectorAndInt(arOutTransform.QTranslateScale(), g_XMMaskW),
            XMVectorMultiply(DAT_145ac67c0, hkworldFromModel.getTranslation().getQuad())));
        arOutTransform.m_fScale = FUN_1403f8540(actor);
        return;
    }

    FUN_1404088a0(actor, arOutTransform);
}
}   // namespace f4m_140dc5780

// @f4 0x140dc58c0
namespace f4m_140dc58c0 {
struct Node_140dc58c0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_140dc58c0* a_node, Node_140dc58c0* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_140dc58c0
{
    Node_140dc58c0* node;
};

uint32_t FUN_140dc58c0(NodeRef_140dc58c0* a_this, Node_140dc58c0* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_140dc58c0

// @f4 0x140dc5930
namespace f4m_140dc5930 {
struct Node_140dc5930
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_140dc5930* a_node, Node_140dc5930* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_140dc5930
{
    Node_140dc5930* node;
};

uint32_t FUN_140dc5930(NodeRef_140dc5930* a_this, Node_140dc5930* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_140dc5930

// @f4 0x140dc59a0
namespace f4m_140dc59a0 {
struct FilterValue
{
    uint16_t id;
    uint8_t type;
    uint8_t flags;
};
struct FilterContext
{
    const FilterValue* value;
};
typedef uint8_t (*FilterPredicate)(const FilterValue* rule, const FilterValue* value);
extern FilterPredicate** DAT_145a5cf50;

uint32_t FUN_140dc59a0(const FilterContext* context, const FilterValue* rule)
{
    if (rule->flags & 0x80)
    {
        const FilterValue* value = context->value;
        uint8_t matches = DAT_145a5cf50[rule->type][value->type](rule, value);
        uint8_t expected = rule->flags & 1;
        if (matches != expected)
            return 0;
    }
    return 1;
}
}   // namespace f4m_140dc59a0

// @f4 0x140dc5a10
namespace f4m_140dc5a10 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140dc5a10(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140dc5a10

// @f4 0x140dc5a40
namespace f4m_140dc5a40 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140dc5a40(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140dc5a40

// @f4 0x140dc5a90
namespace f4m_140dc5a90 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_140dc5a90: notify the optional object, then report success.
int FUN_140dc5a90(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140dc5a90

// @f4 0x140dc5ac0
namespace f4m_140dc5ac0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_140dc5ac0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140dc5ac0

// @f4 0x140dc5c10
namespace f4m_140dc5c10 {
// src: PC_PDB_2019 0x140dc5c10 (declaration types; members are read and written at byte offsets)

float FUN_140e015c0(uint8_t*);

struct Acc58_uint64_t_140dc5c10 {
    uint8_t pad[0x58];
    uint64_t f;
    uint64_t Get() const { return f; }
};

float FUN_140dc5c10(uint8_t* a0)
{
    uint64_t v0;
        v0 = (*(uint64_t*)(a0 + 0x300) != (uint64_t)0) ? ((const Acc58_uint64_t_140dc5c10*)(*(uint64_t*)(a0 + 0x300)))->Get() : (uint64_t)0;
    if ((v0 != (uint64_t)0)) {
        if (((uint8_t)((uint8_t)(~(uint8_t)(*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x2c) >> (uint8_t)0x3)) & (uint8_t)0x1) == (uint8_t)0x0)) {
            return *(float*)((uint8_t*)(uint8_t*)v0 + 0x10);
        } else {
            return FUN_140e015c0(a0);
        }
    } else {
        return FUN_140e015c0(a0);
    }
}
}   // namespace f4m_140dc5c10

// @f4 0x140dc5c50
namespace f4m_140dc5c50 {
// src: PC_PDB_2019 0x140dc5c50 (declaration types; members are read and written at byte offsets)

float FUN_140db0da0(uint8_t*);

struct Acc58_uint64_t_140dc5c50 {
    uint8_t pad[0x58];
    uint64_t f;
    uint64_t Get() const { return f; }
};

float FUN_140dc5c50(uint8_t* a0)
{
    uint64_t v0;
        v0 = (*(uint64_t*)(a0 + 0x300) != (uint64_t)0) ? ((const Acc58_uint64_t_140dc5c50*)(*(uint64_t*)(a0 + 0x300)))->Get() : (uint64_t)0;
    if ((v0 != (uint64_t)0)) {
        if (((uint8_t)((uint8_t)(~(uint8_t)(*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x2c) >> (uint8_t)0x9)) & (uint8_t)0x1) == (uint8_t)0x0)) {
            return *(float*)((uint8_t*)(uint8_t*)v0 + 0x14);
        } else {
            return FUN_140db0da0(a0);
        }
    } else {
        return FUN_140db0da0(a0);
    }
}
}   // namespace f4m_140dc5c50

// @f4 0x140dc5c90
namespace f4m_140dc5c90 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class CachedValues
{
public:
    bool Value(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x28) >> bit) & 1) != 0; }
    bool IsDirty(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x2c) >> bit) & 1) == 0; }
};

class AIProcess
{
public:
    const CachedValues* Cache() const { return FieldAt<CachedValues*>(this, 0x58); }
};

class Actor
{
public:
    bool IsNPC_140dc5c90();
};

// src: PC_PDB_2019 0x140dc5c90
bool Actor::IsNPC_140dc5c90()
{
    const AIProcess* process = FieldAt<AIProcess*>(this, 0x300);
    const CachedValues* cache = process ? process->Cache() : 0;
    bool result = false;
    if (!cache || cache->IsDirty(25)) {
        typedef bool (*ConditionQuery)(const Actor*);
        const ConditionQuery* vtable = FieldAt<const ConditionQuery*>(this, 0);
        const unsigned calculateOwnerIsNPC = 0x8f8 / sizeof(ConditionQuery);
        result = vtable[calculateOwnerIsNPC](this);
    } else {
        result = cache->Value(1);
    }
    return result;
}
}   // namespace f4m_140dc5c90

// @f4 0x140dc5cd0
namespace f4m_140dc5cd0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class CachedValues
{
public:
    bool Value(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x28) >> bit) & 1) != 0; }
    bool IsDirty(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x2c) >> bit) & 1) == 0; }
};

class AIProcess
{
public:
    const CachedValues* Cache() const { return FieldAt<CachedValues*>(this, 0x58); }
};

class Actor
{
public:
    bool IsUndead_140dc5cd0();
};

// src: PC_PDB_2019 0x140dc5cd0
bool Actor::IsUndead_140dc5cd0()
{
    const AIProcess* process = FieldAt<AIProcess*>(this, 0x300);
    const CachedValues* cache = process ? process->Cache() : 0;
    bool result = false;
    if (!cache || cache->IsDirty(26)) {
        typedef bool (*ConditionQuery)(const Actor*);
        const ConditionQuery* vtable = FieldAt<const ConditionQuery*>(this, 0);
        const unsigned calculateCachedOwnerIsUndead = 0x8f0 / sizeof(ConditionQuery);
        result = vtable[calculateCachedOwnerIsUndead](this);
    } else {
        result = cache->Value(2);
    }
    return result;
}
}   // namespace f4m_140dc5cd0

// @f4 0x140dc5d10
namespace f4m_140dc5d10 {
template <class T> struct NiPointer
{
	operator T*() const { return m_pObject; }
	T* m_pObject;
};

struct Object;
struct Type1_300;
struct Type2_58;

struct Object
{
	char pad00[0x300];
	Type1_300* p300;
};

struct Type1_300
{
	char pad00[0x58];
	NiPointer<Type2_58> p58;
};

struct Type2_58
{
	float f0;
	char pad04[0x28];
	unsigned int u2c;
};



void FUN_140dc5d10(Object* apThis, float afArg1)
{
	Type1_300* v0 = (Type1_300*)apThis->p300;
	Type2_58* v1 = v0 ? (Type2_58*)v0->p58 : 0;
	if (v1)
	{
	v1->u2c = v1->u2c | 1;
	v1->f0 = afArg1;
	}
}
}   // namespace f4m_140dc5d10

// @f4 0x140dc5d40
namespace f4m_140dc5d40 {
template <class T> struct NiPointer
{
	operator T*() const { return m_pObject; }
	T* m_pObject;
};

struct Object;
struct Type1_300;
struct Type2_58;

struct Object
{
	char pad00[0x300];
	Type1_300* p300;
};

struct Type1_300
{
	char pad00[0x58];
	NiPointer<Type2_58> p58;
};

struct Type2_58
{
	char pad00[0x4];
	float f4;
	char pad08[0x24];
	unsigned int u2c;
};



void FUN_140dc5d40(Object* apThis, float afArg1)
{
	Type1_300* v0 = (Type1_300*)apThis->p300;
	Type2_58* v1 = v0 ? (Type2_58*)v0->p58 : 0;
	if (v1)
	{
	v1->u2c = v1->u2c | 2;
	v1->f4 = afArg1;
	}
}
}   // namespace f4m_140dc5d40

// @f4 0x140dc5d70
namespace f4m_140dc5d70 {
template <class T> struct NiPointer
{
	operator T*() const { return m_pObject; }
	T* m_pObject;
};

struct Object;
struct Type1_300;
struct Type2_58;

struct Object
{
	char pad00[0x300];
	Type1_300* p300;
};

struct Type1_300
{
	char pad00[0x58];
	NiPointer<Type2_58> p58;
};

struct Type2_58
{
	char pad00[0x8];
	float f8;
	char pad0c[0x20];
	unsigned int u2c;
};



void FUN_140dc5d70(Object* apThis, float afArg1)
{
	Type1_300* v0 = (Type1_300*)apThis->p300;
	Type2_58* v1 = v0 ? (Type2_58*)v0->p58 : 0;
	if (v1)
	{
	v1->u2c = v1->u2c | 4;
	v1->f8 = afArg1;
	}
}
}   // namespace f4m_140dc5d70

// @f4 0x140dc5da0
namespace f4m_140dc5da0 {
template <class T> struct NiPointer
{
	operator T*() const { return m_pObject; }
	T* m_pObject;
};

struct Object;
struct Type1_300;
struct Type2_58;

struct Object
{
	char pad00[0x300];
	Type1_300* p300;
};

struct Type1_300
{
	char pad00[0x58];
	NiPointer<Type2_58> p58;
};

struct Type2_58
{
	char pad00[0xc];
	float fc;
	char pad10[0x1c];
	unsigned int u2c;
};



void FUN_140dc5da0(Object* apThis, float afArg1)
{
	Type1_300* v0 = (Type1_300*)apThis->p300;
	Type2_58* v1 = v0 ? (Type2_58*)v0->p58 : 0;
	if (v1)
	{
	v1->u2c = v1->u2c | 0x8000;
	v1->fc = afArg1;
	}
}
}   // namespace f4m_140dc5da0

// @f4 0x140dc5dd0
namespace f4m_140dc5dd0 {
template <class T> struct NiPointer
{
	operator T*() const { return m_pObject; }
	T* m_pObject;
};

struct Object;
struct Type1_300;
struct Type2_58;

struct Object
{
	char pad00[0x300];
	Type1_300* p300;
};

struct Type1_300
{
	char pad00[0x58];
	NiPointer<Type2_58> p58;
};

struct Type2_58
{
	char pad00[0x14];
	float f14;
	char pad18[0x14];
	unsigned int u2c;
};



void FUN_140dc5dd0(Object* apThis, float afArg1)
{
	Type1_300* v0 = (Type1_300*)apThis->p300;
	Type2_58* v1 = v0 ? (Type2_58*)v0->p58 : 0;
	if (v1)
	{
	v1->u2c = v1->u2c | 0x200;
	v1->f14 = afArg1;
	}
}
}   // namespace f4m_140dc5dd0

// @f4 0x140dc5e00
namespace f4m_140dc5e00 {
struct CachedValues
{
    uint8_t pad0[0x28];
    uint32_t flags1; // +0x28
    uint32_t flags2; // +0x2c
};

struct AIProcess
{
    uint8_t pad0[0x58];
    CachedValues* pCachedValues; // +0x58

    CachedValues* QCachedValues() const; // src: PDB 1.10.155
};

inline CachedValues* AIProcess::QCachedValues() const
{
    return pCachedValues;
}

struct Actor
{
    uint8_t pad0[0x300];
    AIProcess* pCurrentProcess; // +0x300
};

void FUN_140dc5e00(const Actor* apThis, bool abVal)
{
    CachedValues* values = apThis->pCurrentProcess ? apThis->pCurrentProcess->QCachedValues() : NULL;
    if (values != 0)
    {
        if (abVal)
        {
            values->flags1 |= 2;
            values->flags2 |= 0x2000000;
        }
        else
        {
            values->flags1 &= 0xfffffffd;
            values->flags2 |= 0x2000000;
        }
    }
}
}   // namespace f4m_140dc5e00

// @f4 0x140dc5e40
namespace f4m_140dc5e40 {
// src: PC_PDB_2019 0x140dc5e40 (declaration types; members are read and written at byte offsets)

struct Acc58_uint64_t_140dc5e40 {
    uint8_t pad[0x58];
    uint64_t f;
    uint64_t Get() const { return f; }
};

void FUN_140dc5e40(uint8_t* a0, uint8_t a1)
{
    uint64_t v0;
        v0 = (*(uint64_t*)(a0 + 0x300) != (uint64_t)0) ? ((const Acc58_uint64_t_140dc5e40*)(*(uint64_t*)(a0 + 0x300)))->Get() : (uint64_t)0;
    if ((v0 != (uint64_t)0)) {
        if ((a1 != (uint8_t)0x0)) {
            *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x28) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x28) | 4);
            *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x2c) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x2c) | 0x4000000);
            return;
        } else {
            *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x28) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x28) & 0xfffffffbu);
            *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x2c) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x2c) | 0x4000000);
            return;
        }
    } else {
        return;
    }
}
}   // namespace f4m_140dc5e40

// @f4 0x140dc5e80
namespace f4m_140dc5e80 {
namespace hknpCharacterState
{
enum hknpCharacterStateType : __int32
{
    HK_CHARACTER_ON_GROUND = 0x0,
    HK_CHARACTER_JUMPING = 0x1,
    HK_CHARACTER_IN_AIR = 0x2,
    HK_CHARACTER_CLIMBING = 0x3,
    HK_CHARACTER_FLYING = 0x4,
    HK_CHARACTER_USER_STATE_0 = 0x5,
    HK_CHARACTER_USER_STATE_1 = 0x6
};
}

struct ActorState
{
    void* pVFTable;              // 0x000
    unsigned int nMoveMode : 14; // 0x008
    unsigned int nFlyState : 3;
};

// src: PDB 1.10.155
struct RACE_DATA
{
    unsigned char pad000[0x1D8];
    unsigned int uiFlags2; // 0x1D8
};

struct TESRace
{
    RACE_DATA Data;
};

// src: PDB 1.10.155
struct Actor
{
    unsigned char pad000[0x128]; // TESObjectREFR, MagicTarget
    ActorState ActorState;       // 0x128
    unsigned char pad138[0x418 - 0x138];
    TESRace* pRace; // 0x418
};

bool FUN_140e23070(const ActorState* pState, unsigned short usMoveModeMask);
bool FUN_1409cc980(const Actor& arActorC);

namespace
{
// src: PC_PDB_2019 0x140dc5e80
hknpCharacterState::hknpCharacterStateType GetCCWantState(const Actor& arActorC)
{
    const ActorState* pState = &arActorC.ActorState;
    unsigned int uiWantState = 0;

    if (FUN_140e23070(pState, 0x400) && !FUN_1409cc980(arActorC))
        return hknpCharacterState::HK_CHARACTER_USER_STATE_0;

    TESRace* pRace = arActorC.pRace;
    if (pRace != nullptr && ((unsigned char)(pRace->Data.uiFlags2 >> 2) & 1) != 0)
        return hknpCharacterState::HK_CHARACTER_USER_STATE_1;

    if (pState->nFlyState != 0 && pState->nFlyState != 5)
        uiWantState = hknpCharacterState::HK_CHARACTER_FLYING;

    return static_cast<hknpCharacterState::hknpCharacterStateType>(uiWantState);
}
}
}   // namespace f4m_140dc5e80

// @f4 0x140dc5f30
namespace f4m_140dc5f30 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140dc5f30 {
public:
    BSTEventSource_140dc5f30() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_145ac6868;
extern BSTEventSource_140dc5f30 DAT_145ac6810;
void FUN_142bdd800();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140dc5f30* GetEventSource_140dc5f30()
{
    if (!(DAT_145ac6868 & 1)) {
        DAT_145ac6868 |= 1;
        DAT_145ac6810.BSTEventSource_140dc5f30::BSTEventSource_140dc5f30();
        FUN_142936bcc(FUN_142bdd800);
    }
    return &DAT_145ac6810;
}
}   // namespace f4m_140dc5f30

// @f4 0x140dc5fd0
namespace f4m_140dc5fd0 {
char* FUN_140dc5f30();
void FUN_140dec880(char*, void*);
extern char* DAT_1459d6fd0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140dc5fd0(char* arg0, char* arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    if (arg1 != 0) {
        char* value1 = DAT_1459d6fd0;
        if (arg1 == value1) {
            out1.f0 = arg0;
            out1.f8 = arg1;
            char* result2 = FUN_140dc5f30();
            FUN_140dec880(result2, &out1);
        }
    }
}
}   // namespace f4m_140dc5fd0
