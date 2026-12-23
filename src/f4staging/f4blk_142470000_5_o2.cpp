// src/f4staging/f4blk_142470000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>

// @f4 0x142475040
namespace f4m_142475040 {
namespace Scaleform
{

class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const void* info); // +0x70
};

namespace Render
{

struct TextNotifier
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

} // namespace Render

template <class T, int SID>
struct AllocatorLH_POD
{
};

template <class T, int Size, class Allocator>
class ListAllocBase
{
public:
    struct NodeType
    {
        NodeType* pNext;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
    };

    struct PageType
    {
        T Data[Size];
        PageType* pNext;
    };

    PageType* FirstPage;
    PageType* LastPage;
    unsigned int NumElementsInPage;
    NodeType* FirstEmptySlot;
    void* pHeapOrPtr;

private:
    T* allocate();
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* DAT_146577eb0;

// src: PC_PDB_2019 0x142475040
template <>
Scaleform::Render::TextNotifier*
Scaleform::ListAllocBase<
    Scaleform::Render::TextNotifier,
    127,
    Scaleform::AllocatorLH_POD<Scaleform::Render::TextNotifier, 75> >::allocate()
{
    if (FirstEmptySlot)
    {
        Scaleform::Render::TextNotifier* ptr = reinterpret_cast<Scaleform::Render::TextNotifier*>(FirstEmptySlot);
        FirstEmptySlot = FirstEmptySlot->pNext;
        return ptr;
    }

    if (NumElementsInPage < 127)
    {
        return &LastPage->Data[NumElementsInPage++];
    }

    uint32_t statId = 75;
    PageType* page = static_cast<PageType*>(DAT_146577eb0->AllocAutoHeap(pHeapOrPtr, sizeof(PageType), &statId));
    page->pNext = 0;
    if (LastPage)
    {
        LastPage->pNext = page;
    }
    else
    {
        FirstPage = page;
    }
    LastPage = page;
    NumElementsInPage = 1;
    return &page->Data[0];
}
}   // namespace f4m_142475040

// @f4 0x1424750e0
namespace f4m_1424750e0 {
// src: PC_PDB_2019 0x1424750e0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members)
    template <class Item>
    struct ListNode
    {
        Item* pPrev;
        Item* pNext;
    };

    // src: PDB 1.10.155 (Destruct)
    template <class Item, int Id>
    struct AllocatorLH_POD
    {
        static void Destruct(Item*) {}
    };

    // src: PDB 1.10.155 (members, Free)
    template <class Item, int PerPage, class Heap>
    class ListAllocBase
    {
    public:
        struct PageType;
        struct NodeType
        {
            NodeType* pNext;
        };

        void Free(Item* element)
        {
            Heap::Destruct(element);
            // a freed element becomes the head of the free list
            NodeType* node = (NodeType*)element;
            node->pNext = FirstEmptySlot;
            FirstEmptySlot = node;
        }

        PageType* FirstPage;
        PageType* LastPage;
        unsigned int NumElementsInPage;
        NodeType* FirstEmptySlot;
        void* pHeapOrPtr;
    };

    template <class Item, int PerPage, int Id>
    class ListAllocLH_POD : public ListAllocBase<Item, PerPage, AllocatorLH_POD<Item, Id> >
    {
    };

    // src: PDB 1.10.155 (member, PushBack)
    template <class Item, class Link>
    class List
    {
    public:
        void PushBack(Item* element)
        {
            element->pPrev = Root.pPrev;
            element->pNext = reinterpret_cast<Item*>(&Root);
            Root.pPrev->pNext = element;
            Root.pPrev = element;
        }

        ListNode<Link> Root;
    };

    // src: PDB 1.10.155 (member, link helpers, Clear, PushFront, PushBack)
    template <class Item, class Links>
    class List2
    {
    public:
        static Item* GetPrev(Item* element) { return Links::GetPrev(element); }
        static Item* GetNext(Item* element) { return Links::GetNext(element); }

        void Clear()
        {
            Links::SetPrev(&Root, &Root);
            Links::SetNext(&Root, &Root);
        }

        void PushBack(Item* element)
        {
            Links::SetPrev(element, GetPrev(&Root));
            Links::SetNext(element, &Root);
            Links::SetNext(GetPrev(&Root), element);
            Links::SetPrev(&Root, element);
        }

        void PushFront(Item* element)
        {
            Links::SetNext(element, GetNext(&Root));
            Links::SetPrev(element, &Root);
            Links::SetPrev(GetNext(&Root), element);
            Links::SetNext(&Root, element);
        }

        Item Root;
    };

    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class Item, int Id>
    class ArrayUnsafeLH_POD
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        Item& operator[](unsigned __int64 index) { return Data[index]; }

        Item* Data;
        unsigned __int64 Size;
        uint8_t unknown010[0x8];
    };

    namespace Render
    {
        class Font;
        struct GlyphSlot;
        struct GlyphBand;

        // src: PDB 1.10.155 (members, constructor)
        struct GlyphRect
        {
            GlyphRect(unsigned int left, unsigned int top, unsigned int width, unsigned int height)
                : x((unsigned short)left), y((unsigned short)top), w((unsigned short)width), h((unsigned short)height)
            {
            }

            unsigned short x;
            unsigned short y;
            unsigned short w;
            unsigned short h;
        };

        // src: PDB 1.10.155 (member, size)
        struct GlyphParam
        {
            Font* pFont;
            uint8_t unknown008[0x10];
        };

        // src: PDB 1.10.155 (members)
        struct GlyphNode
        {
            GlyphParam Param;
            GlyphSlot* pSlot;
            GlyphNode* pNext;
            GlyphNode* pNex2;
            GlyphRect mRect;
            uint8_t unknown038[0x8];
        };

        // src: PDB 1.10.155 (base, members, flag)
        struct GlyphSlot : public ListNode<GlyphSlot>
        {
            enum
            {
                FullFlag = 0x8000
            };

            GlyphNode* pRoot;
            GlyphSlot* pPrevInBand;
            GlyphSlot* pNextInBand;
            GlyphSlot* pPrevActive;
            GlyphSlot* pNextActive;
            GlyphBand* pBand;
            unsigned short TextureId;
            unsigned short x;
            unsigned short w;
            unsigned short Failures;
            unsigned int PinCount;
            uint64_t unknown050[0x3];
        };

        // src: PDB 1.10.155 (link helpers)
        struct GlyphSlot_Band
        {
            static void SetPrev(GlyphSlot* slot, GlyphSlot* other) { slot->pPrevInBand = other; }
            static void SetNext(GlyphSlot* slot, GlyphSlot* other) { slot->pNextInBand = other; }
            static GlyphSlot* GetPrev(GlyphSlot* slot) { return slot->pPrevInBand; }
            static GlyphSlot* GetNext(GlyphSlot* slot) { return slot->pNextInBand; }
        };

        // src: PDB 1.10.155 (link helpers)
        struct GlyphSlot_Active
        {
            static void SetPrev(GlyphSlot* slot, GlyphSlot* other) { slot->pPrevActive = other; }
            static void SetNext(GlyphSlot* slot, GlyphSlot* other) { slot->pNextActive = other; }
            static GlyphSlot* GetPrev(GlyphSlot* slot) { return slot->pPrevActive; }
            static GlyphSlot* GetNext(GlyphSlot* slot) { return slot->pNextActive; }
        };

        // src: PDB 1.10.155 (members)
        struct GlyphBand
        {
            unsigned short TextureId;
            unsigned short y;
            unsigned short h;
            unsigned short RightSpace;
            List2<GlyphSlot, GlyphSlot_Band> Slots;
        };

        // src: PDB 1.10.155 (members, initNewSlot, packGlyph, allocateNewSlot)
        class GlyphQueue
        {
        private:
            GlyphSlot* initNewSlot(GlyphBand* band, unsigned int x, unsigned int w);
            GlyphNode* packGlyph(unsigned int w, unsigned int h, GlyphSlot* slot);
            GlyphNode* allocateNewSlot(unsigned int w, unsigned int h);

            unsigned int MinSlotSpace;
            unsigned int FirstTexture;
            unsigned int NumTextures;
            unsigned int TextureWidth;
            unsigned int TextureHeight;
            unsigned int MaxSlotHeight;
            unsigned int NumBandsInTexture;
            bool FenceWaitOnFullCache;
            ListAllocLH_POD<GlyphSlot, 127, 75> Slots;
            List<GlyphSlot, GlyphSlot> SlotQueue;
            unsigned int SlotQueueSize;
            List2<GlyphSlot, GlyphSlot_Active> ActiveSlots;
            ListAllocLH_POD<GlyphNode, 127, 75> Glyphs;
            ArrayUnsafeLH_POD<GlyphBand, 75> Bands;
            uint8_t unknown108[0x8];
            unsigned int NumUsedBands;
        };

        GlyphNode* GlyphQueue::allocateNewSlot(unsigned int w, unsigned int h)
        {
            // open the next band when the last one has no room left on its right
            if (NumUsedBands == 0 || Bands[NumUsedBands - 1].RightSpace < w)
            {
                if (NumUsedBands < Bands.GetSize())
                {
                    unsigned int row = NumUsedBands % NumBandsInTexture;
                    GlyphBand& opened = Bands[NumUsedBands];
                    opened.TextureId = (unsigned short)(FirstTexture + NumUsedBands / NumBandsInTexture);
                    opened.y = (unsigned short)(row * MaxSlotHeight);
                    opened.h = (unsigned short)(row + 1 == NumBandsInTexture ? TextureHeight - opened.y
                                                                                       : MaxSlotHeight);
                    opened.RightSpace = (unsigned short)TextureWidth;
                    opened.Slots.Clear();
                    ++NumUsedBands;
                }
            }

            // a new slot in the free space of the last band; a remainder under twice the width joins it
            GlyphBand& last = Bands[NumUsedBands - 1];
            if (w <= last.RightSpace)
            {
                unsigned int rest = last.RightSpace - w;
                unsigned int width = rest < w ? last.RightSpace : w;
                GlyphSlot* slot = initNewSlot(&last, TextureWidth - last.RightSpace, width);
                last.RightSpace = (unsigned short)(last.RightSpace - slot->w);
                SlotQueue.PushBack(slot);
                SlotQueueSize++;
                last.Slots.PushBack(slot);
                ActiveSlots.PushFront(slot);
                return packGlyph(w, h, slot);
            }
            return 0;
        }
    }
}
}   // namespace f4m_1424750e0

