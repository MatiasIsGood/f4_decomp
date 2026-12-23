// src/f4staging/f4blk_142240000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14224b6d0
namespace f4m_14224b6d0 {
// src: PC_PDB_2019 0x14224b6d0
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

// Scaleform::GFx::AS3::Traits::~Traits: the class-trait base destructor the
// destructor below chains to (the class trait base has no shared header yet).
extern void FUN_14206e3c0(void* pThis);

// A reference-counted AVM2 object. The collector flags and the count share the
// 32-bit field at 0x20; the count occupies its low 22 bits.
template <unsigned Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3FFFFF) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    unsigned char reserved_00[0x20]; // 0x00: collector state
    mutable unsigned RefCount;       // 0x20
};

// A reference to an AVM2 object. The low bit of the stored pointer marks a
// reference that does not own the object.
class Ref
{
public:
    Ref() : pObject(0) {}

    ~Ref()
    {
        RefCountBaseGC<328>* p = pObject;
        if (p)
        {
            if (reinterpret_cast<uintptr_t>(p) & 1)
                pObject = reinterpret_cast<RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(p) - 1);
            else
                p->Release();
        }
    }

private:
    RefCountBaseGC<328>* pObject;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace ClassTraits
{
namespace fl
{

// Base of the class traits of a package: its destructor is the trait base
// destroyer above.
class Traits
{
public:
    ~Traits() { FUN_14206e3c0(this); }
};

// Base of every AVM2 class trait of a package.
class Object : public Traits
{
public:
    unsigned char reserved_00[0xc8]; // 0x00: class-trait bookkeeping
    Ref pClass;                      // 0xc8
};

} // namespace fl
} // namespace ClassTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace ClassTraits
{
namespace fl_display
{

class SWFVersion : public fl::Object
{
public:
    ~SWFVersion();
};

SWFVersion::~SWFVersion()
{
}

} // namespace fl_display
} // namespace ClassTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14224b6d0

// @f4 0x14224bb70
namespace f4m_14224bb70 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    void* vftable;
    uint64_t pad08[3];
    mutable uint32_t RefCount;

    void Release() const {
        if ((RefCount & 0x3fffff) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;
};

template <typename T>
class SPtr {
public:
    T* pObject;

    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

class Traits {
public:
    virtual ~Traits();
    uint64_t pad08[24];
};

namespace ClassTraits {
namespace fl_display {

class DisplayObjectContainer : public Traits {
public:
    SPtr<RefCountBaseGC<328>> pMember;
};

class __declspec(novtable) Sprite : public DisplayObjectContainer {
public:
    virtual ~Sprite();
};

// src: PC_PDB_2019 0x14224bb70
Sprite::~Sprite() {}

}  // namespace fl_display
}  // namespace ClassTraits
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14224bb70
