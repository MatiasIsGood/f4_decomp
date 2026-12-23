// src/f4staging/f4blk_1420b0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420b4000
namespace f4m_1420b4000 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    enum KindType {
        kUndefined,
        kNull,
        kBoolean,
        kNumber,
        kString,
        kObject,
        kMethodInd
    };

    static bool IsMethodInd(KindType k);
};

// src: PC_PDB_2019 0x1420b4000
bool Value::IsMethodInd(KindType k)
{
    return k == kMethodInd;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420b4000

// @f4 0x1420b4010
namespace f4m_1420b4010 {
struct UnkObject_1420b4010 {
    uint8_t unk00[0xb8];
    uint32_t flags;   
};

uint32_t FUN_1420b4010(UnkObject_1420b4010* obj)
{
    return (obj->flags >> 12) & 1;
}
}   // namespace f4m_1420b4010

// @f4 0x1420b4020
namespace f4m_1420b4020 {
// src: PC_PDB_2019 0x1420b4020

// The mouse state is not part of the shared headers, so only what this accessor touches is
// declared here.

class MouseState
{
public:
    bool IsMouseMoved() const;

    unsigned char m_unk000[0x4c];  // 0x00

    unsigned char m_buttonState : 2;  // 0x4c: buttons held in this frame
    unsigned char m_mouseMoved : 1;   // 0x4c: pointer moved in this frame
    unsigned char m_rest : 5;         // 0x4c
};

bool MouseState::IsMouseMoved() const
{
    return m_mouseMoved;
}
}   // namespace f4m_1420b4020

// @f4 0x1420b4030
namespace f4m_1420b4030 {
// src: PC_PDB_2019 0x1420b4030

namespace Scaleform
{
template <typename T>
class WeakPtr
{
private:
    T* pObject;
};

template <typename T, int N, typename P>
class ArrayLH
{
private:
    T* m_data;
    int m_size;
    int m_capacity;
    void* m_allocator;
};

namespace Render
{
template <typename T>
class Point
{
private:
    T x;
    T y;
};
}

namespace GFx
{
class InteractiveObject;

class MouseState
{
public:
    bool IsMouseMoved() const;

private:
    WeakPtr<InteractiveObject> TopmostEntity;
    WeakPtr<InteractiveObject> PrevTopmostEntity;
    WeakPtr<InteractiveObject> ActiveEntity;
    ArrayLH<WeakPtr<InteractiveObject>, 2, int> MouseButtonDownEntities;
    unsigned int CurButtonsState;
    unsigned int PrevButtonsState;
    Render::Point<float> LastPosition;
    unsigned int mPresetCursorType;
    unsigned int CursorType;
    int WheelDelta;
    bool TopmostEntityIsNull : 1;
    bool PrevTopmostEntityWasNull : 1;
    bool MouseInsideEntityLast : 1;
    bool MouseMoved : 1;
    bool Activated : 1;
};

bool MouseState::IsMouseMoved() const
{
    return MouseMoved;
}
}
}
}   // namespace f4m_1420b4030

// @f4 0x1420b4040
namespace f4m_1420b4040 {
struct Object;

struct Object
{
    uint8_t pad0[0x2220];
    unsigned int m2220; // +0x2220
};


bool FUN_1420b4040(Object* apArg1)
{
    return (apArg1->m2220 > 0);
}
}   // namespace f4m_1420b4040

// @f4 0x1420b4050
namespace f4m_1420b4050 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420b4050()
{
    return false;
}
}   // namespace f4m_1420b4050

// @f4 0x1420b4060
namespace f4m_1420b4060 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b4060()
{
    return true;
}
}   // namespace f4m_1420b4060

// @f4 0x1420b4070
namespace f4m_1420b4070 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b4070()
{
    return true;
}
}   // namespace f4m_1420b4070

// @f4 0x1420b4080
namespace f4m_1420b4080 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b4080()
{
    return true;
}
}   // namespace f4m_1420b4080

// @f4 0x1420b4090
namespace f4m_1420b4090 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b4090()
{
    return true;
}
}   // namespace f4m_1420b4090

// @f4 0x1420b40a0
namespace f4m_1420b40a0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b40a0()
{
    return true;
}
}   // namespace f4m_1420b40a0

// @f4 0x1420b40b0
namespace f4m_1420b40b0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b40b0()
{
    return true;
}
}   // namespace f4m_1420b40b0

// @f4 0x1420b40c0
namespace f4m_1420b40c0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b40c0()
{
    return true;
}
}   // namespace f4m_1420b40c0

// @f4 0x1420b40d0
namespace f4m_1420b40d0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b40d0()
{
    return true;
}
}   // namespace f4m_1420b40d0

// @f4 0x1420b40e0
namespace f4m_1420b40e0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b40e0()
{
    return true;
}
}   // namespace f4m_1420b40e0

// @f4 0x1420b40f0
namespace f4m_1420b40f0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b40f0()
{
    return true;
}
}   // namespace f4m_1420b40f0

// @f4 0x1420b4100
namespace f4m_1420b4100 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b4100()
{
    return true;
}
}   // namespace f4m_1420b4100

// @f4 0x1420b4110
namespace f4m_1420b4110 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b4110()
{
    return true;
}
}   // namespace f4m_1420b4110

// @f4 0x1420b4120
namespace f4m_1420b4120 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b4120()
{
    return true;
}
}   // namespace f4m_1420b4120

// @f4 0x1420b4130
namespace f4m_1420b4130 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b4130()
{
    return true;
}
}   // namespace f4m_1420b4130

// @f4 0x1420b4140
namespace f4m_1420b4140 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b4140()
{
    return true;
}
}   // namespace f4m_1420b4140

// @f4 0x1420b4150
namespace f4m_1420b4150 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b4150()
{
    return true;
}
}   // namespace f4m_1420b4150

// @f4 0x1420b4160
namespace f4m_1420b4160 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b4160()
{
    return true;
}
}   // namespace f4m_1420b4160

// @f4 0x1420b4170
namespace f4m_1420b4170 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b4170()
{
    return true;
}
}   // namespace f4m_1420b4170

// @f4 0x1420b4180
namespace f4m_1420b4180 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b4180()
{
    return true;
}
}   // namespace f4m_1420b4180

// @f4 0x1420b4190
namespace f4m_1420b4190 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b4190()
{
    return true;
}
}   // namespace f4m_1420b4190

// @f4 0x1420b41a0
namespace f4m_1420b41a0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b41a0()
{
    return true;
}
}   // namespace f4m_1420b41a0

