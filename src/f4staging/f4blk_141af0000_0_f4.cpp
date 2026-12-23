// src/f4staging/f4blk_141af0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x141af0360
namespace f4m_141af0360 {
void FUN_141b10d00(BSTArrayBase* apArray);
void FUN_141b10fc0(BSTArrayBase* apArray);
bool FUN_141b10d50(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& aFunctor, uint32_t auiCount, uint32_t auiItemSize);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray(uint32_t auiCount)
    {
        heap = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        size = 0;
        if (FUN_141b10d50(this, functor, auiCount, sizeof(T)) && auiCount)
        {
            T* pItems = (T*)data;
            for (uint32_t i = 0; i < auiCount; ++i)
                new (&pItems[i]) T();
            size = auiCount;
        }
    }
    ~BSScrapArray()
    {
        if (data)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    T& operator[](uint32_t auiIndex) { return ((T*)data)[auiIndex]; }
};

class BSSoundHandle
{
public:
    bool IsPlaying() const;
    bool FUN_141ac81f0();
    bool GetSoundType() { return FUN_141ac81f0(); }
    bool NonForwardingRelease(bool abImmediate);
    void CloneState(uint32_t auiSourceID);

    uint32_t uiID;
    bool bAssumeSuccess;
    uint8_t eState;
};

class BSISoundDescriptor
{
public:
    struct Resolution
    {
        void* data[11];
    };
};

class BSAudioManager
{
public:
    static BSAudioManager* FUN_141ac9a70();
    static BSAudioManager* QPlatformInstance() { return FUN_141ac9a70(); }
    bool GetSoundHandleFromResolution(BSSoundHandle& arHandle, const BSISoundDescriptor::Resolution& arResolution, uint32_t auiFlags);
};

struct BSMultisoundComponent
{
    BSISoundDescriptor::Resolution kResolution;
    BSSoundHandle hSound;
    bool bActive;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator
    {
        iterator(T* p) : pItem(p) {}
        bool operator!=(const iterator& r) const { return pItem != r.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        T* operator->() const { return pItem; }
        T& operator*() const { return *pItem; }
        T* pItem;
    };
    iterator begin() { T* p = 0; if (size) p = (T*)data; return iterator(p); }
    iterator end() { return iterator(!size ? 0 : (T*)data + size); }
    T& operator[](uint32_t auiIndex) { return ((T*)data)[auiIndex]; }
    T* GetBuffer() { return (T*)data; }
};

struct AttenEntry
{
    AttenEntry() : uiIndex(0), fAtten(0.0f) {}
    uint32_t uiIndex;
    float fAtten;
};

class BSMultisound;
void FUN_141af0590(BSScrapArray<AttenEntry>& arArray, const BSMultisound& arMultisound, float afDistance);
inline void GetSortedAttenArray(BSScrapArray<AttenEntry>& arArray, const BSMultisound& arMultisound, float afDistance)
{
    FUN_141af0590(arArray, arMultisound, afDistance);
}

class BSMultisound
{
public:
    bool Update(float afDistance);

    BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator> ComponentA;
    uint32_t uiMasterIndex;
    uint32_t uiUsageFlags;
};

// src: PC_PDB_2019 0x141af0360
bool BSMultisound::Update(float afDistance)
{
    bool bPlaying = false;
    for (BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::iterator it = ComponentA.begin(), end = ComponentA.end(); it != end; ++it)
    {
        bPlaying = it->hSound.GetSoundType();
        if (bPlaying)
            break;
    }

    if (afDistance >= 0.0f)
    {
        uint32_t uiCount = ComponentA.size;
        BSScrapArray<AttenEntry> currentAttenA(uiCount);
        GetSortedAttenArray(currentAttenA, *this, afDistance);

        for (uint32_t i = 0; i < uiCount; ++i)
        {
            BSMultisoundComponent& kComponent = ComponentA[currentAttenA[i].uiIndex];
            if (i >= 4 || currentAttenA[i].fAtten <= 0.0f)
            {
                if (kComponent.bActive && currentAttenA[i].uiIndex != uiMasterIndex)
                {
                    kComponent.hSound.NonForwardingRelease(true);
                    kComponent.bActive = false;
                }
            }
            else if (!kComponent.bActive)
            {
                BSAudioManager::QPlatformInstance()->GetSoundHandleFromResolution(kComponent.hSound, kComponent.kResolution, uiUsageFlags);
                kComponent.hSound.CloneState(ComponentA[uiMasterIndex].hSound.uiID);
                kComponent.bActive = true;
            }
        }

        uint32_t uiBest = currentAttenA[0].uiIndex;
        if (uiBest != uiMasterIndex && ComponentA.GetBuffer()[uiBest].hSound.IsPlaying())
            uiMasterIndex = uiBest;
    }
    return bPlaying;
}
}   // namespace f4m_141af0360

// @f4 0x141af0f20
namespace f4m_141af0f20 {
extern __declspec(thread) int32_t DAT_146a8c9c0;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    int32_t saved;
};

class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
    friend class BSNullImplAudioListener;
};

extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class BSNullImplAudioListener {
public:
    BSNullImplAudioListener() throw();
    static void* operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
    char pad[0x48];
};

class BSAudio {
public:
    virtual bool Init();
    BSNullImplAudioListener* pListener;
    char pad[4];
    bool bInit;
};

class BSNullImplAudio : public BSAudio {
public:
    virtual bool Init();
};

// src: PC_PDB_2019 0x141af0f20
bool BSNullImplAudio::Init()
{
    MemoryContextScope scope(0x2e);
    pListener = new BSNullImplAudioListener();
    bInit = true;
    return true;
}
}   // namespace f4m_141af0f20

// @f4 0x141af0fc0
namespace f4m_141af0fc0 {
typedef uint64_t vfunc_t(...);

class BSNullImplAudio;
class BSNullImplAudio {
public:
    virtual void Shutdown();
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141af0fc0
void BSNullImplAudio::Shutdown()
{
    uint8_t *self = (uint8_t *)this;
    uint64_t *v2;

    MemoryContextScope ctx0(0x2e);
    v2 = *(uint64_t **)(self + 8);
    self[0x14] = (uint8_t)0x0;
    if (v2 != (uint64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)*v2))(v2,1);
    }
    *(uint64_t *)(self + 8) = 0;
    return;
}
}   // namespace f4m_141af0fc0
