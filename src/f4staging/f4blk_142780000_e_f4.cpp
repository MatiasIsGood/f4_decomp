// src/f4staging/f4blk_142780000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <utility>
#include "MemoryManager.h"

// @f4 0x14278e260
namespace f4m_14278e260 {
struct BSFixedString;
void FUN_141b41ca0(BSFixedString *);
void FUN_141b41e60(BSFixedString *);
void FUN_141b41ed0(BSFixedString *, const BSFixedString *);

struct BSFixedString
{
    const char *entry;
    BSFixedString()
    {
        FUN_141b41ca0(this);
    }
    ~BSFixedString()
    {
        FUN_141b41e60(this);
    }
    BSFixedString &operator=(const BSFixedString &other)
    {
        FUN_141b41ed0(this, &other);
        return *this;
    }
};

namespace BSScript
{
class ICachedErrorMessage;
class ErrorLogger;
namespace Internal
{
class ReadableStringTable;
}
} // namespace BSScript

void FUN_14270a120(BSScript::ICachedErrorMessage *);
void FUN_14270a140(BSScript::ICachedErrorMessage *);
void FUN_14270ab20(BSScript::ErrorLogger *, const BSScript::ICachedErrorMessage &, const BSFixedString *,
                   unsigned);

namespace BSScript
{
class __declspec(novtable) ICachedErrorMessage
{
  public:
    ICachedErrorMessage()
    {
        FUN_14270a120(this);
    }
    virtual ~ICachedErrorMessage()
    {
        FUN_14270a140(this);
    }
    virtual void GetErrorMsg(BSFixedString &) const = 0;
};

namespace Internal
{
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage
{
    T message;
    BSFixedString cache;

  public:
    explicit CachedErrorMessageImpl(T text) : message(text)
    {
    }
    virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
class IStore
{
  public:
    virtual ~IStore();
    virtual size_t GetSize() const = 0;
    virtual size_t GetPosition() const = 0;
    virtual unsigned Seek(size_t offset, unsigned origin) const = 0;
    virtual unsigned Read(size_t size, void *out) const = 0;
    template <class T> bool ReadValue(T &value) const
    {
        T temp;
        if (Read(sizeof(T), &temp))
            return false;
        value = temp;
        return true;
    }
};
} // namespace BSScript
typedef BSScript::Internal::ReadableStringTable StringTable;
typedef BSScript::IStore Store;
typedef BSScript::ErrorLogger Logger;
bool FUN_14270e130(StringTable *, Store *, BSFixedString *);
bool FUN_14270e220(StringTable *, Store *);

struct ScrapHeap;
struct StringArrayStorage
{
    ScrapHeap *heap;
    BSFixedString *data;
    unsigned capacity;
};
struct StringArray : StringArrayStorage
{
    unsigned size;
};
bool FUN_1424e98b0(StringArray *, unsigned);
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct ScriptMemoryScope
{
    enum
    {
        ScriptLoader = 21
    };
    unsigned previous;
    ScriptMemoryScope() : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = ScriptLoader;
    }
    ~ScriptMemoryScope()
    {
        DAT_146a8c9c0 = previous;
    }
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void FUN_141b0f450(MemoryManager *, unsigned *);
ScrapHeap *FUN_141b0e470(MemoryManager *);
void FUN_141b14580(ScrapHeap *, void *);

struct ScriptOperand
{
    enum
    {
        Identifier = 1,
        String = 2,
        Struct = 8
    };
    unsigned type;
    uint32_t value[2];
};
struct OperandPage
{
    void *allocation;
    OperandPage *next;
    unsigned count;
    ScriptOperand *data;
};
struct Instruction
{
    uint32_t fields[3];
};
void FUN_141b0ecc0(Instruction **, size_t, size_t);
void FUN_141b0ed40(Instruction **);

struct InstructionList
{
    ScrapHeap *heap;
    unsigned count, used;
    uint32_t state[2];
    Instruction *buffer;
    Instruction *first;
    Instruction *current;
    struct PageChain
    {
        OperandPage *first;
        OperandPage *last;
    };
    PageChain chain;
    OperandPage **tail;

