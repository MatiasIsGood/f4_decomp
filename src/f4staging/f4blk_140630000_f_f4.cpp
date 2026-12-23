// src/f4staging/f4blk_140630000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include <type_traits>

// @f4 0x14063f050
namespace f4m_14063f050 {
class hknpBSWorld;

// src: PC_PDB_2019
class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
};

// src: PC_PDB_2019
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: RTTI
class NiObject : public NiRefObject
{};

// src: modding community
class NiCollisionObject : public NiObject
{
private:
    class NiAVObject* m_pkTarget;
};

// src: PC_PDB_2019
class bhkNPCollisionObjectBase : public NiCollisionObject
{
private:
    uint16_t m_flags;
};

// src: PC_PDB_2019
struct hknpBodyId : hkHandle<uint32_t, 0x7fffffff, struct hknpBodyIdDiscriminant>
{};

// src: PC_PDB_2019
class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    hknpBodyId GetBodyId() const;

    template <class T>
    bool HasProperty(unsigned short key) const;

private:
    NiPointer<bhkPhysicsSystem> spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: reasoned from the body property bit test
struct hkBitField
{
    hkArray<uint32_t> m_words;
    int m_numBits;
};

// src: PC_PDB_2019
class hknpBodyManager
{
public:
    struct PropertyBuffer
    {
        int m_propertySize;
        hkBitField m_occupied;
        unsigned char* m_data;
    };

    template <class T>
    __forceinline T* getProperty(hknpBodyId bodyId, unsigned short key) const
    {
        const PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, nullptr);
        if (buffer && static_cast<unsigned int>(buffer->m_occupied.m_numBits) > bodyId.value())
        {
            const int index = static_cast<int>(bodyId.value());
            if ((buffer->m_occupied.m_words[index >> 5] >> (index & 31)) & 1U)
            {
                return reinterpret_cast<T*>(buffer->m_data) + bodyId.value();
            }
        }
        return nullptr;
    }

private:
    // src: reasoned from the body property map layout
    std::aligned_storage<0x48, 8>::type m_bodyState;
    hkMapBase<unsigned short, PropertyBuffer*> m_propertyMap;
};

// src: PC_PDB_2019
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    // src: reasoned name
    class ReadAccess
    {
    public:
        explicit ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };
};

// src: PC_PDB_2019
class hknpWorld : public hkReferencedObject
{
public:
    template <class T>
    __forceinline T* getBodyProperty(hknpBodyId bodyId, unsigned short key) const
    {
        hknpThreadSafetyCheck::ReadAccess access(m_threadSafetyCheck);
        return m_bodyManager.getProperty<T>(bodyId, key);
    }

private:
    // src: reasoned from the property lookup and access check
    hknpBodyManager m_bodyManager;
    std::aligned_storage<0x628, 8>::type m_worldState;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: RTTI
class hknpBSWorld : public hknpWorld
{};

// src: PC_PDB_2019 0x14063f050
template <>
bool bhkNPCollisionObject::HasProperty<bool>(unsigned short key) const
{
    const bool* property = nullptr;
    const hknpBodyId bodyId = GetBodyId();
    if (bodyId.isValid())
    {
        property = spSystem->getWorld()->getBodyProperty<bool>(bodyId, key);
    }
    return property != nullptr;
}
}   // namespace f4m_14063f050

// @f4 0x14063f6e0
namespace f4m_14063f6e0 {
// src: PC_PDB_2019 0x14063f6e0  hknpWorld::getBodyProperty<unsigned int> (Havok 2014.1, hknpWorld.inl / hknpBodyManager.inl)

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
};

typedef hkUint16 hknpPropertyKey;

class hkBitField
{
public:
    __forceinline int getSize() const { return m_numBits; }
    __forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkUint32* m_words;
    int m_size;
    int m_capacityAndFlags;
    int m_numBits;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    hkUint8 m_state[0x10];
};

struct hknpReadScope
{
    __forceinline hknpReadScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBodyManager
{
public:
    struct PropertyBuffer
    {
        int m_bufferSize;
        int m_propertySize;
        hkBitField m_occupancy;
        void* m_properties;
    };

    template <typename T>
    __forceinline T* getProperty(hknpBodyId bodyId, hknpPropertyKey key) const
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (buffer && (hkUint32)buffer->m_occupancy.getSize() > bodyId.value() && buffer->m_occupancy.get(bodyId.value()))
        {
            return &((T*)buffer->m_properties)[bodyId.value()];
        }
        return 0;
    }

    hkUint8 m_pad0[0x48];
    hkMapBase<hkUint16, PropertyBuffer*> m_propertyMap;
};

