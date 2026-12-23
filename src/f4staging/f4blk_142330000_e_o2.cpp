// src/f4staging/f4blk_142330000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <string.h>

// @f4 0x14233e060
namespace f4m_14233e060 {
// src: Scaleform GFx 4.3.28, Render_BufferGeneric.cpp RenderBufferManager::evictUntilAvailable / evict / RenderTarget::onEvict (inlined); volatile RefCount as RefCountImplCore
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).

// src: PC_PDB_2019 0x14233e060
namespace Scaleform {

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
};

namespace Render {

class DepthStencilSurface
{
public:
    virtual ~DepthStencilSurface();
};

template<class C> class Ptr
{
public:
    C* pObject;
    Ptr& operator=(C* p)
    {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
};
class RenderBuffer
{
public:
    virtual ~RenderBuffer();
    volatile int RefCount;              // +0x08
    char pad0c[4];
    int Type;                           // +0x10
    char pad14[0xc];
    DepthStencilSurface* pDepthStencil; // +0x20
    char pad28[0x40];
    Ptr<RefCountVImpl> pRenderTarget;       // +0x68
    int Status;                         // +0x70
    void ReleaseTemporary()
    {
        pRenderTarget = 0;
        if (pDepthStencil)
        {
            delete pDepthStencil;
            pDepthStencil = 0;
        }
        Status = 3;
        if (RefCount == 0)
            delete this;
    }
};

namespace RBGenericImpl {

enum RBCacheListType { RBCL_A, RBCL_B };

struct CacheData
{
    CacheData* pPrev;          // +0x00
    CacheData* pNext;          // +0x08
    RenderBuffer* pBuffer;     // +0x10
    unsigned int Flags;        // +0x18
    unsigned int pad1c;
    unsigned __int64 Size;     // +0x20
    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = (CacheData*)~(unsigned __int64)0;
        pNext = (CacheData*)~(unsigned __int64)0;
    }
};

struct CacheList
{
    CacheData* pFirst;
    CacheData* pLast;
    CacheData* GetFirst() const { return pFirst; }
    bool IsNull(const CacheData* p) const { return p == (const CacheData*)this; }
};

class RenderBufferManager
{
public:
    bool evictUntilAvailable(RBCacheListType ltype, unsigned __int64 size);
    char pad00[0x20];
    unsigned __int64 MemLimit;     // +0x20
    char pad28[8];
    unsigned __int64 TotalSize;    // +0x30
    char pad38[0x10];
    CacheList CacheLists[4];       // +0x48
};

bool RenderBufferManager::evictUntilAvailable(RBCacheListType ltype, unsigned __int64 size)
{
    while (TotalSize + size > MemLimit)
    {
        CacheData* p = CacheLists[ltype].GetFirst();
        if (CacheLists[ltype].IsNull(p))
            break;
        p->RemoveNode();
        p->Flags = 0;
        TotalSize -= p->Size;
        p->Size = 0;
        RenderBuffer* pBuffer = p->pBuffer;
        if (pBuffer->Type == 3)
            pBuffer->ReleaseTemporary();
        else if (pBuffer->Type == 5)
            delete p->pBuffer;
    }
    return TotalSize + size <= MemLimit;
}

} } }
}   // namespace f4m_14233e060

// @f4 0x14233e180
namespace f4m_14233e180 {
// src: PC_PDB_2019 0x14233e180
// Finds a cached render buffer that fits the requested size and format in
// one of the manager's cache lists.

namespace Scaleform
{
namespace Render
{
    enum RenderBufferType
    {
        RenderBufferType_Texture = 0,
        RenderBufferType_RenderTarget = 1,
        RenderBufferType_DepthStencil = 5
    };

    enum ImageFormat
    {
        ImageFormat_None = 0
    };

    template <typename T>
    class Size
    {
    public:
        T Width;
        T Height;
    };

    class RenderBuffer
    {
    public:
        char m_pad0[0x10];
        int BufferType;
    private:
        char m_pad1[0x14];
    public:
        unsigned int Width;
        unsigned int Height;
    };

namespace RBGenericImpl
{
    enum RBCacheListType
    {
        RBCacheListType_Texture = 0
    };