// @f4 0x142475280
namespace f4m_142475280 {
struct BlkNode {
    uint64_t field0;
    uint8_t pad08[0x18];
    BlkNode* child;
    BlkNode* next;
    uint8_t pad30[4];
    uint16_t field34;
    uint16_t field36;
};

void FUN_142475280(void* ctx, BlkNode* node, int* acc)
{
    if (!node)
        return;

    BlkNode* cur = node;
    do {
        if (cur->field0)
            *acc += (int)cur->field36 * (int)cur->field34;
        FUN_142475280(ctx, cur->child, acc);
        cur = cur->next;
    } while (cur);
}
}   // namespace f4m_142475280

// @f4 0x1424752e0
namespace f4m_1424752e0 {
struct Provider_1424752e0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
};

struct Owner_1424752e0
{
    char pad00[0x140];
    Provider_1424752e0* provider;     // 0x140

    void* FUN_1424752e0(uint32_t a, uint32_t b);
};

void* FUN_142475350(Owner_1424752e0* self, uint32_t a, uint32_t b, uint32_t flag);

void* Owner_1424752e0::FUN_1424752e0(uint32_t a, uint32_t b)
{
    provider->Slot2();
    void* result = FUN_142475350(this, a, b, 0);
    if (!result)
    {
        provider->Slot3();
        result = FUN_142475350(this, a, b, 1);
    }
    return result;
}
}   // namespace f4m_1424752e0

// @f4 0x142475350
namespace f4m_142475350 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphQueue.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142475350
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
          ValueType* GetFirst()       { return (ValueType*)Root.pNext; }
    bool IsNull (const ValueType* p) const { return p == (const T*)(const B*)&Root; }
    inline static       ValueType* GetPrev(      ValueType* p) { return (ValueType*)p->pPrev; }
    inline static       ValueType* GetNext(      ValueType* p) { return (ValueType*)p->pNext; }
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
    inline static const ValueType* GetPrev(const ValueType* self) { return Accessor::GetPrev(self); }
    inline static       ValueType* GetNext(ValueType* self)       { return Accessor::GetNext(self); }
    bool IsLast (const ValueType* p) const { return p == GetPrev(&Root); }
    bool IsNull (const ValueType* p) const { return p == &Root; }
