// src/f4staging/f4blk_1423c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1423c6180
namespace f4m_1423c6180 {
struct Slot_1423c94a0;

struct Slot_1423c6180 {
    uint8_t unk00[0x20];
};

struct Source_1423c6180 {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct Result_1423c6180 {
    uint64_t value00;
    uint64_t value08;
    uint64_t value10;
    uint64_t value18;
    uint64_t value20;
};
uint8_t* FUN_1420872e0(Slot_1423c94a0*,uint32_t*,uint64_t*);

Result_1423c6180* FUN_1423c6180(Result_1423c6180* result, uint64_t a, uint64_t b, uint32_t count,
                                Slot_1423c6180* slots, uint64_t* source)
{
    uint32_t scratch;
    result->value08 = b;
    result->value00 = a;
    result->value10 = 0;
    result->value18 = source[0];
    if (count != 0)
        FUN_1420872e0((Slot_1423c94a0*)(&slots[0]), &scratch, &result->value18);
    result->value20 = source[1];
    if (*(uint8_t*)((uint8_t*)a + 0xa8) == 0 && count > 1)
        FUN_1420872e0((Slot_1423c94a0*)(&slots[1]), &scratch, &result->value20);
    return result;
}
}   // namespace f4m_1423c6180

// @f4 0x1423c6400
namespace f4m_1423c6400 {
extern char DAT_142f08db8;

struct Variable_1423c6400
{
    uint32_t flags;             // 0x00 (low 5 bits: type, bit 9: kind)
    uint32_t pad04;
    void* data;                 // 0x08
    void* result;               // 0x10

    int8_t Type() const { return flags & 0x1f; }
    bool IsHeap() const { return (flags >> 9) & 1; }
};

struct Owner_1423c6400
{
    char pad00[0xa8];
    uint8_t flag;               // 0xa8
};

struct Settings_1423c6400
{
    void* value;                // 0x00
    uint8_t option;             // 0x08
};

struct Extra_1423c6400
{
    char pad00[0x20];
    char member[1];             // 0x20
};

void FUN_1420852c0(Owner_1423c6400* owner, void* name, Variable_1423c6400* out, Extra_1423c6400* extra);
void FUN_1420c6b30(Variable_1423c6400* variable);
void FUN_1420c6890(Variable_1423c6400* variable);
uint8_t FUN_142086f10(void* member);

struct Binding_1423c6400
{
    Owner_1423c6400* owner;     // 0x00
    void* second;               // 0x08
    uint8_t unused10;           // 0x10
    void* value;                // 0x18
    uint8_t option;             // 0x20

    Binding_1423c6400* FUN_1423c6400(Owner_1423c6400* ownerIn, void* secondIn, uint32_t count, Extra_1423c6400* extra, Settings_1423c6400* settings);
};

Binding_1423c6400* Binding_1423c6400::FUN_1423c6400(Owner_1423c6400* ownerIn, void* secondIn, uint32_t count, Extra_1423c6400* extra, Settings_1423c6400* settings)
{
    owner = ownerIn;
    second = secondIn;
    unused10 = 0;
    value = settings->value;
    if (count)
    {
        Variable_1423c6400 variable;
        variable.flags = 0;
        variable.data = 0;
        FUN_1420852c0(ownerIn, &DAT_142f08db8, &variable, extra);
        value = variable.result;
        int32_t type = variable.flags & 0x1f;
        bool heap = variable.IsHeap();
        if (type > 9)
        {
            if (heap)
                FUN_1420c6b30(&variable);
            else
                FUN_1420c6890(&variable);
        }
    }
    option = settings->option;
    if (!ownerIn->flag && count > 1)
        option = FUN_142086f10(extra->member);
    return this;
}
}   // namespace f4m_1423c6400

// @f4 0x1423c6600
namespace f4m_1423c6600 {
// src: reasoned name
struct Result_1423c6600 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: reasoned name
struct Context_1423c6600 {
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
    uint8_t flag;   // 0xa8
};

// src: reasoned name
struct Source_1423c6600 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// src: reasoned name
struct Frame_1423c6600 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

// src: reasoned name
struct Variant_1423c6600 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result_1423c6600* FUN_1423c5a20(Result_1423c6600* self, Context_1423c6600* context, void* arg3, uint32_t count, Frame_1423c6600* frame, Source_1423c6600* source);
void FUN_1420852c0(Context_1423c6600* context, const void* name, Variant_1423c6600* out, uint64_t* slot);
void FUN_1420c6b30(Variant_1423c6600* variant);
void FUN_1420c6890(Variant_1423c6600* variant);
extern char DAT_142f08db8;

inline void Variant_1423c6600::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            FUN_1420c6b30(this);
        else
            FUN_1420c6890(this);
    }
}

