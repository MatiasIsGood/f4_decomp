// src/f4staging/f4blk_1416e0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "havok_base.h"

// @f4 0x1416e73e0
namespace f4m_1416e73e0 {
struct hknpMotionPropertiesIdBaseDiscriminant;
struct hknpMotionPropertiesId : hkHandle<hkUint16, 65535, hknpMotionPropertiesIdBaseDiscriminant> {
    enum Preset { STATIC, DYNAMIC };
};

template <class Arg>
class hkSignal1 {
    struct Slot {
        virtual ~Slot();
        virtual void* getObject() const = 0;
        virtual void call(Arg arg) = 0;
        hkUlong m_next;

        bool isDisconnected() const
        {
            return (reinterpret_cast<const hkUint8&>(m_next) & 3) != 0;
        }
    };

    hkUlong m_slots;

public:
    __forceinline void _fire(Arg arg)
    {
        const unsigned mask = 3;
        m_slots &= ~hkUlong(2);
        m_slots |= 1;
        hkUlong* link = &m_slots;
        for (Slot* slot = reinterpret_cast<Slot*>(m_slots & ~hkUlong(mask)); slot; ) {
            Slot* next = reinterpret_cast<Slot*>(slot->m_next & ~hkUlong(mask));
            if (slot->isDisconnected()) {
                delete slot;
                *link = (static_cast<unsigned>(*link) & mask) | reinterpret_cast<hkUlong>(next);
            } else {
                slot->call(arg);
                if (slot->isDisconnected()) {
                    delete slot;
                    *link = (static_cast<unsigned>(*link) & mask) | reinterpret_cast<hkUlong>(next);
                } else {
                    link = &slot->m_next;
                }
            }
            slot = next;
        }
        m_slots &= ~hkUlong(mask);
    }
};

class __declspec(align(16)) hknpMotionProperties {
public:
    explicit hknpMotionProperties(hknpMotionPropertiesId::Preset preset = hknpMotionPropertiesId::DYNAMIC)
        : m_flags(0)
    {
        setPreset(preset, 9.81f, 1.0f);
    }

    void setPreset(hknpMotionPropertiesId::Preset preset, float gravity, float scale);

    struct FreeListArrayOperations {
        static __forceinline void setEmpty(hknpMotionProperties* properties, int nextFree)
        {
            new (properties) hknpMotionProperties;
            properties->m_deactivationStrategy = 0xff;
            reinterpret_cast<int&>(properties->m_flags) = nextFree;
        }
    };

private:
    hkUint32 m_flags;
    unsigned char m_motionParameters[0x34];
    hkUint8 m_deactivationStrategy;
};

template <class T, class Id, int GrowSize, class Operations>
class hkFreeListArray {
public:
    void release(Id id)
    {
        Operations::setEmpty(&m_elements[id.value()], m_firstFree);
        m_firstFree = id.value();
    }

private:
    hkArray<T> m_elements;
    int m_firstFree;
};

class hknpMotionPropertiesLibrary : public hkReferencedObject {
public:
    void removeEntry(hknpMotionPropertiesId id);

private:
    typedef hkSignal1<hknpMotionPropertiesId> MotionPropertiesAddedSignal;
    typedef hkSignal1<hknpMotionPropertiesId> MotionPropertiesModifiedSignal;
    typedef hkSignal1<hknpMotionPropertiesId> MotionPropertiesRemovedSignal;
    MotionPropertiesAddedSignal m_entryAddedSignal;
    MotionPropertiesModifiedSignal m_entryModifiedSignal;
    MotionPropertiesRemovedSignal m_entryRemovedSignal;
    hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations> m_entries;
};

// src: PC_PDB_2019 0x1416e73e0
void hknpMotionPropertiesLibrary::removeEntry(hknpMotionPropertiesId id)
{
    m_entryRemovedSignal._fire(id);
    m_entries.release(id);
}
}   // namespace f4m_1416e73e0

// @f4 0x1416e74f0
namespace f4m_1416e74f0 {
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        T* data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_data = data;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG | capacity;
        m_initialData = data;
    }