// @f4 0x1420b41b0
namespace f4m_1420b41b0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b41b0()
{
    return true;
}
}   // namespace f4m_1420b41b0

// @f4 0x1420b41c0
namespace f4m_1420b41c0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b41c0()
{
    return true;
}
}   // namespace f4m_1420b41c0

// @f4 0x1420b41d0
namespace f4m_1420b41d0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b41d0()
{
    return true;
}
}   // namespace f4m_1420b41d0

// @f4 0x1420b41e0
namespace f4m_1420b41e0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b41e0()
{
    return true;
}
}   // namespace f4m_1420b41e0

// @f4 0x1420b41f0
namespace f4m_1420b41f0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b41f0()
{
    return true;
}
}   // namespace f4m_1420b41f0

// @f4 0x1420b4200
namespace f4m_1420b4200 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b4200()
{
    return true;
}
}   // namespace f4m_1420b4200

// @f4 0x1420b4210
namespace f4m_1420b4210 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b4210()
{
    return true;
}
}   // namespace f4m_1420b4210

// @f4 0x1420b4220
namespace f4m_1420b4220 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b4220()
{
    return true;
}
}   // namespace f4m_1420b4220

// @f4 0x1420b4230
namespace f4m_1420b4230 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b4230()
{
    return true;
}
}   // namespace f4m_1420b4230

// @f4 0x1420b4240
namespace f4m_1420b4240 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b4240()
{
    return true;
}
}   // namespace f4m_1420b4240

// @f4 0x1420b4250
namespace f4m_1420b4250 {
struct Object;

struct Object
{
    int m0; // +0x0
};


bool FUN_1420b4250(Object* apArg1)
{
    return ((apArg1->m0 & 3) == 2);
}
}   // namespace f4m_1420b4250

// @f4 0x1420b4260
namespace f4m_1420b4260 {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


bool FUN_1420b4260(Object* apArg1)
{
    return ((apArg1->mc & 3) == 2);
}
}   // namespace f4m_1420b4260

// @f4 0x1420b4270
namespace f4m_1420b4270 {
namespace Scaleform { namespace GFx { namespace NumberUtil {
bool IsNEGATIVE_INFINITY(double value);
} } }

bool Scaleform::GFx::NumberUtil::IsNEGATIVE_INFINITY(double value) {
    return *(const unsigned long long*)&value == 0xfff0000000000000ULL;
}
}   // namespace f4m_1420b4270

// @f4 0x1420b4290
namespace f4m_1420b4290 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    double m10; // +0x10
};

void FUN_1421ae800(double);

void FUN_1420b4290(Object* apArg1)
{
    FUN_1421ae800(apArg1->m10);
}
}   // namespace f4m_1420b4290

// @f4 0x1420b42a0
namespace f4m_1420b42a0 {
bool FUN_1420b42a0(double value)
{
    uint64_t bits;
    memcpy(&bits, &value, sizeof(bits));
    if ((bits & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL && (bits & 0x000fffffffffffffULL) != 0)
        return true;
    return false;
}
}   // namespace f4m_1420b42a0

// @f4 0x1420b42e0
namespace f4m_1420b42e0 {
namespace Scaleform { namespace GFx { namespace AS3 {

union DoubleBits { double d; unsigned long long i; };

static inline bool NumberIsNaN(double v)
{
    DoubleBits u; u.d = v;
    return (u.i & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL && (u.i & 0xfffffffffffffULL) != 0;
}

class Value
{
public:
    bool IsNaN() const;

    unsigned long Flags;        // 0x00
    char pad04[0x0c];
    double NNumber;             // 0x10
};

// src: PC_PDB_2019 0x1420b42e0
bool Value::IsNaN() const
{
    return NumberIsNaN(NNumber);
}

}}}
}   // namespace f4m_1420b42e0

// @f4 0x1420b4320
namespace f4m_1420b4320 {
namespace Scaleform {
namespace GFx {

namespace NumberUtil {

// src: PC_PDB_2019 0x1420b4320
bool IsNaNOrInfinity(double v)
{
    union {
        uint64_t i;
        double d;
    } u;
    u.d = v;
    return (u.i & 0x7FF0000000000000ULL) == 0x7FF0000000000000ULL;
}

}   // namespace NumberUtil
}   // namespace GFx
}   // namespace Scaleform
}   // namespace f4m_1420b4320

// @f4 0x1420b4340
namespace f4m_1420b4340 {
// src: PC_PDB_2019 0x1420b4340

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Multiname
{
public:
    bool IsNameLate() const;

private:
    unsigned int m_flags;   // 0x00
};

bool Multiname::IsNameLate() const
{
    return (m_flags >> 2) & 1;
}

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace f4m_1420b4340

// @f4 0x1420b4350
namespace f4m_1420b4350 {
struct UnkObject_1420b4350 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

uint32_t FUN_1420b4350(UnkObject_1420b4350* obj)
{
    return (obj->unk0c >> 2) & 1;
}
}   // namespace f4m_1420b4350

// @f4 0x1420b4360
namespace f4m_1420b4360 {
struct Object;

struct Object
{
    int m0; // +0x0
};


bool FUN_1420b4360(Object* apArg1)
{
    return ((apArg1->m0 & 0x1f) == 0xb);
}
}   // namespace f4m_1420b4360

// @f4 0x1420b4370
namespace f4m_1420b4370 {
// src: PC_PDB_2019 0x1420b4370
bool FUN_1420b4370(int k)
{
    return k == 11;
}
}   // namespace f4m_1420b4370

// @f4 0x1420b4380
namespace f4m_1420b4380 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x1e0];
    Object5* m1e0; // +0x1e0
};

struct Object5
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


bool FUN_1420b4380(Object* apArg1, void* apArg2)
{
    return (apArg2 == apArg1->m20->m28->m28->m1e0->mc8);
}
}   // namespace f4m_1420b4380

// @f4 0x1420b43a0
namespace f4m_1420b43a0 {
// src: PC_PDB_2019 0x1420b43a0
// Scaleform::GFx::AS3::AvmSprite::IsNeedExecuteFrameFlagSet
// Reports whether bit 1 of the sprite's flag byte is set.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    class AvmSprite
    {
    public:
        bool IsNeedExecuteFrameFlagSet() const;

    private:
        // The AvmDisplayObjContainer and AvmSpriteBase parts of the object, and the
        // executed-init-actions bit set, precede the flag byte; this accessor reads
        // only the flag byte.
        unsigned char m_inheritedState[0x68];
        unsigned char Flags;   // 0x68
    };
}
}
}

