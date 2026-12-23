// src/f4staging/f4blk_142470000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142474080
namespace f4m_142474080 {
namespace Scaleform {
namespace Render {

struct FontCacheHandle;
struct GlyphSlot;

struct GlyphParam
{
    FontCacheHandle* pFont;
    unsigned short GlyphIndex;
    unsigned short FontSize;
    unsigned short Flags;
    unsigned short BlurX;
    unsigned short BlurY;
    unsigned short BlurStrength;
};

struct GlyphParamHash
{
    const GlyphParam* pParam;
    size_t GetHash() const
    {
        const GlyphParam& p = *pParam;
        size_t h = (size_t)p.BlurY * 2;
        h ^= p.BlurStrength;
        h ^= p.BlurX;
        h ^= p.Flags;
        h ^= p.FontSize;
        h ^= p.GlyphIndex;
        h ^= ((size_t)p.pFont >> 6) ^ (size_t)p.pFont;
        return h;
    }
};

struct GlyphNode
{
    GlyphParam Param;
    GlyphSlot* pSlot;
};

struct GlyphSlot
{
    GlyphSlot* pNext;
    GlyphSlot* pPrev;
    void Remove()
    {
        pNext->pPrev = pPrev;
        pPrev->pNext = pNext;
    }
    void PushFront(GlyphSlot* n)
    {
        n->pPrev = this;
        n->pNext = pNext;
        pNext->pPrev = n;
        pNext = n;
    }
};

struct HashEntry
{
    size_t NextInChain;
    GlyphNode* Value;
    GlyphParamHash Key;
    size_t HashValue;
};

struct HashTable
{
    size_t EntryCount;
    size_t SizeMask;
    size_t pad[2];
    HashEntry& EntryAt(size_t i) { return ((HashEntry*)(this + 1))[i]; }
};

intptr_t FUN_142472dd0(void* hash, const GlyphParamHash& key, size_t hashValue);

struct GlyphQueue
{
    char pad00[0x48];
    GlyphSlot SlotQueue;
    char pad58[0x108 - 0x58];
    HashTable* pGlyphHTable;
    GlyphNode* FindGlyph(const GlyphParam& gp);
};

// src: PC_PDB_2019 0x142474080
GlyphNode* GlyphQueue::FindGlyph(const GlyphParam& gp)
{
    GlyphParamHash h;
    h.pParam = &gp;
    HashTable* t = pGlyphHTable;
    if (t)
    {
        size_t hash = h.GetHash();
        hash &= t->SizeMask;
        intptr_t index = FUN_142472dd0(&pGlyphHTable, h, hash);
        if (index >= 0)
        {
            HashEntry* e = &t->EntryAt(index);
            if (e)
            {
                GlyphNode** pv = &e->Value;
                if (pv)
                {
                    GlyphNode* node = *pv;
                    GlyphSlot* slot = node->pSlot;
                    GlyphSlot* root = &SlotQueue;
                    slot->pNext->pPrev = slot->pPrev;
                    slot->pPrev->pNext = slot->pNext;
                    GlyphSlot* first = root->pNext;
                    slot->pPrev = root;
                    slot->pNext = first;
                    root->pNext->pPrev = slot;
                    root->pNext = slot;
                    return node;
                }
            }
        }
    }
    return 0;
}

}
}
}   // namespace f4m_142474080

// @f4 0x142474180
namespace f4m_142474180 {
void* FUN_1424728b0(void* first, void* second, void* third, void* fourth);

void* FUN_142474180(void* first, void* second, void* third, void* fourth)
{
    void* result = FUN_1424728b0(first, second, third, fourth);
    if (result != 0)
        return (char*)result + 8;
    return 0;
}
}   // namespace f4m_142474180

// @f4 0x1424744b0
namespace f4m_1424744b0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphQueue.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1424744b0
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
public:
    static void ConstructArray(void*, UPInt) {}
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
public:
    void Reserve(UPInt cap, UPInt extraTail=0);
    void Resize(UPInt size, UPInt extraTail=0)
    {
        Reserve(size, extraTail);
        Size = size;
        Allocator::ConstructArray(Data, size);
    }