Result_1423c6600* FUN_1423c6600(Result_1423c6600* self, Context_1423c6600* context, void* arg3, uint32_t count, Frame_1423c6600* frame, Source_1423c6600* source)
{
    FUN_1423c5a20(self, context, arg3, count, frame, source);
    self->unk20 = source->unk10;
    if (context->flag == 0 && count > 2) {
        Variant_1423c6600 variant;
        variant.bits = 0;
        variant.value = 0;
        FUN_1420852c0(context, &DAT_142f08db8, &variant, &frame->unk40);
        self->unk20 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace f4m_1423c6600

// @f4 0x1423c66d0
namespace f4m_1423c66d0 {
struct PropertyName;
struct ScriptContext;
struct CallReceiver;
struct CallArguments;
struct ScriptValue;

extern const PropertyName DAT_142f08db8;
void FUN_1420852c0(ScriptContext* context, const PropertyName* name,
                   ScriptValue* result, const ScriptValue* argument) throw();
void FUN_1420c6890(ScriptValue* value) throw();
void FUN_1420c6b30(ScriptValue* value) throw();

struct ScriptValue
{
    int32_t flags;
    void* weakReference;
    void* payload;
    void* extendedPayload;

    ScriptValue() : flags(0), weakReference(0) {}

    ~ScriptValue() throw()
    {
        if ((flags & 0x1f) > 9)
        {
            if ((static_cast<uint8_t>(static_cast<uint32_t>(flags) >> 9) & 1) ? true : false)
                FUN_1420c6b30(this);
            else
                FUN_1420c6890(this);
        }
    }
};

struct ScriptContext
{
    static const size_t PropertyReadDisabledOffset = 0xa8;

    bool PropertyReadDisabled() const
    {
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<const bool*>(storage + PropertyReadDisabledOffset);
    }
};

struct ScriptCall
{
    ScriptContext* context;
    CallReceiver* receiver;
    void* result;
    const ScriptValue* arguments;
    void* member;

    ScriptCall* FUN_1423c66d0(ScriptContext* context, CallReceiver* receiver,
                           uint32_t argumentCount, const ScriptValue* arguments,
                           const ScriptValue* defaultMember);
};

void FUN_1423c5bc0(ScriptCall* call, ScriptContext* context, CallReceiver* receiver,
                   uint32_t argumentCount, const ScriptValue* arguments,
                   const ScriptValue* defaultMember);

ScriptCall* ScriptCall::FUN_1423c66d0(ScriptContext* context, CallReceiver* receiver,
                                    uint32_t argumentCount, const ScriptValue* arguments,
                                    const ScriptValue* defaultMember)
{
    FUN_1423c5bc0(this, context, receiver, argumentCount, arguments, defaultMember);
    member = defaultMember->payload;
    if (!context->PropertyReadDisabled() && argumentCount > 2)
    {
        ScriptValue property;
        FUN_1420852c0(context, &DAT_142f08db8, &property, &arguments[2]);
        member = property.payload;
    }
    return this;
}
}   // namespace f4m_1423c66d0

// @f4 0x1423c67a0
namespace f4m_1423c67a0 {
extern "C" void* FUN_1420872e0(const void* apValue, void* apCheckResult, double* apdValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x10
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<double>(const Value& arValue, double& arOut)
{
    CheckResult check;
    FUN_1420872e0(&arValue, &check, &arOut);
}

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_geom
{
class Matrix3D
{
};
}
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 a1;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue<T3>(argv[2], a2);
    }

    T3 a2;                                  // +0x28
};

template class UnboxArgV3<SPtr<Instances::fl_geom::Matrix3D>, Instances::fl_geom::Matrix3D*,
                          Instances::fl_geom::Matrix3D*, double>;
}
}
}

