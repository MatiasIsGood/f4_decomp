// src/f4staging/f4blk_142340000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142340030
namespace f4m_142340030 {
// src: reasoned name. Adds a page to a fixed-size block pool: allocates a 0x7f0-byte page (2 KB aligned) from the
// pool's allocator, threads its 0xf9 eight-byte blocks into a free list, and links the page at the front of the
// pool's page list. Returns false when the allocation fails.

class PoolAllocator142340030
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void* Alloc(size_t size, size_t alignment, void* info);   // slot 9
};

struct PageLink142340030
{
    PageLink142340030* next;   // 00
    PageLink142340030* prev;   // 08
};

struct Pool142340030;

struct Page142340030
{
    PageLink142340030 link;        // 00
    uint32_t usedCount;            // 10
    void* freeList;                // 18
    Pool142340030* owner;          // 20
    void* blocks[0xf9];            // 28
};

struct Pool142340030
{
    bool AddPage();

    PoolAllocator142340030* allocator;   // 00
    char unk08[0x20 - 0x08];
    PageLink142340030 pages;             // 20
};

bool Pool142340030::AddPage()
{
    Page142340030* page = (Page142340030*)allocator->Alloc(0x7f0, 0x800, 0);
    if (!page)
        return false;
    page->owner = this;
    page->usedCount = 0;
    void* next = 0;
    void** slot = &page->blocks[0xf8];
    for (int i = 0; i < 0xf9; ++i) {
        *slot = next;
        next = slot;
        --slot;
    }
    PageLink142340030* head = &pages;
    page->freeList = next;
    PageLink142340030* first = head->next;
    page->link.prev = head;
    page->link.next = first;
    head->next->prev = &page->link;
    head->next = &page->link;
    return true;
}
}   // namespace f4m_142340030

// @f4 0x1423400b0
namespace f4m_1423400b0 {
struct SizeClassInfo {
    uint8_t size;
    uint8_t unk01[4];
};

extern SizeClassInfo DAT_143872fd4[];

struct PoolBlock {
    uint8_t* memory;
};

struct BlockList;
PoolBlock* FUN_14233f4a0(BlockList* list, void* unused);
void FUN_14233f950(PoolBlock* block);

struct BlockPool {
    PoolBlock* FUN_1423400b0(uint32_t flags);
    uint8_t* FUN_14233ff00(uint32_t size, PoolBlock* block);

    uint8_t unk00[0x30];
    BlockList* list;
};

// Allocates a block whose size follows the flags' size class.
PoolBlock* BlockPool::FUN_1423400b0(uint32_t flags) {
    uint32_t sizeClass = DAT_143872fd4[flags & 0xf].size;
    PoolBlock* block = FUN_14233f4a0(reinterpret_cast<BlockList*>(&list), 0);
    if (!block) {
        return 0;
    }
    uint32_t sizeIndex = (((flags & 0x10) | 0x20) >> 4) + sizeClass;
    uint8_t* memory = FUN_14233ff00(sizeIndex * 16, block);
    block->memory = memory;
    if (!memory) {
        FUN_14233f950(block);
        return 0;
    }
    memory[0xf] = static_cast<uint8_t>(flags);
    return block;
}
}   // namespace f4m_1423400b0

// @f4 0x142340140
namespace f4m_142340140 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_MatrixPool.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142340140
extern "C" void* memset(void* dst, int value, size_t count);

namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned long       UInt32;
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
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline void        SetMatrix(const Matrix2x4 &m);
     void     SetIdentity();
    inline const Matrix2x4&            operator =  (const Matrix2x4 &m)
	{
		SetMatrix(m);
		return *this;
	}
};
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
}
template<typename T>
void    Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
typedef Matrix2x4<float> Matrix2F;
}}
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
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class  DataHeader;
enum {
    Pool_DataUnitSize   = 16,
    Pool_DataUnitAlign  = 16,
    Pool_DataUnitMask   = Pool_DataUnitAlign - 1,
    Pool_UserDataUnits  = 4,
    Pool_UserDataSize   = Pool_DataUnitSize * Pool_UserDataUnits
};
class HMatrixConstants
{
public:
    enum ElementIndex
    {
        Element_Cxform      = 0,
        Element_T0          = 1,
        Element_T1          = 2,
        Element_UserData    = 3,
        Element_Matrix      = 4,
        Element_Last_Index  = Element_Matrix
    };
    enum FormatBits
    {
        Has_Cxform          = 1 << Element_Cxform,
        Has_T0              = 1 << Element_T0,
        Has_T1              = 1 << Element_T1,
        Has_UserData        = 1 << Element_UserData,
        Has_3D              = 1 << Element_Matrix,
        Has_2D              = 0,
        Has_T0_T1           = Has_T0 | Has_T1,
        Has_Cxform_T0       = Has_Cxform | Has_T0,
        Has_Cxform_T0_T1    = Has_Cxform | Has_T0 | Has_T1,
        Has_Cxform_3D       = Has_Cxform | Has_3D,
        Has_Cxform_T0_3D    = Has_Cxform | Has_T0 | Has_3D,
        Has_Cxform_T0_T1_3D = Has_Cxform | Has_T0 | Has_T1 | Has_3D,
    };
    enum {
        Has_TableSize = 1 << Element_Last_Index,
        Has_TableMask = Has_TableSize - 1
    };
    struct ElementsInfo
    {
        UByte Offsets[Element_Last_Index+1];
    };
    static ElementsInfo DAT_143872fd0[Has_TableSize];
};
struct EntryHandle
{
    typedef HMatrixConstants::ElementIndex ElementIndex;
    union {
        DataHeader*  pHeader;
        EntryHandle* pNext;
    };
    inline void*     GetUserDataPtr();
    inline Matrix2F* GetMatrixPtr();
    inline Cxform*   GetCxformPtr();
    inline Matrix2F* GetTextureMatrixPtr(ElementIndex e);
};
class DataHeader : public HMatrixConstants
{
public:
    EntryHandle* pHandle;
    UInt32       RefCount;
    SInt16       DataPageOffset;
    UByte        UnitSize;
    UByte        Format;
    UByte*       GetDataStart()
    { return ((UByte*)this + Pool_DataUnitSize); }
    void*       GetData(ElementIndex index)
    { return (GetDataStart() + GetElementInfo().Offsets[index] * Pool_DataUnitSize); }
    void*       GetUserDataPtr()    { return GetData(Element_UserData); }
    Matrix2F*   GetMatrixPtr()      { return (Matrix2F*)GetData(Element_Matrix); }
    Cxform*     GetCxformPtr()      { return (Cxform*)GetData(Element_Cxform); }
    Matrix2F*   GetTextureMatrixPtr(ElementIndex e) { return (Matrix2F*)GetData(e); }
    const ElementsInfo& GetElementInfo() const
    { return DAT_143872fd0[Format & Has_TableMask]; }
};
inline void*     EntryHandle::GetUserDataPtr()      { return pHeader->GetUserDataPtr(); }
inline Matrix2F* EntryHandle::GetMatrixPtr()        { return pHeader->GetMatrixPtr(); }
inline Cxform*   EntryHandle::GetCxformPtr()        { return pHeader->GetCxformPtr(); }
inline Matrix2F* EntryHandle::GetTextureMatrixPtr(ElementIndex e)
{ return pHeader->GetTextureMatrixPtr(e); }
class HMatrix : public HMatrixConstants
{
    friend class  MatrixPool;
    static EntryHandle FUN_143873020;
};
class MatrixPool : public RefCountBase<MatrixPool, StatRender_MatrixPool_Mem>,
                   public HMatrixConstants
{
private:
    EntryHandle* createMatrixHelper(const Matrix2F& m, const Cxform& cx,
                                    unsigned formatBits);
    EntryHandle* allocMatrixData(unsigned formatBits);
};
}}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
EntryHandle* MatrixPool::createMatrixHelper(const Matrix2F& m, const Cxform& cx,
                                            unsigned formatBits)
{
    EntryHandle* h = allocMatrixData(formatBits);
    if (h)
    {
        *h->GetMatrixPtr() = m;
        if (formatBits & Has_Cxform)
            *h->GetCxformPtr() = cx;
        if (formatBits & Has_T0)
            h->GetTextureMatrixPtr(Element_T0)->SetIdentity();
        if (formatBits & Has_T1)
            h->GetTextureMatrixPtr(Element_T1)->SetIdentity();
        if (formatBits & Has_UserData)
            memset(h->GetUserDataPtr(), 0, Pool_UserDataSize);
    }
    else
    {
        h = &HMatrix::FUN_143873020;
    }
    return h;
}
}}}
}   // namespace f4m_142340140

// @f4 0x142340300
namespace f4m_142340300 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_MatrixPool.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142340300
extern "C" void* memcpy(void* dst, const void* src, size_t count);
extern "C" void* memset(void* dst, int value, size_t count);

namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned long       UInt32;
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
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
     void     SetIdentity();
};
template<typename T>
void    Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
typedef Matrix2x4<float> Matrix2F;
}}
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
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    public:
        void Set(const T *pVals, int count) { ((void)0); memcpy(M, pVals, count*sizeof(T));   }
        void Set(const Matrix3x4 &mat)      { Set(&mat.M[0][0], 12); }
        inline const Matrix3x4&            operator =  (const Matrix3x4 &m)
        {
            Set(m);
            return *this;
        }
    };
    typedef Matrix3x4<float> Matrix3F;
    template<>
    class Matrix3x4Data<float>
    {
    public:
        static const unsigned Rows = 3;
        __declspec(align(16)) float M[Rows][4];
    };
}}
namespace Scaleform { namespace Render {
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class  DataHeader;
enum {
    Pool_DataUnitSize   = 16,
    Pool_DataUnitAlign  = 16,
    Pool_DataUnitMask   = Pool_DataUnitAlign - 1,
    Pool_UserDataUnits  = 4,
    Pool_UserDataSize   = Pool_DataUnitSize * Pool_UserDataUnits
};
class HMatrixConstants
{
public:
    enum ElementIndex
    {
        Element_Cxform      = 0,
        Element_T0          = 1,
        Element_T1          = 2,
        Element_UserData    = 3,
        Element_Matrix      = 4,
        Element_Last_Index  = Element_Matrix
    };
    enum FormatBits
    {
        Has_Cxform          = 1 << Element_Cxform,
        Has_T0              = 1 << Element_T0,
        Has_T1              = 1 << Element_T1,
        Has_UserData        = 1 << Element_UserData,
        Has_3D              = 1 << Element_Matrix,
        Has_2D              = 0,
        Has_T0_T1           = Has_T0 | Has_T1,
        Has_Cxform_T0       = Has_Cxform | Has_T0,
        Has_Cxform_T0_T1    = Has_Cxform | Has_T0 | Has_T1,
        Has_Cxform_3D       = Has_Cxform | Has_3D,
        Has_Cxform_T0_3D    = Has_Cxform | Has_T0 | Has_3D,
        Has_Cxform_T0_T1_3D = Has_Cxform | Has_T0 | Has_T1 | Has_3D,
    };
    enum {
        Has_TableSize = 1 << Element_Last_Index,
        Has_TableMask = Has_TableSize - 1
    };
    struct ElementsInfo
    {
        UByte Offsets[Element_Last_Index+1];
    };
    static ElementsInfo DAT_143872fd0[Has_TableSize];
};
struct EntryHandle
{
    typedef HMatrixConstants::ElementIndex ElementIndex;
    union {
        DataHeader*  pHeader;
        EntryHandle* pNext;
    };
    inline void*     GetUserDataPtr();
    inline Matrix3F* GetMatrix3DPtr();
    inline Cxform*   GetCxformPtr();
    inline Matrix2F* GetTextureMatrixPtr(ElementIndex e);
};
class DataHeader : public HMatrixConstants
{
public:
    EntryHandle* pHandle;
    UInt32       RefCount;
    SInt16       DataPageOffset;
    UByte        UnitSize;
    UByte        Format;
    UByte*       GetDataStart()
    { return ((UByte*)this + Pool_DataUnitSize); }
    void*       GetData(ElementIndex index)
    { return (GetDataStart() + GetElementInfo().Offsets[index] * Pool_DataUnitSize); }
    void*       GetUserDataPtr()    { return GetData(Element_UserData); }
    Matrix3F*   GetMatrix3DPtr()    { return (Matrix3F*)GetData(Element_Matrix); }
    Cxform*     GetCxformPtr()      { return (Cxform*)GetData(Element_Cxform); }
    Matrix2F*   GetTextureMatrixPtr(ElementIndex e) { return (Matrix2F*)GetData(e); }
    const ElementsInfo& GetElementInfo() const
    { return DAT_143872fd0[Format & Has_TableMask]; }
};
inline void*     EntryHandle::GetUserDataPtr()      { return pHeader->GetUserDataPtr(); }
inline Matrix3F* EntryHandle::GetMatrix3DPtr()      { return pHeader->GetMatrix3DPtr(); }
inline Cxform*   EntryHandle::GetCxformPtr()        { return pHeader->GetCxformPtr(); }
inline Matrix2F* EntryHandle::GetTextureMatrixPtr(ElementIndex e)
{ return pHeader->GetTextureMatrixPtr(e); }
class HMatrix : public HMatrixConstants
{
    friend class  MatrixPool;
    static EntryHandle FUN_143873020;
};
class MatrixPool : public RefCountBase<MatrixPool, StatRender_MatrixPool_Mem>,
                   public HMatrixConstants
{
private:
    EntryHandle* createMatrixHelper(const Matrix3F& m, const Cxform& cx,
                                    unsigned formatBits);
    EntryHandle* allocMatrixData(unsigned formatBits);
};
}}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
EntryHandle* MatrixPool::createMatrixHelper(const Matrix3F& m, const Cxform& cx,
                                            unsigned formatBits)
{
    EntryHandle* h = allocMatrixData(formatBits);
    if (h)
    {
        *h->GetMatrix3DPtr() = m;
        if (formatBits & Has_Cxform)
            *h->GetCxformPtr() = cx;
        if (formatBits & Has_T0)
            h->GetTextureMatrixPtr(Element_T0)->SetIdentity();
        if (formatBits & Has_T1)
            h->GetTextureMatrixPtr(Element_T1)->SetIdentity();
        if (formatBits & Has_UserData)
            memset(h->GetUserDataPtr(), 0, Pool_UserDataSize);
    }
    else
    {
        h = &HMatrix::FUN_143873020;
    }
    return h;
}
}}}
}   // namespace f4m_142340300

// @f4 0x1423404e0
namespace f4m_1423404e0 {
namespace Scaleform {
namespace Render {
namespace MatrixPoolImpl {

struct DataPage
{
    DataPage* pPrev;            // 0x00
    DataPage* pNext;            // 0x08
    char pad10[8];
    uint16_t FreeSpace;         // 0x18
};

struct DataPageList
{
    DataPage* GetFirst() const { return Root.pNext; }
    DataPage* GetLast() const { return Root.pPrev; }
    bool IsEmpty() const { return Root.pNext == (DataPage*)&Root; }

