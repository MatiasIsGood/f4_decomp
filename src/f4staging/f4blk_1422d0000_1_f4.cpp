// src/f4staging/f4blk_1422d0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422d14b0
#pragma push_macro("SF_INLINE")
namespace f4m_1422d14b0 {
extern const void* const DAT_142ee6f30;   // vtable of Scaleform::Render::DICommand_SourceRectImpl<DICommand_CopyPixels>

#define SF_INLINE __forceinline   // Scaleform SDK

namespace Scaleform {


// src: Scaleform SDK (Ptr<C>: AddRef on copy)
template <class C> class Ptr
{
public:
    SF_INLINE Ptr(const Ptr<C>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    C* pObject;
};

namespace Render {

// src: PC_PDB_2019 (Scaleform::Render::DrawableImage; AddRef is virtual slot 1)
class DrawableImage
{
public:
    virtual ~DrawableImage();
    virtual void AddRef();
};

// src: PC_PDB_2019 (Scaleform::Render::Point<long>)
template <class T> class Point
{
public:
    SF_INLINE Point(const Point& pt) { SetPoint(pt.x, pt.y); }
    SF_INLINE void SetPoint(T x0, T y0) { x = x0; y = y0; }
    T x, y;
};

// src: PC_PDB_2019 (Scaleform::Render::DICommand_SourceRect)
struct DICommand_SourceRect
{
    DICommand_SourceRect(const DICommand_SourceRect& src);

    const void* vftable;   // 00
    char Body[0x28];       // 08
};


// src: PC_PDB_2019 (Scaleform::Render::DICommand_SourceRectImpl<C>)
template <class C> struct DICommand_SourceRectImpl : public DICommand_SourceRect
{
    DICommand_SourceRectImpl(const DICommand_SourceRectImpl& src) : DICommand_SourceRect(src)
    {
        vftable = &DAT_142ee6f30;
    }
};

// src: PC_PDB_2019 (Scaleform::Render::DICommand_CopyPixels)
struct DICommand_CopyPixels : public DICommand_SourceRectImpl<DICommand_CopyPixels>
{
    SF_INLINE DICommand_CopyPixels(const DICommand_CopyPixels& src)
        : DICommand_SourceRectImpl<DICommand_CopyPixels>(src), pAlphaSource(src.pAlphaSource),
          AlphaPoint(src.AlphaPoint), MergeAlpha(src.MergeAlpha)
    {
    }

    Ptr<DrawableImage> pAlphaSource;   // 30
    Point<long> AlphaPoint;            // 38
    bool MergeAlpha;                   // 40
};

// src: Scaleform SDK (Scaleform::Lock)
class Lock
{
public:
    void* cs[5];
};

class DICommandQueue;
void* FUN_1423f5ec0(DICommandQueue* queue, unsigned int size, Lock* plock);   // DICommandQueue::allocCommandFromPage

// src: PC_PDB_2019 (Scaleform::Render::DICommandQueue)
class DICommandQueue
{
public:
    template <class C> bool AddCommand_NTS(const C& src);

protected:
    SF_INLINE void* allocCommandFromPage(unsigned int size, Lock* plock) { return FUN_1423f5ec0(this, size, plock); }

public:
    void* vftable;                    // 00
    int32_t RefCount;                 // 08
    void* pPrev;                      // 10
    void* pNext;                      // 18
    void* CommandSetMutex[5];         // 20
    void* CommandSetWC;               // 48
    void* pRTCommands;                // 50
    void* pCPUModifiedImageList;      // 58
    void* pGPUModifiedImageList;      // 60
    void* pRTCommandQueue;            // 68
    Lock QueueLock;                   // 70
};

// src: PC_PDB_2019 0x1422d14b0
template <class C> bool DICommandQueue::AddCommand_NTS(const C& src)
{
    void* data = allocCommandFromPage(sizeof(C), &QueueLock);
    if (data)
    {
        new (data) C(src);
        return true;
    }
    return false;
}

template bool DICommandQueue::AddCommand_NTS<DICommand_CopyPixels>(const DICommand_CopyPixels& src);

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_1422d14b0
#pragma pop_macro("SF_INLINE")

// @f4 0x1422d15e0
namespace f4m_1422d15e0 {
// src: PC_PDB_2019 0x1422d15e0


namespace Scaleform {

class Lock {
public:
    char m_pad[40];
};

namespace Render {

struct DICommand_FillRect {
    DICommand_FillRect(const DICommand_FillRect& src);
    char m_pad[40];
};

class DICommandQueue {
public:
    template <class C>
    bool AddCommand_NTS(const C& src);

protected:
    void* allocCommandFromPage(unsigned int size, Lock* lock);

    char m_pad[0x70];
    Lock QueueLock;
    char m_padTail[0x58];
};

template <>
bool DICommandQueue::AddCommand_NTS<DICommand_FillRect>(const DICommand_FillRect& src) {
    void* mem = allocCommandFromPage(static_cast<unsigned int>(sizeof(DICommand_FillRect)), &QueueLock);
    if (mem) {
        ::new (mem) DICommand_FillRect(src);
        return true;
    }
    return false;
}

}
}
}   // namespace f4m_1422d15e0
