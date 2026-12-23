// src/f4staging/f4blk_140da0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x140da9580
namespace f4m_140da9580 {
extern "C" void* FUN_140e3cb10(void* self, uint32_t index);
extern "C" bool FUN_141ac81f0(void* self);
extern "C" void FUN_141ac80d0(void* self);

struct Cls_140da9580 {
    uint8_t unk00[0x300];
    void* ptr300;
    uint8_t unk308[0x84];
    float f38c;
};

extern "C" void FUN_140da9580(Cls_140da9580* self)
{
    void* p = self->ptr300;
    if (p == nullptr) {
        return;
    }
    void* q = FUN_140e3cb10(p, 0);
    uint64_t v = *reinterpret_cast<uint64_t*>(q);
    uint64_t local = v;
    if (!FUN_141ac81f0(&local)) {
        if (0.0f >= self->f38c) {
            return;
        }
    }
    FUN_141ac80d0(&local);
}
}   // namespace f4m_140da9580

// @f4 0x140da95e0
namespace f4m_140da95e0 {
extern "C" void* FUN_140e3cb10(void* self, uint32_t index);
extern "C" bool FUN_141ac81f0(void* self);
extern "C" void FUN_141ac8040(void* self);

struct Cls_140da9580 {
    uint8_t unk00[0x300];
    void* ptr300;
    uint8_t unk308[0x84];
    float f38c;
};

extern "C" void FUN_140da95e0(Cls_140da9580* self)
{
    void* p = self->ptr300;
    if (p == nullptr) {
        return;
    }
    void* q = FUN_140e3cb10(p, 0);
    uint64_t v = *reinterpret_cast<uint64_t*>(q);
    uint64_t local = v;
    if (!FUN_141ac81f0(&local)) {
        if (0.0f >= self->f38c) {
            return;
        }
    }
    FUN_141ac8040(&local);
}
}   // namespace f4m_140da95e0

// @f4 0x140da9640
namespace f4m_140da9640 {
// Does nothing (an empty override or callback).
void FUN_140da9640()
{
}
}   // namespace f4m_140da9640

