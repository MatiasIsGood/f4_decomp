// src/f4staging/f4blk_1422d0000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422db190
namespace f4m_1422db190 {
struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

struct Object4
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
    virtual void vf12(void*);
};

struct Command
{
    void* vtable;
    Object3* field8;
    Object2* field10;
    uint8_t pad18[0x18];
    void* field30;
};

struct DrawableImage
{
    void FUN_1422db190(DrawableImage* source, void* sourceRect, void* destPoint, uint32_t** channels);
};

extern "C" unsigned char DAT_142ee7740[];
extern "C" unsigned char DAT_142ee6ad0[];
extern "C" Object4* DAT_146577eb0;
extern "C" void* FUN_1422d4e30(void*, void*, void*, void*, void*, void*);
extern "C" void FUN_1422d2900(void*, void*);

void DrawableImage::FUN_1422db190(DrawableImage* source, void* sourceRect, void* destPoint, uint32_t** channels)
{
    uint8_t commandStorage[0x40];
    void* commandResult = FUN_1422d4e30(commandStorage, this, source, sourceRect, destPoint, channels);
    FUN_1422d2900(this, commandResult);

    Command* command = (Command*)commandStorage;
    command->vtable = DAT_142ee7740;
    void* field30 = command->field30;
    if (field30 != 0)
    {
        DAT_146577eb0->vf12(field30);
    }
    command->field30 = 0;

    Object2* field10 = command->field10;
    if (field10 != 0)
    {
        field10->vf2();
    }

    command->vtable = DAT_142ee6ad0;
    Object3* field8 = command->field8;
    if (field8 != 0)
    {
        field8->vf2();
    }
}
}   // namespace f4m_1422db190

// @f4 0x1422db3f0
namespace f4m_1422db3f0 {
namespace Scaleform
{

// src: PC_PDB_2019 queue allocator declaration.
class Lock
{
    void* pCriticalSection;
};

// src: PC_PDB_2019 smart pointer members of DrawableImage.
template <class T>
class Ptr
{
public:
    Ptr(T* object) throw()
    {
        if (object)
            object->AddRef();
        pObject = object;
    }

    Ptr(const Ptr& other) throw()
    {
        if (other.pObject)
            other.pObject->AddRef();
        pObject = other.pObject;
    }

    ~Ptr() throw()
    {
        if (pObject)
            pObject->Release();
    }

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

private:
    T* pObject;
};

// src: PC_PDB_2019 layout of DrawableImage.
template <class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

namespace Render
{

// src: PC_PDB_2019 0x1422db3f0.
template <class T>
class Point
{
public:
    T x;
    T y;

    Point() {}
    Point(const Point& other) : x(other.x), y(other.y) {}
};

// src: PC_PDB_2019 0x1422db3f0. Bounds are also indexed as four coordinates.
template <class T>
class RectData
{
public:
    union
    {
        struct
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };
        T Coordinates[4];
    };

    RectData(const RectData& other)
        {
        Coordinates[0] = other.Coordinates[0];
        Coordinates[1] = other.Coordinates[1];
        Coordinates[2] = other.Coordinates[2];
        Coordinates[3] = other.Coordinates[3];
    }
};

template <class T>
class Rect : public RectData<T>
{
};

// src: PC_PDB_2019 0x1422db3f0.
class Color
{
public:
    struct Rgb32
    {
        unsigned char Blue;
        unsigned char Green;
        unsigned char Red;
        unsigned char Alpha;
    };

    union
    {
        Rgb32 Channels;
        unsigned long Raw;
    };