// src: PC_PDB_2019 0x1423c67a0
}   // namespace f4m_1423c67a0

// @f4 0x1423c6830
namespace f4m_1423c6830 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM
{
public:
    char pad00[0xa8];
    bool HandleException;       // 0xa8
};

class CheckResult { public: bool b; };

class Value
{
public:
    unsigned long Flags;
    char pad[0x1c];
    CheckResult Convert2Number(double& v) const;
};

namespace Instances { namespace fl_geom { class Point; } }

template <class T>
class SPtr
{
public:
    T* pObject;
};

template <class T0, class T1> struct DefArgs2
{
    T0 _0;
    T1 _1;
};

template <class T0, class T1, class T2> struct DefArgs3 : public DefArgs2<T0, T1>
{
    T2 _2;
};

template <class T0, class T1, class T2>
class UnboxArgV2
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    char pad[0x28];
};

template <class T0, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<T0, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);
    T3 a2;
};

// src: PC_PDB_2019 0x1423c6830
template <class T0, class T1, class T2, class T3>
UnboxArgV3<T0, T1, T2, T3>::UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
    : UnboxArgV2<T0, T1, T2>(vm, result, argc, argv, da), a2(da._2)
{
    if (!vm.HandleException && argc > 2)
        argv[2].Convert2Number(a2);
}

template class UnboxArgV3<SPtr<Instances::fl_geom::Point>, Instances::fl_geom::Point*, Instances::fl_geom::Point*, double>;

}}}
}   // namespace f4m_1423c6830

// @f4 0x1423c68c0
namespace f4m_1423c68c0 {
// src: PDB 1.10.155
struct Value
{
    char data[0x20];
};

// src: PDB 1.10.155
struct DefArgs3
{
    char pad[0x10];
    bool _2;
};

// src: PDB 1.10.155
struct VM
{
    char pad[0xa8];
    bool HandleException;
};

// src: PDB 1.10.155
struct UnboxArgV3
{
    char pad[0x28];
    bool a2;
};

extern "C" void FUN_1423c6330(UnboxArgV3* self, VM* vm, Value* result, unsigned int argc, const Value* argv, const DefArgs3* da);
extern "C" bool FUN_142086f10(const Value* value);

extern "C" UnboxArgV3* FUN_1423c68c0(UnboxArgV3* self, VM* vm, Value* result, unsigned int argc, const Value* argv, const DefArgs3* da)
{
    FUN_1423c6330(self, vm, result, argc, argv, da);
    self->a2 = da->_2;
    if (!vm->HandleException && argc > 2)
        self->a2 = FUN_142086f10(argv + 2);
    return self;
}
}   // namespace f4m_1423c68c0

// @f4 0x1423c6940
namespace f4m_1423c6940 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_142166e80(ConstructedObject* object);

extern const char DAT_142f0ad40;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1423c6940(ConstructedObject* object)
{
    FUN_142166e80(object);
    object->vtable = &DAT_142f0ad40;
    return object;
}
}   // namespace f4m_1423c6940

// @f4 0x1423c6970
namespace f4m_1423c6970 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0acc0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423c6970();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423c6970()
{
    FUN_142166ee0(this);
    vftable = DAT_142f0acc0;
    return this;
}
}   // namespace f4m_1423c6970

