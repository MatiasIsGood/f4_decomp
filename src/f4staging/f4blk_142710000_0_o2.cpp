// src/f4staging/f4blk_142710000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>

// @f4 0x142710070
namespace f4m_142710070 {
class BSStorage;

// src: PDB 1.10.155
namespace BSContainer
{
	enum ForEachResult
	{
		kContinue = 1,
		kBreak = 0
	};
}

namespace BSScript
{
	class IVMSaveLoadInterface;

	namespace Internal
	{
		class ObjectTypeInfo;
		class WritableStringTable;

		struct FixedString
		{
			const void* pData;
		};

		struct ObjectTypePointer
		{
			ObjectTypeInfo* pPtr;
		};

		struct TypeMapEntry
		{
			FixedString first;
			ObjectTypePointer second;
			TypeMapEntry* pNext;
		};

		struct ObjectTypeMap
		{
			int8_t gap0[12];
			uint32_t uiSize;
			uint8_t gap10[0x18];
			TypeMapEntry* pTable;
		};

		uint8_t IsEmpty(const TypeMapEntry* pCurr, const TypeMapEntry* pEnd)
		{
			return pCurr < pEnd && !(&pCurr->pNext)[0];
		}

		class TypeMapIterator
		{
		public:
			TypeMapIterator() : pCurr(nullptr), pEnd(nullptr) {}
			TypeMapIterator(TypeMapEntry* pCurr, TypeMapEntry* pEnd) : pCurr(pCurr), pEnd(pEnd) {}

			uint8_t operator!=(const TypeMapIterator& rRhs) const { return (&rRhs.pCurr)[0] != pCurr; }

			TypeMapIterator& operator++()
			{
				do
					++pCurr;
				while (IsEmpty(pCurr, pEnd));

				return *this;
			}

			TypeMapEntry* __restrict pCurr;
			TypeMapEntry* pEnd;
		};

		TypeMapIterator Begin(const ObjectTypeMap& arMap, TypeMapEntry* pTable)
		{
			TypeMapIterator it;
			if (pTable)
			{
				(&it.pCurr)[0] = pTable;
				(&it.pEnd)[0] = pTable + (&arMap.uiSize)[0];
				while (IsEmpty((&it.pCurr)[0], (&it.pEnd)[0]))
				++it.pCurr;
			}
			return it;
		}

		TypeMapIterator End(const ObjectTypeMap& arMap, TypeMapEntry* pTable)
		{
			TypeMapIterator it;
			if (pTable)
			{
				(&it.pCurr)[0] = pTable + (arMap.uiSize);
			}
			(&it.pEnd)[0] = it.pCurr;
			return it;
		}

		struct WriteObjMapCapture
		{
			bool* pbSuccess;
			WritableStringTable* pStringTable;
			BSStorage* pOutput;
		};

		class WritableTypeTable
		{
		private:
			bool WriteObjMap(BSStorage& arOutput, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface) const;

			ObjectTypeMap* __restrict pObjTypeMap;
			void* pStructTypeMap;
		};
	}
}

// src: PDB 1.10.155
class BSScript::IVMSaveLoadInterface
{
public:
	void* pVtbl;
};

extern "C" BSContainer::ForEachResult FUN_1427114f0(
	BSScript::Internal::WriteObjMapCapture* pCapture,
	const BSScript::Internal::FixedString* pName,
	const BSScript::Internal::ObjectTypePointer* __restrict pType);
// src: PC_PDB_2019 0x142710070
bool BSScript::Internal::WritableTypeTable::WriteObjMap(
	BSStorage& arOutput,
	const BSScript::IVMSaveLoadInterface& aSaveLoadInterface) const
{
	bool bSuccess = true;

	BSScript::Internal::WriteObjMapCapture capture;
	capture.pbSuccess = &bSuccess;
	BSScript::Internal::WritableStringTable* pStringTable = ((BSScript::Internal::WritableStringTable* (__fastcall*)(const BSScript::IVMSaveLoadInterface*))
		((void**)aSaveLoadInterface.pVtbl)[152 / 8])(&aSaveLoadInterface);

	(&capture.pOutput)[0] = &arOutput;
	const BSScript::Internal::ObjectTypeMap* __restrict pObjTypeMap = (&this->pObjTypeMap)[0];
	capture.pStringTable = pStringTable;
	BSScript::Internal::TypeMapEntry* pTable = pObjTypeMap->pTable;

	BSScript::Internal::TypeMapIterator it = BSScript::Internal::Begin(*pObjTypeMap, pTable);
	BSScript::Internal::TypeMapIterator itEnd = BSScript::Internal::End(*pObjTypeMap, pTable);

	BSContainer::ForEachResult eResult = BSContainer::ForEachResult::kContinue;
	while (itEnd != it && eResult == BSContainer::ForEachResult::kContinue)
	{
		eResult = FUN_1427114f0(&capture, &it.pCurr->first, &it.pCurr->second);

		++it;
	}

	return bSuccess;
}
}   // namespace f4m_142710070