private:
    T* m_initialData;
    int m_initialCapacity;
};

template <typename Array>
class hkBitFieldStorage
{
public:
    explicit __forceinline hkBitFieldStorage(int numBits) : m_words((numBits + 31) >> 5), m_numBits(numBits)
    {
        m_words.setSize((numBits + 31) >> 5);
        hkString::memSet4(m_words.begin(), 0, m_words.getSize());
    }

    ~hkBitFieldStorage();

    void set(int index) { m_words[index >> 5] |= 1u << (index & 31); }
    unsigned int get(int index) const { return (m_words[index >> 5] >> (index & 31)) & 1u; }

private:
    Array m_words;
    int m_numBits;
};

struct hknpMotionPropertiesId : hkHandle<hkUint16, 0xffff, hknpMotionPropertiesId>
{
    enum Preset
    {
        DEFAULT = 1,
        NUM_PRESETS = 5
    };

    explicit hknpMotionPropertiesId(int index) : hkHandle(index) {}
};

class hknpMotionProperties
{
public:
    explicit hknpMotionProperties(hknpMotionPropertiesId::Preset preset) : m_flags(0)
    {
        setPreset(preset, 9.81f, 1.0f);
    }

    void setPreset(hknpMotionPropertiesId::Preset preset, float gravity, float scale);

    struct FreeListArrayOperations
    {
        static bool isEmpty(const hknpMotionProperties& entry) { return entry.m_deactivationStrategy == 0xff; }

        static void setEmpty(hknpMotionProperties& entry, int nextFree)
        {
            entry.m_deactivationStrategy = 0xff;
            entry.m_nextFree = nextFree;
        }
    };

private:
    union
    {
        unsigned int m_flags;
        int m_nextFree;
    };
    char m_dynamicsAndDeactivationSettings[0x34];
    hkUint8 m_deactivationStrategy;
    char m_otherDeactivationSettings[7];
};

template <typename T, typename Id, int Growth, typename Operations>
class hkFreeListArray
{
public:
    int getCapacity() const { return m_entries.getSize(); }
    bool isAllocated(Id id) const { return !Operations::isEmpty(m_entries[id.value()]); }

    void release(Id id)
    {
        int nextFree = m_firstFree;
        T* entry = &m_entries[id.value()];
        ::new (reinterpret_cast<hkPlacementNewArg*>(entry)) T(Id::DEFAULT);
        Operations::setEmpty(*entry, nextFree);
        m_firstFree = id.value();
    }

private:
    hkArray<T> m_entries;
    int m_firstFree;
};

struct __declspec(align(16)) hknpMotion
{
    char m_transformAndMass[0x38];
    hkUint16 m_motionPropertiesId;
    char m_motionState[5];
    hkUint8 m_isValid;
    char m_velocitiesAndSolverState[0x40];
};

class hknpMotionManager
{
public:
    class MotionIterator
    {
    public:
        explicit MotionIterator(const hknpMotionManager& manager);

        bool isValid() const { return m_motionIndex != INVALID_MOTION_INDEX; }
        const hknpMotion& getMotion() const { return m_manager->m_motions[static_cast<unsigned int>(m_motionIndex)]; }

        void next()
        {
            if (static_cast<unsigned int>(++m_motionIndex) <= m_manager->m_peakMotionIndex) {
                int nextIndex;
                do {
                    if (m_manager->m_motions[m_motionIndex].m_isValid) {
                        return;
                    }
                    nextIndex = m_motionIndex + 1;
                    m_motionIndex = nextIndex;
                } while (static_cast<unsigned int>(nextIndex) <= m_manager->m_peakMotionIndex);
            }
            m_motionIndex = INVALID_MOTION_INDEX;
        }

    private:
        enum { INVALID_MOTION_INDEX = 0x7fffffff };
        const hknpMotionManager* m_manager;
        int m_motionIndex;
    };

private:
    char m_managerState[8];
    hknpMotion* m_motions;
    char m_allocationState[0x1c];
    unsigned int m_peakMotionIndex;
};

