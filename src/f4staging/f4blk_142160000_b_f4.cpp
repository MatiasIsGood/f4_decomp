// src/f4staging/f4blk_142160000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14216b070
namespace f4m_14216b070 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace ClassTraits {
namespace fl {
class Namespace;
}
}

template <int Stat>
class RefCountBaseGC {
    friend class ClassTraits::fl::Namespace;
public:
    uint8_t pad00[0x20];
    uint32_t RefCount;

private:
    void ReleaseInternal() const;
};

class Traits {
public:
    uint8_t pad08[0xc0];
    RefCountBaseGC<328>* ITraits;

    virtual ~Traits();
};

namespace ClassTraits {
namespace fl {

class __declspec(novtable) Namespace : public Traits {
public:
    virtual ~Namespace();
};

// src: PC_PDB_2019 0x14216b070
Namespace::~Namespace() {
    RefCountBaseGC<328>* p = ITraits;
    if (p) {
        if ((reinterpret_cast<uintptr_t>(p) & 1) != 0) {
            ITraits = reinterpret_cast<RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(p) - 1);
            return;
        }
        if ((p->RefCount & 0x3fffff) != 0) {
            --p->RefCount;
            p->ReleaseInternal();
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14216b070

// @f4 0x14216b4e0
namespace f4m_14216b4e0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    void Release() const {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    uint8_t pad00[0x20];
    mutable uint32_t RefCount;
};

template <class T>
class SPtr {
public:
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
    }

    T* pObject;
};

class Traits {
public:
    virtual ~Traits();

    uint8_t pad08[0xc0];
};

namespace InstanceTraits {

class Traits : public RefCountBaseGC<328> {};

} // namespace InstanceTraits

namespace ClassTraits {

class Traits : public AS3::Traits {
public:
    SPtr<InstanceTraits::Traits> ITraits;
};

namespace fl {

class Object : public ClassTraits::Traits {};

class __declspec(novtable) RegExp : public Object {
public:
    virtual ~RegExp();
};

// src: PC_PDB_2019 0x14216b4e0
RegExp::~RegExp() {}

} // namespace fl
} // namespace ClassTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14216b4e0

// @f4 0x14216bfc0
namespace f4m_14216bfc0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    void Release() const {
        if ((RefCount & 0x3fffff) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    uint8_t pad[0x20];
    mutable uint32_t RefCount;
};

template <typename T>
class SPtr {
public:
    ~SPtr() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<T*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }

    T* pObject;
};

class Traits {
public:
    virtual ~Traits();

    uint8_t pad[0xc0];
};

namespace ClassTraits {

class Traits : public AS3::Traits {
public:
    SPtr<RefCountBaseGC<328>> ITraits;
};

namespace fl {

class Object : public ClassTraits::Traits {
};

class __declspec(novtable) int_ : public Object {
public:
    virtual ~int_();
};

// src: PC_PDB_2019 0x14216bfc0
int_::~int_() {
}

} // namespace fl
} // namespace ClassTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14216bfc0