private:
    ValueType Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline void    Clear()
    {
        if (pObject) pObject->Release();
        pObject = 0;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator> class ArrayUnsafeBase
{
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform {
template<class T, int PageSize, class Allocator> class ListAllocBase
{
private:
    struct PageType
    {
    };
    struct NodeType
    {
    };
private:
    PageType*   FirstPage;
    PageType*   LastPage;
    unsigned    NumElementsInPage;
    NodeType*   FirstEmptySlot;
    void*       pHeapOrPtr;
};
template<class T, int PageSize=127, int SID=Stat_Default_Mem>
class ListAllocLH_POD :
    public ListAllocBase<T, PageSize, AllocatorLH_POD<T, SID> >
{
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class FontCacheHandle;
struct GlyphParam
{
    FontCacheHandle*    pFont;
    UInt16              GlyphIndex;
    UInt16              FontSize;
    UInt16              Flags;
    UInt16              BlurX;
    UInt16              BlurY;
};
}}
namespace Scaleform { namespace Render {
enum FenceType
{
    FenceType_Vertex,
    FenceType_Fragment
};
class FenceImpl
{
    friend class RenderSync;
public:
    bool IsPending(FenceType waitType) const;
    void WaitFence(FenceType waitType) const;
};
class Fence
{
public:
    bool IsPending(FenceType waitType) const { return ( HasData && Data ) ? Data->IsPending(waitType) : false; }
    void WaitFence(FenceType waitType) const { if ( HasData && Data ) Data->WaitFence(waitType); }
    void Release();
private:
    union
    {
        FenceImpl* Data;
        RenderSync*  RSContext;
    };
    UInt16 RefCount;
    UInt8  HasData;
};
}}
namespace Scaleform { namespace Render {
struct GlyphRect
{
    UInt16 x,y,w,h;
};
struct GlyphNode;
struct GlyphBand;
struct TextNotifier : public ListNode<TextNotifier>
{
};
struct GlyphSlot : ListNode<GlyphSlot>
{
    GlyphNode*          pRoot;
    GlyphSlot*          pPrevInBand;
    GlyphSlot*          pNextInBand;
    GlyphSlot*          pPrevActive;
    GlyphSlot*          pNextActive;
    GlyphBand*          pBand;
    UInt16              TextureId;
    UInt16              x,w;
    unsigned            PinCount;
    List<TextNotifier>  TextFields;
    Ptr<Fence>          SlotFence;
};
struct GlyphSlot_Band
{
static const GlyphSlot* GetPrev(const GlyphSlot* self) { return self->pPrevInBand; }
static       GlyphSlot* GetNext(GlyphSlot* self)       { return self->pNextInBand; }
};
struct GlyphNode
{
    GlyphParam     Param;
    GlyphSlot*     pSlot;
    GlyphNode*     pNext;
    GlyphNode*     pNex2;
    GlyphRect      mRect;
};
struct GlyphBand
{
    UInt16 TextureId;
    UInt16 y,h;
    UInt16 RightSpace;
    List2<GlyphSlot, GlyphSlot_Band> Slots;
};
class GlyphQueue
{
public:
    enum { SID = StatRender_Font_Mem };
    static bool IsPinned(GlyphSlot* slot, bool waitOn = false)
    {
        if ( slot->PinCount > 0 )
            return true;
        if ( waitOn && slot->SlotFence )
            slot->SlotFence->WaitFence(FenceType_Fragment);
        else if (slot->SlotFence && slot->SlotFence->IsPending(FenceType_Fragment))
            return true;
        slot->SlotFence.Clear();
        return false;
    }
private:
    GlyphNode*          packGlyph(unsigned w, unsigned h, GlyphSlot* slot);
    bool                checkDistance(GlyphSlot* slot) const;
    GlyphSlot*          mergeSlotWithNeighbor(GlyphSlot* slot);
    void                mergeSlots(GlyphSlot* from, GlyphSlot* to, unsigned w);
    GlyphNode*          evictOldSlot(unsigned w, unsigned h, unsigned pass);
    void                releaseSlot(GlyphSlot* slot);
    unsigned                                    MinSlotSpace;
    unsigned                                    FirstTexture;
    unsigned                                    NumTextures;
    unsigned                                    TextureWidth;
    unsigned                                    TextureHeight;
    unsigned                                    MaxSlotHeight;
    unsigned                                    NumBandsInTexture;
    bool                                        FenceWaitOnFullCache;
    ListAllocLH_POD<GlyphSlot, 127, SID>        Slots;
    List<GlyphSlot>                             SlotQueue;
    unsigned                                    SlotQueueSize;
};
}}
namespace Scaleform { namespace Render {
bool GlyphQueue::checkDistance(GlyphSlot* slot) const
{
    GlyphSlot* slot1 = slot;
    GlyphSlot* slot2 = slot;
    for(;;)
    {
        if (SlotQueue.IsNull(slot1))
            return true;
        if (SlotQueue.IsNull(slot2))
            break;
        slot1 = SlotQueue.GetPrev(slot1);
        slot2 = SlotQueue.GetNext(slot2);
    }
    return false;
}
GlyphNode* GlyphQueue::evictOldSlot(unsigned w, unsigned h, unsigned pass)
{
    GlyphSlot* slot = SlotQueue.GetFirst();
    unsigned i;
    unsigned queueLimit = pass ? SlotQueueSize : (SlotQueueSize / 2);
    for (i = 0; i <= queueLimit && !SlotQueue.IsNull(slot); ++i)
    {
        if (!IsPinned(slot, FenceWaitOnFullCache))
        {
            if (unsigned(slot->w) >= w)
            {
                releaseSlot(slot);
                return packGlyph(w, h, slot);
            }
            else
            {
                GlyphSlot* mergedWith = mergeSlotWithNeighbor(slot);
                if (mergedWith)
                {
                    if (mergedWith->pRoot->mRect.w >= w)
                    {
                        return packGlyph(w, h, mergedWith);
                    }
                    break;
                }
            }
        }
        slot = SlotQueue.GetNext(slot);
    }
    slot = SlotQueue.GetFirst();
    while (!SlotQueue.IsNull(slot))
    {
        if (!IsPinned(slot, FenceWaitOnFullCache))
        {
            unsigned w2 = 0;
            GlyphSlot* to = slot;
            GlyphBand* band = slot->pBand;
            while (!band->Slots.IsNull(to) && !IsPinned(to, FenceWaitOnFullCache))
            {
                bool canContinue = (pass == 0) ? checkDistance(to) : true;
                if (to != slot && !canContinue)
                    break;
                if (to->w >= w)
                {
                    releaseSlot(to);
                    return packGlyph(w, h, to);
                }
                w2 += to->w;
                if (band->RightSpace &&
                    band->Slots.IsLast(to) &&
                    w2 + band->RightSpace >= w)
                {
                    w2 += band->RightSpace;
                    band->RightSpace = 0;
                }
                if (w2 >= w)
                {
                    mergeSlots(slot, to, w2);
                    return packGlyph(w, h, slot);
                }
                to = band->Slots.GetNext(to);
            }
        }
        slot = SlotQueue.GetNext(slot);
    }
    return 0;
}
}}
}   // namespace f4m_142475350

// @f4 0x142475660
namespace f4m_142475660 {
struct NodeKey;

struct TreeNode
{
    const NodeKey* key;
    std::aligned_storage<0x18, 8>::type nodeState;
    TreeNode* firstChild;
    TreeNode* nextSibling;
};

TreeNode* FUN_142475660(TreeNode* node, const NodeKey* key)
{
    while (node)
    {
        if (node->key == key)
        {
            return node;
        }
        TreeNode* match = FUN_142475660(node->firstChild, key);
        if (match)
        {
            return match;
        }
        node = node->nextSibling;
    }
    return 0;
}
}   // namespace f4m_142475660

// @f4 0x1424756b0
namespace f4m_1424756b0 {
namespace Scaleform
{
typedef unsigned short UInt16;

namespace Render
{
class Font;
struct GlyphSlot;
struct GlyphBand;

struct GlyphParam
{
    Font* pFont;
    UInt16 GlyphIndex;
    UInt16 FontSize;
    UInt16 Flags;
    UInt16 BlurX;
    UInt16 BlurY;
    UInt16 BlurStrength;
    UInt16 Outline;
};

struct GlyphRect
{
    UInt16 x, y, w, h;
};

template <class T>
struct Point
{
    T x, y;
};

struct GlyphNode
{
    GlyphParam Param;
    GlyphSlot* pSlot;
    GlyphNode* pNext;
    GlyphNode* pNex2;
    GlyphRect mRect;
    Point<short> Origin;
    float Scale;
};

struct GlyphBand
{
    UInt16 TextureId;
    UInt16 y;
    UInt16 h;
    UInt16 RightSpace;
};

struct GlyphSlot
{
    enum { FullFlag = 0x8000 };

    GlyphSlot* pPrev;
    GlyphSlot* pNext;
    GlyphNode* pRoot;
    GlyphSlot* pPrevQueue;
    GlyphSlot* pNextQueue;
    GlyphSlot* pPrev2;
    GlyphSlot* pNext2;
    GlyphBand* pBand;
    UInt16 TextureId;
    UInt16 x;
    UInt16 w;
    UInt16 Failures;
};

template <class T, int PageSize, int SID>
struct ListAllocLH_POD
{
    struct Page;
    Page* pFirstPage;
    Page* pLastPage;
    unsigned NumElementsInPage;
    T* pFirstEmptySlot;
    void* pHeap;
};

template <class T>
struct List
{
    T* pPrev;
    T* pNext;
};

template <class T>
struct List2
{
    T Root;
};

class GlyphQueue
{
public:
    enum { MaxSlotFailures = 16 };

    GlyphNode* findSpaceInSlots(unsigned w, unsigned h);

private:
    void splitSlot(GlyphSlot* slot, unsigned w);
    void splitGlyph(GlyphSlot* slot, bool left, unsigned w);
    GlyphNode* packGlyph(unsigned w, unsigned h, GlyphNode* root);

    unsigned MinSlotSpace;
    unsigned FirstTexture;
    unsigned NumTextures;
    unsigned TextureWidth;
    unsigned TextureHeight;
    unsigned MaxSlotHeight;
    unsigned NumBandsInTexture;
    bool FenceWaitOnFullCache;
    ListAllocLH_POD<GlyphSlot, 127, 75> Slots;
    List<GlyphSlot> SlotQueue;
    unsigned SlotQueueSize;
    List2<GlyphSlot> ActiveSlots;
};

// src: PC_PDB_2019 0x1424756b0
GlyphNode* GlyphQueue::findSpaceInSlots(unsigned w, unsigned h)
{
    GlyphSlot* slot = ActiveSlots.Root.pNext2;
    while (slot != &ActiveSlots.Root)
    {
        GlyphSlot* next = slot->pNext2;
        GlyphNode* root = slot->pRoot;
        if (root->Param.pFont == 0 && slot->w > 2 * w)
        {
            if (root->pNext == 0)
            {
                if (root->pNex2 == 0)
                    splitSlot(slot, w);
            }
            else if (root->pNex2 == 0 && root->mRect.h == slot->pBand->h && root->mRect.w > w)
            {
                bool left = root->mRect.x == slot->x;
                bool right = root->mRect.x + root->mRect.w == slot->x + slot->w;
                if (left != right)
                    splitGlyph(slot, left, w);
            }
        }
        GlyphNode* node = packGlyph(w, h, slot->pRoot);
        if (node == 0)
            slot->Failures++;
        if (slot->Failures > MaxSlotFailures)
        {
            slot->pPrev2->pNext2 = slot->pNext2;
            slot->pNext2->pPrev2 = slot->pPrev2;
            slot->TextureId |= GlyphSlot::FullFlag;
        }
        else if (slot->Failures && node)
        {
            slot->Failures--;
        }
        if (node)
            return node;
        slot = next;
    }
    return 0;
}
}
}
}   // namespace f4m_1424756b0

// @f4 0x142475810
namespace f4m_142475810 {
struct GlyphSlot;

// A horizontal band of a glyph texture.
struct GlyphBand {
    uint16_t textureId;
    uint16_t y;
    uint16_t h;
};

// A rectangle in a glyph texture.
struct GlyphRect {
    uint16_t x;
    uint16_t y;
    uint16_t w;
    uint16_t h;

    GlyphRect(uint16_t left, uint16_t top, uint16_t width, uint16_t height) : x(left), y(top), w(width), h(height) {}
};

// The glyph a node holds.
struct GlyphParam {
    const void* font;
    const void* glyph;
    uint16_t index;
    uint16_t flags;

    void Clear() {
        font = 0;
        glyph = 0;
        index = 0;
        flags = 0x10;
    }
};

// A node of a slot's packing tree.
struct GlyphNode {
    GlyphParam param;
    GlyphSlot* slot;
    GlyphNode* left;
    GlyphNode* right;
    GlyphRect rect;
    uint32_t origin;
};

// An intrusive list root that points at itself when empty.
struct ListRoot {
    ListRoot* next;
    ListRoot* prev;

    void Init() {
        next = this;
        prev = this;
    }
};

// A run of a band that holds one packing tree.
struct GlyphSlot {
    GlyphSlot* prev;
    GlyphSlot* next;
    GlyphNode* root;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    GlyphBand* band;
    uint16_t textureId;
    uint16_t x;
    uint16_t w;
    uint16_t failures;
    uint32_t pinCount;
    ListRoot glyphs;
    void* unk60;
};

// Paged pools of fixed-size items with a free list.
struct GlyphSlotPool {
    void* unk00;
    uint8_t* page;
    uint32_t pageUsed;
    void* freeList;
    void* heap;

    GlyphSlot* FUN_142474fa0();
};

struct GlyphNodePool {
    GlyphNode* FUN_142474f00();
};

struct GlyphQueue {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    GlyphSlotPool slots;

    GlyphNodePool* GetNodePool() { return reinterpret_cast<GlyphNodePool*>(reinterpret_cast<uint8_t*>(this) + 0xc8); }

    GlyphSlot* FUN_142475810(GlyphBand* band, unsigned x, unsigned w);
};

// Takes a new slot of the band with an empty packing tree covering it.
GlyphSlot* GlyphQueue::FUN_142475810(GlyphBand* band, unsigned x, unsigned w) {
    GlyphSlot* slot = slots.FUN_142474fa0();
    GlyphNode* root = GetNodePool()->FUN_142474f00();
    slot->band = band;
    slot->root = root;
    slot->textureId = band->textureId;
    slot->x = static_cast<uint16_t>(x);
    slot->w = static_cast<uint16_t>(w);
    slot->failures = 0;
    slot->pinCount = 0;
    slot->glyphs.Init();
    slot->unk60 = 0;
    root->param.Clear();
    root->slot = slot;
    root->left = 0;
    root->right = 0;
    root->rect = GlyphRect(slot->x, band->y, slot->w, band->h);
    root->origin = 0;
    return slot;
}
}   // namespace f4m_142475810

// @f4 0x1424758f0
namespace f4m_1424758f0 {
// src: PC_PDB_2019 0x1424758f0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members)
    template <class Item>
    struct ListNode
    {
        Item* pPrev;
        Item* pNext;
    };

    // src: PDB 1.10.155 (Destruct)
    template <class Item, int Id>
    struct AllocatorLH_POD
    {
        static void Destruct(Item*) {}
    };

    // src: PDB 1.10.155 (members, Free)
    template <class Item, int PerPage, class Heap>
    class ListAllocBase
    {
    public:
        struct PageType;
        struct NodeType
        {
            NodeType* pNext;
        };

        void Free(Item* element)
        {
            Heap::Destruct(element);
            // a freed element becomes the head of the free list
            NodeType* node = (NodeType*)element;
            node->pNext = FirstEmptySlot;
            FirstEmptySlot = node;
        }

        PageType* FirstPage;
        PageType* LastPage;
        unsigned int NumElementsInPage;
        NodeType* FirstEmptySlot;
        void* pHeapOrPtr;
    };

    template <class Item, int PerPage, int Id>
    class ListAllocLH_POD : public ListAllocBase<Item, PerPage, AllocatorLH_POD<Item, Id> >
    {
    };

    // src: PDB 1.10.155 (member, Remove)
    template <class Item, class Link>
    class List
    {
    public:
        static void Remove(Item* element)
        {
            element->pPrev->pNext = element->pNext;
            element->pNext->pPrev = element->pPrev;
        }

        ListNode<Link> Root;
    };

    // src: PDB 1.10.155 (member, link helpers, IsNull, Remove, PushFront)
    template <class Item, class Links>
    class List2
    {
    public:
        static Item* GetPrev(Item* element) { return Links::GetPrev(element); }
        static Item* GetNext(Item* element) { return Links::GetNext(element); }

        bool IsNull(const Item* element) const { return element == &Root; }

        static void Remove(Item* element)
        {
            Links::SetNext(GetPrev(element), GetNext(element));
            Links::SetPrev(GetNext(element), GetPrev(element));
        }

        void PushFront(Item* element)
        {
            Links::SetNext(element, GetNext(&Root));
            Links::SetPrev(element, &Root);
            Links::SetPrev(GetNext(&Root), element);
            Links::SetNext(&Root, element);
        }

        Item Root;
    };

    namespace Render
    {
        class Font;
        struct GlyphSlot;
        struct GlyphBand;

        // src: PDB 1.10.155 (members, constructor)
        struct GlyphRect
        {
            GlyphRect(unsigned int left, unsigned int top, unsigned int width, unsigned int height)
                : x((unsigned short)left), y((unsigned short)top), w((unsigned short)width), h((unsigned short)height)
            {
            }

            unsigned short x;
            unsigned short y;
            unsigned short w;
            unsigned short h;
        };

        // src: PDB 1.10.155 (member, size)
        struct GlyphParam
        {
            Font* pFont;
            uint8_t unknown008[0x10];
        };

        // src: PDB 1.10.155 (members)
        struct GlyphNode
        {
            GlyphParam Param;
            GlyphSlot* pSlot;
            GlyphNode* pNext;
            GlyphNode* pNex2;
            GlyphRect mRect;
            uint8_t unknown038[0x8];
        };

        // src: PDB 1.10.155 (base, members, flag)
        struct GlyphSlot : public ListNode<GlyphSlot>
        {
            enum
            {
                FullFlag = 0x8000
            };

            GlyphNode* pRoot;
            GlyphSlot* pPrevInBand;
            GlyphSlot* pNextInBand;
            GlyphSlot* pPrevActive;
            GlyphSlot* pNextActive;
            GlyphBand* pBand;
            unsigned short TextureId;
            unsigned short x;
            unsigned short w;
            unsigned short Failures;
            unsigned int PinCount;
            uint64_t unknown050[0x3];
        };

        // src: PDB 1.10.155 (link helpers)
        struct GlyphSlot_Band
        {
            static void SetPrev(GlyphSlot* slot, GlyphSlot* other) { slot->pPrevInBand = other; }
            static void SetNext(GlyphSlot* slot, GlyphSlot* other) { slot->pNextInBand = other; }
            static GlyphSlot* GetPrev(GlyphSlot* slot) { return slot->pPrevInBand; }
            static GlyphSlot* GetNext(GlyphSlot* slot) { return slot->pNextInBand; }
        };

        // src: PDB 1.10.155 (link helpers)
        struct GlyphSlot_Active
        {
            static void SetPrev(GlyphSlot* slot, GlyphSlot* other) { slot->pPrevActive = other; }
            static void SetNext(GlyphSlot* slot, GlyphSlot* other) { slot->pNextActive = other; }
            static GlyphSlot* GetPrev(GlyphSlot* slot) { return slot->pPrevActive; }
            static GlyphSlot* GetNext(GlyphSlot* slot) { return slot->pNextActive; }
        };

        // src: PDB 1.10.155 (members)
        struct GlyphBand
        {
            unsigned short TextureId;
            unsigned short y;
            unsigned short h;
            unsigned short RightSpace;
            List2<GlyphSlot, GlyphSlot_Band> Slots;
        };

        // src: PDB 1.10.155 (members, releaseSlot, mergeSlotWithNeighbor)
        class GlyphQueue
        {
        private:
            void releaseSlot(GlyphSlot* slot);
            GlyphSlot* mergeSlotWithNeighbor(GlyphSlot* slot);

            uint8_t unknown000[0x20];
            ListAllocLH_POD<GlyphSlot, 127, 75> Slots;
            List<GlyphSlot, GlyphSlot> SlotQueue;
            unsigned int SlotQueueSize;
            List2<GlyphSlot, GlyphSlot_Active> ActiveSlots;
            ListAllocLH_POD<GlyphNode, 127, 75> Glyphs;
        };

        GlyphSlot* GlyphQueue::mergeSlotWithNeighbor(GlyphSlot* slot)
        {
            // prefer the right neighbour in the band, else the left one
            GlyphBand* band = slot->pBand;
            GlyphSlot* neighbour = band->Slots.GetNext(slot);
            bool rightSide = true;
            if (band->Slots.IsNull(neighbour))
            {
                neighbour = band->Slots.GetPrev(slot);
                rightSide = false;
            }

            // merge only into a neighbour no wider than this slot
            if (band->Slots.IsNull(neighbour) || neighbour->w > slot->w)
            {
                return 0;
            }

            GlyphNode* ownGlyph = slot->pRoot;
            GlyphNode* neighbourGlyph = neighbour->pRoot;
            releaseSlot(slot);
            unsigned int left = slot->x;
            unsigned int width = slot->w;
            SlotQueue.Remove(slot);
            SlotQueueSize--;
            if ((slot->TextureId & GlyphSlot::FullFlag) == 0)
            {
                ActiveSlots.Remove(slot);
            }
            band->Slots.Remove(slot);
            Slots.Free(slot);

            // an empty full-height rectangle that touches the freed space can simply grow
            bool joinRect = false;
            if (neighbourGlyph->Param.pFont == 0 && neighbourGlyph->pNex2 == 0 && neighbourGlyph->mRect.h == band->h)
            {
                if (rightSide)
                {
                    joinRect = left + width == unsigned(neighbourGlyph->mRect.x);
                }
                else
                {
                    joinRect = unsigned(neighbourGlyph->mRect.x + neighbourGlyph->mRect.w) == left;
                }
            }
            if (joinRect)
            {
                Glyphs.Free(ownGlyph);
                if (rightSide)
                {
                    neighbourGlyph->mRect.x = (unsigned short)left;
                }
                neighbourGlyph->mRect.w = (unsigned short)(neighbourGlyph->mRect.w + width);
            }
            else
            {
                ownGlyph->pNext = neighbourGlyph;
                ownGlyph->pNex2 = 0;
                ownGlyph->pSlot = neighbour;
                ownGlyph->mRect = GlyphRect(left, band->y, width, band->h);
                neighbour->pRoot = ownGlyph;
            }

            if (rightSide)
            {
                neighbour->x = (unsigned short)left;
            }
            neighbour->w = (unsigned short)(neighbour->w + width);

            if (neighbour->TextureId & GlyphSlot::FullFlag)
            {
                neighbour->Failures = 0;
                neighbour->TextureId &= ~GlyphSlot::FullFlag;
                ActiveSlots.PushFront(neighbour);
            }
            return neighbour;
        }
    }
}
}   // namespace f4m_1424758f0

