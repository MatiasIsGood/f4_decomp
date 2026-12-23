// src/f4staging/f4blk_140430000_1_f5_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <string.h>

// @f4 0x140431d00
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_140431d00 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140431d00 (TESObjectREFR_Animation.obj)
// Pooled sentinel and globals the retail listing reads.
extern float DAT_142c4b1f4;
extern uint64_t DAT_1436eac00;
extern BSFixedString DAT_1458d4e68;

// src: Gamebryo 2.6 NiTextKey (FO4 PDB offsets: m_fTime 0x0, m_kText 0x8, stride 0x10)
class NiTextKey
{
public:
    float m_fTime;
    unsigned char pad_0004[4];
    BSFixedString m_kText;
};

// src: Gamebryo 2.6 NiTextKeyExtraData (FO4 PDB offsets: m_uiNumKeys 0x18, m_pKeys 0x20)
class NiTextKeyExtraData
{
public:
    unsigned char pad_0000[0x18];
    unsigned int m_uiNumKeys;
    unsigned char pad_001c[4];
    NiTextKey* m_pkKeys;
};

class NiTimeController
{
public:
    enum CycleType
    {
        CYCLE_NONE = 0,
        CYCLE_LOOP = 1,
        CYCLE_REVERSE = 2,
        CYCLE_CLAMP = 3
    };
};

// src: PC_PDB_2019 NiControllerSequence (fields at their PDB offsets)
class NiControllerSequence
{
public:
    enum AnimState
    {
        INACTIVE = 0,
        ACTIVE = 1
    };

    unsigned char pad_0000[0x38];
    NiTextKeyExtraData* m_spTextKeys;
    NiTimeController::CycleType m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    unsigned char pad_005c[4];
    void* m_pkOwner;
    AnimState m_eState;
    float m_fOffset;
    float m_fStartTime;
};

// src: PC_PDB_2019 NiAVObject (m_kWorld.m_Translate at 0xa0, m_uFlags.Flags at 0x108;
// GetObjectByName is virtual slot 46, as in Gamebryo 2.6 NiAVObject)
class NiAVObject
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual NiAVObject* GetObjectByName(const BSFixedString& kName);

    unsigned char pad_0008[0x98];
    NiPoint3 kWorldPosition;
    unsigned char pad_00ac[0x5c];
    unsigned long long m_uFlags;
};

class TESObjectREFR
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual NiAVObject* Get3D() const;
};

class BGSSoundDescriptorForm;

class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    virtual void d00();
    unsigned char pad_0008[0x18];
};

class TESFormBase
{
public:
    virtual void f00();
    unsigned char pad_0008[0x18];
};

class BGSSoundDescriptorForm : public TESFormBase, public BSISoundDescriptor
{
};

class BSSoundHandle
{
public:
    BSSoundHandle() : soundID(0xffffffff), assumeSuccess(false), state(0) {}

    void SetObjectToFollow(NiAVObject* object);
    bool Play();

    unsigned int soundID;
    bool assumeSuccess;
    signed char state;
};

class BSAudioManager
{
public:
    float GetListenerDistance(const NiPoint3& location) const;
    bool GetSoundHandle(BSSoundHandle& handle, const BSISoundDescriptor& descriptor, float distance, unsigned int flags, BSISoundDescriptor::ExtraResolutionData* extra);
};

BSAudioManager* FUN_141ac9a70();

namespace BGSAudio
{
BGSSoundDescriptorForm* GetSoundDescriptor(const char* name);
}

namespace TESAudio
{
bool SoundDistanceTest(const BGSSoundDescriptorForm& descriptor, const TESObjectREFR& source, const NiPoint3* position);
}

