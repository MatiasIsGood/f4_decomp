// src/f4staging/f4blk_1422d0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x1422d6030
namespace f4m_1422d6030 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_ColorTransform;
}
}

// src: reasoned name; PC_PDB_2019 names this address DICommand_SourceRectImpl<DICommand_ColorTransform>::~DICommand_SourceRectImpl() like another copy, so it carries its address
void DestroyDICommandSourceRectImpl_ColorTransform_1422d6030(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>* command)
{
    command->~DICommand_SourceRectImpl();
}
}   // namespace f4m_1422d6030

// @f4 0x1422d6070
namespace f4m_1422d6070 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl();
};

struct DICommand_CopyChannel;

// src: PC_PDB_2019 0x1422d6070
template <>
DICommand_SourceRectImpl<DICommand_CopyChannel>::~DICommand_SourceRectImpl()
{
}
}
}
}   // namespace f4m_1422d6070

// @f4 0x1422d60b0
namespace f4m_1422d60b0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_CopyChannel;
}
}

// src: reasoned name; PC_PDB_2019 names this address DICommand_SourceRectImpl<DICommand_CopyChannel>::~DICommand_SourceRectImpl() like another copy, so it carries its address
void DestroyDICommandSourceRectImpl_CopyChannel_1422d60b0(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>* command)
{
    command->~DICommand_SourceRectImpl();
}
}   // namespace f4m_1422d60b0

// @f4 0x1422d60f0
namespace f4m_1422d60f0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl();
};

struct DICommand_Merge;

// src: PC_PDB_2019 0x1422d60f0
template <>
DICommand_SourceRectImpl<DICommand_Merge>::~DICommand_SourceRectImpl()
{
}
}
}
}   // namespace f4m_1422d60f0

// @f4 0x1422d6130
namespace f4m_1422d6130 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Merge;
}
}

// src: reasoned name; PC_PDB_2019 names this address DICommand_SourceRectImpl<DICommand_Merge>::~DICommand_SourceRectImpl() like another copy, so it carries its address
void DestroyDICommandSourceRectImpl_Merge_1422d6130(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>* command)
{
    command->~DICommand_SourceRectImpl();
}
}   // namespace f4m_1422d6130

// @f4 0x1422d6170
namespace f4m_1422d6170 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl();
};

struct DICommand_Scroll;

// src: PC_PDB_2019 0x1422d6170
template <>
DICommand_SourceRectImpl<DICommand_Scroll>::~DICommand_SourceRectImpl()
{
}
}
}
}   // namespace f4m_1422d6170

// @f4 0x1422d61b0
namespace f4m_1422d61b0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Scroll;
}
}

// src: reasoned name; PC_PDB_2019 names this address DICommand_SourceRectImpl<DICommand_Scroll>::~DICommand_SourceRectImpl() like another copy, so it carries its address
void DestroyDICommandSourceRectImpl_Scroll_1422d61b0(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>* command)
{
    command->~DICommand_SourceRectImpl();
}
}   // namespace f4m_1422d61b0

// @f4 0x1422d61f0
namespace f4m_1422d61f0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl();
};

struct DICommand_Threshold;

// src: PC_PDB_2019 0x1422d61f0
template <>
DICommand_SourceRectImpl<DICommand_Threshold>::~DICommand_SourceRectImpl()
{
}
}
}
}   // namespace f4m_1422d61f0

// @f4 0x1422d6340
namespace f4m_1422d6340 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_ColorTransform : DICommand_SourceRectImpl<DICommand_ColorTransform>
{
    ~DICommand_ColorTransform();
};

// src: PC_PDB_2019 0x1422d6340
DICommand_ColorTransform::~DICommand_ColorTransform()
{
}
}
}
}   // namespace f4m_1422d6340

// @f4 0x1422d63d0
namespace f4m_1422d63d0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_CopyChannel : DICommand_SourceRectImpl<DICommand_CopyChannel>
{
    ~DICommand_CopyChannel();
};

// src: PC_PDB_2019 0x1422d63d0
DICommand_CopyChannel::~DICommand_CopyChannel()
{
}
}
}
}   // namespace f4m_1422d63d0

