// src/f4staging/f4blk_1413e0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1413e04c0
namespace f4m_1413e04c0 {
namespace BSScript {
class Object;
}
class TESForm;
struct BSFixedString;
extern const BSFixedString DAT_145ade770;
struct VirtualMachine;
struct ObjectTypeInfo {
  virtual ~ObjectTypeInfo();
  volatile long references;
};
struct TypeInfo {
  union Data {
    uintptr_t value;
    unsigned raw;
    ObjectTypeInfo *object;
  } data;
  TypeInfo() {}
  TypeInfo(unsigned type) {
    data.value = 0;
    data.raw = type;
  }
  TypeInfo &operator=(const TypeInfo &type) {
    data = type.data;
    return *this;
  }
};
struct ObjectTypePtr {
  ObjectTypeInfo *ptr;
  ObjectTypePtr() : ptr(0) {}
  void release() {
    ObjectTypeInfo *object = ptr;
    if (object && !_InterlockedDecrement(&object->references))
      delete object;
  }
};
extern TypeInfo FUN_1426fcb40(const ObjectTypePtr &, bool) throw();
struct VMMethods {
  void (*precedingMethods[8])();
  bool (*getNamedType)(VirtualMachine *, const BSFixedString &,
                       ObjectTypePtr &);
  bool (*getType)(VirtualMachine *, unsigned, ObjectTypePtr &);
};
struct VirtualMachine {
  VMMethods *methods;
};
enum FormType { GenericForm = 0 };
enum ScriptType { None = 0, Object = 1, Integer = 3, Boolean = 5 };

template <FormType Form> inline TypeInfo formType(VirtualMachine *vm) {
  TypeInfo resolved;
  ObjectTypePtr handle;
  resolved.data =
      (vm->methods->getType(vm, Form, handle) ? FUN_1426fcb40(handle, false)
                                              : TypeInfo(Object))
          .data;
  handle.release();
  return resolved;
}
inline TypeInfo scriptObjectType(VirtualMachine *vm) {
  TypeInfo resolved;
  ObjectTypePtr handle;
  resolved.data = (vm->methods->getNamedType(vm, DAT_145ade770, handle)
                       ? FUN_1426fcb40(handle, false)
                       : TypeInfo(Object))
                      .data;
  handle.release();
  return resolved;
}
struct Parameter {
  const char *name;
  TypeInfo type;
};
struct NativeFunction {
  const struct NativeDispatch *dispatch;
  unsigned references;
  const char *name;
  const char *objectName;
  const char *stateName;
  TypeInfo result;
  struct ParameterTable {
    Parameter *entries;
    unsigned short count, total;
  } parameters;
  bool isStatic;
  unsigned char flags[2];
  unsigned userFlags;
  const char *documentation;
  typedef void (*Callback)(VirtualMachine *, unsigned, BSScript::Object *,
                           BSScript::Object *, BSScript::Object *, TESForm *,
                           TESForm *, int, int, int, int, bool);
  Callback callback;
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  void restore() const { DAT_146a8c9c0 = previous; }
};
extern const NativeDispatch DAT_142da1f98;
extern void FUN_14270da50(NativeFunction *, const char *, const char *, bool,
                          unsigned) throw();

NativeFunction *FUN_1413e04c0(NativeFunction *function, const char *name,
                              const char *object,
                              NativeFunction::Callback callback,
                              VirtualMachine **vm) {
  FUN_14270da50(function, name, object, false, 9);
  function->dispatch = &DAT_142da1f98;
  function->callback = callback;
  MemoryContext context(18);
  function->result = TypeInfo(None);
  function->parameters.entries[0].type = scriptObjectType(*vm);
  function->parameters.entries[1].type = scriptObjectType(*vm);
  function->parameters.entries[2].type = formType<GenericForm>(*vm);
  function->parameters.entries[3].type = formType<GenericForm>(*vm);
  function->parameters.entries[4].type = TypeInfo(Integer);
  function->parameters.entries[5].type = TypeInfo(Integer);
  function->parameters.entries[6].type = TypeInfo(Integer);
  function->parameters.entries[7].type = TypeInfo(Integer);
  function->parameters.entries[8].type = TypeInfo(Boolean);
  context.restore();
  return function;
}
}   // namespace f4m_1413e04c0

// @f4 0x1413e0750
namespace f4m_1413e0750 {
extern const void* const DAT_142da1908; // ??_7?$NativeLatentFunction1@VObject@BSScript@@VVariable@2@AEBVBSFixedString@@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction1<BSScript::Object, Variable, ...> (vtable ??_7?$NativeLatentFunction1@VObject@BSScript@@VVariable@2@AEBVBSFixedString@@@BSScript@@6B@): a latent native member function of BSScript::Object.
class ObjectLatentNativeFunction1_1413e0750
{
public:
    typedef void* Callback;

