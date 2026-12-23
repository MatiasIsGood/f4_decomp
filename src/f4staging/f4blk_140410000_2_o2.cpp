// src/f4staging/f4blk_140410000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiRefObject.h"

// @f4 0x1404120b0
namespace f4m_1404120b0 {
extern "C" void* FUN_14008a430(void* self);
extern "C" void* FUN_1401414d0(void* self);
extern "C" void FUN_1400988c0(void* self, void* a);

struct Cls_1404120b0 {
    uint8_t unk00[0xe0];
    void* unk_e0;
    uint8_t unk_e8[0x18];
    void* unk_100;
};

extern "C" void FUN_1404120b0(Cls_1404120b0* self, void* a, void* b)
{
    void* rdi = b;
    void* rsi = a;
    if (rdi == nullptr) {
        rdi = FUN_14008a430(self->unk_100);
    }
    void* rax = FUN_1401414d0(self->unk_e0);
    if (rax != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(rax) + 8);
        typedef bool (*Fn)(void*, void*, void*);
        bool ok = reinterpret_cast<Fn>(vtbl[1])(reinterpret_cast<uint8_t*>(rax) + 8, rsi, rdi);
        if (ok) {
            return;
        }
    }
    FUN_1400988c0(self->unk_100, rsi);
}
}   // namespace f4m_1404120b0

// @f4 0x140412240
namespace f4m_140412240 {
// src: PC_PDB_2019 0x140412240 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint8_t* FUN_14008f5c0(uint8_t*);
void FUN_1401c85b0(uint8_t*);
void FUN_141b0f2e0(uint8_t*, uint8_t*, bool);
void FUN_141b0f450(uint8_t*, uint8_t*);

void FUN_140412240(uint8_t* self)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    uint64_t t3;
    uint8_t* r4;
    t0 = *(uint64_t*)(self + 0xf0);
    if ((t0 != (uint64_t)0)) {
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8);
        if ((t1 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
            }
        }
        FUN_1401c85b0((uint8_t*)t0);
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, (uint8_t*)t0, false);
        *(uint64_t*)(self + 0xf0) = (uint64_t)0;
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    t3 = *(uint64_t*)(self + 0x100);
    r4 = FUN_14008f5c0((uint8_t*)t3);
    if (((uint64_t)r4 != (uint64_t)0)) {
        ((void (*)(uint8_t*, uint8_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x308))(self, (uint8_t)0x1);
    }
}
}   // namespace f4m_140412240

// @f4 0x1404122e0
namespace f4m_1404122e0 {
class NiAVObject;
class BGSScene;
class TESTopic;

class BSISoundOutputModel {
public:
    virtual ~BSISoundOutputModel();
};

class BGSSoundOutput : public TESForm, public BSISoundOutputModel {
};

namespace BSResource {
    // A resource path split into directory, file and extension.
    struct ID {
        ID(const char* apName);
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };
    const char* PrepareName(char* apBuffer, unsigned int auiBufferSize, const char* apName, const char* apPrefix);
}

class BSSoundHandle {
public:
    bool Play();
    void SetPriority(unsigned char aucPriority);
    void SetOutputModel(const BSISoundOutputModel* apModel);
    void SetObjectToFollow(NiAVObject* apObject);