// @f4 0x1422d6560
namespace f4m_1422d6560 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Merge : DICommand_SourceRectImpl<DICommand_Merge>
{
    ~DICommand_Merge();
};

// src: PC_PDB_2019 0x1422d6560
DICommand_Merge::~DICommand_Merge()
{
}
}
}
}   // namespace f4m_1422d6560

// @f4 0x1422d65a0
namespace f4m_1422d65a0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Merge : DICommand_SourceRectImpl<DICommand_Merge>
{
};
}
}

// src: reasoned name; PC_PDB_2019 names this address DICommand_Merge::~DICommand_Merge() like another copy, so it carries its address
void DestroyDICommand_Merge_1422d65a0(Scaleform::Render::DICommand_Merge* command)
{
    command->~DICommand_Merge();
}
}   // namespace f4m_1422d65a0

// @f4 0x1422d6690
namespace f4m_1422d6690 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Scroll : DICommand_SourceRectImpl<DICommand_Scroll>
{
    ~DICommand_Scroll();
};

// src: PC_PDB_2019 0x1422d6690
DICommand_Scroll::~DICommand_Scroll()
{
}
}
}
}   // namespace f4m_1422d6690

// @f4 0x1422d66d0
namespace f4m_1422d66d0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Scroll : DICommand_SourceRectImpl<DICommand_Scroll>
{
};
}
}

// src: reasoned name; PC_PDB_2019 names this address DICommand_Scroll::~DICommand_Scroll() like another copy, so it carries its address
void DestroyDICommand_Scroll_1422d66d0(Scaleform::Render::DICommand_Scroll* command)
{
    command->~DICommand_Scroll();
}
}   // namespace f4m_1422d66d0

// @f4 0x1422d6750
namespace f4m_1422d6750 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Threshold : DICommand_SourceRectImpl<DICommand_Threshold>
{
    ~DICommand_Threshold();
};

// src: PC_PDB_2019 0x1422d6750
DICommand_Threshold::~DICommand_Threshold()
{
}
}
}
}   // namespace f4m_1422d6750

// @f4 0x1422d6790
namespace f4m_1422d6790 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Threshold : DICommand_SourceRectImpl<DICommand_Threshold>
{
};
}
}

// src: reasoned name; PC_PDB_2019 names this address DICommand_Threshold::~DICommand_Threshold() like another copy, so it carries its address
void DestroyDICommand_Threshold_1422d6790(Scaleform::Render::DICommand_Threshold* command)
{
    command->~DICommand_Threshold();
}
}   // namespace f4m_1422d6790

