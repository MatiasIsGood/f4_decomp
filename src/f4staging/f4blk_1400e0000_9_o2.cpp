// src/f4staging/f4blk_1400e0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <Windows.h>

// @f4 0x1400e9100
namespace f4m_1400e9100 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

template <class T>
class BSTAtomicValue
{
public:
    T CAS(T aNewValue, T aCompareValue)
    {
        return _InterlockedCompareExchange((long*)&Value, aNewValue, aCompareValue);
    }
    void AtomicSet(T aValue) { _InterlockedExchange((long*)&Value, aValue); }

    T Value;
};

class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

extern unsigned char DAT_1436d4354[4];

namespace BGSCombinedCellGeometryDB
{
    namespace ModelDB
    {
        struct DBTraits;
        struct StorageType;
    }
}

namespace BSResource
{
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

    enum EntryCacheTryReleaseResult
    {
        ECTRR_SUCCESS = 0,
        ECTRR_NO_LOCK = 1,
        ECTRR_NO_RELEASE = 2,
        ECTRR_NOT_FOUND = 3
    };

    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    struct EntryBase
    {
        unsigned int CASCtrl(unsigned int auiNewValue, unsigned int auiCompareValue)
        {
            return Ctrl.CAS(auiNewValue, auiCompareValue);
        }
        const ID& QNameID() const { return NameID; }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;
        uint8_t unknown010[0x8];
    };

    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry* pNext;
        T Data;
        unsigned int UserFlags;
    };

    struct DAP;

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args, class Policy, unsigned int Count>
    struct EntryCacheTraits;

    template <class Traits>
    class REntryCache;

    typedef Entry<BGSCombinedCellGeometryDB::ModelDB::StorageType*,
                  EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs>
        ModelEntry;

    typedef EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::StorageType*,
                             EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs,
                             DAP, 64>
        ModelCacheTraits;

    template <>
    class REntryCache<ModelCacheTraits>
    {
    public:
        static const unsigned int WRITE_MARK = 0x80000000;

        template <class IsReleasable>
        EntryCacheTryReleaseResult FUN_1400e9100(ModelEntry* apEntry, IsReleasable& arIsReleasable, bool abWaitLock);

    private:
        static ModelEntry* QTombstone()
        {
            return reinterpret_cast<ModelEntry*>(DAT_1436d4354);
        }
        void ReleaseWriteCtrl()
        {
            _mm_mfence();
            Ctrl.AtomicSet(0);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        ModelEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        uint8_t unknown024[0x5C];
    };

    typedef REntryCache<ModelCacheTraits> ModelCache;

    typedef bool ModelIsReleasable(const ID& arID, BGSCombinedCellGeometryDB::ModelDB::StorageType* const& arData);
}

namespace BSResource
{
    template <>
    EntryCacheTryReleaseResult ModelCache::FUN_1400e9100<ModelIsReleasable>(ModelEntry* apEntry,
                                                                              ModelIsReleasable& arIsReleasable,
                                                                              bool abWaitLock)
    {
        EntryCacheTryReleaseResult result = ECTRR_NO_LOCK;
        BSSafeSleep sleeper;
        bool retry = abWaitLock;
        do
        {
            if (Ctrl.CAS(WRITE_MARK, 0) == 0)
            {
                _mm_mfence();
                result = ECTRR_NO_RELEASE;
                if (arIsReleasable(apEntry->QNameID(), apEntry->QData()) && apEntry->CASCtrl(RS_DESTROYING, RS_RELEASING) == RS_RELEASING)
                {
                    unsigned int count = TableSize;
                    unsigned int mask = TableSize - 1;
                    unsigned int index = apEntry->QNameID().uiFile & mask;
                    result = ECTRR_NOT_FOUND;
                    do
                    {
                        ModelEntry* pEntry = ppTable[index];
                        if (pEntry == apEntry)
                        {
                            ppTable[index] = QTombstone();
                            ++TombstoneCount;
                            --Active;
                            result = ECTRR_SUCCESS;
                            break;
                        }
                        if (!pEntry)
                            count = 1;
                        else
                            index = (index * 5 + 1) & mask;
                    } while (--count != 0);
                }
                ReleaseWriteCtrl();
                retry = false;
            }
            else if (retry)
            {
                sleeper.Sleep();
            }
        } while (retry);
        return result;
    }
}
}   // namespace f4m_1400e9100

