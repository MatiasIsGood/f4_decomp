// src/f4staging/f4blk_140c80000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <cstdint>
#include "BSTArray.h"

// @f4 0x140c8ed70
namespace f4m_140c8ed70 {
class BSISoundCategory;

class BSSoundCategoryHandle
{
public:
    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void Pause(bool abImmediate, uint16_t aFadeMS);
    void Unpause(bool abImmediate, uint16_t aFadeMS);

    uint32_t handle;
    uint32_t pad;
};

namespace BSAudioUtil { uint16_t ClampFadeTimeMS(uint32_t aFadeMS); }

extern bool DAT_145a6b062;       // ESMLoaded
extern int DAT_145a6b0d0;        // AllAudioPauseCount
extern BSSpinLock DAT_145a6b3b0; // AllAudioPauseLock

char* FUN_14082fc20() throw();

class TESAudio
{
public:
    static void PauseUnpauseAllAudio(bool abPause, unsigned int aFadeMS);
};

// src: PC_PDB_2019 0x140c8ed70
void TESAudio::PauseUnpauseAllAudio(bool abPause, unsigned int aFadeMS)
{
    uint16_t fade = BSAudioUtil::ClampFadeTimeMS(aFadeMS);
    BSAutoLock<BSSpinLock> guard(&DAT_145a6b3b0);
    int oldCount = DAT_145a6b0d0;
    DAT_145a6b0d0 += abPause ? 1 : -1;
    if (DAT_145a6b062)
    {
        if (oldCount == 1)
        {
            if (DAT_145a6b0d0 == 0)
            {
                char* owner = FUN_14082fc20();
                if (owner)
                {
                    BSISoundCategory* cat = (BSISoundCategory*)(owner + 0x30);
                    if (cat)
                    {
                        BSSoundCategoryHandle h(cat);
                        h.Unpause(false, fade);
                    }
                }
            }
        }
        else if (oldCount == 0 && DAT_145a6b0d0 == 1)
        {
            char* owner = FUN_14082fc20();
            if (owner)
            {
                BSISoundCategory* cat = (BSISoundCategory*)(owner + 0x30);
                if (cat)
                {
                    BSSoundCategoryHandle h(cat);
                    h.Pause(false, fade);
                }
            }
        }
    }
}
}   // namespace f4m_140c8ed70

// @f4 0x140c8eed0
namespace f4m_140c8eed0 {
struct TESLoadGameEvent {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacity;
    uint32_t pad04;
    union {
        void* heapData;
        uint8_t inlineData[0x10];
    };

    void* GetData() {
        return (capacity & 0x80000000) ? static_cast<void*>(inlineData) : heapData;
    }
};

extern "C" void FUN_141b10fc0(void*);

struct SmallArrBase {
    BSTSmallArrayHeapAllocatorCore alloc;
    BSTArrayBase base;

    void Clear() {
        if (alloc.GetData()) {
            alloc.Deallocate();
            base.size = 0;
        }
    }
    ~SmallArrBase() {
        Clear();
        FUN_141b10fc0(&base);
    }
};

extern void* DAT_1459da110;

struct SingletonClear {
    ~SingletonClear() {
        DAT_1459da110 = nullptr;
    }
};

namespace TESAudio {
    class ScriptedMusicState : public SingletonClear, public BSTEventSink<TESLoadGameEvent> {
    public:
        virtual ~ScriptedMusicState();

        uint64_t pad08;
        SmallArrBase arr10;
    };

    ScriptedMusicState::~ScriptedMusicState() {
        arr10.Clear();
    }
}
}   // namespace f4m_140c8eed0