// @f4 0x1423c69a0
namespace f4m_1423c69a0 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned __int64 u78;
};
void FUN_142166f40(Object* apThis);
extern void* DAT_142f0ac20[];

Object* FUN_1423c69a0(Object* apThis)
{
	FUN_142166f40(apThis);
	apThis->pVtable = DAT_142f0ac20;
	apThis->u70 = 0x3ff0000000000000;
	apThis->u60 = 0x3ff0000000000000;
	apThis->u50 = 0x3ff0000000000000;
	apThis->u40 = 0x3ff0000000000000;
	apThis->u78 = 0;
	apThis->u68 = 0;
	apThis->u58 = 0;
	apThis->u48 = 0;
	return apThis;
}
}   // namespace f4m_1423c69a0

// @f4 0x1423c69f0
namespace f4m_1423c69f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b1b0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423c69f0();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423c69f0()
{
    FUN_142166e80(this);
    vftable = DAT_142f0b1b0;
    return this;
}
}   // namespace f4m_1423c69f0

// @f4 0x1423c6a20
namespace f4m_1423c6a20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b130[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423c6a20();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423c6a20()
{
    FUN_142166ee0(this);
    vftable = DAT_142f0b130;
    return this;
}
}   // namespace f4m_1423c6a20

// @f4 0x1423c6a50
namespace f4m_1423c6a50 {
// The class's vftable.
extern const void* const DAT_142f0b090[];
// The CRT memset linked into the game.
void FUN_142936d38(void* destination, int value, size_t size);

// A 4x4 double matrix (Scaleform Matrix4x4<double>).
struct Matrix1423c6a50 {
    double m[4][4];

    void SetIdentity()
    {
        FUN_142936d38(m, 0, sizeof(m));
        m[0][0] = 1.0;
        m[1][1] = 1.0;
        m[2][2] = 1.0;
        m[3][3] = 1.0;
    }
};

struct Object1423c6a50 {
    const void* const* vftable;  // 00
    char pad08[0x38];
    Matrix1423c6a50 matrix;      // 40
    void* extra;                 // C0

    Object1423c6a50* FUN_1423c6a50();
};
// Base class constructor.
void FUN_142166f40(Object1423c6a50* object);

// Constructor: identity matrix, no extra data.
Object1423c6a50* Object1423c6a50::FUN_1423c6a50()
{
    FUN_142166f40(this);
    vftable = DAT_142f0b090;
    matrix.SetIdentity();
    extra = NULL;
    return this;
}
}   // namespace f4m_1423c6a50

// @f4 0x1423c6ac0
namespace f4m_1423c6ac0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b330[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423c6ac0();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423c6ac0()
{
    FUN_142166e80(this);
    vftable = DAT_142f0b330;
    return this;
}
}   // namespace f4m_1423c6ac0

// @f4 0x1423c6af0
namespace f4m_1423c6af0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b2b0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423c6af0();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423c6af0()
{
    FUN_142166ee0(this);
    vftable = DAT_142f0b2b0;
    return this;
}
}   // namespace f4m_1423c6af0

// @f4 0x1423c6b20
namespace f4m_1423c6b20 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
};
extern void* DAT_142f0b210[];
void FUN_142166f40(Object* apThis);

Object* FUN_1423c6b20(Object* apThis)
{
	FUN_142166f40(apThis);
	apThis->pVtable = DAT_142f0b210;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0;
	apThis->u60 = 0;
	apThis->u68 = 0;
	return apThis;
}
}   // namespace f4m_1423c6b20

// @f4 0x1423c6b60
namespace f4m_1423c6b60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b710[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423c6b60();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423c6b60()
{
    FUN_142166e80(this);
    vftable = DAT_142f0b710;
    return this;
}
}   // namespace f4m_1423c6b60

// @f4 0x1423c6b90
namespace f4m_1423c6b90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b690[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423c6b90();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423c6b90()
{
    FUN_142166ee0(this);
    vftable = DAT_142f0b690;
    return this;
}
}   // namespace f4m_1423c6b90