// @f4 0x1400e9220
namespace f4m_1400e9220 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

template <class T>
class BSTAtomicValue
{
public:
    T CAS(T aNewValue, T aCompareValue)
    {
        return _InterlockedCompareExchange((long*)&Value, aNewValue, aCompareValue);
    }
    void AtomicSet(T aValue) { _InterlockedExchange((long*)&Value, aValue); }

    T Value;
};

class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

extern unsigned char DAT_1436d4350[4];

namespace BSFaceGenDB
{
    namespace FG
    {
        struct CoordData;
    }
}

namespace BSResource
{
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

    enum EntryCacheTryReleaseResult
    {
        ECTRR_SUCCESS = 0,
        ECTRR_NO_LOCK = 1,
        ECTRR_NO_RELEASE = 2,
        ECTRR_NOT_FOUND = 3
    };

    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    struct EntryBase
    {
        unsigned int CASCtrl(unsigned int auiNewValue, unsigned int auiCompareValue)
        {
            return Ctrl.CAS(auiNewValue, auiCompareValue);
        }
        const ID& QNameID() const { return NameID; }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;
        uint8_t unknown010[0x8];
    };

    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry* pNext;
        T Data;
        unsigned int UserFlags;
    };

    struct DAP;

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args, class Policy, unsigned int Count>
    struct EntryCacheTraits;

    template <class Traits>
    class REntryCache;

    typedef Entry<BSFaceGenDB::FG::CoordData*, void> CoordDataEntry;

    typedef EntryCacheTraits<BSFaceGenDB::FG::CoordData*, void, DAP, 64> CoordDataCacheTraits;

    typedef bool CoordDataIsReleasable(const ID& arID, BSFaceGenDB::FG::CoordData* const& arData);

    template <>
    class REntryCache<CoordDataCacheTraits>
    {
    public:
        static const unsigned int WRITE_MARK = 0x80000000;

        EntryCacheTryReleaseResult FUN_1400e9220(CoordDataEntry* apEntry, CoordDataIsReleasable& arIsReleasable, bool abWaitLock);

    private:
        static CoordDataEntry* QTombstone()
        {
            return reinterpret_cast<CoordDataEntry*>(DAT_1436d4350);
        }
        void ReleaseWriteCtrl()
        {
            _mm_mfence();
            Ctrl.AtomicSet(0);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        CoordDataEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        uint8_t unknown024[0x5C];
    };

    typedef REntryCache<CoordDataCacheTraits> CoordDataCache;
}

using namespace BSResource;

EntryCacheTryReleaseResult CoordDataCache::FUN_1400e9220(CoordDataEntry* apEntry,
                                                         CoordDataIsReleasable& arIsReleasable,
                                                         bool abWaitLock)
{
    EntryCacheTryReleaseResult result = ECTRR_NO_LOCK;
    BSSafeSleep sleeper;
    bool retry = abWaitLock;
    do
    {
        if (Ctrl.CAS(WRITE_MARK, 0) == 0)
        {
            _mm_mfence();
            result = ECTRR_NO_RELEASE;
            if (arIsReleasable(apEntry->QNameID(), apEntry->QData()) && apEntry->CASCtrl(RS_DESTROYING, RS_RELEASING) == RS_RELEASING)
            {
                unsigned int count = TableSize;
                unsigned int mask = TableSize - 1;
                unsigned int index = apEntry->QNameID().uiFile & mask;
                result = ECTRR_NOT_FOUND;
                do
                {
                    CoordDataEntry* pEntry = ppTable[index];
                    if (pEntry == apEntry)
                    {
                        ppTable[index] = QTombstone();
                        ++TombstoneCount;
                        --Active;
                        result = ECTRR_SUCCESS;
                        break;
                    }
                    if (!pEntry)
                        count = 1;
                    else
                        index = (index * 5 + 1) & mask;
                } while (--count != 0);
            }
            ReleaseWriteCtrl();
            retry = false;
        }
        else if (retry)
        {
            sleeper.Sleep();
        }
    } while (retry);
    return result;
}
}   // namespace f4m_1400e9220