    explicit InstructionList(unsigned n)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        heap = FUN_141b0e470(&DAT_1438cc980);
        count = n;
        used = 0;
        state[0] = 0;
        state[1] = 0;
        FUN_141b0ecc0(&buffer, sizeof(Instruction) * n, 8);
        first = buffer;
        current = buffer;
        chain.first = 0;
        chain.last = 0;
        tail = &chain.first;
    }
    void Swap(InstructionList &other)
    {
        std::swap(heap, other.heap);
        std::swap(count, other.count);
        std::swap(used, other.used);
        std::swap(buffer, other.buffer);
        std::swap(first, other.first);
        std::swap(current, other.current);
        std::swap(chain.first, other.chain.first);
        std::swap(chain.last, other.chain.last);
        std::swap(tail, other.tail);
    }
    ~InstructionList()
    {
        {
            ScriptMemoryScope scope;
            for (OperandPage *page = chain.first; page;)
            {
                OperandPage *next = page->next;
                for (unsigned i = 0; i < page->count; ++i)
                {
                    ScriptOperand &op = page->data[i];
                    if (op.type == ScriptOperand::Identifier || op.type == ScriptOperand::String ||
                        op.type == ScriptOperand::Struct)
                        FUN_141b41e60(reinterpret_cast<BSFixedString *>(op.value));
                }
                FUN_141b14580(heap, page);
                page = next;
            }
        }
        FUN_141b0ed40(&buffer);
    }
};
bool FUN_14278c050(InstructionList *, StringTable *, Store *, unsigned char, unsigned char,
                   const BSFixedString *, Logger *);
struct FunctionDefinition
{
    BSFixedString returnType, docString;
    bool isNative, isGlobal;
    unsigned metadata, userFlags;
    StringArray paramNames, paramTypes, localNames, localTypes;
    InstructionList code;
};

bool FUN_14278e260(FunctionDefinition *fn, StringTable *table, Store *store, unsigned char major,
                   unsigned char minor, bool loadDoc, const BSFixedString *script, Logger *logger)
{
    typedef BSScript::Internal::CachedErrorMessageImpl<const char *> ErrorMessage;
    bool ok = true;
    BSFixedString ret;
    if (!FUN_14270e130(table, store, &ret))
    {
        FUN_14270ab20(logger, ErrorMessage("Error reading function return type from store."), script, 3);
        ok = false;
    }
    else
    {
        fn->returnType = ret;
    }
    BSFixedString doc;
    if (ok)
    {
        ok = loadDoc ? FUN_14270e130(table, store, &doc) : FUN_14270e220(table, store);
        if (!ok)
            FUN_14270ab20(logger, ErrorMessage("Error reading function docstring from store."), script, 3);
        else
            fn->docString = doc;
    }

    unsigned userFlags = 0;
    if (!ok || store->ReadValue(userFlags))
        fn->userFlags = userFlags;
    else
    {
        FUN_14270ab20(logger, ErrorMessage("Error reading function user-flags from store."), script, 3);
        ok = false;
    }
    unsigned char flags = 0;
    if (ok)
    {
        if (!store->ReadValue(flags))
        {
            FUN_14270ab20(logger, ErrorMessage("Error reading function flags from store."), script, 3);
            ok = false;
        }
    }
    fn->isNative = (flags & 2) != 0;
    fn->isGlobal = (flags & 1) != 0;

    unsigned short numParams = 0;
    if (ok)
    {
        if (!store->ReadValue(numParams))
        {
            FUN_14270ab20(logger, ErrorMessage("Error reading function param count from store."), script, 3);
            ok = false;
        }
    }
    unsigned paramCount = numParams;
    {
        ScriptMemoryScope scope;
        FUN_1424e98b0(&fn->paramNames, paramCount);
        FUN_1424e98b0(&fn->paramTypes, paramCount);
    }
    for (unsigned i = 0; ok && i < paramCount; ++i)
    {
        BSFixedString name, type;
        if (!FUN_14270e130(table, store, &name))
        {
            FUN_14270ab20(logger, ErrorMessage("Error reading function parameter name from store."), script,
                          3);
            ok = false;
        }
        if (ok && !FUN_14270e130(table, store, &type))
        {
            FUN_14270ab20(logger, ErrorMessage("Error reading function parameter type from store."), script,
                          3);
            ok = false;
        }
        if (ok)
        {
            ScriptMemoryScope scope;
            fn->paramNames.data[i] = name;
            fn->paramTypes.data[i] = type;
        }
    }

    unsigned short numLocals = 0;
    if (ok && !store->ReadValue(numLocals))
    {
        FUN_14270ab20(logger, ErrorMessage("Error reading function locals count from store."), script, 3);
        ok = false;
    }
    else
    {
        unsigned localCount = numLocals;
        {
            ScriptMemoryScope scope;
            FUN_1424e98b0(&fn->localNames, localCount);
            FUN_1424e98b0(&fn->localTypes, localCount);
        }
        for (unsigned i = 0; ok && i < localCount; ++i)
        {
            BSFixedString name, type;
            if (!FUN_14270e130(table, store, &name))
            {
                FUN_14270ab20(logger, ErrorMessage("Error reading function local name from store."), script,
                              3);
                ok = false;
            }
            if (ok && !FUN_14270e130(table, store, &type))
            {
                FUN_14270ab20(logger, ErrorMessage("Error reading function type name from store."), script,
                              3);
                ok = false;
            }
            if (ok)
            {
                ScriptMemoryScope scope;
                fn->localNames.data[i] = name;
                fn->localTypes.data[i] = type;
            }
        }

        unsigned short instructionCount = 0;
        if (ok && !store->ReadValue(instructionCount))
        {
            FUN_14270ab20(logger, ErrorMessage("Error reading function code size from store."), script, 3);
            ok = false;
        }
        if (instructionCount)
        {
            InstructionList instructions(instructionCount);
            ok = FUN_14278c050(&instructions, table, store, major, minor, script, logger);
            if (ok)
                instructions.Swap(fn->code);
        }
    }
    return ok;
}
}   // namespace f4m_14278e260

// @f4 0x14278ec10
namespace f4m_14278ec10 {
// BSFixedString: a pooled engine string, one pointer wide. The members the unit's other functions use, then the
// destructor (bound by name) and the move construction and move assignment, called by their addresses.
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString& operator=(const char* a_string);