    struct { DataPage* pPrev; DataPage* pNext; } Root;
};

class MatrixPool
{
public:
    enum SqueezeType { Squeeze_Dummy };

    bool ensureAllocSpace(unsigned __int64 size);

private:
    bool allocDataPage();
    bool squeezeMemoryRange(DataPage* apFrom, DataPage* apTo, SqueezeType aeType);

    char pad00[0x18];
    unsigned __int64 AllocatedSpace;        // 0x18
    unsigned __int64 DataPageCount;         // 0x20
    unsigned __int64 FreedSpace;            // 0x28
    char pad30[0x30];
    DataPageList DataPages;                 // 0x60
    DataPage* pAllocPage;                   // 0x70
    DataPage* pSqueezePage;                 // 0x78
    DataPage* pLastFreedPage;               // 0x80
};

// src: PC_PDB_2019 0x1423404e0
bool MatrixPool::ensureAllocSpace(unsigned __int64 size)
{
    DataPage* pLast = DataPages.GetLast();
    if (pAllocPage != pLast && !DataPages.IsEmpty()) {
        pAllocPage = pLast;
        if (pAllocPage->FreeSpace >= size)
            return true;
    }
    if (FreedSpace >= AllocatedSpace * 3 / 32) {
        if (!pSqueezePage || !squeezeMemoryRange(pSqueezePage, DataPages.GetFirst()->pPrev, Squeeze_Dummy))
            squeezeMemoryRange(DataPages.GetFirst(), DataPages.GetFirst()->pPrev, Squeeze_Dummy);
    }
    if (pAllocPage && pAllocPage->FreeSpace >= size)
        return true;
    return allocDataPage();
}

}
}
}
}   // namespace f4m_1423404e0

// @f4 0x142340590
namespace f4m_142340590 {
class DispatchInterface142340590_56 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t) = 0;
};

extern uint64_t DAT_146577eb0;

uint64_t FUN_142340590(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(value4) = value5;
    *reinterpret_cast<uint64_t*>(arg2) = 0xffffffffffffffffULL;
    *reinterpret_cast<uint64_t*>(arg2 + 0x8) = 0xffffffffffffffffULL;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x80);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x18) + 0xfffffffffffff020ULL);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x20) - 1);
    if (!(value9 == 0)) {
        const uint64_t value12 = DAT_146577eb0;
        const uint64_t value13 = *reinterpret_cast<const uint64_t*>(value12);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface142340590_56*>(value12)->Invoke(value9, value4);
        *reinterpret_cast<uint64_t*>(arg1 + 0x80) = arg2;
        return callResult1;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = arg2;
    return value5;
}
}   // namespace f4m_142340590

// @f4 0x142340660
namespace f4m_142340660 {
// src: PC_PDB_2019 0x142340660 (function name)
// src: PDB 1.10.155 (class, member, method, enum and parameter names, layouts)
namespace Scaleform
{
namespace Render
{

template<typename T> class Matrix2x4Data;
template<typename T> class Matrix3x4Data;

// the float matrices keep their rows 16-byte aligned, as the library declares them
template<> class Matrix2x4Data<float>
{
public:
    __declspec(align(16)) float M[2][4];
};

template<> class Matrix3x4Data<float>
{
public:
    __declspec(align(16)) float M[3][4];
};

// src: PDB 1.10.155 (base, SetMatrix, assignment, Identity)
template<typename T> class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    void SetMatrix(const Matrix2x4& other)
    {
        this->M[0][0] = other.M[0][0];
        this->M[0][1] = other.M[0][1];
        this->M[0][2] = other.M[0][2];
        this->M[0][3] = other.M[0][3];
        this->M[1][0] = other.M[1][0];
        this->M[1][1] = other.M[1][1];
        this->M[1][2] = other.M[1][2];
        this->M[1][3] = other.M[1][3];
    }

    const Matrix2x4& operator=(const Matrix2x4& other)
    {
        SetMatrix(other);
        return *this;
    }
};

// src: PDB 1.10.155 (base, the constructor from a 2D matrix, Set, assignment)
template<typename T> class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    // a 2D matrix as a 3D one: its two rows, then the unit z row
    Matrix3x4(const Matrix2x4<T>& other)
    {
        this->M[0][0] = other.M[0][0];
        this->M[0][1] = other.M[0][1];
        this->M[0][2] = other.M[0][2];
        this->M[0][3] = other.M[0][3];

        this->M[1][0] = other.M[1][0];
        this->M[1][1] = other.M[1][1];
        this->M[1][2] = other.M[1][2];
        this->M[1][3] = other.M[1][3];

        this->M[2][0] = 0;
        this->M[2][1] = 0;
        this->M[2][2] = 1.0f;
        this->M[2][3] = 0;
    }

    void Set(const T* values, int count) { memcpy(this->M, values, count * sizeof(T)); }
    void Set(const Matrix3x4& other) { Set(&other.M[0][0], 12); }

    const Matrix3x4& operator=(const Matrix3x4& other)
    {
        Set(other);
        return *this;
    }
};

// src: PDB 1.10.155 (members, Identity); rows 16-byte aligned, as the library declares them
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};

