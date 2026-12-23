// src/f4staging/f4blk_1407b0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x1407b9e30
namespace f4m_1407b9e30 {
// src: PDB 1.10.155 (base)
class NiObject : public NiRefObject
{
};

// src: PDB 1.10.155 (base)
class NiTexture : public NiObject
{
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion, Acquire, Release and their parameters)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, Get); the member is volatile as the PDB declares it
template <class T>
class BSTAtomicValue
{
public:
    T Get() const { return Value; }

    T Value;
};

// src: PDB 1.10.155 (the texture database's traits, declared only)
namespace BSTextureDB
{
struct DBTraits;
}

namespace BSResource
{
// src: PDB 1.10.155 (enumerators)
enum ResourceState
{
    RS_NON_EXISTENT = 0,
    RS_SEARCHING = 0x10000000,
    RS_LOADING = 0x20000000,
    RS_AVAILABLE = 0x30000000,
    RS_RELEASING = 0x40000000,
    RS_FAILED = 0x50000000,
    RS_NOT_SEEN = 0x60000000,
    RS_DESTROYING = 0x70000000,
    RS_MASK = 0x70000000
};

// src: PDB 1.10.155 (the entry database and its traits' argument type, declared only)
template <class Traits>
class EntryDB;

template <class Traits, class Database>
struct EntryDBTraits
{
    struct CArgs;
};

// src: PDB 1.10.155 (members, QCtrl); a private stand-in until include/ has it
struct EntryBase
{
    unsigned int QCtrl() const { return Ctrl.Get(); }

    uint8_t unknown000[0xC];
    BSTAtomicValue<volatile unsigned int> Ctrl;
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155 (base, members, QData); a private stand-in until include/ has it
template <class T, class Arguments>
class Entry : public EntryBase
{
public:
    const T& QData() const { return Data; }

    Entry* pNext;
    T Data;
    unsigned int UserFlags;
};

// src: PDB 1.10.155 (member, GetPtr, the arrow operator); a private stand-in until include/ has it
template <class EntryType, class Database>
class RHandleType
{
public:
    EntryType* GetPtr() const { return pEntry; }
    EntryType* operator->() const { return pEntry; }

    EntryType* pEntry;
};

// src: PDB 1.10.155 (QAvailable and its parameter): whether the handle's entry is loaded (available or being released)
template <class EntryType, class Database>
bool QAvailable(const RHandleType<EntryType, Database>& arHandle)
{
    if (!arHandle.GetPtr())
        return false;
    unsigned int state = arHandle->QCtrl() & RS_MASK;
    return state == RS_AVAILABLE || state == RS_RELEASING;
}
}

// NoiseTextureHandle (src: PDB 1.10.155), the noise texture's resource handle: a file-static global the shared map does
// not name, read through its placeholder
extern BSResource::RHandleType<
    BSResource::Entry<NiPointer<NiTexture>,
                      BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BSTextureDB::DBTraits> >
    DAT_145a40030;

// src: PDB 1.10.155 (QNoiseTexture); a private stand-in until include/ has it
class BGSTerrainChunk
{
public:
    static NiTexture* QNoiseTexture();
};

// src: PC_PDB_2019 0x1407b9e30
// The noise texture once its resource is loaded, else none.
NiTexture* BGSTerrainChunk::QNoiseTexture()
{
    return BSResource::QAvailable(DAT_145a40030) ? DAT_145a40030->QData() : NiPointer<NiTexture>();
}
}   // namespace f4m_1407b9e30

// @f4 0x1407b9ef0
namespace f4m_1407b9ef0 {
// src: PDB 1.10.155 (base)
class NiObject : public NiRefObject
{
};

// src: PDB 1.10.155 (base)
class NiTexture : public NiObject
{
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion, Acquire, Release and their parameters)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, Get); the member is volatile as the PDB declares it
template <class T>
class BSTAtomicValue
{
public:
    T Get() const { return Value; }

    T Value;
};

// src: PDB 1.10.155 (the texture database's traits, declared only)
namespace BSTextureDB
{
struct DBTraits;
}

namespace BSResource
{
// src: PDB 1.10.155 (enumerators)
enum ResourceState
{
    RS_NON_EXISTENT = 0,
    RS_SEARCHING = 0x10000000,
    RS_LOADING = 0x20000000,
    RS_AVAILABLE = 0x30000000,
    RS_RELEASING = 0x40000000,
    RS_FAILED = 0x50000000,
    RS_NOT_SEEN = 0x60000000,
    RS_DESTROYING = 0x70000000,
    RS_MASK = 0x70000000
};

// src: PDB 1.10.155 (the entry database and its traits' argument type, declared only)
template <class Traits>
class EntryDB;

template <class Traits, class Database>
struct EntryDBTraits
{
    struct CArgs;
};

// src: PDB 1.10.155 (members, QCtrl); a private stand-in until include/ has it
struct EntryBase
{
    unsigned int QCtrl() const { return Ctrl.Get(); }

    uint8_t unknown000[0xC];
    BSTAtomicValue<volatile unsigned int> Ctrl;
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155 (base, members, QData); a private stand-in until include/ has it
template <class T, class Arguments>
class Entry : public EntryBase
{
public:
    const T& QData() const { return Data; }

    Entry* pNext;
    T Data;
    unsigned int UserFlags;
};

// src: PDB 1.10.155 (member, GetPtr, the arrow operator); a private stand-in until include/ has it
template <class EntryType, class Database>
class RHandleType
{
public:
    EntryType* GetPtr() const { return pEntry; }
    EntryType* operator->() const { return pEntry; }

    EntryType* pEntry;
};

// src: PDB 1.10.155 (QAvailable and its parameter): whether the handle's entry is loaded (available or being released)
template <class EntryType, class Database>
bool QAvailable(const RHandleType<EntryType, Database>& arHandle)
{
    if (!arHandle.GetPtr())
        return false;
    unsigned int state = arHandle->QCtrl() & RS_MASK;
    return state == RS_AVAILABLE || state == RS_RELEASING;
}
}

// DetailNormalTextureHandle (src: PDB 1.10.155), the detail normal texture's resource handle: a file-static global the
// shared map does not name, read through its placeholder
extern BSResource::RHandleType<
    BSResource::Entry<NiPointer<NiTexture>,
                      BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BSTextureDB::DBTraits> >
    DAT_145a40038;

// src: PDB 1.10.155 (QDetailNormalTexture); a private stand-in until include/ has it
class BGSTerrainChunk
{
public:
    static NiTexture* QDetailNormalTexture();
};

// src: PC_PDB_2019 0x1407b9ef0
// The detail normal texture once its resource is loaded, else none.
NiTexture* BGSTerrainChunk::QDetailNormalTexture()
{
    return BSResource::QAvailable(DAT_145a40038) ? DAT_145a40038->QData() : NiPointer<NiTexture>();
}
}   // namespace f4m_1407b9ef0
