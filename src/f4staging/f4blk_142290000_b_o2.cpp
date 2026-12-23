// src/f4staging/f4blk_142290000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14229b4a0
namespace f4m_14229b4a0 {
// Empty stub: returns immediately without touching any state.
void FUN_14229b4a0() {
}
}   // namespace f4m_14229b4a0

// @f4 0x14229b4b0
namespace f4m_14229b4b0 {
// src: PC_PDB_2019 0x14229b4b0

namespace Scaleform
{
namespace Render
{
class TreeNode
{
public:
    virtual ~TreeNode();
};

class TreeText : public TreeNode
{
public:
    void NotifyLayoutChanged();
};

namespace Text
{
class DocView
{
public:
    class DocumentListener
    {
    public:
        virtual void View_OnChanged(DocView& view);
    };
};
}
}

namespace GFx
{
class DisplayObjectBase
{
public:
    Render::TreeNode* GetRenderNode() const;
};

class TextField : public DisplayObjectBase
{
public:
    class TextDocumentListener : public Render::Text::DocView::DocumentListener
    {
    public:
        virtual void View_OnChanged(Render::Text::DocView& view);
    };

    // The listener is embedded in the text field after its display-object state; its engine
    // layout is not part of the shared include set, so the owner is reached from the prefix
    // length the listener is placed at.
    TextDocumentListener DocumentListener;
};
}
}

void Scaleform::GFx::TextField::TextDocumentListener::View_OnChanged(Scaleform::Render::Text::DocView& view)
{
    Scaleform::GFx::TextField* ptextField = (Scaleform::GFx::TextField*)((char*)this - 0x130);
    Scaleform::Render::TreeText* ptext = (Scaleform::Render::TreeText*)ptextField->GetRenderNode();
    ptext->NotifyLayoutChanged();
}
}   // namespace f4m_14229b4b0

// @f4 0x14229b4d0
namespace f4m_14229b4d0 {
// Empty stub: returns immediately without touching any state.
void FUN_14229b4d0() {
}
}   // namespace f4m_14229b4d0

// @f4 0x14229b4e0
namespace f4m_14229b4e0 {
struct Result_14229b4e0
{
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
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
};

struct Object_14229b4e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Result_14229b4e0* unk20();
};

void FUN_14229b4e0(uint8_t* base)
{
    uint8_t count = base[-0xc3];
    if (count == 0)
        return;

    uint8_t* objAddr = (uint8_t*)((uint32_t*)base + count);
    objAddr += -0x130;
    Object_14229b4e0* obj = (Object_14229b4e0*)objAddr;
    Result_14229b4e0* result = obj->unk20();
    result->unke0();
}
}   // namespace f4m_14229b4e0

// @f4 0x14229b520
namespace f4m_14229b520 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_14229b520()
{
    return false;
}
}   // namespace f4m_14229b520

// @f4 0x14229b670
namespace f4m_14229b670 {
// Empty stub: returns immediately without touching any state.
void FUN_14229b670() {
}
}   // namespace f4m_14229b670

// @f4 0x14229b680
namespace f4m_14229b680 {
struct Result_14229b680
{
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
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
};

struct Object_14229b680
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Result_14229b680* unk20();
};

void FUN_14229b680(uint8_t* base)
{
    uint8_t count = base[-0xc3];
    if (count == 0)
        return;

    uint8_t* objAddr = (uint8_t*)((uint32_t*)base + count);
    objAddr += -0x130;
    Object_14229b680* obj = (Object_14229b680*)objAddr;
    Result_14229b680* result = obj->unk20();
    result->unke0();
}
}   // namespace f4m_14229b680

// @f4 0x14229b6c0
namespace f4m_14229b6c0 {
// Empty stub: returns immediately without touching any state.
void FUN_14229b6c0() {
}
}   // namespace f4m_14229b6c0

// @f4 0x14229b6d0
namespace f4m_14229b6d0 {
struct Result_14229b6d0
{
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
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
};

struct Object_14229b6d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Result_14229b6d0* unk20();
};

void FUN_14229b6d0(uint8_t* base)
{
    uint8_t count = base[-0xc3];
    if (count == 0)
        return;

    uint8_t* objAddr = (uint8_t*)((uint32_t*)base + count);
    objAddr += -0x130;
    Object_14229b6d0* obj = (Object_14229b6d0*)objAddr;
    Result_14229b6d0* result = obj->unk20();
    result->unke0();
}
}   // namespace f4m_14229b6d0

