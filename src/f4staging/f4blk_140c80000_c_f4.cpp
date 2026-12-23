// src/f4staging/f4blk_140c80000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140c8c030
namespace f4m_140c8c030 {
extern __declspec(thread) int DAT_146a8c9c0;  // thread-local allocation tag  // src: PDB 1.10.155

extern void* DAT_145a6b098;          // BSTEventSource<BGSActorCellEvent> pPlayerEventSource
extern void* DAT_1458cf080;          // TESDataHandler singleton
extern void* DAT_1458d0898;          // UI singleton
extern void* DAT_1459da110;          // ScriptedMusicState singleton
extern unsigned char DAT_143787f78[];  // CellSpaceListener
extern unsigned char DAT_143787f70[];  // PlayerOPMMgr::TheHotloadRefresher
extern unsigned char DAT_143787ea8[];  // MenuModeHandler::MenuListener
extern unsigned char DAT_143787f88[];  // CatPrefApplier
extern unsigned char DAT_1438cc980[];  // MemoryManager buffer
extern unsigned int DAT_1438cce00;     // MemoryManager init fence
extern void* DAT_143787cb8;            // CurrentRegionSounds table
extern unsigned int DAT_143787c9c;     // CurrentRegionSounds size
extern unsigned int DAT_143787ca0;     // CurrentRegionSounds free count
extern unsigned int DAT_143787ca4;     // CurrentRegionSounds last free count

extern "C" void FUN_140c30000(void* self, void* sink);
extern "C" void FUN_140c9fed0(void* self, void* sink);
extern "C" void FUN_140ca0070(void* self, void* sink);
extern "C" void FUN_1404367d0(void* self);
extern "C" void FUN_1404bd910(void* sink, bool add);
extern "C" void FUN_141b0f450(void* buffer, unsigned int* fence);
extern "C" void FUN_141b0f2e0(void* buffer, void* ptr, bool flag);

// One slot of the region-sound scatter table.  // src: PDB 1.10.155
struct RegionSoundEntry
{
    void* reserved;   // 0x00
    void* sound;      // 0x08
    void* pNext;      // 0x10
};

// The UI singleton's event-source block; the menu-mode source sits at +0xc8.  // src: PDB 1.10.155
struct UIMenuModeEvents
{
    char pad[0xc8];
    void* source;
};

// Saves the thread-local allocation tag on entry and restores it on exit.  // src: PDB 1.10.155
struct AllocationTagScope
{
    int saved;
    AllocationTagScope(int tag) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = tag; }
    ~AllocationTagScope() { DAT_146a8c9c0 = saved; }
};

// The scripted-music state object; vtable slot 0 releases the load-game sink.  // src: PDB 1.10.155
struct MusicStateSink
{
    virtual void Release(unsigned __int64);   // 0x00
};

namespace TESAudio {

// src: PC_PDB_2019 0x140c8c030
void KillSDM()
{
    AllocationTagScope tagScope(0x2f);

    FUN_140c30000(DAT_145a6b098, DAT_143787f78);
    FUN_140c9fed0(DAT_1458cf080, DAT_143787f70);

    RegionSoundEntry* table = (RegionSoundEntry*)DAT_143787cb8;
    unsigned int uiSize;
    if (table != nullptr)
    {
        uiSize = DAT_143787c9c;
        if (uiSize != 0)
        {
            void** cursor = &table->pNext;
            do
            {
                --uiSize;
                if (*cursor != nullptr)
                {
                    void* sound = cursor[-1];
                    if (sound != nullptr)
                    {
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                        FUN_141b0f2e0(DAT_1438cc980, sound, false);
                    }
                    *cursor = nullptr;
                }
                cursor += 3;
            } while (uiSize != 0);
            uiSize = DAT_143787c9c;
        }
    }
    else
    {
        uiSize = 0;
        DAT_143787c9c = 0;
    }
    DAT_143787ca0 = uiSize;
    DAT_143787ca4 = uiSize;

    FUN_140ca0070(&((UIMenuModeEvents*)DAT_1458d0898)->source, DAT_143787ea8);

    FUN_1404367d0(DAT_1459da110);
    void* musicState = DAT_1459da110;
    if (musicState != nullptr)
    {
        ((MusicStateSink*)musicState)->Release(0);
        DAT_1459da110 = nullptr;
    }

    FUN_1404bd910(DAT_143787f88, false);
}

}
}   // namespace f4m_140c8c030