// @f4 0x140da9650
namespace f4m_140da9650 {
class ActorCause;
class BaseFormComponent;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSScene;
class BSFaceGenNiNode;
class BSFixedString;
class DialogueResponse;
class MagicCaster;
class NiAVObject;
class TargetEntry;
class TESFile;
class TESTopicInfo;
class TrapEntry;
struct FORM;

namespace MagicSystem
{
	enum CastingSource : int;
}

class TESForm
{
public:
	virtual ~TESForm();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void CopyComponent(BaseFormComponent* source);
	virtual void InitializeData();
	virtual void ClearData();
	virtual bool Load(TESFile* file);
	virtual void Unk0A();
	virtual bool LoadEdit(TESFile* file);
	virtual void Unk0C();
	virtual bool AddChange(int flags);
	virtual void Unk0E();
	virtual void Unk0F();
	virtual bool CheckSaveGame(BGSSaveFormBuffer* buffer) const;
	virtual void SaveGame(BGSSaveFormBuffer* buffer);
	virtual void LoadGame(BGSLoadFormBuffer* buffer);
	virtual void InitLoadGame(BGSLoadFormBuffer* buffer);
	virtual void FinishLoadGame(BGSLoadFormBuffer* buffer);
	virtual void Revert(BGSLoadFormBuffer* buffer);
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void GetFormDetailedString(char* buffer, unsigned int size) const;
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual bool GetObstacle() const;
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void SetAltered(bool altered);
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
	virtual const char* GetTextForParsedSubTag(const BSFixedString& tag) const;
	virtual void Copy(TESForm* source);
	virtual bool BelongsInGroup(FORM* group, bool allowParent, bool allowCurrent);
	virtual void Unk38();
	virtual void Unk39();
	virtual void Unk3A();
	virtual void Unk3B();
	virtual void Unk3C();
	virtual void Unk3D();
	virtual void Unk3E();
	virtual void Unk3F();
	virtual void Unk40();
	virtual void SetFormID(unsigned int formID, bool updateFile);
	virtual void Unk42();
	virtual void Unk43();
	virtual void Unk44();
	virtual void Unk45();
	virtual void Unk46();
	virtual void Unk47();
	virtual void Unk48();
	virtual void Unk49();

private:
	unsigned char formData[0x18];
};

class TESObjectREFR : public TESForm
{
public:
	virtual void Predestroy();
	virtual void Unk4B();
	virtual void Unk4C();
	virtual bool GetEditorLocation(NiPoint3& location, NiPoint3& rotation, TESForm*& cell, TESForm* reference);
	virtual void Unk4E();
	virtual void Unk4F();
	virtual void Update3DPosition(bool updateHavok);
	virtual void UpdateSoundCallBack(bool reset);
	virtual bool SetDialoguewithPlayer(bool inDialogue, bool force, TESTopicInfo* topic);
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
	virtual void SetCurrentScene(BGSScene* scene);
	virtual bool UpdateInDialogue(DialogueResponse* response, bool interrupted);
	virtual void Unk5F();
	virtual void Unk60();
	virtual void StopCurrentDialogue(bool force);
	virtual void FadeCurrentDialogue();
	virtual void Unk63();
	virtual void Unk64();
	virtual void SetActorCause(ActorCause* cause);
	virtual void Unk66();
	virtual void Unk67();
	virtual float GetActorHeightOrRefBound() const;
	virtual void Unk69();
	virtual void Unk6A();
	virtual void SetStartingPosition(const NiPoint3& position);
	virtual void UpdateRefLight(float delta);
	virtual void Unk6D();
	virtual void Unk6E();
	virtual void Unk6F();
	virtual void Unk70();
	virtual void DoTrap(TrapEntry* trap, TargetEntry* target);
	virtual void Unk72();
	virtual void Unk73();
	virtual void Unk74();
	virtual void RemoveAllObjectsWorn();
	virtual void Unk76();
	virtual void Unk77();
	virtual void Unk78();
	virtual void Unk79();
	virtual void Unk7A();
	virtual NiPoint3 GetLookingAtLocation() const;
	virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource source);
	virtual void Unk7D();
	virtual void Unk7E();
	virtual void Unk7F();
	virtual void Unk80();
	virtual BSFaceGenNiNode* GetFaceNodeSkinned();
	virtual void Unk82();
	virtual void Unk83();
	virtual bool DetachHavok(NiAVObject* object);
	virtual void InitHavok();
	virtual NiAVObject* Load3D(bool background);
	virtual void Release3DRelatedData();
	virtual void Set3D(NiAVObject* object, bool queue);
	virtual bool ShouldBackgroundClone() const;
	virtual void Unk8A();
	virtual NiAVObject* Get3D() const;
	virtual NiAVObject* Get3D(bool firstPerson) const;

protected:
	unsigned char referenceData[0xb0];
	NiPoint3 position;

private:
	unsigned char referenceTail[0x34];
};

class BSISoundDescriptor
{
public:
	struct ExtraResolutionData;
	virtual ~BSISoundDescriptor();
};

class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{};

class BSSoundHandle
{
public:
	BSSoundHandle() : soundID(0xffffffff), assumeSuccess(false), started(false) {}

	bool Play();
	unsigned long long GetDuration() const;
	bool SetPosition(const NiPoint3& position);
	void SetObjectToFollow(NiAVObject* object);

private:
	unsigned int soundID;
	bool assumeSuccess;
	bool started;
};

class BSAudioManager
{
public:
	float GetListenerDistance(const NiPoint3& position) const;
	bool GetSoundHandle(BSSoundHandle& handle, const BSISoundDescriptor& descriptor, float distance, unsigned int flags,
		BSISoundDescriptor::ExtraResolutionData* extraData);
};

BSAudioManager* FUN_141ac9a70();

namespace TESAudio
{
	bool SoundDistanceTest(const BGSSoundDescriptorForm& descriptor, const TESObjectREFR& reference, const NiPoint3* position);
}