private:
    T*    Data;
    UPInt Size;
    UPInt Capacity;
};
template<class T, int SID=Stat_Default_Mem>
class ArrayUnsafeLH_POD :
    public ArrayUnsafeBase<T, AllocatorLH_POD<T, SID> >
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
private:
    struct TableType
    {
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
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
public:
    Container   mHash;
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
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
struct GlyphNode;
struct GlyphBand;
class GlyphEvictNotifier
{
};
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
struct GlyphParamHash
{
};
class GlyphQueue
{
public:
    enum { SID = StatRender_Font_Mem };
    void Clear();
    void Init(GlyphEvictNotifier* notifier,
              unsigned firstTexture, unsigned numTextures,
              unsigned textureWidth, unsigned textureHeight,
              unsigned maxSlotHeight, bool fenceWaitOnFull);
private:
    typedef HashLH<GlyphParamHash, GlyphNode*, GlyphParamHash, SID> CachedGlyphsType;
    typedef List2<GlyphSlot, GlyphSlot_Active>                      ActiveSlotsType;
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
    ActiveSlotsType                             ActiveSlots;
    ListAllocLH_POD<GlyphNode, 127, SID>        Glyphs;
    ArrayUnsafeLH_POD<GlyphBand, SID>           Bands;
    CachedGlyphsType                            GlyphHTable;
    unsigned                                    NumUsedBands;
    ListAllocLH_POD<TextNotifier, 127, SID>     Notifiers;
    GlyphEvictNotifier*                         pEvictNotifier;
};
}}
namespace Scaleform { namespace Render {
void GlyphQueue::Init(GlyphEvictNotifier* notifier,
                      unsigned firstTexture, unsigned numTextures,
                      unsigned textureWidth, unsigned textureHeight,
                      unsigned maxSlotHeight, bool fenceWaitOnFull)
{
    Clear();
    FirstTexture            = firstTexture;
    NumTextures             = numTextures;
    TextureWidth            = textureWidth;
    TextureHeight           = textureHeight;
    MaxSlotHeight           = maxSlotHeight;
    NumBandsInTexture       = textureHeight / maxSlotHeight;
    FenceWaitOnFullCache    = fenceWaitOnFull;
    Bands.Resize(NumBandsInTexture * NumTextures);
    pEvictNotifier = notifier;
}
}}
}   // namespace f4m_1424744b0

// @f4 0x142474610
namespace f4m_142474610 {
struct Sub_142474610 {
    void* target;            
    uint8_t unk08;           
    uint8_t unk09;           
    uint8_t unk0a;           
};

struct Owner_142474610 {
    uint8_t unk00[0x48];     
    uint32_t unk48;          
    uint8_t unk4c[0x14];     
    Sub_142474610* unk60;    
};

void FUN_1423274e0(void* target, int flags);
bool FUN_1423270f0(void* target, int flags);
void FUN_1423271e0(void* target);

bool FUN_142474610(Owner_142474610* owner, bool flag)
{
    if (owner->unk48 > 0u)
        return true;

    if (flag && owner->unk60)
    {
        Sub_142474610* sub = owner->unk60;
        if (sub->unk0a && sub->target)
            FUN_1423274e0(sub->target, 1);
    }
    else if (owner->unk60 && owner->unk60->unk0a && owner->unk60->target)
    {
        if (FUN_1423270f0(owner->unk60->target, 1))
            return true;
    }

    if (owner->unk60)
        FUN_1423271e0(owner->unk60);
    owner->unk60 = 0;
    return false;
}
}   // namespace f4m_142474610

// @f4 0x1424746a0
namespace f4m_1424746a0 {
namespace Scaleform
{
typedef unsigned short UInt16;
typedef unsigned __int64 UPInt;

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

struct GlyphBand;

struct GlyphSlot
{
    enum { FullFlag = 0x8000 };

