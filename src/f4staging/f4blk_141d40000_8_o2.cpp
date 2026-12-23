// src/f4staging/f4blk_141d40000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>
#include <windows.h>

// @f4 0x141d48380
namespace f4m_141d48380 {
// Layout of the texture description passed to the capture routine.  // src: PDB 1.10.155
struct TexMetadata
{
    size_t width;
    size_t height;
    size_t depth;
    size_t arraySize;
    size_t mipLevels;
    unsigned int miscFlags;
    int format;
    int dimension;
};

enum TexDimension
{
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4,
};

// One image of a scratch image.  // src: PDB 1.10.155
struct CaptureImage
{
    size_t width;
    size_t height;
    int format;
    int reservedFormatPad;
    size_t rowPitch;
    size_t slicePitch;
    unsigned char* pixels;
};

// The image collection; the leading bytes are its other members.  // src: PDB 1.10.155
struct ScratchImage
{
    char reserved0[0x50];
    void* memory;

    CaptureImage* FUN_141d3fa60(size_t level, size_t item, size_t slice) const;  // DirectX::ScratchImage::GetImage  // src: PDB 1.10.155
};

struct MappedSubresource
{
    void* pData;
    unsigned int RowPitch;
    unsigned int DepthPitch;
};

struct DeviceContext
{
    virtual void QueryInterface() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void GetDevice() = 0;
    virtual void GetPrivateData() = 0;
    virtual void SetPrivateData() = 0;
    virtual void SetPrivateDataInterface() = 0;
    virtual void SetName() = 0;
    virtual void VSSetConstantBuffers() = 0;
    virtual void PSSetShaderResources() = 0;
    virtual void PSSetShader() = 0;
    virtual void PSSetSamplers() = 0;
    virtual void VSSetShader() = 0;
    virtual void DrawIndexed() = 0;
    virtual long Map(void* source, unsigned int subresource, int mapType, unsigned int flags, MappedSubresource* mapped) = 0;
    virtual void Unmap(void* source, unsigned int subresource) = 0;
};

extern "C" size_t FUN_141d489a0(int format, size_t height);  // DirectX::ComputeScanlines  // src: PDB 1.10.155

// Number of scanlines to copy for a given image height.  // src: PDB 1.10.155
static size_t ScanlineCount(int format, size_t height)
{
    switch (format)
    {
    case 0x46: case 0x47: case 0x48:
    case 0x49: case 0x4a: case 0x4b:
    case 0x4c: case 0x4d: case 0x4e:
    case 0x4f: case 0x50: case 0x51:
    case 0x52: case 0x53: case 0x54:
    case 0x5e: case 0x5f: case 0x60:
    case 0x61: case 0x62: case 0x63:
        return std::max<size_t>(1, (height + 3) / 4);
    default:
        return height;
    }
}

// DirectX::_Capture  // src: PDB 1.10.155
extern "C" long FUN_141d48380(DeviceContext* pContext, void* pSource, const TexMetadata& metadata, const ScratchImage& result)
{
    if (!pContext || !pSource || !result.memory)
        return (long)0x80004003;

    if (metadata.dimension == TEX_DIMENSION_TEXTURE3D)
    {
        size_t height = metadata.height;
        size_t depth = metadata.depth;

        for (size_t level = 0; level < metadata.mipLevels; ++level)
        {
            unsigned int dindex = (unsigned int)level + 0u * (unsigned int)metadata.mipLevels;

            MappedSubresource mapped;
            long hr = pContext->Map(pSource, dindex, 1, 0, &mapped);
            if (hr < 0)
                return hr;

            const unsigned char* pslice = (const unsigned char*)mapped.pData;
            if (!pslice)
            {
                pContext->Unmap(pSource, dindex);
                return (long)0x80004003;
            }

            size_t lines = FUN_141d489a0(metadata.format, height);

            for (size_t slice = 0; slice < depth; ++slice)
            {
                CaptureImage* img = result.FUN_141d3fa60(level, 0, slice);
                if (!img)
                {
                    pContext->Unmap(pSource, dindex);
                    return (long)0x80004005;
                }

                if (!img->pixels)
                {
                    pContext->Unmap(pSource, dindex);
                    return (long)0x80004003;
                }

                const unsigned char* sptr = pslice;
                unsigned char* dptr = img->pixels;
                for (size_t h = 0; h < lines; ++h)
                {
                    size_t msize = std::min<size_t>(img->rowPitch, mapped.RowPitch);
                    memcpy_s(dptr, img->rowPitch, sptr, msize);
                    sptr += mapped.RowPitch;
                    dptr += img->rowPitch;
                }

                pslice += mapped.DepthPitch;
            }

            pContext->Unmap(pSource, dindex);

            if (height > 1)
                height >>= 1;
            if (depth > 1)
                depth >>= 1;
        }
    }
    else
    {
        for (size_t item = 0; item < metadata.arraySize; ++item)
        {
            size_t height = metadata.height;

            for (size_t level = 0; level < metadata.mipLevels; ++level)
            {
                unsigned int dindex = (unsigned int)level + (unsigned int)item * (unsigned int)metadata.mipLevels;

                MappedSubresource mapped;
                long hr = pContext->Map(pSource, dindex, 1, 0, &mapped);
                if (hr < 0)
                    return hr;

                CaptureImage* img = result.FUN_141d3fa60(level, item, 0);
                if (!img)
                {
                    pContext->Unmap(pSource, dindex);
                    return (long)0x80004005;
                }

                if (!img->pixels)
                {
                    pContext->Unmap(pSource, dindex);
                    return (long)0x80004003;
                }

                size_t lines = ScanlineCount(metadata.format, height);

                const unsigned char* sptr = (const unsigned char*)mapped.pData;
                unsigned char* dptr = img->pixels;
                for (size_t h = 0; h < lines; ++h)
                {
                    size_t msize = std::min<size_t>(img->rowPitch, mapped.RowPitch);
                    memcpy_s(dptr, img->rowPitch, sptr, msize);
                    sptr += mapped.RowPitch;
                    dptr += img->rowPitch;
                }

                pContext->Unmap(pSource, dindex);

                if (height > 1)
                    height >>= 1;
            }
        }
    }

    return 0;
}
}   // namespace f4m_141d48380

