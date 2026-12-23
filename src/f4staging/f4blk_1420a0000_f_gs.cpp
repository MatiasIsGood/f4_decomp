// src/f4staging/f4blk_1420a0000_f_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1420af350
namespace f4m_1420af350 {
namespace Scaleform {
class MemoryHeap;
class ArrayDefaultPolicy { size_t capacity; };
template<class T, int Stat, class Policy> class ArrayLH {
    T* data;
    size_t size;
    Policy policy;
};

namespace Render {
template<class T> class Matrix2x4Data {
public:
    T M[2][4];
};

template<class T> class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4()
    {
        _mm_store_ps(this->M[0], _mm_setr_ps(1, 0, 0, 0));
        _mm_store_ps(this->M[1], _mm_setr_ps(0, 1, 0, 0));
    }

    Matrix2x4& operator=(const Matrix2x4& m)
    {
        this->M[0][0] = m.M[0][0];
        this->M[0][1] = m.M[0][1];
        this->M[0][2] = m.M[0][2];
        this->M[0][3] = m.M[0][3];
        this->M[1][0] = m.M[1][0];
        this->M[1][1] = m.M[1][1];
        this->M[1][2] = m.M[1][2];
        this->M[1][3] = m.M[1][3];
        return *this;
    }
};
}

namespace GFx {
class DisplayObjectBase {
public:
    void GetWorldMatrix(Render::Matrix2x4<float>* matrix) const;
};

namespace AS3 {
template<int Stat> class RefCountBaseGC {
    uintptr_t collectorAndGeneration;
    RefCountBaseGC* next;
    RefCountBaseGC* previous;
    mutable unsigned countFlags;
public:
    virtual ~RefCountBaseGC();
};
class GASRefCountBase : public RefCountBaseGC<328> {};
class AbsoluteIndex { intptr_t index; };
class Slots {
    struct Pair;
    struct NameIndexTable;
    size_t inheritedSlotCount;
    const Slots* parent;
    ArrayLH<Pair, 332, ArrayDefaultPolicy> entries;
    NameIndexTable* nameIndex;
};

enum BuiltinTraitsType { traitsDisplayObject = 17, traitsDisplayObjectEnd = 29 };
class Traits : public GASRefCountBase, public Slots {
    AbsoluteIndex firstOwnSlot;
    AbsoluteIndex nextValueSlot;
    unsigned memSize;
    uintptr_t flags;
    BuiltinTraitsType builtinType;
public:
    bool IsDisplayObject() const
    {
        return unsigned(builtinType - traitsDisplayObject) < traitsDisplayObjectEnd - traitsDisplayObject &&
               (static_cast<unsigned char>(~(static_cast<unsigned char>(flags) >> 5)) & 1);
    }
};
class Object : public GASRefCountBase {
    Traits* traits;
public:
    const Traits& GetTraits() const { return *traits; }
};
namespace Instances { namespace fl_display {
class DisplayObject : public Object {
public:
    GFx::DisplayObjectBase* GetDisplayObject() const
    {
        return *reinterpret_cast<GFx::DisplayObjectBase* const*>(reinterpret_cast<const char*>(this) + 0x60);
    }
};
}}
}

class Value {
public:
    class ObjectInterface {
    public:
        bool GetWorldMatrix(void* pdata, Render::Matrix2x4<float>* pmat) const;
    };
};

// src: PC_PDB_2019 0x1420af350
bool Value::ObjectInterface::GetWorldMatrix(void* pdata, Render::Matrix2x4<float>* pmat) const
{
    AS3::Instances::fl_display::DisplayObject* object = static_cast<AS3::Instances::fl_display::DisplayObject*>(pdata);
    if (!object->GetTraits().IsDisplayObject())
        return false;

    __declspec(align(16)) Render::Matrix2x4<float> m;
    object->GetDisplayObject()->GetWorldMatrix(&m);
    m.M[0][3] *= 0.05f;
    m.M[1][3] *= 0.05f;
    *pmat = m;
    return true;
}
}
}
}   // namespace f4m_1420af350
