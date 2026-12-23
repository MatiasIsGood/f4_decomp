// src/f4staging/f4blk_142250000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422530c0
namespace f4m_1422530c0 {
// src: PC_PDB_2019 0x1422530c0

extern void* DAT_142edc3e0;  // Instances::fl_display::LoaderInfo vtable

namespace Scaleform {

template <class T>
class Pickable {
public:
    explicit Pickable(T* p) : pV(p) {}
    T* pV;
};

namespace GFx {
namespace AS3 {

class VMAppDomain {
public:
    void AddRef() { RefCount = (RefCount + 1) & ~0x70400000u; }
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

class VM {
public:
    VMAppDomain& GetFrameAppDomain() const;
};

class Traits {
public:
    void* Alloc() const;
    VM& GetVM() const { return *pVM; }
    uint8_t unk00[0x80];
    VM* pVM;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {};
namespace fl_events {
class EventDispatcher : public InstanceTraits::Traits {};
}
namespace fl_display {
class LoaderInfo : public fl_events::EventDispatcher {};
}
}

namespace Instances {
namespace fl_events {
class EventDispatcher {
protected:
    EventDispatcher(InstanceTraits::Traits& t);
public:
    void* vtable;
    uint8_t unk08[0x20];
    AS3::Traits* pTraits;
    uint8_t unk30[0x28];
};
}
namespace fl_display {
class LoaderInfo : public fl_events::EventDispatcher {
public:
    LoaderInfo(InstanceTraits::Traits& t)
        : fl_events::EventDispatcher(t)
    {
        vtable = &DAT_142edc3e0;
        ContentDispObj = 0;
        LoaderObj = 0;
        Bytes = 0;
        AppDomain = &pTraits->GetVM().GetFrameAppDomain();
        if (AppDomain)
            AppDomain->AddRef();
    }

    void* ContentDispObj;
    void* LoaderObj;
    void* Bytes;
    VMAppDomain* AppDomain;
};
}
}

namespace InstanceTraits {
namespace fl_display {

Pickable<Instances::fl_display::LoaderInfo> MakeInstance(LoaderInfo& t)
{
    return Pickable<Instances::fl_display::LoaderInfo>(new (t.Alloc()) Instances::fl_display::LoaderInfo(t));
}

}
}

}
}
}
}   // namespace f4m_1422530c0