    uint32_t uiID;
    bool bAssumeSuccess;
    int8_t cState;
};

class BSAudioManager {
public:
    void GetSoundHandleByFile(BSSoundHandle& arHandle, const BSResource::ID& arID, unsigned int auiFlags, unsigned char aucPriority, const char* apName);
};

// BSAudioManager::QPlatformInstance
BSAudioManager* FUN_141ac9a70();

class BGSDefaultObjectManager {
public:
    uint8_t pad00[0x620];
    BGSSoundOutput* pDefaultSoundOutput;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class TESObjectREFR : public TESForm {
public:
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual BGSScene* GetCurrentScene() const;   // slot 92
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual NiAVObject* Get3D() const;   // slot 140

private:
    void SpeakSoundHelper(const char* apSoundFile, BSSoundHandle& arSoundHand, BGSSoundOutput* apOutputType, TESTopic* apTopic);
};

namespace TESAudio {
    void CategorizeVoice(TESObjectREFR& arRef, BSSoundHandle& arHandle, BGSScene* apScene, TESTopic* apTopic, const BGSSoundOutput* apOutput);
}

extern const char DAT_142c5fa3c[7];   // "sound\\"

// src: PC_PDB_2019 0x1404122e0
void TESObjectREFR::SpeakSoundHelper(const char* apSoundFile, BSSoundHandle& arSoundHand, BGSSoundOutput* apOutputType, TESTopic* apTopic)
{
    if (apSoundFile) {
        if (!apOutputType)
            apOutputType = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pDefaultSoundOutput;
        struct {
            char acBuffer[0x104];
            const char* pName;
        } path;
        path.pName = BSResource::PrepareName(path.acBuffer, 0x104, apSoundFile, DAT_142c5fa3c);
        BSResource::ID tmpID(path.pName);
        FUN_141ac9a70()->GetSoundHandleByFile(arSoundHand, tmpID, 0x91, 0x80, apSoundFile);
        arSoundHand.SetPriority(0x40);
        arSoundHand.SetOutputModel(apOutputType);
        arSoundHand.SetObjectToFollow(Get3D());
        TESAudio::CategorizeVoice(*this, arSoundHand, GetCurrentScene(), apTopic, apOutputType);
        arSoundHand.Play();
    }
}
}   // namespace f4m_1404122e0

// @f4 0x140412510
namespace f4m_140412510 {
// src: PC_PDB_2019 NiPoint3 layout
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    NiPoint3& operator-=(const NiPoint3& point)
    {
        x -= point.x;
        y -= point.y;
        z -= point.z;
        return *this;
    }
};

// src: reasoned from the four-component rotation rows
class NiPoint4
{
public:
    float x;
    float y;
    float z;
    float w;

    NiPoint4& operator=(const NiPoint4& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        w = point.w;
        return *this;
    }
};

// src: reasoned from the rotation layout
class NiMatrix3
{
public:
    NiPoint4 m_akEntry[3];

    NiMatrix3& operator=(const NiMatrix3& matrix)
    {
        for (unsigned int row = 0; row < 3; ++row) {
            m_akEntry[row] = matrix.m_akEntry[row];
        }
        return *this;
    }
};

// src: reasoned from the transform layout
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiNode;
class NiTimeController;
class NiExtraData;

// src: reasoned from the initialized update data
struct NiUpdateData
{
    float time;
    void* updateContext;
    void* controllerContext;
    unsigned int flags;