// @f4 0x1423c6bc0
namespace f4m_1423c6bc0 {
uint64_t FUN_142166f40();
double FUN_142937b10(double);

extern double DAT_142f0ba98;
extern unsigned char DAT_142f0b5f0[];
extern double DAT_142f0baa8;

uint64_t FUN_1423c6bc0(uint64_t arg1)
{
    FUN_142166f40();
    const double value2 = DAT_142f0ba98;
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = 0;
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = 0x437a0000;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142f0b5f0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x44) = 0x437a0000;
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = 0x404b800000000000ULL;
    const double callResult2 = FUN_142937b10(value2);
    const double value9 = DAT_142f0baa8;
    *reinterpret_cast<double*>(arg1 + 0x48) = (value9 / callResult2);
    return arg1;
}
}   // namespace f4m_1423c6bc0

// @f4 0x1423c6c30
namespace f4m_1423c6c30 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b4b0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423c6c30();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423c6c30()
{
    FUN_142166e80(this);
    vftable = DAT_142f0b4b0;
    return this;
}
}   // namespace f4m_1423c6c30

// @f4 0x1423c6c60
namespace f4m_1423c6c60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b510[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423c6c60();
};
// Base class constructor.
void FUN_14205f840(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423c6c60()
{
    FUN_14205f840(this);
    vftable = DAT_142f0b510;
    return this;
}
}   // namespace f4m_1423c6c60

// @f4 0x1423c6c90
namespace f4m_1423c6c90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b430[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423c6c90();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423c6c90()
{
    FUN_142166ee0(this);
    vftable = DAT_142f0b430;
    return this;
}
}   // namespace f4m_1423c6c90

// @f4 0x1423c6cc0
namespace f4m_1423c6cc0 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
};
extern void* DAT_142f0b390[];
void FUN_142166f40(Object* apThis);

Object* FUN_1423c6cc0(Object* apThis)
{
	FUN_142166f40(apThis);
	apThis->pVtable = DAT_142f0b390;
	apThis->u40 = 0;
	apThis->u48 = 0;
	return apThis;
}
}   // namespace f4m_1423c6cc0

// @f4 0x1423c6cf0
namespace f4m_1423c6cf0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b8a0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423c6cf0();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423c6cf0()
{
    FUN_142166e80(this);
    vftable = DAT_142f0b8a0;
    return this;
}
}   // namespace f4m_1423c6cf0

// @f4 0x1423c6d20
namespace f4m_1423c6d20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b820[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423c6d20();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423c6d20()
{
    FUN_142166ee0(this);
    vftable = DAT_142f0b820;
    return this;
}
}   // namespace f4m_1423c6d20

// @f4 0x1423c6d50
namespace f4m_1423c6d50 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
};
extern void* DAT_142f0b780[];
void FUN_142166f40(Object* apThis);

Object* FUN_1423c6d50(Object* apThis)
{
	FUN_142166f40(apThis);
	apThis->pVtable = DAT_142f0b780;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0;
	return apThis;
}
}   // namespace f4m_1423c6d50

// @f4 0x1423c6d90
namespace f4m_1423c6d90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0ba30[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423c6d90();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423c6d90()
{
    FUN_142166e80(this);
    vftable = DAT_142f0ba30;
    return this;
}
}   // namespace f4m_1423c6d90

// @f4 0x1423c6dc0
namespace f4m_1423c6dc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b9b0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423c6dc0();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423c6dc0()
{
    FUN_142166ee0(this);
    vftable = DAT_142f0b9b0;
    return this;
}
}   // namespace f4m_1423c6dc0

// @f4 0x1423c6df0
namespace f4m_1423c6df0 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 uiValue;
};
extern void* DAT_142f0b910[];
void FUN_142166f40(Object* apThis);

