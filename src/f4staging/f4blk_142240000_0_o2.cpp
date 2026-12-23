// src/f4staging/f4blk_142240000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142240100
namespace f4m_142240100 {
// src: PC_PDB_2019 0x142240100
void FUN_1420c6890(void *object) throw();
extern char DAT_142f07e60[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void FUN_142240100(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(DAT_142f07e60), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_142240100

// @f4 0x142240170
namespace f4m_142240170 {
// src: PC_PDB_2019 0x142240170
void FUN_1420c6890(void *object) throw();
extern char DAT_142ed9c30[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void FUN_142240170(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(DAT_142ed9c30), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_142240170

// @f4 0x1422401e0
namespace f4m_1422401e0 {
// src: PC_PDB_2019 0x1422401e0
void FUN_1420c6890(void *object) throw();
extern char DAT_142f0d050[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void FUN_1422401e0(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(DAT_142f0d050), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_1422401e0

// @f4 0x142240250
namespace f4m_142240250 {
// src: PC_PDB_2019 0x142240250
void FUN_1420c6890(void *object) throw();
extern char DAT_142f0a070[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void FUN_142240250(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(DAT_142f0a070), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_142240250

// @f4 0x1422402c0
namespace f4m_1422402c0 {
// src: PC_PDB_2019 0x1422402c0
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject * __ptr64>

namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
class Value;

void FUN_1420c6b30(Value & v);
void FUN_1420c6890(Value & v);

namespace Instances { namespace fl_display { class DisplayObject; } }

struct TypeInfo
{
    unsigned    Type;
};

union VU
{
    void *      Ptr;
    double      Number;
    bool        Boolean;
    int         Int32;
    unsigned    UInt32;
    __int64     Qwords[2];
};

struct Extra
{
    unsigned __int64    Bits;
};

class Value
{
public:
    enum ValueType
    {
        VT_Undefined    = 0,
        VT_Object       = 9
    };
    enum
    {
        VF_WeakRef      = 0x200
    };

    unsigned long   Flags;
    Extra           Bonus;
    VU              value;

    Value() : Flags(VT_Undefined) { Bonus.Bits = 0; }

    void Release()
    {
        ValueType type = (ValueType)(Flags & 0x1F);
        if (type > VT_Object)
        {
            bool weak = (Flags & VF_WeakRef) != 0;
            if (weak)
                FUN_1420c6b30(*this);
            else
                FUN_1420c6890(*this);
        }
    }
};

void FUN_1420852c0(VM & vm, const TypeInfo & type, Value & result, const Value & v);

extern const TypeInfo DAT_142ed8680;

template<class T>
void ReadArg(VM & vm, unsigned int n, T & result, unsigned int argc, const Value * argv)
{
    if (argc > n)
    {
        Value v;
        FUN_1420852c0(vm, DAT_142ed8680, v, argv[n]);
        result = static_cast<T>(v.value.Ptr);
        v.Release();
    }
}

template void ReadArg<Instances::fl_display::DisplayObject *>(VM & vm, unsigned int n,
    Instances::fl_display::DisplayObject * & result, unsigned int argc, const Value * argv);

}}}
}   // namespace f4m_1422402c0

// @f4 0x142240330
namespace f4m_142240330 {
// src: PC_PDB_2019 0x142240330
void FUN_1420c6890(void *object) throw();
extern char DAT_142ee34d0[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void FUN_142240330(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(DAT_142ee34d0), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_142240330

// @f4 0x1422403a0
namespace f4m_1422403a0 {
// src: PC_PDB_2019 0x1422403a0
void FUN_1420c6890(void *object) throw();
extern char DAT_142f0a010[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void FUN_1422403a0(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(DAT_142f0a010), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_1422403a0

// @f4 0x142240410
namespace f4m_142240410 {
struct Variant_142245810;

struct ArrayItem_142240410
{
    uint64_t unk00;     
    uint64_t unk08;     
    uint64_t unk10;     
    uint64_t unk18;     
};

struct LocalData_142240410
{
    int flags;          
    int unk04;          
    void* unk08;        
    void* result;       
};

struct LookupObject_142240410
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
    virtual bool unk58(void* item, LocalData_142240410* local) = 0;
};

struct Object_142240410
{
    uint64_t unk00;     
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
    uint64_t unka0;     
    uint64_t unka8;     
    uint64_t unkb0;     
    uint64_t unkb8;     
    uint64_t unkc0;     
    uint64_t unkc8;     
    uint64_t unkd0;     
    uint64_t unkd8;     
    uint64_t unke0;     
    uint64_t unke8;     
    uint64_t unkf0;     
    uint64_t unkf8;     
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
    uint64_t unk1a0;    
    uint64_t unk1a8;    
    uint64_t unk1b0;    
    uint64_t unk1b8;    
    uint64_t unk1c0;    
    uint64_t unk1c8;    
    uint64_t unk1d0;    
    LookupObject_142240410* unk1d8; 
};
void FUN_1420c6b30(Variant_142245810*);
void FUN_1420c6890(Variant_142245810*);

void FUN_142240410(Object_142240410* object, uint32_t index, void** out, uint32_t limit, ArrayItem_142240410* base)
{
    if (limit <= index)
        return;

    LookupObject_142240410* lookup = object->unk1d8;

    LocalData_142240410 local;
    local.flags = 0;
    local.unk08 = 0;

    ArrayItem_142240410* item = &base[index];
    if (lookup->unk58(item, &local))
        *out = local.result;

    int flags = local.flags;
    if ((flags & 0x1f) > 9)
    {
        if ((uint8_t)((uint32_t)flags >> 9) & 1)
            FUN_1420c6b30((Variant_142245810*)&local);
        else
            FUN_1420c6890((Variant_142245810*)&local);
    }
}
}   // namespace f4m_142240410

// @f4 0x142240490
namespace f4m_142240490 {
// src: PC_PDB_2019 0x142240490
void FUN_1420c6890(void *object) throw();
extern char DAT_142f09120[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void FUN_142240490(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(DAT_142f09120), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_142240490

// @f4 0x142240500
namespace f4m_142240500 {
// src: PC_PDB_2019 0x142240500
void FUN_1420c6890(void *object) throw();
extern char DAT_142f09060[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void FUN_142240500(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(DAT_142f09060), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_142240500

// @f4 0x142240570
namespace f4m_142240570 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
struct TypeInfo;
extern const TypeInfo DAT_142f068c0;

class Value;
void FUN_1420c6890(Value* v) throw();

class Value
{
public:
    enum { kKindMask = 0x1f, kWeakBit = 0x200 };

    Value() : Flags(0) { Bonus.pWeak = 0; }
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
    void* pObject;
    void* extra;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_media { class SoundTransform; } }

// src: PC_PDB_2019 0x142240570
template <class T>
void ReadArg(VM& vm, unsigned int n, T& result, unsigned int argc, const Value* argv);

template <>
void ReadArg<Instances::fl_media::SoundTransform*>(VM& vm, unsigned int n, Instances::fl_media::SoundTransform*& result, unsigned int argc, const Value* argv)
{
    if (argc > n)
    {
        Value v;
        Impl::CoerceInternal(vm, DAT_142f068c0, v, argv[n]);
        result = static_cast<Instances::fl_media::SoundTransform*>(v.pObject);
    }
}

}}}
}   // namespace f4m_142240570

// @f4 0x1422405e0
namespace f4m_1422405e0 {
// src: PC_PDB_2019 0x1422405e0
void FUN_1420c6890(void *object) throw();
extern char DAT_142ed7ff0[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void FUN_1422405e0(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(DAT_142ed7ff0), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_1422405e0

// @f4 0x142240650
namespace f4m_142240650 {
// src: PC_PDB_2019 0x142240650
void FUN_1420c6890(void *object) throw();
extern char DAT_142f090c0[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void FUN_142240650(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(DAT_142f090c0), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_142240650

// @f4 0x1422406c0
namespace f4m_1422406c0 {
// src: PC_PDB_2019 0x1422406c0
void FUN_1420c6890(void *object) throw();
extern char DAT_142f08db8[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void FUN_1422406c0(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(DAT_142f08db8), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_1422406c0

// @f4 0x142240730
namespace f4m_142240730 {
// src: PC_PDB_2019 0x142240730
void FUN_1420c6890(void *object) throw();
extern char DAT_142ee5380[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void FUN_142240730(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(DAT_142ee5380), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_142240730

// @f4 0x1422407a0
namespace f4m_1422407a0 {
// src: PC_PDB_2019 0x1422407a0
void FUN_1420c6890(void *object) throw();
extern char DAT_142ee5440[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void FUN_1422407a0(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(DAT_142ee5440), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_1422407a0

// @f4 0x142240810
namespace f4m_142240810 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
struct TypeInfo;
extern const TypeInfo DAT_142ee5240;

class Value;
void FUN_1420c6890(Value* v) throw();

class Value
{
public:
    enum { kKindMask = 0x1f, kWeakBit = 0x200 };

    Value() : Flags(0) { Bonus.pWeak = 0; }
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
    void* pObject;
    void* extra;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_vec { class Vector_object; } }

// src: PC_PDB_2019 0x142240810
template <class T>
void ReadArg(VM& vm, unsigned int n, T& result, unsigned int argc, const Value* argv);

template <>
void ReadArg<Instances::fl_vec::Vector_object*>(VM& vm, unsigned int n, Instances::fl_vec::Vector_object*& result, unsigned int argc, const Value* argv)
{
    if (argc > n)
    {
        Value v;
        Impl::CoerceInternal(vm, DAT_142ee5240, v, argv[n]);
        result = static_cast<Instances::fl_vec::Vector_object*>(v.pObject);
    }
}

}}}
}   // namespace f4m_142240810

// @f4 0x142240880
namespace f4m_142240880 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
struct TypeInfo;
extern const TypeInfo DAT_142ee53e0;

class Value;
void FUN_1420c6890(Value* v) throw();

class Value
{
public:
    enum { kKindMask = 0x1f, kWeakBit = 0x200 };

    Value() : Flags(0) { Bonus.pWeak = 0; }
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
    void* pObject;
    void* extra;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_vec { class Vector_uint; } }

// src: PC_PDB_2019 0x142240880
template <class T>
void ReadArg(VM& vm, unsigned int n, T& result, unsigned int argc, const Value* argv);

template <>
void ReadArg<Instances::fl_vec::Vector_uint*>(VM& vm, unsigned int n, Instances::fl_vec::Vector_uint*& result, unsigned int argc, const Value* argv)
{
    if (argc > n)
    {
        Value v;
        Impl::CoerceInternal(vm, DAT_142ee53e0, v, argv[n]);
        result = static_cast<Instances::fl_vec::Vector_uint*>(v.pObject);
    }
}

}}}
}   // namespace f4m_142240880

// @f4 0x1422408f0
namespace f4m_1422408f0 {
struct Source_142241fb0;
struct Variant_142245810;

struct Variant_1422408f0 {
    int32_t bits;        
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};
void FUN_14207db50(Source_142241fb0*);
void FUN_14207dae0(Source_142241fb0*);
void FUN_142080fd0(Variant_1422408f0* variant, Variant_1422408f0* other);
void FUN_1420c6b30(Variant_142245810*);
void FUN_1420c6890(Variant_142245810*);

void FUN_1422408f0(Variant_1422408f0* self, Variant_1422408f0* other)
{
    Variant_1422408f0 temp;
    temp.bits = self->bits;
    temp.unk08 = self->unk08;
    temp.unk10 = self->unk10;
    temp.unk18 = self->unk18;

    int bitsCopy = self->bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            FUN_14207db50((Source_142241fb0*)self);
        else
            FUN_14207dae0((Source_142241fb0*)self);
    }

    temp.unk20 = self->unk20;
    FUN_142080fd0(self, other);
    self->unk20 = other->unk20;
    FUN_142080fd0(other, &temp);
    other->unk20 = temp.unk20;

    int tempBits = temp.bits;
    if ((tempBits & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)tempBits >> 9) & 1)
            FUN_1420c6b30((Variant_142245810*)&temp);
        else
            FUN_1420c6890((Variant_142245810*)&temp);
    }
}
}   // namespace f4m_1422408f0

// @f4 0x142240eb0
namespace f4m_142240eb0 {
struct Variant_142245810;

struct ResultHolder_142240eb0 {
    uint32_t flags;      
    uint32_t unk04;
    uint64_t value;      
    uint64_t unk10;
};

struct Provider_142240eb0 {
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
    virtual bool unk58(void* arg, ResultHolder_142240eb0* result);
};

struct Owner_142240eb0 {
    uint8_t unk000[0x1d8];
    Provider_142240eb0* provider;   
};
void FUN_1420c6b30(Variant_142245810*);
void FUN_1420c6890(Variant_142245810*);

Owner_142240eb0* FUN_142240eb0(Owner_142240eb0* owner, Owner_142240eb0* source, uint64_t* outValue, void* arg)
{
    ResultHolder_142240eb0 result;
    result.flags = 0;
    result.value = 0;

    if (source->provider->unk58(arg, &result))
        *outValue = result.unk10;

    uint32_t flags = result.flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        if ((uint8_t)((flags >> 9) & 1))
            FUN_1420c6b30((Variant_142245810*)&result);
        else
            FUN_1420c6890((Variant_142245810*)&result);
    }

    return owner;
}
}   // namespace f4m_142240eb0