    Color() {}
    Color(const Color& other) : Raw(other.Raw) {}
};

class DrawableImage;
class DrawableImageContext;
class Texture;
class ImageUpdateSync;
class ImagePalette;
class RenderTarget;
class Fence;
struct DICommandContext;
struct DISourceImages;
template <class T> class Matrix2x4;

enum ImageFormat : int;
enum DICommandType : int;

template <class T>
class Size
{
public:
    T Width;
    T Height;
};

// src: reasoned layout from ImageData and ImagePlane operations.
struct ImagePlane
{
    unsigned long Width;
    unsigned long Height;
    size_t Pitch;
    size_t DataSize;
    unsigned char* pData;
};

class ImageData
{
public:
    ImageFormat Format;
    unsigned int Use;
    unsigned char Flags;
    unsigned char LevelCount;
    unsigned short RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<ImagePalette> pPalette;
    ImagePlane Plane0;
};

class ImageBase
{
public:
    virtual ~ImageBase();
    virtual void AddRef() throw();
    virtual void Release() throw();

private:
    long RefCount;
};

// src: reasoned layout from image texture, update and matrix operations.
class Image : public ImageBase
{
    Texture* pTexture;
    ImageUpdateSync* pUpdateSync;
    Matrix2x4<float>* pMatrix;
};

struct DICommand;

// src: reasoned names for the command dispatch slots.
struct DICommandVTable
{
    void* (*Destroy)(DICommand*, unsigned int);
    DICommandType (*GetType)(const DICommand*);
    unsigned int (*GetSize)(const DICommand*);
    unsigned int (*GetCPUCaps)(const DICommand*);
};

// src: RTTI for the base command and the pixel-dissolve command's dispatch table.
extern const DICommandVTable DAT_142ee6ad0;
extern const DICommandVTable DAT_142ee7890;

// src: PC_PDB_2019 0x1423f5a40.
struct DICommand
{
    const DICommandVTable* pVTable;
    DrawableImage* pImage;

    void CopyImage(const DICommand& other);
    void ReleaseImage();

    bool ExecuteSWOnAddCommand(DrawableImage* image) const throw(); // Q14: Command dispatch has no exception cleanup.
};

// src: PC_PDB_2019 0x1423f5ec0. The queue lock follows the command lists and execution state.
class DICommandQueue
{
public:
    void ExecuteCommandsAndWait() throw(); // Q14: Queue execution has no exception cleanup.

protected:
    void* allocCommandFromPage(unsigned int size, Lock* lock) throw(); // Q14: Exhaustion is reported by a null pointer.

    // Earlier queue members are outside this layout fragment.
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64;

    Lock QueueLock;
    friend class DrawableImage;
};

namespace ContextImpl
{

// src: reasoned name for the image update notification flag.
class Context
{
public:
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64;
    unsigned char : 8, : 8, : 8;
    bool DIChangesRequired;
};

}

class DrawableImageContext
{
public:
    // Earlier context members are outside this layout fragment.
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64;
    ContextImpl::Context* pControlContext;
};

// src: PC_PDB_2019 0x1422db3f0.
class DrawableImage : public Image, public ListNode<DrawableImage>
{
    ImageFormat Format;
    Size<unsigned long> ISize;
    volatile unsigned int DrawableImageState;
    bool Transparent;
    Ptr<DICommandQueue> pQueue;
    ImageData MappedData;
    Ptr<DrawableImage> pCPUModifiedNext;
    Ptr<DrawableImage> pGPUModifiedNext;
    Ptr<ImageBase> pDelegateImage;
    Ptr<DrawableImageContext> pContext;
    Ptr<RenderTarget> pRT;
    Ptr<Fence> pFence;

public:
    unsigned int PixelDissolve(
        DrawableImage* source, const Rect<long>& sourceRect, const Point<long>& destPoint,
        unsigned int randomSeed, unsigned int numPixels, Color fill);
};

inline void DICommand::CopyImage(const DICommand& other)
{
    pVTable = &DAT_142ee6ad0;
    if (other.pImage)
        other.pImage->AddRef();
    pImage = other.pImage;
}

inline void DICommand::ReleaseImage()
{
    pVTable = &DAT_142ee6ad0;
    if (pImage)
        pImage->Release();
}

// src: reasoned name for the seed output and its adjacent fill copy.
struct PixelDissolveOutput
{
    unsigned int Seed;
    Color Fill;
};

// src: PC_PDB_2019 0x1422d5330. The command holds the inputs and the seed output.
struct DICommand_PixelDissolve : DICommand
{
    DrawableImage* pSource;
    long SourceBounds[4];
    Point<long> DestPoint;
    unsigned int RandomSeed;
    unsigned int NumPixels;
    Color Fill;
    unsigned int* pResult;