// @f4 0x1400e9340
namespace f4m_1400e9340 {
// src: PC_PDB_2019 0x1400e9340 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (member, CAS, AtomicSet)
template <class T>
class BSTAtomicValue
{
public:
    T CAS(T aNewValue, T aCompareValue)
    {
        return _InterlockedCompareExchange((long*)&Value, aNewValue, aCompareValue);
    }
    void AtomicSet(T aValue) { _InterlockedExchange((long*)&Value, aValue); }

    T Value;
};

// src: PDB 1.10.155 (member, the constructor, Sleep)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

extern unsigned char DAT_1436d434c[4];

namespace BSFaceGenDB
{
    namespace TRI { class TriData; struct DBTraits; }
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy>
class BSTSmartPointer { T* pointer; };
typedef BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount> TriDataPtr;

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

    // src: PDB 1.10.155 (enumerators)
    enum EntryCacheTryReleaseResult
    {
        ECTRR_SUCCESS = 0,
        ECTRR_NO_LOCK = 1,
        ECTRR_NO_RELEASE = 2,
        ECTRR_NOT_FOUND = 3
    };

    // src: PDB 1.10.155 (members)
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PDB 1.10.155 (member)
    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    // src: PDB 1.10.155 (members, CASCtrl, QNameID)
    struct EntryBase
    {
        unsigned int CASCtrl(unsigned int auiNewValue, unsigned int auiCompareValue)
        {
            return Ctrl.CAS(auiNewValue, auiCompareValue);
        }
        const ID& QNameID() const { return NameID; }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;  // 0C
        uint8_t unknown010[0x8];
    };

    // src: PDB 1.10.155 (members, QData)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry* pNext;  // 18
        T Data;        // 20
        unsigned int UserFlags;
    };

    struct DAP;

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args, class Policy, unsigned int Count>
    struct EntryCacheTraits;

    template <class Traits>
    class REntryCache;

    typedef Entry<TriDataPtr,
                  EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs>
        TriDataEntry;

    typedef EntryCacheTraits<TriDataPtr,
                             EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs,
                             DAP, 64>
        TriDataCacheTraits;

    // src: PDB 1.10.155 (WRITE_MARK, members, QTombstone, ReleaseWriteCtrl, TryRelease)
    template <>
    class REntryCache<TriDataCacheTraits>
    {
    public:
        static const unsigned int WRITE_MARK = 0x80000000;

        template <class IsReleasable>
        EntryCacheTryReleaseResult TryRelease(TriDataEntry* apEntry, IsReleasable& arIsReleasable, bool abWaitLock);

    private:
        static TriDataEntry* QTombstone()
        {
            // The function-local static deadbeef (four bytes, DE AD BE EF), read through its placeholder because the
            // checker cannot bind it. src: PDB 1.10.155 (the static's name)
            return reinterpret_cast<TriDataEntry*>(DAT_1436d434c);
        }
        void ReleaseWriteCtrl()
        {
            _mm_mfence();
            Ctrl.AtomicSet(0);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        TriDataEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        uint8_t unknown024[0x5C];
    };

    typedef REntryCache<TriDataCacheTraits> TriDataCache;

    typedef bool TriDataIsReleasable(const ID& arID, TriDataPtr const& arData);
}

namespace BSResource
{
    // src: PC_PDB_2019 0x1400e9340
    template <>
    EntryCacheTryReleaseResult TriDataCache::TryRelease<TriDataIsReleasable>(TriDataEntry* apEntry,
                                                                                TriDataIsReleasable& arIsReleasable,
                                                                                bool abWaitLock)
    {
        EntryCacheTryReleaseResult result = ECTRR_NO_LOCK;
        BSSafeSleep sleeper;
        bool retry = abWaitLock;
        do
        {
            if (Ctrl.CAS(WRITE_MARK, 0) == 0)
            {
                _mm_mfence();
                result = ECTRR_NO_RELEASE;
                if (arIsReleasable(apEntry->QNameID(), apEntry->QData()) && apEntry->CASCtrl(RS_DESTROYING, RS_RELEASING) == RS_RELEASING)
                {
                unsigned int count = TableSize;
                unsigned int mask = TableSize - 1;
                unsigned int index = apEntry->QNameID().uiFile & mask;
                result = ECTRR_NOT_FOUND;
                do
                {
                    TriDataEntry* pEntry = ppTable[index];
                    if (pEntry == apEntry)
                    {
                        ppTable[index] = QTombstone();
                        ++TombstoneCount;
                        --Active;
                        result = ECTRR_SUCCESS;
                        break;
                    }
                    if (!pEntry)
                        count = 1;
                    else
                        index = (index * 5 + 1) & mask;
                } while (--count != 0);
                }
                ReleaseWriteCtrl();
                retry = false;
            }
            else if (retry)
            {
                sleeper.Sleep();
            }
        } while (retry);
        return result;
    }
}
}   // namespace f4m_1400e9340