// Cxform::Identity (src: PDB 1.10.155), a static member the shared map does not name
extern Cxform DAT_14386c780;
// Matrix2x4<float>::Identity (src: PDB 1.10.155), a static member the shared map does not name
extern Matrix2x4<float> DAT_1436d4300;

namespace MatrixPoolImpl
{

struct EntryHandle;
class DataHeader;

// the pool's data unit and the user data's size, in bytes
enum
{
    DataUnitBytes = 16,
    UserDataBytes = 64
};

// src: PDB 1.10.155 (ElementIndex, FormatBits, ElementsInfo, GetFormatDataSize)
class HMatrixConstants
{
public:
    enum ElementIndex
    {
        Element_Cxform = 0,
        Element_T0 = 1,
        Element_T1 = 2,
        Element_UserData = 3,
        Element_Matrix = 4,
        Element_Last_Index = 4
    };

    // one bit per element; a 2D matrix has no bit
    enum FormatBits
    {
        Has_Cxform = 1,
        Has_T0 = 2,
        Has_T1 = 4,
        Has_UserData = 8,
        Has_3D = 0x10
    };

    // the element offsets, in data units, of one format; the last is the matrix's
    struct ElementsInfo
    {
        unsigned char Offsets[Element_Last_Index + 1];
    };

    static unsigned GetFormatDataSize(unsigned formatBits);
};

// HMatrixConstants::MatrixElementSizeTable (src: PDB 1.10.155), indexed by the low four format bits; the shared map
// does not name it
extern HMatrixConstants::ElementsInfo DAT_143872fd0[16];

// the data's size: the units before the matrix, then two rows for a 2D matrix or three for a 3D one
inline unsigned HMatrixConstants::GetFormatDataSize(unsigned formatBits)
{
    unsigned frontUnits = DAT_143872fd0[formatBits & 15].Offsets[Element_Last_Index];
    return (frontUnits + ((formatBits & Has_3D) ? 3 : 2)) * DataUnitBytes;
}

// src: PDB 1.10.155 (member)
struct EntryHandle
{
    DataHeader* pHeader;
};

// HMatrix::NullHandle (src: PDB 1.10.155), a static member the shared map does not name
extern EntryHandle DAT_143873020;

// src: PDB 1.10.155 (members); a private stand-in
struct DataPage
{
    uint8_t unknown000[0x1a];
    unsigned short FreeMiddle;
};

// src: PDB 1.10.155 (base, members, the data accessors, GetElementInfo, GetDataPage)
class DataHeader : public HMatrixConstants
{
public:
    EntryHandle* pHandle;
    unsigned long RefCount;
    short DataPageOffset;
    unsigned char UnitSize;
    unsigned char Format;

    // the elements follow the header's own unit
    unsigned char* GetDataStart() { return (unsigned char*)this + DataUnitBytes; }
    void* GetData(ElementIndex index) { return GetDataStart() + GetElementInfo().Offsets[index] * DataUnitBytes; }

    void* GetUserDataPtr() { return GetData(Element_UserData); }
    Matrix2x4<float>* GetMatrixPtr() { return (Matrix2x4<float>*)GetData(Element_Matrix); }
    Matrix3x4<float>* GetMatrix3DPtr() { return (Matrix3x4<float>*)GetData(Element_Matrix); }
    Cxform* GetCxformPtr() { return (Cxform*)GetData(Element_Cxform); }
    Matrix2x4<float>* GetTextureMatrixPtr(ElementIndex index) { return (Matrix2x4<float>*)GetData(index); }

    const ElementsInfo& GetElementInfo() const { return DAT_143872fd0[Format & 15]; }

    // the page sits at a signed byte offset from its header
    DataPage* GetDataPage() { return (DataPage*)((unsigned char*)this + DataPageOffset); }
};

// src: PDB 1.10.155 (members, allocData, reallocMatrixData); a private stand-in
class MatrixPool : public HMatrixConstants
{
private:
    uint8_t unknown000[0x28];
    size_t FreedSpace;

