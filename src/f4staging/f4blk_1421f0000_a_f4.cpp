// src/f4staging/f4blk_1421f0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <new>

// @f4 0x1421fa410
namespace f4m_1421fa410 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

namespace Scaleform {

class String {
public:
    struct NoCaseHashFunctor {};
    void* pData;
};

template<class C, class HashF>
struct StringLH_HashNode {
    struct NodeHashF {};
};

template<class N, class H>
class HashsetCachedNodeEntry {};

template<class C, int SID, class HashF, class NodeT, class EntryT>
class StringHashLH {
    void* pTable;
};

struct Lock {
    char cs[40];
    void DoLock() { EnterCriticalSection(cs); }
    void Unlock() { LeaveCriticalSection(cs); }
    struct Locker {
        Lock* pLock;
        Locker(Lock* l) : pLock(l) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};

namespace GFx {

typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> FrameNode;
typedef StringHashLH<unsigned int, 2, String::NoCaseHashFunctor, FrameNode,
                     HashsetCachedNodeEntry<FrameNode, FrameNode::NodeHashF> > NamedFramesHash;

struct MovieDataDef {
    static const String* TranslateNumberToFrameString(const NamedFramesHash& namedFrames,
                                                      unsigned int frameNumber,
                                                      unsigned int* exactFrameNumberForLabel);
    struct LoadTaskData {
        char pad0[0xe4];
        int LoadState;
        char pad1[0x190 - 0xe8];
        Lock PlaylistLock;
        char pad2[0x1f0 - 0x190 - sizeof(Lock)];
        NamedFramesHash NamedFrames;
        const String* GetFrameLabel(unsigned int frameNumber, unsigned int* exactFrameNumberForLabel) const;
    };
};

// src: PC_PDB_2019 0x1421fa410
const String* MovieDataDef::LoadTaskData::GetFrameLabel(unsigned int frameNumber, unsigned int* exactFrameNumberForLabel) const
{
    if (LoadState >= 2)
        return TranslateNumberToFrameString(NamedFrames, frameNumber, exactFrameNumberForLabel);
    Lock::Locker lock(const_cast<Lock*>(&PlaylistLock));
    return TranslateNumberToFrameString(NamedFrames, frameNumber, exactFrameNumberForLabel);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421fa410

// @f4 0x1421fa4b0
namespace f4m_1421fa4b0 {
// src: PC_PDB_2019 0x1421fa4b0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, copy constructor)
    class String
    {
    public:
        String(const String& source);

        // src: PDB 1.10.155 (NoCaseHashFunctor)
        struct NoCaseHashFunctor
        {
        };

        uint64_t unknown000[0x1];
    };

    // src: PDB 1.10.155 (base)
    class StringLH : public String
    {
    };

    // src: PDB 1.10.155 (member, DoLock, Unlock)
    class Lock
    {
    public:
        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (Construct)
    template <class T>
    struct ConstructorMov
    {
        static void Construct(void* place, const T& source) { ::new (place) T(source); }
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorGH : public ConstructorMov<T>
    {
    };

    template <class T, int Id>
    struct AllocatorLH;

    // src: PDB 1.10.155 (members, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* heapAddr, unsigned __int64 newSize);

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members, NodeHashF, NodeAltHashF)
    template <class T, class Hasher>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        T Second;
    };

    // src: PDB 1.10.155 (members, IsEmpty)
    template <class T, class Hasher>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        T Value;
    };

    // src: PDB 1.10.155 (member, TableType, E, ConstIterator, Begin, End)
    template <class T, class Hasher, class AltHasher, class Allocation, class Element>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        const Element& E(unsigned __int64 index) const { return reinterpret_cast<const Element*>(pTable + 1)[index]; }

        struct ConstIterator
        {
            ConstIterator(const HashSetBase* owner, __int64 index) : pHash(owner), Index(index) {}

            const T* operator->() const { return &pHash->E(Index).Value; }

            // step to the next filled entry
            void operator++()
            {
                if (Index <= (__int64)pHash->pTable->SizeMask)
                {
                    Index++;
                    while ((unsigned __int64)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    {
                        Index++;
                    }
                }
            }

            bool IsEnd() const
            {
                return pHash == 0 || pHash->pTable == 0 || Index > (__int64)pHash->pTable->SizeMask;
            }

            bool operator==(const ConstIterator& other) const
            {
                if (IsEnd() && other.IsEnd())
                {
                    return true;
                }
                return pHash == other.pHash && Index == other.Index;
            }

            bool operator!=(const ConstIterator& other) const { return !(*this == other); }

            const HashSetBase* pHash;
            __int64 Index;
        };

        // src: PDB 1.10.155 (Iterator, base)
        struct Iterator : public ConstIterator
        {
            Iterator(const HashSetBase* owner, __int64 index) : ConstIterator(owner, index) {}
        };

        Iterator Begin()
        {
            if (pTable == 0)
            {
                return Iterator(0, 0);
            }
            unsigned __int64 first = 0;
            while (first <= pTable->SizeMask && E(first).IsEmpty())
            {
                first++;
            }
            return Iterator(this, first);
        }

        Iterator End() { return Iterator(0, 0); }

        ConstIterator Begin() const { return const_cast<HashSetBase*>(this)->Begin(); }
        ConstIterator End() const { return const_cast<HashSetBase*>(this)->End(); }

        TableType* pTable;
    };

    // src: PDB 1.10.155 (member mHash, Begin, End; the member's set type is written as its HashSetBase base)
    template <class T, int Id, class Hasher, class Node, class Element>
    class StringHashLH
    {
    public:
        typedef HashSetBase<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, AllocatorLH<T, Id>, Element>
            Container;
        typedef typename Container::ConstIterator ConstIterator;

        ConstIterator Begin() const { return mHash.Begin(); }
        ConstIterator End() const { return mHash.End(); }

        Container mHash;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (nested data, members, GetFrameLabels)
        class MovieDataDef
        {
        public:
            enum MovieLoadState
            {
                LS_Uninitialized = 0,
                LS_LoadingFrames = 1,
                LS_LoadFinished = 2
            };

            class LoadTaskData
            {
            public:
                Array<String, 2, ArrayDefaultPolicy>* GetFrameLabels(unsigned int frameNumber,
                                                                     Array<String, 2, ArrayDefaultPolicy>* destArr) const;

                uint8_t unknown000[0xe4];
                MovieLoadState LoadState;
                uint8_t unknown0e8[0xa8];
                mutable Lock PlaylistLock;
                uint8_t unknown1b8[0x38];
                StringHashLH<unsigned int, 2, String::NoCaseHashFunctor,
                             StringLH_HashNode<unsigned int, String::NoCaseHashFunctor>,
                             HashsetCachedNodeEntry<StringLH_HashNode<unsigned int, String::NoCaseHashFunctor>,
                                                    StringLH_HashNode<unsigned int,
                                                                      String::NoCaseHashFunctor>::NodeHashF> >
                    NamedFrames;
                uint8_t unknown1f8[0x18];
            };
        };

        Array<String, 2, ArrayDefaultPolicy>* MovieDataDef::LoadTaskData::GetFrameLabels(
            unsigned int frameNumber, Array<String, 2, ArrayDefaultPolicy>* destArr) const
        {
            // the frame names are only locked while loading is still going on
            bool heldLock = false;
            if (LoadState < LS_LoadFinished)
            {
                PlaylistLock.DoLock();
                heldLock = true;
            }

            typedef StringHashLH<unsigned int, 2, String::NoCaseHashFunctor,
                                 StringLH_HashNode<unsigned int, String::NoCaseHashFunctor>,
                                 HashsetCachedNodeEntry<StringLH_HashNode<unsigned int, String::NoCaseHashFunctor>,
                                                        StringLH_HashNode<unsigned int,
                                                                          String::NoCaseHashFunctor>::NodeHashF> >
                FrameHash;
            FrameHash::ConstIterator it = NamedFrames.Begin();
            int count = 0;
            while (it != NamedFrames.End())
            {
                if (frameNumber == it->Second)
                {
                    destArr->PushBack(it->First);
                    ++count;
                }
                ++it;
            }

            if (heldLock)
            {
                PlaylistLock.Unlock();
            }
            return count ? destArr : 0;
        }
    }
}
}   // namespace f4m_1421fa4b0

// @f4 0x1421fade0
namespace f4m_1421fade0 {
// Frame-name lookup table (src: PDB 1.10.155)
struct NamedFramesMap
{
    uint8_t opaque[0x40];
};

extern bool FUN_1421fe560(const NamedFramesMap* frames, const char* label,
                          unsigned int* frameNumber, bool translateNumbers);

// Scoped lock over a Windows critical section (src: reasoned)
class ScopedLock
{
public:
    explicit ScopedLock(CRITICAL_SECTION* section) : section_(section) { EnterCriticalSection(section_); }
    ~ScopedLock() { LeaveCriticalSection(section_); }

private:
    CRITICAL_SECTION* section_;
};

namespace Scaleform {
namespace GFx {
namespace MovieDataDef {

// Layout from the 2019-10-20 symbols (src: PC_PDB_2019 0x1421fade0)
class LoadTaskData
{
public:
    bool GetLabeledFrame(char const* label, unsigned int* frameNumber, bool translateNumbers) const;

private:
    uint8_t pad0[0xe4];
    int32_t loadState; // 0xe4
    uint8_t pad1[0x190 - 0xe4 - 4];
    mutable CRITICAL_SECTION playlistLock; // 0x190
    uint8_t pad2[0x1f0 - 0x190 - sizeof(CRITICAL_SECTION)];
    NamedFramesMap namedFrames; // 0x1f0
};

// src: PC_PDB_2019 0x1421fade0
bool LoadTaskData::GetLabeledFrame(char const* label, unsigned int* frameNumber, bool translateNumbers) const
{
    if (loadState >= 2)
        return FUN_1421fe560(&namedFrames, label, frameNumber, translateNumbers);

    ScopedLock lock(&playlistLock);
    return FUN_1421fe560(&namedFrames, label, frameNumber, translateNumbers);
}

} // namespace MovieDataDef
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421fade0

// @f4 0x1421fafe0
namespace f4m_1421fafe0 {
struct CRITICAL_SECTION
{
    void* DebugInfo;                                        // +0x00
    long LockCount;                                         // +0x08
    long RecursionCount;                                    // +0x0C
    void* OwningThread;                                     // +0x10
    void* LockSemaphore;                                    // +0x18
    unsigned __int64 SpinCount;                             // +0x20
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

namespace Scaleform
{
// A critical section with the engine's lock interface.
class Lock
{
public:
    void Enter() { EnterCriticalSection(&m_cs); }
    void Leave() { LeaveCriticalSection(&m_cs); }