    void Init(
        DrawableImage* image, DrawableImage* source, const Rect<long>& sourceRect,
        const Point<long>& destPoint, unsigned int randomSeed, unsigned int numPixels,
        Color fill, PixelDissolveOutput& output)
    {
        pVTable = &DAT_142ee6ad0;
        output.Fill.Raw = fill.Raw;
        if (image)
            image->AddRef();
        pImage = image;
        pVTable = &DAT_142ee7890;
        if (source)
            source->AddRef();
        pSource = source;
        SourceBounds[0] = sourceRect.x1;
        SourceBounds[1] = sourceRect.y1;
        SourceBounds[2] = sourceRect.x2;
        SourceBounds[3] = sourceRect.y2;
        DestPoint.x = destPoint.x;
        DestPoint.y = destPoint.y;
        RandomSeed = randomSeed;
        NumPixels = numPixels;
        Fill.Raw = fill.Raw;
        pResult = &output.Seed;
    }

    void SetSourceBounds(long left, long top, long right, long bottom)
    {
        SourceBounds[0] = left;
        SourceBounds[1] = top;
        SourceBounds[2] = right;
        SourceBounds[3] = bottom;
    }

    void ReleaseImages()
    {
        if (pSource)
            pSource->Release();
        ReleaseImage();
    }
};

// src: PC_PDB_2019 0x1422db3f0
unsigned int DrawableImage::PixelDissolve(
    DrawableImage* source, const Rect<long>& sourceRect, const Point<long>& destPoint,
    unsigned int randomSeed, unsigned int numPixels, Color fill)
{
    PixelDissolveOutput result;
    DICommand_PixelDissolve cmd;
    cmd.Init(this, source, sourceRect, destPoint, randomSeed, numPixels, fill, result);
    if (pContext)
    {
        ContextImpl::Context* control = pContext->pControlContext;
        if (control)
            control->DIChangesRequired = true;
    }

    if (!cmd.ExecuteSWOnAddCommand(this))
    {
        DICommandQueue* queue = pQueue;
        void* memory = queue->allocCommandFromPage(
            sizeof(DICommand_PixelDissolve), &queue->QueueLock);
        if (memory)
        {
            DICommand_PixelDissolve* queued = ::new (memory) DICommand_PixelDissolve;
            queued->CopyImage(cmd);
            queued->pVTable = &DAT_142ee7890;
            if (cmd.pSource)
                cmd.pSource->AddRef();
            queued->pSource = cmd.pSource;

            queued->SetSourceBounds(
                cmd.SourceBounds[0], cmd.SourceBounds[1], cmd.SourceBounds[2], cmd.SourceBounds[3]);

            const long x = cmd.DestPoint.x;
            const long y = cmd.DestPoint.y;
            queued->DestPoint.x = x;
            queued->DestPoint.y = y;
            queued->RandomSeed = cmd.RandomSeed;
            queued->NumPixels = cmd.NumPixels;
            queued->Fill.Raw = cmd.Fill.Raw;
            queued->pResult = cmd.pResult;
        }

        // src: reasoned name for the synchronous command capability.
        const unsigned int Sync = 0x10;
        if (cmd.pVTable->GetCPUCaps(&cmd) & Sync)
            pQueue->ExecuteCommandsAndWait();
    }
    unsigned int seed = result.Seed;
    cmd.ReleaseImages();
    return seed;
}

}
}
}   // namespace f4m_1422db3f0
