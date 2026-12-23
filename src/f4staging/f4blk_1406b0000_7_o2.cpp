// src/f4staging/f4blk_1406b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1406b7000
namespace f4m_1406b7000 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0c08;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// (constructor): registers the creator under its key with the BGSProcedureTreeExecStateFactory.
const void** AutoRegisterFactory_BGSProcedureDialogueActivateExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0c08;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406b7000

// @f4 0x1406b7050
namespace f4m_1406b7050 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0c78;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b7050(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0c78;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7050

// @f4 0x1406b70a0
namespace f4m_1406b70a0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0cd8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b70a0(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0cd8;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b70a0

// @f4 0x1406b70f0
namespace f4m_1406b70f0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0d40;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b70f0(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0d40;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b70f0

// @f4 0x1406b7140
namespace f4m_1406b7140 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0da8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b7140(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0da8;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7140

// @f4 0x1406b7190
namespace f4m_1406b7190 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0e10;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b7190(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0e10;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7190

// @f4 0x1406b71e0
namespace f4m_1406b71e0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0e70;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b71e0(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0e70;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b71e0

// @f4 0x1406b7230
namespace f4m_1406b7230 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0ee0;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b7230(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0ee0;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7230

// @f4 0x1406b7280
namespace f4m_1406b7280 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0f40;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b7280(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0f40;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7280

// @f4 0x1406b72d0
namespace f4m_1406b72d0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0fa8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b72d0(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0fa8;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b72d0

// @f4 0x1406b7320
namespace f4m_1406b7320 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf1008;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b7320(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf1008;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7320

// @f4 0x1406b7370
namespace f4m_1406b7370 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf1078;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b7370(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf1078;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7370

// @f4 0x1406b73c0
namespace f4m_1406b73c0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf10e0;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b73c0(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf10e0;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b73c0

// @f4 0x1406b7410
namespace f4m_1406b7410 {
class BGSProcedureKeepAnEyeOnExecState;
class IProcedureTreeExecState;
class BSFixedString;

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

// The name-to-creator map; its layout is not known yet.
struct FactoryMap
{
    uint64_t unk00;
};

// src: RTTI
class BGSProcedureTreeExecStateFactory
{
public:
    uint64_t   unk00;
    FactoryMap creators; // 0x08
};

BGSProcedureTreeExecStateFactory* FUN_1406bf130();

// src: RTTI
template <class Creator, class Factory>
class AutoRegisterFactory
{
public:
    AutoRegisterFactory(const BSFixedString& name);
    virtual ~AutoRegisterFactory();
};

void FUN_1406c0040(FactoryMap* creators, const BSFixedString& name,
                   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState>,
                                       BGSProcedureTreeExecStateFactory>** creator);

// Registers this creator with the exec state factory under the given name.
template <>
AutoRegisterFactory<BSTDerivedCreator<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState>,
                    BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString& name)
{
    AutoRegisterFactory* self = this;
    FUN_1406c0040(&FUN_1406bf130()->creators, name, &self);
}
}   // namespace f4m_1406b7410

// @f4 0x1406b7460
namespace f4m_1406b7460 {
struct ProcedureName
{
    const void* entry;
};

struct ProcedureCreatorDispatch;
struct ProcedureCreator
{
    const ProcedureCreatorDispatch* dispatch;
};

struct ProcedureRegistry
{
    uint32_t capacity;
};

struct ProcedureFactory
{
    void* dispatch;
    ProcedureRegistry registry;
};

extern const ProcedureCreatorDispatch DAT_142cf11c0;

ProcedureFactory* FUN_1406bf130();
bool FUN_1406c0040(ProcedureRegistry* registry, const ProcedureName& name,
                   ProcedureCreator** creator);

ProcedureCreator* FUN_1406b7460(ProcedureCreator* creator, const ProcedureName& name)
{
    creator->dispatch = &DAT_142cf11c0;
    ProcedureCreator* registration = creator;
    ProcedureFactory* factory = FUN_1406bf130();
    FUN_1406c0040(&factory->registry, name, &registration);
    return creator;
}
}   // namespace f4m_1406b7460

// @f4 0x1406b74b0
namespace f4m_1406b74b0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf1228;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b74b0(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf1228;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b74b0

// @f4 0x1406b7500
namespace f4m_1406b7500 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf1290;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b7500(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf1290;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7500

// @f4 0x1406b7550
namespace f4m_1406b7550 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf12f0;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b7550(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf12f0;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7550

// @f4 0x1406b75a0
namespace f4m_1406b75a0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf1750;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b75a0(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf1750;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b75a0

// @f4 0x1406b75f0
namespace f4m_1406b75f0 {
class BGSProcedureSandboxExecState;
class IProcedureTreeExecState;
template<class Derived, class Base> struct BSTDerivedCreator;

struct ProcedureCreatorTable {};
class BGSProcedureTreeExecStateFactory {
public:
    void* dispatch;
    ProcedureCreatorTable creators;
};

extern BGSProcedureTreeExecStateFactory* FUN_1406bf130();

template<class Creator, class Manager>
class AutoRegisterFactory {
public:
    virtual IProcedureTreeExecState* Create();

    explicit AutoRegisterFactory(const uint32_t& type) {
        AutoRegisterFactory* factory = this;
        FUN_1406c0040(&FUN_1406bf130()->creators, &type, &factory);
    }

private:
    friend void FUN_1406c0040(ProcedureCreatorTable*, const uint32_t*, AutoRegisterFactory**);
};

typedef BSTDerivedCreator<BGSProcedureSandboxExecState, IProcedureTreeExecState> SandboxCreator;
typedef AutoRegisterFactory<SandboxCreator, BGSProcedureTreeExecStateFactory> SandboxFactory;

SandboxFactory* FUN_1406b75f0(SandboxFactory* factory, const uint32_t& type) {
    factory->SandboxFactory::AutoRegisterFactory(type);
    return factory;
}
}   // namespace f4m_1406b75f0

// @f4 0x1406b7640
namespace f4m_1406b7640 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf13b8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b7640(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf13b8;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7640

// @f4 0x1406b7690
namespace f4m_1406b7690 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf1428;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b7690(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf1428;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7690

// @f4 0x1406b76e0
namespace f4m_1406b76e0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf1488;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b76e0(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf1488;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b76e0

// @f4 0x1406b7730
namespace f4m_1406b7730 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf14e8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b7730(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf14e8;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7730

// @f4 0x1406b7780
namespace f4m_1406b7780 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0778;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf210(AutoRegisterFactory* object);
void FUN_1406c00d0(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b7780(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0778;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf210(object);
    FUN_1406c00d0(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7780

// @f4 0x1406b77d0
namespace f4m_1406b77d0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0928;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf210(AutoRegisterFactory* object);
void FUN_1406c00d0(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b77d0(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0928;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf210(object);
    FUN_1406c00d0(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b77d0

// @f4 0x1406b7820
namespace f4m_1406b7820 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0ac8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b7820(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0ac8;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7820

// @f4 0x1406b7870
namespace f4m_1406b7870 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf07e8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf210(AutoRegisterFactory* object);
void FUN_1406c00d0(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b7870(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf07e8;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf210(object);
    FUN_1406c00d0(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7870

// @f4 0x1406b78c0
namespace f4m_1406b78c0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf09a8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b78c0(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf09a8;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b78c0

// @f4 0x1406b7910
namespace f4m_1406b7910 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf08c0;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf210(AutoRegisterFactory* object);
void FUN_1406c00d0(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b7910(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf08c0;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf210(object);
    FUN_1406c00d0(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7910

// @f4 0x1406b7960
namespace f4m_1406b7960 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0a68;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b7960(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0a68;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7960

// @f4 0x1406b79b0
namespace f4m_1406b79b0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0850;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf210(AutoRegisterFactory* object);
void FUN_1406c00d0(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b79b0(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0850;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf210(object);
    FUN_1406c00d0(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b79b0

// @f4 0x1406b7a00
namespace f4m_1406b7a00 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0a08;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b7a00(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0a08;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7a00

// @f4 0x1406b7a50
namespace f4m_1406b7a50 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf1558;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b7a50(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf1558;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7a50

// @f4 0x1406b7aa0
namespace f4m_1406b7aa0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf15c8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b7aa0(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf15c8;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7aa0

// @f4 0x1406b7af0
namespace f4m_1406b7af0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf1628;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b7af0(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf1628;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7af0

// @f4 0x1406b7b40
namespace f4m_1406b7b40 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf1688;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b7b40(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf1688;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7b40

// @f4 0x1406b7b90
namespace f4m_1406b7b90 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf16f0;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_1406bf130(AutoRegisterFactory* object);
void FUN_1406c0040(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406b7b90(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf16f0;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_1406bf130(object);
    FUN_1406c0040(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7b90

// @f4 0x1406b7c50
namespace f4m_1406b7c50 {
struct ConditionList;
struct ArrayHeap;
struct ArrayCount;
void FUN_14072aa00(ConditionList* list) throw();
void FUN_141b10fd0(ArrayHeap* heap) throw();
void FUN_141b10d00(ArrayCount* count) throw();

// The item's conditions.  src: reasoned name
struct ConditionList {
    void* head;
    ConditionList() { FUN_14072aa00(this); }
};

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { FUN_141b10fd0(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { FUN_141b10d00(this); }
};

// The branch's children.  src: reasoned name
struct ChildArray {
    ArrayHeap heap;
    ArrayCount count;
};

// src: RTTI
class BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeConditionalItem() {}
    virtual ~BGSProcedureTreeConditionalItem();

    ConditionList conditions;
};

// src: RTTI
class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeBranch() {}
    virtual ~BGSProcedureTreeBranch();

    ChildArray children;
};

// src: RTTI
class BGSProcedureTreeRandom;

// A branch tagged with its concrete type.  src: RTTI
template <class T, class Base>
class BGSTypedItem : public Base {
public:
    BGSTypedItem();
    virtual ~BGSTypedItem();

    uint32_t unknown028;
};

template <>
BGSTypedItem<BGSProcedureTreeRandom, BGSProcedureTreeBranch>::BGSTypedItem()
    : unknown028(0)
{
}
}   // namespace f4m_1406b7c50

// @f4 0x1406b7cd0
namespace f4m_1406b7cd0 {
struct ConditionList;
struct ArrayHeap;
struct ArrayCount;
void FUN_14072aa00(ConditionList* list) throw();
void FUN_141b10fd0(ArrayHeap* heap) throw();
void FUN_141b10d00(ArrayCount* count) throw();

// The item's conditions.  src: reasoned name
struct ConditionList {
    void* head;
    ConditionList() { FUN_14072aa00(this); }
};

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { FUN_141b10fd0(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { FUN_141b10d00(this); }
};

// The branch's children.  src: reasoned name
struct ChildArray {
    ArrayHeap heap;
    ArrayCount count;
};

// src: RTTI
class BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeConditionalItem() {}
    virtual ~BGSProcedureTreeConditionalItem();

    ConditionList conditions;
};

// src: RTTI
class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeBranch() {}
    virtual ~BGSProcedureTreeBranch();

    ChildArray children;
};

// src: RTTI
class BGSProcedureTreeSequence;

// A branch tagged with its concrete type.  src: RTTI
template <class T, class Base>
class BGSTypedItem : public Base {
public:
    BGSTypedItem();
    virtual ~BGSTypedItem();

    uint32_t unknown028;
};

template <>
BGSTypedItem<BGSProcedureTreeSequence, BGSProcedureTreeBranch>::BGSTypedItem()
    : unknown028(0)
{
}
}   // namespace f4m_1406b7cd0

// @f4 0x1406b7d50
namespace f4m_1406b7d50 {
struct ConditionList;
struct ArrayHeap;
struct ArrayCount;
void FUN_14072aa00(ConditionList* list) throw();
void FUN_141b10fd0(ArrayHeap* heap) throw();
void FUN_141b10d00(ArrayCount* count) throw();

// The item's conditions.  src: reasoned name
struct ConditionList {
    void* head;
    ConditionList() { FUN_14072aa00(this); }
};

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { FUN_141b10fd0(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { FUN_141b10d00(this); }
};

// The branch's children.  src: reasoned name
struct ChildArray {
    ArrayHeap heap;
    ArrayCount count;
};

// src: RTTI
class BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeConditionalItem() {}
    virtual ~BGSProcedureTreeConditionalItem();

    ConditionList conditions;
};

// src: RTTI
class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeBranch() {}
    virtual ~BGSProcedureTreeBranch();

    ChildArray children;
};

// src: RTTI
class BGSProcedureTreeSimultaneous;

// A branch tagged with its concrete type.  src: RTTI
template <class T, class Base>
class BGSTypedItem : public Base {
public:
    BGSTypedItem();
    virtual ~BGSTypedItem();

    uint32_t unknown028;
};

template <>
BGSTypedItem<BGSProcedureTreeSimultaneous, BGSProcedureTreeBranch>::BGSTypedItem()
    : unknown028(0)
{
}
}   // namespace f4m_1406b7d50

// @f4 0x1406b7dc0
namespace f4m_1406b7dc0 {
struct ConditionList;
struct ArrayHeap;
struct ArrayCount;
void FUN_14072aa00(ConditionList* list) throw();
void FUN_141b10fd0(ArrayHeap* heap) throw();
void FUN_141b10d00(ArrayCount* count) throw();

// The item's conditions.  src: reasoned name
struct ConditionList {
    void* head;
    ConditionList() { FUN_14072aa00(this); }
};

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { FUN_141b10fd0(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { FUN_141b10d00(this); }
};

// The branch's children.  src: reasoned name
struct ChildArray {
    ArrayHeap heap;
    ArrayCount count;
};

// src: RTTI
class BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeConditionalItem() {}
    virtual ~BGSProcedureTreeConditionalItem();

    ConditionList conditions;
};

// src: RTTI
class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeBranch() {}
    virtual ~BGSProcedureTreeBranch();

    ChildArray children;
};

// src: RTTI
class BGSProcedureTreeStacked;

// A branch tagged with its concrete type.  src: RTTI
template <class T, class Base>
class BGSTypedItem : public Base {
public:
    BGSTypedItem();
    virtual ~BGSTypedItem();

    uint32_t unknown028;
};

template <>
BGSTypedItem<BGSProcedureTreeStacked, BGSProcedureTreeBranch>::BGSTypedItem()
    : unknown028(0)
{
}
}   // namespace f4m_1406b7dc0

// @f4 0x1406b7e50
namespace f4m_1406b7e50 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1406b7e50(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1406b7e50

// @f4 0x1406b7e70
namespace f4m_1406b7e70 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1406b7e70(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1406b7e70
