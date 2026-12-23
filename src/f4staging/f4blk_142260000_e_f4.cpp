// src/f4staging/f4blk_142260000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14226ea00
namespace f4m_14226ea00 {
// src: PC_PDB_2019 0x14226ea00 (function name)
// src: PDB 1.10.155 (class, struct, member and layout names of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    // src: PDB 1.10.155 (class MemoryHeap, the virtual Free slot; the earlier slots are the heap's own)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t id, void* sysAlloc) = 0;
        virtual void DestroyArena(size_t id) = 0;
        virtual bool ArenaIsEmpty(size_t id) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
        virtual void SetLimitHandler(void* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const void* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const void* info) = 0;
        virtual void* Realloc(void* p, size_t newSize) = 0;
        virtual void Free(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* DAT_146577eb0;

    // src: PDB 1.10.155 (the atomic operation templates, written after the Scaleform GFx 4.3 source)
    struct AtomicOpsRawBase
    {
    };

    struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
    {
        typedef long T;
        static long ExchangeAdd_NoSync(volatile long* p, long val) { return _InterlockedExchangeAdd(p, val); }
    };

    template <class Impl>
    struct AtomicOpsRaw_DefImpl : public Impl
    {
    };

    template <int Width>
    struct AtomicOpsRaw
    {
    };

    template <>
    struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };

    template <class Elem>
    class AtomicOps
    {
        typedef AtomicOpsRaw<sizeof(Elem)> Ops;
        typedef typename Ops::T T;
        typedef volatile typename Ops::T* PT;
        union C2T_union
        {
            Elem c;
            T t;
        };

    public:
        static Elem ExchangeAdd_NoSync(volatile Elem* p, Elem val)
        {
            C2T_union u;
            u.c = val;
            u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
            return u.c;
        }
    };

    // src: PDB 1.10.155 (class String, DataDesc with RefCount, GetData, destructor)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    DAT_146577eb0->Free(this);
            }
        };

        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }

        size_t HeapTypeBits;
    };


    // src: PDB 1.10.155 (class StringLH, a string in the local heap)
    class StringLH : public String
    {
    };

    // src: PDB 1.10.155 (class StringDH, a string with its heap)
    class StringDH : public String
    {
    public:
        MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (the allocator argument of the hash set, with its statistics id)
    template <class ValT, int StatTag>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (classes RefCountImplCore, RefCountImpl, RefCountNTSImplCore, RefCountNTSImpl: Release is out of line)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        virtual ~RefCountImpl();

        void Release();
    };

    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int RefCount;
    };

    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImpl();

        void Release() const;
    };

    template <class ParentT, int StatTag>
    class RefCountBaseStatImpl : public ParentT
    {
    public:
        virtual ~RefCountBaseStatImpl();
    };

    template <class OwnerT, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    public:
        virtual ~RefCountBase();
    };

    template <class OwnerT, int StatTag>
    class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, StatTag>
    {
    public:
        virtual ~RefCountBaseNTS();
    };

    // src: PDB 1.10.155 (class template Ptr: the reference counted pointer)
    template <class Obj>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        Obj* pObject;
    };

    // src: PDB 1.10.155 (class template, the chained table entry that caches the hash)
    template <class ValT, class HashT>
    class HashsetCachedEntry
    {
    public:
        SPInt NextInChain;
        UPInt HashValue;
        ValT Value;
    };

    // src: PDB 1.10.155 (class template, members pTable and RemoveAlt, Remove)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        template <class QueryT>
        void RemoveAlt(const QueryT& key);

        template <class RefT>
        void Remove(const RefT& key)
        {
            RemoveAlt(key);
        }

        TableType* pTable;
    };

    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSet : public HashSetBase<ValT, HashT, AltHashT, AllocT, EntryT>
    {
    };

    template <class ValT, class HashT, class AltHashT, int StatTag, class EntryT>
    class HashSetLH : public HashSet<ValT, HashT, AltHashT, AllocatorLH<ValT, StatTag>, EntryT>
    {
    };

    namespace Render
    {
        class Image;
        class Font;

        namespace Text
        {
            class FontManagerBase;
            class Allocator;

            // src: PDB 1.10.155 (class FontHandle: the font name, scale and font pointer behind the reference counted base)
            class FontHandle : public RefCountBase<FontHandle, 74>
            {
            public:
                FontManagerBase* pFontManager;
                unsigned int OverridenFontFlags;
                StringLH FontName;
                float FontScaleFactor;
                Ptr<Font> pFont;
            };

            // src: PDB 1.10.155 (struct ImageDesc and HTMLImageTagDesc: the reference counted image description of a tag)
            struct ImageDesc : public RefCountBaseNTS<ImageDesc, 74>
            {
                Ptr<Image> pImage;
                float BaseLineX;
                float BaseLineY;
                float ScreenWidth;
                float ScreenHeight;
                unsigned char unknown028[0x8];
                float Matrix[8];
            };

            struct HTMLImageTagDesc : public ImageDesc
            {
                StringLH Url;
                StringLH Id;
                int VSpace;
                int HSpace;
                unsigned int ParaId;
                unsigned char Alignment;
            };

            // src: PDB 1.10.155 (class TextFormat, the members of the destructor)
            class TextFormat
            {
            public:
                struct HashFunctor
                {
                };

                ~TextFormat();

                Allocator* pAllocator;
                unsigned int RefCount;
                StringDH FontList;
                StringDH Url;
                Ptr<HTMLImageTagDesc> pImageDesc;
                Ptr<FontHandle> pFontHandle;
                unsigned long ColorV;
                short LetterSpacing;
                unsigned short FontSize;
                unsigned char FormatFlags;
                unsigned short PresentMask;
            };

            // src: PDB 1.10.155 (class Allocator: the text format storage)
            class Allocator : public RefCountBaseNTS<Allocator, 74>
            {
                friend class TextFormat;

            protected:
                void Remove(TextFormat* pfmt);

                HashSetLH<TextFormat*, TextFormat::HashFunctor, TextFormat::HashFunctor, 74, HashsetCachedEntry<TextFormat*, TextFormat::HashFunctor> > TextFormatStorage;
            };

            // Allocator::Remove is a library source-file function with no map name and no out-of-line copy in the game (inlined here).
            void Allocator::Remove(TextFormat* pfmt)
            {
                TextFormatStorage.Remove(pfmt);
            }

            TextFormat::~TextFormat()
            {
                if (pAllocator)
                    pAllocator->Remove(this);
            }
        }
    }
}
}   // namespace f4m_14226ea00