	BSFixedString() {}
	~BSFixedString();
	BSFixedString* FUN_141b41e40(BSFixedString* a_other);
	BSFixedString* FUN_141b41fc0(BSFixedString* a_other);

	const char* m_data;
};

// An entry of three strings, two pointers and two 4-byte values.
struct StringEntry
{
	uint32_t      m_value00;  // 00
	BSFixedString m_name08;   // 08
	void*         m_ptr10;    // 10
	void*         m_ptr18;    // 18
	BSFixedString m_name20;   // 20
	BSFixedString m_name28;   // 28
	uint32_t      m_value30;  // 30

	void FUN_14278ec10(StringEntry* a_other);
};

// Swaps two entries member by member; the strings are swapped by moves through a temporary.
void StringEntry::FUN_14278ec10(StringEntry* a_other)
{
	std::swap(a_other->m_value00, m_value00);
	{
		BSFixedString temp;
		temp.FUN_141b41e40(&a_other->m_name08);
		a_other->m_name08.FUN_141b41fc0(&m_name08);
		m_name08.FUN_141b41fc0(&temp);
	}
	std::swap(a_other->m_ptr10, m_ptr10);
	std::swap(a_other->m_ptr18, m_ptr18);
	{
		BSFixedString temp;
		temp.FUN_141b41e40(&a_other->m_name20);
		a_other->m_name20.FUN_141b41fc0(&m_name20);
		m_name20.FUN_141b41fc0(&temp);
	}
	{
		BSFixedString temp;
		temp.FUN_141b41e40(&a_other->m_name28);
		a_other->m_name28.FUN_141b41fc0(&m_name28);
		m_name28.FUN_141b41fc0(&temp);
	}
	std::swap(a_other->m_value30, m_value30);
}
}   // namespace f4m_14278ec10