class Actor : public TESObjectREFR
{
public:
	BSSoundHandle PlayASound(const BGSSoundDescriptorForm& descriptor, bool useVoiceFlag);

private:
	unsigned char actorData[0x27c];
	float voiceTimer;
};

// src: shared symbol map
BSSoundHandle Actor::PlayASound(const BGSSoundDescriptorForm& descriptor, bool useVoiceFlag)
{
	BSSoundHandle sound;
	if (TESAudio::SoundDistanceTest(descriptor, *this, nullptr)) {
		const float distance = FUN_141ac9a70()->GetListenerDistance(position);
		const BSISoundDescriptor* soundDescriptor = &descriptor;
		const unsigned int flags = useVoiceFlag ? 0x10 : 0;
		FUN_141ac9a70()->GetSoundHandle(sound, *soundDescriptor, distance, flags, nullptr);
		NiAVObject* object = Get3D();
		if (object) {
			sound.SetObjectToFollow(object);
		} else {
			sound.SetPosition(position);
		}
		sound.Play();
	}
	voiceTimer = static_cast<float>(sound.GetDuration()) * 0.001f;
	return sound;
}
}   // namespace f4m_140da9650

// @f4 0x140da9880
namespace f4m_140da9880 {
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int id);

    char pad00[0x1a];
    uint8_t formType;                   // 0x1a
};

class Actor : public TESForm
{
public:
    bool Flag10() const { return (m_uFlags >> 10) & 1; }
    static void SayToCallBack(void* apContext, bool abSucceeded);

    char pad1b[0x2d0 - 0x1b];
    uint32_t m_uFlags;                  // 0x2d0
    char pad2d4[0x489 - 0x2d4];
    char cSoundCallBackSet;             // 0x489
};

// src: PC_PDB_2019 0x140da9880
void Actor::SayToCallBack(void* apContext, bool abSucceeded)
{
    TESForm* form = TESForm::GetFormByNumericID((unsigned int)(uintptr_t)apContext);
    Actor* actor = form ? (form->formType == 0x41 ? (Actor*)form : 0) : 0;
    if (actor)
    {
        if (!actor->Flag10())
        {
            actor->cSoundCallBackSet = 0;
            if (abSucceeded)
                actor->m_uFlags |= 0x10000000u;
            else
                actor->m_uFlags &= ~0x10000000u;
        }
        else
        {
            actor->m_uFlags &= ~0x400u;
        }
    }
}
}   // namespace f4m_140da9880

// @f4 0x140da9900
namespace f4m_140da9900 {
// Resolves a form by ID and updates the matching actor's state.  src: the callee
// FUN_140152c90 is the engine's form-ID lookup; the type byte and field offsets
// follow the actor layout (RTTI and modding community).

extern "C" {
void* FUN_140152c90(unsigned int aFormId);
extern float DAT_14372fb00;
}

// Minimal stand-in for the resolved object, with fields at their real offsets.
struct ActorForm {
    char     fill00[0x1a];
    uint8_t  formType;              // 0x1a
    char     fill1b[0x2d0 - 0x1b];
    uint32_t flags;                 // 0x2d0
    char     fill2d4[0x38c - 0x2d4];
    float    latency;               // 0x38c
    char     fill390[0x489 - 0x390];
    uint8_t  mode;                  // 0x489
};

void FUN_140da9900(unsigned int aFormId, bool aEnable)
{
    void* form = FUN_140152c90(aFormId);
    if (form == nullptr)
        return;

    ActorForm* actor = (reinterpret_cast<ActorForm*>(form)->formType == 0x41)
                           ? reinterpret_cast<ActorForm*>(form) : nullptr;
    if (actor == nullptr)
        return;

    // A disabled actor gets the default latency; an enabled one switches mode.
    if (aEnable <= false)
        actor->latency = DAT_14372fb00;
    else
        actor->mode = 2;

    // Publish the flag separately from the payload update.
    if (aEnable)
        actor->flags |= 0x10000000u;
    else
        actor->flags &= 0xefffffffu;
}
}   // namespace f4m_140da9900

