// src/f4staging/f4blk_1421a0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1421ab1e0
namespace f4m_1421ab1e0 {
// Scaleform::GFx::ASStringManager vftable
extern const void* const DAT_142ec3d38[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    class String
    {
    public:
        static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);
    };

    class StringLH
    {
    public:
        StringLH();

        void* pData;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class C, class HashF>
    class HashsetEntry
    {
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        HashSetBase() : pTable(0) {}

        template <class CRef>
        void Add(void* pheapAddr, const CRef& key)
        {
            UPInt hashValue = HashF()(key);
            add(pheapAddr, key, hashValue);
        }

    private:
        template <class CRef>
        __declspec(noalias) void add(void* pheapAddr, const CRef& key, UPInt hashValue);

        void* pTable;
    };

    template <class C, class HashF, class AltHashF, int SID>
    class HashSetUncachedLH : public HashSetBase<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
    {
    public:
        template <class CRef>
        void Add(const CRef& key) { HashSetBase<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >::Add(this, key); }
    };

    namespace GFx
    {
        class ASStringManager;
        class LogState;

        struct ASStringNode
        {
            enum
            {
                Flag_HashMask = 0xFFFFFF,
                Flag_ConstData = 0x80000000,
                Flag_Builtin = 0x40000000,
                Flag_IsNull = 0x08000000
            };

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        template <class C>
        class ASStringNodeHashFunc
        {
        public:
            UPInt operator()(const C& data) const { return data->HashFlags; }
        };

        class ASStringManager;
    }

    // The ASStringManager vftable (DAT_142ec3d38, no symbol-map name) is stored by hand right after
    // the refcount base is built, where the compiler would store the real one.
    template <>
    inline RefCountBase<GFx::ASStringManager, 324>::RefCountBase()
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142ec3d38;
    }

    namespace GFx
    {
        // The game's ASStringManager vftable (DAT_142ec3d38) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) ASStringManager : public RefCountBase<ASStringManager, 324>
        {
        public:
            struct StringNodePage;
            struct TextPage
            {
                struct Entry;
            };

            ASStringManager(MemoryHeap* pheap);

            HashSetUncachedLH<ASStringNode*, ASStringNodeHashFunc<ASStringNode*>, ASStringNodeHashFunc<ASStringNode*>, 324> StringSet;
            MemoryHeap* pHeap;
            ASStringNode* pFreeStringNodes;
            StringNodePage* pStringNodePages;
            TextPage::Entry* pFreeTextBuffers;
            TextPage* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            Ptr<LogState> pLog;
            StringLH FileName;
        };

        // src: PC_PDB_2019 0x1421ab1e0
        ASStringManager::ASStringManager(MemoryHeap* pheap) : pHeap(pheap)
        {
            pStringNodePages = 0;
            pFreeStringNodes = 0;
            pFreeTextBuffers = 0;
            pTextBufferPages = 0;

            EmptyStringNode.RefCount = 1;
            EmptyStringNode.Size = 0;
            EmptyStringNode.HashFlags = ((unsigned)String::BernsteinHashFunctionCIS("", 0) & ASStringNode::Flag_HashMask) |
                                        ASStringNode::Flag_ConstData | ASStringNode::Flag_Builtin | ASStringNode::Flag_IsNull;
            EmptyStringNode.pManager = this;
            EmptyStringNode.pData = "";
            EmptyStringNode.pLower = &EmptyStringNode;
            StringSet.Add(&EmptyStringNode);

            NullStringNode = EmptyStringNode;
            NullStringNode.pLower = &NullStringNode;
        }
    }
}
}   // namespace f4m_1421ab1e0

