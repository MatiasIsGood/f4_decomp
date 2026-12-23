// src/f4staging/f4blk_1423d0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423d00d0
namespace f4m_1423d00d0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Object;
class Value;
namespace Classes { namespace fl_geom { class Point; } }
extern const char DAT_142eb3c50[];
void FUN_1420c6890(Value* v) throw();

class Value
{
public:
    enum { kKindMask = 0x1f };
    enum { kNumber = 4 };

    Value(double n) throw() : Flags(kNumber)
    {
        Bonus.pWeak = 0;
        value.NumberValue = n;
    }
    ~Value() throw()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }

private:
    void ReleaseWeakRef() throw();

public:
    unsigned long Flags;
    union { void* pWeak; unsigned long long raw; } Bonus;
    union { double NumberValue; void* VObj; } value;
    void* extra;
};

template <class T>
class SPtr
{
public:
    T* pObject;
};

class CheckResult
{
public:
    bool Result;
};

class VM
{
public:
    friend class Classes::fl_geom::Point;
private:
    CheckResult constructBuiltinObject(SPtr<Object>& obj, const char* className, unsigned int argc, const Value* argv);
};

class ClassTraits
{
public:
    char pad00[0x80];
    VM* pVM;                            // 0x80
    VM& GetVM() { return *pVM; }
};

namespace Instances { namespace fl_geom {
class Point
{
public:
    char pad00[0x40];
    double x;                           // 0x40
    double y;                           // 0x48
};
} }

class Class
{
public:
    char pad00[0x28];
    ClassTraits* pTraits;               // 0x28
};

namespace Classes { namespace fl_geom {

class Point : public Class
{
public:
    void interpolate(SPtr<Instances::fl_geom::Point>& result, Instances::fl_geom::Point* pt1, Instances::fl_geom::Point* pt2, double f);
};

// src: PC_PDB_2019 0x1423d00d0
void Point::interpolate(SPtr<Instances::fl_geom::Point>& result, Instances::fl_geom::Point* pt1, Instances::fl_geom::Point* pt2, double f)
{
    Value args[2] = { Value((pt1->x - pt2->x) * f + pt2->x), Value((pt1->y - pt2->y) * f + pt2->y) };
    pTraits->GetVM().constructBuiltinObject((SPtr<Object>&)result, DAT_142eb3c50, 2, args);
}

} }

} } }
}   // namespace f4m_1423d00d0

// @f4 0x1423d0470
namespace f4m_1423d0470 {
// src: PC_PDB_2019 0x1423d0470 (Scaleform/GFx/AS3/Obj/Geom/AS3_Obj_Geom_All.cpp)
// Rectangle::intersects: throws a null-pointer error for a missing argument; otherwise true when both rectangles
// are non-empty and overlap (edges touching counts).

namespace Scaleform {
namespace GFx {

// src: Scaleform SDK (ASStringNode, reduced)
class ASStringNode
{
public:
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;          // 00
    void* pManager;             // 08
    ASStringNode* pNextAlloc;   // 10
    unsigned int RefCount;      // 18
};

// src: Scaleform SDK (ASString, reduced)
class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

// src: PC_PDB_2019 (AS3::VM, the members used here)
class VM
{
public:
    enum ErrorID
    {
        eNullPointerError = 1009
    };

    // src: Scaleform SDK (VM::Error)
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int ID;              // 00
        ASString Message;    // 08
    };

    void ThrowUninitializedError(const Error& e);
};

namespace InstanceTraits {

// src: Scaleform SDK (InstanceTraits::Traits, the VM reference)
class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    void* pVtable;             // 00
    void* pRCCRaw;             // 08
    void* pPrev;               // 10
    void* pNext;               // 18
    unsigned RefCount;         // 20
    void* pParent;             // 28
    void* pConstructor;        // 30
    void* pScope;              // 38
    void* pFile;               // 40
    void* pName;               // 48
    void* pNamespace;          // 50
    void* pSlots;              // 58
    void* pMethods;            // 60
    void* pVTable;             // 68
    void* pFirstOwnSlot;       // 70
    void* pMemSize;            // 78
    VM* pVM;                   // 80
};

} // namespace InstanceTraits

namespace Instances {
namespace fl {

// src: Scaleform SDK (Instances::fl::Object, the traits pointer)
class Object
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    void* pVtable;                     // 00
    void* pRCCRaw;                     // 08
    void* pPrev;                       // 10
    void* pNext;                       // 18
    unsigned RefCount;                 // 20
    InstanceTraits::Traits* pTraits;   // 28
    void* pDynAttrs;                   // 30
    void* pDynAttrsTail;               // 38
};

} // namespace fl

namespace fl_geom {

// src: PC_PDB_2019 (Instances::fl_geom::Rectangle)
class Rectangle : public fl::Object
{
public:
    void intersects(bool& result, Rectangle* toIntersect);

    double height;   // 40
    double width;    // 48
    double x;        // 50
    double y;        // 58
};

// src: PC_PDB_2019 0x1423d0470
void Rectangle::intersects(bool& result, Rectangle* toIntersect)
{
    if (!toIntersect)
        return GetVM().ThrowUninitializedError(VM::Error(VM::eNullPointerError, GetVM()));

    if (toIntersect->width <= 0 || toIntersect->height <= 0 || width <= 0 || height <= 0)
    {
        result = false;
        return;
    }
    if (y + height >= toIntersect->y && toIntersect->y + toIntersect->height >= y &&
        toIntersect->x + toIntersect->width >= x && x + width >= toIntersect->x)
        result = true;
    else
        result = false;
}

} // namespace fl_geom
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423d0470