// @f4 0x140da9970
namespace f4m_140da9970 {
class TESForm
{
public:
    uint8_t pad0[0x1a];
    unsigned char cFormType;
    static TESForm* GetFormByNumericID(unsigned int auiID);
    class Actor* IsActor() { return cFormType == 0x41 ? (class Actor*)this : 0; }
};

template <class T, class C>
class NiTFlags
{
public:
    T m_uFlags;
    void SetBit(T auiMask, bool abVal)
    {
        if (abVal)
            m_uFlags |= auiMask;
        else
            m_uFlags &= ~auiMask;
    }
};

extern float DAT_14372fb00;

class Actor : public TESForm
{
public:
    uint8_t pad1b[0x2d0 - 0x1b];
    NiTFlags<unsigned int, Actor> m_uFlags;
    uint8_t pad2d4[0x38c - 0x2d4];
    float fVoiceTimer;
    uint8_t pad390[0x489 - 0x390];
    char cSoundCallBackSet;

    static void DialogueConversationCallBack(void* apContext, bool abSucceeded);
};

// src: PC_PDB_2019 0x140da9970
void Actor::DialogueConversationCallBack(void* apContext, bool abSucceeded)
{
    TESForm* pForm = TESForm::GetFormByNumericID((unsigned int)(uintptr_t)apContext);
    if (!pForm)
        return;
    Actor* pActor = pForm->IsActor();
    if (pActor)
    {
        if (abSucceeded)
            pActor->cSoundCallBackSet = 1;
        else
            pActor->fVoiceTimer = DAT_14372fb00;
        pActor->m_uFlags.SetBit(0x10000000, abSucceeded);
    }
}
}   // namespace f4m_140da9970