// @f4 0x1421ab420
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1421ab420 {
#define SF_NOVTABLE __declspec(novtable)

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;
// Scaleform::RefCountImplCore::~RefCountImplCore (unnamed in the symbol map)
void FUN_14210ead0(void* pthis);
// Scaleform::GFx::ASStringManager vftable (unnamed in the symbol map)
extern const void* const DAT_142ec3d38[];

namespace Scaleform
{
    namespace Memory
    {
        inline MemoryHeap* GetGlobalHeap() { return DAT_146577eb0; }
        inline void Free(void* p) { DAT_146577eb0->Free(p); }
    }

    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    Memory::Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }
        const char* ToCStr() const { return GetData()->Data; }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    class StringBuffer
    {
    public:
        StringBuffer(MemoryHeap* pheap);
        ~StringBuffer();

        void AppendString(const char* putf8str, SPInt utf8StrSz = -1);
        void operator+=(const char* putf8str) { AppendString(putf8str); }
        const char* ToCStr() const { return pData ? pData : ""; }

        char* pData;
        UPInt Size;
        UPInt BufferSize;
        UPInt GrowSize;
        UPInt LengthIsSize;
        MemoryHeap* pHeap;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { Memory::Free(p); }
    };

    template <class C, class HashF>
    class HashsetEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase() { Clear(); }
        void Clear()
        {
            if (pTable)
            {
                UPInt i, n = pTable->SizeMask;
                for (i = 0; i <= n; i++)
                {
                    Entry* e = &E(i);
                    if (!e->IsEmpty())
                        e->Free();
                }
                Allocator::Free(pTable);
                pTable = 0;
            }
        }

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index) { return *(((Entry*)(pTable + 1)) + index); }

        TableType* pTable;
    };

    template <class C, class HashF, class AltHashF, int SID>
    class HashSetUncachedLH : public HashSetBase<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
    {
    };

    namespace GFx
    {
        class ASStringManager;

        template <class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase();
            void LogScriptError(const char* pfmt, ...) const;
        };

        class State : public RefCountVImpl
        {
        public:
            int SType;
        };

        class LogState : public State, public LogBase<LogState>
        {
        public:
            void* pLog;
        };

        class ASStringNode
        {
        public:
            enum
            {
                Flag_ConstData = 0x40000000
            };

            const char* pData;
            union
            {
                ASStringManager* pManager;
                ASStringNode* pNextAlloc;
            };
            ASStringNode* pLower;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;
        };

        template <class T>
        struct ASStringNodeHashFunc
        {
        };

        // stand-in for RefCountBase<ASStringManager,324>: its core destructor is out of line and unnamed
        class SF_NOVTABLE ASStringManagerBase
        {
        public:
            virtual ~ASStringManagerBase() { FUN_14210ead0(this); }

            int RefCount;
        };

        class SF_NOVTABLE ASStringManager : public ASStringManagerBase
        {
        public:
            struct StringNodePage
            {
                enum
                {
                    StringNodeCount = 127
                };

                ASStringNode Nodes[StringNodeCount];
                StringNodePage* pNext;
            };

            struct TextPage
            {
                enum
                {
                    BuffSize = 16,
                    TextBufferCount = 126
                };

                struct Entry
                {
                    union
                    {
                        Entry* pNextAlloc;
                        char Buff[BuffSize];
                    };
                };

                Entry Entries[TextBufferCount];
                TextPage* pNext;
                void* pMem;
            };

            virtual ~ASStringManager();

            void FreeTextBuffer(char* pbuffer, UPInt size)
            {
                if (size < TextPage::BuffSize)
                {
                    TextPage::Entry* pentry = (TextPage::Entry*)pbuffer;
                    pentry->pNextAlloc = pFreeTextBuffers;
                    pFreeTextBuffers = pentry;
                }
                else
                {
                    Memory::Free(pbuffer);
                }
            }

            HashSetUncachedLH<ASStringNode*, ASStringNodeHashFunc<ASStringNode*>, ASStringNodeHashFunc<ASStringNode*>, 324> StringSet;
            MemoryHeap* pHeap;
            ASStringNode* pFreeStringNodes;
            StringNodePage* pStringNodePages;
            TextPage::Entry* pFreeTextBuffers;
            TextPage* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            Ptr<LogState> pLog;
            StringLH FileName;
        };

        // src: PC_PDB_2019 0x1421ab420
        ASStringManager::~ASStringManager()
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142ec3d38;

            StringBuffer leakReport(Memory::GetGlobalHeap());
            unsigned ownedStringCount = 0;

            while (pStringNodePages)
            {
                StringNodePage* ppage = pStringNodePages;
                pStringNodePages = ppage->pNext;

                for (unsigned i = 0; i < StringNodePage::StringNodeCount; i++)
                {
                    if (ppage->Nodes[i].pData)
                    {
                        if (ownedStringCount < 16)
                        {
                            leakReport += ownedStringCount ? ", '" : "'";
                            leakReport += ppage->Nodes[i].pData;
                            leakReport += "'";
                        }
                        ownedStringCount++;
                        if (!(ppage->Nodes[i].HashFlags & ASStringNode::Flag_ConstData))
                            FreeTextBuffer(const_cast<char*>(ppage->Nodes[i].pData), ppage->Nodes[i].Size);
                    }
                }

                Memory::Free(ppage);
            }

            while (pTextBufferPages)
            {
                void* pmem = pTextBufferPages->pMem;
                pTextBufferPages = pTextBufferPages->pNext;
                Memory::Free(pmem);
            }

            if (ownedStringCount && pLog)
            {
                pLog->LogScriptError("ActionScript Memory leaks in movie '%s', including %d string nodes", FileName.ToCStr(), ownedStringCount);
                pLog->LogScriptError("Leaked string content: %s\n", leakReport.ToCStr());
            }
        }
    }
}
}   // namespace f4m_1421ab420
#pragma pop_macro("SF_NOVTABLE")
