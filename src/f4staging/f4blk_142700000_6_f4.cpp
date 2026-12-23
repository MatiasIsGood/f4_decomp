// src/f4staging/f4blk_142700000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1427062f0
namespace f4m_1427062f0 {
struct Scratch;
// src: symbol map
struct CachedErrorMessage;

void FUN_141b41ca0(Scratch* scratch);
void FUN_141b41e60(Scratch* scratch);
void FUN_14270a8f0(void* items, CachedErrorMessage* message, uint32_t count);

// The message's cached text: a string handle built and released around the report.
struct CachedText_1427062f0
{
    const char* entry;
    CachedText_1427062f0() { FUN_141b41ca0((Scratch*)this); }
    ~CachedText_1427062f0() { FUN_141b41e60((Scratch*)this); }
};

namespace BSScript
{
class ICachedErrorMessage_1427062f0;
}

void FUN_14270a120(BSScript::ICachedErrorMessage_1427062f0* message);
void FUN_14270a140(BSScript::ICachedErrorMessage_1427062f0* message);

namespace BSScript
{
// src: RTTI BSScript::ICachedErrorMessage
class __declspec(novtable) ICachedErrorMessage_1427062f0
{
public:
    ICachedErrorMessage_1427062f0() { FUN_14270a120(this); }
    virtual ~ICachedErrorMessage_1427062f0() { FUN_14270a140(this); }
    virtual void unk08(CachedText_1427062f0& text) const = 0;
};

namespace Internal
{
// src: RTTI BSScript::Internal::CachedErrorMessageImpl
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage_1427062f0
{
    T message;
    CachedText_1427062f0 cache;

public:
    explicit CachedErrorMessageImpl(T text) : message(text) {}
    virtual void unk08(CachedText_1427062f0& text) const;
};
} // namespace Internal
} // namespace BSScript

struct StackValue_1427062f0
{
    uint64_t type;
    uint64_t value;
};

// Field names follow the labels this function prints.
struct ScriptStack_1427062f0
{
    uint8_t unk00[0x50];
    uint32_t pageCount;              // 0x50
    uint32_t pad54;
    uint32_t frameCount;             // 0x58
    uint8_t unk5C[0x68 - 0x5C];
    uint32_t state;                  // 0x68
    uint32_t freezeState;            // 0x6C
    StackValue_1427062f0 returnValue;// 0x70
    uint32_t stackID;                // 0x80
    uint32_t stackType;              // 0x84
    void* unk88;
    void* callback;                  // 0x90
    void* objectToUnbind;            // 0x98
};

int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
const char* FUN_142707040(uint32_t state);
void FUN_1426f03e0(const StackValue_1427062f0* value, char* buffer, uint32_t size, bool first, bool second);
extern const char* DAT_1438bd598;
extern const char* DAT_1438bd5a0;
extern const char* DAT_1438bd5a8;
extern const char* DAT_1438bd5b0;

static inline void Report_1427062f0(void* logger, const BSScript::ICachedErrorMessage_1427062f0& message)
{
    FUN_14270a8f0(logger, (CachedErrorMessage*)&message, 0);
}

// Writes a script stack's summary to the error logger, one line per property.
void FUN_1427062f0(const ScriptStack_1427062f0* stack, void* logger)
{
    using BSScript::Internal::CachedErrorMessageImpl;
    char text[1024];
    FUN_1400431d0(text, sizeof(text), "Dumping stack %u:", stack->stackID);
    Report_1427062f0(logger, CachedErrorMessageImpl<char*>(text));
    FUN_1400431d0(text, sizeof(text), "\tFrame count: %u (Page count: %u)", stack->frameCount, stack->pageCount);
    Report_1427062f0(logger, CachedErrorMessageImpl<char*>(text));

    const char* freeze = "<invalid freeze state>";
    switch (stack->freezeState)
    {
    case 0: freeze = "Unfrozen"; break;
    case 1: freeze = "Freezing"; break;
    case 2: freeze = "Frozen"; break;
    }
    FUN_1400431d0(text, sizeof(text), "\tState: %s (Freeze state: %s)", FUN_142707040(stack->state), freeze);
    Report_1427062f0(logger, CachedErrorMessageImpl<char*>(text));

    const char* type = DAT_1438bd5b0;
    switch (stack->stackType)
    {
    case 0: type = DAT_1438bd598; break;
    case 1: type = DAT_1438bd5a0; break;
    case 2: type = DAT_1438bd5a8; break;
    }
    FUN_1400431d0(text, sizeof(text), "\tType: %s", type);
    Report_1427062f0(logger, CachedErrorMessageImpl<char*>(text));

    char value[1024];
    FUN_1426f03e0(&stack->returnValue, value, sizeof(value), true, false);
    FUN_1400431d0(text, sizeof(text), "\tReturn register: %s", value);
    Report_1427062f0(logger, CachedErrorMessageImpl<char*>(text));
    FUN_1400431d0(text, sizeof(text), "\tHas stack callback: %s", stack->callback ? "Yes" : "No");
    Report_1427062f0(logger, CachedErrorMessageImpl<char*>(text));
    FUN_1400431d0(text, sizeof(text), "\tHas unbind object: %s", stack->objectToUnbind ? "Yes" : "No");
    Report_1427062f0(logger, CachedErrorMessageImpl<char*>(text));
    Report_1427062f0(logger, CachedErrorMessageImpl<const char*>("\tStack trace:"));
}
}   // namespace f4m_1427062f0