// @f4 0x14278edf0
namespace f4m_14278edf0 {
extern __declspec(thread) int DAT_146a8c9c0;  // thread-local memory context tag

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* asString);
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);

    void* pData;
};

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

class ScrapHeap {
public:
    void Deallocate(void* apMemory);
};

class AutoMemContext {
public:
    AutoMemContext(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = uiPrevious; }
    int uiPrevious;
};

#pragma pack(push, 4)
struct ArgumentValue {
    uint32_t eType;
    BSFixedString sString;
    uint32_t uiExtra;
    void Release()
    {
        if (eType - 1 <= 1 || eType == 8)
            sString.~BSFixedString();
    }
};
#pragma pack(pop)

struct VariableValue {
    BSFixedString sName;
    void* pExtra;
};

namespace BSScript {
namespace UnlinkedTypes {

struct ObjStruct;

class Property {
public:
    ~Property() { Clear(); }
    void Clear();
    static void operator delete(void* apMem)
    {
        void* pBlock = static_cast<char*>(apMem) - 8;
        static_cast<ScrapHeap*>(*static_cast<void**>(pBlock))->Deallocate(pBlock);
    }

    char pad0[8];
    BSFixedString m8;
    char pad10[0x10];
    BSFixedString m20;
    BSFixedString m28;
};

class Function {
public:
    ~Function();
    static void operator delete(void* apMem)
    {
        void* pBlock = static_cast<char*>(apMem) - 8;
        static_cast<ScrapHeap*>(*static_cast<void**>(pBlock))->Deallocate(pBlock);
    }
};

class Object {
public:
    void ClearClassInfo();
};

}
}

template <class V>
struct ScrapEntry {
    BSFixedString key;
    V value;
    ScrapEntry* pNext;
};

template <class E>
struct ScrapMap {
    char pad0[0xc];
    uint32_t uiCount;
    E* pFree;
    char pad18[8];
    ScrapHeap* pHeap;
    E* pData;
};

void FUN_14272ded0(void* entry, void* value);
void FUN_14272dee0(void* entry, void* value);
struct StateDeleter {};
struct StructDeleter {};
void FUN_142790640(void* map, StateDeleter* deleter, bool abFree);
void FUN_1427907a0(void* map, StructDeleter* deleter, bool abFree);

