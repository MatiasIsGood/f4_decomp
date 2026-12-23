// src/f4staging/f4blk_1422c0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x1422cfaa0
namespace f4m_1422cfaa0 {
struct Record_1422cfaa0
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void FUN_1422cfaa0(const Record_1422cfaa0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_1422cfaa0

// @f4 0x1422cfab0
namespace f4m_1422cfab0 {
struct Record_1422cfab0
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void FUN_1422cfab0(const Record_1422cfab0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_1422cfab0

// @f4 0x1422cfac0
namespace f4m_1422cfac0 {
struct Record_1422cfac0
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void FUN_1422cfac0(const Record_1422cfac0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_1422cfac0

// @f4 0x1422cfad0
namespace f4m_1422cfad0 {
struct Record_1422cfad0
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void FUN_1422cfad0(const Record_1422cfad0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_1422cfad0

// @f4 0x1422cfae0
namespace f4m_1422cfae0 {
struct Record_1422cfae0
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void FUN_1422cfae0(const Record_1422cfae0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_1422cfae0

// @f4 0x1422cfaf0
namespace f4m_1422cfaf0 {
struct Record_1422cfaf0
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void FUN_1422cfaf0(Record_1422cfaf0* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_1422cfaf0

// @f4 0x1422cfb00
namespace f4m_1422cfb00 {
struct Record_1422cfb00
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void FUN_1422cfb00(Record_1422cfb00* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_1422cfb00

// @f4 0x1422cfb10
namespace f4m_1422cfb10 {
struct Record_1422cfb10
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void FUN_1422cfb10(Record_1422cfb10* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_1422cfb10

// @f4 0x1422cfb20
namespace f4m_1422cfb20 {
struct Record_1422cfb20
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void FUN_1422cfb20(Record_1422cfb20* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_1422cfb20

// @f4 0x1422cfb30
namespace f4m_1422cfb30 {
struct Record_1422cfb30
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void FUN_1422cfb30(Record_1422cfb30* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_1422cfb30

// @f4 0x1422cfb40
namespace f4m_1422cfb40 {
// Same code as 0x1422cfb80 (matched). Original name unknown.

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {

class Object {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

namespace fl_vec {

template <typename T>
class VectorBase {
public:
    T* Data;
    unsigned Count;
    unsigned Capacity;
    void* unk50;
    void* unk58;
    unsigned long Length;
    unsigned long unk64;
    unsigned long unk68;
    unsigned long unk6c;
    void* unk70;
};

class Vector_uint : public Object {
public:
    VectorBase<unsigned long> V;
    void FUN_1422cfb40(unsigned long& result);
};

void Vector_uint::FUN_1422cfb40(unsigned long& result)
{
    result = V.Length;
}

}
}
}
}
}
}   // namespace f4m_1422cfb40

// @f4 0x1422cfb50
namespace f4m_1422cfb50 {
// src: PC_PDB_2019 0x1422cfb50

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_vec {

class Vector_object
{
public:
    struct VectorBase
    {
        unsigned char unk00[0x20];
        unsigned long Size;
    };

    unsigned char unk00[0x40];
    VectorBase V;

    void lengthGet(unsigned long& result);
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::lengthGet(unsigned long& result)
{
    result = V.Size;
}
}   // namespace f4m_1422cfb50

// @f4 0x1422cfb60
namespace f4m_1422cfb60 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_vec {

// Vector_int: 120 bytes; the vector data (VectorBase<long> V) starts at 64 and
// the element count lives at 96.
class Vector_int {
public:
    void lengthGet(unsigned long& result);

private:
    unsigned long unk00, unk04, unk08, unk0C;
    unsigned long unk10, unk14, unk18, unk1C;
    unsigned long unk20, unk24, unk28, unk2C;
    unsigned long unk30, unk34, unk38, unk3C;
    unsigned long unk40, unk44, unk48, unk4C;
    unsigned long unk50, unk54, unk58, unk5C;
    unsigned long length; // 0x60
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422cfb60
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::lengthGet(unsigned long& result)
{
    result = length;
}
}   // namespace f4m_1422cfb60

// @f4 0x1422cfb70
namespace f4m_1422cfb70 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {
class Vector_uint { public: unsigned __int64 prefix[12]; unsigned long length; void lengthGet(unsigned long& result); };
// src: PC_PDB_2019 0x1422cfb70
void Vector_uint::lengthGet(unsigned long& result) { result = length; }
} } } } }
}   // namespace f4m_1422cfb70

// @f4 0x1422cfb80
namespace f4m_1422cfb80 {
// src: PC_PDB_2019 0x1422cfb80
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {

class Object {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

namespace fl_vec {

template <typename T>
class VectorBase {
public:
    T* Data;
    unsigned Count;
    unsigned Capacity;
    void* unk50;
    void* unk58;
    unsigned long Length;
    unsigned long unk64;
    unsigned long unk68;
    unsigned long unk6c;
    void* unk70;
};

class Vector_uint : public Object {
public:
    VectorBase<unsigned long> V;
    void FUN_1422cfb80(unsigned long& result);
};

void Vector_uint::FUN_1422cfb80(unsigned long& result)
{
    result = V.Length;
}

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422cfb80

// @f4 0x1422cfb90
namespace f4m_1422cfb90 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
template <class T>
class Ptr
{
public:
    T* pointer;
};

namespace GFx
{
struct ASStringNode;

namespace AS3
{
class CheckResult
{
public:
    uint8_t unknown000[0x4];
};

template <class T>
class VectorBase
{
public:
    CheckResult Resize(uint64_t count);
};

struct Value
{
    uint8_t unknown000[0x10];
};

namespace Instances
{
namespace fl_vec
{
class Vector_String
{
public:
    uint8_t unknown000[0x40];
    VectorBase<Ptr<ASStringNode> > V;

    void FUN_1422cfb90(const Value& result, unsigned long value);
};

}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::FUN_1422cfb90(const Value& result, unsigned long value)
{
    V.Resize(value);
}
}   // namespace f4m_1422cfb90

// @f4 0x1422cfbb0
namespace f4m_1422cfbb0 {
// src: PC_PDB_2019 0x1422cfbb0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::lengthSet
// Sets the length of the vector, ignoring the resize check result.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    class Value
    {
    public:
        unsigned long Flags;            // 0x00
        unsigned __int64 m_bonus[3];    // 0x08
    };

    class CheckResult
    {
    public:
        int m_result;
    };

    template <typename T>
    class VectorBase
    {
    public:
        CheckResult Resize(unsigned __int64 size);
    };

    namespace Instances
    {
    namespace fl_vec
    {
        class Vector_double
        {
        public:
            void lengthSet(Value const& result, unsigned long value);

        private:
            unsigned char m_inheritedState[0x40];
            VectorBase<double> V;   // 0x40
        };
    }
    }
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::lengthSet(Scaleform::GFx::AS3::Value const& result, unsigned long value)
{
    V.Resize(value);
}
}   // namespace f4m_1422cfbb0

// @f4 0x1422cfbd0
namespace f4m_1422cfbd0 {
// src: PC_PDB_2019 0x1422cfbd0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::lengthSet
// Sets the length of the vector, ignoring the resize check result.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    class Value
    {
    public:
        unsigned long Flags;            // 0x00
        unsigned __int64 m_bonus[3];    // 0x08
    };

    class CheckResult
    {
    public:
        int m_result;
    };

    template <typename T>
    class VectorBase
    {
    public:
        CheckResult Resize(unsigned __int64 size);
    };

    namespace Instances
    {
    namespace fl_vec
    {
        class Vector_object
        {
        public:
            void lengthSet(Value const& result, unsigned long value);

        private:
            unsigned char m_inheritedState[0x40];
            VectorBase<long> V;   // 0x40
        };
    }
    }
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::lengthSet(Scaleform::GFx::AS3::Value const& result, unsigned long value)
{
    V.Resize(value);
}
}   // namespace f4m_1422cfbd0

// @f4 0x1422cfbf0
namespace f4m_1422cfbf0 {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                unsigned long m_flags;  // 0x00
            };

            class CheckResult
            {
            public:
                unsigned int m_code;  // 0x00
            };

            template <class T>
            class VectorBase
            {
            public:
                CheckResult Resize(unsigned __int64 size);
            };
        }
    }
}

void FUN_1422cfbf0(void* pThis, const Scaleform::GFx::AS3::Value& result, unsigned int value)
{
    ((Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>*)((char*)pThis + 0x40))->Resize(value);
}
}   // namespace f4m_1422cfbf0

// @f4 0x1422cfc10
namespace f4m_1422cfc10 {
// src: PC_PDB_2019 0x1422cfc10
//
// Vector_uint::lengthSet: the length setter only has to resize the typed vector
// base, which answers with a result the setter drops.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

class CheckResult
{
};

template <typename T>
class VectorBase
{
public:
	CheckResult Resize(unsigned __int64 value);
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
	void lengthSet(const Value& result, unsigned long value);

private:
	unsigned char m_instanceState[0x40];
	VectorBase<unsigned long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::lengthSet(const Scaleform::GFx::AS3::Value& result,
                                                                  unsigned long value)
{
	m_base.Resize(value);
}
}   // namespace f4m_1422cfc10

// @f4 0x1422cfc30
namespace f4m_1422cfc30 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422cfc30)

struct Heap_1422cfc30 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_1422cfc30 {
    uint64_t f0[6];
    Heap_1422cfc30* MHeap;
};

struct Traits_1422cfc30 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_1422cfc30 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_1422cfc30 {
    uint8_t data[80];
};

struct Pickable_1422cfc30 {
    Traits_1422cfc30* p;
    Pickable_1422cfc30(Traits_1422cfc30* q) : p(q) {}
    Pickable_1422cfc30(const Pickable_1422cfc30& o) : p(o.p) {}
};

extern "C" void* DAT_142ee6620;
extern "C" void* DAT_142ee67a0;
extern "C" void FUN_142165860(Traits_1422cfc30* t, VM_1422cfc30* vm, void* ci);
extern "C" InstTraits_1422cfc30* FUN_1421658c0(InstTraits_1422cfc30* t, VM_1422cfc30* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_1422cfc30* t, InstTraits_1422cfc30* it);
extern "C" void FUN_14205f840(Ctor_1422cfc30* c, Traits_1422cfc30* t);

Pickable_1422cfc30 FUN_1422cfc30(VM_1422cfc30& vm) {
    Heap_1422cfc30* heap = vm.MHeap;
    Traits_1422cfc30* mem = static_cast<Traits_1422cfc30*>(heap->Alloc(0xd0, 0));
    Pickable_1422cfc30 result(mem ? (FUN_142165860(mem, &vm, &DAT_142ee6620), mem->vftable = &DAT_142ee67a0, mem) : nullptr);
    InstTraits_1422cfc30* mem2 = static_cast<InstTraits_1422cfc30*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? FUN_1421658c0(mem2, &vm, &DAT_142ee6620) : nullptr);
    Ctor_1422cfc30* mem3 = static_cast<Ctor_1422cfc30*>(heap->Alloc(0x50, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_1422cfc30

// @f4 0x1422cfd10
namespace f4m_1422cfd10 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422cfd10)

struct Heap_1422cfd10 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_1422cfd10 {
    uint64_t f0[6];
    Heap_1422cfd10* MHeap;
};

struct Traits_1422cfd10 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_1422cfd10 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_1422cfd10 {
    uint8_t data[80];
};

struct Pickable_1422cfd10 {
    Traits_1422cfd10* p;
    Pickable_1422cfd10(Traits_1422cfd10* q) : p(q) {}
    Pickable_1422cfd10(const Pickable_1422cfd10& o) : p(o.p) {}
};

extern "C" void* DAT_142ee63e0;
extern "C" void* DAT_142ee6800;
extern "C" void FUN_142165860(Traits_1422cfd10* t, VM_1422cfd10* vm, void* ci);
extern "C" InstTraits_1422cfd10* FUN_1421658c0(InstTraits_1422cfd10* t, VM_1422cfd10* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_1422cfd10* t, InstTraits_1422cfd10* it);
extern "C" void FUN_14205f840(Ctor_1422cfd10* c, Traits_1422cfd10* t);

Pickable_1422cfd10 FUN_1422cfd10(VM_1422cfd10& vm) {
    Heap_1422cfd10* heap = vm.MHeap;
    Traits_1422cfd10* mem = static_cast<Traits_1422cfd10*>(heap->Alloc(0xd0, 0));
    Pickable_1422cfd10 result(mem ? (FUN_142165860(mem, &vm, &DAT_142ee63e0), mem->vftable = &DAT_142ee6800, mem) : nullptr);
    InstTraits_1422cfd10* mem2 = static_cast<InstTraits_1422cfd10*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? FUN_1421658c0(mem2, &vm, &DAT_142ee63e0) : nullptr);
    Ctor_1422cfd10* mem3 = static_cast<Ctor_1422cfd10*>(heap->Alloc(0x50, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_1422cfd10

// @f4 0x1422cfdf0
namespace f4m_1422cfdf0 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422cfdf0)

struct Heap_1422cfdf0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_1422cfdf0 {
    uint64_t f0[6];
    Heap_1422cfdf0* MHeap;
};

struct Traits_1422cfdf0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_1422cfdf0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_1422cfdf0 {
    uint8_t data[80];
};

struct Pickable_1422cfdf0 {
    Traits_1422cfdf0* p;
    Pickable_1422cfdf0(Traits_1422cfdf0* q) : p(q) {}
    Pickable_1422cfdf0(const Pickable_1422cfdf0& o) : p(o.p) {}
};

extern "C" void* DAT_142ee6440;
extern "C" void* DAT_142ee66e0;
extern "C" void FUN_142165860(Traits_1422cfdf0* t, VM_1422cfdf0* vm, void* ci);
extern "C" InstTraits_1422cfdf0* FUN_1421658c0(InstTraits_1422cfdf0* t, VM_1422cfdf0* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_1422cfdf0* t, InstTraits_1422cfdf0* it);
extern "C" void FUN_14205f840(Ctor_1422cfdf0* c, Traits_1422cfdf0* t);

Pickable_1422cfdf0 FUN_1422cfdf0(VM_1422cfdf0& vm) {
    Heap_1422cfdf0* heap = vm.MHeap;
    Traits_1422cfdf0* mem = static_cast<Traits_1422cfdf0*>(heap->Alloc(0xd0, 0));
    Pickable_1422cfdf0 result(mem ? (FUN_142165860(mem, &vm, &DAT_142ee6440), mem->vftable = &DAT_142ee66e0, mem) : nullptr);
    InstTraits_1422cfdf0* mem2 = static_cast<InstTraits_1422cfdf0*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? FUN_1421658c0(mem2, &vm, &DAT_142ee6440) : nullptr);
    Ctor_1422cfdf0* mem3 = static_cast<Ctor_1422cfdf0*>(heap->Alloc(0x50, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_1422cfdf0

// @f4 0x1422cfed0
namespace f4m_1422cfed0 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422cfed0)

struct Heap_1422cfed0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_1422cfed0 {
    uint64_t f0[6];
    Heap_1422cfed0* MHeap;
};

struct Traits_1422cfed0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_1422cfed0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_1422cfed0 {
    uint8_t data[80];
};

struct Pickable_1422cfed0 {
    Traits_1422cfed0* p;
    Pickable_1422cfed0(Traits_1422cfed0* q) : p(q) {}
    Pickable_1422cfed0(const Pickable_1422cfed0& o) : p(o.p) {}
};

extern "C" void* DAT_142ee64a0;
extern "C" void* DAT_142ee6860;
extern "C" void FUN_142165860(Traits_1422cfed0* t, VM_1422cfed0* vm, void* ci);
extern "C" InstTraits_1422cfed0* FUN_1421658c0(InstTraits_1422cfed0* t, VM_1422cfed0* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_1422cfed0* t, InstTraits_1422cfed0* it);
extern "C" void FUN_14205f840(Ctor_1422cfed0* c, Traits_1422cfed0* t);

Pickable_1422cfed0 FUN_1422cfed0(VM_1422cfed0& vm) {
    Heap_1422cfed0* heap = vm.MHeap;
    Traits_1422cfed0* mem = static_cast<Traits_1422cfed0*>(heap->Alloc(0xd0, 0));
    Pickable_1422cfed0 result(mem ? (FUN_142165860(mem, &vm, &DAT_142ee64a0), mem->vftable = &DAT_142ee6860, mem) : nullptr);
    InstTraits_1422cfed0* mem2 = static_cast<InstTraits_1422cfed0*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? FUN_1421658c0(mem2, &vm, &DAT_142ee64a0) : nullptr);
    Ctor_1422cfed0* mem3 = static_cast<Ctor_1422cfed0*>(heap->Alloc(0x50, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_1422cfed0

// @f4 0x1422cffb0
namespace f4m_1422cffb0 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422cffb0)

struct Heap_1422cffb0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_1422cffb0 {
    uint64_t f0[6];
    Heap_1422cffb0* MHeap;
};

struct Traits_1422cffb0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_1422cffb0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_1422cffb0 {
    uint8_t data[80];
};

struct Pickable_1422cffb0 {
    Traits_1422cffb0* p;
    Pickable_1422cffb0(Traits_1422cffb0* q) : p(q) {}
    Pickable_1422cffb0(const Pickable_1422cffb0& o) : p(o.p) {}
};

extern "C" void* DAT_142ee6500;
extern "C" void* DAT_142ee68c0;
extern "C" void FUN_142165860(Traits_1422cffb0* t, VM_1422cffb0* vm, void* ci);
extern "C" InstTraits_1422cffb0* FUN_1421658c0(InstTraits_1422cffb0* t, VM_1422cffb0* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_1422cffb0* t, InstTraits_1422cffb0* it);
extern "C" void FUN_14205f840(Ctor_1422cffb0* c, Traits_1422cffb0* t);

Pickable_1422cffb0 FUN_1422cffb0(VM_1422cffb0& vm) {
    Heap_1422cffb0* heap = vm.MHeap;
    Traits_1422cffb0* mem = static_cast<Traits_1422cffb0*>(heap->Alloc(0xd0, 0));
    Pickable_1422cffb0 result(mem ? (FUN_142165860(mem, &vm, &DAT_142ee6500), mem->vftable = &DAT_142ee68c0, mem) : nullptr);
    InstTraits_1422cffb0* mem2 = static_cast<InstTraits_1422cffb0*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? FUN_1421658c0(mem2, &vm, &DAT_142ee6500) : nullptr);
    Ctor_1422cffb0* mem3 = static_cast<Ctor_1422cffb0*>(heap->Alloc(0x50, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_1422cffb0