    GlyphSlot* pPrev;
    GlyphSlot* pNext;
    GlyphNode* pRoot;
    GlyphSlot* pPrevBand;
    GlyphSlot* pNextBand;
    GlyphSlot* pPrev2;
    GlyphSlot* pNext2;
    GlyphBand* pBand;
    UInt16 TextureId;
    UInt16 x;
    UInt16 w;
    UInt16 Failures;
    unsigned PinCount;
    GlyphSlot* pTextPrev;
    GlyphSlot* pTextNext;
    void* pTextFields;
};

template <class T, int PageSize, int SID>
struct ListAllocLH_POD
{
    void Free(T* element)
    {
        *reinterpret_cast<T**>(element) = pFirstEmptySlot;
        pFirstEmptySlot = element;
    }

    struct Page;
    Page* pFirstPage;
    Page* pLastPage;
    unsigned NumElementsInPage;
    T* pFirstEmptySlot;
    void* pHeap;
};

struct GlyphBand
{
    UInt16 TextureId;
    UInt16 y;
    UInt16 h;
    UInt16 RightSpace;
    GlyphSlot Slots;
};

template <class T, int SID>
struct ArrayUnsafeLH_POD
{
    T& operator[](UPInt i) { return Data[i]; }
    T* Data;
    UPInt Size;
    UPInt Policy;
};

template <class T>
struct List
{
    void Remove(T* node)
    {
        node->pPrev->pNext = node->pNext;
        node->pNext->pPrev = node->pPrev;
    }
    void BringToFront(T* node)
    {
        Remove(node);
        PushFront(node);
    }
    void PushFront(T* node)
    {
        node->pNext = pNext;
        node->pPrev = reinterpret_cast<T*>(this);
        pNext->pPrev = node;
        pNext = node;
    }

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
    void MergeEmptySlots();

private:
    void releaseSlot(GlyphSlot* slot);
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
    ListAllocLH_POD<GlyphNode, 127, 75> Glyphs;
    ArrayUnsafeLH_POD<GlyphBand, 75> Bands;
    void* GlyphHTable;
    unsigned NumUsedBands;
};

// src: PC_PDB_2019 0x1424746a0
void GlyphQueue::MergeEmptySlots()
{
    for (UPInt i = 0; i < NumUsedBands; ++i)
    {
        GlyphBand& band = Bands[i];
        GlyphSlot* slot = band.Slots.pNextBand;
        while (slot != &band.Slots)
        {
            GlyphSlot* next = slot->pNextBand;
            if (next == &band.Slots)
                break;
            if ((UPInt(slot->pRoot->pNext) | UPInt(slot->pRoot->pNex2) |
                 UPInt(next->pRoot->pNext) | UPInt(next->pRoot->pNex2)) == 0)
            {
                releaseSlot(slot);
                releaseSlot(next);
                unsigned w = slot->w + next->w;
                Glyphs.Free(next->pRoot);
                next->pPrev->pNext = next->pNext;
                next->pNext->pPrev = next->pPrev;
                SlotQueueSize--;
                if ((next->TextureId & GlyphSlot::FullFlag) == 0)
                {
                    next->pPrev2->pNext2 = next->pNext2;
                    next->pNext2->pPrev2 = next->pPrev2;
                }
                next->pPrevBand->pNextBand = next->pNextBand;
                next->pNextBand->pPrevBand = next->pPrevBand;
                Slots.Free(next);
                slot->w = UInt16(w);
                slot->pRoot->mRect.x = slot->x;
                slot->pRoot->mRect.y = slot->pBand->y;
                slot->pRoot->mRect.w = UInt16(w);
                slot->pRoot->mRect.h = slot->pBand->h;
                SlotQueue.BringToFront(slot);
            }
            else
            {
                slot = next;
            }
        }
    }
}
}
}
}   // namespace f4m_1424746a0

// @f4 0x142474870
namespace f4m_142474870 {
struct Record_142474870
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
};
void FUN_142474870(Record_142474870* record)
{
    ++record->unk48;
}
}   // namespace f4m_142474870

// @f4 0x142474880
namespace f4m_142474880 {
// Does nothing (an empty override or callback).
void FUN_142474880()
{
}
}   // namespace f4m_142474880

// @f4 0x142474890
namespace f4m_142474890 {
uint64_t FUN_142474890(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg2 + 0x20) = arg1;
    *reinterpret_cast<uint64_t*>(arg2 + 0x18) = value1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(value4 + 0x20) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg2;
    return value4;
}
}   // namespace f4m_142474890

