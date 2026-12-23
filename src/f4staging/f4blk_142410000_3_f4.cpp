// src/f4staging/f4blk_142410000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142413290
namespace f4m_142413290 {
// src: PC_PDB_2019 0x142413290

// MouseEventEx instance vtable.
extern "C" const char DAT_142f178e0[];

namespace Scaleform
{

template <class T>
class Pickable
{
    T* pV;
public:
    Pickable() : pV(0) { }
    explicit Pickable(T* p) : pV(p) { }
    Pickable(const Pickable& other) : pV(other.pV) { }
};

namespace GFx
{
namespace AS3
{

class Traits
{
public:
    void* Alloc() const;
};

namespace Instances
{
namespace fl_gfx
{
class MouseEventEx;
}
}

namespace InstanceTraits
{

class Traits : public Scaleform::GFx::AS3::Traits
{
};

namespace fl_gfx
{
class MouseEventEx : public Traits
{
public:
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx> MakeInstance(MouseEventEx& t);
};
}

}

namespace Instances
{

namespace fl_events
{

class MouseEvent
{
protected:
    const void* vfptr;   // 0x00
    void* unk08;         // 0x08
    void* unk10;         // 0x10
    void* unk18;         // 0x18
    void* unk20;         // 0x20
    void* unk28;         // 0x28
    void* unk30;         // 0x30
    void* unk38;         // 0x38
    void* unk40;         // 0x40
    void* unk48;         // 0x48
    void* unk50;         // 0x50
    void* unk58;         // 0x58
    void* unk60;         // 0x60
    void* unk68;         // 0x68
    void* unk70;         // 0x70
    void* unk78;         // 0x78
    void* unk80;         // 0x80

    explicit MouseEvent(Scaleform::GFx::AS3::InstanceTraits::Traits& t);
};

}

namespace fl_gfx
{

class MouseEventEx : public fl_events::MouseEvent
{
public:
    void* unk88;         // 0x88
    unsigned unk90;      // 0x90

    explicit MouseEventEx(Scaleform::GFx::AS3::InstanceTraits::Traits& t)
        : fl_events::MouseEvent(t)
    {
        vfptr = DAT_142f178e0;
        unk88 = 0;
        unk90 = 0;
    }
};

}

}

}
}
}

Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx>
Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseEventEx::MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseEventEx& t)
{
    Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx* p =
        (Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx*)t.Alloc();
    if (p)
        new (p) Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx(t);
    return Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx>(p);
}
}   // namespace f4m_142413290