// @f4 0x140c8c3b0
namespace f4m_140c8c3b0 {
class BSAudioManager {};
class BSAudio : public BSAudioManager {};
class PlayerCamera;
class BGSScene {
public:
    float CalcClosestActorDistSq() const;
};
class TESObjectREFR {
public:
    char pad[0xd0];
    NiPoint3 data;
    virtual BGSScene* GetCurrentScene() const;
};
struct SpeechPtr;

extern BSAudio& FUN_141ac9a70();
extern const NiPoint3& FUN_141acceb0(const BSAudioManager* self);
extern bool FUN_14124e7f0(const PlayerCamera* self, unsigned int auiState);

extern PlayerCamera* DAT_1458ceb28;
extern float DAT_143788060;
extern float DAT_143788048;
extern unsigned int DAT_145a6b070;
extern bool DAT_145a6b062;
extern BSSpinLock DAT_145a6b3e0;
struct SpeechArray : BSTArrayHeapAllocator, BSTArrayBase {
    template <class F> void ForEach_FUN_140c93000(const F& aFunctor, bool abAllowRemove);
};
extern SpeechArray DAT_145a6b3e8;

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template <class E> class BSTScatterTableScrapAllocator {
public:
    void* pScrapHeap;
};
template <class K, class V, class S, class H, class A, unsigned N> struct BSTScatterTableTraits {
    typedef A Allocator;
};
template <class Traits> class BSTScatterTableBase : public Traits::Allocator {
protected:
    BSTScatterTableBase(unsigned int auiCount);
    ~BSTScatterTableBase();
    unsigned int uiSize, uiFree, uiLastFree;
    void* pTerminator;
    void* pTable;
    template <class T> friend class BSTScrapHashMap;
public:
    bool GetAt(const BGSScene* const& key, float& value) const;
    void SetAt(const BGSScene* const& key, const float& value);
};
template <class T> class BSTScrapHashMap {
public:
    typedef BSTScatterTableEntry<const BGSScene*, float, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableBase<BSTScatterTableTraits<const BGSScene*, float, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<const BGSScene*>, BSTScatterTableScrapAllocator<Entry>, 8> > Table;
    explicit BSTScrapHashMap(unsigned int auiCount) : table(auiCount) {}
    void* policy;
    Table table;
};

namespace TESAudio {
namespace VoiceCategoryMgmt {
class DuckingModeManager {
public:
    void Update(unsigned int aVoiceCount);
    char pad[0x18];
};
}
}
extern TESAudio::VoiceCategoryMgmt::DuckingModeManager DAT_1437880d0, DAT_1437880e8, DAT_143788100, DAT_143788118;

namespace TESAudio {
// src: PC_PDB_2019 0x140c8c3b0
void UpdateVoiceCategories() {
    if (DAT_145a6b070 > 0 || !DAT_145a6b062)
        return;
    const NiPoint3& listenerFront = FUN_141acceb0(&FUN_141ac9a70());
    float voiceHighlightRadSq = DAT_143788060 * DAT_143788060;
    float sceneHighlightRadSq = DAT_143788048 * DAT_143788048;
    bool isDialogueCamActive = FUN_14124e7f0(DAT_1458ceb28, 12);
    unsigned int playerCount = 0;
    unsigned int semiDialogueCount = 0;
    unsigned int interestingCount = 0;
    unsigned int highlightCount = 0;
    BSAutoLock<BSSpinLock> lock(DAT_145a6b3e0);
    BSTScrapHashMap<float> sceneDistMap(DAT_145a6b3e8.size);
    auto getSceneDistSq = [&sceneDistMap](const BGSScene* apScene) -> float {
        float distSq;
        if (!sceneDistMap.table.GetAt(apScene, distSq)) {
            distSq = apScene->CalcClosestActorDistSq();
            sceneDistMap.table.SetAt(apScene, distSq);
        }
        return distSq;
    };
    auto interestingSceneCloseEnough = [&getSceneDistSq, &listenerFront, &sceneHighlightRadSq](TESObjectREFR* apRef) -> bool {
        const BGSScene* scene = apRef->GetCurrentScene();
        if (scene)
            return getSceneDistSq(scene) <= sceneHighlightRadSq;
        float dx = listenerFront.x - apRef->data.x, dy = listenerFront.y - apRef->data.y, dz = listenerFront.z - apRef->data.z;
        return dx * dx + dy * dy + dz * dz <= sceneHighlightRadSq;
    };
    DAT_145a6b3e8.ForEach_FUN_140c93000([&playerCount, &semiDialogueCount, &listenerFront, &voiceHighlightRadSq, &highlightCount,
                         &interestingSceneCloseEnough, &interestingCount, &getSceneDistSq, &isDialogueCamActive](TESObjectREFR* apRef, bool abSemiDialogue) -> int {
        if (abSemiDialogue) {
            ++semiDialogueCount;
            return 1;
        }
        float dx = listenerFront.x - apRef->data.x, dy = listenerFront.y - apRef->data.y, dz = listenerFront.z - apRef->data.z;
        if (dx * dx + dy * dy + dz * dz <= voiceHighlightRadSq)
            ++highlightCount;
        else if (interestingSceneCloseEnough(apRef))
            ++interestingCount;
        else if (getSceneDistSq(apRef->GetCurrentScene()) < 0.0f)
            ++playerCount;
        return isDialogueCamActive ? 1 : 0;
    }, true);
    DAT_1437880d0.Update(semiDialogueCount);
    DAT_143788118.Update(isDialogueCamActive ? 1 : 0);
    DAT_1437880e8.Update(interestingCount + playerCount);
    DAT_143788100.Update(highlightCount);
}
}
}   // namespace f4m_140c8c3b0