    template <typename T>
    class ListNode
    {
    public:
        T* pNext;
        T* pPrev;
    };

    class CacheData;

    class CacheData : public ListNode<CacheData>
    {
    public:
        RenderBuffer* pBuffer;
        int ListType;
        int Format;
    private:
        char m_pad[8];
    };

    template <typename T>
    class List
    {
    public:
        ListNode<T>* GetFirst(void) const { return m_pRoot.pNext; }
        ListNode<T>* GetRoot(void) const { return (ListNode<T>*)&m_pRoot; }
    private:
        ListNode<T> m_pRoot;
    };

    class RenderBufferManager
    {
    protected:
        CacheData* findMatch(RBCacheListType ltype, const Size<unsigned long>& size,
                             RenderBufferType bufferType, ImageFormat format);
    private:
        char m_pad0[0x10];
        void* pTextureManager;
        unsigned __int64 CtorReuseLimit;
        unsigned __int64 ReuseLimit;
        unsigned __int64 AbsoluteLimit;
        unsigned __int64 AllocSize;
        int DefImageFormat;
        bool RequirePow2;
        char m_pad1[3];
        int DepthStencilSizeMode;
        char m_pad2[4];
        List<CacheData> BufferCache[7];
    };

    CacheData* RenderBufferManager::findMatch(RBCacheListType ltype, const Size<unsigned long>& size,
                                              RenderBufferType bufferType, ImageFormat format)
    {
        List<CacheData>& list = BufferCache[ltype];
        for (ListNode<CacheData>* pnode = list.GetFirst(); pnode != list.GetRoot(); pnode = pnode->pNext)
        {
            CacheData* pcache = (CacheData*)pnode;
            int mode = (bufferType == RenderBufferType_DepthStencil) ? DepthStencilSizeMode : 0;

            RenderBuffer* pbuffer = pcache->pBuffer;
            if (pbuffer->BufferType != (int)bufferType)
                continue;
            if (pcache->Format != (int)format)
                continue;

            switch (mode)
            {
            case 1:
                if (size.Width == pbuffer->Width && size.Height == pbuffer->Height)
                    return pcache;
                break;
            case 2:
                if (pbuffer->Width >= size.Width && pbuffer->Height >= size.Height)
                    return pcache;
                break;
            default:
                {
                    if (size.Width > pbuffer->Width || size.Height > pbuffer->Height)
                        break;
                    unsigned int bufferArea = pbuffer->Width * pbuffer->Height;
                    unsigned int wantedArea = size.Width * size.Height;
                    if (bufferArea * 27 / 32 <= wantedArea)
                        return pcache;
                }
                break;
            }
        }
        return 0;
    }
}
}
}
}   // namespace f4m_14233e180

// @f4 0x14233e290
namespace f4m_14233e290 {
struct Object;

struct Object
{
	char pad00[0x58];
	unsigned __int64 u58;
};

void FUN_14210ebf0(unsigned __int64);
void FUN_14210ec90(unsigned __int64);

void FUN_14233e290(Object* apThis, unsigned __int64 auiArg1)
{
	if (auiArg1)
	{
	FUN_14210ebf0(auiArg1);
	}
	unsigned __int64 v0 = apThis->u58;
	if (v0)
	{
	FUN_14210ec90(v0);
	}
	apThis->u58 = auiArg1;
}
}   // namespace f4m_14233e290

// @f4 0x14233e2d0
namespace f4m_14233e2d0 {
struct Object;

struct Object
{
	char pad00[0x68];
	unsigned __int64 u68;
};

void FUN_14210ebf0(unsigned __int64);
void FUN_14210ec90(unsigned __int64);

void FUN_14233e2d0(Object* apThis, unsigned __int64 auiArg1)
{
	if (auiArg1)
	{
	FUN_14210ebf0(auiArg1);
	}
	unsigned __int64 v0 = apThis->u68;
	if (v0)
	{
	FUN_14210ec90(v0);
	}
	apThis->u68 = auiArg1;
}
}   // namespace f4m_14233e2d0