// src: PC_PDB_2019 0x14278edf0
void BSScript::UnlinkedTypes::Object::ClearClassInfo()
{
    char* pSelf = reinterpret_cast<char*>(this);
    AutoMemContext ctx(0x15);
    *reinterpret_cast<BSFixedString*>(pSelf + 0xc0) = BSShaderDataEmptyPath();
    *reinterpret_cast<BSFixedString*>(pSelf + 0xc8) = BSShaderDataEmptyPath();
    *reinterpret_cast<BSFixedString*>(pSelf + 0xd0) = BSShaderDataEmptyPath();
    *reinterpret_cast<uint32_t*>(pSelf + 0xdc) = 0;

    ScrapMap<ScrapEntry<VariableValue> >& variables = *reinterpret_cast<ScrapMap<ScrapEntry<VariableValue> >*>(pSelf + 0xe0);
    if (variables.pData) {
        uint32_t n = variables.uiCount;
        ScrapEntry<VariableValue>* e = variables.pData;
        for (; n; ) {
            --n;
            if (e->pNext) {
                FUN_14272ded0(e, &e->value);
                e->pNext = 0;
                e->value.sName.~BSFixedString();
                e->key.~BSFixedString();
            }
            ++e;
        }
        variables.pHeap->Deallocate(variables.pData);
        variables.pData = 0;
    }
    variables.uiCount = 0;
    variables.pFree = 0;

    ScrapMap<ScrapEntry<BSScript::UnlinkedTypes::Property*> >& properties = *reinterpret_cast<ScrapMap<ScrapEntry<BSScript::UnlinkedTypes::Property*> >*>(pSelf + 0x110);
    if (properties.pData) {
        uint32_t n = properties.uiCount;
        ScrapEntry<BSScript::UnlinkedTypes::Property*>* e = properties.pData;
        for (; n; ) {
            --n;
            if (e->pNext) {
                delete e->value;
                e->pNext = 0;
                e->key.~BSFixedString();
            }
            ++e;
        }
        properties.pHeap->Deallocate(properties.pData);
        properties.pData = 0;
    }
    properties.uiCount = 0;
    properties.pFree = 0;

    ScrapMap<ScrapEntry<BSScript::UnlinkedTypes::Function*> >& statics = *reinterpret_cast<ScrapMap<ScrapEntry<BSScript::UnlinkedTypes::Function*> >*>(pSelf + 0x140);
    if (statics.pData) {
        uint32_t n = statics.uiCount;
        ScrapEntry<BSScript::UnlinkedTypes::Function*>* e = statics.pData;
        for (; n; ) {
            --n;
            if (e->pNext) {
                delete e->value;
                e->pNext = 0;
                e->key.~BSFixedString();
            }
            ++e;
        }
        statics.pHeap->Deallocate(statics.pData);
        statics.pData = 0;
    }
    statics.uiCount = 0;
    statics.pFree = 0;

    ScrapMap<ScrapEntry<BSScript::UnlinkedTypes::Function*> >& empty = *reinterpret_cast<ScrapMap<ScrapEntry<BSScript::UnlinkedTypes::Function*> >*>(pSelf + 0x1a0);
    if (empty.pData) {
        uint32_t n = empty.uiCount;
        ScrapEntry<BSScript::UnlinkedTypes::Function*>* e = empty.pData;
        for (; n; ) {
            --n;
            if (e->pNext) {
                delete e->value;
                e->pNext = 0;
                e->key.~BSFixedString();
            }
            ++e;
        }
        empty.pHeap->Deallocate(empty.pData);
        empty.pData = 0;
    }

    empty.uiCount = 0;
    empty.pFree = 0;
    {
        StructDeleter structDeleter;
        FUN_1427907a0(pSelf + 0x178, &structDeleter, true);
    }
    {
        StateDeleter stateDeleter;
        FUN_142790640(pSelf + 0x1d8, &stateDeleter, true);
    }

    ScrapMap<ScrapEntry<ArgumentValue> >& initial = *reinterpret_cast<ScrapMap<ScrapEntry<ArgumentValue> >*>(pSelf + 0x208);
    if (initial.pData) {
        uint32_t n = initial.uiCount;
        ScrapEntry<ArgumentValue>* e = initial.pData;
        for (; n; ) {
            --n;
            if (e->pNext) {
                FUN_14272dee0(e, &e->value);
                e->pNext = 0;
                e->value.Release();
                e->key.~BSFixedString();
            }
            ++e;
        }
        initial.pHeap->Deallocate(initial.pData);
        initial.pData = 0;
    }
    initial.uiCount = 0;
    initial.pFree = 0;

    *reinterpret_cast<BSFixedString*>(pSelf + 0x238) = BSShaderDataEmptyPath();
}
}   // namespace f4m_14278edf0
