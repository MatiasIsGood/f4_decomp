// src/f4staging/f4blk_1419b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <intrin.h>
#include <windows.h>
#include <Windows.h>

// @f4 0x1419b7150
namespace f4m_1419b7150 {
struct CriticalSection;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection*);

class hkbCharacter;
struct hkbEventQueueMap { char pad[0x10]; };

class hkbSharedEventQueue {
public:
    struct QueueEntry {
        char event[0x18];
        const hkbCharacter* m_character;
        int m_order;
        int m_pad;
    };
    QueueEntry* m_data;
    int m_size;
    int m_capacityAndFlags;
    CriticalSection* m_cs[1];
    void sortDeterministically(const hkbEventQueueMap& m);
};

extern unsigned __int64 FUN_1416dc990(const void* self, unsigned __int64 key, unsigned __int64 def);
extern void FUN_1419b7290(hkbSharedEventQueue::QueueEntry* arr, int d, int h, void* cmp);
extern char DAT_1419b7200;

// src: PC_PDB_2019 0x1419b7150
void hkbSharedEventQueue::sortDeterministically(const hkbEventQueueMap& m)
{
    EnterCriticalSection((CriticalSection*)&m_cs);
    const int n = m_size;
    for (int i = 0; i < n; i++) {
        const hkbCharacter* c = m_data[i].m_character;
        int o = (int)FUN_1416dc990(&m, (unsigned __int64)c, (unsigned __int64)-1);
        m_data[i].m_order = o;
    }
    if (n > 1)
        FUN_1419b7290(m_data, 0, n - 1, &DAT_1419b7200);
    LeaveCriticalSection((CriticalSection*)&m_cs);
}
}   // namespace f4m_1419b7150

// @f4 0x1419b7200
namespace f4m_1419b7200 {
struct Entry_1419b7200 { int index; unsigned char unknown[28]; int key; };

bool* FUN_1419b7200(bool* result, const Entry_1419b7200* left, const Entry_1419b7200* right)
{
    bool less; if (left->key != right->key) less = left->key < right->key; else less = left->index < right->index; *result = less;
    return result;
}
}   // namespace f4m_1419b7200

// @f4 0x1419b7290
namespace f4m_1419b7290 {
class hkbCharacter;

class hkbSharedEventQueue
{
public:
    struct QueueEntry
    {
        char m_event[0x18];
        hkbCharacter* m_character;
        int m_order;
        int m_pad;
    };
};

namespace hkAlgorithm
{
    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    // src: PC_PDB_2019 0x1419b7290
    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i, j;
        __declspec(align(16)) T str;
    begin:
        i = h;
        j = d;

        str = pArr[(d + h) >> 1];

        do
        {
            while (cmpLess(pArr[j], str)) { j++; }
            while (cmpLess(str, pArr[i])) { i--; }

            if (i >= j)
            {
                if (i != j)
                {
                    __declspec(align(16)) T zal;
                    T& pi = pArr[i];
                    T& pj = pArr[j];
                    zal = pi; pi = pj; pj = zal;
                }

                i--;
                j++;
            }
        } while (j <= i);

        if (d < i)
        {
            quickSortRecursive(pArr, d, i, cmpLess);
        }

        if (j < h)
        {
            d = j;
            goto begin;
        }
    }

    template void quickSortRecursive<hkbSharedEventQueue::QueueEntry, hkBool (*)(const hkbSharedEventQueue::QueueEntry&, const hkbSharedEventQueue::QueueEntry&)>(hkbSharedEventQueue::QueueEntry*, int, int, hkBool (*)(const hkbSharedEventQueue::QueueEntry&, const hkbSharedEventQueue::QueueEntry&));
}
}   // namespace f4m_1419b7290

// @f4 0x1419b7500
namespace f4m_1419b7500 {
struct HashSlot_1419b2cd0;
struct HashTable_1419b2cd0;

struct HashSlot_1419b7500
{
    uint32_t value;
};

struct HashTable_1419b7500
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_1419b2cd0*, void*, HashTable_1419b2cd0*, int, int);

HashSlot_1419b7500* FUN_1419b7500(HashTable_1419b7500* table, HashSlot_1419b7500* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(reinterpret_cast<HashSlot_1419b2cd0*>(slot), key, reinterpret_cast<HashTable_1419b2cd0*>(table), capacity, 0x28);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1419b7500

// @f4 0x1419b7550
namespace f4m_1419b7550 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x1419b7550
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkbEventPayload;
class hkbNode;

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    T* m_pntr;
};