// @f4 0x1400e9460
namespace f4m_1400e9460 {
// src: PC_PDB_2019 0x1400e9460 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (member, CAS, AtomicSet)
template <class T>
class BSTAtomicValue
{
public:
    T CAS(T aNewValue, T aCompareValue)
    {
        return _InterlockedCompareExchange((long*)&Value, aNewValue, aCompareValue);
    }
    void AtomicSet(T aValue) { _InterlockedExchange((long*)&Value, aValue); }

    T Value;
};

// src: PDB 1.10.155 (member, the constructor, Sleep)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

extern unsigned char DAT_1436d4100[4];

class NiNode;
template <class T> class NiPointer { T* m_pObject; };

namespace BSModelDB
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

    // src: PDB 1.10.155 (enumerators)
    enum EntryCacheTryReleaseResult
    {
        ECTRR_SUCCESS = 0,
        ECTRR_NO_LOCK = 1,
        ECTRR_NO_RELEASE = 2,
        ECTRR_NOT_FOUND = 3
    };

    // src: PDB 1.10.155 (members)
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PDB 1.10.155 (member)
    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    // src: PDB 1.10.155 (members, CASCtrl, QNameID)
    struct EntryBase
    {
        unsigned int CASCtrl(unsigned int auiNewValue, unsigned int auiCompareValue)
        {
            return Ctrl.CAS(auiNewValue, auiCompareValue);
        }
        const ID& QNameID() const { return NameID; }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;  // 0C
        uint8_t unknown010[0x8];
    };

    // src: PDB 1.10.155 (members, QData)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry* pNext;  // 18
        T Data;        // 20
        unsigned int UserFlags;
    };

    struct DAP;

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args, class Policy, unsigned int Count>
    struct EntryCacheTraits;

    template <class Traits>
    class REntryCache;

    typedef Entry<NiPointer<NiNode>,
                  EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs>
        ModelEntry;

    typedef EntryCacheTraits<NiPointer<NiNode>,
                             EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs,
                             DAP, 64>
        ModelCacheTraits;

    // src: PDB 1.10.155 (WRITE_MARK, members, QTombstone, ReleaseWriteCtrl, TryRelease)
    template <>
    class REntryCache<ModelCacheTraits>
    {
    public:
        static const unsigned int WRITE_MARK = 0x80000000;

        template <class IsReleasable>
        EntryCacheTryReleaseResult TryRelease(ModelEntry* apEntry, IsReleasable& arIsReleasable, bool abWaitLock);

    private:
        static ModelEntry* QTombstone()
        {
            // The function-local static deadbeef (four bytes, DE AD BE EF), read through its placeholder because the
            // checker cannot bind it. src: PDB 1.10.155 (the static's name)
            return reinterpret_cast<ModelEntry*>(DAT_1436d4100);
        }
        void ReleaseWriteCtrl()
        {
            _mm_mfence();
            Ctrl.AtomicSet(0);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        ModelEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        uint8_t unknown024[0x5C];
    };

    typedef REntryCache<ModelCacheTraits> ModelCache;

    typedef bool ModelIsReleasable(const ID& arID, NiPointer<NiNode> const& arData);
}

