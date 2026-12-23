// src/f4staging/f4blk_141d50000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <vector>

// @f4 0x141d53100
namespace f4m_141d53100 {
// src: PC_PDB_2019 0x141d53100 DirectX::_Generate3DMipsBoxFilter (BSGraphics/Win32/DirectXTex/DirectXTexMipmaps.cpp)
// src: DirectXTex jan2013 DirectXTexMipmaps.cpp, _Generate3DMipsBoxFilter (MIT licence, Copyright (c) Microsoft Corporation)

enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

extern const __m128 DAT_142e3b1e0;
extern const __m128 DAT_142e3b1f0;

extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
class MemoryManager {
public:
  static MemoryManager& GetSingleton()
  {
    if (DAT_1438cce00 != 2) UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return *(MemoryManager*)&DAT_1438cc980;
  }
  void* Allocate(unsigned long long size, unsigned int align, bool aligned);
  void Deallocate(void* p, bool aligned);
protected:
  static void UpdateInitState(char* mm, unsigned int* state);
};

namespace DirectX
{

typedef __m128 XMVECTOR;

struct Image
{
    size_t width;
    size_t height;
    DXGI_FORMAT format;
    size_t rowPitch;
    size_t slicePitch;
    uint8_t* pixels;
};

struct TexMetadata
{
    size_t width;
    size_t height;
    size_t depth;
    size_t arraySize;
    size_t mipLevels;
    uint32_t miscFlags;
    DXGI_FORMAT format;
    int dimension;
};

class ScratchImage
{
public:
    const Image* GetImage(size_t mip, size_t item, size_t slice) const;
    const Image* GetImages() const { return _image; }
    const TexMetadata& GetMetadata() const { return _metadata; }
private:
    size_t _nimages;
    size_t _size;
    TexMetadata _metadata;
    Image* _image;
    uint8_t* _memory;
};

bool _LoadScanline(XMVECTOR* pDestination, size_t count, const void* pSource, size_t size, DXGI_FORMAT format);
bool _StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const XMVECTOR* pSource, size_t count);

class ScopedAlignedArrayXMVECTOR
{
public:
    explicit ScopedAlignedArrayXMVECTOR(XMVECTOR* p) : _pointer(p) {}
    ~ScopedAlignedArrayXMVECTOR()
    {
        if (_pointer)
            MemoryManager::GetSingleton().Deallocate(_pointer, true);
    }