// @f4 0x142710150
namespace f4m_142710150 {
class BSStorage;

// src: PDB 1.10.155
namespace BSContainer
{
	enum ForEachResult
	{
		kContinue = 1,
		kBreak = 0
	};
}

namespace BSScript
{
	class IVMSaveLoadInterface;

	namespace Internal
	{
		class ObjectTypeInfo;
		class WritableStringTable;

		struct FixedString
		{
			const void* pData;
		};

		struct ObjectTypePointer
		{
			ObjectTypeInfo* pPtr;
		};

		struct TypeMapEntry
		{
			FixedString first;
			ObjectTypePointer second;
			TypeMapEntry* pNext;
		};

		struct ObjectTypeMap
		{
			int8_t gap0[12];
			uint32_t uiSize;
			uint8_t gap10[0x18];
			TypeMapEntry* pTable;
		};

		uint8_t IsEmpty(const TypeMapEntry* pCurr, const TypeMapEntry* pEnd)
		{
			return pCurr < pEnd && !(&pCurr->pNext)[0];
		}

		class TypeMapIterator
		{
		public:
			TypeMapIterator() : pCurr(nullptr), pEnd(nullptr) {}
			TypeMapIterator(TypeMapEntry* pCurr, TypeMapEntry* pEnd) : pCurr(pCurr), pEnd(pEnd) {}

			uint8_t operator!=(const TypeMapIterator& rRhs) const { return (&rRhs.pCurr)[0] != pCurr; }

			TypeMapIterator& operator++()
			{
				do
					++pCurr;
				while (IsEmpty(pCurr, pEnd));

				return *this;
			}

			TypeMapEntry* __restrict pCurr;
			TypeMapEntry* pEnd;
		};

		TypeMapIterator Begin(const ObjectTypeMap& arMap, TypeMapEntry* pTable)
		{
			TypeMapIterator it;
			if (pTable)
			{
				(&it.pCurr)[0] = pTable;
				(&it.pEnd)[0] = pTable + (&arMap.uiSize)[0];
				while (IsEmpty((&it.pCurr)[0], (&it.pEnd)[0]))
				++it.pCurr;
			}
			return it;
		}

		TypeMapIterator End(const ObjectTypeMap& arMap, TypeMapEntry* pTable)
		{
			TypeMapIterator it;
			if (pTable)
			{
				(&it.pCurr)[0] = pTable + (arMap.uiSize);
			}
			(&it.pEnd)[0] = it.pCurr;
			return it;
		}

		struct WriteStructMapCapture
		{
			bool* pbSuccess;
			WritableStringTable* pStringTable;
			BSStorage* pOutput;
		};

		class WritableTypeTable
		{
		private:
			bool WriteStructMap(BSStorage& arOutput, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface) const;