class hkbEventBase
{
public:
    hkbEventBase() : m_id(-1) {}

    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEvent : public hkbEventBase
{
public:
    hkbEvent() : m_sender(0) {}

    const hkbNode* m_sender;
};

class hkbSharedEventQueue
{
public:
    struct QueueEntry
    {
        hkbEvent m_event;
        uint64_t unk18;
        uint64_t unk20;
    };
};

template void hkArrayBase<hkbSharedEventQueue::QueueEntry>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_1419b7550

// @f4 0x1419b7610
namespace f4m_1419b7610 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

namespace hkbSharedEventQueue
{
struct QueueEntry
{
    int m_key;
    int m_pad;
    unsigned __int64 m_time;
    unsigned __int64 m_data;
    unsigned __int64 m_remaining[2];

    QueueEntry() : m_key(-1), m_time(0), m_data(0) {}
};
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void setSize(int size);
};

// src: PC_PDB_2019 0x1419b7610
template <>
void hkArray<hkbSharedEventQueue::QueueEntry, hkContainerHeapAllocator>::setSize(int size)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(DAT_14382a4d0, this, newCapacity, sizeof(hkbSharedEventQueue::QueueEntry));
    }
    int count = size - m_size;
    hkbSharedEventQueue::QueueEntry* dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
    {
        new (dest + i) hkbSharedEventQueue::QueueEntry();
    }
    m_size = size;
}
}   // namespace f4m_1419b7610