// @f4 0x1424748b0
namespace f4m_1424748b0 {
struct ListNode_1424748b0 {
    ListNode_1424748b0* next;
    ListNode_1424748b0* prev;
};

void FUN_1424748b0(ListNode_1424748b0* node, ListNode_1424748b0* other)
{
    ListNode_1424748b0* next = node->next;

    other->prev = node;
    other->next = next;

    next = node->next;
    next->prev = other;
    node->next = other;
}
}   // namespace f4m_1424748b0

// @f4 0x1424748d0
namespace f4m_1424748d0 {
struct ListNode_1424748d0 {
    ListNode_1424748d0* next;
    ListNode_1424748d0* prev;
};

void FUN_1424748d0(ListNode_1424748d0* node, ListNode_1424748d0* other)
{
    ListNode_1424748d0* next = node->next;

    other->prev = node;
    other->next = next;

    next = node->next;
    next->prev = other;
    node->next = other;
}
}   // namespace f4m_1424748d0

// @f4 0x1424748f0
namespace f4m_1424748f0 {
uint64_t FUN_1424748f0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    *reinterpret_cast<uint64_t*>(arg2 + 0x28) = arg1;
    *reinterpret_cast<uint64_t*>(arg2 + 0x30) = value1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    *reinterpret_cast<uint64_t*>(value4 + 0x28) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = arg2;
    return value4;
}
}   // namespace f4m_1424748f0

// @f4 0x142474910
namespace f4m_142474910 {
uint64_t FUN_142474910(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint64_t*>(arg2 + 0x8) = value1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(value4) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    return value4;
}
}   // namespace f4m_142474910

// @f4 0x142474930
namespace f4m_142474930 {
void FUN_142472930();

void FUN_142474930(void)
{
    FUN_142472930();
    return;
}
}   // namespace f4m_142474930

// @f4 0x142474940
namespace f4m_142474940 {
void FUN_142474940(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    *reinterpret_cast<uint64_t*>(value1 + 0x30) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    *reinterpret_cast<uint64_t*>(value4 + 0x28) = value5;
}
}   // namespace f4m_142474940

// @f4 0x142474960
namespace f4m_142474960 {
struct Node_142474960 {
    char pad[0x18];
    Node_142474960* prev;   // 0x18
    Node_142474960* next;   // 0x20
};

void FUN_142474960(Node_142474960* node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
}
}   // namespace f4m_142474960

// @f4 0x142474980
namespace f4m_142474980 {
void FUN_142474980(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(value4) = value5;
}
}   // namespace f4m_142474980

// @f4 0x1424749a0
namespace f4m_1424749a0 {
struct ListLink
{
    ListLink* previous;
    ListLink* next;
};

void FUN_1424749a0(ListLink* link)
{
    link->previous->next = link->next;
    link->next->previous = link->previous;

    ListLink* const detached = reinterpret_cast<ListLink*>(~uintptr_t(0));
    link->previous = detached;
    link->next = detached;
}
}   // namespace f4m_1424749a0

// @f4 0x1424749d0
namespace f4m_1424749d0 {
struct ListNode_1424749d0
{
    ListNode_1424749d0* prev;   
    ListNode_1424749d0* next;   
};

struct ListOwner_1424749d0
{
    uint8_t unk00[0x130];                       
    ListNode_1424749d0* head;                   
};

void FUN_1424749d0(ListOwner_1424749d0* owner, ListNode_1424749d0* node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = (ListNode_1424749d0*)-1;
    node->next = (ListNode_1424749d0*)-1;
    node->prev = owner->head;
    owner->head = node;
}
}   // namespace f4m_1424749d0