    CRITICAL_SECTION m_cs;                                  // +0x00
};

class LockGuard
{
public:
    explicit LockGuard(Lock& rLock) : m_pLock(&rLock) { m_pLock->Enter(); }
    ~LockGuard() { m_pLock->Leave(); }

private:
    Lock* m_pLock;
};

namespace GFx
{
class Resource
{
public:
    bool AddRef_NotZero();
};

class MovieDefImpl : public Resource
{
public:
    class BindTaskData
    {
    public:
        MovieDefImpl* GetMovieDefImplAddRef();

        unsigned char m_pad_0000[0x20];                     // +0x00
        MovieDefImpl* pDefImpl_Unsafe;                      // +0x20
        unsigned char m_pad_0028[0x98 - 0x28];              // +0x28
        Lock ImportSourceLock;                              // +0x98
    };
};
}
}

// src: PC_PDB_2019 0x1421fafe0
Scaleform::GFx::MovieDefImpl* Scaleform::GFx::MovieDefImpl::BindTaskData::GetMovieDefImplAddRef()
{
    Scaleform::LockGuard kGuard(ImportSourceLock);

    return (pDefImpl_Unsafe && pDefImpl_Unsafe->AddRef_NotZero()) ? pDefImpl_Unsafe : 0;
}
}   // namespace f4m_1421fafe0