// @f4 0x1419b76a0
namespace f4m_1419b76a0 {
// src: PC_PDB_2019 0x1419b76a0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkPointerMap_hkbCharacter_hkbGeneratorOutput_hkC_e742
{
    hkPointerMap_hkbCharacter_hkbGeneratorOutput_hkC_e742() : unk00(0), unk08(0), unk0C((uint32_t)0xffffffff) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkbSceneCharacters_SceneCharacterInfo_hk_7391
{
    hkArray_hkbSceneCharacters_SceneCharacterInfo_hk_7391() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkbSceneCharacters
{
public:
    hkbSceneCharacters();

    hkPointerMap_hkbCharacter_hkbGeneratorOutput_hkC_e742 m_characterOutputs;   // 00 hkPointerMap<hkbCharacter *,hkbGeneratorOutput *,hkContainerHeapAllocator>
    hkArray_hkbSceneCharacters_SceneCharacterInfo_hk_7391 m_characterInfos;   // 10 hkArray<hkbSceneCharacters::SceneCharacterInfo *,hkContainerHeapAllocator>
    bool m_isPhysicsUpdated;   // 20
};

hkbSceneCharacters::hkbSceneCharacters()
    : m_characterOutputs(), m_characterInfos(), m_isPhysicsUpdated(false)
{
}
}   // namespace f4m_1419b76a0

// @f4 0x1419b7a90
namespace f4m_1419b7a90 {
// src: PC_PDB_2019 0x1419b7a90
// hkbGenerateUtils::generateWithSceneModifiers (Havok/Behavior/Behavior/Utils/hkbGenerateUtils.cpp): generates every
// scene character's behavior graph, then applies the scene modifiers, inside a Havok timer list.

class hkbContext;
class hkbGeneratorOutput;
class hkbSceneModifier;
class hkbCharacter;

// src: Havok (hkMonitorStream, reduced: the timer list commands)
class hkMonitorStream;
// hkMonitorStream::m_instance
extern hkThreadLocalData<hkMonitorStream*> DAT_145b02f18;

class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        void setTime() { m_time0 = (unsigned int)__rdtsc(); }

        unsigned int m_time0;
    };

    struct TimerBeginListCommand : public TimerCommand
    {
        const char* m_nameOfFirstSplit;
    };

    static hkMonitorStream& getInstance() { return *DAT_145b02f18.getData(); }

    char* getEnd() { return m_end; }
    void setEnd(char* ptr) { m_end = ptr; }
    bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    // HK_TIMER_BEGIN_LIST
    void timerBeginList(const char* commandAndName, const char* nameOfFirstSplit)
    {
        if (memoryAvailable())
        {
            TimerBeginListCommand* h = reinterpret_cast<TimerBeginListCommand*>(getEnd());
            h->m_commandAndMonitor = commandAndName;
            h->m_nameOfFirstSplit = nameOfFirstSplit;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    // HK_TIMER_SPLIT_LIST / HK_TIMER_END_LIST
    void timerCommand(const char* commandAndName)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = commandAndName;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    char* m_start;              // 00
    char* m_end;                // 08
    char* m_capacity;           // 10
    char* m_capacityMinus16;    // 18
};

// src: PC_PDB_2019 (hkbBehaviorGraph, reduced)
class hkbBehaviorGraph
{
public:
    void generate(const hkbContext& context, hkbGeneratorOutput& output, bool setCharacterPose = false,
                  float timeOffset = 0.0f, bool doUpdateActiveNodesForEnable = false);
};

// src: PC_PDB_2019 (hkbSceneCharacters)
struct hkbSceneCharacters
{
    struct SceneCharacterInfo
    {
        hkbCharacter* m_character;          // 00
        hkbGeneratorOutput* m_output;       // 08
        hkbContext* m_context;              // 10
    };

    hkPointerMap<hkbCharacter*, hkbGeneratorOutput*, hkContainerHeapAllocator> m_characterOutputs;   // 00
    hkArray<SceneCharacterInfo*, hkContainerHeapAllocator> m_characterInfos;                         // 10
    hkBool m_isPhysicsUpdated;                                                                       // 20
};

class hkbSceneModifierUtils
{
public:
    static void applySceneModifiers(hkbSceneCharacters& sceneCharacters, hkbSceneModifier** sceneModifiers,
                                    int numSceneModifiers, float timestep);
};

class hkbGenerateUtils
{
public:
    static void generateWithSceneModifiers(hkbSceneCharacters& sceneCharacters, hkbSceneModifier** sceneModifiers,
                                           int numSceneModifier, float timestep);
};

void hkbGenerateUtils::generateWithSceneModifiers(hkbSceneCharacters& sceneCharacters, hkbSceneModifier** sceneModifiers,
                                                  int numSceneModifier, float timestep)
{
    hkMonitorStream::getInstance().timerBeginList("LtgenerateWithSceneModifiers", "Stgenerate");

    for (int i = 0; i < sceneCharacters.m_characterInfos.getSize(); i++)
    {
        hkbSceneCharacters::SceneCharacterInfo* info = sceneCharacters.m_characterInfos[i];
        // hkbCharacter::m_behaviorGraph
        hkbBehaviorGraph* behaviorGraph = *reinterpret_cast<hkbBehaviorGraph**>(reinterpret_cast<char*>(info->m_character) + 0x80);
        behaviorGraph->generate(*info->m_context, *info->m_output);
    }

    hkMonitorStream::getInstance().timerCommand("StapplySceneModifiers");

    hkbSceneModifierUtils::applySceneModifiers(sceneCharacters, sceneModifiers, numSceneModifier, timestep);

    hkMonitorStream::getInstance().timerCommand("lt");
}
}   // namespace f4m_1419b7a90

// @f4 0x1419b7c00
namespace f4m_1419b7c00 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    const char* m10; // +0x10
    unsigned char m18; // +0x18
};


extern int DAT_145b02f18;
void* FUN_1419b76d0(void*, void*, void*, int);
void* FUN_1419b8770(void*, void*, int, float);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void FUN_1419b7c00(void* apArg1, void* apArg2, void* apArg3, void* apArg4, int apArg5, float apArg6)
{
    Object* result = (Object*)TlsGetValue(DAT_145b02f18);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "LtgenerateMultiThreadedWithSceneModifiers ";
        value2->m10 = "StgenerateMultiThreading";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m18;
    }
    FUN_1419b76d0(apArg1, apArg2, apArg3, 0);
    Object* result3 = (Object*)TlsGetValue(DAT_145b02f18);
    if ((void*)result3->m8 < (void*)result3->m18)
    {
        Object2* value5 = result3->m8;
        result3->m8->m0 = "StapplySceneModifiers";
        value5->m8 = (int)__rdtsc();
        result3->m8 = (Object2*)&value5->m10;
    }
    FUN_1419b8770(apArg1, apArg4, apArg5, apArg6);
    Object* result5 = (Object*)TlsGetValue(DAT_145b02f18);
    if ((void*)result5->m8 < (void*)result5->m18)
    {
        Object2* value8 = result5->m8;
        result5->m8->m0 = "lt";
        value8->m8 = (int)__rdtsc();
        result5->m8 = (Object2*)&value8->m10;
    }
}
}   // namespace f4m_1419b7c00

// @f4 0x1419b7d10
namespace f4m_1419b7d10 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_1419b7d10 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* FUN_141506f20(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return FUN_141506f20(numBytes);
    }
};

extern DWORD DAT_145b02960;  // TLS slot of the memory router  src: reasoned

void* FUN_1419b7d10(int count)
{
    hkLifoAllocator_1419b7d10* stack = (hkLifoAllocator_1419b7d10*)TlsGetValue(DAT_145b02960);
    return stack->fastBlockAlloc(count * 96);
}
}   // namespace f4m_1419b7d10

// @f4 0x1419b7d60
namespace f4m_1419b7d60 {
struct hkLifoAllocator_1419b7d60;
void FUN_141507190(hkLifoAllocator_1419b7d60* self, void* p, int numBytes);

struct hkLifoAllocator_1419b7d60 {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;


