// src/f4staging/f4blk_1401c0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1401c4b90
namespace f4m_1401c4b90 {
class BSLight;
class NiCollisionObject;
class NiExtraData;
class NiNode;
class NiTimeController;
class TESObjectREFR;

// src: RTTI and the scene graph runtime type hierarchy.
struct NiRTTI {
    const char* name;
    const NiRTTI* base;
};

extern const NiRTTI DAT_145c09018;

// src: RTTI and the reference counting and virtual dispatch used by scene objects.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long IncRefCount() {
        return _InterlockedIncrement(&refCount);
    }

    long DecRefCount() {
        const long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0)
            DeleteThis();
        return remaining;
    }

private:
    long refCount;
};

class NiLight;

// src: RTTI. The virtual cast and type query follow the scene object interface.
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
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
    virtual NiLight* AsLight();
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

    bool IsKindOf(const NiRTTI* type) const {
        for (const NiRTTI* current = GetRTTI(); current; current = current->base) {
            if (current == type)
                return true;
        }
        return false;
    }
};

// src: RTTI and the named scene object accessors.
class NiObjectNET : public NiObject {
    const char* name;
    NiTimeController* controllers;
    NiExtraData** extraData;
    uint16_t extraDataSize;
    uint16_t extraDataCapacity;
};

struct NiTransform {
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
};

struct NiBound {
    NiPoint3 center;
    float radius;
};

// src: RTTI and the scene graph culling and transform accessors.
class NiAVObject : public NiObjectNET {
public:
    virtual void SetAppCulled(bool culled);

    bool GetAppCulled() const {
        return (flags & 1) != 0;
    }

private:
    NiNode* parent;
    NiTransform localTransform;
    NiTransform worldTransform;
    NiTransform previousWorldTransform;
    NiBound worldBound;
    uint32_t flags;
    NiCollisionObject* collisionObject;
    void* userData;
};

// src: RTTI and the light initialization performed when attaching a biped part.
class NiLight : public NiAVObject {
    uintptr_t unk120;
    uintptr_t unk128;
    uintptr_t unk130;
    uintptr_t unk138;
    uintptr_t unk140;
    uintptr_t unk148;
    uintptr_t unk150;
    uintptr_t unk158;
    uintptr_t unk160;
    uintptr_t unk168;
    uintptr_t unk170;
};

// src: reasoned name for the light subtype with a default fade value.
class NiPointLight : public NiLight {
public:
    float fade;
};

// src: PC_PDB_2019 AddPlayerLight signature and intrusive ownership.
template <class T>
class NiPointer {
public:
    NiPointer(T* object) : pointer(object) {
        if (pointer)
            pointer->IncRefCount();
    }

    ~NiPointer() {
        if (pointer)
            pointer->DecRefCount();
    }

private:
    T* pointer;
};

// src: PC_PDB_2019 0x142811700 and 0x14280f280
class ShadowSceneNode {
public:
    BSLight* GetLight(NiLight* light);
    BSLight* AddLight(NiLight* light, bool dynamic);
};

// src: RTTI and PC_PDB_2019 0x14042ad90
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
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
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual NiAVObject* Get3D(bool firstPerson) const;
};

// src: RTTI and the player's reference interface.
class PlayerCharacter : public TESObjectREFR {
};

// src: PC_PDB_2019 0x1401bfe50
class BipedAnim {
public:
    static bool FadeNodeOrParentCulled(NiAVObject* object);
};

extern TESObjectREFR* DAT_1459d6fd0;
extern PlayerCharacter* DAT_145aa4388;

// src: PC_PDB_2019 0x140ebabb0, PlayerCharacter::AddPlayerLight.
extern "C" void FUN_140ebabb0(PlayerCharacter* player, const NiPointer<NiLight>& light, bool firstPerson);

namespace BSVisit {
    // src: PC_PDB_2019 scene graph visitor return type.
    enum BSVisitControl {
        kContinue
    };
}

// src: PC_PDB_2019 0x1401c4b90
class lambda_b548809170cc7245b61d6187626d0412 {
public:
    BSVisit::BSVisitControl operator()(NiAVObject* apObj) const;

private:
    ShadowSceneNode*& shadowScene;
    TESObjectREFR*& reference;
    bool& firstPerson;
};

// src: PC_PDB_2019 0x1401c4b90
BSVisit::BSVisitControl lambda_b548809170cc7245b61d6187626d0412::operator()(NiAVObject* apObj) const {
    if (apObj) {
        NiLight* light = apObj->AsLight();
        if (!light || shadowScene->GetLight(light))
            return BSVisit::kContinue;

        if (light->IsKindOf(&DAT_145c09018)) {
            NiPointLight* pointLight = static_cast<NiPointLight*>(light);
            if (0.0f == pointLight->fade)
                pointLight->fade = 2.0f;
        }

        shadowScene->AddLight(light, true);
        if (reference == DAT_1459d6fd0) {
            FUN_140ebabb0(DAT_145aa4388, light, firstPerson);

            const bool appCulled = DAT_145aa4388->Get3D(false)->GetAppCulled();
            light->SetAppCulled(appCulled != firstPerson || BipedAnim::FadeNodeOrParentCulled(light));
        }
        return BSVisit::kContinue;
    }
    return BSVisit::kContinue;
}
}   // namespace f4m_1401c4b90