// @f4 0x142475ac0
namespace f4m_142475ac0 {
// src: PC_PDB_2019 0x142475ac0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members)
    template <class Item>
    struct ListNode
    {
        Item* pPrev;
        Item* pNext;
    };

    // src: PDB 1.10.155 (Destruct)
    template <class Item, int Id>
    struct AllocatorLH_POD
    {
        static void Destruct(Item*) {}
    };

    // src: PDB 1.10.155 (members, Free)
    template <class Item, int PerPage, class Heap>
    class ListAllocBase
    {
    public:
        struct PageType;
        struct NodeType
        {
            NodeType* pNext;
        };

        void Free(Item* element)
        {
            Heap::Destruct(element);
            // a freed element becomes the head of the free list
            NodeType* node = (NodeType*)element;
            node->pNext = FirstEmptySlot;
            FirstEmptySlot = node;
        }

        PageType* FirstPage;
        PageType* LastPage;
        unsigned int NumElementsInPage;
        NodeType* FirstEmptySlot;
        void* pHeapOrPtr;
    };

    template <class Item, int PerPage, int Id>
    class ListAllocLH_POD : public ListAllocBase<Item, PerPage, AllocatorLH_POD<Item, Id> >
    {
    };

    // src: PDB 1.10.155 (member, Remove, PushFront, BringToFront)
    template <class Item, class Link>
    class List
    {
    public:
        void PushFront(Item* element)
        {
            element->pNext = Root.pNext;
            element->pPrev = (Item*)&Root;
            Root.pNext->pPrev = element;
            Root.pNext = element;
        }

