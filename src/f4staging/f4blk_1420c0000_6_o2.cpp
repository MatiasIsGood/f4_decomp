// src/f4staging/f4blk_1420c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <new>

// @f4 0x1420c6020
namespace f4m_1420c6020 {
// src: PC_PDB_2019 0x1420c6020

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c6020(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c6020

// @f4 0x1420c6050
namespace f4m_1420c6050 {
// src: PC_PDB_2019 0x1420c6050

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c6050(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c6050

// @f4 0x1420c6080
namespace f4m_1420c6080 {
// src: PC_PDB_2019 0x1420c6080

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c6080(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c6080

// @f4 0x1420c60b0
namespace f4m_1420c60b0 {
// src: PC_PDB_2019 0x1420c60b0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c60b0(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c60b0

// @f4 0x1420c60e0
namespace f4m_1420c60e0 {
// src: PC_PDB_2019 0x1420c60e0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c60e0(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c60e0

// @f4 0x1420c6110
namespace f4m_1420c6110 {
// src: PC_PDB_2019 0x1420c6110

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c6110(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c6110

// @f4 0x1420c6140
namespace f4m_1420c6140 {
// src: PC_PDB_2019 0x1420c6140

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c6140(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c6140

// @f4 0x1420c6170
namespace f4m_1420c6170 {
// src: PC_PDB_2019 0x1420c6170

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c6170(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c6170

// @f4 0x1420c61a0
namespace f4m_1420c61a0 {
// src: PC_PDB_2019 0x1420c61a0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c61a0(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c61a0

// @f4 0x1420c61d0
namespace f4m_1420c61d0 {
// src: PC_PDB_2019 0x1420c61d0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c61d0(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c61d0

// @f4 0x1420c6200
namespace f4m_1420c6200 {
// src: PC_PDB_2019 0x1420c6200

namespace Scaleform { namespace GFx { namespace AS3 {

template<class T> class SPtr;

// Base of the garbage-collected reference counted objects: the header fields the
// reference count lives in sit at 0x20, after the vtable and the base bookkeeping.
template<int N> class RefCountBaseGC
{
    template<class T> friend class SPtr;

public:
    uint8_t  Reserved[0x20];  // 0x00 vtable, interfaces and flags
    uint32_t RefCount;        // 0x20 reference count, low 22 bits

private:
    void ReleaseInternal() const;
};

namespace Instances { namespace fl_utils {

class Timer : public RefCountBaseGC<328>
{
};

}}

// Smart pointer owning one reference to a garbage-collected object.
template<class T> class SPtr
{
    T* pObject;  // 0x00

private:
    void Release();
};

template<class T> void SPtr<T>::Release()
{
    T* pObjectRef = pObject;
    if (!pObjectRef)
        return;
    // A parked reference keeps the tag bit set in the stored pointer.
    if ((uintptr_t)pObjectRef & 1)
    {
        pObject = (T*)((uintptr_t)pObjectRef - 1);
        return;
    }
    if (!(pObjectRef->RefCount & 0x3FFFFF))
        return;
    --pObjectRef->RefCount;
    pObjectRef->ReleaseInternal();
}

template class SPtr<Instances::fl_utils::Timer>;

}}}
}   // namespace f4m_1420c6200

// @f4 0x1420c6230
namespace f4m_1420c6230 {
// src: PC_PDB_2019 0x1420c6230

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c6230(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c6230

// @f4 0x1420c6260
namespace f4m_1420c6260 {
// src: PC_PDB_2019 0x1420c6260

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c6260(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c6260

// @f4 0x1420c6290
namespace f4m_1420c6290 {
// src: PC_PDB_2019 0x1420c6290

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c6290(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c6290

// @f4 0x1420c62c0
namespace f4m_1420c62c0 {
// src: PC_PDB_2019 0x1420c62c0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c62c0(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c62c0

// @f4 0x1420c62f0
namespace f4m_1420c62f0 {
// src: PC_PDB_2019 0x1420c62f0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c62f0(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c62f0

// @f4 0x1420c6320
namespace f4m_1420c6320 {
// src: PC_PDB_2019 0x1420c6320

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c6320(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c6320

// @f4 0x1420c6350
namespace f4m_1420c6350 {
// src: PC_PDB_2019 0x1420c6350

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c6350(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c6350

// @f4 0x1420c6380
namespace f4m_1420c6380 {
// src: PC_PDB_2019 0x1420c6380

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c6380(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c6380

// @f4 0x1420c63b0
namespace f4m_1420c63b0 {
// src: PC_PDB_2019 0x1420c63b0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c63b0(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c63b0

// @f4 0x1420c63e0
namespace f4m_1420c63e0 {
// src: PC_PDB_2019 0x1420c63e0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c63e0(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c63e0

// @f4 0x1420c6410
namespace f4m_1420c6410 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk00, unk08, unk10, unk18;
public:
    uint32_t RefCount;   // 20
};
class Object : public RefCountBaseGC<328> {};
template <class T> class Pickable { public: Pickable(T* p) : pV(p) {} T* GetPtr() const { return pV; } T* pV; };
template <class T>
class SPtr {
public:
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() { Release(); }
    SPtr& operator=(const Pickable<T>& v) {
        if (v.GetPtr() != pObject) {
            Release();
            pObject = v.GetPtr();
        }
        return *this;
    }
    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* pObject;
private:
    void Release();
    void ReleaseImpl() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
};
namespace ClassTraits { namespace fl_vec { class Vector_double : public RefCountBaseGC<328> {}; } }
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420c6410
template <>
void SPtr<ClassTraits::fl_vec::Vector_double>::Release() {
    ReleaseImpl();
}
}   // namespace f4m_1420c6410

// @f4 0x1420c6440
namespace f4m_1420c6440 {
// src: PC_PDB_2019 0x1420c6440

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c6440(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c6440

// @f4 0x1420c6470
namespace f4m_1420c6470 {
// src: PC_PDB_2019 0x1420c6470

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c6470(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c6470

// @f4 0x1420c64a0
namespace f4m_1420c64a0 {
// src: PC_PDB_2019 0x1420c64a0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c64a0(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c64a0

// @f4 0x1420c64d0
namespace f4m_1420c64d0 {
// src: PC_PDB_2019 0x1420c64d0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c64d0(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c64d0

// @f4 0x1420c6500
namespace f4m_1420c6500 {
// src: PC_PDB_2019 0x1420c6500

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c6500(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c6500

// @f4 0x1420c6530
namespace f4m_1420c6530 {
// src: PC_PDB_2019 0x1420c6530

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c6530(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c6530

// @f4 0x1420c6560
namespace f4m_1420c6560 {
// src: PC_PDB_2019 0x1420c6560

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c6560(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c6560

// @f4 0x1420c6590
namespace f4m_1420c6590 {
// src: PC_PDB_2019 0x1420c6590

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c6590(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c6590

// @f4 0x1420c65c0
namespace f4m_1420c65c0 {
struct Counter_1420c65c0
{
    char pad00[0x18];
    int count;
};

void FUN_1421aca00(Counter_1420c65c0* self);

void FUN_1420c65c0(Counter_1420c65c0* self)
{
    if (--self->count == 0)
        FUN_1421aca00(self);
}
}   // namespace f4m_1420c65c0

// @f4 0x1420c65d0
namespace f4m_1420c65d0 {
struct RefCounted_1420c65d0
{
    uint64_t unk00;
    uint64_t refCount;
};

void FUN_142141350(RefCounted_1420c65d0* object);

void FUN_1420c65d0(RefCounted_1420c65d0* object)
{
    if (--object->refCount == 0)
        FUN_142141350(object);
}
}   // namespace f4m_1420c65d0

// @f4 0x1420c65e0
namespace f4m_1420c65e0 {
namespace Scaleform {
namespace GFx {

class Resource {
public:
    virtual ~Resource();
    char pad[0x18];
    void Release();
};

class ImageResource : public Resource {
public:
    class ImageDelegate {
    public:
        virtual ~ImageDelegate();
        virtual void Release();
    };
    ImageDelegate Delegate;
};

// src: PC_PDB_2019 0x1420c65e0
void ImageResource::ImageDelegate::Release() {
    reinterpret_cast<ImageResource*>(reinterpret_cast<char*>(this) - offsetof(ImageResource, Delegate))->Release();
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420c65e0

// @f4 0x1420c65f0
namespace f4m_1420c65f0 {
struct RefCounted_1420c65f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;   
};

void FUN_1420c6790(RefCounted_1420c65f0* object);

void FUN_1420c65f0(uint64_t* handle)
{
    uint64_t value = *handle;
    if (value == 0)
        return;

    uint64_t masked = value & 0xfffffffffffffff9;
    if (masked & 1)
    {
        uint64_t low = (uint32_t)*handle & 6;
        *handle = low - 1 + masked;
        return;
    }

    RefCounted_1420c65f0* object = (RefCounted_1420c65f0*)masked;
    uint32_t count = object->refCount;
    if ((count & 0x3fffff) == 0)
        return;

    object->refCount = count - 1;
    FUN_1420c6790(object);
}
}   // namespace f4m_1420c65f0

// @f4 0x1420c6630
namespace f4m_1420c6630 {
struct MemoryManager_1420ce500;

struct RefCounted_1420c6630
{
    int32_t refCount;
};

struct ItemHolder_1420c6630
{
    uint32_t flags;
    uint32_t unk04;
    RefCounted_1420c6630* item;
    void* unk10;
    void* unk18;
};

struct ScrapItemManager_1420c6630
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60(void* owner) = 0;
};

extern MemoryManager_1420ce500* DAT_146577eb0;
extern "C" void FUN_1420c6890(ItemHolder_1420c6630* holder);

void FUN_1420c6630(ItemHolder_1420c6630* holder)
{
    uint32_t flags = holder->flags;
    int32_t low = (int32_t)(flags & 0x1f);
    if (low <= 9)
        return;

    if (((uint8_t)(flags >> 9) & 1) != 0)
    {
        RefCounted_1420c6630* item = holder->item;
        if (--item->refCount == 0)
            (*reinterpret_cast<ScrapItemManager_1420c6630**>(&DAT_146577eb0))->unk60(item);

        holder->item = 0;
        holder->flags &= 0xfffffde0;
        holder->unk10 = 0;
        holder->unk18 = 0;
    }
    else
    {
        return FUN_1420c6890(holder);
    }
}
}   // namespace f4m_1420c6630

// @f4 0x1420c66d0
namespace f4m_1420c66d0 {
struct RefCounted_1420c65f0;
void FUN_1420c6790(RefCounted_1420c65f0*);

struct RefCounted_1420c66d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

struct Holder_1420c66d0
{
    uint64_t unk00;
    uintptr_t ptr;
    uint64_t unk10;
};

void FUN_1420c66d0(Holder_1420c66d0* holder)
{
    uintptr_t value = holder->ptr;
    if (value != 0)
    {
        if (value & 1)
        {
            holder->ptr = value - 1;
        }
        else
        {
            RefCounted_1420c66d0* object = (RefCounted_1420c66d0*)value;
            uint32_t count = object->refCount;
            if ((count & 0x3fffff) != 0)
            {
                object->refCount = count - 1;
                FUN_1420c6790((RefCounted_1420c65f0*)object);
            }
        }
        holder->ptr = 0;
    }
    holder->unk10 = 0;
}
}   // namespace f4m_1420c66d0

// @f4 0x1420c6730
namespace f4m_1420c6730 {
extern void FUN_14207f5b0(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);
extern void FUN_1420c7750(uint64_t, uint64_t);

void FUN_1420c6730(uint64_t argument1,int64_t *argument2)
{
  int *value1;
  int64_t value2;

  value2 = *argument2;
  value1 = (int *)(value2 + 0x20);
  *value1 = *value1 + -1;
  if ((*(uint32_t *)(value2 + 0x20) & 0x3fffff) == 0) {
    FUN_1420c7750((uint64_t)(argument1), (uint64_t)(*argument2));
    *(uint32_t *)(*argument2 + 0x20) = *(uint32_t *)(*argument2 + 0x20) | 0x800000;
    FUN_14207f5b0((uint64_t)(argument1), (uint64_t)(*argument2));
    return;
  }
  FUN_1420c6790((uint64_t)(*argument2));
  return;
}
}   // namespace f4m_1420c6730

// @f4 0x1420c6890
namespace f4m_1420c6890 {
struct ASStringNode {
    uint8_t ucPad00[0x18];
    int32_t iRefCount;
};

struct RefCountBaseGC {
    uint8_t ucPad00[0x20];
    uint32_t uiRefCount;
};

void FUN_1421aca00(ASStringNode* apNode);
void FUN_1420c6790(const RefCountBaseGC* apObj);

struct AS3Value {
    uint32_t uiFlags;
    uint8_t ucPad04[0x0c];
    union {
        ASStringNode* pStringNode;
        RefCountBaseGC* pObject;
        uintptr_t uiObject1;
    };
    union {
        RefCountBaseGC* pObject2;
        uintptr_t uiObject2;
    };

    void ReleaseGC(RefCountBaseGC* apObj) {
        if (apObj && (apObj->uiRefCount & 0x3fffff) != 0) {
            --apObj->uiRefCount;
            FUN_1420c6790(apObj);
        }
    }

    void FUN_1420c6890();
};

void AS3Value::FUN_1420c6890() {
    switch (static_cast<int32_t>(uiFlags & 0x1f)) {
    case 0x0a: {
        ASStringNode* pNode = pStringNode;
        if (--pNode->iRefCount == 0) {
            FUN_1421aca00(pNode);
        }
        break;
    }
    case 0x0b:
        if (uiObject1 & 1) {
            uiObject1 -= 1;
        } else {
            ReleaseGC(pObject);
        }
        break;
    case 0x0c:
        if (uiObject1 & 1) {
            uiObject1 -= 1;
        } else {
            ReleaseGC(pObject);
        }
        break;
    case 0x0d:
        if (uiObject1 & 1) {
            uiObject1 -= 1;
        } else {
            ReleaseGC(pObject);
        }
        break;
    case 0x0e:
        if (uiObject1 & 1) {
            uiObject1 -= 1;
        } else {
            ReleaseGC(pObject);
        }
        break;
    case 0x0f:
        if (uiObject1 & 1) {
            uiObject1 -= 1;
        } else {
            ReleaseGC(pObject);
        }
        break;
    case 0x10:
        if (uiObject2 & 1) {
            uiObject2 -= 1;
        } else {
            ReleaseGC(pObject2);
        }
        break;
    case 0x11:
        if (uiObject2 & 1) {
            uiObject2 -= 1;
        } else {
            ReleaseGC(pObject2);
        }
        break;
    default:
        break;
    }
}
}   // namespace f4m_1420c6890

// @f4 0x1420c6930
namespace f4m_1420c6930 {
// src: PC_PDB_2019 0x1420c6930

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            // An AS3 value: the flags, the bonus data and the value union.
            class Value
            {
            public:
                unsigned long Flags;
                unsigned __int64 Bonus;
                double value[2];
            };

            // A value stack: the current top and the base of the block.
            class VSBase
            {
            public:
                void ReleaseN(unsigned __int64 n);

            private:
                Value* pCurrent;
                Value* pStack;
            };

            // src: PC_PDB_2019 0x1420c6930
            void VSBase::ReleaseN(unsigned __int64 n)
            {
                pCurrent -= n;
            }
        }
    }
}
}   // namespace f4m_1420c6930

// @f4 0x1420c6940
namespace f4m_1420c6940 {
// Empty stub: returns immediately without touching any state.
void FUN_1420c6940() {
}
}   // namespace f4m_1420c6940

// @f4 0x1420c6950
namespace f4m_1420c6950 {
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (class and its first slots)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, void*) = 0;
    virtual void DestroyArena(size_t) = 0;
    virtual bool ArenaIsEmpty(size_t) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
    virtual void SetLimitHandler(void*) = 0;
    virtual void SetLimit(size_t) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t, const void*) = 0;
    virtual void* Alloc(size_t, size_t, const void*) = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void Free(void*) = 0;
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

// src: PDB 1.10.155 (Free)
class Memory
{
public:
    static void Free(void* memory) { DAT_146577eb0->Free(memory); }
};

// src: PDB 1.10.155 (class template and its delete operator)
template <int Tag>
class NewOverrideBase
{
public:
    static void operator delete(void* ptr) { Memory::Free(ptr); }
};

// src: PDB 1.10.155 (struct, member Capacity)
struct ArrayDefaultPolicy
{
    size_t Capacity;
};

// src: PDB 1.10.155 (struct template)
template <class ElemT, int Tag>
struct AllocatorDH
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataBase
{
    typedef ElemT ValueType;

    ElemT* Data;
    size_t Size;
    PolicyT Policy;
};

// src: PDB 1.10.155 (struct template, base, member pHeap)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataDH : public ArrayDataBase<ElemT, AllocT, PolicyT>
{
    void* pHeap;
};

// src: PDB 1.10.155 (class template, member Data, operator[], IsEmpty)
template <class DataT>
class ArrayBase
{
public:
    typedef typename DataT::ValueType ValueType;

    ValueType& operator[](size_t index) { return Data.Data[index]; }
    const ValueType& operator[](size_t index) const { return Data.Data[index]; }
    bool IsEmpty() const { return Data.Size == 0; }

    DataT Data;
};

// src: PDB 1.10.155 (class template, base)
template <class ElemT, int Tag, class PolicyT>
class ArrayDH : public ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >
{
};

namespace Alg
{
// src: PDB 1.10.155 (function template Max; it takes its two arguments by value, as the library's does)
template <typename T>
__forceinline const T Max(const T a, const T b)
{
    return (b < a) ? a : b;
}
}

namespace GFx
{
class ASStringManager;

// src: PDB 1.10.155 (struct, members)
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

namespace AS3
{
template <int Id>
class RefCountCollector;

// src: PDB 1.10.155 (class template, base, member RefCount and the first three virtual slots); the collector links
// before the count are one gap
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
public:
    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();

private:
    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;
};

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

// src: PDB 1.10.155 (class, base)
class Object : public GASRefCountBase
{
public:
    unsigned char unknown028[0x20];
};

class Traits;

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Namespace : public GASRefCountBase
{
public:
    unsigned char unknown028[0x40];
};
}
}

// src: PDB 1.10.155 (class, base, members RefCount and pObject, Release): the proxy a weak value holds
class WeakProxy : public NewOverrideBase<328>
{
public:
    void Release() const
    {
        if (--RefCount == 0)
            delete this;
    }

    mutable int RefCount;
    GASRefCountBase* pObject;
};

// src: PDB 1.10.155 (class, member Index, the constructor from a number, Get)
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(unsigned __int64 v) : Index(v) {}

    unsigned __int64 Get() const { return Index; }

private:
    unsigned __int64 Index;
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructor, the destructor, the kind
// enumerators, GetKind, the reference helpers, Release, ReleaseInternal, ReleaseWeakRef)
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kThunk = 5,
        kMethodInd = 6,
        kVTableInd = 7,
        kInstanceTraits = 8,
        kClassTraits = 9,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction = 15,
        kThunkClosure = 16,
        kVTableIndClosure = 17
    };

    Value() : Flags(0), Bonus() {}

    ~Value() { Release(); }

    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        Extra() : pWeakProxy(0) {}

        WeakProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
    union V1U
    {
        ASStringNode* VStr;
        Object* VObj;
        Instances::fl::Namespace* VNs;
    };

    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };

    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    union VU
    {
        VU() {}

        double VNumber;
        VStruct VS;
    };

    // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
    void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }

    void ReleaseInternal();
    void ReleaseWeakRef();

    // the library declares Release force-inlined
    __forceinline void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x1420c6b30 (function name)
// @f4-second-body 0x1420c6b30
// The weak reference let go: the proxy's count drops and the value becomes undefined
// written after the Scaleform GFx 4.3 source
void Value::ReleaseWeakRef()
{
    Bonus.pWeakProxy->Release();

    Bonus.pWeakProxy = 0;
    value.VS._1.VObj = 0;
    value.VS._2.VObj = 0;

    SetWeakRef(false);
    SetKind(kUndefined);
}

// src: PDB 1.10.155 (class, members ReservedNum and pRF)
class VRFBase
{
public:
    unsigned short ReservedNum;
    Value* pRF;
};

// src: PDB 1.10.155 (class, base, struct Page, members from MaxReservedPageSize, ReleaseReserved)
class ValueRegisterFile : public VRFBase
{
public:
    // src: PDB 1.10.155 (struct, members, PopSize)
    struct Page
    {
        unsigned short CurrPos;
        unsigned short PageSize;
        unsigned short ReservedNum;
        Value* pCurrent;
        Page* pNext;
        Page* pPrev;
        Value Values[1];

        // the page's stack of reserved counts is kept after its values
        unsigned short PopSize()
        {
            return *(reinterpret_cast<const unsigned short*>(Values + PageSize) + --CurrPos);
        }
    };

    void ReleaseReserved(unsigned short n);

private:
    unsigned short MaxReservedPageSize;
    unsigned short MaxAllocatedPageSize;
    Page* pCurrentPage;
    Page* pReserved;
};

// Lets go n reserved values of the current frame; when the page's last reservation goes, the page is kept for later
// src: PC_PDB_2019 0x1420c6950 (function name, parameter name)
// written after the Scaleform GFx 4.3 source
void ValueRegisterFile::ReleaseReserved(unsigned short n)
{
    for (unsigned short slot = 0; slot < n; ++slot)
        pRF[slot].~Value();

    ReservedNum = ReservedNum - n;
    pRF -= pCurrentPage->PopSize();

    if (ReservedNum == 0 && pCurrentPage->pPrev)
    {
        MaxReservedPageSize = Alg::Max(pCurrentPage->PageSize, MaxReservedPageSize);

        Page* prev = pCurrentPage->pPrev;
        pCurrentPage->pPrev = 0;

        pCurrentPage->pNext = pReserved;
        pReserved = pCurrentPage;

        pCurrentPage = prev;
        pCurrentPage->pNext = 0;

        ReservedNum = pCurrentPage->ReservedNum;
        pRF = pCurrentPage->pCurrent;
    }
}

}
}
}
}   // namespace f4m_1420c6950

// @f4 0x1420c6a90
namespace f4m_1420c6a90 {
// src: PC_PDB_2019 0x1420c6a90

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value
{
public:
    union VU
    {
        void*          p;
        unsigned long long u[2];
    };
    union Extra
    {
        void*          p;
        unsigned long long u;
    };

    unsigned long Flags;    // +0x00
    Extra         Bonus;    // +0x08
    VU            value;    // +0x10

    Value& operator=(const Value& rhs)
    {
        Flags = rhs.Flags;
        Bonus = rhs.Bonus;
        value = rhs.value;
        return *this;
    }
};

class VSBase
{
public:
    Value* pTop;    // +0x00
    Value* pLimit;  // +0x08
};

class ValueStack : public VSBase
{
public:
    struct Page
    {
        unsigned short Count;    // +0x00
        unsigned short Unused0;  // +0x02
        unsigned int   Unused1;  // +0x04
        Value*         pLimit;   // +0x08
        Value*         pTop;     // +0x10
        Page*          pPrev;    // +0x18
        Page*          pNext;    // +0x20
        Value          Values[1];// +0x28
    };

    Page* pCurrentPage;  // +0x10
    Page* pReserved;     // +0x18

    void ReleaseReserved(Value* first);
};

void ValueStack::ReleaseReserved(Value* first)
{
    pCurrentPage->Count--;
    if (pCurrentPage->Count == 0 && pCurrentPage->pNext)
    {
        Page* pPage = pCurrentPage;
        Value* pOldTop = pTop;
        pCurrentPage = pPage->pNext;
        pCurrentPage->pPrev = 0;
        pTop = pCurrentPage->pTop;
        pLimit = pCurrentPage->pLimit;
        pPage->pPrev = pReserved;
        pReserved = pPage;

        Value* pSrc = pPage->Values;
        if (pSrc <= pOldTop)
        {
            do
            {
                if (++pTop)
                {
                    *pTop = *pSrc;
                    pSrc->Flags = 0;
                }
                ++pSrc;
            } while (pSrc <= pOldTop);
        }
    }
    else
    {
        pLimit = first;
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420c6a90

// @f4 0x1420c6b30
namespace f4m_1420c6b30 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(uint32_t* refCount);
};

extern Manager* DAT_146577eb0;

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    struct Extra
    {
        uint32_t* refCount;
    };

    struct VU
    {
        uint64_t unknown000;
        uint64_t unknown008;
    };

    void FUN_1420c6b30();

    unsigned long Flags;
    uint8_t unknown004[0x4];
    Extra Bonus;
    VU value;
};

} } }

void Scaleform::GFx::AS3::Value::FUN_1420c6b30()
{
    uint32_t* refCount = Bonus.refCount;
    if (--*refCount == 0)
    {
        DAT_146577eb0->unknown060(refCount);
    }
    Bonus.refCount = nullptr;
    value.unknown000 = 0;
    value.unknown008 = 0;
    Flags &= 0xfffffde0;
}
}   // namespace f4m_1420c6b30

// @f4 0x1420c6be0
namespace f4m_1420c6be0 {
struct Counter_1420c65c0;
struct RefCounted_1420c65f0;

struct RefCounted_1420c6be0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;          
};

struct Holder_1420c6be0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;            
};

struct Object_1420c6be0 {
    RefCounted_1420c6be0* object;
    Holder_1420c6be0* holder;
};

void FUN_142053f70(void* self, Object_1420c6be0* pair);
void FUN_1420c6790(RefCounted_1420c65f0*);
void FUN_1421aca00(Counter_1420c65c0*);

void FUN_1420c6be0(void* self, RefCounted_1420c6be0** objectPtr, Holder_1420c6be0* holder)
{
    RefCounted_1420c6be0* object = *objectPtr;
    ++object->refCount;

    Object_1420c6be0 pair;
    pair.object = object;
    pair.holder = holder;

    if (holder != 0)
        holder->flags = (holder->flags + 1) & 0x8fbfffff;

    FUN_142053f70(self, &pair);

    if (holder != 0 && (reinterpret_cast<uintptr_t>(holder) & 1) == 0)
    {
        uint32_t flags = holder->flags;
        if ((flags & 0x3fffff) != 0)
        {
            holder->flags = flags - 1;
            FUN_1420c6790((RefCounted_1420c65f0*)holder);
        }
    }

    if (--object->refCount == 0)
        FUN_1421aca00((Counter_1420c65c0*)object);
}
}   // namespace f4m_1420c6be0

// @f4 0x1420c6c60
namespace f4m_1420c6c60 {
struct Outer_1420c12a0;
void FUN_14210ecb0(Outer_1420c12a0*);

struct ListEntry_1420c6c60 {
    ListEntry_1420c6c60* next;
    uint64_t unk08;
    void* object;
};

struct ListOwner_1420c6c60 {
    uint8_t unk00[0x88];
    ListEntry_1420c6c60* buckets[1];
};

void FUN_1420c6c60(ListOwner_1420c6c60* owner, int index, void* object)
{
    ListEntry_1420c6c60* entry = owner->buckets[index * 3];
    while (entry != 0)
    {
        void* current = entry->object;
        if (current == object)
        {
            if (current != 0)
                FUN_14210ecb0((Outer_1420c12a0*)current);
            entry->object = 0;
        }
        entry = entry->next;
    }
}
}   // namespace f4m_1420c6c60

// @f4 0x1420c6cc0
namespace f4m_1420c6cc0 {
extern uint64_t FUN_1420c7240(uint64_t);

uint8_t FUN_1420c6cc0(int64_t argument1)
{
  uint8_t value1;

  if (*(char *)(argument1 + 10) == '\0') {
    value1 = (uint8_t)FUN_1420c7240((uint64_t)(*(uint64_t *)(argument1 + 0x198)));
    return value1;
  }
  return 0;
}
}   // namespace f4m_1420c6cc0

// @f4 0x1420c6ce0
namespace f4m_1420c6ce0 {
struct ArrayData
{
    uint64_t* elements;
    uint64_t count;
    uint64_t unknown010;
};

struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

extern Allocator* DAT_146577eb0;
extern void* FUN_142936d6e(void* destination, const void* source, uint64_t size);

void FUN_1420c6ce0(ArrayData* object, uint64_t index)
{
    uint64_t count = object->count;
    if (count == 1)
    {
        if ((object->unknown010 & ~1ull) > 0ull)
        {
            uint64_t* elements = object->elements;
            if (elements != NULL)
            {
                Allocator* allocator = DAT_146577eb0;
                allocator->unknown060(elements);
                object->elements = NULL;
            }
            object->unknown010 = 0;
        }
        object->count = 0;
    }
    else
    {
        uint64_t* elements = object->elements;
        FUN_142936d6e(elements + index, elements + index + 1, (count - index) * 8 - 8);
        --object->count;
    }
}
}   // namespace f4m_1420c6ce0

// @f4 0x1420c6d60
namespace f4m_1420c6d60 {
struct ArrayData
{
    uint64_t* elements;
    uint64_t count;
    uint64_t unknown010;
};

struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

extern Allocator* DAT_146577eb0;
extern void* FUN_142936d6e(void* destination, const void* source, uint64_t size);

void FUN_1420c6d60(ArrayData* object, uint64_t index)
{
    uint64_t count = object->count;
    if (count == 1)
    {
        if ((object->unknown010 & ~1ull) > 0ull)
        {
            uint64_t* elements = object->elements;
            if (elements != NULL)
            {
                Allocator* allocator = DAT_146577eb0;
                allocator->unknown060(elements);
                object->elements = NULL;
            }
            object->unknown010 = 0;
        }
        object->count = 0;
    }
    else
    {
        uint64_t* elements = object->elements;
        FUN_142936d6e(elements + index, elements + index + 1, (count - index) * 8 - 8);
        --object->count;
    }
}
}   // namespace f4m_1420c6d60

// @f4 0x1420c6de0
namespace f4m_1420c6de0 {
struct ArrayData
{
    uint64_t* elements;
    uint64_t count;
    uint64_t unknown010;
};

struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

extern Allocator* DAT_146577eb0;
extern void* FUN_142936d6e(void* destination, const void* source, uint64_t size);

void FUN_1420c6de0(ArrayData* object, uint64_t index)
{
    uint64_t count = object->count;
    if (count == 1)
    {
        if ((object->unknown010 & ~1ull) > 0ull)
        {
            uint64_t* elements = object->elements;
            if (elements != NULL)
            {
                Allocator* allocator = DAT_146577eb0;
                allocator->unknown060(elements);
                object->elements = NULL;
            }
            object->unknown010 = 0;
        }
        object->count = 0;
    }
    else
    {
        uint64_t* elements = object->elements;
        FUN_142936d6e(elements + index, elements + index + 1, (count - index) * 8 - 8);
        --object->count;
    }
}
}   // namespace f4m_1420c6de0

// @f4 0x1420c6e60
namespace f4m_1420c6e60 {
struct ArrayData
{
    uint64_t* elements;
    uint64_t count;
    uint64_t unknown010;
};

struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

extern Allocator* DAT_146577eb0;
extern void* FUN_142936d6e(void* destination, const void* source, uint64_t size);

void FUN_1420c6e60(ArrayData* object, uint64_t index)
{
    uint64_t count = object->count;
    if (count == 1)
    {
        if ((object->unknown010 & ~1ull) > 0ull)
        {
            uint64_t* elements = object->elements;
            if (elements != NULL)
            {
                Allocator* allocator = DAT_146577eb0;
                allocator->unknown060(elements);
                object->elements = NULL;
            }
            object->unknown010 = 0;
        }
        object->count = 0;
    }
    else
    {
        uint64_t* elements = object->elements;
        FUN_142936d6e(elements + index, elements + index + 1, (count - index) * 8 - 8);
        --object->count;
    }
}
}   // namespace f4m_1420c6e60

// @f4 0x1420c6ee0
namespace f4m_1420c6ee0 {
struct ArrayData
{
    uint64_t* elements;
    uint64_t count;
    uint64_t unknown010;
};

struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

extern Allocator* DAT_146577eb0;
extern void* FUN_142936d6e(void* destination, const void* source, uint64_t size);

void FUN_1420c6ee0(ArrayData* object, uint64_t index)
{
    uint64_t count = object->count;
    if (count == 1)
    {
        if ((object->unknown010 & ~1ull) > 0ull)
        {
            uint64_t* elements = object->elements;
            if (elements != NULL)
            {
                Allocator* allocator = DAT_146577eb0;
                allocator->unknown060(elements);
                object->elements = NULL;
            }
            object->unknown010 = 0;
        }
        object->count = 0;
    }
    else
    {
        uint64_t* elements = object->elements;
        FUN_142936d6e(elements + index, elements + index + 1, (count - index) * 8 - 8);
        --object->count;
    }
}
}   // namespace f4m_1420c6ee0

// @f4 0x1420c6f60
namespace f4m_1420c6f60 {
// src: PC_PDB_2019 0x1420c6f60 (declaration types; members are read and written at byte offsets)

void FUN_1420cb400(uint8_t*, uint8_t*, uint64_t);
void FUN_14210ecb0(uint8_t*);
void FUN_142936d6e(uint64_t, uint64_t, uint64_t);

void FUN_1420c6f60(uint8_t* self, uint64_t a1)
{
    if ((*(uint64_t*)(self + 0x8) == (uint64_t)1)) {
        FUN_1420cb400(self, self, (uint64_t)0);
        return;
    } else {
        if ((*(uint64_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)(self) + a1 * 8)) != (uint64_t)0)) {
            FUN_14210ecb0((uint8_t*)*(uint64_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)(self) + a1 * 8)));
        }
        FUN_142936d6e((*(uint64_t*)(self) + (a1 * (uint64_t)8)), ((*(uint64_t*)(self) + (a1 * (uint64_t)8)) + (uint64_t)8), (((*(uint64_t*)(self + 0x8) - a1) * (uint64_t)8) + 0xfffffffffffffff8ull));
        *(uint64_t*)(self + 0x8) = (*(uint64_t*)(self + 0x8) - (uint64_t)1);
        return;
    }
}
}   // namespace f4m_1420c6f60

// @f4 0x1420c6fd0
namespace f4m_1420c6fd0 {
// src: PC_PDB_2019 0x1420c6fd0 (declaration types; members are read and written at byte offsets)

void FUN_1420c6790(uint8_t*);
void FUN_1420cbb20(uint8_t*, uint8_t*, uint64_t);
void FUN_142936d6e(uint64_t, uint64_t, uint64_t);

void FUN_1420c6fd0(uint8_t* self, uint64_t a1)
{
    uint64_t t0;
    uint64_t t1;
    if ((*(uint64_t*)(self + 0x8) == (uint64_t)1)) {
        FUN_1420cbb20(self, self, (uint64_t)0);
        return;
    } else {
        t0 = *(uint64_t*)(self);
        t1 = *(uint64_t*)(((uint8_t*)(uint8_t*)t0 + a1 * 8));
        if ((t1 != (uint64_t)0)) {
            if (((uint8_t)((uint8_t)t1 & (uint8_t)0x1) != (uint8_t)0x0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)(t0 + (a1 * (uint64_t)8))) = (t1 + 0xffffffffffffffffull);
            } else {
                if (((*(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x20) & 0x3fffff) != 0)) {
                    *(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x20) = (*(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x20) - 1);
                    FUN_1420c6790((uint8_t*)t1);
                }
            }
        }
        FUN_142936d6e((*(uint64_t*)(self) + (a1 * (uint64_t)8)), ((*(uint64_t*)(self) + (a1 * (uint64_t)8)) + (uint64_t)8), (((*(uint64_t*)(self + 0x8) - a1) * (uint64_t)8) + 0xfffffffffffffff8ull));
        *(uint64_t*)(self + 0x8) = (*(uint64_t*)(self + 0x8) - (uint64_t)1);
        return;
    }
}
}   // namespace f4m_1420c6fd0