			ObjectTypeMap* pObjTypeMap;
			ObjectTypeMap* __restrict pStructTypeMap;
		};
	}
}

// src: PDB 1.10.155
class BSScript::IVMSaveLoadInterface
{
public:
	void* pVtbl;
};

extern "C" BSContainer::ForEachResult FUN_142711780(
	BSScript::Internal::WriteStructMapCapture* pCapture,
	const BSScript::Internal::FixedString* pName,
	const BSScript::Internal::ObjectTypePointer* __restrict pType);
// src: PC_PDB_2019 0x142710150
bool BSScript::Internal::WritableTypeTable::WriteStructMap(
	BSStorage& arOutput,
	const BSScript::IVMSaveLoadInterface& aSaveLoadInterface) const
{
	bool bSuccess = true;

	BSScript::Internal::WriteStructMapCapture capture;
	capture.pbSuccess = &bSuccess;
	BSScript::Internal::WritableStringTable* pStringTable = ((BSScript::Internal::WritableStringTable* (__fastcall*)(const BSScript::IVMSaveLoadInterface*))
		((void**)aSaveLoadInterface.pVtbl)[152 / 8])(&aSaveLoadInterface);

	(&capture.pOutput)[0] = &arOutput;
	const BSScript::Internal::ObjectTypeMap* __restrict pTypeMap = (&this->pStructTypeMap)[0];
	capture.pStringTable = pStringTable;
	BSScript::Internal::TypeMapEntry* pTable = pTypeMap->pTable;

	BSScript::Internal::TypeMapIterator it = BSScript::Internal::Begin(*pTypeMap, pTable);
	BSScript::Internal::TypeMapIterator itEnd = BSScript::Internal::End(*pTypeMap, pTable);

	BSContainer::ForEachResult eResult = BSContainer::ForEachResult::kContinue;
	while (itEnd != it && eResult == BSContainer::ForEachResult::kContinue)
	{
		eResult = FUN_142711780(&capture, &it.pCurr->first, &it.pCurr->second);

		++it;
	}

	return bSuccess;
}
}   // namespace f4m_142710150