// @f4 0x142706700
namespace f4m_142706700 {
// Papyrus stack: writes one stack frame (function, line and every local variable
// with its value) to a script error log.
// src: reasoned from the error log calls and the frame/page walks

class BSFixedString
{
public:
	~BSFixedString();
	const char* FUN_141b41fe0() const;

	void* data;
};

// Empty string, built by its own constructor.
class CachedString_FUN_141b41ca0 : public BSFixedString
{
public:
	CachedString_FUN_141b41ca0();
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

namespace BSScript
{
	class ErrorMessageBase_FUN_14270a140
	{
	public:
		virtual ~ErrorMessageBase_FUN_14270a140();
	};

	class ICachedErrorMessage_FUN_14270a120 : public ErrorMessageBase_FUN_14270a140
	{
	public:
		ICachedErrorMessage_FUN_14270a120();
	};

	namespace Internal
	{
		template <class T>
		class CachedErrorMessageImpl : public ICachedErrorMessage_FUN_14270a120
		{
		public:
			CachedErrorMessageImpl(T value) : message(value) {}

			T message;
			CachedString_FUN_141b41ca0 cached;
		};
	}
}

class ErrorLog
{
public:
	void FUN_14270a8f0(const BSScript::ICachedErrorMessage_FUN_14270a120& message, int severity);
};

// Script function (native or compiled), reference counted.
class IFunction
{
public:
	virtual ~IFunction();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual void Unk20();
	virtual void Unk28();
	virtual void Unk30();
	virtual void Unk38();
	virtual bool GetIsNative();
	virtual void Unk48();
	virtual bool GetIsStatic();
	virtual void Unk58();
	virtual void Unk60();
	virtual void Unk68();
	virtual void Unk70();
	virtual void Unk78();
	virtual void Unk80();
	virtual bool TranslateIPToLineNumber(uint32_t ip, uint32_t* line);
	virtual bool GetVarNameForStackIndex(uint32_t index, BSFixedString* name);

	uint32_t refCount;
};

struct FunctionCode
{
	uint32_t FUN_14278a1b0(uint32_t ip);
};

class ScriptFunction : public IFunction
{
public:
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	FunctionCode code;
};

template <class T>
class BSTSmartPointer
{
public:
	BSTSmartPointer(T* p) : ptr(0)
	{
		if (p)
		{
			ptr = p;
			_InterlockedIncrement((long*)&p->refCount);
		}
	}
	~BSTSmartPointer()
	{
		if (ptr && _InterlockedDecrement((long*)&ptr->refCount) == 0)
			delete ptr;
	}

	T* ptr;
};

struct Variable
{
	void* type;
	void* value;
};

struct StackFrame
{
	void* unk00;
	void* unk08;
	IFunction* owningFunction;
	void* unk18;
	uint32_t ip;
	uint32_t pad24;
	void* unk28;
	void* unk30;
	uint32_t size;
	uint32_t pad3c;
};

struct StackPage
{
	uint32_t size;
	char data[4];
};

struct PageEntry
{
	StackPage* page;
	uint32_t unk08;
	uint32_t pad0c;
};

void FUN_1426f03e0(const Variable* var, char* out, uint32_t outSize, bool quoteStrings, bool flag);

static bool InPage(const StackPage* p, const StackFrame* frame)
{
	return (const char*)frame >= p->data && (const char*)frame < p->data + p->size;
}

class Stack
{
public:
	void FUN_142706c40(StackFrame* frame, BSFixedString* name, bool full);
	void FUN_142706700(StackFrame* frame, const char* prefix, ErrorLog* log, bool full);