// @f4 0x14233e3a0
namespace f4m_14233e3a0 {
struct RefObject_142331f60;

struct Object_14233e3a0;
struct Object2_14233e3a0;

struct Object_14233e3a0
{
    virtual int unk0(int);
    int m8; 
    uint8_t padc[0x14];
    Object2_14233e3a0* m20; 
    uint8_t pad28[0x40];
    void* m68; 
    int m70; 
};

struct Object2_14233e3a0
{
    virtual void unk0(int);
};
void FUN_14210ec90(RefObject_142331f60*);

int FUN_14233e3a0(Object_14233e3a0* apArg1)
{
    if (apArg1->m68 != 0)
    {
        FUN_14210ec90((RefObject_142331f60*)apArg1->m68);
    }
    void** m68Slot = &apArg1->m68;
    *m68Slot = 0;
    if (apArg1->m20 != 0)
    {
        apArg1->m20->unk0(1);
        apArg1->m20 = 0;
    }
    int value = apArg1->m8;
    apArg1->m70 = 3;
    if (value == 0)
    {
        return apArg1->unk0(1);
    }
    return value;
}
}   // namespace f4m_14233e3a0

// @f4 0x14233e440
namespace f4m_14233e440 {
bool FUN_14233e060(uint8_t *, uint32_t, uint64_t);
uint8_t * FUN_14233e180(uint8_t *, uint32_t, uint8_t *, uint32_t, uint32_t);

uint32_t FUN_14233e440(uint8_t *self,uint8_t **a1,uint8_t *a2, uint32_t a3,uint32_t a4,uint64_t a5)
{
    bool v1;
    uint8_t *v2;

    if ((*(uint64_t *)(self + 0x28) != 0) && (a5 > *(uint64_t *)(self + 0x28))) {
        return 2;
    }
    v2 = FUN_14233e180(self,6,a2,a3,a4);
    *a1 = v2;
    if (v2 == (uint8_t *)0x0) {
        v2 = FUN_14233e180(self,5,a2,a3,a4);
        *a1 = v2;
        if (v2 == (uint8_t *)0x0) {
            v1 = FUN_14233e060(self,6,a5);
            if (!v1) {
                v2 = FUN_14233e180(self,4,a2,a3,a4);
                *a1 = v2;
                if (v2 != (uint8_t *)0x0) {
                    return 0;
                }
                v1 = FUN_14233e060(self,4,a5);
                if ((!v1) && (v1 = FUN_14233e060(self,5,a5), !v1)) {
                    v2 = FUN_14233e180(self,3,a2,a3,a4);
                    *a1 = v2;
                    if (v2 != (uint8_t *)0x0) {
                        return 0;
                    }
                    v1 = FUN_14233e060(self,3,a5);
                    if (!v1) {
                        v2 = FUN_14233e180(self,2,a2,a3,a4);
                        *a1 = v2;
                        if (v2 != (uint8_t *)0x0) {
                            return 0;
                        }
                        v1 = FUN_14233e060(self,2,a5);
                        if (((!v1) && (*(uint64_t *)(self + 0x28) != 0)) && (*(int64_t *)(self + 0x30) + a5 > *(uint64_t *)(self + 0x28))) {
                            return 2;
                        }
                    }
                }
            }
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_14233e440

// @f4 0x14233e5d0
namespace f4m_14233e5d0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Vertex.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14233e5d0

namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
}
namespace Scaleform {
struct MemAddressStub { };
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
}
namespace Scaleform { namespace Render {
struct AttributeType
{
};
struct VertexElement
{
};
}}
namespace Scaleform { namespace Render {
void    ConvertVertexData_XY16i_XY32f(const VertexElement* psourceElement, const VertexElement* pdestElement,
                                      UByte* psource, unsigned sourceSize, unsigned sourceOffset,
                                      UByte* pdest, unsigned destSize, unsigned destOffset,
                                      unsigned count, const void*)
{
    (psourceElement);(pdestElement);
    UByte* psourceEnd = psource + sourceSize * count;
    while(psource < psourceEnd)
    {
        SInt16* ps = (SInt16*)(psource + sourceOffset);
        float*  pd = (float*)(pdest + destOffset);
        pd[0] = (float)ps[0];
        pd[1] = (float)ps[1];
        pdest   += destSize;
        psource += sourceSize;
    }
}
}}
}   // namespace f4m_14233e5d0

// @f4 0x14233e650
namespace f4m_14233e650 {
// src: reasoned name (Scaleform vertex conversion helper shape: element descriptors, source/destination buffers with
// stride and offset, vertex count). Copies a two-component 16-bit attribute into a three-component one, third
// component zero.

void ConvertVertexU16x2ToU16x3(const void* srcFormat, const void* dstFormat, const uint8_t* src, unsigned srcStride,
                               unsigned srcOffset, uint8_t* dst, unsigned dstStride, unsigned dstOffset, unsigned count)
{
    const uint8_t* end = src + srcStride * count;
    for (; src < end; dst += dstStride, src += srcStride) {
        const uint16_t* s = (const uint16_t*)(src + srcOffset);
        uint16_t* d = (uint16_t*)(dst + dstOffset);
        d[0] = s[0];
        d[1] = s[1];
        d[2] = 0;
    }
}
}   // namespace f4m_14233e650

// @f4 0x14233e6c0
namespace f4m_14233e6c0 {
// src: PC_PDB_2019 0x14233e6c0

struct VertexElement;

void FUN_14233e6c0(const VertexElement* psourceElement, const VertexElement* pdestElement, unsigned char* psource,
                   unsigned int sourceSize, unsigned int sourceOffset, unsigned char* pdest, unsigned int destSize,
                   unsigned int destOffset, unsigned int count, const void*)
{
    unsigned char* psourceEnd = psource + sourceSize * count;
    for (; psource < psourceEnd; pdest += destSize, psource += sourceSize)
    {
        unsigned char* psrc = psource + sourceOffset;
        uint32_t color = *reinterpret_cast<uint32_t*>(psrc);
        *reinterpret_cast<uint32_t*>(pdest + destOffset) =
            ((*reinterpret_cast<uint32_t*>(psrc) & 0xFF) << 16) | psrc[2] | (*reinterpret_cast<uint32_t*>(psrc) & 0xFF00FF00);
    }
}
}   // namespace f4m_14233e6c0

// @f4 0x14233e740
namespace f4m_14233e740 {
// Writes one byte at offset within each of count records of the given stride.
void FUN_14233e740(void* a, void* b, void* c, void* d, void* e, uint8_t* base, uint32_t stride, uint32_t offset, uint32_t count, const uint8_t* value)
{
    uint8_t* end = base + stride * count;
    uint8_t v = *value;
    for (uint8_t* p = base; p < end; p += stride)
    {
        p[offset] = v;
    }
}
}   // namespace f4m_14233e740

// @f4 0x14233e780
namespace f4m_14233e780 {
struct Obj {
    void* m_value;
};

extern "C" char DAT_142eeb740;
extern "C" void FUN_14210ead0(Obj*);
void FUN_14233e780(Obj* self) { self->m_value = &DAT_142eeb740; FUN_14210ead0(self); }
}   // namespace f4m_14233e780

// @f4 0x14233e790
namespace f4m_14233e790 {
// src: reasoned - adds corresponding packed 16-bit integer lanes.
__m128i AddPackedWords(const __m128i* left, const __m128i* right)
{
    return _mm_add_epi16(*left, *right);
}
}   // namespace f4m_14233e790

// @f4 0x14233e7a0
namespace f4m_14233e7a0 {
extern int DAT_146591b48;
extern uint8_t DAT_146591b44;

void FUN_14233e8a0(unsigned short* pdest, unsigned short* psource, unsigned int count, unsigned short delta);
void FUN_14233e7e0(unsigned short* pdest, unsigned short* psource, unsigned int count, unsigned short delta);

void FUN_14233e7a0(unsigned short* pdest, unsigned short* psource, unsigned int count, unsigned short delta)
{
    if ((DAT_146591b48 & 1) == 0)
    {
        DAT_146591b48 = DAT_146591b48 | 1;
        DAT_146591b44 = 1;
    }

    if (DAT_146591b44 != 0)
    {
        FUN_14233e8a0(pdest, psource, count, delta);
    }
    else
    {
        FUN_14233e7e0(pdest, psource, count, delta);
    }
}
}   // namespace f4m_14233e7a0

// @f4 0x14233e7e0
namespace f4m_14233e7e0 {
void FUN_14233e7e0(uint16_t* dst, const uint16_t* src, uint32_t count, uint16_t add)
{
    switch (count & 3)
    {
    case 3:
        *dst++ = *src++ + add;
    case 2:
        *dst++ = *src++ + add;
    case 1:
        *dst++ = *src++ + add;
    }
    const uint16_t* end = src + (count & ~3u);
    while (src < end)
    {
        dst[0] = src[0] + add;
        dst[1] = src[1] + add;
        dst[2] = src[2] + add;
        dst[3] = src[3] + add;
        dst += 4;
        src += 4;
    }
}
}   // namespace f4m_14233e7e0

// @f4 0x14233e8a0
namespace f4m_14233e8a0 {
// FUN_14233e8a0: adds a 16-bit value element-wise to a 16-bit buffer.
// src: reasoned name (vectorised element-wise add).
void FUN_14233e7e0(unsigned short* dst, const unsigned short* src, uint32_t count, unsigned short addend);

void FUN_14233e8a0(unsigned short* dst, const unsigned short* src, uint32_t count, unsigned short addend)
{
    if ((((uintptr_t)dst ^ (uintptr_t)src) & 15) != 0)
    {
        FUN_14233e7e0(dst, src, count, addend);
        return;
    }

    const unsigned short* send = src + count;
    unsigned short* astart = (unsigned short*)(((uintptr_t)dst + 15) & ~(uintptr_t)15);
    unsigned short* aend = (unsigned short*)(((uintptr_t)(dst + count)) & ~(uintptr_t)15);

    if (astart < aend)
    {
        while (dst < astart)
            *dst++ = (unsigned short)(*src++ + addend);

        __m128i va = _mm_set1_epi16((short)addend);
        do
        {
            __m128i v = _mm_loadu_si128((const __m128i*)src);
            _mm_stream_si128((__m128i*)dst, _mm_add_epi16(v, va));
            dst += 8;
            src += 8;
        } while (dst < aend);
    }

    while (src < send)
        *dst++ = (unsigned short)(*src++ + addend);
}
}   // namespace f4m_14233e8a0

// @f4 0x14233e950
namespace f4m_14233e950 {
// src: PC_PDB_2019 0x14233e950 (function name, parameter names)
// src: PDB 1.10.155 (type, struct, enum and member names of the stand-in types; layouts)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (enum: the packed vertex element attribute bits)
        enum VertexElementType
        {
            VET_Argument_Flag = 0x10000,
            VET_Type_Mask = 0xffff,
            VET_Components_Mask = 0xf,
            VET_CompType_Mask = 0xf0,
            VET_CompType_Shift = 4,
            VET_Usage_Mask = 0xf00,
            VET_Usage_Shift = 8,
            VET_Index_Mask = 0xf000,
            VET_U8N = 0x10,
            VET_U8 = 0x20,
            VET_S16 = 0x30,
            VET_U16 = 0x40,
            VET_U32 = 0x50,
            VET_F32 = 0x60,
            VET_I8 = 0x70,
            VET_I16 = 0x80,
            VET_None = 0,
            VET_Pos = 0x100,
            VET_Color = 0x200,
            VET_TexCoord = 0x300,
            VET_Instance = 0x400,
            VET_XY16i = VET_Pos | VET_S16 | 2,
            VET_XYZ16i = VET_Pos | VET_S16 | 3,
            VET_XY32f = VET_Pos | VET_F32 | 2,
            VET_ColorRGBA8 = VET_Color | VET_U8N | 4,
            VET_ColorARGB8 = VET_Color | VET_U32 | 1,
            VET_Instance8 = VET_Instance | VET_U8 | 1 | VET_Argument_Flag
        };

        // src: PDB 1.10.155 (the component sizes by data type; a file-static array in the library header)
        extern unsigned DAT_143872d00[6];

        // src: PDB 1.10.155 (struct)
        struct VertexElement
        {
            unsigned Offset;
            unsigned Attribute;

            unsigned CompSize() const
            {
                return DAT_143872d00[((Attribute & VET_CompType_Mask) >> VET_CompType_Shift) - 1];
            }

            unsigned Size() const
            {
                return (Attribute & VET_Components_Mask) * CompSize();
            }
        };

        // src: PDB 1.10.155 (class, the vertex format's shared system object; not used here)
        class SystemVertexFormat;

        // src: PDB 1.10.155 (struct)
        struct VertexFormat
        {
            unsigned Size;
            VertexElement* pElements;
            SystemVertexFormat* pSysFormat;
        };

        // src: PC_PDB_2019 (function, copies one element of each vertex)
        void CopyVertexElements(unsigned char* source, unsigned __int64 sourceFormatSize, unsigned char* dest,
                                unsigned __int64 destFormatSize, unsigned __int64 elementSize, unsigned __int64 count);

        typedef void (*ConvertVertexDataFunc)(const VertexElement* psourceElement, const VertexElement* pdestElement,
                                              unsigned char* psource, unsigned sourceSize, unsigned sourceOffset,
                                              unsigned char* pdest, unsigned destSize, unsigned destOffset,
                                              unsigned count, const void* parg);

        // src: PDB 1.10.155 (struct)
        struct ConvertTarget
        {
            VertexElementType SourceType;
            VertexElementType TargetType;
            unsigned TargetMask;
            ConvertVertexDataFunc pConvertFunc;
        };

        extern ConvertTarget* DAT_143872ed8[6];

        void ConvertVertices(const VertexFormat& sourceFormat, void* psource, const VertexFormat& destFormat,
                             void* pdest, unsigned count, void** pargs)
        {
            for (const VertexElement* pdestElement = destFormat.pElements; pdestElement->Attribute != VET_None; pdestElement++)
            {
                unsigned destUsage = pdestElement->Attribute & (VET_Usage_Mask | VET_Index_Mask);
                unsigned destType = pdestElement->Attribute & VET_CompType_Mask;

                if (destType == VET_I8 || destType == VET_I16)
                {
                    continue;
                }

                ConvertTarget* pconvert = DAT_143872ed8[(pdestElement->Attribute & VET_Usage_Mask) >> VET_Usage_Shift];

                const VertexElement* psourceElement;
                for (psourceElement = sourceFormat.pElements; psourceElement->Attribute != VET_None; psourceElement++)
                {
                    if ((psourceElement->Attribute & (VET_Usage_Mask | VET_Index_Mask)) == destUsage)
                    {
                        break;
                    }
                }

                bool converted = false;
                while (pconvert->TargetType != VET_None)
                {
                    VertexElementType sourceAttribute = (VertexElementType)psourceElement->Attribute;
                    if (((pdestElement->Attribute & VET_Argument_Flag) || sourceAttribute == pconvert->SourceType)
                        && (pdestElement->Attribute & pconvert->TargetMask) == (unsigned)pconvert->TargetType)
                    {
                        pconvert->pConvertFunc(psourceElement, pdestElement, (unsigned char*)psource, sourceFormat.Size,
                                               psourceElement->Offset, (unsigned char*)pdest, destFormat.Size,
                                               pdestElement->Offset, count, pargs ? *pargs : 0);
                        converted = true;
                        break;
                    }
                    pconvert++;
                }

                if (!converted)
                {
                    CopyVertexElements((unsigned char*)psource + psourceElement->Offset, sourceFormat.Size,
                                       (unsigned char*)pdest + pdestElement->Offset, destFormat.Size,
                                       psourceElement->Size(), count);
                }
            }
        }
    }
}
}   // namespace f4m_14233e950