// @f4 0x142710230
namespace f4m_142710230 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_142710230(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_142710230

// @f4 0x142710240
namespace f4m_142710240 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_142710240(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_142710240

// @f4 0x142710250
namespace f4m_142710250 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* FUN_142710250(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_142710250

// @f4 0x142710260
namespace f4m_142710260 {
// An eight-byte value returned through memory.
struct Value_142710260
{
    Value_142710260(const Value_142710260& other) : value(other.value) {}

    uint64_t value;
};

struct Object_142710260
{
    Value_142710260 FUN_142710260() const;

    uint8_t unk00[0x28];
    Value_142710260 value; // 0x28
};

// Returns a copy of the value.
Value_142710260 Object_142710260::FUN_142710260() const
{
    return value;
}
}   // namespace f4m_142710260

// @f4 0x142710280
namespace f4m_142710280 {
// src: RTTI (the class is BSScript::Internal::NativeFunctionStub). Stand-in for
// that class, which holds a word-sized value at offset 0x38.
struct NativeFunctionStub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint16_t unk38;
};

// Returns the word-sized value at offset 0x38.
uint16_t FUN_142710280(NativeFunctionStub* self)
{
    return self->unk38;
}
}   // namespace f4m_142710280

// @f4 0x142710290
namespace f4m_142710290 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_14270de00(void*);

void FUN_142710290(Object* apArg1)
{
    FUN_14270de00(&apArg1->m30);
}
}   // namespace f4m_142710290

// @f4 0x1427102a0
namespace f4m_1427102a0 {
namespace BSScript {
namespace Internal {

// Descriptor for a native (code-implemented) Papyrus function. Only the
// layout this accessor needs is declared here; the parameter array lives at
// 0x30 with its element count stored as a 16-bit value at 0x38.
class NativeFunctionStub
{
public:
	virtual ~NativeFunctionStub();

	uint32_t FUN_1427102a0() const;

	uint64_t unk08;   // 0x08
	uint64_t unk10;   // 0x10  function name
	uint64_t unk18;   // 0x18  documentation string
	uint64_t unk20;   // 0x20
	uint64_t unk28;   // 0x28  return type info
	uint64_t unk30;   // 0x30  parameter array data
	uint16_t unk38;   // 0x38  parameter count
};

static_assert(offsetof(NativeFunctionStub, unk38) == 0x38, "parameter count must sit at 0x38");

// Returns the number of parameters registered for this native function.
uint32_t NativeFunctionStub::FUN_1427102a0() const
{
	return unk38;
}

}
}
}   // namespace f4m_1427102a0

// @f4 0x1427102b0
namespace f4m_1427102b0 {
namespace BSScript {
namespace Internal {
class NativeFunctionStub;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsNative(const NativeFunctionStub*)
{
    return true;
}
}
}
}   // namespace f4m_1427102b0

// @f4 0x1427102c0
namespace f4m_1427102c0 {
// src: RTTI (these are slots of BSScript::Internal::NativeFunctionStub). Stand-in
// for the wider part of that object, which holds a byte at offset 0x40.
struct NativeFunctionStubBytes {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint16_t unk38;
    uint16_t unk3a;
    uint32_t unk3c;
    uint8_t unk40;
};

// Returns the byte at offset 0x40.
uint8_t FUN_1427102c0(NativeFunctionStubBytes* self)
{
    return self->unk40;
}
}   // namespace f4m_1427102c0

// @f4 0x1427102d0
namespace f4m_1427102d0 {
namespace BSScript {
namespace Internal {
class NativeFunctionStub;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsEmpty(const NativeFunctionStub*)
{
    return false;
}
}
}
}   // namespace f4m_1427102d0

// @f4 0x1427102e0
namespace f4m_1427102e0 {
namespace BSScript {
class IFunction {
public:
    enum class FunctionType { kNormal, kPropertyGetter, kPropertySetter };
};

namespace Internal {
class NativeFunctionStub;

// src: RTTI and the modding community Papyrus function interface
IFunction::FunctionType GetFunctionType(const NativeFunctionStub*)
{
    return IFunction::FunctionType::kNormal;
}
}
}
}   // namespace f4m_1427102e0

// @f4 0x1427102f0
namespace f4m_1427102f0 {
// Reads the 32-bit field at offset 0x44.
// src: reasoned name (field getter)

uint32_t FUN_1427102f0(void* self)
{
    return *reinterpret_cast<uint32_t*>(static_cast<char*>(self) + 0x44);
}
}   // namespace f4m_1427102f0

// @f4 0x142710300
namespace f4m_142710300 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t unk48;
};

void* FUN_142710300(UnkObject* self) {
    return &self->unk48;
}
}   // namespace f4m_142710300

// @f4 0x142710310
namespace f4m_142710310 {
namespace BSScript {
namespace Internal {
class NativeFunctionStub;
}
}

void FUN_142710310(BSScript::Internal::NativeFunctionStub*)
{
}
}   // namespace f4m_142710310

// @f4 0x142710320
namespace f4m_142710320 {
// src: PC_PDB_2019 0x142710320
// BSScript::Internal::NativeFunctionStub::Call

class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    const char* QString() const throw();

    void* m_data;
};

namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T const& aFunctor) throw()
        : m_functor(aFunctor), m_msg() {}
    virtual void GetErrorMsg(BSFixedString& arMsg) const {}

    T m_functor;
    BSFixedString m_msg;
};

} // namespace Internal

class Variable {
public:
    Variable() throw() {}

    union {
        struct {
            unsigned int type;
            unsigned int reserved;
        };
        unsigned __int64 q0;
    };
    unsigned __int64 q1;

private:
    void Assign(Variable const& arOther) throw();
    friend struct VariableAccess;
};

class ErrorLogger {
public:
    enum Severity : unsigned int {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };

private:
    void PostCachedError(ICachedErrorMessage const& aMsg, Severity aSeverity) throw();
    friend struct ErrorLoggerAccess;
};

struct VariableAccess {
    static void assign(Variable& arDest, Variable const& arSource) throw() {
        arDest.Assign(arSource);
    }
};

