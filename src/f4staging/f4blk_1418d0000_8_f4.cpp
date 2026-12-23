// src/f4staging/f4blk_1418d0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418d8610
namespace f4m_1418d8610 {
class hkLocalFrame;

struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

struct hknpBitField {
    __forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkUint32* m_words;
    int m_wordsSize;
    int m_wordsCapacity;
    hkUint32 m_numBits;
};

class hknpBodyManager {
public:
    struct PropertyBuffer {
        int m_propertySize;
        int m_propertyCapacity;
        hknpBitField m_occupancy;    // 0x08
        void* m_properties;          // 0x20
    };

    template <typename T>
    __forceinline T* getProperty(hknpBodyId bodyId, hkUint16 key) const
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (buffer && buffer->m_occupancy.m_numBits > bodyId.value() && buffer->m_occupancy.get(bodyId.value()))
            return &static_cast<T*>(buffer->m_properties)[bodyId.value()];
        return 0;
    }

    hkUint8 m_bodies[0x48];   // the body, motion and id arrays before the property map
    hkMapBase<hkUint16, PropertyBuffer*, hkMapOperations<hkUint16> > m_propertyMap;   // 0x48 (world + 0x58)
};

class hknpWorld : public hkReferencedObject {
public:
    template <typename T>
    T* getBodyProperty(hknpBodyId bodyId, hkUint16 key) const;

    hknpBodyManager m_bodyManager;                     // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 0x1418d8610
template <>
hkLocalFrame** hknpWorld::getBodyProperty<hkLocalFrame*>(hknpBodyId bodyId, hkUint16 key) const
{
    hknpReadAccessScope scope(&m_threadSafetyCheck);
    return m_bodyManager.getProperty<hkLocalFrame*>(bodyId, key);
}
}   // namespace f4m_1418d8610

// @f4 0x1418d86b0
namespace f4m_1418d86b0 {
class hkSimplePropertyValue {
public:
    hkUint64 m_data;
};

struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

struct hknpBitField {
    __forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkUint32* m_words;
    int m_wordsSize;
    int m_wordsCapacity;
    hkUint32 m_numBits;
};

class hknpBodyManager {
public:
    struct PropertyBuffer {
        int m_propertySize;
        int m_propertyCapacity;
        hknpBitField m_occupancy;    // 0x08
        void* m_properties;          // 0x20
    };

    template <typename T>
    __forceinline T* getProperty(hknpBodyId bodyId, hkUint16 key) const
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (buffer && buffer->m_occupancy.m_numBits > bodyId.value() && buffer->m_occupancy.get(bodyId.value()))
            return &static_cast<T*>(buffer->m_properties)[bodyId.value()];
        return 0;
    }

    hkUint8 m_bodies[0x48];   // the body, motion and id arrays before the property map
    hkMapBase<hkUint16, PropertyBuffer*, hkMapOperations<hkUint16> > m_propertyMap;   // 0x48 (world + 0x58)
};

class hknpWorld : public hkReferencedObject {
public:
    template <typename T>
    T* getBodyProperty(hknpBodyId bodyId, hkUint16 key) const;

    hknpBodyManager m_bodyManager;                     // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 0x1418d86b0
template <>
hkSimplePropertyValue* hknpWorld::getBodyProperty<hkSimplePropertyValue>(hknpBodyId bodyId, hkUint16 key) const
{
    hknpReadAccessScope scope(&m_threadSafetyCheck);
    return m_bodyManager.getProperty<hkSimplePropertyValue>(bodyId, key);
}
}   // namespace f4m_1418d86b0

// @f4 0x1418d8750
namespace f4m_1418d8750 {
namespace {
    // 12 bytes per body; contents not read here.
    struct hkbnpStoredMotionInfo {
        hkUint32 m_data[3];
    };
}

struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

struct hknpBitField {
    __forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkUint32* m_words;
    int m_wordsSize;
    int m_wordsCapacity;
    hkUint32 m_numBits;
};

class hknpBodyManager {
public:
    struct PropertyBuffer {
        int m_propertySize;
        int m_propertyCapacity;
        hknpBitField m_occupancy;    // 0x08
        void* m_properties;          // 0x20
    };

    template <typename T>
    __forceinline T* getProperty(hknpBodyId bodyId, hkUint16 key) const
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (buffer && buffer->m_occupancy.m_numBits > bodyId.value() && buffer->m_occupancy.get(bodyId.value()))
            return &static_cast<T*>(buffer->m_properties)[bodyId.value()];
        return 0;
    }

    hkUint8 m_bodies[0x48];   // the body, motion and id arrays before the property map
    hkMapBase<hkUint16, PropertyBuffer*, hkMapOperations<hkUint16> > m_propertyMap;   // 0x48 (world + 0x58)
};

class hknpWorld : public hkReferencedObject {
public:
    template <typename T>
    T* getBodyProperty(hknpBodyId bodyId, hkUint16 key) const;

    hknpBodyManager m_bodyManager;                     // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 0x1418d8750
template <>
hkbnpStoredMotionInfo* hknpWorld::getBodyProperty<hkbnpStoredMotionInfo>(hknpBodyId bodyId, hkUint16 key) const
{
    hknpReadAccessScope scope(&m_threadSafetyCheck);
    return m_bodyManager.getProperty<hkbnpStoredMotionInfo>(bodyId, key);
}
}   // namespace f4m_1418d8750