bool Scaleform::GFx::AS3::AvmSprite::IsNeedExecuteFrameFlagSet() const
{
    return (Flags >> 1) & 1;
}
}   // namespace f4m_1420b43a0

// @f4 0x1420b43b0
namespace f4m_1420b43b0 {
namespace Scaleform {
namespace GFx {

// A movie's runtime implementation. Its state runs up to the flag word; only that word is read here.
class MovieImpl {
public:
    bool IsNoInvisibleAdvanceFlagSet() const;

private:
    unsigned char m_movieState[0xB8];
    unsigned int m_flags;   // +0xB8
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1420b43b0
bool Scaleform::GFx::MovieImpl::IsNoInvisibleAdvanceFlagSet() const
{
    return (m_flags >> 3) & 1;
}
}   // namespace f4m_1420b43b0

// @f4 0x1420b43c0
namespace f4m_1420b43c0 {
struct UnkObject_1420b43c0 {
    uint8_t unk0000[0x2f80];  
    uint32_t unk2f80;         
};

uint32_t FUN_1420b43c0(UnkObject_1420b43c0* obj)
{
    return (obj->unk2f80 >> 0xb) & 1;
}
}   // namespace f4m_1420b43c0

// @f4 0x1420b43d0
namespace f4m_1420b43d0 {
uint8_t FUN_1420b43d0(int64_t argument1,int64_t argument2)
{
  int64_t value1;
  uint64_t value2;

  value1 = *(int64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x20) + 0x28) + 0x28);
  value2 = *(uint64_t *)(value1 + 0x200);
  if ((((argument2 == *(int64_t *)(value2 + 200)) ||
       (value2 = *(uint64_t *)(value1 + 0x208), argument2 == *(int64_t *)(value2 + 200))) ||
      (value2 = *(uint64_t *)(value1 + 0x1f8), argument2 == *(int64_t *)(value2 + 200))) ||
     (value2 = *(uint64_t *)(value1 + 0x1f0), argument2 == *(int64_t *)(value2 + 200))) {
    return (1);
  }
  return (uint8_t)(value2 & 0xffffffffffffff00);
}
}   // namespace f4m_1420b43d0

// @f4 0x1420b4430
namespace f4m_1420b4430 {
uint8_t FUN_1420b4430(int64_t argument1,int64_t argument2)
{
  int64_t value1;
  uint64_t value2;

  value1 = *(int64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x20) + 0x28) + 0x28);
  value2 = *(uint64_t *)(value1 + 0x200);
  if ((((argument2 == *(int64_t *)(value2 + 200)) ||
       (value2 = *(uint64_t *)(value1 + 0x208), argument2 == *(int64_t *)(value2 + 200))) ||
      (value2 = *(uint64_t *)(value1 + 0x1f8), argument2 == *(int64_t *)(value2 + 200))) ||
     (((value2 = *(uint64_t *)(value1 + 0x1f0), argument2 == *(int64_t *)(value2 + 200) ||
       (argument2 == *(int64_t *)(value1 + 0x270))) ||
      (value2 = *(uint64_t *)(value1 + 0x210), argument2 == *(int64_t *)(value2 + 200))))) {
    return (1);
  }
  return (uint8_t)(value2 & 0xffffffffffffff00);
}
}   // namespace f4m_1420b4430

// @f4 0x1420b44a0
namespace f4m_1420b44a0 {
uint8_t FUN_1420b44a0(int64_t argument1,int64_t argument2)
{
  int64_t value1;
  uint64_t value2;

  value1 = *(int64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x20) + 0x28) + 0x28);
  value2 = *(uint64_t *)(value1 + 0x1f0);
  if ((((argument2 == *(int64_t *)(value2 + 200)) || (argument2 == *(int64_t *)(value1 + 0x270))) ||
      (argument2 == *(int64_t *)(value1 + 0x268))) ||
     (((value2 = *(uint64_t *)(value1 + 0x200), argument2 == *(int64_t *)(value2 + 200) ||
       (value2 = *(uint64_t *)(value1 + 0x208), argument2 == *(int64_t *)(value2 + 200))) ||
      (value2 = *(uint64_t *)(value1 + 0x1f8), argument2 == *(int64_t *)(value2 + 200))))) {
    return (1);
  }
  return (uint8_t)(value2 & 0xffffffffffffff00);
}
}   // namespace f4m_1420b44a0

// @f4 0x1420b4510
namespace f4m_1420b4510 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

// The built-in trait kinds an AS3 object instance can have.
enum BuiltinTraitsType
{
    // VM types.
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_object,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch,
    // Display object types.
    Traits_DisplayObject_Begin,
    Traits_DisplayObject = Traits_DisplayObject_Begin,
    Traits_InteractiveObject,
    Traits_Shape,
    Traits_MorphShape,
    Traits_AVM1Movie,
    Traits_Bitmap,
    Traits_DisplayObjectContainer,
    Traits_Sprite,
    Traits_MovieClip,
    Traits_Stage,
    Traits_Loader,
    Traits_SimpleButton,
    Traits_DisplayObject_End
};

// src: PC_PDB_2019 0x1420b4510
bool IsNulableType(BuiltinTraitsType tt)
{
    return tt >= Traits_Boolean && tt <= Traits_Number;
}

}
}
}
}   // namespace f4m_1420b4510

// @f4 0x1420b4520
namespace f4m_1420b4520 {
// src: PC_PDB_2019 0x1420b4520
bool FUN_1420b4520(void* self, const void* p) {
    return p == self;
}
}   // namespace f4m_1420b4520

// @f4 0x1420b4530
namespace f4m_1420b4530 {
// src: PC_PDB_2019 0x1420b4530

struct MovieDefRootNode
{
    void* m_pValue; // 0x00
};

// A list node wrapper: the node it wraps sits just before the list object.
class List
{
public:
    bool IsNull(MovieDefRootNode const* pNode) const;
};

// Whether the given node is the one this list object carries.
bool List::IsNull(MovieDefRootNode const* pNode) const
{
    return pNode == (this ? reinterpret_cast<MovieDefRootNode const*>(this) - 1 : 0);
}
}   // namespace f4m_1420b4530

// @f4 0x1420b4550
namespace f4m_1420b4550 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};


bool FUN_1420b4550(Object* apArg1)
{
    return ((void*)apArg1->m0 == (void*)&apArg1->m0->m8->m68);
}
}   // namespace f4m_1420b4550

