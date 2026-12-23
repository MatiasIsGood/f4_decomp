// src/f4staging/f4blk_141730000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141733510
namespace f4m_141733510 {
namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    explicit BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);
    const char* QString() const;

    BSStringPool::Entry* pData;
};

class hkbBehaviorGraph;
class hkbCharacter;

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
};

class hkaDefaultAnimationControl {
public:
    char pad00[0x10];
    float m_localTime;
};

class hkbClipGenerator {
public:
    virtual ~hkbClipGenerator();
    virtual void NodeSlot1();
    virtual void NodeSlot2();
    virtual void NodeSlot3();
    virtual void NodeSlot4();
    virtual void NodeSlot5();
    virtual void NodeSlot6();
    virtual void activate(const hkbContext& context);

    float getDurationLocalTime() const;

    char pad08[0x28];
    unsigned __int64 m_runtimeFlags;
    hkStringPtr m_name;
    char pad40[0x50];
    hkStringPtr m_animationName;
    char pad98[0x0c];
    float m_cropStartAmountLocalTime;
    char padA8[0x16];
    signed char m_mode;
    char padBF[0x11];
    hkaDefaultAnimationControl* m_animationControl;
    char padD8[0x68];
    float m_localTime;
    char pad144[0x0c];
    bool m_atEnd;
    bool m_ignoreStartTime;

    void RestorePlaybackTime(float time);

private:
    void computeBeginAndEndLocalTime(float time, float& begin, float& end,
                                    float& localTime, int& loops, bool& atEnd) const;
};

void FUN_1418acc70(hkbClipGenerator* clip, float time);

__forceinline void hkbClipGenerator::RestorePlaybackTime(float time)
{
    FUN_1418acc70(this, time);
    if (m_animationControl) {
        m_animationControl->m_localTime = m_localTime;
        m_atEnd = false;
        m_ignoreStartTime = true;
        float localTime = 0.0f;
        int loops = 0;
        bool atEnd = false;
        computeBeginAndEndLocalTime(0.0f, localTime, localTime, localTime, loops, atEnd);
        m_atEnd = atEnd;
    }
}

extern "C" const char DAT_142c4bb83[];

template <unsigned int N>
class BSStaticStringT {
public:
    BSStaticStringT() { state.pData = 0; state.uiLength = 0; }

    const char* c_str() const { return state.pData ? state.pData : DAT_142c4bb83; }

private:
    char buffer[N];
    struct {
        const char* pData;
        unsigned int uiLength;
    } state;
};

namespace BShkbUtils {
    struct RecursionParameters;
    void CreateBehaviorPrependedName(const hkbBehaviorGraph* behavior, const hkStringPtr& name,
                                     BSStaticStringT<260>& result);
}

namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

class ClipActivationListener {
public:
    virtual ~ClipActivationListener();
    virtual void ListenerSlot1();
    virtual void ListenerSlot2();
    virtual void ListenerSlot3();
    virtual hkBool activateClip(const hkbContext& context, hkbClipGenerator& clip);
};

extern "C" ClipActivationListener* DAT_145b06900;

struct ClipSaveDataStorage {
    BSFixedString animationName;
    union {
        unsigned int initialTime;
        float localTime;
    };

    ClipSaveDataStorage() : initialTime(0) {}
};

// Q14: The lookup assigns the playback time before the restore code reads it.
struct ClipSaveData : ClipSaveDataStorage {
    ClipSaveData& operator=(const ClipSaveData& other)
    {
        animationName = other.animationName;
        localTime = other.localTime;
        return *this;
    }
};

class ClipSaveMap {
public:
    struct Entry {
        BSFixedString key;
        ClipSaveData value;
        const Entry* next;
    };

    __forceinline bool GetAt(const BSFixedString& key, ClipSaveData& value) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key.pData), 0);
        const Entry* found = 0;
        if (entries) {
            const Entry* entry = &entries[static_cast<size_t>(capacity - 1) & crc];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool exists = found != 0;
        if (exists) {
            value = found->value;
        }
        return exists;
    }

private:
    char pad00[0x0c];
    unsigned int capacity;
    char pad10[8];
    const Entry* sentinel;
    char pad20[8];
    Entry* entries;
};

struct BehaviorSaveData {
    char pad00[8];
    const ClipSaveMap* clips;
};

struct SaveDataRestoreFunctor {
    virtual bool operator()(const hkbContext& context, float, hkbClipGenerator& clip,
                            BShkbUtils::RecursionParameters& parameters);

    const BehaviorSaveData* saveData;
};

// src: PC_PDB_2019 0x141733510
bool SaveDataRestoreFunctor::operator()(const hkbContext& context, float, hkbClipGenerator& clip,
                                        BShkbUtils::RecursionParameters&)
{
    BSStaticStringT<260> behaviorClipName;
    BShkbUtils::CreateBehaviorPrependedName(context.m_behavior, clip.m_name, behaviorClipName);
    BSFixedString key(behaviorClipName.c_str());
    ClipSaveData clipSaveData;

    if (saveData->clips->GetAt(key, clipSaveData)) {
        float localTime = clipSaveData.localTime;
        if (clip.m_runtimeFlags & 8) {
            clip.m_animationName = clipSaveData.animationName.QString();
            if (DAT_145b06900 && !DAT_145b06900->activateClip(context, clip)) {
                clip.m_runtimeFlags |= 0x10;
            } else {
                clip.activate(context);
            }
        }

        const float duration = clip.getDurationLocalTime();
        const float cropStart = clip.m_cropStartAmountLocalTime;
        if (localTime - cropStart > duration) {
            localTime = cropStart;
        }
        if (clip.m_mode != 2) {
            clip.RestorePlaybackTime(localTime);
        }
    }
    return true;
}
}   // namespace f4m_141733510

