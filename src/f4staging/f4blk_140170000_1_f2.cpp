// src/f4staging/f4blk_140170000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140171b80
namespace f4m_140171b80 {
// <lambda_588fdbb5bb064797202acd47243c5d9e>::operator()
// src: PC_PDB_2019 0x140171b80
class NiRTTI
{
public:
    const char* pcName;
    const NiRTTI* pBaseRTTI;
};

extern NiRTTI DAT_145c09018; // RTTI the light must derive from

namespace BSVisit { enum BSVisitControl { kContinue = 0, kStop = 1 }; }

class NiLight
{
public:
    virtual void Fn00();
    virtual void Fn01();
    virtual const NiRTTI* GetRTTI() const;
    char pad08[0x170];
    float fValue; // +0x178
};

class NiAVObject_140171b80
{
public:
    virtual void Fn00();
    virtual void Fn01();
    virtual const NiRTTI* GetRTTI() const;
    virtual void Fn03(); virtual void Fn04(); virtual void Fn05(); virtual void Fn06(); virtual void Fn07();
    virtual void Fn08(); virtual void Fn09(); virtual void Fn10(); virtual void Fn11(); virtual void Fn12();
    virtual void Fn13(); virtual void Fn14(); virtual void Fn15(); virtual void Fn16(); virtual void Fn17();
    virtual void Fn18(); virtual void Fn19();
    virtual NiLight* IsLight(); // slot 20
};

class BSLight;
class ShadowSceneNode
{
public:
    BSLight* GetLight(NiLight* apLight);
    BSLight* AddLight(NiLight* apLight, bool abFlag);
};

struct Lambda_140171b80
{
    ShadowSceneNode*& rpNode;
    BSVisit::BSVisitControl operator()(NiAVObject_140171b80* apObject) const;
};

BSVisit::BSVisitControl Lambda_140171b80::operator()(NiAVObject_140171b80* apObject) const
{
    if (apObject)
    {
        NiLight* light = apObject->IsLight();
        if (light && !rpNode->GetLight(light))
        {
            for (const NiRTTI* rtti = light->GetRTTI(); rtti; rtti = rtti->pBaseRTTI)
            {
                if (rtti == &DAT_145c09018)
                {
                    if (light->fValue == 0.0f)
                        light->fValue = 2.0f;
                    break;
                }
            }
            rpNode->AddLight(light, true);
        }
    }
    return BSVisit::kContinue;
}
}   // namespace f4m_140171b80
