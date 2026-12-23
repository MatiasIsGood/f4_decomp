// src/f4staging/f4blk_1418a0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418ac6f0
namespace f4m_1418ac6f0 {
class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int m_id;
    hkbEventPayload* m_payload;
};

class hkbEventProperty : public hkbEventBase
{
public:
    __forceinline hkbEventProperty(const hkbEventBase& e)
    {
        m_id = e.m_id;
        m_payload = 0;
        setPayload(e.m_payload);
    }
    __forceinline hkbEventProperty(const hkbEventProperty& e)
    {
        m_id = e.m_id;
        m_payload = 0;
        setPayload(e.m_payload);
    }
    __forceinline ~hkbEventProperty() { setPayload(0); }
    __forceinline void setPayload(hkbEventPayload* payload)
    {
        if (payload) payload->addReference();
        if (m_payload) m_payload->removeReference();
        m_payload = payload;
    }
};

class hkbClipTrigger
{
public:
    __forceinline hkbClipTrigger(float localTime, const hkbEventBase& event, bool relativeToEndOfClip, bool acyclic, bool isAnnotation)
        : m_localTime(localTime), m_event(event), m_relativeToEndOfClip(relativeToEndOfClip), m_acyclic(acyclic), m_isAnnotation(isAnnotation) {}
    __forceinline hkbClipTrigger(const hkbClipTrigger& t)
        : m_localTime(t.m_localTime), m_event(t.m_event), m_relativeToEndOfClip(t.m_relativeToEndOfClip), m_acyclic(t.m_acyclic), m_isAnnotation(t.m_isAnnotation) {}
    float m_localTime;
    hkbEventProperty m_event;
    hkBool m_relativeToEndOfClip;
    hkBool m_acyclic;
    hkBool m_isAnnotation;
};

class hkbClipTriggerArray : public hkReferencedObject
{
public:
    __forceinline hkbClipTriggerArray() {}
    hkArray<hkbClipTrigger> m_triggers;
};

class hkbClipGenerator
{
public:
    void addTrigger(float localTime, const hkbEventBase& event, bool relativeToEndOfClip, bool acyclic, bool isAnnotation);
    char m_pad[0x98];
    hkRefPtr<hkbClipTriggerArray> m_triggers;
};

// src: PC_PDB_2019 0x1418ac6f0
void hkbClipGenerator::addTrigger(float localTime, const hkbEventBase& event, bool relativeToEndOfClip, bool acyclic, bool isAnnotation)
{
    if (!m_triggers.val())
    {
        m_triggers.setAndDontIncrementRefCount(new hkbClipTriggerArray());
    }
    m_triggers->m_triggers.pushBack(hkbClipTrigger(localTime, event, relativeToEndOfClip, acyclic, isAnnotation));
}
}   // namespace f4m_1418ac6f0

// @f4 0x1418acaf0
namespace f4m_1418acaf0 {
// src: PC_PDB_2019 0x1418acaf0
// hkbClipGenerator::resetBindingPointers (Havok/Behavior/Behavior/Generator/Clip/hkbClipGenerator.cpp): looks the
// clip's animation binding up in the character's binding set (the character's own set, else its setup's) and hands it
// to the animation control.

class hkaAnimationBinding : public hkReferencedObject
{
};

// src: PC_PDB_2019 (hkaAnimationControl, reduced)
class hkaAnimationControl : public hkReferencedObject
{
public:
    void setAnimationBinding(const hkaAnimationBinding* binding);
};

class hkaDefaultAnimationControl : public hkaAnimationControl
{
};

// src: PC_PDB_2019 (hkbAnimationBindingWithTriggers, reduced)
class hkbAnimationBindingWithTriggers : public hkReferencedObject
{
public:
    hkRefPtr<hkaAnimationBinding> m_binding;   // 10
};

// src: PC_PDB_2019 (hkbAnimationBindingSet, reduced)
class hkbAnimationBindingSet : public hkReferencedObject
{
public:
    hkArray<hkRefPtr<hkbAnimationBindingWithTriggers> > m_bindings;   // 10
};

// src: PC_PDB_2019 (hkbCharacterSetup, reduced)
class hkbCharacterSetup : public hkReferencedObject
{
public:
    char m_unk10[0x28];
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;   // 38
};

// src: PC_PDB_2019 (hkbCharacter, reduced)
class hkbCharacter : public hkReferencedObject
{
public:
    hkbAnimationBindingSet* getAnimationBindingSet() const
    {
        if (m_animationBindingSet)
            return m_animationBindingSet;
        if (m_setup)
            return m_setup->m_animationBindingSet;
        return 0;
    }

    char m_unk10[0x68];
    hkRefPtr<hkbCharacterSetup> m_setup;                      // 78
    char m_unk80[0x10];
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;   // 90
};

// src: PC_PDB_2019 (hkbContext, reduced)
class hkbContext
{
public:
    hkbCharacter* getCharacter() const { return m_character; }

    hkbCharacter* m_character;   // 00
};

// src: PC_PDB_2019 (hkbClipGenerator, reduced)
class hkbClipGenerator : public hkReferencedObject
{
public:
    void resetBindingPointers(const hkbContext& context);

    char m_unk10[0xac];
    hkInt16 m_animationBindingIndex;                          // bc
    char m_unkbe[0x12];
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;  // d0
    char m_unkd8[0x10];
    hkaAnimationBinding* m_binding;                           // e8
};

void hkbClipGenerator::resetBindingPointers(const hkbContext& context)
{
    hkbAnimationBindingSet* bindingSet = context.getCharacter() ? context.getCharacter()->getAnimationBindingSet() : 0;
    hkaAnimationBinding* binding =
        (bindingSet && m_animationBindingIndex < bindingSet->m_bindings.getSize() &&
            bindingSet->m_bindings[m_animationBindingIndex])
            ? bindingSet->m_bindings[m_animationBindingIndex]->m_binding
            : 0;
    if (m_animationControl)
        m_animationControl->setAnimationBinding(binding);
    m_binding = binding;
}
}   // namespace f4m_1418acaf0
