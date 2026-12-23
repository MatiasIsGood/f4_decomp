// src/f4staging/f4blk_142280000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422817b0
namespace f4m_1422817b0 {
extern void FUN_14210ebf0(void* p);
extern void FUN_14210ec90(void* p);

struct Ptr_1422817b0 {
    void* pObject;
    __forceinline Ptr_1422817b0() {}
    __forceinline Ptr_1422817b0(const Ptr_1422817b0& o) {
        if (o.pObject) { FUN_14210ebf0(o.pObject); }
        pObject = o.pObject;
    }
    __forceinline Ptr_1422817b0& operator=(const Ptr_1422817b0& o) {
        if (o.pObject) { FUN_14210ebf0(o.pObject); }
        if (pObject) { FUN_14210ec90(pObject); }
        pObject = o.pObject;
        return *this;
    }
};

struct NodeRef_1422817b0 {
    const void* const* pFirst;
    const Ptr_1422817b0* pSecond;
};

struct HashNode_1422817b0 {
    const void* First;
    Ptr_1422817b0 Second;
    __forceinline HashNode_1422817b0(const HashNode_1422817b0& o) : First(o.First), Second(o.Second) {}
    __forceinline HashNode_1422817b0(const NodeRef_1422817b0& o) : First(*o.pFirst), Second(*o.pSecond) {}
    __forceinline HashNode_1422817b0& operator=(const HashNode_1422817b0& o) {
        First = o.First;
        Second = o.Second;
        return *this;
    }
    __forceinline HashNode_1422817b0& operator=(const NodeRef_1422817b0& o) {
        First = *o.pFirst;
        Second = *o.pSecond;
        return *this;
    }
};

struct Entry_1422817b0 {
    intptr_t NextInChain;
    HashNode_1422817b0 Value;

    __forceinline Entry_1422817b0(const Entry_1422817b0& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template<class K>
    __forceinline Entry_1422817b0(const K& k, intptr_t next) : NextInChain(next), Value(k) {}
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
};

struct TableType_1422817b0 {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase_1422817b0 {
    TableType_1422817b0* pTable;

    __forceinline Entry_1422817b0& E(uintptr_t index) {
        return *(((Entry_1422817b0*)(pTable + 1)) + index);
    }
    void add(void* pmemAddr, const HashNode_1422817b0& key, uintptr_t hashValue);
};

extern void FUN_1422843a0(HashSetBase_1422817b0* self, void* pmemAddr);

// src: PC_PDB_2019 0x1422817b0
void HashSetBase_1422817b0::add(void* pmemAddr, const HashNode_1422817b0& key, uintptr_t hashValue) {
    FUN_1422843a0(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;

    intptr_t index = (intptr_t)hashValue;
    Entry_1422817b0* naturalEntry = &E((uintptr_t)index);
    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) Entry_1422817b0(key, -1);
    } else {
        intptr_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & (intptr_t)pTable->SizeMask;
        } while (!E((uintptr_t)blankIndex).IsEmpty());

