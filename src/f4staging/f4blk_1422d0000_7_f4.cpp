// src/f4staging/f4blk_1422d0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422d7160
namespace f4m_1422d7160 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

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

struct DICommand_ApplyFilter;
}
}

// src: PC_PDB_2019 0x1422d7160 (DICommand_SourceRectImpl<DICommand_ApplyFilter>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>* DICommand_SourceRectImpl_ApplyFilter_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7160

// @f4 0x1422d71c0
namespace f4m_1422d71c0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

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

// src: PC_PDB_2019 0x1422d71c0 (DICommand_SourceRectImpl<DICommand_ColorTransform>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>* DICommand_SourceRectImpl_ColorTransform_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d71c0

// @f4 0x1422d7220
namespace f4m_1422d7220 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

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

struct DICommand_Compare;
}
}

// src: PC_PDB_2019 0x1422d7220 (DICommand_SourceRectImpl<DICommand_Compare>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>* DICommand_SourceRectImpl_Compare_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7220

// @f4 0x1422d7280
namespace f4m_1422d7280 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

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

// src: PC_PDB_2019 0x1422d7280 (DICommand_SourceRectImpl<DICommand_CopyChannel>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>* DICommand_SourceRectImpl_CopyChannel_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7280

// @f4 0x1422d72e0
namespace f4m_1422d72e0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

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

struct DICommand_CopyPixels;
}
}

// src: PC_PDB_2019 0x1422d72e0 (DICommand_SourceRectImpl<DICommand_CopyPixels>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>* DICommand_SourceRectImpl_CopyPixels_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d72e0

// @f4 0x1422d7340
namespace f4m_1422d7340 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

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

// src: PC_PDB_2019 0x1422d7340 (DICommand_SourceRectImpl<DICommand_Merge>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>* DICommand_SourceRectImpl_Merge_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7340

// @f4 0x1422d73a0
namespace f4m_1422d73a0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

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

struct DICommand_PaletteMap;
}
}

// src: PC_PDB_2019 0x1422d73a0 (DICommand_SourceRectImpl<DICommand_PaletteMap>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>* DICommand_SourceRectImpl_PaletteMap_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d73a0

// @f4 0x1422d7400
namespace f4m_1422d7400 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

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

// src: PC_PDB_2019 0x1422d7400 (DICommand_SourceRectImpl<DICommand_Scroll>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>* DICommand_SourceRectImpl_Scroll_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7400

// @f4 0x1422d7460
namespace f4m_1422d7460 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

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

struct DICommand_Threshold;
}
}

// src: PC_PDB_2019 0x1422d7460 (DICommand_SourceRectImpl<DICommand_Threshold>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>* DICommand_SourceRectImpl_Threshold_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7460

// @f4 0x1422d7640
namespace f4m_1422d7640 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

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
};
}
}

// src: PC_PDB_2019 0x1422d7640 (DICommand_ColorTransform::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_ColorTransform* DICommand_ColorTransform_ScalarDeletingDestructor(Scaleform::Render::DICommand_ColorTransform* command, unsigned int flags)
{
    command->~DICommand_ColorTransform();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7640

// @f4 0x1422d7710
namespace f4m_1422d7710 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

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
};
}
}

// src: PC_PDB_2019 0x1422d7710 (DICommand_CopyChannel::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_CopyChannel* DICommand_CopyChannel_ScalarDeletingDestructor(Scaleform::Render::DICommand_CopyChannel* command, unsigned int flags)
{
    command->~DICommand_CopyChannel();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7710

// @f4 0x1422d7a60
namespace f4m_1422d7a60 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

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

template <class C, class B>
struct DICommandImpl : B
{
};

// Further fields are trivially destructible.
struct DICommand_HitTest : DICommandImpl<DICommand_HitTest, DICommand>
{
    Ptr<Image> SecondImage;
};
}
}

// src: PC_PDB_2019 0x1422d7a60 (DICommand_HitTest::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_HitTest* DICommand_HitTest_ScalarDeletingDestructor(Scaleform::Render::DICommand_HitTest* command, unsigned int flags)
{
    command->~DICommand_HitTest();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7a60

// @f4 0x1422d7ac0
namespace f4m_1422d7ac0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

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

// src: PC_PDB_2019 0x1422d7ac0 (DICommand_Merge::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_Merge* DICommand_Merge_ScalarDeletingDestructor(Scaleform::Render::DICommand_Merge* command, unsigned int flags)
{
    command->~DICommand_Merge();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7ac0

// @f4 0x1422d7bf0
namespace f4m_1422d7bf0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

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

template <class C, class B>
struct DICommandImpl : B
{
};

// Further fields are trivially destructible.
struct DICommand_PixelDissolve : DICommandImpl<DICommand_PixelDissolve, DICommand>
{
    Ptr<DrawableImage> pSource;
};
}
}

// src: PC_PDB_2019 0x1422d7bf0 (DICommand_PixelDissolve::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_PixelDissolve* DICommand_PixelDissolve_ScalarDeletingDestructor(Scaleform::Render::DICommand_PixelDissolve* command, unsigned int flags)
{
    command->~DICommand_PixelDissolve();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7bf0

// @f4 0x1422d7c50
namespace f4m_1422d7c50 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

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

// src: PC_PDB_2019 0x1422d7c50 (DICommand_Scroll::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_Scroll* DICommand_Scroll_ScalarDeletingDestructor(Scaleform::Render::DICommand_Scroll* command, unsigned int flags)
{
    command->~DICommand_Scroll();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7c50

// @f4 0x1422d7d50
namespace f4m_1422d7d50 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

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
}
}

// src: PC_PDB_2019 0x1422d7d50 (DICommand_SourceRect::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRect* DICommand_SourceRect_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRect* command, unsigned int flags)
{
    command->~DICommand_SourceRect();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7d50

// @f4 0x1422d7db0
namespace f4m_1422d7db0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

void FreeDefaultAlignedAllocation(void* memory);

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

// src: PC_PDB_2019 0x1422d7db0 (DICommand_Threshold::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_Threshold* DICommand_Threshold_ScalarDeletingDestructor(Scaleform::Render::DICommand_Threshold* command, unsigned int flags)
{
    command->~DICommand_Threshold();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace f4m_1422d7db0

// @f4 0x1422d7f40
namespace f4m_1422d7f40 {
// src: PC_PDB_2019 0x1422d7f40
struct CRITICAL_SECTION_1422d7f40 { char data[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_1422d7f40* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_1422d7f40* cs);

namespace Scaleform {

class Mutex
{
public:
    CRITICAL_SECTION_1422d7f40 cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* m) : pMutex(m) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
    };
};

template <class T, int SID> struct AllocatorLH {};
struct ArrayDefaultPolicy
{
    unsigned __int64 Capacity;
    unsigned __int64 GetCapacity() const { return Capacity; }
};

template <class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    void PushBack(const T& val)
    {
        ResizeNoConstruct(this, Size + 1);
        ::new (&Data[Size - 1]) T(val);
    }
};

namespace Render {

class TreeRoot;

class DrawableImageContext
{
public:
    char pad[0x158];
    Mutex KillListLock;   // +0x158
    ArrayDataBase<TreeRoot*, AllocatorLH<TreeRoot*, 2>, ArrayDefaultPolicy> TreeRootKillList; // +0x180

    void AddTreeRootToKillList(TreeRoot* proot);
};

void DrawableImageContext::AddTreeRootToKillList(TreeRoot* proot)
{
    Mutex::Locker lock(&KillListLock);
    TreeRootKillList.PushBack(proot);
}

} }
}   // namespace f4m_1422d7f40