// @f4 0x1422d67e0
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1422d67e0 {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::DrawableImage vftable (no symbol-map name)
extern const void* const DAT_142ee69f0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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
        virtual void Free(void* p);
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
        void AddRef();
        void Release();
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        volatile T Value;
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        C* operator->() const { return this->Value; }
        operator C*() const { return this->Value; }
    };

    template <class C>
    class Ptr
    {
    public:
        ~Ptr() { if (pObject) pObject->Release(); }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    class Lock
    {
    public:
        void DoLock() { ::EnterCriticalSection(&cs); }
        void Unlock() { ::LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        CRITICAL_SECTION cs;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        class ImageUpdateSync;
        template <class T>
        class Matrix2x4;
        class TextureManager;
        class HAL;
        class Renderer2D;

        enum FenceType
        {
            FenceType_Vertex,
            FenceType_Fragment
        };

        class FenceImpl
        {
        public:
            bool IsPending(FenceType waitType) const;
            void WaitFence(FenceType waitType) const;
        };

        class Fence
        {
        public:
            void Release();

            bool IsPending(FenceType waitType) const
            {
                if (!HasData)
                    return false;
                return pImpl ? pImpl->IsPending(waitType) : false;
            }
            void WaitFence(FenceType waitType) const
            {
                if (!HasData)
                    return;
                if (pImpl)
                    pImpl->WaitFence(waitType);
            }

            FenceImpl* pImpl;
            unsigned short RefCount;
            bool HasData;
        };

        class Palette
        {
        public:
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    DAT_146577eb0->Free(this);
            }

            volatile long RefCount;
        };

        class RenderTarget
        {
        public:
            virtual ~RenderTarget();
            virtual void AddRef();
            virtual void Release();
        };

        class Texture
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
            virtual void ImageUpdated();
        };

        enum ImageFormat
        {
            Image_None
        };

        template <class T>
        class Size
        {
        public:
            T Width, Height;
        };

        class ImageBase : public RefCountImplCore
        {
        public:
            virtual void AddRef();
            virtual void Release();
        };

        class Image : public ImageBase
        {
        public:
            virtual ~Image();

            AtomicPtr<Texture> pTexture;
            ImageUpdateSync* pUpdateSync;
            Matrix2x4<float>* pInverseMatrix;
        };

        struct ImagePlane
        {
            unsigned long Width;
            unsigned long Height;
            UPInt Pitch;
            UPInt DataSize;
            unsigned char* pData;
        };

        class ImageData
        {
        public:
            ~ImageData() { freePlanes(); }

        private:
            void freePlanes();

        public:
            ImageFormat Format;
            unsigned int Use;
            unsigned char Flags;
            unsigned char LevelCount;
            unsigned short RawPlaneCount;
            ImagePlane* pPlanes;
            Ptr<Palette> pPalette;
            ImagePlane Plane0;
        };

        struct Interfaces
        {
            Interfaces() : pTextureManager(0), pHAL(0), pRenderer2D(0), RenderThreadID(0) {}

            void SetUnset(const Interfaces& src)
            {
                if (src.pTextureManager)
                    pTextureManager = src.pTextureManager;
                if (src.pHAL)
                    pHAL = src.pHAL;
                if (src.pRenderer2D)
                    pRenderer2D = src.pRenderer2D;
                if (src.RenderThreadID)
                    RenderThreadID = src.RenderThreadID;
            }

            TextureManager* pTextureManager;
            HAL* pHAL;
            Renderer2D* pRenderer2D;
            UPInt RenderThreadID;
        };

        class ThreadCommandQueue
        {
        public:
            virtual ~ThreadCommandQueue();
            virtual void PushThreadCommand(void* command);
            virtual void GetRenderInterfaces(Interfaces* p);
        };

        class DICommandQueue : public RefCountVImpl
        {
        public:
            char Pad10[0x60];
            Lock QueueLock;
        };

        class DrawableImageContext : public RefCountVImpl
        {
        public:
            void GetRenderInterfaces(Interfaces* rifs)
            {
                pRTCommandQueue->GetRenderInterfaces(rifs);
                rifs->SetUnset(RenderInterfaces);
            }

            char Pad10[0x140];
            ThreadCommandQueue* pRTCommandQueue;
            char Pad158[0x48];
            Interfaces RenderInterfaces;
        };

        class SF_NOVTABLE DrawableImage : public Image, public ListNode<DrawableImage>
        {
        public:
            enum DrawableImageStateFlags
            {
                DIState_CPUDirty = 0x01,
                DIState_GPUDirty = 0x02
            };

            ~DrawableImage();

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
        };

        // src: PC_PDB_2019 0x1422d67e0
        DrawableImage::~DrawableImage()
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142ee69f0;

            Interfaces rifs;
            pContext->GetRenderInterfaces(&rifs);

            if (DrawableImageState & (DIState_CPUDirty | DIState_GPUDirty))
            {
                Lock::Locker lock(&pQueue->QueueLock);
                if ((DrawableImageState & (DIState_CPUDirty | DIState_GPUDirty)) && pTexture)
                {
                    pTexture->ImageUpdated();
                    DrawableImageState &= ~(DIState_CPUDirty | DIState_GPUDirty);
                }
            }

            if (pFence && pFence->IsPending(FenceType_Fragment))
                pFence->WaitFence(FenceType_Fragment);
        }
    }
}
}   // namespace f4m_1422d67e0
#pragma pop_macro("SF_NOVTABLE")