struct ErrorLoggerAccess {
    static void post(ErrorLogger& aLogger,
                     ICachedErrorMessage const& aMsg,
                     ErrorLogger::Severity aSeverity) throw() {
        aLogger.PostCachedError(aMsg, aSeverity);
    }
};

} // namespace BSScript

int FormatTextBuffer(char* aBuffer, unsigned __int64 aSize, const char* aFormat, ...) throw();

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern "C" int atexit(void (*aFn)());
extern "C" char DAT_142bd23c0;

extern "C" {
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
}

struct Stack_142710320 {
    char pad[0x70];
    BSScript::Variable result;
};

struct Stub_142710320 {
    char pad[0x10];
    BSFixedString sName;
};

struct ContextGuard {
    uint32_t prev;
    ContextGuard() throw() : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x12; }
    ~ContextGuard() throw() { DAT_146a8c9c0 = prev; }
};

int FUN_142710320(Stub_142710320* aThis, Stack_142710320*& aStack,
                  BSScript::ErrorLogger* aLogger, void* aVM, bool aInTasklet)
{
    ContextGuard guard;

    const char* name = aThis->sName.QString();

    char errorText[0x400];
    FormatTextBuffer(errorText, 0x400, "error: Unbound native function \"%s\" called", name);

    {
        BSScript::Internal::CachedErrorMessageImpl<char*> msg(errorText);
        BSScript::ErrorLoggerAccess::post(*aLogger, msg, BSScript::ErrorLogger::kError);
    }

    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        *(unsigned __int64*)&DAT_145a69250 = 0;
        *(unsigned int*)&DAT_145a69250 = 0;
        *(unsigned __int64*)((char*)&DAT_145a69250 + 8) = 0;
        atexit((void (*)())&DAT_142bd23c0);
    }

    BSScript::VariableAccess::assign(aStack->result, DAT_145a69250);
    return 0;
}
}   // namespace f4m_142710320

// @f4 0x142710450
namespace f4m_142710450 {
extern char DAT_14671e828;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_142710450() const;
};

const void* BGSProcedureRangeExecState::FUN_142710450() const
{
    return &DAT_14671e828;
}
}   // namespace f4m_142710450

// @f4 0x142710460
namespace f4m_142710460 {
// Clears the result and returns false.
bool FUN_142710460(void* unk1, void* unk2, float* result)
{
    *result = 0.0f;
    return false;
}
}   // namespace f4m_142710460

// @f4 0x142710560
namespace f4m_142710560 {
// src: RTTI (these are slots of BSScript::Internal::NativeFunctionStub). Stand-in
// for the wider part of that object, which holds a flag byte at offset 0x41.
struct NativeFunctionStubFlags {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint16_t unk38;
    uint16_t unk3a;
    uint32_t unk3c;
    uint8_t unk40;
    uint8_t flag41;
};

// Returns the flag byte at offset 0x41.
uint8_t FUN_142710560(NativeFunctionStubFlags* self)
{
    return self->flag41;
}
}   // namespace f4m_142710560

// @f4 0x142710570
namespace f4m_142710570 {
// Writes the byte field at offset 0x41.
// src: reasoned name (field setter)

void FUN_142710570(void* self, char value)
{
    *reinterpret_cast<char*>(static_cast<char*>(self) + 0x41) = value;
}
}   // namespace f4m_142710570

// @f4 0x142710580
namespace f4m_142710580 {
class BSFixedString {
    const char *text;