        void BringToFront(Item* element)
        {
            Remove(element);
            PushFront(element);
        }

        static void Remove(Item* element)
        {
            element->pPrev->pNext = element->pNext;
            element->pNext->pPrev = element->pPrev;
        }

        ListNode<Link> Root;
    };

    // src: PDB 1.10.155 (member, link helpers, IsNull, Remove, PushFront)
    template <class Item, class Links>
    class List2
    {
    public:
        static Item* GetPrev(Item* element) { return Links::GetPrev(element); }
        static Item* GetNext(Item* element) { return Links::GetNext(element); }

        bool IsNull(const Item* element) const { return element == &Root; }

        static void Remove(Item* element)
        {
            Links::SetNext(GetPrev(element), GetNext(element));
            Links::SetPrev(GetNext(element), GetPrev(element));
        }

        void PushFront(Item* element)
        {
            Links::SetNext(element, GetNext(&Root));
            Links::SetPrev(element, &Root);
            Links::SetPrev(GetNext(&Root), element);
            Links::SetNext(&Root, element);
        }

        Item Root;
    };

    namespace Render
    {
        class Font;
        struct GlyphSlot;
        struct GlyphBand;

        // src: PDB 1.10.155 (members, constructor)
        struct GlyphRect
        {
            GlyphRect(unsigned int left, unsigned int top, unsigned int width, unsigned int height)
                : x((unsigned short)left), y((unsigned short)top), w((unsigned short)width), h((unsigned short)height)
            {
            }