    ObjectLatentNativeFunction1_1413e0750(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_1413df160(BSScript::ObjectLatentNativeFunction1_1413e0750* function, const char* name, const char* className,
                   BSScript::ObjectLatentNativeFunction1_1413e0750::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction1<BSScript::Object, Variable, ...> vtable); Variable is script type 6
ObjectLatentNativeFunction1_1413e0750::ObjectLatentNativeFunction1_1413e0750(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_1413df160(this, name, className, callback, extra);
    vtable = &DAT_142da1908;
    extra = TypeInfo(6); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_1413e0750

// @f4 0x1413e07a0
namespace f4m_1413e07a0 {
extern const void* const DAT_142da14e8; // ??_7?$NativeLatentFunction2@VObject@BSScript@@VVariable@2@AEBVBSFixedString@@V?$ArrayWrapper@VVariable@BSScript@@@2@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction2<BSScript::Object, Variable, ...> (vtable ??_7?$NativeLatentFunction2@VObject@BSScript@@VVariable@2@AEBVBSFixedString@@V?$ArrayWrapper@VVariable@BSScript@@@2@@BSScript@@6B@): a latent native member function of BSScript::Object.
class ObjectLatentNativeFunction2_1413e07a0
{
public:
    typedef void* Callback;

    ObjectLatentNativeFunction2_1413e07a0(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_1413dfbd0(BSScript::ObjectLatentNativeFunction2_1413e07a0* function, const char* name, const char* className,
                   BSScript::ObjectLatentNativeFunction2_1413e07a0::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction2<BSScript::Object, Variable, ...> vtable); Variable is script type 6
ObjectLatentNativeFunction2_1413e07a0::ObjectLatentNativeFunction2_1413e07a0(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_1413dfbd0(this, name, className, callback, extra);
    vtable = &DAT_142da14e8;
    extra = TypeInfo(6); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_1413e07a0

// @f4 0x1413e07f0
namespace f4m_1413e07f0 {
extern const void* const DAT_142da2748; // ??_7?$NativeLatentFunction2@VObject@BSScript@@XAEBVBSFixedString@@VVariable@2@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction2<BSScript::Object, void, ...> (vtable ??_7?$NativeLatentFunction2@VObject@BSScript@@XAEBVBSFixedString@@VVariable@2@@BSScript@@6B@): a latent native member function of BSScript::Object.
class ObjectLatentNativeFunction2_1413e07f0
{
public:
    typedef void* Callback;

    ObjectLatentNativeFunction2_1413e07f0(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_1413dfca0(BSScript::ObjectLatentNativeFunction2_1413e07f0* function, const char* name, const char* className,
                   BSScript::ObjectLatentNativeFunction2_1413e07f0::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction2<BSScript::Object, void, ...> vtable); void is script type 0
ObjectLatentNativeFunction2_1413e07f0::ObjectLatentNativeFunction2_1413e07f0(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_1413dfca0(this, name, className, callback, extra);
    vtable = &DAT_142da2748;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_1413e07f0

// @f4 0x1413e08c0
namespace f4m_1413e08c0 {
void FUN_141b41d70(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_1413e08c0(char* p0, uint32_t p1, void* p2)
{
    *reinterpret_cast<uint32_t*>(p0) = p1;
    FUN_141b41d70((p0 + 0x8), p2);
    return p0;
}
}   // namespace f4m_1413e08c0

// @f4 0x1413e0940
namespace f4m_1413e0940 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1413e0940();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1413e0940()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1413e0940

// @f4 0x1413e0960
namespace f4m_1413e0960 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1413e0960();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1413e0960()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1413e0960

// @f4 0x1413e0980
namespace f4m_1413e0980 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1413e0980();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1413e0980()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1413e0980

// @f4 0x1413e0ba0
namespace f4m_1413e0ba0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_87513c01 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_87513c01* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_87513c01* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_87513c01* CachedErrorMessageImpl_87513c01::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413e0ba0

// @f4 0x1413e0c10
namespace f4m_1413e0c10 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_9581e4b0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_9581e4b0* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_9581e4b0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_9581e4b0* CachedErrorMessageImpl_9581e4b0::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413e0c10

// @f4 0x1413e0c80
namespace f4m_1413e0c80 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_ef55d7a0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_ef55d7a0* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_ef55d7a0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_ef55d7a0* CachedErrorMessageImpl_ef55d7a0::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413e0c80

// @f4 0x1413e0cf0
namespace f4m_1413e0cf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413e0cf0(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413e0cf0

// @f4 0x1413e0d50
namespace f4m_1413e0d50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413e0d50(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413e0d50

// @f4 0x1413e0db0
namespace f4m_1413e0db0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413e0db0(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413e0db0

// @f4 0x1413e0e10
namespace f4m_1413e0e10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413e0e10(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413e0e10

// @f4 0x1413e0e70
namespace f4m_1413e0e70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413e0e70(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413e0e70

// @f4 0x1413e0ed0
namespace f4m_1413e0ed0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413e0ed0(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413e0ed0

// @f4 0x1413e0f30
namespace f4m_1413e0f30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413e0f30(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413e0f30

// @f4 0x1413e0f90
namespace f4m_1413e0f90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413e0f90(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413e0f90

// @f4 0x1413e0ff0
namespace f4m_1413e0ff0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413e0ff0(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413e0ff0