    bool operator!() const { return (_pointer == 0); }
    XMVECTOR* get() const { return _pointer; }

private:
    XMVECTOR* _pointer;
};

long _Generate3DMipsBoxFilter(size_t depth, size_t levels, const ScratchImage& mipChain)
{
    if (!depth || !mipChain.GetImages())
        return 0x80070057;

    size_t width = mipChain.GetMetadata().width;
    size_t height = mipChain.GetMetadata().height;

    ScopedAlignedArrayXMVECTOR scanline(reinterpret_cast<XMVECTOR*>(MemoryManager::GetSingleton().Allocate((sizeof(XMVECTOR) * width * 5), 16, true)));
    if (!scanline)
        return 0x8007000e;

    XMVECTOR* target = scanline.get();

    XMVECTOR* urow0 = target + width;
    XMVECTOR* urow1 = target + width * 2;
    XMVECTOR* vrow0 = target + width * 3;
    XMVECTOR* vrow1 = target + width * 4;

    const XMVECTOR* urow2 = urow0 + 1;
    const XMVECTOR* urow3 = urow1 + 1;
    const XMVECTOR* vrow2 = vrow0 + 1;
    const XMVECTOR* vrow3 = vrow1 + 1;

    for (size_t level = 1; level < levels; ++level)
    {
        if (height == 1)
        {
            urow0 = vrow0;
            urow1 = vrow1;
        }

        if (width == 1)
        {
            urow2 = urow0;
            urow3 = urow1;
            vrow2 = vrow0;
            vrow3 = vrow1;
        }

        if (depth > 1)
        {
            for (size_t slice = 0; slice < depth; slice += 2)
            {
                const Image* srca = mipChain.GetImage(level - 1, 0, slice);
                const Image* srcb = mipChain.GetImage(level - 1, 0, slice + 1);
                const Image* dest = mipChain.GetImage(level, 0, slice >> 1);

                if (!srca || !srcb || !dest)
                    return 0x80004003;

                const uint8_t* pSrc1 = srca->pixels;
                const uint8_t* pSrc2 = srcb->pixels;
                uint8_t* pDest = dest->pixels;

                size_t aRowPitch = srca->rowPitch;
                size_t bRowPitch = srcb->rowPitch;

                size_t nheight = height >> 1;

                for (size_t y = 0; y < nheight; ++y)
                {
                    if (!_LoadScanline(urow0, width, pSrc1, aRowPitch, srca->format))
                        return 0x80004005;
                    pSrc1 += aRowPitch;

                    if (urow0 != urow1)
                    {
                        if (!_LoadScanline(urow1, width, pSrc1, aRowPitch, srca->format))
                            return 0x80004005;
                        pSrc1 += aRowPitch;
                    }

                    if (urow0 != vrow0)
                    {
                        if (!_LoadScanline(vrow0, width, pSrc2, bRowPitch, srcb->format))
                            return 0x80004005;
                        pSrc2 += bRowPitch;
                    }

                    if (urow0 != vrow1 && vrow0 != vrow1)
                    {
                        if (!_LoadScanline(vrow1, width, pSrc2, bRowPitch, srcb->format))
                            return 0x80004005;
                        pSrc2 += bRowPitch;
                    }

                    size_t nwidth = width >> 1;

                    for (size_t x = 0; x < nwidth; ++x)
                    {
                        size_t x2 = x * 2;

                        XMVECTOR v = _mm_add_ps(urow0[x2], urow1[x2]);
                        v = _mm_add_ps(v, urow2[x2]);
                        v = _mm_add_ps(v, urow3[x2]);
                        v = _mm_add_ps(v, vrow0[x2]);
                        v = _mm_add_ps(v, vrow1[x2]);
                        v = _mm_add_ps(v, vrow2[x2]);
                        v = _mm_add_ps(v, vrow3[x2]);

                        target[x] = _mm_mul_ps(v, DAT_142e3b1f0);
                    }

                    if (!_StoreScanline(pDest, dest->rowPitch, dest->format, target, nwidth))
                        return 0x80004005;
                    pDest += dest->rowPitch;
                }
            }
        }
        else
        {
            const Image* src = mipChain.GetImage(level - 1, 0, 0);
            const Image* dest = mipChain.GetImage(level, 0, 0);

            if (!src || !dest)
                return 0x80004003;

            const uint8_t* pSrc = src->pixels;
            uint8_t* pDest = dest->pixels;

            size_t rowPitch = src->rowPitch;

            size_t nheight = height >> 1;

            for (size_t y = 0; y < nheight; ++y)
            {
                if (!_LoadScanline(urow0, width, pSrc, rowPitch, src->format))
                    return 0x80004005;
                pSrc += rowPitch;

                if (urow0 != urow1)
                {
                    if (!_LoadScanline(urow1, width, pSrc, rowPitch, src->format))
                        return 0x80004005;
                    pSrc += rowPitch;
                }

                size_t nwidth = width >> 1;

                for (size_t x = 0; x < nwidth; ++x)
                {
                    size_t x2 = x * 2;

                    XMVECTOR v = _mm_add_ps(urow0[x2], urow1[x2]);
                    v = _mm_add_ps(v, urow2[x2]);
                    v = _mm_add_ps(v, urow3[x2]);

                    target[x] = _mm_mul_ps(v, DAT_142e3b1e0);
                }

                if (!_StoreScanline(pDest, dest->rowPitch, dest->format, target, nwidth))
                    return 0x80004005;
                pDest += dest->rowPitch;
            }
        }

        if (height > 1)
            height >>= 1;

        if (width > 1)
            width >>= 1;

        if (depth > 1)
            depth >>= 1;
    }

    return 0;
}

}
}   // namespace f4m_141d53100