// @f4 0x1420b4570
namespace f4m_1420b4570 {
// src: PC_PDB_2019 0x1420b4570

namespace Scaleform { namespace GFx {

class ASStringNode;
class ASStringManager;

// A node in the AS3 string table. The manager owns one shared node that stands
// for the empty/null string; a node is null when it is that shared node.
class ASStringNode
{
public:
    const char* pData;              // 0x00
    ASStringManager* pManager;      // 0x08
    union
    {
        ASStringNode* pLower;       // 0x10
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;         // 0x18
    unsigned long HashFlags;        // 0x1C
    unsigned int Size;              // 0x20

    bool IsNull() const;
};

class ASStringManager
{
public:
    unsigned char Reserved[0x68];   // 0x00
    ASStringNode NullString;        // 0x68
};

bool ASStringNode::IsNull() const
{
    return this == &pManager->NullString;
}

}} // namespace Scaleform::GFx
}   // namespace f4m_1420b4570

// @f4 0x1420b4580
namespace f4m_1420b4580 {
struct Node_1420b4580 {
    uint32_t flags;      
    uint32_t unk04;      
    void* unk08;         
    void* unk10;         
};

bool FUN_1420b4580(Node_1420b4580* node)
{
    uint32_t kind = node->flags & 0x1f;
    if ((kind - 0xc <= 3 || kind == 0xa) && node->unk10 == 0)
        return true;
    return false;
}
}   // namespace f4m_1420b4580

// @f4 0x1420b45a0
namespace f4m_1420b45a0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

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
		kString = 0xa,
		kNamespace = 0xb,
		kObject = 0xc,
		kClass = 0xd,
		kFunction = 0xe,
		kThunkFunction = 0xf
	};

	bool IsNullOrUndefined() const;

private:
	enum
	{
		kindMask = 0x1f
	};

	unsigned int Flags;
	unsigned int m_padding;
	void* Bonus;
	union
	{
		void* VObj;
	} value;
};

// src: PC_PDB_2019 0x1420b45a0
bool Value::IsNullOrUndefined() const
{
	const int kind = Flags & kindMask;
	return kind == kUndefined ||
		((kind == kObject || kind == kClass || kind == kFunction || kind == kThunkFunction || kind == kString) && value.VObj == 0);
}

}
}
}
}   // namespace f4m_1420b45a0

// @f4 0x1420b45d0
namespace f4m_1420b45d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x268];
    void* m268; // +0x268
};


bool FUN_1420b45d0(Object* apArg1, void* apArg2)
{
    return (apArg2 == apArg1->m20->m28->m28->m268);
}
}   // namespace f4m_1420b45d0

// @f4 0x1420b45f0
namespace f4m_1420b45f0 {
namespace Scaleform { namespace GFx { namespace AS3 {
struct TypeInfo {
    bool IsNumber() const;
    const char* Name() const { return *reinterpret_cast<const char* const*>(reinterpret_cast<const char*>(this) + 0x10); }
    const char* PackageName() const { return *reinterpret_cast<const char* const*>(reinterpret_cast<const char*>(this) + 0x18); }
};

// src: PC_PDB_2019 0x1420b45f0
bool TypeInfo::IsNumber() const
{
    return (!PackageName() || !*PackageName()) && strcmp(Name(), "Number") == 0;
}
}}}
}   // namespace f4m_1420b45f0

// @f4 0x1420b4630
namespace f4m_1420b4630 {
// src: PC_PDB_2019 0x1420b4630

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            // An AS3 value; the low bits of its flags word hold the kind.
            class Value
            {
            public:
                bool IsNumber() const;

                unsigned long Flags;
            };

            // src: PC_PDB_2019 0x1420b4630
            bool Value::IsNumber() const
            {
                return (Flags & 0x1f) == 4;
            }
        }
    }
}
}   // namespace f4m_1420b4630

// @f4 0x1420b4640
namespace f4m_1420b4640 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value
{
public:
    enum KindType
    {
        kInvalid,
        kUndefined,
        kNull,
        kBoolean,
        kNumber,
        kString,
        kObject
    };

    static bool IsNumber(KindType k);
};

