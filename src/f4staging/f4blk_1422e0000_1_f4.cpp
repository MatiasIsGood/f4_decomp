// src/f4staging/f4blk_1422e0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422e1a60
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1422e1a60 {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// Render::Text::FontHandle, GFx::FontHandle vftables
extern const void* const DAT_142edf9c8[];
extern const void* const DAT_142edf9d0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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
        virtual void* Alloc(UPInt size, unsigned flags);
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
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        void* operator new(UPInt size) { return DAT_146577eb0->Alloc(size, 0); }
        void operator delete(void* p);
    };

    // (RefCountImpl::AddRef/Release are folded into RefCountVImpl's in the game's symbol map)
    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr() { if (pObject) pObject->Release(); }
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }
        C* GetPtr() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    class StringLH
    {
    public:
        StringLH();

        void* pData;
    };

    namespace Render
    {
        class Font : public RefCountVImpl
        {
        };

        namespace Text
        {
            class FontManagerBase : public RefCountBase<FontManagerBase, 74>
            {
            };

            class SF_NOVTABLE FontHandle : public RefCountBase<FontHandle, 74>
            {
            public:
                FontHandle(FontManagerBase* pmanager, Font* pfont, unsigned overridenFontFlags = 0)
                    : pFontManager(pmanager), OverridenFontFlags((*reinterpret_cast<const void* const**>(this) = DAT_142edf9c8, overridenFontFlags)),
                      FontScaleFactor(1.0f), pFont(pfont)
                {
                }

                FontManagerBase* pFontManager;
                unsigned OverridenFontFlags;
                StringLH FontName;
                float FontScaleFactor;
                Ptr<Font> pFont;
            };
        }
    }

    namespace GFx
    {
        class ResourceLib;
        class ResourceBinding;
        class MovieDef : public RefCountVImpl
        {
        };
        class MovieDataDef;
        class MovieDefImpl;
        class ResourceWeakLib;
        class FontManagerStates;

        class FontData : public Render::Font
        {
        public:
            FontData();

            static void* operator new(UPInt size, const void* paddr) { return DAT_146577eb0->AllocAutoHeap(paddr, size, AllocInfo(75)); }
            static void operator delete(void* p, const void* paddr);

            // stand-in layout (PDB size 136)
            void* unk10;
            void* unk18;
            void* unk20;
            void* unk28;
            void* unk30;
            void* unk38;
            void* unk40;
            void* unk48;
            void* unk50;
            void* unk58;
            void* unk60;
            void* unk68;
            void* unk70;
            void* unk78;
            void* unk80;
        };

        class ResourceKey
        {
        public:
            void* pKeyInterface;
            void* hKeyData;
        };

        class Resource
        {
        public:
            void Release();

            const void* const* vfptr;
            int RefCount;
            ResourceLib* pLib;
        };

        class FontResource : public Resource
        {
        public:
            FontResource(Render::Font* pfont, ResourceBinding* pbinding);

            static void* operator new(UPInt size, const void* paddr) { return DAT_146577eb0->AllocAutoHeap(paddr, size, AllocInfo(2)); }
            static void operator delete(void* p, const void* paddr);

            Render::Font* GetFont() const { return pFont.GetPtr(); }

            Ptr<Render::Font> pFont;
            ResourceBinding* pBinding;
            ResourceKey FontKey;
            short LowerCaseTop;
            short UpperCaseTop;
        };

        class FontManager;

        class SF_NOVTABLE FontHandle : public Render::Text::FontHandle
        {
        public:
            FontHandle(FontManager* pmanager, FontResource* pfont, unsigned overridenFontFlags = 0, MovieDef* pdefImpl = 0);

            Ptr<MovieDef> pSourceMovieDef;
        };

        template <class C>
        class ArrayStandIn
        {
        public:
            C* Data;
            UPInt Size;
            UPInt Capacity;
        };

        class FontManager : public Render::Text::FontManagerBase
        {
        public:
            void commonInit();

            void* CreatedFonts;
            ArrayStandIn<Ptr<MovieDataDef> > FontMovies;
            MovieDefImpl* pDefImpl;
            ResourceWeakLib* pWeakLib;
            FontManagerStates* pState;
            Ptr<FontHandle> pEmptyFont;
        };

        inline FontHandle::FontHandle(FontManager* pmanager, FontResource* pfont, unsigned overridenFontFlags, MovieDef* pdefImpl)
            : Render::Text::FontHandle(pmanager, pfont->GetFont(), overridenFontFlags), pSourceMovieDef((*reinterpret_cast<const void* const**>(this) = DAT_142edf9d0, (MovieDef*)pdefImpl))
        {
        }

        // src: PC_PDB_2019 0x1422e1a60
        void FontManager::commonInit()
        {
            Ptr<FontData> pemptyData = *new (this) FontData();
            Ptr<FontResource> pemptyRes = *new (this) FontResource(pemptyData, 0);
            pEmptyFont = *new FontHandle(0, pemptyRes);
        }
    }
}
}   // namespace f4m_1422e1a60
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1422e1f50
namespace f4m_1422e1f50 {
extern void FUN_14210ec90(void* p);

struct HashNode_1422e1f50 {
    void* First;
    void* Second;
};

struct Entry_1422e1f50;
extern void FUN_1422e25e0(Entry_1422e1f50* dst, const Entry_1422e1f50& src);

struct Entry_1422e1f50 {
    intptr_t NextInChain;
    uintptr_t CachedHash;
    HashNode_1422e1f50 Value;