// @f4 0x141d537b0
namespace f4m_141d537b0 {
// FUN_141d537b0: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_141d537b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_141d537b0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_141d537b0* FUN_141d537b0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_141d537b0) < a_count ||
               (block = HeapAllocate_141d537b0(a_count * sizeof(Item_141d537b0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_141d537b0*>(block);
}
}   // namespace f4m_141d537b0

// @f4 0x141d53cc0
namespace f4m_141d53cc0 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_141d53cc0(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace f4m_141d53cc0

// @f4 0x141d53cf0
namespace f4m_141d53cf0 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_141d53cf0(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace f4m_141d53cf0

// @f4 0x141d53d20
namespace f4m_141d53d20 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

extern "C" void* DAT_142c176f8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Container_140273800 {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_141d53d20(Container_140273800* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))DAT_142c176f8)(self);
    void* ptr = self->data;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace f4m_141d53d20

// @f4 0x141d53e20
namespace f4m_141d53e20 {
struct Elem { uint64_t a, b, c, d, e, f; };
struct Vec {
    Elem* first;
    Elem* last;
    Elem* endCap;
    size_t FUN_141d53e20(size_t count) const;
};
size_t Vec::FUN_141d53e20(size_t count) const {
    size_t cap = (size_t)(endCap - first);
    size_t maxSz = 0x555555555555555ULL;
    cap = (maxSz - (cap >> 1) < cap) ? 0 : (cap + (cap >> 1));
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace f4m_141d53e20

// @f4 0x141d53e80
namespace f4m_141d53e80 {
struct Range
{
    uint64_t lower;
    uint64_t upper;
};

bool FUN_141d53e80(const Range* range, uint64_t value)
{
    if (value < range->upper && range->lower <= value)
        return true;
    return false;
}
}   // namespace f4m_141d53e80

// @f4 0x141d53ea0
namespace f4m_141d53ea0 {
// Does nothing (an empty override or callback).
void FUN_141d53ea0()
{
}
}   // namespace f4m_141d53ea0

// @f4 0x141d53eb0
namespace f4m_141d53eb0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
    struct _Container_base0 {
        __declspec(dllimport) void _Orphan_all();
    };
}

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t flags, bool aligned);
void FUN_141b0f2e0(uint64_t* heap, void* memory, int flags);

struct Element_141d53eb0 {
    uint64_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    uint64_t unk28;             
};

struct Vector_141d53eb0 : std::_Container_base0 {
    Element_141d53eb0* begin;   
    Element_141d53eb0* end;     
    Element_141d53eb0* capacity;
};

void FUN_141d53eb0(Vector_141d53eb0* vector, size_t requested)
{
    Element_141d53eb0* buffer = 0;
    if (requested != 0) {
        void* raw = 0;
        if (requested <= 0x555555555555555ULL) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            raw = FUN_141b0efd0(&DAT_1438cc980, requested * sizeof(Element_141d53eb0), 0, false);
            buffer = static_cast<Element_141d53eb0*>(raw);
        }
        if (!raw)
            std::_Xbad_alloc();
    }

    Element_141d53eb0* last = vector->end;
    Element_141d53eb0* current = vector->begin;
    Element_141d53eb0* destination = buffer;
    while (current != last) {
        if (destination)
            *destination = *current;
        ++current;
        ++destination;
    }

    Element_141d53eb0* oldBegin = vector->begin;
    ptrdiff_t oldCount = vector->end - oldBegin;

    if (oldBegin) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldBegin, 0);
    }

    vector->_Orphan_all();
    vector->begin = buffer;
    vector->capacity = buffer + requested;
    vector->end = buffer + oldCount;
}
}   // namespace f4m_141d53eb0