  public:
    BSFixedString &operator=(const BSFixedString &);
    BSFixedString &operator=(const char *);
    const char *QString() const;
};

namespace BSScript {
class ObjectTypeInfo {
  public:
    char header[0x10];
    BSFixedString name;
};
class StructTypeInfo {
  public:
    char header[0x10];
    BSFixedString name;
};
class TypeInfo {
  public:
    enum RawType {
        None,
        Object,
        String,
        Integer,
        Float,
        Bool,
        Var,
        Struct,
        ObjectArray = 11,
        StringArray,
        IntegerArray,
        FloatArray,
        BoolArray,
        VarArray,
        StructArray
    };
    RawType GetRawType() const;
    ObjectTypeInfo *GetObjectTypeInfo() const;
    ObjectTypeInfo *GetArrayObjectTypeInfo() const;
    StructTypeInfo *GetStructTypeInfo() const;
    StructTypeInfo *GetArrayStructTypeInfo() const;
};
bool TypeAsString(const TypeInfo &, BSFixedString &);
} // namespace BSScript
extern int FUN_1400431d0(char *, unsigned __int64, const char *, ...);
extern BSFixedString DAT_14671e830;
extern BSFixedString DAT_14671e838;
extern BSFixedString DAT_14671e840;
extern BSFixedString DAT_14671e848;
extern BSFixedString DAT_14671e850;
extern BSFixedString DAT_14671e858;
extern BSFixedString DAT_14671e860;
extern BSFixedString DAT_14671e868;
extern BSFixedString DAT_14671e870;
extern BSFixedString DAT_14671e878;
extern BSFixedString DAT_14671e880;
extern BSFixedString DAT_14671e888;

// src: PC_PDB_2019 0x142710580
bool BSScript::TypeAsString(const TypeInfo &akTypeInfo, BSFixedString &arsTypeAsString) {
    bool success = true;
    switch (akTypeInfo.GetRawType()) {
    case TypeInfo::None:
        arsTypeAsString = DAT_14671e838;
        break;
    case TypeInfo::String:
        arsTypeAsString = DAT_14671e840;
        break;
    case TypeInfo::StringArray:
        arsTypeAsString = DAT_14671e848;
        break;
    case TypeInfo::Integer:
        arsTypeAsString = DAT_14671e850;
        break;
    case TypeInfo::IntegerArray:
        arsTypeAsString = DAT_14671e858;
        break;
    case TypeInfo::Float:
        arsTypeAsString = DAT_14671e860;
        break;
    case TypeInfo::FloatArray:
        arsTypeAsString = DAT_14671e868;
        break;
    case TypeInfo::Bool:
        arsTypeAsString = DAT_14671e870;
        break;
    case TypeInfo::BoolArray:
        arsTypeAsString = DAT_14671e878;
        break;
    case TypeInfo::Var:
        arsTypeAsString = DAT_14671e880;
        break;
    case TypeInfo::VarArray:
        arsTypeAsString = DAT_14671e888;
        break;
    case TypeInfo::Object: {
        ObjectTypeInfo *info = akTypeInfo.GetObjectTypeInfo();
        if (info) {
            arsTypeAsString = info->name;
        } else {
            arsTypeAsString = DAT_14671e830;
        }
        break;
    }
    case TypeInfo::ObjectArray: {
        ObjectTypeInfo *info = akTypeInfo.GetArrayObjectTypeInfo();
        if (info) {
            char sarrayType[1024];
            FUN_1400431d0(sarrayType, sizeof(sarrayType), "%s%s", info->name.QString(), "[]");
            arsTypeAsString = sarrayType;
        } else {
            arsTypeAsString = DAT_14671e830;
        }
        break;
    }
    case TypeInfo::Struct: {
        StructTypeInfo *info = akTypeInfo.GetStructTypeInfo();
        if (info) {
            arsTypeAsString = info->name;
        } else {
            arsTypeAsString = DAT_14671e830;
        }
        break;
    }
    case TypeInfo::StructArray: {
        StructTypeInfo *info = akTypeInfo.GetArrayStructTypeInfo();
        if (info) {
            char sarrayType[1024];
            FUN_1400431d0(sarrayType, sizeof(sarrayType), "%s%s", info->name.QString(), "[]");
            arsTypeAsString = sarrayType;
        } else {
            arsTypeAsString = DAT_14671e830;
        }
        break;
    }
    default:
        arsTypeAsString = DAT_14671e830;
        success = false;
    }
    return success;
}
}   // namespace f4m_142710580

