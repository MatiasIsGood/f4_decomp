// src/f4staging/f4blk_1421e0000_6_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1421e6820
namespace f4m_1421e6820 {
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
    T Width() const { return this->x2 - this->x1; }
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
    virtual double GetWidth() const;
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

// src: PC_PDB_2019 0x1421e6820
double DisplayObjectBase::GetWidth() const
{
    Render::Rect<float> bounds;
    if (pRenNode && pRenNode->Has3D()) {
        bounds = GetBoundsIn3D();
    } else {
        const DisplayMethods* methods = *reinterpret_cast<const DisplayMethods* const*>(this);
        bounds = (this->*methods->GetBounds)((this->*methods->GetMatrix)());
    }
    return floor(double(bounds.Width()) + DAT_142c68000) * DAT_142d46b20;
}
}
}



}   // namespace f4m_1421e6820
