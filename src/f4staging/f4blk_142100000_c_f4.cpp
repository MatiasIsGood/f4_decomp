// src/f4staging/f4blk_142100000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14210cc50
namespace f4m_14210cc50 {
// src: PC_PDB_2019 0x14210cc50
// Scaleform::HashSetBase<StatePtr,...>::setRawCapacity (Scaleform/GFx/GFx_PlayerImpl.cpp, Scaleform Hash.h): resizes
// the state bag's hash set to a power of two (at least 8), moving every entry into the new table; a size of 0 clears it.

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned char UByte;

    // src: Scaleform SDK (AllocInfo, release build: the stat id only)
    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: Scaleform SDK (MemoryHeap: Alloc is virtual slot 10, Free slot 12)
    class MemoryHeap
    {
    public:
        virtual void VirtualSlot00();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void VirtualSlot11();
        virtual void Free(void* ptr);
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

    namespace Alg
    {
        UByte UpperBit(UPInt val);
    }

    // src: Scaleform SDK (RefCountVImpl: virtual, reference count at +8)
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();

        volatile int RefCount;   // 08
    };

    void FUN_14210ec90(RefCountVImpl* pobject);  // RefCountVImpl::Release

    // src: Scaleform SDK (AllocatorGH: allocates from the global heap with a stat id)
    template <class T, int Stat>
    struct AllocatorGH
    {
        static void* Alloc(void*, UPInt size, const char*, unsigned)
        {
            AllocInfo info(Stat);
            return DAT_146577eb0->Alloc(size, &info);
        }
        static void Free(void* p)
        {
            if (p)
                DAT_146577eb0->Free(p);
        }
    };

    // src: Scaleform SDK (HashsetCachedEntry)
    template <class C, class HashF>
    class HashsetCachedEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Clear()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;   // 00
        UPInt HashValue;     // 08
        C Value;             // 10
    };

    // src: Scaleform SDK (HashSetBase, reduced to what setRawCapacity uses)
    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        enum
        {
            HashMinSize = 8
        };

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        HashSetBase() : pTable(0) {}
        ~HashSetBase()
        {
            if (pTable)
                Clear();
        }

        void Clear();

        template <class CRef>
        void Add(void* pheapAddr, const CRef& key)
        {
            UPInt hashValue = HashF()(key);
            add(pheapAddr, key, hashValue);
        }

        Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    private:
        template <class CRef>
        void add(void* pheapAddr, const CRef& key, UPInt hashValue);

        void setRawCapacity(void* pheapAddr, UPInt newSize);

        TableType* pTable;   // 00
    };

    namespace GFx
    {
        namespace StateBagImpl
        {
            // src: Scaleform SDK (GFx::State: its state type after the reference-counted base)
            struct State : public RefCountVImpl
            {
                int SType;               // 10
            };

            // src: Scaleform SDK (StateBagImpl::StatePtr)
            struct StatePtr
            {
                ~StatePtr()
                {
                    if (pState)
                        FUN_14210ec90(pState);
                }

                State* pState;
            };

            // src: Scaleform SDK (StateBagImpl::StatePtrHashOp: hashes by state type)
            struct StatePtrHashOp
            {
                UPInt operator()(const StatePtr& p) const { return (UPInt)p.pState->SType; }
            };
        }
    }

    typedef HashSetBase<GFx::StateBagImpl::StatePtr, GFx::StateBagImpl::StatePtrHashOp, GFx::StateBagImpl::StatePtrHashOp,
        AllocatorGH<GFx::StateBagImpl::StatePtr, 2>,
        HashsetCachedEntry<GFx::StateBagImpl::StatePtr, GFx::StateBagImpl::StatePtrHashOp> > StatePtrHashSet;

    template <>
    void StatePtrHashSet::setRawCapacity(void* pheapAddr, UPInt newSize)
    {
        if (newSize == 0)
        {
            Clear();
            return;
        }

        if (newSize < HashMinSize)
            newSize = HashMinSize;
        else
        {
            newSize = UPInt(1) << (Alg::UpperBit(newSize - 1) + 1);
        }

        StatePtrHashSet newHash;
        newHash.pTable = (TableType*)AllocatorGH<GFx::StateBagImpl::StatePtr, 2>::Alloc(pheapAddr,
            sizeof(TableType) + sizeof(HashsetCachedEntry<GFx::StateBagImpl::StatePtr, GFx::StateBagImpl::StatePtrHashOp>) * newSize, 0, 0);
        newHash.pTable->EntryCount = 0;
        newHash.pTable->SizeMask = newSize - 1;
        UPInt i, n;

        for (i = 0; i < newSize; i++)
            newHash.E(i).NextInChain = -2;

        if (pTable)
        {
            for (i = 0, n = pTable->SizeMask; i <= n; i++)
            {
                HashsetCachedEntry<GFx::StateBagImpl::StatePtr, GFx::StateBagImpl::StatePtrHashOp>* e = &E(i);
                if (e->IsEmpty() == false)
                {
                    newHash.Add(pheapAddr, e->Value);
                    e->Clear();
                }
            }

            AllocatorGH<GFx::StateBagImpl::StatePtr, 2>::Free(pTable);
        }

        pTable = newHash.pTable;
        newHash.pTable = 0;
    }
}
}   // namespace f4m_14210cc50