    void fastBlockFree(char* p, int numBytes) {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && p + rounded == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
            return;
        }
        FUN_141507190(this, p, rounded);
    }
};

struct hkLifoAllocator_1419b7d60;
void FUN_141507190(hkLifoAllocator_1419b7d60* self, void* p, int numBytes);  // src: reasoned

extern DWORD DAT_145b02960;  // src: reasoned

struct hkbGeneratorOutput_1419b7d60 { char d[96]; };

// src: PC_PDB_2019 0x1419b7d60
void FUN_1419b7d60(hkbGeneratorOutput_1419b7d60* ptr, int n) {
    int bytes = (n * 96 + 127) & ~127;
    hkLifoAllocator_1419b7d60* stack = (hkLifoAllocator_1419b7d60*)TlsGetValue(DAT_145b02960);
    stack->fastBlockFree((char*)ptr, bytes);
}
}   // namespace f4m_1419b7d60

// @f4 0x1419b7e20
namespace f4m_1419b7e20 {
extern DWORD DAT_145b02960;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};

namespace hkbBehaviorGraph
{
    class GenerateWorkingData
    {
        char data[96];
    };
}

// src: PC_PDB_2019 0x1419b7e20
template <>
hkLocalBuffer<hkbBehaviorGraph::GenerateWorkingData>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int numBytes = (capacity * static_cast<int>(sizeof(hkbBehaviorGraph::GenerateWorkingData)) + 127) & ~127;
    m_data = reinterpret_cast<hkbBehaviorGraph::GenerateWorkingData*>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace f4m_1419b7e20

// @f4 0x1419b7ea0
namespace f4m_1419b7ea0 {
extern DWORD DAT_145b02960;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);

public:
    void blockFree(void* p, int numBytes)
    {
        int alignedSize = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize &&
            static_cast<char*>(p) + alignedSize == m_cur &&
            m_firstNonLifoEnd != p)
            m_cur = static_cast<char*>(p);
        else
            slowBlockFree(p, alignedSize);
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    ~hkLocalBuffer();
};

namespace hkbBehaviorGraph
{
    class GenerateWorkingData
    {
        char data[96];
    };
}

// src: PC_PDB_2019 0x1419b7ea0
template <>
hkLocalBuffer<hkbBehaviorGraph::GenerateWorkingData>::~hkLocalBuffer()
{
    int numBytes = (m_size * static_cast<int>(sizeof(hkbBehaviorGraph::GenerateWorkingData)) + 127) & ~127;
    hkbBehaviorGraph::GenerateWorkingData* p = m_data;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    allocator->blockFree(p, numBytes);
}
}   // namespace f4m_1419b7ea0

// @f4 0x1419b7f90
namespace f4m_1419b7f90 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

extern unsigned char DAT_142de8b50[];

Object* FUN_1419b7f90(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142de8b50;
    return apArg1;
}
}   // namespace f4m_1419b7f90

// @f4 0x1419b7fc0
namespace f4m_1419b7fc0 {
// src: PC_PDB_2019 0x1419b7fc0

template<class T>
class hkArray
{
public:
    int getSize() const
    {
        return m_size;
    }

private:
    T *m_data;       // 0x00
    int m_size;      // 0x08
    int m_capacity;  // 0x0c
};

struct hkbSceneCharacters
{
public:
    int getNumCharacters() const
    {
        return m_characterInfos.getSize();
    }

private:
    __int64 m_characterOutputsKey;    // 0x00
    __int64 m_characterOutputsValue;  // 0x08
    hkArray<void *> m_characterInfos; // 0x10
};

class hkbAttachmentManager
{
public:
    void update(float timestep, hkbSceneCharacters &sceneCharacters, bool bSomething);
};

class hkbAttachmentSceneModifier
{
public:
    virtual void modify(hkbSceneCharacters &sceneCharacters, float timestep);

private:
    __int64 m_unknown08;                       // 0x08
    hkbAttachmentManager *m_attachmentManager; // 0x10
};

void hkbAttachmentSceneModifier::modify(hkbSceneCharacters &sceneCharacters, float timestep)
{
    if (m_attachmentManager && timestep > 0.0f && sceneCharacters.getNumCharacters() > 0)
        return m_attachmentManager->update(timestep, sceneCharacters, false);
}
}   // namespace f4m_1419b7fc0

// @f4 0x1419b7ff0
namespace f4m_1419b7ff0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

extern unsigned char DAT_142de8b80[];

Object* FUN_1419b7ff0(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142de8b80;
    return apArg1;
}
}   // namespace f4m_1419b7ff0