    DataHeader* allocData(size_t size, EntryHandle* handle);
    bool reallocMatrixData(EntryHandle* handle, unsigned formatBits);
};

// Moves the handle's matrix data to a block of the new format: the elements both formats have are copied, a 2D
// matrix becomes 3D with the unit z row, elements only the new format has start as identities (user data as zeros),
// and the old block is marked free.
bool MatrixPool::reallocMatrixData(EntryHandle* handle, unsigned formatBits)
{
    size_t dataSize = GetFormatDataSize(formatBits);
    DataHeader* newHeader = allocData(dataSize, handle);
    if (!newHeader)
        return false;

    // the old header is read only now, as allocating can move the data
    DataHeader* oldHeader = handle->pHeader;
    newHeader->Format = (unsigned char)formatBits;
    newHeader->RefCount = oldHeader->RefCount;

    unsigned char previousFormat = oldHeader->Format;
    if (formatBits & Has_3D)
    {
        if (oldHeader->Format & Has_3D)
        {
            const Matrix3x4<float>* oldMatrix = oldHeader->GetMatrix3DPtr();
            *newHeader->GetMatrix3DPtr() = *oldMatrix;
        }
        else
        {
            const Matrix2x4<float>* oldMatrix = oldHeader->GetMatrixPtr();
            *newHeader->GetMatrix3DPtr() = *oldMatrix;
        }
    }
    else
    {
        const Matrix2x4<float>* oldMatrix = oldHeader->GetMatrixPtr();
        *newHeader->GetMatrixPtr() = *oldMatrix;
    }

    if (formatBits & Has_Cxform)
    {
        const Cxform* oldCxform = (previousFormat & Has_Cxform) ? oldHeader->GetCxformPtr() : &DAT_14386c780;
        *newHeader->GetCxformPtr() = *oldCxform;
    }
    if (formatBits & Has_T0)
    {
        const Matrix2x4<float>* oldTexture =
            (previousFormat & Has_T0) ? oldHeader->GetTextureMatrixPtr(Element_T0) : &DAT_1436d4300;
        *newHeader->GetTextureMatrixPtr(Element_T0) = *oldTexture;
    }
    if (formatBits & Has_T1)
    {
        const Matrix2x4<float>* oldTexture =
            (previousFormat & Has_T1) ? oldHeader->GetTextureMatrixPtr(Element_T1) : &DAT_1436d4300;
        *newHeader->GetTextureMatrixPtr(Element_T1) = *oldTexture;
    }
    if (formatBits & Has_UserData)
    {
        void* userData = newHeader->GetUserDataPtr();
        if (previousFormat & Has_UserData)
            memcpy(userData, oldHeader->GetUserDataPtr(), UserDataBytes);
        else
            memset(userData, 0, UserDataBytes);
    }

    // the old block is free from now on (the null handle's shared block never is)
    if (oldHeader->pHandle != &DAT_143873020)
    {
        unsigned short freedBytes = (unsigned short)(oldHeader->UnitSize * DataUnitBytes);

        oldHeader->pHandle = 0;
        oldHeader->RefCount = 0;
        unsigned short& pageFreeMiddle = oldHeader->GetDataPage()->FreeMiddle;
        pageFreeMiddle = pageFreeMiddle + freedBytes;
        FreedSpace += freedBytes;
    }

    handle->pHeader = newHeader;
    return true;
}

} // namespace MatrixPoolImpl
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142340660

// @f4 0x142340b60
namespace f4m_142340b60 {
// src: PC_PDB_2019 0x142340b60
// Scaleform::Render::MatrixPoolImpl::MatrixPool::squeezeMemoryRange,
// from Scaleform/Render/Render_MatrixPool.cpp.

namespace Scaleform {

// The game links its own memmove; declare it unadorned so the call is direct.
namespace MemoryOps {
extern "C" void* __cdecl memmove(void* dest, const void* source, size_t count);
}

typedef size_t UPInt;
typedef ptrdiff_t SPInt;
typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef short SInt16;
typedef unsigned int UInt32;

// The global heap's virtual Free is at vtable slot 12; its pointer is the
// process-wide Memory::pGlobalHeap.
class MemoryHeap
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Free(void* p);
    virtual ~MemoryHeap();
};

extern MemoryHeap* DAT_146577eb0;

// Ref-counted base: vfptr, reference count and padding.
template<class C, int Stat>
class RefCountBase
{
protected:
    volatile int RefCount;

public:
    virtual ~RefCountBase();
};

namespace Render {
namespace MatrixPoolImpl {

enum {
    Pool_DataUnitSize  = 16,
    Pool_DataUnitAlign = 16,
    Pool_DataUnitMask  = Pool_DataUnitAlign - 1,

    Pool_DataPageSize  = 4096,
    Pool_DataPageAlign = Pool_DataUnitAlign
};

// Base for classes that expose the matrix element layout constants.
class HMatrixConstants
{
};

template<class T>
struct ListNode
{
    T* pPrev;
    T* pNext;

    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = (T*)~(UPInt)0;
        pNext = (T*)~(UPInt)0;
    }
};

template<class T, class B = T>
class List
{
public:
    List()
    {
        Root.pNext = Root.pPrev = (T*)&Root;
    }

    bool IsNull(const T* p) const
    {
        return p == (const T*)(const B*)&Root;
    }

private:
    ListNode<B> Root;
};

class MatrixPool;
class DataHeader;

struct EntryHandle
{
    DataHeader* pHeader;
};

class DataHeader
{
public:
    EntryHandle* pHandle;
    UInt32       RefCount;
    SInt16       DataPageOffset;
    UByte        UnitSize;
    UByte        Format;

    DataHeader* GetNextHeader(unsigned unitSize)
    {
        return (DataHeader*)((UByte*)this + Pool_DataUnitSize * unitSize);
    }
};

struct DataPage : ListNode<DataPage>
{
    MatrixPool* pPool;
    UInt16      FreeTail;
    UInt16      FreeMiddle;

    static UPInt GetDataSize()
    {
        return Pool_DataPageSize - sizeof(DataPage);
    }

    UByte* GetData()
    {
        return (UByte*)(this + 1);
    }

    DataHeader* GetFirstHeader()
    {
        return (DataHeader*)GetData();
    }

