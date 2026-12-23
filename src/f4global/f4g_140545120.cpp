#include "f4_common.h"
#include "MemoryManager.h"

#include <new>
#include <type_traits>

class BSFixedString
{
public:
    BSFixedString() throw(); // Q14: String lifetime has no unwind cleanup here.
    explicit BSFixedString(const char* text) throw();


    BSFixedString& operator=(const BSFixedString& other) throw();
    BSFixedString& operator=(const char* text) throw();
    unsigned int QLength() const throw();

private:
    const char* data;
};

// src: PC_PDB_2019
class ScrapHeap
{
public:
    void* Allocate(uint64_t size, uint64_t alignment) throw();
};

// src: PC_PDB_2019
class ConsoleLog
{
public:
    void PrintLine(const char* format, ...) throw();
};

extern const char DAT_142c4bb83[];  // src: empty string literal
extern BSFixedString DAT_1458d4170;  // src: empty filter string
extern unsigned int DAT_1458d4178;  // src: empty string initialization flags
extern ConsoleLog* DAT_1458e0ae0;  // src: console log singleton
extern "C" void FUN_142b57d10();
extern "C" void FUN_141b41e60(BSFixedString*);  // src: empty string cleanup
extern "C" void FUN_140532d60(BSFixedString* pattern);  // src: MakeSubstringMatch

struct ListHeader;
extern "C" void FUN_140534550(void* owner);  // src: owner header callback
// src: heading printed before the first Papyrus entry

// src: completion state shared between the visitor and the empty-result path
struct ListOutput
{
    bool* printedHeader;
    ListHeader* printHeader;
};

class ScriptVirtualMachine;
struct ScriptVisitor;
struct ScriptVisitorImpl;

// src: visitor wrapper passed by reference to ForEachBoundObject
struct ScriptVisitor
{
    std::aligned_storage<3 * sizeof(void*), __alignof(void*)>::type inlineStorage;
    ScriptVisitorImpl* implementation;

    explicit ScriptVisitor(ScriptVisitorImpl* implementation) : implementation(implementation) {}
    void Reset();
};

// src: virtual callable interface for the bound-script visitor
struct ScriptVisitorVTable
{
    ScriptVisitorImpl* (*Copy)(const ScriptVisitorImpl*, void*);
    ScriptVisitorImpl* (*Move)(ScriptVisitorImpl*, void*);
    void (*Invoke)(ScriptVisitorImpl*);
    const void* (*TargetType)(const ScriptVisitorImpl*);
    void (*DeleteThis)(ScriptVisitorImpl*, bool);
};

// src: bound-object enumeration slot in the script virtual machine interface
class ScriptVirtualMachine
{
public:
    virtual void Unmapped00();
    virtual void Unmapped08();
    virtual void Unmapped10();
    virtual void Unmapped18();
    virtual void Unmapped20();
    virtual void Unmapped28();
    virtual void Unmapped30();
    virtual void Unmapped38();
    virtual void Unmapped40();
    virtual void Unmapped48();
    virtual void Unmapped50();
    virtual void Unmapped58();
    virtual void Unmapped60();
    virtual void Unmapped68();
    virtual void Unmapped70();
    virtual void Unmapped78();
    virtual void Unmapped80();
    virtual void Unmapped88();
    virtual void Unmapped90();
    virtual void Unmapped98();
    virtual void UnmappedA0();
    virtual void UnmappedA8();
    virtual void UnmappedB0();
    virtual void UnmappedB8();
    virtual void UnmappedC0();
    virtual void UnmappedC8();
    virtual void UnmappedD0();
    virtual void UnmappedD8();
    virtual void UnmappedE0();
    virtual void UnmappedE8();
    virtual void ForEachBoundObject(uint64_t handle, const ScriptVisitor& visitor) throw();
};

// src: virtual machine smart pointer layout
struct ScriptMachinePtr
{
    ScriptVirtualMachine* machine;
};

extern const ScriptVisitorVTable DAT_142ca2508;  // src: RTTI for the bound-script visitor

