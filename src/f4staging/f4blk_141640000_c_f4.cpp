// src/f4staging/f4blk_141640000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>

// @f4 0x14164c3c0
namespace f4m_14164c3c0 {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* pointer;
};

namespace BSResource {
    class Stream;
    enum ErrorCode : int;
}

typedef BSTSmartPointer<BSResource::Stream> ResourceStreamPtr;

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();

private:
    size_t absoluteCurrentPos;
};

class BSResourceNiBinaryStream : public NiBinaryStream {
public:
    BSResourceNiBinaryStream(const ResourceStreamPtr&, bool, bool);
    virtual ~BSResourceNiBinaryStream();

private:
    struct BufferType;
    ResourceStreamPtr spStream;
    BufferType* pBuffer;
    uint64_t uiStreamPos;
    BSResource::ErrorCode eLastError;
};

extern "C" const char DAT_142c4bb83[];

template <unsigned int N>
class BSStaticStringT {
public:
    BSStaticStringT() : data(nullptr), length(0) {}
    const char* c_str() const { return data ? data : DAT_142c4bb83; }

private:
    char buffer[N];
    const char* data;
    unsigned int length;
};

namespace FilePathUtilities {
    bool SplitPath(const char*, BSStaticStringT<260>& directory, BSStaticStringT<260>& filename);
    bool SplitExt(const char*, BSStaticStringT<260>& basename, BSStaticStringT<260>& extension);
}

struct SubgraphIdentifier {
    explicit SubgraphIdentifier(uint64_t);
    uint64_t id;
};

class AnimationSpeedInformation {
public:
    bool LoadBinary(NiBinaryStream&);

private:
    struct ClipSpeedEntry;
    uint64_t loadFlags;
    struct {
        unsigned int hashPolicy;
        unsigned int capacity;
        unsigned int freeCount;
        unsigned int lastFree;
        const ClipSpeedEntry* sentinel;
        uint64_t allocator;
        ClipSpeedEntry* entries;
    } clipSpeedTable;
};

class AnimationSpeedInformationHelperSingleton {
public:
    bool AddSpeedInformationForSubgraph(const SubgraphIdentifier&, const AnimationSpeedInformation*);
};

extern AnimationSpeedInformationHelperSingleton* DAT_145b02ec0;

class BSAnimationDBData {
public:
    virtual ~BSAnimationDBData();

private:
    virtual bool LoadImpl(const char*, ResourceStreamPtr&) = 0;
};

class AnimationSpeedInformationDBData : public BSAnimationDBData {
private:
    virtual bool LoadImpl(const char* filePath, ResourceStreamPtr& stream);

    AnimationSpeedInformation speedInformation;
    SubgraphIdentifier subgraph;
};

// src: PC_PDB_2019 0x14164c3c0
bool AnimationSpeedInformationDBData::LoadImpl(const char* filePath, ResourceStreamPtr& stream)
{
    bool loaded = false;
    BSResourceNiBinaryStream binary(stream, true, false);
    if (speedInformation.LoadBinary(binary)) {
        BSStaticStringT<260> directory, filename, extension;
        FilePathUtilities::SplitPath(filePath, directory, filename);
        FilePathUtilities::SplitExt(filename.c_str(), filename, extension);
        subgraph = SubgraphIdentifier(_strtoui64(filename.c_str(), nullptr, 10));
        loaded = DAT_145b02ec0->AddSpeedInformationForSubgraph(subgraph, &speedInformation);
    }
    return loaded;
}
}   // namespace f4m_14164c3c0

// @f4 0x14164c7c0
namespace f4m_14164c7c0 {
// src: PC_PDB_2019 0x14164c7c0

class AnimationSpeedInformation;

struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

// the lock's member functions, which the shared header does not declare yet
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

struct BSAutoReadLock
{
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// the hash is the CRC of the key's raw value
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64&)kKey, 0);
        return uiHash;
    }
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase
{
    friend class BSTScatterTableKernel<Traits>;

public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    unsigned int uiUnknown00;   // meaning unknown
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiUnknown18;   // meaning unknown
    entry_type* pEntries;

private:
    void Rehash();
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    struct NoOpPreviousValueFunctor
    {
    };

    using BSTScatterTableBase<Traits>::Rehash;

    template <class PreviousValueFunctor>
    bool SetAt(typename Traits::entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& arKey,
               const typename Traits::value_type& arValue, PreviousValueFunctor& arPrevious);
};

struct BSTDefaultScatterTable;

typedef BSTScatterTableTraits<SubgraphIdentifier, const AnimationSpeedInformation*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<SubgraphIdentifier, const AnimationSpeedInformation*, BSTScatterTableDefaultKVStorage> >,
                              8> SpeedInfoTraits;
typedef BSTScatterTableKernel<SpeedInfoTraits> SpeedInfoKernel;

// the table object sits at +8, after the two empty bases
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage
{
public:
    BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                 BSTScatterTableDefaultHashPolicy<Key>,
                                                 BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                 8> > mTable;
};

template <class T, class Op>
class BSTSingletonSDM
{
public:
    T* pInstance;
};

struct BSTSingletonSDMOpStaticBuffer;

class AnimationSpeedInformationHelperSingleton
    : public BSTSingletonSDM<AnimationSpeedInformationHelperSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    void RemoveSpeedInformationForSubgraph(const SubgraphIdentifier& arIdentifierC);

private:
    BSTHashMap<SubgraphIdentifier, const AnimationSpeedInformation*, BSTDefaultScatterTable> SpeedInfoMap;   // 0x08
    BSReadWriteLock InternalsLock;                                                                         // 0x38
};

void AnimationSpeedInformationHelperSingleton::RemoveSpeedInformationForSubgraph(const SubgraphIdentifier& arIdentifierC)
{
    BSAutoReadLock locker(&InternalsLock);
    const AnimationSpeedInformation* pNoInformation = 0;
    SpeedInfoKernel* pTable = &SpeedInfoMap.mTable;
    const unsigned int uiHash = SpeedInfoMap(arIdentifierC);
    SpeedInfoKernel::NoOpPreviousValueFunctor previous;
    while (!pTable->SetAt(pTable->pEntries, uiHash, arIdentifierC, pNoInformation, previous))
        pTable->Rehash();
}
}   // namespace f4m_14164c7c0