    DataHeader* GetHeaderTailEnd()
    {
        return (DataHeader*)(GetData() + GetDataSize() - FreeTail);
    }

    DataHeader* GetHeaderBufferEnd()
    {
        return (DataHeader*)(GetData() + GetDataSize());
    }

    void CopyData(DataHeader* dest, DataHeader* source)
    {
        if (dest != source)
        {
            MemoryOps::memmove(dest, source, source->UnitSize * Pool_DataUnitSize);
            dest->DataPageOffset = (SInt16)((UByte*)this - (UByte*)dest);
            dest->pHandle->pHeader = dest;
        }
    }
};

struct HandlePageBase;
struct HandlePage;

class EntryHandleTable
{
    MemoryHeap* pHeap;
    MatrixPool* pPool;
    List<HandlePage, HandlePageBase> FullPages;
    List<HandlePage, HandlePageBase> PartiallyFreePages;
};

class MatrixPool : public RefCountBase<MatrixPool, 73>, public HMatrixConstants
{
public:
    enum SqueezeType
    {
        Squeeze_Incremental,
        Squeeze_Full,
        Squeeze_Force
    };

private:
    bool squeezeMemoryRange(DataPage* squeezeStart, DataPage* squeezeEnd,
                            SqueezeType type);

    void freeDataPage(DataPage* page)
    {
        page->RemoveNode();
        AllocatedSpace -= DataPage::GetDataSize();
        DataPageCount--;
        if (pLastFreedPage)
            DAT_146577eb0->Free(pLastFreedPage);
        pLastFreedPage = page;
    }

    MemoryHeap*              pHeap;
    UPInt                    AllocatedSpace;
    UPInt                    DataPageCount;
    UPInt                    FreedSpace;
    EntryHandleTable         HandleTable;
    List<DataPage, DataPage> DataPages;
    DataPage*                pAllocPage;
    DataPage*                pSqueezePage;
    DataPage*                pLastFreedPage;
};

bool MatrixPool::squeezeMemoryRange(DataPage* squeezeStart, DataPage* squeezeEnd,
                                    MatrixPool::SqueezeType type)
{
    bool freedData = false;

    enum {
        // 5% squeeze
        SquezePageThreshold        = (Pool_DataPageSize - sizeof(DataPage)) / 20,
        FreeTailTerminateThreshold = (Pool_DataPageSize - sizeof(DataPage)) / 4
    };

    // These will be re-assigned later on.
    pAllocPage   = 0;
    pSqueezePage = 0;

    // Destination is initialized on-demand in the loop.
    DataPage*   sourcePage = squeezeStart;
    DataPage*   destPage = 0;
    DataHeader *destHeader = 0, *destBufferEnd = 0;

    while(sourcePage != squeezeEnd)
    {
        // Only include pages that needs squeezing.
        if ((sourcePage->FreeMiddle + sourcePage->FreeTail) <= SquezePageThreshold)
        {
            sourcePage = sourcePage->pNext;
            continue;
        }

        // Copy to destination page, advancing the later as needed.
        // We stop processing page once we hit sourceEnd.
        DataHeader* sourceHeader = sourcePage->GetFirstHeader();
        DataHeader* sourceEnd    = sourcePage->GetHeaderTailEnd();
        UInt16      middleFreed = sourcePage->FreeMiddle;

        if (!destPage)
        {
            destPage = sourcePage;
            destHeader = destPage->GetFirstHeader();
            destBufferEnd = destPage->GetHeaderBufferEnd();

            if (sourcePage->FreeMiddle == 0)
            {
                sourceHeader = sourceEnd;
                destHeader = sourceEnd;
            }
        }

        // Store advanceUnitSize since it can be overwritten by data move.
        unsigned advanceUnitSize = 0;
        for(; sourceHeader != sourceEnd;
              sourceHeader = sourceHeader->GetNextHeader(advanceUnitSize))
        {
            advanceUnitSize = sourceHeader->UnitSize;
            if (!sourceHeader->RefCount) // Skip empty space.
                continue;

            // Ensure that there should be enough space in destination.
            // If destPage isn't initialized, then it will begin at the same page.
            if ((destHeader->GetNextHeader(advanceUnitSize)) > destBufferEnd)
            {
                // This destination page is done; record FreeTail.
                destPage->FreeTail = (UInt16)((UByte*)destBufferEnd - (UByte*)destHeader);

                // Since source would've skipped any non-eligible pages in
                // between and freed empty ones, move directly to source.
                destPage = sourcePage;
                destHeader = destPage->GetFirstHeader();
                destBufferEnd = destPage->GetHeaderBufferEnd();
            }

            // Copy to destination & advance pointers.
            destPage->CopyData(destHeader, sourceHeader);
            destHeader = destHeader->GetNextHeader(advanceUnitSize);
        }

        // Squeeze of a source page eliminates its middle space.
        FreedSpace -= sourcePage->FreeMiddle;
        sourcePage->FreeMiddle = 0;

        // We are done with source page; it may be empty or not.
        if ((destPage != sourcePage) ||
            (destHeader == destPage->GetFirstHeader()))
        {
            if (destPage == sourcePage)
                destPage = 0;
            // Page is fully empty as all data fit into earlier page.
            DataPage *oldPage = sourcePage;
            sourcePage = sourcePage->pNext;
            freeDataPage(oldPage);

            freedData = true;
            // If page freed, ok to terminate.
            if (type == Squeeze_Incremental)
                break;
            continue;
        }

        SPInt freeSpaceInPage = (UByte*)destBufferEnd - (UByte*)destHeader;
        if (middleFreed && (freeSpaceInPage >= FreeTailTerminateThreshold))
        {
            freedData = true;
            if (type == Squeeze_Incremental)
                break;
        }

        sourcePage = sourcePage->pNext;
    }

    // If we were writing into destination page, update it now that we are done.
    if (destPage)
    {
        SPInt freeSpaceInPage = (UByte*)destBufferEnd - (UByte*)destHeader;
        destPage->FreeTail = (UInt16)freeSpaceInPage;

        // This can now be an allocation page.
        pAllocPage   = destPage;
        pSqueezePage = destPage;
    }
    else
    {
        pAllocPage = 0;
        if (!DataPages.IsNull(sourcePage))
            pSqueezePage = sourcePage;
    }

    return freedData;
}

}} // MatrixPoolImpl
}  // Render
}   // namespace f4m_142340b60

