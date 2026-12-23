// src/f4staging/f4blk_140c90000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140c9cb80
namespace f4m_140c9cb80 {
// Files the thread's allocations under a memory context for its scope.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPreviousContext; }

    uint32_t uiPreviousContext;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // Frees the buffer and empties the array.
    void Clear()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSIReverbType, BSISoundCategory: interfaces)
class BSIReverbType
{
public:
    void* pVTable;
};

class BSISoundCategory
{
public:
    void* pVTable;
};

class BSISoundOutputModel;

// src: PC_PDB_2019 (BGSReverbParameters: its BSIReverbType at 0x20)
class BGSReverbParameters
{
public:
    char cFormData[0x20];
    BSIReverbType kReverbType;   // 0x20
};

// src: PC_PDB_2019 (BGSSoundCategory: its BSISoundCategory at 0x30)
class BGSSoundCategory
{
public:
    char cFormData[0x30];
    BSISoundCategory kSoundCategory;   // 0x30
};

// src: PC_PDB_2019 (BSAudioManager)
class BSAudioManager
{
public:
    void SetSpeedOfSound(float afSpeed);
    void ApplyReverbType(unsigned char aeType, const BSIReverbType* apReverb, unsigned __int64 auiFadeTime);
};

// src: PC_PDB_2019 (BSSoundCategoryHandle)
class BSSoundCategoryHandle
{
public:
    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void Pause(bool abPause, unsigned short ausFadeTime);

    BSISoundCategory* pCategory;
};

// Not in the shared symbol map under their own names: BSAudioManager::QPlatformInstance,
// BGSAudio::QNonDialogVoiceSoundCategory and BGSAudio::QMasterSoundCategory.
BSAudioManager* FUN_141ac9a70();
BGSSoundCategory* FUN_14082fbc0();
BGSSoundCategory* FUN_14082fc20();

namespace BGSAudio
{
    float QPipboyRadioMinFrequency();
    BGSReverbParameters* QPlayerVoiceHelmetReverb();
    void RegisterAllKeywordMappings();
}

namespace TESAudio
{
    class ScriptedMusicState;

    void ApplyAllCategoryPrefSettings();
}

// TESObjectREFR_Events::UnregisterForLoadGame (not in the shared symbol map under its own name).
void FUN_1404367a0(TESAudio::ScriptedMusicState* apListener);

enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1,
};

template <class Event>
class BSTEventSource;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& akEvent, BSTEventSource<Event>* apSource);
};

template <class Event>
class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<Event>* apSink);
};

struct BGSHotloadCompletedEvent;

namespace MainStatus
{
    // src: PC_PDB_2019 (MainStatus::StageEvent)
    struct StageEvent
    {
        enum Stage
        {
            STAGE_DATA_LOADED = 2,
        };

        Stage eStage;
    };
}

// The lambda in TESAudio.cpp that handles each sound output model form.
class lambda_4d88665955b24f4419cc9141728c4f9c
{
};

// src: PC_PDB_2019 (TESDataHandler: the hotload event source)
class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>
{
public:
    // ForEachFormOfType<lambda_4d88665955b24f4419cc9141728c4f9c> (not in the shared symbol map under its own name).
    void FUN_140c93e40(unsigned int auiFormType, lambda_4d88665955b24f4419cc9141728c4f9c& arFunctor);
};

extern bool DAT_145a6b062;                                          // ESMLoaded
extern BSISoundCategory* DAT_145a6b0d8;                             // NonDialogSubCategory::pNonDialogVoiceCategory
extern BSTArray<BSISoundOutputModel*> DAT_145a6b118;                // PlayerOPMMgr::OPMArray
extern TESDataHandler* DAT_1458cf080;                               // TESDataHandler::pinstanceS
extern BSTEventSink<BGSHotloadCompletedEvent> DAT_143787f70;        // PlayerOPMMgr::TheHotloadRefresher
extern BSSpinLock DAT_145a6b3b0;                                    // AllAudioPauseLock
extern int DAT_145a6b0d0;                                           // AllAudioPauseCount
extern TESAudio::ScriptedMusicState* DAT_1459da110;                 // TESAudio::ScriptedMusicState::pinstanceS
extern void* DAT_145a6b0c8;                                         // pNoActivationSound

namespace
{
    void ScrubSettings();

    namespace MenuModeHandler
    {
        void InitSDM();
    }

    // src: PC_PDB_2019 (TESAudioInitialLoadListener)
    class TESAudioInitialLoadListener : public BSTEventSink<MainStatus::StageEvent>
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const MainStatus::StageEvent& akEvent, BSTEventSource<MainStatus::StageEvent>* apSource);
    };

    // Once the data files are loaded: sets up the audio from the default objects (radio speed, helmet reverb, keyword
    // mappings, category settings), gathers the output models, listens for hotloads, unpauses the master category if
    // the audio is paused and drops the music state's load-game registration.
    // src: PC_PDB_2019 0x140c9cb80
    BSEventNotifyControl TESAudioInitialLoadListener::ProcessEvent(const MainStatus::StageEvent& akEvent,
                                                                    BSTEventSource<MainStatus::StageEvent>* apSource)
    {
        ScopedMemoryContext kContext(0x2f);
        if (akEvent.eStage == MainStatus::StageEvent::STAGE_DATA_LOADED)
        {
            DAT_145a6b062 = true;
            FUN_141ac9a70()->SetSpeedOfSound(BGSAudio::QPipboyRadioMinFrequency());
            BGSSoundCategory* pNonDialog = FUN_14082fbc0();
            DAT_145a6b0d8 = pNonDialog ? &pNonDialog->kSoundCategory : 0;
            BGSReverbParameters* pReverb = BGSAudio::QPlayerVoiceHelmetReverb();
            FUN_141ac9a70()->ApplyReverbType(1, pReverb ? &pReverb->kReverbType : 0, 0);
            BGSAudio::RegisterAllKeywordMappings();
            ScrubSettings();
            TESAudio::ApplyAllCategoryPrefSettings();
            MenuModeHandler::InitSDM();
            DAT_145a6b118.Clear();
            lambda_4d88665955b24f4419cc9141728c4f9c kAddOutputModel;
            DAT_1458cf080->FUN_140c93e40(0x87, kAddOutputModel);
            DAT_1458cf080->RegisterSink(&DAT_143787f70);
            {
                BSAutoLock<BSSpinLock> kLock(DAT_145a6b3b0);
                if (DAT_145a6b0d0 > 0)
                {
                    BGSSoundCategory* pMaster = FUN_14082fc20();
                    if (pMaster)
                    {
                        BSISoundCategory* pMasterCategory = &pMaster->kSoundCategory;
                        if (pMasterCategory)
                        {
                            BSSoundCategoryHandle kHandle(pMasterCategory);
                            kHandle.Pause(false, 0);
                        }
                    }
                }
            }
            FUN_1404367a0(DAT_1459da110);
            DAT_145a6b0c8 = 0;
        }
        return BSEventNotifyControl_Continue;
    }
}
}   // namespace f4m_140c9cb80