// @f4 0x14233ed50
namespace f4m_14233ed50 {
// FUN_14233ed50: 125 bytes.
extern "C" void FUN_14233e950(void* a, uint64_t b, void* c, void* d, uint32_t e, void* f);

uint32_t FUN_14233ed50(uint32_t* p1, uint64_t* p2, uint32_t* p3, void* p4, uint64_t stack1, uint32_t* p6, void* p7)
{
    uint32_t ebp = *p3;
    uint32_t quotient = (uint32_t)(stack1 / ebp);
    uint32_t esi = quotient;
    if (esi > *p6)
        esi = *p6;
    FUN_14233e950((void*)p1, *p2, (void*)p3, p4, esi, p7);
    uint32_t eax = *p1;
    eax *= esi;
    *p2 += eax;
    *p6 -= esi;
    esi *= ebp;
    return esi;
}
}   // namespace f4m_14233ed50

// @f4 0x14233edd0
namespace f4m_14233edd0 {
void FUN_14233edd0(uint8_t* src, uint64_t srcStride, uint8_t* dest, uint64_t destStride, uint64_t count, uint64_t copySize)
{
    uint8_t* srcCur = src;
    uint8_t* destCur = dest;
    uint8_t* srcEnd = src + srcStride * copySize;

    switch (count) {
    case 1:
        if (src < srcEnd) {
            do {
                uint8_t value = *srcCur;
                srcCur += srcStride;
                *destCur = value;
                destCur += destStride;
            } while (srcCur < srcEnd);
        }
        break;
    case 2:
        if (src < srcEnd) {
            do {
                uint16_t value = *(uint16_t*)srcCur;
                srcCur += srcStride;
                *(uint16_t*)destCur = value;
                destCur += destStride;
            } while (srcCur < srcEnd);
        }
        break;
    case 4:
        if (src < srcEnd) {
            do {
                uint32_t value = *(uint32_t*)srcCur;
                srcCur += srcStride;
                *(uint32_t*)destCur = value;
                destCur += destStride;
            } while (srcCur < srcEnd);
        }
        break;
    default:
        if (src < srcEnd) {
            do {
                memcpy(destCur, srcCur, count);
                srcCur += srcStride;
                destCur += destStride;
            } while (srcCur < srcEnd);
        }
        break;
    }
}
}   // namespace f4m_14233edd0