class hknpWorld
{
public:
    template <typename T>
    T* getBodyProperty(hknpBodyId bodyId, hknpPropertyKey key) const;

    hkUint8 m_pad0[0x10];
    hknpBodyManager m_bodyManager;
    hkUint8 m_pad1[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

template <typename T>
T* hknpWorld::getBodyProperty(hknpBodyId bodyId, hknpPropertyKey key) const
{
    hknpReadScope scope(m_threadSafetyCheck);
    return m_bodyManager.getProperty<T>(bodyId, key);
}

template hkUint32* hknpWorld::getBodyProperty<hkUint32>(hknpBodyId, hknpPropertyKey) const;
}   // namespace f4m_14063f6e0

// @f4 0x14063f780
namespace f4m_14063f780 {
// src: PC_PDB_2019 0x14063f780  hknpWorld::getBodyProperty<float> (Havok 2014.1, hknpWorld.inl / hknpBodyManager.inl)

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
};

typedef hkUint16 hknpPropertyKey;

class hkBitField
{
public:
    __forceinline int getSize() const { return m_numBits; }
    __forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkUint32* m_words;
    int m_size;
    int m_capacityAndFlags;
    int m_numBits;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    hkUint8 m_state[0x10];
};

struct hknpReadScope
{
    __forceinline hknpReadScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBodyManager
{
public:
    struct PropertyBuffer
    {
        int m_bufferSize;
        int m_propertySize;
        hkBitField m_occupancy;
        void* m_properties;
    };

    template <typename T>
    __forceinline T* getProperty(hknpBodyId bodyId, hknpPropertyKey key) const
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (buffer && (hkUint32)buffer->m_occupancy.getSize() > bodyId.value() && buffer->m_occupancy.get(bodyId.value()))
        {
            return &((T*)buffer->m_properties)[bodyId.value()];
        }
        return 0;
    }

    hkUint8 m_pad0[0x48];
    hkMapBase<hkUint16, PropertyBuffer*> m_propertyMap;
};

class hknpWorld
{
public:
    template <typename T>
    T* getBodyProperty(hknpBodyId bodyId, hknpPropertyKey key) const;

    hkUint8 m_pad0[0x10];
    hknpBodyManager m_bodyManager;
    hkUint8 m_pad1[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

template <typename T>
T* hknpWorld::getBodyProperty(hknpBodyId bodyId, hknpPropertyKey key) const
{
    hknpReadScope scope(m_threadSafetyCheck);
    return m_bodyManager.getProperty<T>(bodyId, key);
}

template hkReal* hknpWorld::getBodyProperty<hkReal>(hknpBodyId, hknpPropertyKey) const;
}   // namespace f4m_14063f780

// @f4 0x14063f820
namespace f4m_14063f820 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpReadAccessScope
{
public:
    hknpReadAccessScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

struct hknpBodyId
{
    unsigned int value() const { return m_serialAndIndex; }

    unsigned int m_serialAndIndex;
};

class hkBitField
{
public:
    int get(int index) const { return (m_storage[index >> 5] >> (index & 0x1f)) & 1; }

    unsigned int* m_storage;
    int m_storageSize;
    int m_storageCapacity;
    int m_numBits;
};

template <class KEY>
struct hkMapOperations
{
};

template <class KEY, class VAL, class OPS>
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

class hknpBodyManager
{
public:
    struct PropertyBuffer
    {
        void* unk00;
        hkBitField m_occupancy;
        uint8_t* m_properties;
    };

    template <class T>
    T* getBodyProperty(hknpBodyId bodyId, unsigned short key) const
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (buffer && static_cast<unsigned int>(buffer->m_occupancy.m_numBits) > bodyId.value() &&
            buffer->m_occupancy.get(bodyId.value()))
        {
            return reinterpret_cast<T*>(buffer->m_properties + bodyId.value() * sizeof(T));
        }
        return 0;
    }

    uint8_t unk00[0x48];
    hkMapBase<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short> > m_propertyMap;
};

class hknpWorld
{
public:
    template <class T>
    T* getBodyProperty(hknpBodyId bodyId, unsigned short key) const;

    const void* const* vtable;
    uint32_t m_memSizeAndRefCount;
    hknpBodyManager m_bodyManager;
    uint8_t unk68[0x628];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x14063f820
template <>
bool* hknpWorld::getBodyProperty<bool>(hknpBodyId bodyId, unsigned short key) const
{
    hknpReadAccessScope scope(m_threadSafetyCheck);
    return m_bodyManager.getBodyProperty<bool>(bodyId, key);
}
}   // namespace f4m_14063f820