// src: PC_PDB_2019 0x1420b4640
bool Value::IsNumber(KindType k)
{
    return k == kNumber;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420b4640

// @f4 0x1420b4650
namespace f4m_1420b4650 {
namespace Scaleform { namespace GFx { namespace AS3
{
    class Traits
    {
    public:
        virtual ~Traits();
    };

    namespace ClassTraits
    {
        class Traits : public AS3::Traits
        {
        public:
            AS3::Traits* GetInstanceTraits() const { return ITraits; }

            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            uint64_t unk50;
            uint64_t unk58;
            uint64_t unk60;
            uint64_t unk68;
            uint64_t unk70;
            uint64_t unk78;
            uint64_t unk80;
            uint64_t unk88;
            uint64_t unk90;
            uint64_t unk98;
            uint64_t unkA0;
            uint64_t unkA8;
            uint64_t unkB0;
            uint64_t unkB8;
            uint64_t unkC0;
            AS3::Traits* ITraits;
        };
    }

    class Value
    {
    public:
        enum KindType
        {
            kUndefined = 0,
            kInstanceTraits = 8,
            kClassTraits = 9
        };

        KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
        Traits* GetTraits() const { return value.VTraits; }

        unsigned long Flags;
        void*         Bonus;
        struct VU
        {
            Traits* VTraits;
            void*   VS2;
        } value;
    };

    class VM
    {
    public:
        virtual ~VM();

        Traits& GetValueTraits(const Value& v) const;

            uint64_t unk008;
            uint64_t unk010;
            uint64_t unk018;
            uint64_t unk020;
            uint64_t unk028;
            uint64_t unk030;
            uint64_t unk038;
            uint64_t unk040;
            uint64_t unk048;
            uint64_t unk050;
            uint64_t unk058;
            uint64_t unk060;
            uint64_t unk068;
            uint64_t unk070;
            uint64_t unk078;
            uint64_t unk080;
            uint64_t unk088;
            uint64_t unk090;
            uint64_t unk098;
            uint64_t unk0A0;
            uint64_t unk0A8;
            uint64_t unk0B0;
            uint64_t unk0B8;
            uint64_t unk0C0;
            uint64_t unk0C8;
            uint64_t unk0D0;
            uint64_t unk0D8;
            uint64_t unk0E0;
            uint64_t unk0E8;
            uint64_t unk0F0;
            uint64_t unk0F8;
            uint64_t unk100;
            uint64_t unk108;
            uint64_t unk110;
            uint64_t unk118;
            uint64_t unk120;
            uint64_t unk128;
            uint64_t unk130;
            uint64_t unk138;
            uint64_t unk140;
            uint64_t unk148;
            uint64_t unk150;
            uint64_t unk158;
            uint64_t unk160;
            uint64_t unk168;
            uint64_t unk170;
            uint64_t unk178;
            uint64_t unk180;
            uint64_t unk188;
            uint64_t unk190;
            uint64_t unk198;
            uint64_t unk1A0;
            uint64_t unk1A8;
            uint64_t unk1B0;
            uint64_t unk1B8;
            uint64_t unk1C0;
            uint64_t unk1C8;
            ClassTraits::Traits* TraitsClassClass;
            ClassTraits::Traits* TraitsObject;
            uint64_t unk1E0;
            uint64_t unk1E8;
            ClassTraits::Traits* TraitsBoolean;
            ClassTraits::Traits* TraitsNumber;
            uint64_t unk200;
            uint64_t unk208;
            uint64_t unk210;
            uint64_t unk218;
            uint64_t unk220;
            uint64_t unk228;
            uint64_t unk230;
            uint64_t unk238;
            uint64_t unk240;
            uint64_t unk248;
            uint64_t unk250;
            uint64_t unk258;
            uint64_t unk260;
            uint64_t unk268;
            Traits* TraitsVoid;
    };

    class VMAbcFile
    {
    public:
        virtual ~VMAbcFile();

        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        VM&      VMRef;
    };

    class CallFrame
    {
    public:
        VM& GetVM() const { return pFile->VMRef; }

        uint64_t   unk00;
        uint64_t   unk08;
        uint64_t   unk10;
        uint64_t   unk18;
        uint64_t   unk20;
        VMAbcFile* pFile;
    };

    class Tracer
    {
    public:
        VM& GetVM() const { return CF.GetVM(); }

        const Traits* GetValueTraits(const Value& v) const
        {
            switch (v.GetKind())
            {
            case Value::kUndefined:
                return GetVM().TraitsVoid;
            case Value::kInstanceTraits:
                return v.GetTraits();
            case Value::kClassTraits:
                return v.GetTraits();
            default:
                break;
            }
            return &GetVM().GetValueTraits(v);
        }

        bool IsNumberType(const Value& v) const;

        uint64_t         unk00;
        uint64_t         unk08;
        bool             Done;
        void*            Heap;
        const CallFrame& CF;
    };

    // A class object is checked as an Object.
    // src: PC_PDB_2019 0x1420b4650
    bool Tracer::IsNumberType(const Value& v) const
    {
        const Traits* tr = GetValueTraits(v);
        if (tr && tr == GetVM().TraitsClassClass)
            tr = GetVM().TraitsObject;
        return tr == GetVM().TraitsNumber->GetInstanceTraits();
    }
} } }
}   // namespace f4m_1420b4650

// @f4 0x1420b4720
namespace f4m_1420b4720 {
struct NodeA_1420b4720
{
    uint8_t unk00[0x20];
    void* unk20;             
};

struct NodeB_1420b4720
{
    uint8_t unk00[0x28];
    void* unk28;             
};

struct NodeC_1420b4720
{
    uint8_t unk00[0x28];
    void* unk28;             
};

struct NodeD_1420b4720
{
    uint8_t unk00[0xc8];
    void* unkC8;             
};

struct NodeE_1420b4720
{
    uint8_t unk00[0x1f8];
    NodeD_1420b4720* unk1f8; 
    NodeD_1420b4720* unk200; 
    NodeD_1420b4720* unk208; 
};

bool FUN_1420b4720(NodeA_1420b4720* root, void* value)
{
    NodeB_1420b4720* b = static_cast<NodeB_1420b4720*>(root->unk20);
    NodeC_1420b4720* c = static_cast<NodeC_1420b4720*>(b->unk28);
    NodeE_1420b4720* e = static_cast<NodeE_1420b4720*>(c->unk28);

    if (value == e->unk200->unkC8)
        goto found;
    if (value == e->unk208->unkC8)
        goto found;
    if (value == e->unk1f8->unkC8)
        goto found;
    return false;
found:
    return true;
}
}   // namespace f4m_1420b4720

// @f4 0x1420b4770
namespace f4m_1420b4770 {
// src: reasoned name
struct Ref {
    char unknown000[0x70];
    uint8_t flags;
};

// src: reasoned name
struct Slot {
    char unknown000[0xc8];
    Ref* ref;
};

// src: reasoned name
struct Holder {
    char unknown000[0x1f8];
    Slot* slot1f8;
    Slot* slot200;
    Slot* slot208;
};

// Whether the ref is one of the holder's three slots (or their refs).  src: reasoned name
bool FUN_1420b4770(Holder* holder, Ref* ref)
{
    bool indirect = !((ref->flags >> 5) & 1);
    bool result;
    if (indirect)
        result = ref == holder->slot200->ref || ref == holder->slot208->ref || ref == holder->slot1f8->ref;
    else
        result = (void*)ref == holder->slot200 || (void*)ref == holder->slot208 || (void*)ref == holder->slot1f8;
    return result;
}
}   // namespace f4m_1420b4770

// @f4 0x1420b47d0
namespace f4m_1420b47d0 {
uint8_t FUN_1420b47d0(int64_t argument1,int64_t argument2)
{
  if (((argument2 == *(int64_t *)(argument1 + 0x200)) || (argument2 == *(int64_t *)(argument1 + 0x208)))
     || (argument2 == *(int64_t *)(argument1 + 0x1f8))) {
    return 1;
  }
  return 0;
}
}   // namespace f4m_1420b47d0

// @f4 0x1420b4800
namespace f4m_1420b4800 {
struct Object_1420b4800
{
    uint8_t unk000[0xc8];
    uint64_t value;     
};

struct Container_1420b4800
{
    uint8_t unk000[0x1f8];
    Object_1420b4800* entry1f8;   
    Object_1420b4800* entry200;   
    Object_1420b4800* entry208;   
};

bool FUN_1420b4800(const Container_1420b4800* container, uint64_t value)
{
    if (value == container->entry200->value)
        goto found;
    if (value == container->entry208->value)
        goto found;
    if (value == container->entry1f8->value)
        goto found;
    return false;
found:
    return true;
}
}   // namespace f4m_1420b4800

// @f4 0x1420b4840
namespace f4m_1420b4840 {
struct Obj_1420b4840
{
    unsigned char f;
    unsigned char FUN_1420b4840();
};

unsigned char Obj_1420b4840::FUN_1420b4840()
{
    return f;
}
}   // namespace f4m_1420b4840

// @f4 0x1420b4850
namespace f4m_1420b4850 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N, typename T1, typename T2>
struct SH2
{
    bool Success;   // 0x00
    T1   _2;        // 0x04
    T2&  _1;        // 0x08
    bool IsOK() const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1420b4850
bool Scaleform::GFx::AS3::SH2<1, long, long>::IsOK() const
{
    return Success;
}
}   // namespace f4m_1420b4850

// @f4 0x1420b4860
namespace f4m_1420b4860 {
struct Obj_1420b4860
{
    unsigned char f;
    unsigned char FUN_1420b4860();
};

unsigned char Obj_1420b4860::FUN_1420b4860()
{
    return f;
}
}   // namespace f4m_1420b4860

// @f4 0x1420b4870
namespace f4m_1420b4870 {
struct Obj_1420b4870
{
    unsigned char f;
    unsigned char FUN_1420b4870();
};

unsigned char Obj_1420b4870::FUN_1420b4870()
{
    return f;
}
}   // namespace f4m_1420b4870

// @f4 0x1420b4880
namespace f4m_1420b4880 {
struct Obj_1420b4880
{
    unsigned char f;
    unsigned char FUN_1420b4880();
};

unsigned char Obj_1420b4880::FUN_1420b4880()
{
    return f;
}
}   // namespace f4m_1420b4880

// @f4 0x1420b4890
namespace f4m_1420b4890 {
struct Obj_1420b4890
{
    unsigned char f;
    unsigned char FUN_1420b4890();
};

unsigned char Obj_1420b4890::FUN_1420b4890()
{
    return f;
}
}   // namespace f4m_1420b4890

// @f4 0x1420b48a0
namespace f4m_1420b48a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1d8];
    void* m1d8; // +0x1d8
};


