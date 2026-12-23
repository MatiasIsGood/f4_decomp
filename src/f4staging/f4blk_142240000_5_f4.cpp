// src/f4staging/f4blk_142240000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142245a70
namespace f4m_142245a70 {
// src: PC_PDB_2019 0x142245a70

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;
class VM;

namespace Instances { namespace fl_display { class BitmapData; } }
namespace Instances { namespace fl_geom { class Rectangle; class Point; } }

struct TypeInfo { };

extern TypeInfo DAT_142f09120;

void FUN_1420c6890(Value* value);

class Value
{
public:
    Value() : Flags(0), Bonus(0) {}

    ~Value()
    {
        int kind = Flags & 0x1f;
        if (kind > 9)
        {
            bool isWeakRef = (Flags >> 9) & 1;
            if (isWeakRef)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    unsigned long Flags;
    unsigned long Unused;
    unsigned long long Bonus;
    union VU
    {
        void*              Obj;
        long long          Int;
        double             Num;
        unsigned long long Words[2];
    } value;

private:
    void ReleaseWeakRef();
};

class VM
{
public:
    unsigned char Reserved[0xa8];
    bool HandleException;
};

namespace Impl
{
    void CoerceInternal(VM& vm, const TypeInfo& typeInfo, Value& out, const Value& in);
}

template <class T1, class T2>
struct DefArgs2
{
    T1 Arg1;
    T2 Arg2;
};

template <class T1, class T2, class T3>
struct DefArgs3 : public DefArgs2<T1, T2>
{
    T3 Arg3;
};

template <class T1, class T2, class T3>
class UnboxArgV2
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv,
               const DefArgs2<T2, T3>& da);

protected:
    VM* pVM;
    Value* pResult;
    T1 Result;
    T2 Arg1;
    T3 Arg2;
};

typedef Instances::fl_display::BitmapData* BitmapDataPtr;
typedef Instances::fl_geom::Rectangle* RectanglePtr;
typedef Instances::fl_geom::Point* PointPtr;
typedef DefArgs3<BitmapDataPtr, RectanglePtr, PointPtr> BitmapDefArgs;

template <class T1, class T2, class T3, class T4>
class UnboxArgV3 : public UnboxArgV2<T1, T2, T3>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv,
               const DefArgs3<T2, T3, T4>& da);

    T4 Arg3;
};

template <class T1, class T2, class T3, class T4>
UnboxArgV3<T1, T2, T3, T4>::UnboxArgV3(VM& vm, Value& result, unsigned int argc,
                                       const Value* argv, const DefArgs3<T2, T3, T4>& da)
    : UnboxArgV2<T1, T2, T3>(vm, result, argc, argv, da), Arg3(da.Arg3)
{
    if (!vm.HandleException && argc > 2)
    {
        Value converted;
        Impl::CoerceInternal(vm, DAT_142f09120, converted, argv[2]);
        Arg3 = (T4)converted.value.Obj;
    }
}

template class UnboxArgV3<long, BitmapDataPtr, RectanglePtr, PointPtr>;

}}}
}   // namespace f4m_142245a70
