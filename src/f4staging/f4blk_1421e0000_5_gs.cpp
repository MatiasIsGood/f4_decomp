// src/f4staging/f4blk_1421e0000_5_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1421e57f0
namespace f4m_1421e57f0 {
namespace Scaleform {
namespace Render {
template <class T> class Point {
public:
    T x, y;
    Point() {}
    Point(const Point& p) : x(p.x), y(p.y) {}
    Point& operator=(const Point& other) {
        x = other.x;
        y = other.y;
        return *this;
    }
};
template <class T> class Point3 {
public:
    T x, y, z;
    Point3(T x_, T y_, T z_) : x(x_), y(y_), z(z_) {}
};
template <class T> class RectData {
public:
    T x1, y1, x2, y2;
};
template <class T> class Rect : public RectData<T> {
public:
    Rect(const Rect& r) { this->x1 = r.x1; this->y1 = r.y1; this->x2 = r.x2; this->y2 = r.y2; }
    Rect(T x, T y, T width, T height) {
        this->x1 = x;
        this->y1 = y;
        this->x2 = x + width;
        this->y2 = y + height;
    }
};
template <class T> class Matrix2x4;
}
}

extern const Scaleform::Render::Matrix2x4<float> DAT_1436d4300;

namespace Scaleform {
namespace GFx {
struct DisplayMethods;
class DisplayObjectBase {
public:
    const DisplayMethods* methods;
    unsigned char weakSupportState[16];
    const void* logVTable;
    void* pASRoot;
    unsigned Id;
    int Depth;
    unsigned CreateFrame;
    DisplayObjectBase* pParent;

    Render::Rect<float> GetBoundsIn3D() const;
    Render::Point<float> Local3DToGlobal(const Render::Point3<float>&) const;
    Render::Point<float> GlobalToLocal(const Render::Point<float>&) const;
};
struct DisplayMethods {
    void* beforeGetBounds[61];
    Render::Rect<float> (DisplayObjectBase::*GetBounds)(const Render::Matrix2x4<float>&) const;
};

// src: PC_PDB_2019 0x1421e57f0
Render::Rect<float> DisplayObjectBase::GetBoundsIn3D() const
{
    const Render::Rect<float>& r = (this->*methods->GetBounds)(DAT_1436d4300);
    const Render::Point<float>& global1 = Local3DToGlobal(Render::Point3<float>(r.x1, r.y1, 0));
    const Render::Point<float>& global2 = Local3DToGlobal(Render::Point3<float>(r.x2, r.y2, 0));
    Render::Point<float> p1, p2;
    if (pParent) {
        p1 = pParent->GlobalToLocal(global1);
        p2 = pParent->GlobalToLocal(global2);
    } else {
        p1.y = global1.y;
        p1.x = global1.x;
        p2.y = global2.y;
        p2.x = global2.x;
    }
    return Render::Rect<float>(p1.x, p1.y, p2.x - p1.x, p2.y - p1.y);
}
}
}



}   // namespace f4m_1421e57f0

// @f4 0x1421e5c80
namespace f4m_1421e5c80 {
extern const double DAT_142c68000;
extern const double DAT_142d46b20;

namespace Scaleform {
namespace Render {
template<class T> class RectData {
public:
    T x1, y1, x2, y2;
};
template<class T> class Rect : public RectData<T> {
public:
    Rect& operator=(const Rect& other) {
        this->x1 = other.x1;
        this->y1 = other.y1;
        this->x2 = other.x2;
        this->y2 = other.y2;
        return *this;
    }
    T Height() const { return this->y2 - this->y1; }
};
template<class T> class Matrix2x4;

namespace ContextImpl {
struct Entry {
    Entry* prev;
    Entry* next;
    void* native;
    void* renderer;
    Entry* parent;
    Entry* propagatePrev;
    Entry* propagateNext;
};
struct EntryData {
    virtual ~EntryData();
    unsigned short type;
    unsigned short flags;
};
struct EntryPage;
struct SnapshotPage {
    SnapshotPage* prev;
    SnapshotPage* next;
    EntryPage* entryPage;
    SnapshotPage* olderSnapshotPage;
    SnapshotPage* newerSnapshotPage;
    EntryData* data[72];
};
struct EntryPage {
    EntryPage* prev;
    EntryPage* next;
    unsigned useCount;
    void* snapshot;
    SnapshotPage* snapshotPage;
    SnapshotPage* displaySnapshotPage;
    SnapshotPage* tempPage;
    Entry entries[72];
};
}
class TreeNode : public ContextImpl::Entry {
public:
    bool Has3D() const {
        using namespace ContextImpl;
        const EntryPage* page = reinterpret_cast<const EntryPage*>(
            reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
        unsigned index = static_cast<unsigned>(static_cast<const Entry*>(this) - page->entries);
        return ((page->snapshotPage->data[index]->flags >> 9) & 1) != 0;
    }
};
}
namespace GFx {
class DisplayObjectBase {
public:
    virtual double GetHeight() const;
    Render::Rect<float> GetBoundsIn3D() const;
    unsigned char weakSupportState[16];
    const void* logVTable;
    void* pASRoot;
    unsigned Id;
    int Depth;
    unsigned CreateFrame;
    DisplayObjectBase* pParent;
    float LastHitTestX, LastHitTestY;
    Render::TreeNode* pRenNode;
};

struct DisplayMethods {
    void* beforeGetMatrix[2];
    const Render::Matrix2x4<float>& (DisplayObjectBase::*GetMatrix)() const;
    void* beforeGetBounds[58];
    Render::Rect<float> (DisplayObjectBase::*GetBounds)(
        const Render::Matrix2x4<float>&) const;
};

static_assert(sizeof(Render::Rect<float>) == 16, "Unexpected rectangle layout");
static_assert(sizeof(Render::ContextImpl::Entry) == 56, "Unexpected entry stride");

// src: PC_PDB_2019 0x1421e5c80
double DisplayObjectBase::GetHeight() const
{
    Render::Rect<float> bounds;
    if (pRenNode && pRenNode->Has3D()) {
        bounds = GetBoundsIn3D();
    } else {
        const DisplayMethods* methods = *reinterpret_cast<const DisplayMethods* const*>(this);
        bounds = (this->*methods->GetBounds)((this->*methods->GetMatrix)());
    }
    return floor(double(bounds.Height()) + DAT_142c68000) * DAT_142d46b20;
}
}
}
}   // namespace f4m_1421e5c80