// @f4 0x142340de0
namespace f4m_142340de0 {
struct Entry24_142340de0 { int value; char pad[20]; };
extern Entry24_142340de0 DAT_142eeb8a4[][4];
extern void* DAT_146591b68[];
int FUN_1423410b0(void* self);
void* LookupTablePointer_142340de0(void* self, int i) { int k = FUN_1423410b0(self); return DAT_146591b68[DAT_142eeb8a4[k][i].value]; }
}   // namespace f4m_142340de0

// @f4 0x142340e20
namespace f4m_142340e20 {
struct Entry24_142340e20 { int value; char pad[20]; };
extern Entry24_142340e20 DAT_142eeb8a0[][4];
extern void* DAT_146591b60[];
int FUN_1423410b0(void* self);
void* LookupTablePointer_142340e20(void* self, int i) { int k = FUN_1423410b0(self); return DAT_146591b60[DAT_142eeb8a0[k][i].value]; }
}   // namespace f4m_142340e20

// @f4 0x142340e60
namespace f4m_142340e60 {
struct Entry24_142340e60 { int value; char pad[20]; };
extern Entry24_142340e60 DAT_142eeb894[][4];
extern void* DAT_143873060[];
int FUN_1423410b0(void* self);
void* LookupTablePointer_142340e60(void* self, int i) { int k = FUN_1423410b0(self); return DAT_143873060[DAT_142eeb894[k][i].value]; }
}   // namespace f4m_142340e60

// @f4 0x142340ea0
namespace f4m_142340ea0 {
struct Entry24_142340ea0 { int value; char pad[20]; };
extern Entry24_142340ea0 DAT_142eeb898[][4];
extern void* DAT_146591b50[];
int FUN_1423410b0(void* self);
void* LookupTablePointer_142340ea0(void* self, int i) { int k = FUN_1423410b0(self); return DAT_146591b50[DAT_142eeb898[k][i].value]; }
}   // namespace f4m_142340ea0

// @f4 0x142340ee0
namespace f4m_142340ee0 {
struct Entry24_142340ee0 { int value; char pad[20]; };
extern Entry24_142340ee0 DAT_142eeb89c[][4];
extern void* DAT_146591b58[];
int FUN_1423410b0(void* self);
void* LookupTablePointer_142340ee0(void* self, int i) { int k = FUN_1423410b0(self); return DAT_146591b58[DAT_142eeb89c[k][i].value]; }
}   // namespace f4m_142340ee0

// @f4 0x142340f20
namespace f4m_142340f20 {
struct Entry24_142340f20 { int value; char pad[20]; };
extern Entry24_142340f20 DAT_142eeb890[][4];
extern void* DAT_143877ee0[];
int FUN_1423410b0(void* self);
void* LookupTablePointer_142340f20(void* self, int i) { int k = FUN_1423410b0(self); return DAT_143877ee0[DAT_142eeb890[k][i].value]; }
}   // namespace f4m_142340f20

// @f4 0x142340fc0
namespace f4m_142340fc0 {
struct Entry24_142340fc0 { int value; char pad[20]; };
extern Entry24_142340fc0 DAT_142eeb8a4[][4];
int FUN_1423410b0(void* self);
int LookupTableValue_142340fc0(void* self, int i) { int k = FUN_1423410b0(self); return DAT_142eeb8a4[k][i].value; }
}   // namespace f4m_142340fc0

// @f4 0x142340ff0
namespace f4m_142340ff0 {
struct Entry24_142340ff0 { int value; char pad[20]; };
extern Entry24_142340ff0 DAT_142eeb8a0[][4];
int FUN_1423410b0(void* self);
int LookupTableValue_142340ff0(void* self, int i) { int k = FUN_1423410b0(self); return DAT_142eeb8a0[k][i].value; }
}   // namespace f4m_142340ff0