class __declspec(align(16)) hknpWorld
{
public:
    const hknpMotionManager& getMotionManager() const { return m_motionManager; }

private:
    char m_worldState[0xd8];
    hknpMotionManager m_motionManager;
    char m_remainingWorldState[0x6d0 - 0xd8 - sizeof(hknpMotionManager)];
};

class hknpMotionPropertiesLibrary : public hkReferencedObject
{
public:
    void removeUnusedEntries(const hknpWorld* worlds, int numWorlds);

private:
    char m_entrySignals[0x18];
    hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations>
        m_entries;
};

// src: named symbol in the release index
void hknpMotionPropertiesLibrary::removeUnusedEntries(const hknpWorld* worlds, int numWorlds)
{
    hkBitFieldStorage<hkLocalArray<hkUint32> > usedEntries(m_entries.getCapacity());
    for (int worldIndex = 0; worldIndex < numWorlds; ++worldIndex) {
        hknpMotionManager::MotionIterator it(worlds[worldIndex].getMotionManager());
        for (; it.isValid(); it.next()) {
            usedEntries.set(it.getMotion().m_motionPropertiesId);
        }
    }
    for (int i = hknpMotionPropertiesId::NUM_PRESETS; i < m_entries.getCapacity(); ++i) {
        if (!usedEntries.get(i)) {
            hknpMotionPropertiesId id(i);
            if (m_entries.isAllocated(id)) {
                m_entries.release(id);
            }
        }
    }
}
}   // namespace f4m_1416e74f0

// @f4 0x1416e78c0
namespace f4m_1416e78c0 {
struct hkBitFieldValue
{
    enum Initialized
    {
        ZERO = 0,
        ONE = 1
    };
    enum Uninitialized
    {
        UNINITIALIZED
    };
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    T* m_localMemory;
    int m_initialCapacity;
};

template <class Array>
struct hkBitFieldStorage
{
    __forceinline hkBitFieldStorage(int startBit, int numBits) : m_words((numBits + 31) >> 5), m_numBits(numBits)
    {
        m_words.setSize((numBits + 31) >> 5);
    }

    Array m_words;
    int m_numBits;
};

template <class Storage>
class hkBitFieldBase
{
public:
    hkBitFieldBase(int numBits, hkBitFieldValue::Initialized initialValue);

    __forceinline void assignAll(int bitVal)
    {
        hkString::memSet4(m_storage.m_words.begin(), -bitVal, m_storage.m_words.getSize());
    }

    Storage m_storage;
};

typedef hkBitFieldBase<hkBitFieldStorage<hkLocalArray<unsigned int> > > hkLocalBitField;

// Makes a bit field of numBits bits on the stack allocator and sets every bit to initialValue.
// src: PC_PDB_2019 0x1416e78c0
template <>
hkLocalBitField::hkBitFieldBase(int numBits, hkBitFieldValue::Initialized initialValue)
    : m_storage(0, numBits)
{
    assignAll(initialValue);
}
}   // namespace f4m_1416e78c0

// @f4 0x1416e79b0
namespace f4m_1416e79b0 {
// The container heap allocator instance (hkContainerHeapAllocator::s_alloc).
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

// An array whose initial buffer comes from the thread's stack allocator.
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? AllocateStack(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    // Takes the buffer from the thread's stack allocator, rounded up to a 128-byte multiple.
    static T* AllocateStack(int capacity)
    {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        return static_cast<T*>(router->stack().fastBlockAlloc((capacity * int(sizeof(T)) + 127) & ~127));
    }

    T* m_localMemory;
    int m_initialCapacity;
};

template <typename Storage>
struct hkBitFieldStorage
{
    hkBitFieldStorage(int startBit, int numBits);

    Storage m_words;
    int m_numBits;
};

// src: PC_PDB_2019 0x1416e79b0
template <>
hkBitFieldStorage<hkLocalArray<unsigned int> >::hkBitFieldStorage(int startBit, int numBits)
    : m_words((numBits + 31) >> 5), m_numBits(numBits)
{
    m_words._setSize(DAT_14382a4d0, (numBits + 31) >> 5);
}
}   // namespace f4m_1416e79b0