namespace BSResource
{
    // src: PC_PDB_2019 0x1400e9460
    template <>
    EntryCacheTryReleaseResult ModelCache::TryRelease<ModelIsReleasable>(ModelEntry* apEntry,
                                                                                ModelIsReleasable& arIsReleasable,
                                                                                bool abWaitLock)
    {
        EntryCacheTryReleaseResult result = ECTRR_NO_LOCK;
        BSSafeSleep sleeper;
        bool retry = abWaitLock;
        do
        {
            if (Ctrl.CAS(WRITE_MARK, 0) == 0)
            {
                _mm_mfence();
                result = ECTRR_NO_RELEASE;
                if (arIsReleasable(apEntry->QNameID(), apEntry->QData()) && apEntry->CASCtrl(RS_DESTROYING, RS_RELEASING) == RS_RELEASING)
                {
                unsigned int count = TableSize;
                unsigned int mask = TableSize - 1;
                unsigned int index = apEntry->QNameID().uiFile & mask;
                result = ECTRR_NOT_FOUND;
                do
                {
                    ModelEntry* pEntry = ppTable[index];
                    if (pEntry == apEntry)
                    {
                        ppTable[index] = QTombstone();
                        ++TombstoneCount;
                        --Active;
                        result = ECTRR_SUCCESS;
                        break;
                    }
                    if (!pEntry)
                        count = 1;
                    else
                        index = (index * 5 + 1) & mask;
                } while (--count != 0);
                }
                ReleaseWriteCtrl();
                retry = false;
            }
            else if (retry)
            {
                sleeper.Sleep();
            }
        } while (retry);
        return result;
    }
}
}   // namespace f4m_1400e9460

// @f4 0x1400e9700
namespace f4m_1400e9700 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1400e9700(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1400e9700

// @f4 0x1400e9740
namespace f4m_1400e9740 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1400e9740(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1400e9740

// @f4 0x1400e9a50
namespace f4m_1400e9a50 {
// BSFaceGenDB::TRI::DBTraits::ArgsType::ArgsType — src: PC_PDB_2019 0x1400e9a50
struct ArgsType {
    void* WrinkleMapPath;
    unsigned int uiBaseVertexCount;
    bool bHair;
    bool bOverrideBaseVertexCount;
    bool bHasWrinkleData;
};

void FUN_141b41ca0(ArgsType* object);

ArgsType* FUN_1400e9a50(ArgsType* object) {
    FUN_141b41ca0(object);
    object->uiBaseVertexCount = 0;
    object->bHair = false;
    object->bOverrideBaseVertexCount = false;
    ArgsType* result = object;
    result->bHasWrinkleData = false;
    return result;
}
}   // namespace f4m_1400e9a50

// @f4 0x1400e9a80
namespace f4m_1400e9a80 {
uint64_t FUN_141ca4bd0(uint64_t, uint32_t, uint8_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char DAT_142c54e18[];

uint64_t FUN_1400e9a80(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_141ca4bd0(arg1, 0, 1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c54e18);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = arg3;
    if (arg3 == 0) {
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg3)->value);
    return arg1;
}
}   // namespace f4m_1400e9a80

// @f4 0x1400e9ad0
namespace f4m_1400e9ad0 {
// src: reasoned — owns a named Windows event handle.
class WindowsEvent {
public:
    WindowsEvent(bool manualReset, bool initialState, const char* name);
    HANDLE handle;
};
WindowsEvent::WindowsEvent(bool manualReset, bool initialState, const char* name)
    : handle(CreateEventA(0, manualReset, initialState, name))
{}
}   // namespace f4m_1400e9ad0

// @f4 0x1400e9b10
namespace f4m_1400e9b10 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned char u8;
	char pad09[0x7];
	Member10 k10;
};
void FUN_141b41ca0(void* apThis);

Object* FUN_1400e9b10(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 1;
	FUN_141b41ca0(&apThis->k10);
	return apThis;
}
}   // namespace f4m_1400e9b10

// @f4 0x1400e9b40
namespace f4m_1400e9b40 {
extern void FUN_14035c010(void* object);
extern void FUN_141b41ca0(void* lock);
// src: reasoned — initializes the object base and its embedded lock.
void* InitializeObjectAndEmbeddedLock(void* object)
{
    FUN_14035c010(object);
    FUN_141b41ca0(static_cast<uint8_t*>(object) + 0x18);
    return object;
}
}   // namespace f4m_1400e9b40