            unsigned short x;
            unsigned short y;
            unsigned short w;
            unsigned short h;
        };

        // src: PDB 1.10.155 (member, size)
        struct GlyphParam
        {
            Font* pFont;
            uint8_t unknown008[0x10];
        };

        // src: PDB 1.10.155 (members)
        struct GlyphNode
        {
            GlyphParam Param;
            GlyphSlot* pSlot;
            GlyphNode* pNext;
            GlyphNode* pNex2;
            GlyphRect mRect;
            uint8_t unknown038[0x8];
        };

        // src: PDB 1.10.155 (base, members, flag)
        struct GlyphSlot : public ListNode<GlyphSlot>
        {
            enum
            {
                FullFlag = 0x8000
            };

            GlyphNode* pRoot;
            GlyphSlot* pPrevInBand;
            GlyphSlot* pNextInBand;
            GlyphSlot* pPrevActive;
            GlyphSlot* pNextActive;
            GlyphBand* pBand;
            unsigned short TextureId;
            unsigned short x;
            unsigned short w;
            unsigned short Failures;
            unsigned int PinCount;
            uint64_t unknown050[0x3];
        };

        // src: PDB 1.10.155 (link helpers)
        struct GlyphSlot_Band
        {
            static void SetPrev(GlyphSlot* slot, GlyphSlot* other) { slot->pPrevInBand = other; }
            static void SetNext(GlyphSlot* slot, GlyphSlot* other) { slot->pNextInBand = other; }
            static GlyphSlot* GetPrev(GlyphSlot* slot) { return slot->pPrevInBand; }
            static GlyphSlot* GetNext(GlyphSlot* slot) { return slot->pNextInBand; }
        };

        // src: PDB 1.10.155 (link helpers)
        struct GlyphSlot_Active
        {
            static void SetPrev(GlyphSlot* slot, GlyphSlot* other) { slot->pPrevActive = other; }
            static void SetNext(GlyphSlot* slot, GlyphSlot* other) { slot->pNextActive = other; }
            static GlyphSlot* GetPrev(GlyphSlot* slot) { return slot->pPrevActive; }
            static GlyphSlot* GetNext(GlyphSlot* slot) { return slot->pNextActive; }
        };

        // src: PDB 1.10.155 (members)
        struct GlyphBand
        {
            unsigned short TextureId;
            unsigned short y;
            unsigned short h;
            unsigned short RightSpace;
            List2<GlyphSlot, GlyphSlot_Band> Slots;
        };

        // src: PDB 1.10.155 (members, releaseSlot, mergeSlots)
        class GlyphQueue
        {
        private:
            void releaseSlot(GlyphSlot* slot);
            void mergeSlots(GlyphSlot* from, GlyphSlot* to, unsigned int w);

            uint8_t unknown000[0x20];
            ListAllocLH_POD<GlyphSlot, 127, 75> Slots;
            List<GlyphSlot, GlyphSlot> SlotQueue;
            unsigned int SlotQueueSize;
            List2<GlyphSlot, GlyphSlot_Active> ActiveSlots;
            ListAllocLH_POD<GlyphNode, 127, 75> Glyphs;
        };

        void GlyphQueue::mergeSlots(GlyphSlot* from, GlyphSlot* to, unsigned int w)
        {
            // release every slot from "from" to "to"; all but the first leave the band
            GlyphSlot* current = from;
            GlyphBand* ownBand = current->pBand;
            for (;;)
            {
                GlyphSlot* following = ownBand->Slots.GetNext(current);
                releaseSlot(current);
                if (current != from)
                {
                    Glyphs.Free(current->pRoot);
                    SlotQueue.Remove(current);
                    SlotQueueSize--;
                    if ((current->TextureId & GlyphSlot::FullFlag) == 0)
                        ActiveSlots.Remove(current);
                    ownBand->Slots.Remove(current);
                    Slots.Free(current);
                }
                if (current == to)
                    break;
                current = following;
            }
            // the first slot takes the whole merged width
            from->w = (unsigned short)w;
            from->pRoot->mRect.w = (unsigned short)w;
            SlotQueue.BringToFront(from);
        }
    }
}
}   // namespace f4m_142475ac0

// @f4 0x142475bf0
namespace f4m_142475bf0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphQueue.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142475bf0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
template<class C>
class Ptr
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator> class ArrayUnsafeBase
{
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform {
template<class T, int PageSize, class Allocator> class ListAllocBase
{
private:
    struct PageType
    {
    };
    struct NodeType
    {
    };
public:
    T* Alloc(const T& v);
private:
    PageType*   FirstPage;
    PageType*   LastPage;
    unsigned    NumElementsInPage;
    NodeType*   FirstEmptySlot;
    void*       pHeapOrPtr;
};
template<class T, int PageSize=127, int SID=Stat_Default_Mem>
class ListAllocLH_POD :
    public ListAllocBase<T, PageSize, AllocatorLH_POD<T, SID> >
{
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class FontCacheHandle;
struct GlyphParam
{
    FontCacheHandle*    pFont;
    UInt16              GlyphIndex;
    UInt16              FontSize;
    UInt16              Flags;
    UInt16              BlurX;
    UInt16              BlurY;
};
}}
namespace Scaleform { namespace Render {
enum FenceType
{
    FenceType_Vertex,
    FenceType_Fragment
};
class FenceImpl
{
};
class Fence
{
};
}}
namespace Scaleform { namespace Render {
struct GlyphRect
{
    UInt16 x,y,w,h;
};
struct GlyphNode;
struct GlyphBand;
struct TextNotifier : public ListNode<TextNotifier>
{
};
struct GlyphSlot : ListNode<GlyphSlot>
{
    GlyphNode*          pRoot;
    GlyphSlot*          pPrevInBand;
    GlyphSlot*          pNextInBand;
    GlyphSlot*          pPrevActive;
    GlyphSlot*          pNextActive;
    GlyphBand*          pBand;
    UInt16              TextureId;
    UInt16              x,w;
    unsigned            PinCount;
    List<TextNotifier>  TextFields;
    Ptr<Fence>          SlotFence;
};
struct GlyphSlot_Active
{
};
struct GlyphNode
{
    GlyphParam     Param;
    GlyphSlot*     pSlot;
    GlyphNode*     pNext;
    GlyphNode*     pNex2;
    GlyphRect      mRect;
};
class GlyphQueue
{
public:
    enum { SID = StatRender_Font_Mem };
private:
    typedef List2<GlyphSlot, GlyphSlot_Active>                      ActiveSlotsType;
    GlyphNode*          packGlyph(unsigned w, unsigned h, GlyphNode* glyph);
    unsigned                                    MinSlotSpace;
    unsigned                                    FirstTexture;
    unsigned                                    NumTextures;
    unsigned                                    TextureWidth;
    unsigned                                    TextureHeight;
    unsigned                                    MaxSlotHeight;
    unsigned                                    NumBandsInTexture;
    ListAllocLH_POD<GlyphSlot, 127, SID>        Slots;
    List<GlyphSlot>                             SlotQueue;
    unsigned                                    SlotQueueSize;
    ActiveSlotsType                             ActiveSlots;
    ListAllocLH_POD<GlyphNode, 127, SID>        Glyphs;
};
}}
namespace Scaleform { namespace Render {
GlyphNode* GlyphQueue::packGlyph(unsigned w, unsigned h, GlyphNode* glyph)
{
    if (glyph->Param.pFont)
    {
        GlyphNode* newGlyph = 0;
        if (glyph->pNext)
            newGlyph = packGlyph(w, h, glyph->pNext);
        if (newGlyph)
            return newGlyph;
        if (glyph->pNex2)
            newGlyph = packGlyph(w, h, glyph->pNex2);
        return newGlyph;
    }
    if (w <= glyph->mRect.w && h <= glyph->mRect.h)
    {
        unsigned dw = glyph->mRect.w - w;
        unsigned dh = glyph->mRect.h - h;
        if (dw >= MinSlotSpace || dh >= MinSlotSpace)
        {
            if (dw > dh)
            {
                glyph->pNext = Glyphs.Alloc(*glyph);
                glyph->pNext->mRect.x = UInt16(glyph->mRect.x + w);
                glyph->pNext->mRect.w = UInt16(dw);
                if (dh >= MinSlotSpace)
                {
                    glyph->pNex2 = Glyphs.Alloc(*glyph);
                    glyph->pNex2->pNext  = 0;
                    glyph->pNex2->mRect.y = UInt16(glyph->mRect.y + h);
                    glyph->pNex2->mRect.h = UInt16(dh);
                    glyph->pNex2->mRect.w = UInt16(w);
                }
            }
            else
            {
                glyph->pNext = Glyphs.Alloc(*glyph);
                glyph->pNext->mRect.y = UInt16(glyph->mRect.y + h);
                glyph->pNext->mRect.h = UInt16(dh);
                if (dw >= MinSlotSpace)
                {
                    glyph->pNex2 = Glyphs.Alloc(*glyph);
                    glyph->pNex2->pNext  = 0;
                    glyph->pNex2->mRect.x = UInt16(glyph->mRect.x + w);
                    glyph->pNex2->mRect.w = UInt16(dw);
                    glyph->pNex2->mRect.h = UInt16(h);
                }
            }
        }
        glyph->mRect.w = UInt16(w);
        glyph->mRect.h = UInt16(h);
        return glyph;
    }
    return 0;
}
}}
}   // namespace f4m_142475bf0