// @f4 0x14210cda0
namespace f4m_14210cda0 {
// src: PC_PDB_2019 0x14210cda0
// Scaleform::HashSetBase<Ptr<Render::Font>,...>::setRawCapacity (Scaleform/GFx/GFx_PlayerImpl.cpp, Scaleform Hash.h): resizes
// a font hash set to a power of two (at least 8), moving every entry into the new table; a size of 0 clears it.

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned char UByte;

    // src: Scaleform SDK (AllocInfo, release build: the stat id only)
    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: Scaleform SDK (MemoryHeap: Alloc is virtual slot 10, Free slot 12)
    class MemoryHeap
    {
    public:
        virtual void VirtualSlot00();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void VirtualSlot11();
        virtual void Free(void* ptr);
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

    namespace Alg
    {
        UByte UpperBit(UPInt val);
    }

    // src: Scaleform SDK (RefCountVImpl: virtual, reference count at +8)
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();

        volatile int RefCount;   // 08
    };

    void FUN_14210ec90(RefCountVImpl* pobject);  // RefCountVImpl::Release

    // src: Scaleform SDK (AllocatorGH: allocates from the global heap with a stat id)
    template <class T, int Stat>
    struct AllocatorGH
    {
        static void* Alloc(void*, UPInt size, const char*, unsigned)
        {
            AllocInfo info(Stat);
            return DAT_146577eb0->Alloc(size, &info);
        }
        static void Free(void* p)
        {
            if (p)
                DAT_146577eb0->Free(p);
        }
    };

    // src: Scaleform SDK (HashsetCachedEntry)
    template <class C, class HashF>
    class HashsetCachedEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Clear()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;   // 00
        UPInt HashValue;     // 08
        C Value;             // 10
    };

    // src: Scaleform SDK (HashSetBase, reduced to what setRawCapacity uses)
    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        enum
        {
            HashMinSize = 8
        };

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        HashSetBase() : pTable(0) {}
        ~HashSetBase()
        {
            if (pTable)
                Clear();
        }

        void Clear();

        template <class CRef>
        void Add(void* pheapAddr, const CRef& key)
        {
            UPInt hashValue = HashF()(key);
            add(pheapAddr, key, hashValue);
        }

        Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    private:
        template <class CRef>
        void add(void* pheapAddr, const CRef& key, UPInt hashValue);

        void setRawCapacity(void* pheapAddr, UPInt newSize);

        TableType* pTable;   // 00
    };

    // src: Scaleform SDK (Render::Font: reference-counted, virtual)
    namespace Render
    {
        class Font : public RefCountVImpl
        {
        };
    }

    // src: Scaleform SDK (Ptr<C>: releases its object when destroyed)
    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                FUN_14210ec90(pObject);
        }

        C* pObject;
    };

    // src: Scaleform SDK (FixedSizeHash: SDBM hash over the raw bytes of the value)
    template <class C>
    class FixedSizeHash
    {
    public:
        static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
        {
            const UByte* data = (const UByte*)data_in;
            UPInt h = seed;
            while (size > 0)
            {
                size--;
                h = (h << 16) + (h << 6) - h + (UPInt)data[size];
            }
            return h;
        }

        UPInt operator()(const C& data) const { return SDBM_Hash(&data, sizeof(C)); }
    };

    typedef HashSetBase<Ptr<Render::Font>, FixedSizeHash<Ptr<Render::Font> >, FixedSizeHash<Ptr<Render::Font> >,
        AllocatorGH<Ptr<Render::Font>, 2>,
        HashsetCachedEntry<Ptr<Render::Font>, FixedSizeHash<Ptr<Render::Font> > > > FontHashSet;

    template <>
    void FontHashSet::setRawCapacity(void* pheapAddr, UPInt newSize)
    {
        if (newSize == 0)
        {
            Clear();
            return;
        }

        if (newSize < HashMinSize)
            newSize = HashMinSize;
        else
        {
            newSize = UPInt(1) << (Alg::UpperBit(newSize - 1) + 1);
        }

        FontHashSet newHash;
        newHash.pTable = (TableType*)AllocatorGH<Ptr<Render::Font>, 2>::Alloc(pheapAddr,
            sizeof(TableType) + sizeof(HashsetCachedEntry<Ptr<Render::Font>, FixedSizeHash<Ptr<Render::Font> >>) * newSize, 0, 0);
        newHash.pTable->EntryCount = 0;
        newHash.pTable->SizeMask = newSize - 1;
        UPInt i, n;

        for (i = 0; i < newSize; i++)
            newHash.E(i).NextInChain = -2;

        if (pTable)
        {
            for (i = 0, n = pTable->SizeMask; i <= n; i++)
            {
                HashsetCachedEntry<Ptr<Render::Font>, FixedSizeHash<Ptr<Render::Font> >>* e = &E(i);
                if (e->IsEmpty() == false)
                {
                    newHash.Add(pheapAddr, e->Value);
                    e->Clear();
                }
            }

            AllocatorGH<Ptr<Render::Font>, 2>::Free(pTable);
        }

        pTable = newHash.pTable;
        newHash.pTable = 0;
    }
}
}   // namespace f4m_14210cda0