// @f4 0x141733850
namespace f4m_141733850 {
// src: PC_PDB_2019 0x141733850
// BSTObjectArena<BSTTuple<BSFixedString, float>>::Add: reserves a slot, copy-constructs the element into it and
// returns the new element's index.


class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);

    const char* pData;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTObjectArenaScrapAlloc
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(const T& arElem);

private:
    void* Reserve();

    uint8_t unk00[0x38];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Add(
    const BSTTuple<BSFixedString, float>& arElem)
{
    void* pSlot = Reserve();
    new (pSlot) BSTTuple<BSFixedString, float>(arElem);
    return uiSize - 1;
}
}   // namespace f4m_141733850

// @f4 0x1417338a0
namespace f4m_1417338a0 {
// src: PC_PDB_2019 0x1417338a0
// BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>>::Add: reserves a slot,
// copy-constructs the element into it and returns the new element's index.


class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);

    const char* pData;
};

namespace BShkbUtils
{
struct ClipGeneratorSaveData
{
    BSFixedString name;
    unsigned int value;
};
struct SavedPoseMatchingGenData
{
    unsigned int data[5];
};
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTObjectArenaScrapAlloc
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(const T& arElem);

private:
    void* Reserve();

    uint8_t unk00[0x38];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>, BSTObjectArenaScrapAlloc, 32>::Add(const BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>& arElem)
{
    void* pSlot = Reserve();
    new (pSlot) BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>(arElem);
    return uiSize - 1;
}
}   // namespace f4m_1417338a0

// @f4 0x141733940
namespace f4m_141733940 {
// src: PC_PDB_2019 0x141733940
// BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData>>::Add: reserves a slot,
// copy-constructs the element into it and returns the new element's index.


class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);

    const char* pData;
};

namespace BShkbUtils
{
struct SavedLookAtModifierBoneData;
}

class BSScrapArrayAllocator
{
};

template <class T, class Allocator>
class BSTArray
{
public:
    BSTArray(const BSTArray& arArray);

    void* data[4];
};

namespace BShkbUtils
{
struct SavedLookAtModifierData
{
    bool bFlag0;
    bool bFlag1;
    bool bFlag2;
    unsigned int uiValue;
    bool bFlag3;
    BSTArray<SavedLookAtModifierBoneData, BSScrapArrayAllocator> BonesA;
    BSTArray<SavedLookAtModifierBoneData, BSScrapArrayAllocator> BonesB;
};
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTObjectArenaScrapAlloc
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(const T& arElem);

private:
    void* Reserve();

    uint8_t unk00[0x38];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData>, BSTObjectArenaScrapAlloc, 32>::Add(const BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData>& arElem)
{
    void* pSlot = Reserve();
    new (pSlot) BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData>(arElem);
    return uiSize - 1;
}
}   // namespace f4m_141733940

// @f4 0x1417339c0
namespace f4m_1417339c0 {
// src: PC_PDB_2019 0x1417339c0
// BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedPoseMatchingGenData>>::Add: reserves a slot,
// copy-constructs the element into it and returns the new element's index.


class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);

    const char* pData;
};

namespace BShkbUtils
{
struct ClipGeneratorSaveData
{
    BSFixedString name;
    unsigned int value;
};
struct SavedPoseMatchingGenData
{
    unsigned int data[5];
};
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTObjectArenaScrapAlloc
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(const T& arElem);

private:
    void* Reserve();

    uint8_t unk00[0x38];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedPoseMatchingGenData>, BSTObjectArenaScrapAlloc, 32>::Add(const BSTTuple<BSFixedString, BShkbUtils::SavedPoseMatchingGenData>& arElem)
{
    void* pSlot = Reserve();
    new (pSlot) BSTTuple<BSFixedString, BShkbUtils::SavedPoseMatchingGenData>(arElem);
    return uiSize - 1;
}
}   // namespace f4m_1417339c0

// @f4 0x141733ab0
namespace f4m_141733ab0 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);
    const char* pString;
};

template <class K, class V>
struct BSTTuple
{
    K First;
    V Second;
};

struct BSTObjectArenaScrapAlloc
{
public:
    void* pHeap;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    unsigned int Add(const T& arElem);

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

private:
    void* Reserve();
};

// src: PC_PDB_2019 0x141733ab0
template <>
unsigned int BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Add(const BSTTuple<BSFixedString, bool>& arElem)
{
    typedef BSTTuple<BSFixedString, bool> T;
    new (Reserve()) T(arElem);
    return Size - 1;
}
}   // namespace f4m_141733ab0