    NiUpdateData() : time(0.0f), updateContext(nullptr), controllerContext(nullptr), flags(0) {}
};

class NiObject : public NiRefObject
{
};

class NiObjectNET : public NiObject
{
private:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** m_ppkExtraData;
};

// src: PC_PDB_2019 NiAVObject layout
class NiAVObject : public NiObjectNET
{
public:
    // src: reasoned names for unresolved virtual slots preceding UpdateWorldData
    virtual void UnresolvedVirtual02();
    virtual void UnresolvedVirtual03();
    virtual void UnresolvedVirtual04();
    virtual void UnresolvedVirtual05();
    virtual void UnresolvedVirtual06();
    virtual void UnresolvedVirtual07();
    virtual void UnresolvedVirtual08();
    virtual void UnresolvedVirtual09();
    virtual void UnresolvedVirtual10();
    virtual void UnresolvedVirtual11();
    virtual void UnresolvedVirtual12();
    virtual void UnresolvedVirtual13();
    virtual void UnresolvedVirtual14();
    virtual void UnresolvedVirtual15();
    virtual void UnresolvedVirtual16();
    virtual void UnresolvedVirtual17();
    virtual void UnresolvedVirtual18();
    virtual void UnresolvedVirtual19();
    virtual void UnresolvedVirtual20();
    virtual void UnresolvedVirtual21();
    virtual void UnresolvedVirtual22();
    virtual void UnresolvedVirtual23();
    virtual void UnresolvedVirtual24();
    virtual void UnresolvedVirtual25();
    virtual void UnresolvedVirtual26();
    virtual void UnresolvedVirtual27();
    virtual void UnresolvedVirtual28();
    virtual void UnresolvedVirtual29();
    virtual void UnresolvedVirtual30();
    virtual void UnresolvedVirtual31();
    virtual void UnresolvedVirtual32();
    virtual void UnresolvedVirtual33();
    virtual void UnresolvedVirtual34();
    virtual void UnresolvedVirtual35();
    virtual void UnresolvedVirtual36();
    virtual void UnresolvedVirtual37();
    virtual void UnresolvedVirtual38();
    virtual void UnresolvedVirtual39();
    virtual void UnresolvedVirtual40();
    virtual void UnresolvedVirtual41();
    virtual void UnresolvedVirtual42();
    virtual void UnresolvedVirtual43();
    virtual void UnresolvedVirtual44();
    virtual void UnresolvedVirtual45();
    virtual void UnresolvedVirtual46();
    virtual void UnresolvedVirtual47();
    virtual void UnresolvedVirtual48();
    virtual void UnresolvedVirtual49();
    virtual void UnresolvedVirtual50();
    virtual void UnresolvedVirtual51();

    // src: PC_PDB_2019 0x141ba40f0
    virtual void UpdateWorldData(NiUpdateData* updateData);

    // src: reasoned from the local and world transform fields
    const NiTransform& GetWorldTransform() const { return m_kWorld; }
    const NiPoint3& GetLocalTranslate() const { return m_kLocal.m_Translate; }
    void SetLocalTranslate(const NiPoint3& translation) { m_kLocal.m_Translate = translation; }
    void SetLocalRotate(const NiMatrix3& rotation) { m_kLocal.m_Rotate = rotation; }

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

// src: PC_PDB_2019 0x141d7f370
class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* object);
};

namespace AnimationUtils
{
// src: PC_PDB_2019 0x140412510
void SetBipTransform(NiAVObject* apObject, NiAVObject* apObjectNonAccum, NiPoint3& arDelta, bool abZeroZ)
{
    if (apObject && apObjectNonAccum && bhkNPCollisionObject::GetbhkNPCollisionObject(apObjectNonAccum)) {
        NiTransform transform;
        transform.m_Rotate = apObjectNonAccum->GetWorldTransform().m_Rotate;
        transform.m_Translate = apObjectNonAccum->GetWorldTransform().m_Translate;
        if (abZeroZ) {
            transform.m_Translate.z = apObject->GetLocalTranslate().z;
        }

        arDelta = transform.m_Translate;
        arDelta -= apObject->GetLocalTranslate();
        apObject->SetLocalTranslate(transform.m_Translate);
        apObject->SetLocalRotate(transform.m_Rotate);

        if (abZeroZ) {
            apObject->UpdateWorldData(nullptr);
            NiUpdateData UpdateData;
            apObject->UpdateWorldData(&UpdateData);
        }
    }
}
}
}   // namespace f4m_140412510

// @f4 0x140412cb0
namespace f4m_140412cb0 {
extern "C" uint16_t DAT_1436ea1b8;
extern "C" void FUN_140416b50(void* self, uint16_t value);
extern "C" void FUN_140416d10(void* self, uint16_t value);
extern "C" void FUN_140c8e510(void* self);
extern "C" void FUN_140c8e730(void* self);

extern "C" void FUN_140412cb0(void* self, uint8_t flag, uint8_t useDefault)
{
    uint16_t value;
    if (useDefault) {
        value = 0;
    } else {
        value = DAT_1436ea1b8;
    }
    if (flag) {
        FUN_140416b50(self, value);
        FUN_140c8e510(self);
    } else {
        FUN_140416d10(self, value);
        FUN_140c8e730(self);
    }
}
}   // namespace f4m_140412cb0
