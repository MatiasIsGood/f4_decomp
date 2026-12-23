// src/f4staging/f4blk_141ee0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ee6160
namespace f4m_141ee6160 {
struct Object_141ee6160
{
    uint8_t unk00[0x90];   
    float value;           
};

void FUN_141ee6160(Object_141ee6160* object, float unused, float delta)
{
    object->value += delta;
}
}   // namespace f4m_141ee6160

// @f4 0x141ee6180
namespace f4m_141ee6180 {
// hkbJigglerModifier::isValid
// src: PC_PDB_2019 0x141ee6180

class hkbCharacter;

class hkbVariableBindingSet {
public:
    struct Binding;
    const Binding* findBindingByMemberPath(const char* memberPath) const;
};

class hkbBindable : public hkReferencedObject {
public:
    hkbVariableBindingSet* getVariableBindingSet() const { return m_variableBindingSet.val(); }

    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // 10
    char                   pad18[0x18];
};

class hkbBoneIndexArray : public hkbBindable {
public:
    hkArray<hkInt16> m_boneIndices;  // 30
};

class hkbJigglerGroup : public hkbBindable {
public:
    hkRefPtr<hkbBoneIndexArray> m_boneIndices;  // 30
};

class hkbJigglerModifier {
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    char                       pad08[0x50];
    hkArray<hkbJigglerGroup*>  m_jigglerGroups;  // 58
};

bool hkbJigglerModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    if (m_jigglerGroups.getSize() == 0) {
        errorString = "No jiggler groups present.";
        return false;
    }
    for (int i = 0; i < m_jigglerGroups.getSize(); i++) {
        const hkbJigglerGroup* group = m_jigglerGroups[i];
        const hkbVariableBindingSet* bindings = group->getVariableBindingSet();
        if (group->m_boneIndices != 0 && group->m_boneIndices->m_boneIndices.getSize() == 0) {
            errorString = "No bone indices found.";
            return false;
        }
        if (group->m_boneIndices == 0 && bindings->findBindingByMemberPath("boneIndices") == 0) {
            errorString = "No bone indices found.";
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141ee6180

// @f4 0x141ee6240
namespace f4m_141ee6240 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ee5c40(uint64_t, uint64_t);

void FUN_141ee6240(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x98));
  if (value1 == 0) {
    return;
  }
  FUN_141ee5c40((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ee6240

// @f4 0x141ee6290
namespace f4m_141ee6290 {
struct hkbContext
{
    void* m_character;      // 0x00
    void* m_rootBehavior;   // 0x08
    void* m_behavior;       // 0x10
    void* m_nodeToIndexMap; // 0x18
    void* m_eventQueue;     // 0x20
    void* m_sharedEventQueue; // 0x28
    void* m_generatorOutputListener; // 0x30
    void* m_syncVariableSetup; // 0x38
    bool  m_eventTriggeredTransition; // 0x40
    char  pad41[7];
    void* m_nodeIdToInternalState; // 0x48
    void* m_physicsInterface; // 0x50
    void* m_attachmentManager; // 0x58
};

struct hkbGeneratorOutput
{
    void*  m_tracks;      // 0x00
    bool   m_deleteTracks; // 0x08
};

struct hkbJigglerModifier
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void modify(hkbContext const& context, hkbGeneratorOutput& inOut);
    virtual void v24(hkbContext const& context, hkbGeneratorOutput& inOut, float timeStep);
    virtual void v25();
    virtual void v26();
};

// src: PC_PDB_2019 0x141ee6290
void hkbJigglerModifier::modify(hkbContext const& context, hkbGeneratorOutput& inOut)
{
    v24(context, inOut, 0.0f);
}
}   // namespace f4m_141ee6290