Object* FUN_1423c6df0(Object* apThis)
{
	FUN_142166f40(apThis);
	apThis->pVtable = DAT_142f0b910;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_1423c6df0

// @f4 0x1423c6e20
namespace f4m_1423c6e20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0af50[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423c6e20();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423c6e20()
{
    FUN_142166e80(this);
    vftable = DAT_142f0af50;
    return this;
}
}   // namespace f4m_1423c6e20

// @f4 0x1423c6e50
namespace f4m_1423c6e50 {
struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8;
};

struct Object3
{
    void* __restrict m0;
    uint8_t pad8[0x38];
    int64_t m40;
    uint64_t m48;
    uint64_t m50;
    uint64_t m58;
};

struct Object4
{
    uint8_t pad0[0x20];
    uint32_t m20;
};

extern "C" void* DAT_142f0afb0;
extern "C" void* DAT_142f0ae30;

void FUN_1420c6790(void*);
void FUN_14205f840(void*) throw();
void* FUN_142080150(void*);
void FUN_142166f40(void*, void*);

static inline void release_ref(Object4*& ref, void* __restrict newValue)
{
    Object4* old = ref;
    if (newValue != old)
    {
        if (old)
        {
            if (0 != ((uintptr_t)old & 1))
            {
                ref = (Object4*)((uint8_t*)old - 1);
            }
            else
            {
                uint32_t count;
                count = (&old->m20)[0];
                if (0 != (count & 0x3fffff))
                {
                    (&old->m20)[0] = count - 1;
                    FUN_1420c6790(old);
                }
            }
        }
        ref = (Object4*)newValue;
    }
}

void* FUN_1423c6e50(void* __restrict apArg1)
{
    FUN_14205f840(apArg1);
    auto t2 = (void**)apArg1;
    (t2)[0] = (void*)&DAT_142f0afb0;
    ((void**)apArg1)[10] = 0;
    ((void**)apArg1)[11] = 0;
    auto t1 = (void**)apArg1;
    (t1)[12] = 0;
    Object3* traits = (Object3*)((Object2*)((void**)apArg1)[5])->mc8;

    void* __restrict inst = FUN_142080150(traits);
    void* value;
    if (nullptr != inst)
    {
        FUN_142166f40(inst, traits);
        ((void**)inst)[0] = (void*)&DAT_142f0ae30;
        ((Object3*)inst)->m40 = 0;
        ((Object3*)inst)->m48 = 0;
        ((Object3*)inst)->m50 = 0;
        ((Object3*)inst)->m58 = 0;
        value = inst;
    }
    else
    {
        value = 0;
    }
    release_ref(*(Object4**)&((void**)apArg1)[10], value);

    inst = FUN_142080150(traits);
    if (inst)
    {
        FUN_142166f40(inst, traits);
        (((void**)inst))[0] = (void*)&DAT_142f0ae30;
        ((Object3*)inst)->m40 = 0;
        ((Object3*)inst)->m48 = 0;
        ((Object3*)inst)->m50 = 0;
        ((Object3*)inst)->m58 = 0;
        value = inst;
    }
    else
    {
        value = 0;
    }
    release_ref(*(Object4**)&((void**)apArg1)[11], value);

    inst = FUN_142080150(traits);
    if (0 != inst) {
        FUN_142166f40(inst, traits);
        ((void**)inst)[0] = (void*)&DAT_142f0ae30;
        ((Object3*)inst)->m40 = 0;
        ((((Object3*)inst)))->m48 = 0;
        ((Object3*)inst)->m50 = 0;
        ((Object3*)inst)->m58 = 0;
        value = inst;
    } else {
        value = 0;
    }
    release_ref(*(Object4**)&((void**)apArg1)[12], value);

    ((Object3*)*(void**)&((void**)apArg1)[10])->m40 = 0x3ff0000000000000ui64;
    ((Object3*)*(void**)&((void**)apArg1)[11])->m48 = 0x3ff0000000000000ui64;
    ((Object3*)*(void**)&((void**)apArg1)[12])->m50 = 0x3ff0000000000000ui64;
    return apArg1;
}
}   // namespace f4m_1423c6e50