// @f4 0x14229b710
namespace f4m_14229b710 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_14229b710()
{
    return false;
}
}   // namespace f4m_14229b710

// @f4 0x14229bb50
namespace f4m_14229bb50 {
// Scaleform GFx AS3 method thunk: converts the first argument to an unsigned integer and, unless that
// raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Value
{
public:
    void* GetObject() const { return value; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

inline void Coerce(const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(const Value& v, unsigned long& result) { v.Convert2UInt32(result); }

// Converted arguments of a one-argument native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
            Coerce(argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_utils { 
class ByteArray : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*DAT_146580bf0)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x14229bb50
template <>
void ThunkFunc1<Instances::fl_utils::ByteArray, 4, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_146580bf0)(args.Result, args.a0);
}
}   // namespace f4m_14229bb50

// @f4 0x14229bc30
namespace f4m_14229bc30 {
// Scaleform GFx AS3 method thunk: converts the first argument to an unsigned integer and, unless that
// raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Value
{
public:
    void* GetObject() const { return value; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

inline void Coerce(const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(const Value& v, unsigned long& result) { v.Convert2UInt32(result); }

// Converted arguments of a one-argument native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
            Coerce(argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_utils { 
class ByteArray : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*DAT_146580c10)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x14229bc30
template <>
void ThunkFunc1<Instances::fl_utils::ByteArray, 6, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_146580c10)(args.Result, args.a0);
}
}   // namespace f4m_14229bc30

// @f4 0x14229bd10
namespace f4m_14229bd10 {
// Scaleform GFx AS3 method thunk: converts the first argument to an unsigned integer and, unless that
// raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Value
{
public:
    void* GetObject() const { return value; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

inline void Coerce(const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(const Value& v, unsigned long& result) { v.Convert2UInt32(result); }

// Converted arguments of a one-argument native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
            Coerce(argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_utils { 
class ByteArray : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*DAT_146580c30)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x14229bd10
template <>
void ThunkFunc1<Instances::fl_utils::ByteArray, 8, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_146580c30)(args.Result, args.a0);
}
}   // namespace f4m_14229bd10

// @f4 0x14229bd80
namespace f4m_14229bd80 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580c48;
extern void (*DAT_146580c40)(uint64_t, void*, Object*, void*);

void FUN_14229bd80(int32_t first, void* second, Object* object, void* value)
{
    DAT_146580c40(DAT_146580c48 + object->unknown010, value, object, value);
}
}   // namespace f4m_14229bd80

// @f4 0x14229bda0
namespace f4m_14229bda0 {
extern "C" int32_t DAT_146580c58;
extern "C" void (*DAT_146580c50)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_14229bda0(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_146580c50(DAT_146580c58 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_14229bda0

// @f4 0x14229bdc0
namespace f4m_14229bdc0 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo DAT_142ee09e0;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void FUN_142166e80(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* FUN_142166ee0(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142ee23a0[];
extern const void* const DAT_142ee2400[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_utils
{
class Endian : public Traits
{
private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        FUN_142166e80(this, vm, info);
    }
};
}

namespace fl_utils
{
class Endian : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Endian(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ee23a0;
    }

    char TraitState[0xc8];
};
}
}

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace
{
class EndianClass : public Class
{
public:
    __declspec(nothrow) explicit EndianClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ee2400;
        bigEndian = "bigEndian";
        littleEndian = "littleEndian";
    }

private:
    const char* bigEndian;
    const char* littleEndian;
};
}

namespace ClassTraits
{
namespace fl_utils
{
// src: PC_PDB_2019 0x14229bdc0
Pickable<Traits> Endian::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Endian), 0)) Endian(vm, DAT_142ee09e0));
    InstanceTraits::fl_utils::Endian* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_utils::Endian), 0)) InstanceTraits::fl_utils::Endian;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? FUN_142166ee0(instance, vm, DAT_142ee09e0) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(EndianClass), 0)) EndianClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_14229bdc0

// @f4 0x14229bf30
namespace f4m_14229bf30 {
extern "C" int32_t DAT_146580e88;
extern "C" void (*DAT_146580e80)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_14229bf30(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_146580e80(DAT_146580e88 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_14229bf30