// @f4 0x142474a10
namespace f4m_142474a10 {
// src: PC_PDB_2019 0x142474a10
namespace Scaleform {

struct AllocInfo
{
    unsigned int StatId;
    AllocInfo(unsigned int statId) : StatId(statId) {}
};

class MemoryHeap
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void V10(); virtual void V11();
    virtual void Free(void* p);                                                                    // slot 12 (+0x60)
    virtual void V13();
    virtual void* AllocAutoHeap(const void* paddr, unsigned __int64 size, const AllocInfo& info); // slot 14 (+0x70)
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Memory::pGlobalHeap

namespace Scaleform {

namespace Render { struct GlyphBand { char data[0x70]; }; }

template <class T, int SID> struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, unsigned __int64 size, const char*, unsigned)
    {
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, AllocInfo(SID));
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class T, class Allocator> class ArrayUnsafeBase
{
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
    void Reserve(unsigned __int64 cap, unsigned __int64 extraTail);
};

template <>
void ArrayUnsafeBase<Render::GlyphBand, AllocatorLH_POD<Render::GlyphBand, 75> >::Reserve(unsigned __int64 cap, unsigned __int64 extraTail)
{
    if (cap > Policy)
    {
        AllocatorLH_POD<Render::GlyphBand, 75>::Free(Data);
        Policy = cap + extraTail;
        Data = Policy ? (Render::GlyphBand*)AllocatorLH_POD<Render::GlyphBand, 75>::Alloc(this, Policy * sizeof(Render::GlyphBand), 0, 0) : 0;
    }
    Size = 0;
}

}
}   // namespace f4m_142474a10

// @f4 0x142474ac0
namespace f4m_142474ac0 {
struct ArrayEntry;
struct EntryBuffer
{
    ArrayEntry* entries;
    size_t count;
    size_t capacity;
};

void FUN_142474a10(EntryBuffer* buffer, size_t required, size_t spareCapacity);

void FUN_142474ac0(EntryBuffer* buffer, size_t count, size_t spareCapacity)
{
    FUN_142474a10(buffer, count, spareCapacity);
    buffer->count = count;
}
}   // namespace f4m_142474ac0

// @f4 0x142474be0
namespace f4m_142474be0 {
uint64_t FUN_1423271e0(uint64_t);
uint64_t FUN_1423274e0(uint64_t, uint32_t);

void FUN_142474be0(uint64_t arg1)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    if (value101 == arg1 + 0x48) {
        return;
    } else {
        uint64_t loopValue1 = value101;
        for (;;) {
            const uint64_t value321 = *reinterpret_cast<const uint64_t*>(loopValue1 + 0x60);
            *reinterpret_cast<uint32_t*>(loopValue1 + 0x48) = 0;
            if (!(value321 == 0)) {
                const uint8_t value441 = *reinterpret_cast<const uint8_t*>(value321 + 0xa);
                if (!(value441 == static_cast<uint8_t>(0))) {
                    const uint64_t value501 = *reinterpret_cast<const uint64_t*>(value321);
                    if (!(value501 == 0)) {
                        FUN_1423274e0(value501, 1);
                    }
                }
            }
            const uint64_t value681 = *reinterpret_cast<const uint64_t*>(loopValue1 + 0x60);
            if (!(value681 == 0)) {
                FUN_1423271e0(value681);
            }
            *reinterpret_cast<uint64_t*>(loopValue1 + 0x60) = static_cast<uint64_t>(0);
            const uint64_t value861 = *reinterpret_cast<const uint64_t*>(loopValue1 + 0x8);
            loopValue1 = value861;
            if (loopValue1 != arg1 + 0x48) {
                continue;
            } else {
                return;
            }
        }
    }
}
}   // namespace f4m_142474be0

// @f4 0x142474c50
namespace f4m_142474c50 {
struct Resource {
    uint8_t unk00[8];
};

struct ResourceRef {
    Resource* resource;     // +0
    uint16_t useCount;      // +8
    uint8_t active;         // +0xa
};

struct ResourceHolder {
    ResourceRef* current;   // +0
};

struct ResourceManager {
    uint8_t pad00[0x48];
    int32_t pending;        // +0x48
    uint8_t pad4c[0x60 - 0x4c];
    ResourceRef* current;   // +0x60
};

bool FUN_1423270f0(Resource* resource, uint32_t mode);
bool FUN_142326a20(Resource* resource, Resource* other);
void FUN_1423271e0(ResourceRef* ref);

void FUN_142474c50(ResourceManager* self, ResourceRef* ref)
{
    if (ref && ref->active && ref->resource && FUN_1423270f0(ref->resource, 1)) {
        bool replace = true;
        if (self->current) {
            if (!ref->resource)
                replace = false;
            else if (self->current->resource && !FUN_142326a20(ref->resource, self->current->resource))
                replace = false;
        }
        if (replace) {
            ++ref->useCount;
            if (self->current)
                FUN_1423271e0(self->current);
            self->current = ref;
        }
    }
    --self->pending;
}
}   // namespace f4m_142474c50