// @f4 0x14233eec0
namespace f4m_14233eec0 {
namespace Scaleform
{
namespace Render
{

struct VertexElement
{
    unsigned int Offset;        // 0x00
    unsigned int Attribute;     // 0x04
};

struct VertexFormat
{
    unsigned int Size;              // 0x00
    VertexElement* pElements;       // 0x08
    void* pSysFormat;               // 0x10 (Ptr<SystemVertexFormat>)
};

typedef void (*VertexConvertFunc)(void* psource, const VertexElement* pelement, int a, int b, int c, void* pvertices,
                                  unsigned int size, unsigned int offset, unsigned int count, void* parg);

struct VertexConvertEntry
{
    unsigned int Used;              // 0x00
    unsigned int Value;             // 0x04
    unsigned int Mask;              // 0x08
    VertexConvertFunc Func;         // 0x10
};

void InitializeVertices(const VertexFormat& format, void* pvertices, unsigned int count, void** pargs);

} // namespace Render
} // namespace Scaleform

// VertexConvertTable  // src: PC_PDB_2019 data name
extern Scaleform::Render::VertexConvertEntry* DAT_143872ed8[];

// src: PC_PDB_2019 0x14233eec0
void Scaleform::Render::InitializeVertices(const VertexFormat& format, void* pvertices, unsigned int count, void** pargs)
{
    for (const VertexElement* pelement = format.pElements; pelement->Attribute != 0; ++pelement)
    {
        unsigned int attribute = pelement->Attribute;
        if (attribute & 0x10000)
        {
            for (VertexConvertEntry* pentry = DAT_143872ed8[(pelement->Attribute & 0xf00) >> 8]; pentry->Used != 0; ++pentry)
            {
                if ((pentry->Mask & attribute) == pentry->Value)
                {
                    pentry->Func(0, pelement, 0, 0, 0, pvertices, format.Size, pelement->Offset, count, *pargs);
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_14233eec0