bool FUN_1420b48a0(Object* apArg1, void* apArg2)
{
    return (apArg2 == apArg1->m1d8);
}
}   // namespace f4m_1420b48a0

// @f4 0x1420b48b0
namespace f4m_1420b48b0 {
// src: PC_PDB_2019 0x1420b48b0
namespace Scaleform { namespace GFx { namespace AS3 {

// Tagged AS3 value; the low bits of Flags hold the value's type tag.
class Value
{
public:
    enum Type
    {
        Value_Object         = 12,
        Value_LastObjectType = 15,
        Value_TypeMask       = 0x1F
    };

    struct Extra
    {
        unsigned __int64 Data;
    };

    union VU
    {
        unsigned __int64 Quad[2];
        double           Number;
        void *           Ptr;
    };

    bool IsObject() const;

private:
    unsigned long Flags;
    Extra         Bonus;
    VU            value;
};

bool Value::IsObject() const
{
    unsigned long Type = Flags & Value_TypeMask;
    return Type >= Value_Object && Type <= Value_LastObjectType;
}

}}}
}   // namespace f4m_1420b48b0

// @f4 0x1420b48c0
namespace f4m_1420b48c0 {
// src: PC_PDB_2019 0x1420b48c0

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            // An AS3 value. Only the static kind classification is used here; the object-like kinds
            // are the four entries of one contiguous range.
            class Value
            {
            public:
                enum KindType
                {
                    kKindFirst = 0,
                    kObjectFirst = 12,
                    kObjectLast = 15
                };

                static bool IsObject(KindType k);
            };

            // src: PC_PDB_2019 0x1420b48c0
            bool Value::IsObject(Value::KindType k)
            {
                return static_cast<unsigned int>(k - Value::kObjectFirst)
                       <= Value::kObjectLast - Value::kObjectFirst;
            }
        }
    }
}
}   // namespace f4m_1420b48c0

// @f4 0x1420b48d0
namespace f4m_1420b48d0 {
namespace Scaleform {
class MemoryHeap;
class ArrayDefaultPolicy { size_t capacity; };
template<class T, int Stat, class Policy> class ArrayLH {
    T* data;
    size_t size;
    Policy policy;
};
template<class T, int Stat, class Policy> class ArrayDH {
    T* data;
    size_t size;
    Policy policy;
    MemoryHeap* heap;
};
template<class T> class AutoPtr { T* pointer; bool owner; };
namespace GFx {
class ASString;
namespace AS3 {
class Value;
class VM;
class VMAbcFile;
class CheckResult;
class Class;
class Object;
class VTable;
namespace Instances { namespace fl { class GlobalObjectScript; } }

template<int Stat> class RefCountCollector;
template<int Stat> class RefCountBaseGC {
    uintptr_t collectorAndGeneration;
    RefCountBaseGC* next;
    RefCountBaseGC* previous;
    mutable unsigned countFlags;
public:
    typedef void (*VisitChild)(RefCountCollector<Stat>*, const RefCountBaseGC**);
    virtual void ForEachChild_GC(RefCountCollector<Stat>*, VisitChild) const;
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();
};
class GASRefCountBase : public RefCountBaseGC<328> {};
template<class T> class SPtr {
    T* pointer;
public:
    T* GetPtr() const { return pointer; }
};

class AbsoluteIndex { intptr_t index; };
class Slots {
    struct Pair;
    struct NameIndexTable;
    size_t inheritedSlotCount;
    const Slots* parent;
    ArrayLH<Pair, 332, ArrayDefaultPolicy> entries;
    NameIndexTable* nameIndex;
};
enum BuiltinTraitsType { traitsFunction = 9 };
class Traits : public GASRefCountBase, public Slots {
    AbsoluteIndex firstOwnSlot;
    AbsoluteIndex nextValueSlot;
    unsigned memSize;
    uintptr_t flags;
    BuiltinTraitsType builtinType;
    VM& vm;
    SPtr<Class> constructor;
protected:
    SPtr<const Traits> parent;
private:
    AutoPtr<VTable> vtable;
    ArrayDH<Value, 2, ArrayDefaultPolicy> storedScope;
public:
    enum QNameFormat : int;
    virtual bool IsGlobal() const;
    virtual ASString GetName() const = 0;
    virtual ASString GetQualifiedName(QNameFormat) const = 0;
    virtual unsigned GetFixedMemSize() const;
    virtual VMAbcFile* GetFilePtr() const;
    virtual CheckResult SetupSlotValues(Object&) const;
    virtual Instances::fl::GlobalObjectScript* GetGlobalObjectScript() const;
    virtual void InitOnDemand() const;
};
namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    virtual void MakeObject(Value&, Traits&);
    virtual void AS3Constructor(const AS3::Traits&, const Value&, unsigned, const Value*) const;
    virtual bool SupportsInterface(const Traits&) const;
};
}
namespace ClassTraits {
class Traits : public AS3::Traits {
    SPtr<InstanceTraits::Traits> instanceTraits;
public:
    bool IsOfType(const Traits&) const;
};

// src: PC_PDB_2019 0x1420b48d0
bool Traits::IsOfType(const Traits& type) const
{
    const Traits* current = this;
    if (&type == current)
        return true;
    while (current) {
        if (current->instanceTraits.GetPtr()->SupportsInterface(*type.instanceTraits.GetPtr()))
            return true;
        current = static_cast<const Traits*>(current->parent.GetPtr());
        if (current == &type)
            return true;
    }
    return false;
}
}}}}
}   // namespace f4m_1420b48d0

