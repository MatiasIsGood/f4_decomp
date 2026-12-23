#include "TESForm.h"

class TESCondition {
public:
    bool IsTrue(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef) const;
};

class TESObject : public TESForm {};
class TESBoundObject : public TESObject {};
class TESBoundAnimObject : public TESBoundObject {};

class TESObjectACTI : public TESBoundAnimObject {
public:
    TESCondition* GetConditions();
    static bool GetCanInteract(TESObjectREFR& arActorRef, TESObjectREFR& arActivatorRef);
};

struct OBJ_REFR {
    uint64_t objRefHead[4];
    TESBoundObject* pObjectReference;
    uint64_t objRefTail;
};

class TESObjectREFR : public TESForm {
public:
    bool QIsUpright() const;

    uint64_t refrBaseFields[19];
    void* pParentCell;
    OBJ_REFR data;
};

// src: PC_PDB_2019 0x140328bd0
bool TESObjectACTI::GetCanInteract(TESObjectREFR& arActorRef, TESObjectREFR& arActivatorRef) {
    bool bCanInteract = true;
    uint32_t eType = arActivatorRef.data.pObjectReference->cFormType;
    if (eType == 0x1b || ((eType == 0x2a || eType == 0x37) && (bCanInteract = arActivatorRef.QIsUpright()))) {
        TESCondition* pConditions = static_cast<TESObjectACTI*>(arActivatorRef.data.pObjectReference)->GetConditions();
        if (pConditions) {
            bCanInteract = pConditions->IsTrue(&arActorRef, &arActivatorRef);
        }
    }
    return bCanInteract;
}