// @f4 0x140da99e0
namespace f4m_140da99e0 {
struct Owner_140da99e0 {
    uint64_t unk00;
};

struct Object_140da99e0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;
    virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;
    virtual void unk1f8() = 0;
    virtual void unk200() = 0;
    virtual void unk208() = 0;
    virtual void unk210() = 0;
    virtual void unk218() = 0;
    virtual void unk220() = 0;
    virtual void unk228() = 0;
    virtual void unk230() = 0;
    virtual void unk238() = 0;
    virtual void unk240() = 0;
    virtual void unk248() = 0;
    virtual void unk250() = 0;
    virtual void unk258() = 0;
    virtual void unk260() = 0;
    virtual void unk268() = 0;
    virtual void unk270() = 0;
    virtual void unk278() = 0;
    virtual void unk280() = 0;
    virtual void unk288() = 0;
    virtual void unk290() = 0;
    virtual void unk298() = 0;
    virtual void unk2a0() = 0;
    virtual void unk2a8() = 0;
    virtual void unk2b0() = 0;
    virtual void unk2b8() = 0;
    virtual void unk2c0() = 0;
    virtual void unk2c8() = 0;
    virtual void unk2d0() = 0;
    virtual void unk2d8() = 0;
    virtual void unk2e0() = 0;
    virtual void unk2e8() = 0;
    virtual void unk2f0() = 0;
    virtual void unk2f8() = 0;
    virtual void unk300() = 0;
    virtual void unk308() = 0;
    virtual void unk310() = 0;
    virtual void unk318() = 0;
    virtual void unk320() = 0;
    virtual void unk328() = 0;
    virtual void unk330() = 0;
    virtual void unk338() = 0;
    virtual void unk340() = 0;
    virtual void unk348() = 0;
    virtual void unk350() = 0;
    virtual void unk358() = 0;
    virtual void unk360() = 0;
    virtual void unk368() = 0;
    virtual void unk370() = 0;
    virtual void unk378() = 0;
    virtual void unk380() = 0;
    virtual void unk388() = 0;
    virtual void unk390() = 0;
    virtual void unk398() = 0;
    virtual void unk3a0() = 0;
    virtual void unk3a8() = 0;
    virtual void unk3b0() = 0;
    virtual void unk3b8() = 0;
    virtual void unk3c0() = 0;
    virtual void unk3c8() = 0;
    virtual void unk3d0() = 0;
    virtual void unk3d8() = 0;
    virtual void unk3e0() = 0;
    virtual void unk3e8() = 0;
    virtual void unk3f0() = 0;
    virtual void unk3f8() = 0;
    virtual void unk400() = 0;
    virtual void unk408() = 0;
    virtual void unk410() = 0;
    virtual void unk418() = 0;
    virtual void unk420() = 0;
    virtual void unk428() = 0;
    virtual void unk430() = 0;
    virtual void unk438() = 0;
    virtual void unk440() = 0;
    virtual void unk448() = 0;
    virtual void unk450() = 0;
    virtual void unk458() = 0;
    virtual void unk460() = 0;
    virtual void unk468() = 0;
    virtual void unk470() = 0;
    virtual void unk478() = 0;
    virtual void unk480() = 0;
    virtual void unk488() = 0;
    virtual void unk490() = 0;
    virtual void unk498() = 0;
    virtual void unk4a0() = 0;
    virtual void unk4a8() = 0;
    virtual void unk4b0() = 0;
    virtual void unk4b8() = 0;
    virtual void unk4c0() = 0;
    virtual void unk4c8() = 0;
    virtual void unk4d0() = 0;
    virtual void unk4d8() = 0;
    virtual void unk4e0() = 0;
    virtual void unk4e8() = 0;
    virtual void unk4f0() = 0;
    virtual void unk4f8() = 0;
    virtual void unk500() = 0;
    virtual void unk508() = 0;
    virtual void unk510() = 0;
    virtual void unk518() = 0;
    virtual void unk520() = 0;
    virtual void unk528() = 0;
    virtual void unk530() = 0;
    virtual void unk538() = 0;
    virtual void unk540() = 0;
    virtual void unk548() = 0;
    virtual void unk550() = 0;
    virtual void unk558() = 0;
    virtual void unk560() = 0;
    virtual void unk568() = 0;
    virtual void unk570() = 0;
    virtual void unk578() = 0;
    virtual void unk580() = 0;
    virtual void unk588() = 0;
    virtual void unk590() = 0;
    virtual void unk598() = 0;
    virtual void unk5a0() = 0;
    virtual void unk5a8() = 0;
    virtual void unk5b0() = 0;
    virtual void unk5b8() = 0;
    virtual void unk5c0() = 0;
    virtual void unk5c8() = 0;
    virtual void unk5d0() = 0;
    virtual void unk5d8() = 0;
    virtual void unk5e0() = 0;
    virtual void unk5e8() = 0;
    virtual void unk5f0() = 0;
    virtual void unk5f8() = 0;
    virtual void unk600() = 0;
    virtual void unk608() = 0;
    virtual void unk610() = 0;
    virtual void unk618() = 0;
    virtual void unk620() = 0;
    virtual void unk628() = 0;
    virtual void unk630() = 0;
    virtual void unk638() = 0;
    virtual void unk640() = 0;
    virtual void unk648() = 0;
    virtual void unk650() = 0;
    virtual void unk658() = 0;
    virtual void unk660() = 0;
    virtual void unk668() = 0;
    virtual void unk670() = 0;
    virtual void unk678() = 0;
    virtual void unk680() = 0;
    virtual void unk688() = 0;
    virtual void unk690() = 0;
    virtual void unk698() = 0;
    virtual void unk6a0() = 0;
    virtual void unk6a8() = 0;
    virtual void unk6b0() = 0;
    virtual void unk6b8() = 0;
    virtual void unk6c0() = 0;
    virtual void unk6c8() = 0;
    virtual void unk6d0() = 0;
    virtual void unk6d8() = 0;
    virtual void unk6e0() = 0;
    virtual void unk6e8() = 0;
    virtual void unk6f0() = 0;
    virtual void unk6f8() = 0;
    virtual void unk700() = 0;
    virtual void unk708() = 0;
    virtual void unk710() = 0;
    virtual void unk718() = 0;
    virtual void unk720() = 0;
    virtual void unk728() = 0;
    virtual void unk730() = 0;
    virtual void unk738() = 0;
    virtual void unk740() = 0;
    virtual void unk748() = 0;
    virtual void unk750() = 0;
    virtual void unk758() = 0;
    virtual void unk760() = 0;
    virtual void unk768() = 0;
    virtual void unk770() = 0;
    virtual void unk778() = 0;
    virtual void unk780() = 0;
    virtual void unk788() = 0;
    virtual void unk790() = 0;
    virtual void unk798() = 0;
    virtual void unk7a0() = 0;
    virtual void unk7a8() = 0;
    virtual void unk7b0() = 0;
    virtual void unk7b8() = 0;
    virtual void unk7c0() = 0;
    virtual void unk7c8() = 0;
    virtual void unk7d0() = 0;
    virtual void unk7d8() = 0;
    virtual void unk7e0() = 0;
    virtual void unk7e8() = 0;
    virtual void unk7f0() = 0;
    virtual void unk7f8() = 0;
    virtual void unk800() = 0;
    virtual void unk808() = 0;
    virtual void unk810() = 0;
    virtual void unk818() = 0;
    virtual void unk820() = 0;
    virtual void unk828() = 0;
    virtual void unk830() = 0;
    virtual void unk838() = 0;
    virtual void unk840() = 0;
    virtual void unk848() = 0;
    virtual void unk850() = 0;
    virtual void unk858() = 0;
    virtual void unk860() = 0;
    virtual void unk868() = 0;
    virtual void unk870() = 0;
    virtual void unk878() = 0;
    virtual void unk880() = 0;
    virtual void unk888() = 0;
    virtual void unk890(bool enable) = 0;