// @f4 0x1420b4940
namespace f4m_1420b4940 {
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits {
class Traits {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual bool SupportsInterface(const Traits& other) const;   // 68
    bool IsOfType(const Traits& other) const;
    const Traits* GetParent() const { return pParent; }
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    const Traits* pParent;   // 90
};
}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420b4940
bool InstanceTraits::Traits::IsOfType(const Traits& other) const {
    const Traits* cur = this;
    if (&other == cur)
        return true;
    while (cur) {
        if (cur->SupportsInterface(other))
            return true;
        cur = cur->GetParent();
        if (cur == &other)
            return true;
    }
    return false;
}
}   // namespace f4m_1420b4940

// @f4 0x1420b49a0
namespace f4m_1420b49a0 {
namespace Scaleform {

class StringDataPtr {
public:
    const char* pString;
    unsigned __int64 Length;
    StringDataPtr(const char* p) throw() { pString = p; Length = p ? strlen(p) : 0; }
};

namespace GFx { namespace AS3 {

class RefCount {
public:
    int count;
};

class IRelease {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void Release(RefCount*);
};
extern "C" {
    extern void* DAT_146577eb0;
    void FUN_1420c6890(void*);
}

class Value {
public:
    unsigned int Flags;
    unsigned int pad04;
    unsigned __int64 Bonus;
    union VU {
        int SInt;
        unsigned int UInt;
        void* Ptr;
        unsigned __int64 q[2];
    } value;

    __forceinline void Release()
    {
        unsigned int flags = Flags;
        if ((int)(flags & 0x1f) > 9) {
            unsigned int shifted = flags >> 9;
            bool isRef = (shifted & 1) != 0;
            if (isRef) {
                RefCount* ref = reinterpret_cast<RefCount*>(Bonus);
                if (--ref->count == 0)
                    reinterpret_cast<IRelease*>(DAT_146577eb0)->Release(ref);
                unsigned int f = Flags & 0xfffffde0;
                Bonus = 0;
                value.q[0] = 0;
                value.q[1] = 0;
                Flags = f;
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

template <class T> class SPtr;

template <unsigned int N> class RefCountBaseGC {
public:
    void* vtbl_;
    char pad_[0x20 - 8];
    unsigned int refCount_;
private:
    friend class SPtr<RefCountBaseGC<N> >;
    void ReleaseInternal() const throw();
};

class VM;

template <class T> class SPtr {
public:
    T* pObject;
    ~SPtr() throw() {
        T* p = pObject;
        if (!p) return;
        if ((size_t)p & 1) return;
        if (p->refCount_ & 0x3fffff) {
            --p->refCount_;
            p->ReleaseInternal();
        }
    }
};

class Multiname {
public:
    unsigned int Kind;
    unsigned int pad04;
    SPtr<RefCountBaseGC<328> > Obj;
    Value Name;
    Multiname(const VM&, const StringDataPtr&) throw();
    ~Multiname() throw() {}
};

namespace ClassTraits {
class Traits {
public:
    bool IsOfType(const Traits&) const;
};
}

class VMAppDomain;

class VM {
public:
    char pad0[0x1a0];
    VMAppDomain* pAppDomain;
    const ClassTraits::Traits* Resolve2ClassTraits(const Multiname&, VMAppDomain&);
    bool IsOfType(const Value&, const ClassTraits::Traits&) const;
    bool IsOfType(const Value&, const char*, VMAppDomain&);
};

} } }

namespace Scaleform { namespace GFx { namespace AS3 {

// src: PC_PDB_2019 0x1420b49a0
bool VM::IsOfType(const Value& v, const char* type_name, VMAppDomain& appDomain) throw()
{
    Multiname mn(*this, StringDataPtr(type_name));
    const ClassTraits::Traits* ct = Resolve2ClassTraits(mn, appDomain);
    bool result;
    if (ct && IsOfType(v, *ct))
        result = true;
    else
        result = false;
    mn.Name.Release();
    return result;
}

} } }
}   // namespace f4m_1420b49a0

// @f4 0x1420b4ac0
namespace f4m_1420b4ac0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

enum BuiltinTraitsType { // src: PDB 1.10.155
    Traits_Unknown = 0,
    Traits_Boolean = 1,
    Traits_SInt = 2,
    Traits_UInt = 3,
    Traits_Number = 4,
    Traits_String = 5
};

class Traits;
class Class;

namespace ClassTraits {
class Traits {
public:
    char pad_00[0x78];
    BuiltinTraitsType TraitsType; // src: PDB 1.10.155