        Entry_1422817b0* blankEntry = &E((uintptr_t)blankIndex);
        if ((((uintptr_t)naturalEntry->Value.First) & pTable->SizeMask) == (uintptr_t)index) {
            new (blankEntry) Entry_1422817b0(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            intptr_t collidedIndex = (intptr_t)(((uintptr_t)naturalEntry->Value.First) & pTable->SizeMask);
            for (;;) {
                Entry_1422817b0* e = &E((uintptr_t)collidedIndex);
                if (e->NextInChain == index) {
                    new (blankEntry) Entry_1422817b0(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }
}
}   // namespace f4m_1422817b0

// @f4 0x142281960
namespace f4m_142281960 {
extern void FUN_14210ebf0(void* p);
extern void FUN_14210ec90(void* p);

struct Ptr_142281960 {
    void* pObject;
    __forceinline Ptr_142281960() {}
    __forceinline Ptr_142281960(const Ptr_142281960& o) {
        if (o.pObject) { FUN_14210ebf0(o.pObject); }
        pObject = o.pObject;
    }
    __forceinline Ptr_142281960& operator=(const Ptr_142281960& o) {
        if (o.pObject) { FUN_14210ebf0(o.pObject); }
        if (pObject) { FUN_14210ec90(pObject); }
        pObject = o.pObject;
        return *this;
    }
};

struct NodeRef_142281960 {
    const void* const* pFirst;
    const Ptr_142281960* pSecond;
};

struct HashNode_142281960 {
    const void* First;
    Ptr_142281960 Second;
    __forceinline HashNode_142281960(const HashNode_142281960& o) : First(o.First), Second(o.Second) {}
    __forceinline HashNode_142281960(const NodeRef_142281960& o) : First(*o.pFirst), Second(*o.pSecond) {}
    __forceinline HashNode_142281960& operator=(const HashNode_142281960& o) {
        First = o.First;
        Second = o.Second;
        return *this;
    }
    __forceinline HashNode_142281960& operator=(const NodeRef_142281960& o) {
        First = *o.pFirst;
        Second = *o.pSecond;
        return *this;
    }
};

struct Entry_142281960 {
    intptr_t NextInChain;
    HashNode_142281960 Value;

    __forceinline Entry_142281960(const Entry_142281960& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template<class K>
    __forceinline Entry_142281960(const K& k, intptr_t next) : NextInChain(next), Value(k) {}
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
};

struct TableType_142281960 {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase_142281960 {
    TableType_142281960* pTable;

    __forceinline Entry_142281960& E(uintptr_t index) {
        return *(((Entry_142281960*)(pTable + 1)) + index);
    }
    void add(void* pmemAddr, const NodeRef_142281960& key, uintptr_t hashValue);
};

extern void FUN_14228e570(HashSetBase_142281960* self, void* pmemAddr, uintptr_t newSize);

// src: PC_PDB_2019 0x142281960
void HashSetBase_142281960::add(void* pmemAddr, const NodeRef_142281960& key, uintptr_t hashValue) {
    if (pTable == 0) {
        FUN_14228e570(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        FUN_14228e570(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;

    intptr_t index = (intptr_t)hashValue;
    Entry_142281960* naturalEntry = &E((uintptr_t)index);
    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) Entry_142281960(key, -1);
    } else {
        intptr_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & (intptr_t)pTable->SizeMask;
        } while (!E((uintptr_t)blankIndex).IsEmpty());

        Entry_142281960* blankEntry = &E((uintptr_t)blankIndex);
        if ((((uintptr_t)naturalEntry->Value.First) & pTable->SizeMask) == (uintptr_t)index) {
            new (blankEntry) Entry_142281960(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            intptr_t collidedIndex = (intptr_t)(((uintptr_t)naturalEntry->Value.First) & pTable->SizeMask);
            for (;;) {
                Entry_142281960* e = &E((uintptr_t)collidedIndex);
                if (e->NextInChain == index) {
                    new (blankEntry) Entry_142281960(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }
}
}   // namespace f4m_142281960

// @f4 0x142281f10
#pragma push_macro("SF_NOVTABLE")
namespace f4m_142281f10 {
#define SF_NOVTABLE __declspec(novtable)

// Render::Text::DocView vftable
extern const void* const DAT_142ee00f0[];
// Render::Text::TextFilter vftable
extern const void* const DAT_142ee00a8[];
// Render::Text::DocView::DocumentText vftable
extern const void* const DAT_142ee00b8[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned char UByte;
    typedef unsigned short UInt16;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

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
        virtual void vf60();
        virtual void vf68();
        virtual void* AllocAutoHeap(const void* paddr, UPInt size, const AllocInfo& info);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        explicit RefCountImplCore(const void* const* vt) : RefCount(1) { *reinterpret_cast<const void* const**>(this) = vt; }
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
        explicit RefCountImpl(const void* const* vt) : RefCountImplCore(vt) {}
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    class SF_NOVTABLE RefCountNTSImplCore
    {
    public:
        RefCountNTSImplCore() : RefCount(1) {}
        explicit RefCountNTSImplCore(const void* const* vt) : RefCount(1) { *reinterpret_cast<const void* const**>(this) = vt; }
        virtual ~RefCountNTSImplCore();

        int RefCount;
    };

    class SF_NOVTABLE RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        RefCountNTSImpl() {}
        explicit RefCountNTSImpl(const void* const* vt) : RefCountNTSImplCore(vt) {}
        void Release() const;
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        explicit RefCountBaseStatImpl(const void* const* vt) : Base(vt) {}
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
        explicit RefCountBase(const void* const* vt) : RefCountBaseStatImpl<RefCountImpl, StatType>(vt) {}
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, StatType>
    {
    public:
        RefCountBaseNTS() {}
        explicit RefCountBaseNTS(const void* const* vt) : RefCountBaseStatImpl<RefCountNTSImpl, StatType>(vt) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }

        C* pObject;
    };

    class Log : public RefCountVImpl
    {
    };

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point(T x0, T y0) : x(x0), y(y0) {}

            T x, y;
        };

        template <class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            T Width, Height;
        };

        template <class T>
        class __declspec(align(16)) RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect() { this->x1 = 0; this->y1 = 0; this->x2 = 0; this->y2 = 0; }
            void SetRect(T l, T t, const Size<T>& sz) { this->x1 = l; this->y1 = t; this->x2 = l + sz.Width; this->y2 = t + sz.Height; }
        };

        class Color
        {
        public:
            struct Rgb32
            {
                UByte Blue, Green, Red, Alpha;
            };

            Color() {}
            void SetRGBA(UByte r, UByte g, UByte b, UByte a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        struct BlurFilterParams
        {
            BlurFilterParams() : Mode(0), Passes(1), BlurX(100.0f), BlurY(100.0f), Offset(0.0f, 0.0f), Strength(1.0f)
            {
                Colors[0].SetRGBA(0, 0, 0, 255);
                Colors[1].SetRGBA(0, 0, 0, 0);
            }

            unsigned Mode;
            unsigned Passes;
            float BlurX, BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        namespace Text
        {
            class Allocator;
            class FontManagerBase : public RefCountVImpl
            {
            };
            class EditorKitBase;

            struct SF_NOVTABLE TextFilter : public RefCountBaseNTS<TextFilter, 74>
            {
                __forceinline TextFilter() : RefCountBaseNTS<TextFilter, 74>(DAT_142ee00a8)
                {
                    SetDefaultShadow();
                }

                void SetDefaultShadow();

                float BlurX, BlurY, BlurStrength;
                BlurFilterParams ShadowParams;
                unsigned ShadowFlags;
                float ShadowAngle, ShadowDistance;
                UByte ShadowAlpha;
            };

            class __declspec(align(16)) LineBuffer
            {
            public:
                LineBuffer();

                char Data[96];
            };

            template <class T>
            class CachedPrimValue
            {
            public:
                CachedPrimValue() : FormatCounter(0) {}

                T Value;
                UInt16 FormatCounter;
            };

            class SF_NOVTABLE StyledText : public RefCountBaseNTS<StyledText, 74>
            {
            public:
                StyledText(Allocator* pallocator);

                char Data[56];
            };

            class SF_NOVTABLE DocView : public RefCountBase<DocView, 74>
            {
            public:
                class SF_NOVTABLE DocumentText : public StyledText
                {
                public:
                    DocumentText(DocView* pdocument, Allocator* pallocator) : StyledText(pallocator), pDocument(pdocument)
                    {
                        *reinterpret_cast<const void* const**>(this) = DAT_142ee00b8;
                    }

                    static void* operator new(UPInt size, const void* paddr) { return DAT_146577eb0->AllocAutoHeap(paddr, size, AllocInfo(74)); }
                    static void operator delete(void* p, const void* paddr);

                    DocView* pDocument;
                };
                class DocumentListener;
                struct HighlightDescLoc;
                class ImageSubstitutor;

                DocView(Allocator* pallocator, FontManagerBase* pfontMgr, Log* plog);

                Ptr<DocumentText> pDocument;
                Ptr<FontManagerBase> pFontManager;
                Ptr<DocumentListener> pDocumentListener;
                HighlightDescLoc* pHighlight;
                ImageSubstitutor* pImageSubstitutor;
                UPInt BeginSelection;
                UPInt EndSelection;
                LineBuffer mLineBuffer;
                Rect<float> ViewRect;
                unsigned TextWidth;
                unsigned TextHeight;
                unsigned MaxLength;
                CachedPrimValue<unsigned> MaxVScroll;
                Ptr<EditorKitBase> pEditorKit;
                TextFilter Filter;
                Ptr<Log> pLog;
                unsigned long BorderColor;
                unsigned long BackgroundColor;
                UInt16 FormatCounter;
                UInt16 FontScaleFactor;
                float Outline;
                UByte Flags;
                UByte AlignProps;
                UByte FlagsEx;
                UByte RTFlags;
            };

            // src: PC_PDB_2019 0x142281f10
            DocView::DocView(Allocator* pallocator, FontManagerBase* pfontMgr, Log* plog)
                : RefCountBase<DocView, 74>(DAT_142ee00f0), pFontManager(pfontMgr), pHighlight(0), pLog(plog), BorderColor(0), BackgroundColor(0)
            {
                pDocument = *new (this) DocumentText(this, pallocator);
                AlignProps &= 0xC0;
                FlagsEx = 0;
                RTFlags = 0;
                Flags = 0;
                FormatCounter = 1;
                FontScaleFactor = 20;
                Outline = 0;
                BeginSelection = EndSelection = ~UPInt(0);
                ViewRect.SetRect(0, 0, Size<float>(0, 0));
                RTFlags &= ~4;
                Flags |= 0x80;
                pImageSubstitutor = 0;
                MaxLength = 0;
                Filter.SetDefaultShadow();
                TextWidth = 0;
                TextHeight = 0;
            }
        }
    }
}
}   // namespace f4m_142281f10
#pragma pop_macro("SF_NOVTABLE")