// @f4 0x142710a60
namespace f4m_142710a60 {
namespace BSScript
{
	class BSFixedString;
}

class MemoryManager
{
public:
	struct AutoScrapBuffer
	{
		void* pPtr;
	};
};

void FUN_141b0ecc0(MemoryManager::AutoScrapBuffer* buffer, size_t size, unsigned int alignment);
void FUN_141b0ed40(MemoryManager::AutoScrapBuffer* buffer);
void FUN_141b41e70(BSScript::BSFixedString* string, const char* text);

namespace BSScript
{
	// Splits "Element[]" into its element type and reports whether asType is an array type.
	char StringIsArrayType(const char* asType, BSFixedString* asElementType)  // src: PDB 1.10.155
	{
		size_t len = strlen(asType);
		if (len <= 2 || asType[len - 2] != '[' || asType[len - 1] != ']')
			return 0;

		MemoryManager::AutoScrapBuffer buffer;
		FUN_141b0ecc0(&buffer, len, 8u);
		char* pPtr = static_cast<char*>(buffer.pPtr);
		size_t count = len - 2;
		strncpy_s(pPtr, count + 1, asType, count);
		pPtr[len - 2] = 0;
		FUN_141b41e70(asElementType, pPtr);
		FUN_141b0ed40(&buffer);
		return 1;
	}
}
}   // namespace f4m_142710a60

// @f4 0x142710b20
namespace f4m_142710b20 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string) throw();

    const char* data;
};

bool FUN_142710b20(const char* text, BSFixedString* out)
{
    const char* separator = strchr(text, '#');
    if (separator && separator != text)
    {
        char buffer[1024];
        size_t length = separator - text;
        strncpy_s(buffer, length + 1, text, length);
        *out = buffer;
        return true;
    }
    return false;
}
}   // namespace f4m_142710b20

// @f4 0x142710ba0
namespace f4m_142710ba0 {
extern unsigned char DAT_142b57d10[];
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
extern int DAT_1458d4178;
void FUN_1400431d0(__int64, __int64, const char*, __int64, __int64);
void FUN_141b0ecc0(__int64, __int64, int);
void FUN_141b0ed40(__int64);
void FUN_141b41d40(__int64, __int64);
__int64 FUN_141b41d70(__int64, __int64);
void FUN_141b41e70(__int64, __int64);
extern "C" int atexit(void(*)());

__int64 FUN_142710ba0(__int64 a0, __int64 a1, __int64 a2)
{
    const char* s1 = (const char*)a1;
    const char* s2 = (const char*)a2;
    unsigned int v1006 = (unsigned int)DAT_1458d4178;
    unsigned char t1 = (unsigned char)((unsigned char)v1006 & (unsigned char)1);
    if (t1 == (unsigned char)0) {
        unsigned int v1010 = (unsigned int)(v1006 | (unsigned int)1);
        DAT_1458d4178 = (int)v1010;
        FUN_141b41d40((__int64)DAT_1458d4170, (__int64)DAT_142c4bb83);
        atexit((void(*)())(uintptr_t)DAT_142b57d10);
    }
    FUN_141b41d70(a0, (__int64)DAT_1458d4170);
    if (s1 != 0 && *s1 != 0 && s2 != 0 && *s2 != 0) {
        __int64 n1 = (__int64)strlen(s1);
        __int64 n2 = (__int64)strlen(s2);
        __int64 sumMinus2 = n1 + n2 - 2;
        __int64 size = sumMinus2 + 4;
        __int64 v_lh0;
        FUN_141b0ecc0((__int64)&v_lh0, size, 8);
        __int64 v1074 = v_lh0;
        FUN_1400431d0(v1074, size, "%s#%s", a1, a2);
        FUN_141b41e70(a0, v1074);
        FUN_141b0ed40((__int64)&v_lh0);
    }
    return a0;
}
}   // namespace f4m_142710ba0