    __forceinline Entry_1422e1f50(const Entry_1422e1f50& e) { FUN_1422e25e0(this, e); }
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline uintptr_t GetCachedHash(uintptr_t) const { return CachedHash; }
    __forceinline void Clear() {
        if (Value.Second) { FUN_14210ec90(Value.Second); }
        NextInChain = -2;
    }
};

struct TableType_1422e1f50 { uintptr_t EntryCount; uintptr_t SizeMask; };

struct HashSetBase_1422e1f50 {
    TableType_1422e1f50* pTable;
    __forceinline Entry_1422e1f50& E(uintptr_t i) { return *(((Entry_1422e1f50*)(pTable + 1)) + i); }
    void RemoveAlt(void* const& key);
};

__forceinline uintptr_t SdbmHash8_1422e1f50(const uint8_t* p) {
    uintptr_t sz = 8;
    uintptr_t h = 5381;
    while (sz) {
        sz--;
        h = p[sz] + (h * 65599);
    }
    return h;
}

// src: PC_PDB_2019 0x1422e1f50
void HashSetBase_1422e1f50::RemoveAlt(void* const& key) {
    if (pTable == 0) return;
    uintptr_t hashValue = SdbmHash8_1422e1f50((const uint8_t*)&key);
    intptr_t index = (intptr_t)(hashValue & pTable->SizeMask);
    Entry_1422e1f50* e = &E((uintptr_t)index);
    if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != (uintptr_t)index) {
        return;
    }
    intptr_t naturalIndex = index;
    intptr_t prevIndex = -1;
    while (e->GetCachedHash(pTable->SizeMask) != (uintptr_t)naturalIndex || e->Value.First != key) {
        prevIndex = index;
        index = e->NextInChain;
        if (index == -1) return;
        e = &E((uintptr_t)index);
    }
    if (naturalIndex == index) {
        intptr_t nextIndex = e->NextInChain;
        if (nextIndex != -1) {
            Entry_1422e1f50* nextEntry = &E((uintptr_t)nextIndex);
            e->Clear();
            new (e) Entry_1422e1f50(*nextEntry);
            e = nextEntry;
        }
    } else {
        E((uintptr_t)prevIndex).NextInChain = e->NextInChain;
    }
    e->Clear();
    pTable->EntryCount--;
}
}   // namespace f4m_1422e1f50
