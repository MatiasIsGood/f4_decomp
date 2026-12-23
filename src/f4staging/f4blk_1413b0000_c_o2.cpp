// src/f4staging/f4blk_1413b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1413bc450
namespace f4m_1413bc450 {
extern char DAT_142d9ca80;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_1413bc450(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d9ca80;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1413bc450

// @f4 0x1413bc490
namespace f4m_1413bc490 {
extern char DAT_142d9ca68;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_1413bc490(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d9ca68;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1413bc490

// @f4 0x1413bc4d0
namespace f4m_1413bc4d0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9c548[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = DAT_146a8c9c0; DAT_146a8c9c0 = auiContext; }
	~ContextScope() { DAT_146a8c9c0 = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* FUN_1413bc4d0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, true, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9c548;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(2);
	}
	return apThis;
}
}   // namespace f4m_1413bc4d0

// @f4 0x1413bc850
namespace f4m_1413bc850 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9c448[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = DAT_146a8c9c0; DAT_146a8c9c0 = auiContext; }
	~ContextScope() { DAT_146a8c9c0 = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* FUN_1413bc850(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9c448;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_1413bc850

// @f4 0x1413bc8f0
namespace f4m_1413bc8f0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9c0d8[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = DAT_146a8c9c0; DAT_146a8c9c0 = auiContext; }
	~ContextScope() { DAT_146a8c9c0 = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* FUN_1413bc8f0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9c0d8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace f4m_1413bc8f0

// @f4 0x1413bc990
namespace f4m_1413bc990 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9c8a8[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = DAT_146a8c9c0; DAT_146a8c9c0 = auiContext; }
	~ContextScope() { DAT_146a8c9c0 = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* FUN_1413bc990(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, true, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9c8a8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1413bc990

// @f4 0x1413bcb60
namespace f4m_1413bcb60 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9c998[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = DAT_146a8c9c0; DAT_146a8c9c0 = auiContext; }
	~ContextScope() { DAT_146a8c9c0 = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* FUN_1413bcb60(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, true, 3);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9c998;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(2);
		kArray[2].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1413bcb60

// @f4 0x1413bcc30
namespace f4m_1413bcc30 {
extern const void* const DAT_142d9c198; // ??_7?$NativeLatentFunction1@UStaticFunctionTag@BSScript@@MAEBVBSFixedString@@@BSScript@@6B@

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

// NativeLatentFunction1<BSScript::StaticFunctionTag, float, ...> (vtable ??_7?$NativeLatentFunction1@UStaticFunctionTag@BSScript@@MAEBVBSFixedString@@@BSScript@@6B@): a latent native member function of BSScript::StaticFunctionTag.
class StaticFunctionTagLatentNativeFunction1_1413bcc30
{
public:
    typedef void* Callback;

    StaticFunctionTagLatentNativeFunction1_1413bcc30(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_1413bc8f0(BSScript::StaticFunctionTagLatentNativeFunction1_1413bcc30* function, const char* name, const char* className,
                   BSScript::StaticFunctionTagLatentNativeFunction1_1413bcc30::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction1<BSScript::StaticFunctionTag, float, ...> vtable); float is script type 4
StaticFunctionTagLatentNativeFunction1_1413bcc30::StaticFunctionTagLatentNativeFunction1_1413bcc30(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_1413bc8f0(this, name, className, callback, extra);
    vtable = &DAT_142d9c198;
    extra = TypeInfo(4); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_1413bcc30

// @f4 0x1413bcc90
namespace f4m_1413bcc90 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned int u20;
	unsigned char u24;
};
extern void* DAT_142d9be88[];
void FUN_141b158a0(Object* apThis);

Object* FUN_1413bcc90(Object* apThis)
{
	apThis->pVtable = DAT_142d9be88;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u24 = 0;
	FUN_141b158a0(apThis);
	return apThis;
}
}   // namespace f4m_1413bcc90

// @f4 0x1413bcce0
namespace f4m_1413bcce0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1413bcce0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1413bcce0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1413bcce0

// @f4 0x1413bcd00
namespace f4m_1413bcd00 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

// Entry with a name after a 16-byte base part.
struct NamedEntry
{
    uint8_t baseData[0x10];
    FixedString name;  // 0x10
};

void FUN_141b41e60(FixedString* string);
void FUN_14270a140(NamedEntry* entry);

// Releases the name, then tears down the base part.
void FUN_1413bcd00(NamedEntry* entry)
{
    FUN_141b41e60(&entry->name);
    FUN_14270a140(entry);
}
}   // namespace f4m_1413bcd00

// @f4 0x1413bcdc0
namespace f4m_1413bcdc0 {
extern char DAT_142d2a2a8[];
extern char DAT_142d9be88[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1413bcdc0(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d9be88;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    *reinterpret_cast<char**>(arg0) = DAT_142d2a2a8;
}
}   // namespace f4m_1413bcdc0

// @f4 0x1413bcfd0
namespace f4m_1413bcfd0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_32cb6b89 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_32cb6b89* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_32cb6b89* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_32cb6b89* CachedErrorMessageImpl_32cb6b89::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1413bcfd0