// src: captures of the bound-script visitor and its scrap allocation
struct ScriptVisitCaptures
{
    bool* hasScriptFilter;
    BSFixedString* scriptFilter;
    bool* foundMatch;
    const ScriptMachinePtr* machine;
    BSFixedString* memberFilter;
    ListOutput* output;
};

// src: callable and allocator layout inferred from its capture storage
struct ScriptVisitorImpl
{
    const ScriptVisitorVTable& virtualTable;
    ScriptVisitCaptures captures;
    struct ThreadScrapAllocator {} allocator;

    ScriptVisitorImpl() : virtualTable(DAT_142ca2508) {}

    static ScriptVisitorImpl* Bind(void* memory, const ScriptVisitCaptures& bindings)
    {
        ScriptVisitorImpl* implementation = new (memory) ScriptVisitorImpl();
        implementation->captures = bindings;
        return implementation;
    }
};

inline void ScriptVisitor::Reset()
{
    if (implementation)
    {
        implementation->virtualTable.DeleteThis(implementation, static_cast<void*>(implementation) != &inlineStorage);
    }
}

// src: script and member wildcard listing, inferred from the console messages
void FUN_140545120(uint64_t handle, const ScriptMachinePtr& machine, const char* pattern,
                   ListHeader& printHeader)
{
    // Q14: The local flag storage preserves the word initialization and the byte captures.
    union
    {
        unsigned int matchState;
        bool foundMatch;
    };
    matchState = 0;
    BSFixedString scriptFilter;
    BSFixedString memberFilter;

    if (pattern && *pattern)
    {
        unsigned int initFlags = DAT_1458d4178;
        if ((initFlags & 1) == 0)
        {
            // Q14: Keep the guard update in the placement expression.
            new ((DAT_1458d4178 = initFlags | 1, &DAT_1458d4170)) BSFixedString(DAT_142c4bb83);
            atexit(FUN_142b57d10);
        }
        scriptFilter = DAT_1458d4170;
        memberFilter = pattern;

        const char* separator = strchr(pattern, '.');
        if (separator)
        {
            unsigned int length = static_cast<unsigned int>(strlen(pattern)) + 1;
            MemoryManager::AutoScrapBuffer buffer(length, 8);
            char* copy = static_cast<char*>(buffer.pPtr);
            strcpy_s(copy, length, pattern);
            copy[separator - pattern] = '\0';
            scriptFilter = copy;
            memberFilter = separator + 1;
        }

        FUN_140532d60(&scriptFilter);
        FUN_140532d60(&memberFilter);
    }

    union
    {
        unsigned int scriptFilterState;
        bool hasScriptFilter;
    };
    hasScriptFilter = scriptFilter.QLength() != 0;
    bool hasMemberFilter = memberFilter.QLength() != 0;
    ListOutput output;
    output.printHeader = &printHeader;
    foundMatch = false;
    union
    {
        unsigned int headerState;
        bool printedHeader;
    };
    printedHeader = false;
    output.printedHeader = &printedHeader;

    {
        const ScriptVisitCaptures captures = {&hasScriptFilter, &scriptFilter, &foundMatch, &machine, &memberFilter, &output};
        void* memory = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(ScriptVisitorImpl), 8);
        ScriptVisitor visitor(memory ? ScriptVisitorImpl::Bind(memory, captures) : nullptr);
        machine.machine->ForEachBoundObject(handle, visitor);
        visitor.Reset();
    }

    if (!foundMatch)
    {
        if (!*output.printedHeader)
        {
            *output.printedHeader = true;
            FUN_140534550(*reinterpret_cast<void**>(output.printHeader));
            DAT_1458e0ae0->PrintLine("--- Papyrus ---------------------------------");
        }
        const char* message =
            (hasScriptFilter || hasMemberFilter) ? "No matches found" : "No papyrus scripts attached";
        DAT_1458e0ae0->PrintLine(message);
    }

    FUN_141b41e60(&memberFilter);
    FUN_141b41e60(&scriptFilter);
}