// @f4 0x141d487d0
namespace f4m_141d487d0 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_141d487d0(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace f4m_141d487d0

// @f4 0x141d48800
namespace f4m_141d48800 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_141d48800(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace f4m_141d48800

// @f4 0x141d48830
namespace f4m_141d48830 {
// Releases the held object through its virtual 0x10 and clears the pointer.

class Releasable141d48830
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Release();  // 10
};

struct Holder141d48830
{
	void FUN_141d48830();

	Releasable141d48830* object;  // 00
};

void Holder141d48830::FUN_141d48830()
{
	if (object) {
		object->Release();
		object = 0;
	}
}
}   // namespace f4m_141d48830

// @f4 0x141d48860
namespace f4m_141d48860 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_141d48860(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace f4m_141d48860

// @f4 0x141d48890
namespace f4m_141d48890 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141d48890(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141d48890

// @f4 0x141d48960
namespace f4m_141d48960 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141d48960(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141d48960

// @f4 0x141d489a0
namespace f4m_141d489a0 {
uint64_t FUN_141d489a0(int32_t value, uint64_t fallback)
{
    if (value >= 0x46)
    {
        if (value <= 0x54 || static_cast<uint32_t>(value - 0x5e) <= 5)
        {
            uint64_t count = (fallback + 3) >> 2;
            uint64_t one = 1;
            uint64_t* selected = count > 1 ? &count : &one;
            return *selected;
        }
    }
    return fallback;
}
}   // namespace f4m_141d489a0

// @f4 0x141d489f0
namespace f4m_141d489f0 {
__int64 FUN_141d489f0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141d489f0

// @f4 0x141d48a00
namespace f4m_141d48a00 {
struct Object_141d48a00
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_141d48a00(const Object_141d48a00* object)
{
    return object->value;
}
}   // namespace f4m_141d48a00

// @f4 0x141d48a10
namespace f4m_141d48a10 {
__int64 FUN_141d48a10(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141d48a10

// @f4 0x141d48a20
namespace f4m_141d48a20 {
__int64 FUN_141d48a20(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141d48a20

// @f4 0x141d48a30
namespace f4m_141d48a30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141d48a30(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141d48a30

// @f4 0x141d48dd0
namespace f4m_141d48dd0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

struct LockedHandle;
void LockedHandle_Close(LockedHandle* apHandle);

class BSThread
{
public:
    virtual ~BSThread();
    char pad08[0x48];
};

class BSEventFlag
{
public:
    ~BSEventFlag() { CloseHandle(hEvent); }
    void Set() { SetEvent(hEvent); }

    HANDLE hEvent;
};

class BSSemaphore
{
public:
    ~BSSemaphore() { CloseHandle(hSemaphore); }

    HANDLE hSemaphore;
};

namespace BSGraphics
{
    class Texture;
    class Buffer;
    class ImmutableConstantBuffer;
    class StructuredBuffer;
    class DeferredTextureCopyInfo;

    class IResourcePool
    {
    public:
        virtual ~IResourcePool();
    };

    template <class T>
    class ResourceCache
    {
    public:
        void Shutdown()
        {
            pPool->~IResourcePool();
            pPool = 0;
        }

        char pad00[0x40];
        IResourcePool* pPool;
    };
}

namespace BSSmallBlockAllocatorUtil
{
    class UserPoolBase
    {
    public:
        virtual ~UserPoolBase();
        char pad08[0x38];
    };
}

class BSD3DResourceCreator : public BSThread
{
public:
    virtual ~BSD3DResourceCreator();

    class BufferAllocator
    {
    public:
        class D3DBufferHeap
        {
        public:
            D3DBufferHeap();
            ~D3DBufferHeap();
            char pad00[0x130];
        };

        void operator delete(void* apMemory)
        {
            MemoryManager::GetSingleton().Deallocate(apMemory, false);
        }

        D3DBufferHeap Heaps[8];
        BSSmallBlockAllocatorUtil::UserPoolBase Pool;
    };

    BSGraphics::ResourceCache<BSGraphics::Texture> TextureCache;   // 50
    char pad098[0x68];
    char ResourceRequestQueue[0x58400];                             // 100
    char EscalatedResourceQueue[0xa00];                             // 58500
    char DeferredTextureCopyQueue[0x40100];                         // 58f00
    BSGraphics::ResourceCache<BSGraphics::Buffer> BufferCache;      // 99000
    BSGraphics::ResourceCache<BSGraphics::ImmutableConstantBuffer> ImmutableConstantBufferCache;  // 99048
    BSGraphics::ResourceCache<BSGraphics::StructuredBuffer> StructuredBufferCache;  // 99090
    BSGraphics::ResourceCache<BSGraphics::DeferredTextureCopyInfo> DeferredTextureCopyCache;  // 990d8
    BufferAllocator* pBufferAllocator;          // 99120
    BSEventFlag* pEventFlagsA;                  // 99128
    BSGraphics::Buffer* pIssueCopyHead;         // 99130
    BSGraphics::Buffer** ppIssueCopyTail;       // 99138
    void* pCopyBuffer;                          // 99140
    BSSemaphore RequestAvailable;               // 99148
    BSEventFlag RequestAdded;                   // 99150
    unsigned __int64 CurrentEventFlagIndex;     // 99158
    unsigned int IssueCopyLock;                 // 99160
    unsigned int CopyBufferPos;                 // 99164
    volatile bool bRunThread;                   // 99168
    volatile bool bActive;                      // 99169
};

// src: PC_PDB_2019 0x141d48dd0
BSD3DResourceCreator::~BSD3DResourceCreator()
{
    bRunThread = false;
    RequestAdded.Set();
    while (bActive)
    {
        Sleep(16);
    }

    BufferCache.Shutdown();
    ImmutableConstantBufferCache.Shutdown();
    StructuredBufferCache.Shutdown();
    TextureCache.Shutdown();
    DeferredTextureCopyCache.Shutdown();

    for (unsigned int i = 0; i < 4096; ++i)
    {
        pEventFlagsA[i].~BSEventFlag();
    }
    BSEventFlag* pEventFlags = pEventFlagsA;
    MemoryManager::GetSingleton().Deallocate(pEventFlags, false);

    LockedHandle_Close((LockedHandle*)this);

    delete pBufferAllocator;
}
}   // namespace f4m_141d48dd0

// @f4 0x141d48fb0
namespace f4m_141d48fb0 {
namespace BSGraphics {
class Buffer;
class StructuredBuffer;
}

namespace BSTLocklessQueue {
template <class T, unsigned int Capacity, bool MultiConsumer> class PtrMultiProdCons {
public:
    void Add(T* value);
    T* Next();

private:
    T* entries[Capacity];
    unsigned char cursorStorage[0x200];
};
}

class BSD3DResourceCreator {
public:
    enum EscalationResourceId { kBuffer, kStructuredBuffer };

    struct ResourceToEscalatePriority {
        EscalationResourceId resourceId;
        union {
            const BSGraphics::Buffer* buffer;
            const BSGraphics::StructuredBuffer* structuredBuffer;
        };
    };

    void EscalatePriorityForResource(const void* resource, EscalationResourceId resourceId);

private:
    typedef BSTLocklessQueue::PtrMultiProdCons<ResourceToEscalatePriority, 64, true> EscalationQueue;
    unsigned char precedingState[0x58700];
    EscalationQueue pendingEscalations;
    EscalationQueue freeEscalations;
};

// src: PC_PDB_2019 0x141d48fb0
void BSD3DResourceCreator::EscalatePriorityForResource(const void* resource, EscalationResourceId resourceId)
{
    ResourceToEscalatePriority* request = freeEscalations.Next();
    if (request) {
        request->resourceId = resourceId;
        switch (resourceId) {
        case kBuffer:
            request->buffer = static_cast<const BSGraphics::Buffer*>(resource);
            break;
        case kStructuredBuffer:
            request->structuredBuffer = static_cast<const BSGraphics::StructuredBuffer*>(resource);
            break;
        }
        pendingEscalations.Add(request);
    }
}
}   // namespace f4m_141d48fb0
