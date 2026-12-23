// src/f4staging/f4blk_140330000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14033ed40
namespace f4m_14033ed40 {
// src: PC_PDB_2019 0x14033ed40

extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

void* FUN_1400030d0(size_t size);
class NiAVObject;
class TESObjectREFR;
class NiTimeController;
class NiRTTI;
class NiObjectNET;
class BSPlayerDistanceCheckController;
struct Handler_140341110;
class TESBoundObject;

template<class T>
class NiPointer
{
public:
    T* m_pObject;
};

class TESForm
{
public:
    uint8_t pad00[0x10];
    uint32_t flags;
    bool GetFlagBit23() const { return (flags >> 23) & 1; }
};

class TESObjectREFR : public TESForm
{
public:
    float GetScale() const;
};

class NiTimeController
{
public:
    virtual ~NiTimeController();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Attach(NiAVObject* object);
};

class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    NiTimeController* GetController(const NiRTTI* type) const;
    void RemoveController(NiTimeController* controller);
};

class BSPlayerDistanceCheckController : public NiTimeController
{
public:
    BSPlayerDistanceCheckController();
    void* operator new(size_t size) { return FUN_1400030d0(size); }
    void SetCheckDistance(float distance, unsigned int flag);
    uint8_t pad08[0x58];
};

class DispatchResult
{
public:
    uint8_t pad00[0x18];
    uint32_t flags;
};

class DispatchArg
{
public:
    uint64_t value;
};

struct Handler_140341110;
void* FUN_140341110(void* object, void* self, void* arg);

extern NiRTTI DAT_145ac7ad0;
extern uint8_t DAT_145fff0f8;
extern float DAT_142c48d60;
extern float DAT_1436e49f8;
extern float DAT_1436e4a10;

void FUN_140e91500(BSPlayerDistanceCheckController* controller, void (*callback)(NiAVObject*, uint32_t, bool));

class TESBoundObject
{
public:
    virtual ~TESBoundObject();
    virtual void Clone3D(TESObjectREFR* apRequester, NiPointer<NiAVObject>& arsp3d);
};

class TESObjectDOOR : public TESBoundObject
{
public:
    virtual void Clone3D(TESObjectREFR* apRequester, NiPointer<NiAVObject>& arsp3d);
    static void AutoDoorCallback(NiAVObject* object, uint32_t type, bool flag);
};

void TESObjectDOOR::Clone3D(TESObjectREFR* apRequester, NiPointer<NiAVObject>& arsp3d)
{
    MemoryContextScope scope(0x64);

    TESBoundObject::Clone3D(apRequester, arsp3d);

    if (arsp3d.m_pObject)
    {
        float scale = apRequester ? apRequester->GetScale() : DAT_142c48d60;
        NiTimeController* controller = ((NiObjectNET*)arsp3d.m_pObject)->GetController(&DAT_145ac7ad0);

        if ((*(uint8_t*)((uint8_t*)this + 0x130) & 2) != 0 &&
            (!apRequester || !apRequester->GetFlagBit23()))
        {
            if (!controller)
            {
                controller = new BSPlayerDistanceCheckController;
                BSPlayerDistanceCheckController* distanceController = (BSPlayerDistanceCheckController*)controller;
                distanceController->SetCheckDistance(DAT_1436e4a10 - DAT_1436e49f8 + DAT_1436e49f8 * scale, 0u);
                distanceController->SetCheckDistance(DAT_1436e49f8 * scale, 1u);
                FUN_140e91500(distanceController, &TESObjectDOOR::AutoDoorCallback);
                controller->Attach(arsp3d.m_pObject);
            }
            else
            {
                ((BSPlayerDistanceCheckController*)controller)->SetCheckDistance(DAT_1436e4a10 - DAT_1436e49f8 + DAT_1436e49f8 * scale, 0u);
                ((BSPlayerDistanceCheckController*)controller)->SetCheckDistance(DAT_1436e49f8 * scale, 1u);
            }

            DispatchArg arg;
            DispatchResult* result = (DispatchResult*)FUN_140341110(arsp3d.m_pObject, &DAT_145fff0f8, &arg);
            result->flags |= 1;
        }
        else if (controller)
        {
            ((NiObjectNET*)arsp3d.m_pObject)->RemoveController(controller);
        }
    }
}
}   // namespace f4m_14033ed40