// @f4 0x1400e9b60
namespace f4m_1400e9b60 {
extern "C" void FUN_141b41ca0(void* string);

struct Self
{
    uint8_t m_kString0[8]; // 0x00
    uint8_t m_b08;         // 0x08
    uint8_t m_b09;         // 0x09
    uint8_t m_b0a;         // 0x0a
    uint8_t m_b0b;         // 0x0b
    uint8_t m_b0c;         // 0x0c
    uint8_t m_b0d;         // 0x0d
    uint8_t m_b0e;         // 0x0e
    uint8_t m_auGap0f[1];
    uint8_t m_kString10[8];
};

Self* FUN_1400e9b60(Self* self)
{
    FUN_141b41ca0(self);
    self->m_b08 = 0;
    self->m_b09 = 0;
    self->m_b0a = 0;
    self->m_b0b = 0;
    self->m_b0c = 0;
    self->m_b0d = 0;
    self->m_b0e = 0;
    FUN_141b41ca0(self->m_kString10);
    return self;
}
}   // namespace f4m_1400e9b60

// @f4 0x1400e9d50
namespace f4m_1400e9d50 {
struct Object
{
	void** pVtable;
	char pad08[0x58];
	void** pVtable60;
	char pad68[0x68];
	unsigned __int64 ud0;
	unsigned __int64 ud8;
};
extern void* DAT_142c54898[];
void FUN_141c97a50(Object* apThis);
extern void* DAT_142c54950[];

Object* FUN_1400e9d50(Object* apThis)
{
	FUN_141c97a50(apThis);
	apThis->pVtable = DAT_142c54898;
	apThis->pVtable60 = DAT_142c54950;
	apThis->ud0 = 0;
	apThis->ud8 = 0;
	return apThis;
}
}   // namespace f4m_1400e9d50

// @f4 0x1400e9d90
namespace f4m_1400e9d90 {
// A 32-bit object handle, copied when passed by value.
struct QueuedHead_Handle
{
    QueuedHead_Handle(const QueuedHead_Handle& other) : value(other.value) {}
    uint32_t value;
};

class QueuedHead;

// The QueuedReference-style base constructor (out of line).
void FUN_14067abf0(QueuedHead* head, int unused, QueuedHead_Handle handle, bool a, bool b, bool c, uint32_t d, void* e);

// The intermediate base, holding the fields this class clears.
class QueuedHeadBase_1400e9d90
{
public:
    QueuedHeadBase_1400e9d90() {}
    virtual ~QueuedHeadBase_1400e9d90() {}

    uint8_t  unk08[0x80];
    uint8_t  unk88; // 0x88
    uint8_t  unk89; // 0x89
};

// src: RTTI
class QueuedHead : public QueuedHeadBase_1400e9d90
{
public:
    QueuedHead() { unk88 = 0; unk89 = 0; }
    virtual ~QueuedHead() {}

    QueuedHead* FUN_1400e9d90(const QueuedHead_Handle& handle, bool a, bool b, bool c, uint32_t d, void* e);
};

// Constructor: the base, then this class's vtable and the cleared word.
QueuedHead* QueuedHead::FUN_1400e9d90(const QueuedHead_Handle& handle, bool a, bool b, bool c, uint32_t d, void* e)
{
    FUN_14067abf0(this, 0, handle, a, b, c, d, e);
    this->QueuedHead::QueuedHead();
    return this;
}
}   // namespace f4m_1400e9d90

// @f4 0x1400e9fd0
namespace f4m_1400e9fd0 {
void FUN_142040960(unsigned __int64, unsigned __int64);

unsigned __int64 FUN_1400e9fd0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	FUN_142040960(auiArg1, auiArg2);
	return auiArg0;
}
}   // namespace f4m_1400e9fd0

// @f4 0x1400e9ff0
namespace f4m_1400e9ff0 {
extern "C" void FUN_142040960(void* parameters);

// src: reasoned name
void* ConfigureMemoryDefaults(void* self)
{
    uint64_t parameters[8];
    memset(parameters, 0, sizeof(uint32_t));
    parameters[1] = 0x10;
    parameters[2] = 0x4000;
    parameters[3] = 0x4000;
    parameters[4] = 0x40000;
    parameters[5] = 0;
    parameters[6] = 1;
    parameters[7] = 0;
    FUN_142040960(parameters);
    return self;
}
}   // namespace f4m_1400e9ff0