// @f4 0x142474f00
namespace f4m_142474f00 {
// The engine's allocation service.  src: reasoned name
extern "C" void* DAT_146577eb0;

// One node of the 0x40-byte object pool.  src: reasoned name
struct PoolNode {
    unsigned char data[0x40];
};

// One 0x1fc8-byte block holding 0x7f nodes and the link to the next block.
// src: reasoned name
struct PoolBlock {
    unsigned char nodes[0x1fc0];
    PoolBlock* next;  // 0x1fc0
};

// The pool: the block chain, the next free index, the recycled node list and
// the allocator slot.  src: reasoned name
struct Pool {
    PoolBlock* first;    // 0x00
    PoolBlock* last;     // 0x08
    uint32_t index;      // 0x10
    unsigned char pad14[4];
    PoolNode* freeList;  // 0x18
    void* allocatorSlot; // 0x20
};

// Allocates through the service's allocation slot.  src: reasoned name
typedef void* (*AllocateFn)(void* service, void* slot, uint32_t size, uint32_t* flags);

// Hands out one 0x40-byte node, growing the block chain when the pool is full.
// src: reasoned name
PoolNode* FUN_142474f00(Pool* self)
{
    if (self->freeList != NULL) {
        PoolNode* node = self->freeList;
        self->freeList = *(PoolNode**)node;
        return node;
    }

    if (self->index < 0x7f) {
        PoolNode* node = (PoolNode*)((char*)self->last + self->index * sizeof(PoolNode));
        ++self->index;
        return node;
    }

    uint32_t flags = 0x4b;
    void* service = DAT_146577eb0;
    PoolBlock* block = (PoolBlock*)((AllocateFn)(*(void***)service)[14])(
        service, self->allocatorSlot, 0x1fc8, &flags);
    block->next = NULL;

    if (self->last != NULL)
        self->last->next = block;
    else
        self->first = block;
    self->last = block;
    self->index = 1;
    return (PoolNode*)block;
}
}   // namespace f4m_142474f00

// @f4 0x142474fa0
namespace f4m_142474fa0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    Object5* m8; // +0x8
    unsigned int m10; // +0x10
    uint8_t pad14[0x4];
    Object2* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual Object4* vf14(void*, int, void*);
};

struct Object4
{
    uint8_t pad0[0x3398];
    void* m3398; // +0x3398
};

struct Object5
{
    uint8_t pad0[0x3398];
    void* m3398; // +0x3398
};

extern Object3* DAT_146577eb0;

void* FUN_142474fa0(Object* apArg1)
{
    int tmp;
    if (apArg1->m18 != 0)
    {
        void* value = apArg1->m18;
        apArg1->m18 = (Object2*)apArg1->m18->m0;
        return value;
    }
    if (apArg1->m10 < 0x7f)
    {
        void* value2 = (uint8_t*)apArg1->m8 + (((unsigned __int64)(unsigned int)apArg1->m10) * 0x68);
        apArg1->m10 = apArg1->m10 + 1;
        return value2;
    }
    void* value4 = apArg1->m20;
    tmp = 0x4b;
    Object4* result = (Object4*)(DAT_146577eb0->vf14(value4, 0x33a0, &tmp));
    result->m3398 = 0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->m3398 = result;
        apArg1->m8 = (Object5*)result;
        (&apArg1->m10)[0] = 1;
        return result;
    }
    apArg1->m0 = result;
    apArg1->m8 = (Object5*)result;
    apArg1->m10 = 1;
    return result;
}
}   // namespace f4m_142474fa0