// @f4 0x142710cc0
namespace f4m_142710cc0 {
struct RefNode {
    virtual ~RefNode();
    long refCount;
    void* target;
    RefNode* next;
};

struct RefOwner {
    void* key;
};

struct RefHolder {
    void* reserved;
    RefNode* head;
};

// FindRefCountedOwner: walks a refcounted node chain looking for the owner key.
// src: reasoned name from the refcounted chain and key comparison.
bool FindRefCountedOwner(RefOwner* owner, RefHolder* holder)
{
    bool matched = false;
    RefNode* node = holder->head;
    if (node != nullptr) {
        _InterlockedIncrement(&node->refCount);
        while (node != nullptr) {
            if (matched) {
                if (node != nullptr && _InterlockedDecrement(&node->refCount) == 0)
                    delete node;
                break;
            }

            void* key = owner->key;
            matched = (node->target == key);
            RefNode* next = node->next;
            if (next != node) {
                RefNode* old = node;
                node = next;
                if (node != nullptr)
                    _InterlockedIncrement(&node->refCount);
                if (old != nullptr && _InterlockedDecrement(&old->refCount) == 0)
                    delete old;
            }
        }
    }
    return matched;
}
}   // namespace f4m_142710cc0

// @f4 0x142710d70
namespace f4m_142710d70 {
struct MapEntry_1427150d0;

struct FixedStringHandle_142710d70
{
    uint64_t unk00;
};

void FUN_14270e710(void* target, FixedStringHandle_142710d70* source);
void FUN_141b41ca0(void*);
void FUN_142710580(void* target, FixedStringHandle_142710d70* value);
void FUN_141b41e60(MapEntry_1427150d0*);

void FUN_142710d70(void* target, FixedStringHandle_142710d70* source, void* secondary)
{
    FixedStringHandle_142710d70 value;
    FUN_14270e710(target, source);
    FUN_141b41ca0((void*)&value);
    FUN_142710580(secondary, &value);
    FUN_14270e710(target, &value);
    FUN_141b41e60((MapEntry_1427150d0*)&value);
}
}   // namespace f4m_142710d70

// @f4 0x142710dd0
namespace f4m_142710dd0 {
extern "C" bool FUN_14270e9e0(void* a, void* b, void* c);
extern "C" void FUN_141b41ca0(void* self);
extern "C" void FUN_142710580(void* self, void* str);
extern "C" void FUN_141b41e60(void* self);

struct BSFixedString_142710dd0 {
    void* data;
};

extern "C" bool FUN_142710dd0(void* a, void* b, void* c, void* d)
{
    bool first = FUN_14270e9e0(d, a, b);
    BSFixedString_142710dd0 str;
    FUN_141b41ca0(&str);
    FUN_142710580(c, &str);
    bool result;
    if (first && FUN_14270e9e0(d, a, &str)) {
        result = true;
    } else {
        result = false;
    }
    FUN_141b41e60(&str);
    return result;
}
}   // namespace f4m_142710dd0

// @f4 0x142710e70
namespace f4m_142710e70 {
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern "C" void* FUN_141b41fe0(void* self);
extern "C" void* FUN_141b41e70(void* self, const char* str);
extern "C" const char DAT_14307bad0[];

struct FUN_1426f12f0_Struct
{
    void* unk00;
};

extern "C" void* FUN_142710e70(FUN_1426f12f0_Struct* self, void* param_rdx)
{
    char buffer[0x400];
    void* name = FUN_141b41fe0(self->unk00);
    FUN_1400431d0(buffer, 0x400, DAT_14307bad0, name);
    return FUN_141b41e70(param_rdx, buffer);
}
}   // namespace f4m_142710e70

// @f4 0x142710ed0
namespace f4m_142710ed0 {
struct Holder_142710ed0 {
    void** table;
};
void** FUN_1426f33d0(void* table, void** out, void* key, bool flag);

// True when the lookup of key yields the expected value.
bool FUN_142710ed0(Holder_142710ed0* holder, void* key, void** expected)
{
    void* table = *holder->table;
    void* found;
    return *expected == *FUN_1426f33d0(table, &found, key, true);
}
}   // namespace f4m_142710ed0
