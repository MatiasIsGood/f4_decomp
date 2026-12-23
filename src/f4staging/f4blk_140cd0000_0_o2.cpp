// src/f4staging/f4blk_140cd0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x140cd0010
namespace f4m_140cd0010 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_140c2c9e0(void*, int);

void* FUN_140cd0010(void* apArg1, int apArg2)
{
    FUN_140c2c9e0((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140cd0010

// @f4 0x140cd0070
namespace f4m_140cd0070 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_140ccbc70(void*, void*, unsigned char);
void* FUN_140ccefd0(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140cd0070(Object* apArg1, int apArg2)
{
    int tmp;
    FUN_140ccbc70(&apArg1->m8, &tmp, 1);
    FUN_140ccefd0(&apArg1->m8);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140cd0070

// @f4 0x140cd00f0
namespace f4m_140cd00f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140cc3800(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140cd00f0(void* apArg1, int apArg2)
{
    FUN_140cc3800(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140cd00f0

// @f4 0x140cd0150
namespace f4m_140cd0150 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace Workshop {
    struct ItemDestroyedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemDestroyedEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::ItemDestroyedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVWorkshopListener@?A0x1850241f@@; in an anonymous namespace in the original)
class WorkshopListener : public BSTEventSink<Workshop::ItemDestroyedEvent> {
public:
    virtual ~WorkshopListener() {}
};

// src: RTTI (slot 0 of WorkshopListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(WorkshopListener* object, unsigned int flags)
{
    object->WorkshopListener::~WorkshopListener();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140cd0150

// @f4 0x140cd01a0
namespace f4m_140cd01a0 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct RangeInfo
{
    RangeInfo()
    {
        LastTransLoc.x = DAT_145c08da0;
        LastTransLoc.y = DAT_145c08da4;
        LastTransLoc.z = DAT_145c08da8;
        LastRcvrLoc.x = DAT_145c08da0;
        LastRcvrLoc.y = DAT_145c08da4;
        (&LastRcvrLoc.z)[0] = DAT_145c08da8;
        (&spPathMessageQueue)[0] = 0;
        LastTransParent = 0;
        LastRcvrParent = 0;
        LastRange = 3.402823466e+38f;
        fSignalLevel = 0.0f;
        fNextCheckCountdown = 0.0f;
        BestRange = 3.402823466e+38f;
        BestSignalLevel = 0.0f;
        BestInOuterRadius = false;
        IsSynced = false;
        bInOuterRadius = false;
        CurrentInteriorCanReceive = false;
    }

    NiPoint3 LastTransLoc;
    NiPoint3 LastRcvrLoc;
    void* spPathMessageQueue;
    unsigned int LastTransParent;
    unsigned int LastRcvrParent;
    float LastRange;
    float fSignalLevel;
    float fNextCheckCountdown;
    float BestRange;
    float BestSignalLevel;
    bool BestInOuterRadius;
    bool IsSynced;
    bool bInOuterRadius;
    bool CurrentInteriorCanReceive;
};

class StaticObjectCache
{
public:
    unsigned int FUN_140cd1570() const;
    RangeInfo* FUN_140cd01a0() const;

    mutable RangeInfo ObjectCache[256];
    mutable unsigned char ObjectStatus[32];
    mutable int iOverflowCount;
};

RangeInfo* StaticObjectCache::FUN_140cd01a0() const
{
    int index = FUN_140cd1570();
    if (index != -1)
    {
        RangeInfo* p = new (&ObjectCache[(unsigned int)index]) RangeInfo();
        unsigned char bit = index & 7;
        index = (unsigned int)index >> 3;
        ObjectStatus[index] |= (unsigned char)(1 << (7 - bit));
        return p;
    }
    RangeInfo* p = new (MemoryManager::Instance().Allocate(sizeof(RangeInfo), 0, false)) RangeInfo();
    iOverflowCount++;
    return p;
}
}   // namespace f4m_140cd01a0

// @f4 0x140cd0320
namespace f4m_140cd0320 {
extern unsigned int DAT_1437896e0;      // scatter table end markers
extern unsigned int DAT_1437896e4;
extern unsigned int DAT_143784f0c;
extern unsigned int DAT_1437896e8;

template <class Key, class Value> struct ScatterTableEndMarker { static void* Get() { return &DAT_1437896e4; } };

class TESObjectREFR;

extern const unsigned int DAT_1438cce04; // the empty handle value

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(DAT_1438cce04) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

// Kernel and allocator layouts follow the corresponding scatter table specializations.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<typename Traits::entry_type*>(ScatterTableEndMarker<typename Traits::key_type, typename Traits::mapped_type>::Get())) {}

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    BSTScatterTableBase() : pTable(0) {}

    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable : BSTScatterTableBase<BSTScatterTableTraits<Key, Value,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

template <class Key, class Value, class Table>
struct BSTHashMapTraits { typedef Table table_type; };

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > > {};

namespace
{
    struct SceneChannel;
    struct TransmitterData;
    struct RepeaterData;
    struct ReceiverData;
}
template <> struct ScatterTableEndMarker<unsigned, ReceiverData*> { static void* Get() { return &DAT_1437896e8; } };
template <> struct ScatterTableEndMarker<unsigned, RepeaterData*> { static void* Get() { return &DAT_143784f0c; } };
template <> struct ScatterTableEndMarker<unsigned, TransmitterData*> { static void* Get() { return &DAT_1437896e0; } };
namespace
{
    struct TransmitterData;

    struct TransmitterData
    {
        TransmitterData() : frequency(0.0f), registrationCount(0), detected(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from registration, unregistration and detection.
        BSTHashMap<unsigned, SceneChannel*> channels;
        BSPointerHandle<TESObjectREFR> transmitter;
        BSPointerHandle<TESObjectREFR> source;
        float frequency;
        uint16_t registrationCount;
        bool detected;
    };

    struct SceneChannel
    {
        SceneChannel() : uiChannelID(0xffffffff), fVolume(0.0f), bActive(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from the constructor's defaults.
        BSTHashMap<unsigned, TransmitterData*> transmitters;
        BSPointerHandle<TESObjectREFR> scene;
        unsigned int uiChannelID;
        float fVolume;
        bool bActive;
    };

    struct RepeaterData
    {
        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        BSTHashMap<unsigned, RepeaterData*> repeaters;
    };

    struct ReceiverData
    {
        ReceiverData() : uiChannelID(0xffffffff), usRegistrationCount(0), pChannel(0), pSound(0),
            fVolumeX(1.0f), fVolumeY(1.0f), fVolumeZ(1.0f), bDetected(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from the constructor's defaults.
        BSTHashMap<unsigned, ReceiverData*> sources;
        unsigned int uiChannelID;
        uint16_t usRegistrationCount;
        BSPointerHandle<TESObjectREFR> receiver;
        void* pChannel;
        void* pSound;
        float fVolumeX;
        float fVolumeY;
        float fVolumeZ;
        bool bDetected;
    };

    template <class T, unsigned int Count>
    struct StaticObjectCache
    {
        T* Acquire();
        void SetUsed(const unsigned int& auiIndexRef)
        {
            unsigned int auiIndex = auiIndexRef;
            const uint8_t bit = static_cast<uint8_t>(auiIndex % 8);
            auiIndex /= 8;
            used[auiIndex] |= static_cast<uint8_t>(1 << (7 - bit));
        }

        // Field names inferred from acquisition and free-slot lookup.
        T entries[Count];
        uint8_t used[(Count + 7) / 8]; // one occupancy bit per entry
        unsigned int overflowCount;
    };
}

// StaticObjectCache<ReceiverData, 64>::FindFirstFree
extern "C" unsigned int FUN_140cd15e0(const StaticObjectCache<ReceiverData, 64>*);

// src: PC_PDB_2019 0x140cd0320
template <>
ReceiverData* StaticObjectCache<ReceiverData, 64>::Acquire()
{
    unsigned int index = FUN_140cd15e0(this);
    if (index != ~0u) {
        ReceiverData* result = ::new (&entries[index]) ReceiverData();
        SetUsed(index);
        return result;
    }

    ReceiverData* result = new ReceiverData();
    ++overflowCount;
    return result;
}
}   // namespace f4m_140cd0320

// @f4 0x140cd0480
namespace f4m_140cd0480 {
extern unsigned int DAT_1437896e0;      // scatter table end markers
extern unsigned int DAT_1437896e4;
extern unsigned int DAT_143784f0c;

template <class Key, class Value> struct ScatterTableEndMarker { static void* Get() { return &DAT_1437896e4; } };

class TESObjectREFR;

extern const unsigned int DAT_1438cce04; // the empty handle value

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(DAT_1438cce04) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

// Kernel and allocator layouts follow the corresponding scatter table specializations.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<typename Traits::entry_type*>(ScatterTableEndMarker<typename Traits::key_type, typename Traits::mapped_type>::Get())) {}

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    BSTScatterTableBase() : pTable(0) {}

    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable : BSTScatterTableBase<BSTScatterTableTraits<Key, Value,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

template <class Key, class Value, class Table>
struct BSTHashMapTraits { typedef Table table_type; };

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > > {};

namespace
{
    struct SceneChannel;
    struct TransmitterData;
    struct RepeaterData;
}
template <> struct ScatterTableEndMarker<unsigned, RepeaterData*> { static void* Get() { return &DAT_143784f0c; } };
template <> struct ScatterTableEndMarker<unsigned, TransmitterData*> { static void* Get() { return &DAT_1437896e0; } };
namespace
{
    struct TransmitterData;

    struct TransmitterData
    {
        TransmitterData() : frequency(0.0f), registrationCount(0), detected(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from registration, unregistration and detection.
        BSTHashMap<unsigned, SceneChannel*> channels;
        BSPointerHandle<TESObjectREFR> transmitter;
        BSPointerHandle<TESObjectREFR> source;
        float frequency;
        uint16_t registrationCount;
        bool detected;
    };

    struct SceneChannel
    {
        SceneChannel() : uiChannelID(0xffffffff), fVolume(0.0f), bActive(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from the constructor's defaults.
        BSTHashMap<unsigned, TransmitterData*> transmitters;
        BSPointerHandle<TESObjectREFR> scene;
        unsigned int uiChannelID;
        float fVolume;
        bool bActive;
    };

    struct RepeaterData
    {
        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        BSTHashMap<unsigned, RepeaterData*> repeaters;
    };

    template <class T, unsigned int Count>
    struct StaticObjectCache
    {
        T* Acquire();
        void SetUsed(const unsigned int& auiIndexRef)
        {
            unsigned int auiIndex = auiIndexRef;
            const uint8_t bit = static_cast<uint8_t>(auiIndex % 8);
            auiIndex /= 8;
            used[auiIndex] |= static_cast<uint8_t>(1 << (7 - bit));
        }

        // Field names inferred from acquisition and free-slot lookup.
        T entries[Count];
        uint8_t used[(Count + 7) / 8]; // one occupancy bit per entry
        unsigned int overflowCount;
    };
}

// StaticObjectCache<RepeaterData, 16>::FindFirstFree
extern "C" unsigned int FUN_140cd1650(const StaticObjectCache<RepeaterData, 16>*);

// src: PC_PDB_2019 0x140cd0480
template <>
RepeaterData* StaticObjectCache<RepeaterData, 16>::Acquire()
{
    unsigned int index = FUN_140cd1650(this);
    if (index != ~0u) {
        RepeaterData* result = ::new (&entries[index]) RepeaterData();
        SetUsed(index);
        return result;
    }

    RepeaterData* result = new RepeaterData();
    ++overflowCount;
    return result;
}
}   // namespace f4m_140cd0480

// @f4 0x140cd0560
namespace f4m_140cd0560 {
extern unsigned int DAT_1437896e0;      // scatter table end markers
extern unsigned int DAT_1437896e4;

template <class Key, class Value> struct ScatterTableEndMarker { static void* Get() { return &DAT_1437896e4; } };

class TESObjectREFR;

extern const unsigned int DAT_1438cce04; // the empty handle value

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(DAT_1438cce04) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

// Kernel and allocator layouts follow the corresponding scatter table specializations.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<typename Traits::entry_type*>(ScatterTableEndMarker<typename Traits::key_type, typename Traits::mapped_type>::Get())) {}

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    BSTScatterTableBase() : pTable(0) {}

    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable : BSTScatterTableBase<BSTScatterTableTraits<Key, Value,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

template <class Key, class Value, class Table>
struct BSTHashMapTraits { typedef Table table_type; };

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > > {};

namespace
{
    struct SceneChannel;
    struct TransmitterData;
}
template <> struct ScatterTableEndMarker<unsigned, TransmitterData*> { static void* Get() { return &DAT_1437896e0; } };
namespace
{
    struct TransmitterData;

    struct TransmitterData
    {
        TransmitterData() : frequency(0.0f), registrationCount(0), detected(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from registration, unregistration and detection.
        BSTHashMap<unsigned, SceneChannel*> channels;
        BSPointerHandle<TESObjectREFR> transmitter;
        BSPointerHandle<TESObjectREFR> source;
        float frequency;
        uint16_t registrationCount;
        bool detected;
    };

    struct SceneChannel
    {
        SceneChannel() : uiChannelID(0xffffffff), fVolume(0.0f), bActive(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from the constructor's defaults.
        BSTHashMap<unsigned, TransmitterData*> transmitters;
        BSPointerHandle<TESObjectREFR> scene;
        unsigned int uiChannelID;
        float fVolume;
        bool bActive;
    };

    template <class T, unsigned int Count>
    struct StaticObjectCache
    {
        T* Acquire();
        void SetUsed(const unsigned int& auiIndexRef)
        {
            unsigned int auiIndex = auiIndexRef;
            const uint8_t bit = static_cast<uint8_t>(auiIndex % 8);
            auiIndex /= 8;
            used[auiIndex] |= static_cast<uint8_t>(1 << (7 - bit));
        }

        // Field names inferred from acquisition and free-slot lookup.
        T entries[Count];
        uint8_t used[(Count + 7) / 8]; // one occupancy bit per entry
        unsigned int overflowCount;
    };
}

// StaticObjectCache<SceneChannel, 32>::FindFirstFree
extern "C" unsigned int FUN_140cd16c0(const StaticObjectCache<SceneChannel, 32>*);

// src: PC_PDB_2019 0x140cd0560
template <>
SceneChannel* StaticObjectCache<SceneChannel, 32>::Acquire()
{
    unsigned int index = FUN_140cd16c0(this);
    if (index != ~0u) {
        SceneChannel* result = ::new (&entries[index]) SceneChannel();
        SetUsed(index);
        return result;
    }

    SceneChannel* result = new SceneChannel();
    ++overflowCount;
    return result;
}
}   // namespace f4m_140cd0560

// @f4 0x140cd0670
namespace f4m_140cd0670 {
extern unsigned int DAT_1437896e4;      // deadbeef: scatter table end marker

class TESObjectREFR;

extern const unsigned int DAT_1438cce04; // the empty handle value

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(DAT_1438cce04) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

// Kernel and allocator layouts follow the corresponding scatter table specializations.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<typename Traits::entry_type*>(&DAT_1437896e4)) {}

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    BSTScatterTableBase() : pTable(0) {}

    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable : BSTScatterTableBase<BSTScatterTableTraits<Key, Value,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

template <class Key, class Value, class Table>
struct BSTHashMapTraits { typedef Table table_type; };

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > > {};

namespace
{
    struct SceneChannel;

    struct TransmitterData
    {
        TransmitterData() : frequency(0.0f), registrationCount(0), detected(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from registration, unregistration and detection.
        BSTHashMap<unsigned, SceneChannel*> channels;
        BSPointerHandle<TESObjectREFR> transmitter;
        BSPointerHandle<TESObjectREFR> source;
        float frequency;
        uint16_t registrationCount;
        bool detected;
    };

    template <class T, unsigned int Count>
    struct StaticObjectCache
    {
        T* Acquire();
        void SetUsed(const unsigned int& auiIndexRef)
        {
            unsigned int auiIndex = auiIndexRef;
            const uint8_t bit = static_cast<uint8_t>(auiIndex % 8);
            auiIndex /= 8;
            used[auiIndex] |= static_cast<uint8_t>(1 << (7 - bit));
        }

        // Field names inferred from acquisition and free-slot lookup.
        T entries[Count];
        uint8_t used[(Count + 7) / 8]; // one occupancy bit per entry
        unsigned int overflowCount;
    };
}

// StaticObjectCache<TransmitterData, 64>::FindFirstFree
extern "C" unsigned int FUN_140cd1730(const StaticObjectCache<TransmitterData, 64>*);

// src: PC_PDB_2019 0x140cd0670
template <>
TransmitterData* StaticObjectCache<TransmitterData, 64>::Acquire()
{
    unsigned int index = FUN_140cd1730(this);
    if (index != ~0u) {
        TransmitterData* result = ::new (&entries[index]) TransmitterData();
        SetUsed(index);
        return result;
    }

    TransmitterData* result = new TransmitterData();
    ++overflowCount;
    return result;
}
}   // namespace f4m_140cd0670

// @f4 0x140cd0790
namespace f4m_140cd0790 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_140cd0790(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_140cd0790

// @f4 0x140cd07f0
namespace f4m_140cd07f0 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_140cd07f0(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_140cd07f0

// @f4 0x140cd0850
namespace f4m_140cd0850 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140cd0850(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140cd0850

// @f4 0x140cd08b0
namespace f4m_140cd08b0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140cd08b0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140cd08b0

// @f4 0x140cd0910
namespace f4m_140cd0910 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140cd0910(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140cd0910

// @f4 0x140cd0990
namespace f4m_140cd0990 {
struct Anonymous_namespace_RangeInfo;  // `anonymous_namespace'::RangeInfo
class ScrapHeap;

// BSTArray<`anonymous_namespace'::RangeInfo*, BSScrapArrayAllocator>
struct Anonymous_namespace_RangeInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_RangeInfoPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Anonymous_namespace_RangeInfo*));
}
}   // namespace f4m_140cd0990

// @f4 0x140cd09d0
namespace f4m_140cd09d0 {
struct Anonymous_namespace_ReceiverData;  // `anonymous_namespace'::ReceiverData
class ScrapHeap;

// BSTArray<`anonymous_namespace'::ReceiverData*, BSScrapArrayAllocator>
struct Anonymous_namespace_ReceiverDataPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_ReceiverDataPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Anonymous_namespace_ReceiverData*));
}
}   // namespace f4m_140cd09d0

// @f4 0x140cd0a10
namespace f4m_140cd0a10 {
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent;  // BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent*));
}
}   // namespace f4m_140cd0a10

// @f4 0x140cd0a50
namespace f4m_140cd0a50 {
struct BSTEventSinkRadioManager_PipboyRadioTuningEvent;  // BSTEventSink<RadioManager::PipboyRadioTuningEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkRadioManager_PipboyRadioTuningEvent*));
}
}   // namespace f4m_140cd0a50

// @f4 0x140cd0a90
namespace f4m_140cd0a90 {
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent;  // BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent*));
}
}   // namespace f4m_140cd0a90

// @f4 0x140cd0ad0
namespace f4m_140cd0ad0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140cd0ad0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cd0ad0

// @f4 0x140cd0b20
namespace f4m_140cd0b20 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140cd0b20(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cd0b20

// @f4 0x140cd0b70
namespace f4m_140cd0b70 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140cd0b70(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cd0b70

// @f4 0x140cd0bc0
namespace f4m_140cd0bc0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140cd0bc0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cd0bc0

// @f4 0x140cd0c10
namespace f4m_140cd0c10 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140cd0c10(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cd0c10

// @f4 0x140cd0c60
namespace f4m_140cd0c60 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140cd0c60(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cd0c60

// @f4 0x140cd0cb0
namespace f4m_140cd0cb0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140cd0cb0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cd0cb0

// @f4 0x140cd0d00
namespace f4m_140cd0d00 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140cd0d00(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 32;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cd0d00

// @f4 0x140cd0f50
namespace f4m_140cd0f50 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140cd0f50(bool enable);
};

void NiCamera::FUN_140cd0f50(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140cd0f50

// @f4 0x140cd0f80
namespace f4m_140cd0f80 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140cd0f80(bool enable);
};

void NiCamera::FUN_140cd0f80(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140cd0f80

// @f4 0x140cd0fb0
namespace f4m_140cd0fb0 {
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent;  // BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140cd0fb0

// @f4 0x140cd0fe0
namespace f4m_140cd0fe0 {
struct BSTEventSinkRadioManager_PipboyRadioTuningEvent;  // BSTEventSink<RadioManager::PipboyRadioTuningEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140cd0fe0
