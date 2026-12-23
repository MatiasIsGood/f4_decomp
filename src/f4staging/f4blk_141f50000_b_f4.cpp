// src/f4staging/f4blk_141f50000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141f5b370
namespace f4m_141f5b370 {
class hkbVariableBindingSet;
class hkbNodeInternalStateInfo;

// src: reasoned name (Havok behavior node type id 0x7e passed to hkbNode::hkbNode)
enum hkbNodeType
{
    HKB_NODE_TYPE_BS_ALIGN_BONE_MODIFIER = 0x7e
};

// Havok behavior base classes (layouts only; hkbModifier is 0x58 bytes in the PDB).
class hkbBindable : public hkReferencedObject
{
public:
    virtual ~hkbBindable();

    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    hkbNode(hkbNodeType nodeType);
    virtual ~hkbNode();

    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkInt8 m_type;
    hkbNodeInternalStateInfo* m_nodeInfo;
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType nodeType)
        : hkbNode(nodeType)
        , m_enable(true)
    {
    }

    hkBool m_enable;
};

// src: PC_PDB_2019 class layout (BSAlignBoneModifier, 0xe0 bytes)
class BSAlignBoneModifier : public hkbModifier
{
public:
    // src: reasoned name (enumerator values not in the PDB facts)
    enum CONTEXT
    {
        CONTEXT_0 = 0
    };

    BSAlignBoneModifier();

    hkEnum<CONTEXT, signed char> m_context;     // 0x58
    short m_boneIndex;                          // 0x5a
    hkStringPtr m_targetName;                   // 0x60
    hkBool m_rotation;                          // 0x68
    hkBool m_translation;                       // 0x69
    hkBool m_mirrored;                          // 0x6a
    short m_weaponBoneIndex;                    // 0x6c
    short m_weaponMirroredBoneIndex;            // 0x6e
    hkBool m_debugVisuals;                      // 0x70
    hkBool m_debugMode;                         // 0x71
    hkVector4f m_debugTargetLocation;           // 0x80
    hkQuaternionf m_debugTargetRotation;        // 0x90
    hkBool m_hasTarget;                         // 0xa0
    hkQsTransformf m_targetMS;                  // 0xb0
};

// src: PC_PDB_2019 0x141f5b370
BSAlignBoneModifier::BSAlignBoneModifier()
    : hkbModifier(HKB_NODE_TYPE_BS_ALIGN_BONE_MODIFIER)
    , m_context(CONTEXT_0)
    , m_boneIndex(-1)
    , m_rotation(true)
    , m_translation(true)
    , m_mirrored(false)
    , m_weaponBoneIndex(-1)
    , m_weaponMirroredBoneIndex(-1)
    , m_debugVisuals(false)
    , m_debugMode(false)
{
    // Q14: setAll(0.0f) rather than setZero() (setZero swaps xmm0/xmm1 with the identity loads)
    m_debugTargetLocation.setAll(0.0f);
    m_debugTargetRotation.setIdentity();
    // Q14: m_hasTarget set here, between the rotation and the transform, as the game stores it
    m_hasTarget = false;
    m_targetMS.setIdentity();
}
}   // namespace f4m_141f5b370

// @f4 0x141f5b9a0
namespace f4m_141f5b9a0 {
class hkbNode_FUN_1418bb5a0
{
public:
    hkbNode_FUN_1418bb5a0(const hkbNode_FUN_1418bb5a0& other);
    virtual ~hkbNode_FUN_1418bb5a0();

    char pad08[0x50 - 0x08];
};

class hkbModifier : public hkbNode_FUN_1418bb5a0
{
public:
    hkbModifier(const hkbModifier& other) : hkbNode_FUN_1418bb5a0(other), enable(other.enable) {}
    virtual ~hkbModifier();

    uint8_t enable;                 // 0x50
};

class Member_FUN_1414b0180
{
public:
    Member_FUN_1414b0180(const Member_FUN_1414b0180& other);

    void* data;
};

class BSAlignBoneModifier : public hkbModifier
{
public:
    BSAlignBoneModifier(const BSAlignBoneModifier& other);
    virtual ~BSAlignBoneModifier();

    uint8_t f58;                    // 0x58
    uint16_t f5a;                   // 0x5a
    char pad5c[4];
    Member_FUN_1414b0180 member;    // 0x60
    uint8_t f68;
    uint8_t f69;
    uint8_t f6a;
    char pad6b;
    uint16_t f6c;
    uint16_t f6e;
    uint8_t f70;
    uint8_t f71;
    char pad72[0x80 - 0x72];
    __m128 v80;
    __m128 v90;
    uint8_t fa0;
    char pada1[0xb0 - 0xa1];
    __m128 vb0;
    __m128 vc0;
    __m128 vd0;
};

BSAlignBoneModifier::BSAlignBoneModifier(const BSAlignBoneModifier& other)
    : hkbModifier(other), f58(other.f58), f5a(other.f5a), member(other.member), f68(other.f68), f69(other.f69),
      f6a(other.f6a), f6c(other.f6c), f6e(other.f6e), f70(other.f70), f71(other.f71), v80(other.v80), v90(other.v90),
      fa0(other.fa0), vb0(other.vb0), vc0(other.vc0), vd0(other.vd0)
{
}
}   // namespace f4m_141f5b9a0