	void* unk00;
	void* unk08;
	void* unk10;
	uint32_t capacity;
	uint32_t pad1c;
	union
	{
		PageEntry* heapPages;
		PageEntry inlinePages[3];
	};
	uint32_t pageCount;
};

extern "C" const char DAT_142c57a60[];
extern "C" const char DAT_14307b4d0[];
extern "C" const char DAT_14307b4e0[];
extern "C" const char DAT_14307b4f8[];
extern "C" const char DAT_14307b508[];
extern "C" const char DAT_14307b518[];

void Stack::FUN_142706700(StackFrame* frame, const char* prefix, ErrorLog* log, bool full)
{
	char buffer[0x400];
	CachedString_FUN_141b41ca0 name;
	FUN_142706c40(frame, &name, full);
	FormatTextBuffer(buffer, 0x400, DAT_142c57a60, prefix, name.FUN_141b41fe0());
	log->FUN_14270a8f0(BSScript::Internal::CachedErrorMessageImpl<char*>(buffer), 0);

	BSTSmartPointer<IFunction> function(frame->owningFunction);
	if (full)
	{
		uint32_t ip = frame->ip;
		FormatTextBuffer(buffer, 0x400, DAT_14307b4d0, prefix, ip);
		if (!function.ptr->GetIsNative() && !function.ptr->GetIsStatic())
		{
			uint32_t line = static_cast<ScriptFunction*>(function.ptr)->code.FUN_14278a1b0(ip);
			uint32_t len = (uint32_t)strlen(buffer);
			FormatTextBuffer(buffer + len, sizeof(buffer) - len, DAT_14307b4e0, line);
		}
		uint32_t lineNumber = 0;
		if (function.ptr->TranslateIPToLineNumber(ip, &lineNumber))
		{
			uint32_t len = (uint32_t)strlen(buffer);
			FormatTextBuffer(buffer + len, sizeof(buffer) - len, DAT_14307b4f8, lineNumber);
		}
		log->FUN_14270a8f0(BSScript::Internal::CachedErrorMessageImpl<char*>(buffer), 0);
	}

	uint32_t count = frame->size;
	uint32_t page = 0;
	bool found = false;
	while (page < pageCount && !found)
	{
		StackPage* p = ((capacity >> 31) ? inlinePages : heapPages)[page].page;
		if ((const char*)frame >= p->data && (const char*)frame < p->data + p->size)
			found = true;
		else
		{
			found = false;
			++page;
		}
	}
	CachedString_FUN_141b41ca0 varName;
	uint32_t i = 0;
	if (count)
	{
		uint32_t varOffset = 0;
		do
		{
			char valueText[0x3d8];
			uint32_t at = page;
			if (!(at < pageCount && InPage(((capacity >> 31) ? inlinePages : heapPages)[at].page, frame)))
			{
				at = 0;
				bool hit = false;
				while (at < pageCount && !hit)
				{
					StackPage* p = ((capacity >> 31) ? inlinePages : heapPages)[at].page;
					if ((const char*)frame >= p->data && (const char*)frame < p->data + p->size)
						hit = true;
					else
					{
						hit = false;
						++at;
					}
				}
			}
			uint32_t offset = (uint32_t)((const char*)frame - ((capacity >> 31) ? inlinePages : heapPages)[at].page->data) + sizeof(StackFrame) + varOffset;
			while (offset + sizeof(Variable) > ((capacity >> 31) ? inlinePages : heapPages)[at].page->size)
			{
				uint32_t used = ((capacity >> 31) ? inlinePages : heapPages)[at].page->size;
				offset += ((capacity >> 31) ? inlinePages : heapPages)[at].unk08 - used;
				++at;
			}
			FUN_1426f03e0((Variable*)(((capacity >> 31) ? inlinePages : heapPages)[at].page->data + offset), valueText, 0x3d8, true, false);
			if (function.ptr && function.ptr->GetVarNameForStackIndex(i, &varName))
			{
				if (!full && strlen(valueText) > 2 && varName.FUN_141b41fe0()[0] == ':' && varName.FUN_141b41fe0()[1] == ':')
					continue;
				char shortName[0x1e];
				strncpy_s(shortName, varName.FUN_141b41fe0(), 0x1d);
				shortName[0x1d] = 0;
				FormatTextBuffer(buffer, 0x400, DAT_14307b508, prefix, shortName, valueText);
			}
			else
			{
				FormatTextBuffer(buffer, 0x400, DAT_14307b518, prefix, i, valueText);
			}
			log->FUN_14270a8f0(BSScript::Internal::CachedErrorMessageImpl<char*>(buffer), 0);
		} while (++i, varOffset += sizeof(Variable), i < count);
	}
}
}   // namespace f4m_142706700
