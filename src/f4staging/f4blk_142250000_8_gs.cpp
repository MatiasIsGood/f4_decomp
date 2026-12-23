// src/f4staging/f4blk_142250000_8_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142258230
namespace f4m_142258230 {
namespace Scaleform {
namespace Render {

// src: PC_PDB_2019 0x1422d8660
template <class T>
class Rect {
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point {
public:
    Point(T x, T y) : x(x), y(y) {}

    T x, y;
};

class DrawableImage {
public:
    enum ChannelBits { Red = 1, Green = 2, Blue = 4, Alpha = 8 };

    void CopyChannel(DrawableImage* source, const Rect<long>& sourceRect,
                     const Point<long>& destPoint, ChannelBits sourceChannel,
                     ChannelBits destChannel);
};

} // namespace Render

namespace GFx {

class ASStringManager;

// src: PC_PDB_2019 0x1421aca00
struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;

    void ReleaseNode();

    // src: PC_PDB_2019 0x1420c65c0
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

// src: Reasoned string handle layout from the error message's reference release.
class ASString {
public:
    ~ASString() { pNode->Release(); }

private:
    ASStringNode* pNode;
};

namespace AS3 {

class Value;
class VM;

// src: Reasoned object layout from the object and traits references.
template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC {
public:
    virtual ~RefCountBaseGC();

    unsigned RefCount;
    unsigned RootIndex;
    RefCountCollector<Stat>* pCollector;
    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrev;
};

class Traits : public RefCountBaseGC<328> {
public:
    const Traits* pParent;
    void* pTypeInfo;
    void* pConstructor;
    void* pNamespace;
    void* pName;
    void* pSlots;
    void* pVTable;
    void* pInterfaces;
    unsigned SlotCount;
    unsigned Flags;
    void* pClass;
    void* pInstanceTraits;
    VM* pVM;
};

// src: PC_PDB_2019 0x14205fb80
class VM {
public:
    enum ErrorID {
        eNullArgumentError = 2007,
        eInvalidBitmapData = 2015
    };

    class Error {
    public:
        Error(ErrorID errorId, VM& vm);

    private:
        ErrorID Id;
        ASString Message;
    };

    // Q14: ActionScript exceptions are recorded by the VM.
    void FUN_1420d83e0(const Error& error) throw();

    // src: Reasoned name for reporting a VM error by ID.
    void ThrowError(ErrorID errorId)
    {
        FUN_1420d83e0(Error(errorId, *this));
    }
};

// src: PC_PDB_2019 0x142061e40
class Object : public RefCountBaseGC<328> {
public:
    VM& GetVM() const { return *pTraits->pVM; }

private:
    class UserDataHolder;

    Traits* pTraits;
    void* pDynamicSlots;
    UserDataHolder* pUserData;
};

namespace Instances {
namespace fl {

// src: PC_PDB_2019 0x142166f40
class Object : public AS3::Object {};

} // namespace fl

namespace fl_geom {

// src: PC_PDB_2019 0x142258230
class Rectangle : public fl::Object {
public:
    double height;
    double width;
    double x;
    double y;
};

class Point : public fl::Object {
public:
    double x;
    double y;
};

} // namespace fl_geom

namespace fl_display {

// src: PC_PDB_2019 0x142258230
class BitmapData : public fl::Object {
public:
    void copyChannel(const Value& result, BitmapData* sourceBitmapData,
                     fl_geom::Rectangle* sourceRect, fl_geom::Point* destPoint,
                     unsigned long sourceChannel, unsigned long destChannel);
    Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bitmapData);
};

// src: PC_PDB_2019 0x142258230
void BitmapData::copyChannel(const Value&, BitmapData* sourceBitmapData,
                             fl_geom::Rectangle* sourceRect, fl_geom::Point* destPoint,
                             unsigned long sourceChannel, unsigned long destChannel)
{
    if (!sourceBitmapData) {
        VM& vm = GetVM();
        vm.FUN_1420d83e0(VM::Error(VM::eNullArgumentError, vm));
        return;
    }
    if (!sourceRect) {
        VM& vm = GetVM();
        vm.FUN_1420d83e0(VM::Error(VM::eNullArgumentError, vm));
        return;
    }
    if (!destPoint) {
        return GetVM().ThrowError(VM::eNullArgumentError);
    }

    const fl_geom::Point& destination = *destPoint;
    Render::DrawableImage* dest = getDrawableImageFromBitmapData(this);
    Render::DrawableImage* source = getDrawableImageFromBitmapData(sourceBitmapData);
    if (dest && source) {
        const Render::Point<long> point(static_cast<long>(destination.x),
                                        static_cast<long>(destination.y));
        Render::Rect<long> rect = {
            static_cast<long>(sourceRect->x), static_cast<long>(sourceRect->y),
            static_cast<long>(sourceRect->x + sourceRect->width),
            static_cast<long>(sourceRect->y + sourceRect->height)
        };
        dest->CopyChannel(
            source, rect,
            point,
            static_cast<Render::DrawableImage::ChannelBits>(sourceChannel),
            static_cast<Render::DrawableImage::ChannelBits>(destChannel));
    } else {
        GetVM().ThrowError(VM::eInvalidBitmapData);
    }
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142258230