    bool IsOfType(const Traits& other) const;
};
} // namespace ClassTraits

class Object {
public:
    char pad_00[0x28];
    AS3::Traits* pTraits; // src: PDB 1.10.155
};

class Class {
public:
    char pad_00[0x28];
    ClassTraits::Traits* pTraits; // src: PDB 1.10.155
};

class Traits {
public:
    Class& GetClass();
};

class Value {
public:
    unsigned long Flags; // src: PDB 1.10.155
    unsigned long pad_04;
    void* Bonus; // src: PDB 1.10.155
    union {
        int VInt; // src: PDB 1.10.155
        unsigned int VUInt;
        double VNumber; // src: PDB 1.10.155
        const char* VStr; // src: PDB 1.10.155
        Object* VObj;
    } value; // src: PDB 1.10.155
};

class VM {
public:
    char pad_00[0x1d8];
    const ClassTraits::Traits* TraitsObject; // src: PDB 1.10.155

    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    bool IsOfType(const Value& v, const ClassTraits::Traits& ctr) const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" {
Scaleform::GFx::AS3::Class* FUN_1420a2e70(Scaleform::GFx::AS3::Traits* traits);
const Scaleform::GFx::AS3::ClassTraits::Traits* FUN_1420a3550(const Scaleform::GFx::AS3::VM* vm, const Scaleform::GFx::AS3::Value* v);
bool FUN_1420b48d0(const Scaleform::GFx::AS3::ClassTraits::Traits* self, const Scaleform::GFx::AS3::ClassTraits::Traits* ctr);
double FUN_14293764e(double, double*);
}

// src: PC_PDB_2019 0x1420b4ac0
bool Scaleform::GFx::AS3::VM::IsOfType(const Value& v, const ClassTraits::Traits& ctr) const
{
    BuiltinTraitsType traitsType = ctr.TraitsType;

    switch (static_cast<int>(v.Flags & 0x1F)) {
    case 0:
        return false;
    case 1:
        return traitsType == Traits_Boolean || &ctr == TraitsObject;
    case 2:
        if (traitsType == Traits_UInt) {
            return v.value.VInt >= 0;
        }
        if (traitsType == Traits_Number) {
            return true;
        }
        return traitsType == Traits_SInt || &ctr == TraitsObject;
    case 3:
        if (traitsType == Traits_SInt) {
            return v.value.VUInt <= 0x7FFFFFFFu;
        }
        if (traitsType == Traits_Number) {
            return true;
        }
        return traitsType == Traits_UInt || &ctr == TraitsObject;
    case 4: {
        double r;
        if (FUN_14293764e(v.value.VNumber, &r) == 0.0) {
            if (traitsType == Traits_UInt) {
                return r >= 0.0 && r <= 4294967295.0;
            }
            if (traitsType == Traits_SInt) {
                return r >= -2147483648.0 && r <= 2147483647.0;
            }
        }
        return traitsType == Traits_Number || &ctr == TraitsObject;
    }
    case 10:
        if (v.value.VStr == NULL) {
            return traitsType >= Traits_Boolean && traitsType <= Traits_Number;
        }
        return traitsType == Traits_String || &ctr == TraitsObject;
    case 12:
        if (v.value.VObj == NULL) {
            return traitsType >= Traits_Boolean && traitsType <= Traits_Number;
        }
        // fall through
    case 11:
    case 14:
    case 15:
    case 16:
    case 17:
        return FUN_1420b48d0(FUN_1420a3550(this, &v), &ctr);
    case 13:
        if (v.value.VObj == NULL) {
            return traitsType >= Traits_Boolean && traitsType <= Traits_Number;
        }
        return FUN_1420b48d0(FUN_1420a2e70(v.value.VObj->pTraits)->pTraits, &ctr);
    default:
        return false;
    }
}
}   // namespace f4m_1420b4ac0

// @f4 0x1420b4e80
namespace f4m_1420b4e80 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {

class TypeInterface
{
public:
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
    virtual void unknown060();
    virtual bool unknown068(TypeInterface* other);
};

class Traits
{
public:
    bool FUN_1420b4e80(const Traits& object) const;

    uint8_t unknown000[0x90];
    Traits* unknown090;
    uint8_t unknown098[0x30];
    TypeInterface* unknown0c8;
};

}
}
}
}

using namespace Scaleform::GFx::AS3::ClassTraits;

bool Traits::FUN_1420b4e80(const Traits& object) const
{
    if (this == &object)
        return true;
    if (&object != nullptr)
    {
        const Traits* current = &object;
        do
        {
            TypeInterface* sourceType = current->unknown0c8;
            TypeInterface* targetType = this->unknown0c8;
            if (sourceType->unknown068(targetType))
                return true;
            current = current->unknown090;
            if (current == this)
                return true;
        } while (current != nullptr);
    }
    return false;
}
}   // namespace f4m_1420b4e80

// @f4 0x1420b4ef0
namespace f4m_1420b4ef0 {
struct Node_1420b4ef0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual bool unk68(Node_1420b4ef0* other);

    uint8_t unk08_data[0x90 - 8];
    Node_1420b4ef0* next;   
};

bool FUN_1420b4ef0(Node_1420b4ef0* target, Node_1420b4ef0* node)
{
    if (target == node)
        return true;

    if (node != 0)
    {
        do
        {
            if (node->unk68(target))
                return true;
            node = node->next;
            if (node == target)
                return true;
        } while (node != 0);
    }

    return false;
}
}   // namespace f4m_1420b4ef0

// @f4 0x1420b4f50
namespace f4m_1420b4f50 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

void FUN_142273230(void*);

void FUN_1420b4f50(Object* apArg1)
{
    FUN_142273230(apArg1->m28);
}
}   // namespace f4m_1420b4f50

// @f4 0x1420b4f60
namespace f4m_1420b4f60 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class Value
{
public:
    bool FUN_1420b4f60() const;

    int32_t type;
};

bool Value::FUN_1420b4f60() const
{
    int32_t valueType = type & 0x1f;
    if (valueType < 5 || valueType == 10)
        return true;
    return false;
}
}   // namespace f4m_1420b4f60

// @f4 0x1420b4f80
namespace f4m_1420b4f80 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value
{
public:
    enum KindType
    {
        Undefined = 0
    };
};

}
}
}

bool FUN_1420b4f80(Scaleform::GFx::AS3::Value::KindType kind)
{
    return kind < 5 || kind == 10;
}
}   // namespace f4m_1420b4f80

// @f4 0x1420b4f90
namespace f4m_1420b4f90 {
uint8_t FUN_1420b4f90(int64_t argument1,int64_t argument2)
{
  int64_t value1;
  uint64_t value2;

  value1 = *(int64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x20) + 0x28) + 0x28);
  value2 = *(uint64_t *)(value1 + 0x1f0);
  if ((((argument2 == *(int64_t *)(value2 + 200)) || (argument2 == *(int64_t *)(value1 + 0x270))) ||
      (argument2 == *(int64_t *)(value1 + 0x268))) ||
     (((value2 = *(uint64_t *)(value1 + 0x200), argument2 == *(int64_t *)(value2 + 200) ||
       (value2 = *(uint64_t *)(value1 + 0x208), argument2 == *(int64_t *)(value2 + 200))) ||
      ((value2 = *(uint64_t *)(value1 + 0x1f8), argument2 == *(int64_t *)(value2 + 200) ||
       (value2 = *(uint64_t *)(value1 + 0x210), argument2 == *(int64_t *)(value2 + 200))))))) {
    return (1);
  }
  return (uint8_t)(value2 & 0xffffffffffffff00);
}
}   // namespace f4m_1420b4f90