namespace
{

// Plays the sounds named by a sequence's text keys whose times were crossed
// since the last scaled time, and reports whether the sequence has finished.
bool PlaySequenceSounds(NiControllerSequence* apSequence, TESObjectREFR* apRef)
{
    bool bDone = false;
    bool bReverse = false;

    if (apSequence != nullptr && apSequence->m_eState == NiControllerSequence::ACTIVE)
    {
        NiAVObject* pkObject = apRef != nullptr ? apRef->Get3D() : nullptr;
        float fStartTime = apSequence->m_fStartTime;
        float fInvalidTime = DAT_142c4b1f4;
        float fLastScaledTime = apSequence->m_fLastScaledTime;

        if (fStartTime != fInvalidTime && fLastScaledTime != fInvalidTime && fStartTime != fLastScaledTime && pkObject != nullptr)
        {
            bReverse = fStartTime > fLastScaledTime;

            NiTextKeyExtraData* pkTextKeys = apSequence->m_spTextKeys;
            unsigned int uiNumKeys = 0;
            NiTextKey* pkKeys;
            if (pkTextKeys != nullptr)
            {
                uiNumKeys = pkTextKeys->m_uiNumKeys;
                pkKeys = pkTextKeys->m_pkKeys;
            }
            else
            {
                pkKeys = nullptr;
            }
            for (unsigned int uiKey = 0; uiKey < uiNumKeys; ++uiKey)
            {
                float fKeyTime = pkKeys[uiKey].m_fTime;
                const BSFixedString& kText = pkKeys[uiKey].m_kText;

                if (bReverse)
                {
                    if (fKeyTime <= fStartTime && fKeyTime > fLastScaledTime)
                        continue;
                }
                else
                {
                    if (fKeyTime < fStartTime || fKeyTime >= fLastScaledTime)
                        continue;
                }

                if (kText.QLength() <= DAT_1436eac00)
                    continue;
                if (_strnicmp(kText.QString(), "Sound: ", DAT_1436eac00) != 0)
                    continue;

                uint64_t uiBufferSize = kText.QLength() + 1 - DAT_1436eac00;
                MemoryManager::AutoScrapBuffer kBuffer(uiBufferSize, 8);
                char* pcBuffer = static_cast<char*>(kBuffer.pPtr);
                const char* pcText = kText.QString();
                strcpy_s(pcBuffer, uiBufferSize, pcText + DAT_1436eac00);

                char* pcContext = nullptr;
                char* pcSoundName = strtok_s(pcBuffer, " \t\r\n", &pcContext);
                char* pcNodeName;
                if (pcSoundName != nullptr)
                    pcNodeName = strtok_s(nullptr, " \t\r\n", &pcContext);
                else
                    pcNodeName = nullptr;

                BGSSoundDescriptorForm* pkDescriptor = BGSAudio::GetSoundDescriptor(pcSoundName);
                if (pkDescriptor != nullptr)
                {
                    NiAVObject* pkFoundObject = pcNodeName != nullptr ? pkObject->GetObjectByName(BSFixedString(pcNodeName)) : pkObject->GetObjectByName(DAT_1458d4e68);

                    if (pkFoundObject == nullptr)
                        pkFoundObject = pkObject;

                    if (TESAudio::SoundDistanceTest(*pkDescriptor, *apRef, &pkFoundObject->kWorldPosition))
                    {
                        pkFoundObject->m_uFlags |= 0x2000000000000ULL;
                        if (pkFoundObject != pkObject)
                            pkObject->m_uFlags |= 0x2000000000000ULL;

                        BSSoundHandle kSoundHandle;
                        float fDistance = FUN_141ac9a70()->GetListenerDistance(pkFoundObject->kWorldPosition);
                        FUN_141ac9a70()->GetSoundHandle(kSoundHandle, *pkDescriptor, fDistance, 0x10, nullptr);
                        kSoundHandle.SetObjectToFollow(pkFoundObject);
                        kSoundHandle.Play();
                    }
                }
            }
        }

        if (apSequence->m_eCycleType != NiTimeController::CYCLE_NONE)
        {
            bDone = true;
            if (fInvalidTime == apSequence->m_fOffset)
                bDone = false;
            else if (apSequence->m_fLastScaledTime < apSequence->m_fEndKeyTime)
                bDone = false;
        }
    }
    return bDone;
}

} // namespace
}   // namespace f4m_140431d00
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