// @f4 0x142475da0
namespace f4m_142475da0 {
// src: PC_PDB_2019 0x142475da0 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, helpers)
namespace Scaleform
{
    template <class T> struct ListNode;
    template <class T, class Accessor> class List2;

    namespace Render
    {
        class FontCacheHandle;
        struct GlyphSlot;
        struct GlyphBand;

        // src: PDB 1.10.155 (member)
        struct GlyphParam
        {
            FontCacheHandle* pFont;
            uint8_t unknown008[0x10];
        };

        // src: PDB 1.10.155 (members)
        struct GlyphRect
        {
            unsigned short x;
            unsigned short y;
            unsigned short w;
            unsigned short h;
        };

        // src: PDB 1.10.155 (members)
        struct GlyphNode
        {
            GlyphParam Param;
            GlyphSlot* pSlot;
            GlyphNode* pNext;
            GlyphNode* pNex2;
            GlyphRect mRect;
            uint8_t unknown038[0x8];
        };

        // src: PDB 1.10.155 (member)
        struct GlyphBand
        {
            uint8_t unknown000[0x4];
            unsigned short h;
        };
    }

    // src: PDB 1.10.155 (members)
    template <>
    struct ListNode<Render::GlyphSlot>
    {
        Render::GlyphSlot* pPrev;
        Render::GlyphSlot* pNext;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (base, members)
        struct GlyphSlot : public ListNode<GlyphSlot>
        {
            GlyphNode* pRoot;
            uint8_t unknown018[0x10];
            GlyphSlot* pPrevActive;
            GlyphSlot* pNextActive;
            GlyphBand* pBand;
            unsigned short TextureId;
            unsigned short x;
            unsigned short w;
            unsigned short Failures;
            uint8_t unknown048[0x20];
        };

        // src: PDB 1.10.155 (accessors)
        struct GlyphSlot_Active
        {
            static void SetPrev(GlyphSlot* self, GlyphSlot* what) { self->pPrevActive = what; }
            static void SetNext(GlyphSlot* self, GlyphSlot* what) { self->pNextActive = what; }
            static GlyphSlot* GetPrev(GlyphSlot* self) { return self->pPrevActive; }
            static GlyphSlot* GetNext(GlyphSlot* self) { return self->pNextActive; }
        };
    }

    // src: PDB 1.10.155 (member, Remove)
    template <>
    class List2<Render::GlyphSlot, Render::GlyphSlot_Active>
    {
    public:
        static void Remove(Render::GlyphSlot* p)
        {
            Render::GlyphSlot_Active::SetNext(Render::GlyphSlot_Active::GetPrev(p), Render::GlyphSlot_Active::GetNext(p));
            Render::GlyphSlot_Active::SetPrev(Render::GlyphSlot_Active::GetNext(p), Render::GlyphSlot_Active::GetPrev(p));
        }

        Render::GlyphSlot Root;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, packGlyph, splitSlot, splitGlyph)
        class GlyphQueue
        {
        private:
            GlyphNode* packGlyph(unsigned int w, unsigned int h, GlyphSlot* slot);
            GlyphNode* packGlyph(unsigned int w, unsigned int h, GlyphNode* glyph);
            void splitSlot(GlyphSlot* slot, unsigned int w);
            void splitGlyph(GlyphSlot* slot, bool left, unsigned int w);

        public:
            uint8_t unknown000[0x60];
            List2<GlyphSlot, GlyphSlot_Active> ActiveSlots;
        };

        GlyphNode* GlyphQueue::packGlyph(unsigned int w, unsigned int h, GlyphSlot* slot)
        {
            // An empty slot much wider than the glyph is split first.
            GlyphNode* glyph = slot->pRoot;
            if (glyph->Param.pFont == 0 && slot->w > 2 * w)
            {
                if (glyph->pNext == 0 && glyph->pNex2 == 0)
                {
                    splitSlot(slot, w);
                }
                else if (glyph->pNex2 == 0 && glyph->mRect.h == slot->pBand->h && glyph->mRect.w > w)
                {
                    bool touchesLeft = glyph->mRect.x == slot->x;
                    bool touchesRight = glyph->mRect.x + glyph->mRect.w == slot->x + slot->w;
                    if (touchesLeft != touchesRight)
                    {
                        splitGlyph(slot, touchesLeft, w);
                    }
                }
            }

            // A slot that keeps failing leaves the active list; a success earns it back a try.
            glyph = packGlyph(w, h, slot->pRoot);
            if (glyph == 0)
            {
                slot->Failures++;
            }

            if (slot->Failures > 16)
            {
                ActiveSlots.Remove(slot);
                slot->TextureId |= 0x8000;
            }
            else if (slot->Failures && glyph)
            {
                slot->Failures--;
            }

            return glyph;
        }
    }
}
}   // namespace f4m_142475da0