    uint8_t fill08[0x12];
    uint8_t tag;
    uint8_t unk1b[0x115];
    uint32_t flags;
    uint8_t unk134[0x19c];
    uint32_t flags2;
    uint8_t unk2d4[0x2c];
    void* linked;
    uint8_t fill308[0x181];
    uint8_t flag489;
};

struct Target_140da99e0 {
    uint8_t unk00[0x24];
    uint8_t type;
    uint8_t unk25[0xbb];
    float value;
};

Object_140da99e0* FUN_140152c90(Owner_140da99e0* owner);
Target_140da99e0* FUN_140e2a710(void* linked);

void FUN_140da99e0(Owner_140da99e0* owner, uint8_t enable)
{
    Object_140da99e0* object = FUN_140152c90(owner);
    if (object == 0)
        return;
    Object_140da99e0* form = object->tag == 0x41 ? object : 0;
    if (form == 0)
        return;
    uint8_t flagBit = (uint8_t)(form->flags >> 28);
    if (flagBit & 1)
        form->unk890(true);
    void* linked = form->linked;
    if (linked != 0) {
        Target_140da99e0* target = FUN_140e2a710(linked);
        if (target != 0 && target->type == 0x1c) {
            uint8_t valueBit = (uint8_t)(form->flags2 >> 7);
            if (valueBit & 1)
                target->value = 0.3f;
            else
                target->value = 20.0f;
        }
    }
    if (enable) {
        (&form->flag489)[0] = 1;
        form->flags2 |= 0x10000000;
    } else {
        form->flags2 &= 0xefffffff;
    }
}
}   // namespace f4m_140da99e0

// @f4 0x140da9ab0
namespace f4m_140da9ab0 {
char* FUN_140152c90();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140da9ab0()
{
    char* result1 = FUN_140152c90();
    if (result1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((result1 + 0x1A));
        char* value3 = value2 == 0x41 ? result1 : 0;
        if (value3 != 0) {
            *reinterpret_cast<uint8_t*>((value3 + 0x489)) = 3;
        }
    }
}
}   // namespace f4m_140da9ab0