// @f4 0x142475eb0
namespace f4m_142475eb0 {
struct Item_142475eb0
{
    void* next;               
    uint8_t unk08[0x18];      
    Item_142475eb0* child20;  
    Item_142475eb0* child28;  
};

struct Owner_142475eb0
{
    uint8_t unk00[0xe0];      
    void* head;               
    uint8_t unkE8[0x20];      
    uint8_t container108;     
};

void FUN_142472930(void* container, Item_142475eb0** slot);

void FUN_142475eb0(Owner_142475eb0* owner, Item_142475eb0* item)
{
    if (item == 0)
        return;

    FUN_142475eb0(owner, item->child20);
    FUN_142475eb0(owner, item->child28);

    if (item->next != 0)
    {
        Item_142475eb0* slot = item;
        FUN_142472930(&owner->container108, &slot);
    }

    item->next = 0;
    item->next = owner->head;
    owner->head = item;
}
}   // namespace f4m_142475eb0

// @f4 0x142475f20
namespace f4m_142475f20 {
namespace Scaleform {

typedef unsigned short UInt16;
typedef short SInt16;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };

    C First;
    U Second;
};

template<class T, int SID>
struct AllocatorLH
{
};

template<class C, class HashF>
class HashsetCachedNodeEntry
{
};

template<class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    template<class K>
    void RemoveAlt(const K& key);

    void* pTable;
};

template<class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

template<class T, class B = T>
class List
{
public:
    bool IsEmpty() const { return Root.pNext == (const T*)&Root; }
    T* GetFirst() const { return Root.pNext; }

    ListNode<B> Root;
};

template<class T, int PageSize, int SID>
class ListAllocLH_POD
{
public:
    void Free(T* element)
    {
        *(T**)element = FirstEmptySlot;
        FirstEmptySlot = element;
    }

    void* FirstPage;
    void* LastPage;
    UPInt NumElementsInPage;
    T* FirstEmptySlot;
    char Pad[0x28 - 0x20];
};

namespace Render {

enum FenceType
{
    FenceType_Vertex,
    FenceType_Fragment
};

class FenceImpl
{
public:
    void WaitFence(FenceType waitType) const;
};

class Fence
{
public:
    void Release();

    void WaitFence(FenceType waitType) const
    {
        if (HasData && Data)
            Data->WaitFence(waitType);
    }

    FenceImpl* Data;
    UInt16 RefCount;
    bool HasData;
};

template<class C>
class Ptr
{
public:
    Ptr& operator=(C* p)
    {
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }

    C* pObject;
};

class FontCacheHandle;
struct GlyphSlot;
struct GlyphNode;
struct GlyphBand;
class TextMeshProvider;

struct GlyphParam
{
    FontCacheHandle* pFont;
    UInt16 GlyphIndex;
    UInt16 FontSize;
    UInt16 Flags;
    UInt16 BlurX;
    UInt16 BlurY;
    UInt16 BlurStrength;
};

struct GlyphParamHash
{
    GlyphParamHash(const GlyphParam* param) : pParam(param) {}

    const GlyphParam* pParam;
};

struct GlyphRect
{
    GlyphRect(UInt16 x_, UInt16 y_, UInt16 w_, UInt16 h_) : x(x_), y(y_), w(w_), h(h_) {}

    UInt16 x, y, w, h;
};

template<class T>
struct Point
{
    T x, y;
};

struct GlyphNode
{
    GlyphParam Param;
    GlyphSlot* pSlot;
    GlyphNode* pNext;
    GlyphNode* pNex2;
    GlyphRect mRect;
    Point<SInt16> Origin;
    float Scale;
};

struct TextNotifier : public ListNode<TextNotifier>
{
    TextMeshProvider* pText;
    GlyphSlot* pSlot;
};

struct GlyphSlot : public ListNode<GlyphSlot>
{
    GlyphNode* pRoot;
    GlyphSlot* pPrevInBand;
    GlyphSlot* pNextInBand;
    GlyphSlot* pPrevActive;
    GlyphSlot* pNextActive;
    GlyphBand* pBand;
    UInt16 TextureId;
    UInt16 x;
    UInt16 w;
    UInt16 Failures;
    UInt32 PinCount;
    List<TextNotifier> TextFields;
    Ptr<Fence> SlotFence;
};

struct GlyphBand
{
    UInt16 TextureId;
    UInt16 y;
    UInt16 h;
    UInt16 RightSpace;
    char Pad[0x20 - 0x08];
    GlyphSlot* pLastSlot;
};

struct GlyphSlot_Active
{
};

template<class T, class Accessor>
class List2
{
public:
    void PushFront(T* e)
    {
        T* next = Root.pNextActive;
        e->pPrevActive = &Root;
        e->pNextActive = next;
        Root.pNextActive->pPrevActive = e;
        Root.pNextActive = e;
    }

    T Root;
};

class GlyphEvictNotifier
{
public:
    virtual ~GlyphEvictNotifier();
    virtual void Evict(TextMeshProvider* tm);
};

class GlyphQueue
{
    typedef HashNode<GlyphParamHash, GlyphNode*, GlyphParamHash> NodeType;
    typedef HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, AllocatorLH<GlyphParamHash, 75>,
                        HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > GlyphHashType;

public:
    UInt32 MinSlotSpace;
    UInt32 FirstTexture;
    UInt32 NumTextures;
    UInt32 TextureWidth;
    UInt32 TextureHeight;
    UInt32 MaxSlotHeight;
    UInt32 NumBandsInTexture;
    bool FenceWaitOnFullCache;
    ListAllocLH_POD<GlyphSlot, 127, 75> Slots;
    List<GlyphSlot> SlotQueue;
    UInt32 SlotQueueSize;
    List2<GlyphSlot, GlyphSlot_Active> ActiveSlots;
    ListAllocLH_POD<GlyphNode, 127, 75> Glyphs;
    char Bands[0x18];
    GlyphHashType GlyphHTable;
    UInt32 NumUsedBands;
    ListAllocLH_POD<TextNotifier, 127, 75> Notifiers;
    GlyphEvictNotifier* pEvictNotifier;

private:
    void releaseGlyphTree(GlyphNode* glyph);
    void releaseSlot(GlyphSlot* slot);

    void freeGlyphTree(GlyphNode* glyph)
    {
        if (glyph)
        {
            releaseGlyphTree(glyph->pNext);
            releaseGlyphTree(glyph->pNex2);
            if (glyph->Param.pFont)
                GlyphHTable.RemoveAlt(GlyphParamHash(&glyph->Param));
            glyph->Param.pFont = 0;
            Glyphs.Free(glyph);
        }
    }
};

// src: PC_PDB_2019 0x142475f20
void GlyphQueue::releaseSlot(GlyphSlot* slot)
{
    if (slot->PinCount <= 0)
    {
        if (slot->SlotFence)
            slot->SlotFence->WaitFence(FenceType_Fragment);
        slot->SlotFence = 0;
    }

    freeGlyphTree(slot->pRoot->pNext);
    freeGlyphTree(slot->pRoot->pNex2);

    while (!slot->TextFields.IsEmpty())
        pEvictNotifier->Evict(slot->TextFields.GetFirst()->pText);

    if (slot->pRoot->Param.pFont)
    {
        GlyphParamHash h(&slot->pRoot->Param);
        GlyphHTable.RemoveAlt(h);
    }

    GlyphBand* band = slot->pBand;
    if (band->RightSpace && slot == band->pLastSlot)
    {
        slot->w += band->RightSpace;
        band->RightSpace = 0;
    }

    slot->pRoot->Param.pFont = 0;
    slot->pRoot->mRect = GlyphRect(slot->x, slot->pBand->y, slot->w, slot->pBand->h);
    slot->pRoot->pNext = 0;
    slot->pRoot->pNex2 = 0;
    slot->Failures = 0;
    slot->SlotFence = 0;

    if (slot->TextureId & 0x8000)
    {
        slot->TextureId &= 0x7FFF;
        ActiveSlots.PushFront(slot);
    }
}

}
}
}   // namespace f4m_142475f20
