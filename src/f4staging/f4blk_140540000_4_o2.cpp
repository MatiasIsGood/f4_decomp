// src/f4staging/f4blk_140540000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140544480
namespace f4m_140544480 {
struct MatchPattern_140544590 {
    uint64_t unk00;
    uint64_t unk08;
};

struct PropertyEntry_140544590 {
    uint64_t unk00;
};

struct HeaderPrinter_140544590 {
    bool* headerPrinted;
    uint64_t printHeader;
    struct PropertyGroup_140544590** group;

    HeaderPrinter_140544590(bool* hp, uint64_t ph, struct PropertyGroup_140544590** g)
        : headerPrinted(hp), printHeader(ph), group(g) {}
};

struct PrintContext_140544590 {
    bool* volatile filtering;
    const MatchPattern_140544590* pattern;
    void* type;
    HeaderPrinter_140544590* printer;
    void* object;
    void* vm;
    void* varNames;
    bool* printed;

    PrintContext_140544590(bool* f, const MatchPattern_140544590* p, void* t,
                           HeaderPrinter_140544590* pr, void* o, void* v, void* vn, bool* pd)
        : filtering(f), pattern(p), type(t), printer(pr), object(o), vm(v), varNames(vn), printed(pd) {}
};

extern "C" uint32_t FUN_141b42170(const MatchPattern_140544590* pattern) throw();
extern "C" uint32_t FUN_14053a500(const PrintContext_140544590* context, PropertyEntry_140544590* entry);

struct PropertyGroup_140544590 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PropertyEntry_140544590* entries;
    uint64_t unk28;
    uint32_t count;
    uint32_t unk34;

    bool empty() const { return count == 0; }
    PropertyEntry_140544590* begin() const { return empty() ? 0 : entries; }
    PropertyEntry_140544590* end() const { return empty() ? 0 : entries + count; }

    void ForEach(const PrintContext_140544590& func) const
    {
        PropertyEntry_140544590* entry = begin();
        PropertyEntry_140544590* endIt = end();
        while (entry != endIt)
        {
            if (FUN_14053a500(&func, entry) != 1u)
                break;
            entry++;
        }
    }
};

bool FUN_140544480(void* object, void* type, PropertyGroup_140544590** groupPtr,
                   void* varNames, void* vm, const MatchPattern_140544590* pattern, uint64_t printHeader)
{
    bool printedProperties = false;
    int32_t length = FUN_141b42170(pattern);
    PropertyGroup_140544590* group = *groupPtr;
    bool filteringForVariables = length != 0;

    if (group->count > 0u)
    {
        bool localHeaderPrinted = false;
        HeaderPrinter_140544590 printLocalHeader(&localHeaderPrinted, printHeader, groupPtr);
        group->ForEach(PrintContext_140544590(&filteringForVariables, pattern, type, &printLocalHeader,
                                             object, vm, varNames, &printedProperties));
    }
    return printedProperties;
}
}   // namespace f4m_140544480

// @f4 0x140544590
namespace f4m_140544590 {
struct MatchPattern_140544590 {
    uint64_t unk00;
    uint64_t unk08;
};

struct PropertyEntry_140544590 {
    uint64_t unk00;
};

struct HeaderPrinter_140544590 {
    bool* headerPrinted;
    uint64_t printHeader;
    struct PropertyGroup_140544590** group;

    HeaderPrinter_140544590(bool* hp, uint64_t ph, struct PropertyGroup_140544590** g)
        : headerPrinted(hp), printHeader(ph), group(g) {}
};

struct PrintContext_140544590 {
    bool* volatile filtering;
    const MatchPattern_140544590* pattern;
    void* type;
    HeaderPrinter_140544590* printer;
    void* object;
    void* vm;
    void* varNames;
    bool* printed;

    PrintContext_140544590(bool* f, const MatchPattern_140544590* p, void* t,
                           HeaderPrinter_140544590* pr, void* o, void* v, void* vn, bool* pd)
        : filtering(f), pattern(p), type(t), printer(pr), object(o), vm(v), varNames(vn), printed(pd) {}
};

extern "C" uint32_t FUN_141b42170(const MatchPattern_140544590* pattern) throw();
extern "C" uint32_t FUN_140539c80(const PrintContext_140544590* context, PropertyEntry_140544590* entry);

struct PropertyGroup_140544590 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PropertyEntry_140544590* entries;
    uint64_t unk28;
    uint32_t count;
    uint32_t unk34;

    bool empty() const { return count == 0; }
    PropertyEntry_140544590* begin() const { return empty() ? 0 : entries; }
    PropertyEntry_140544590* end() const { return empty() ? 0 : entries + count; }

    void ForEach(const PrintContext_140544590& func) const
    {
        PropertyEntry_140544590* entry = begin();
        PropertyEntry_140544590* endIt = end();
        while (entry != endIt)
        {
            if (FUN_140539c80(&func, entry) != 1u)
                break;
            entry++;
        }
    }
};

bool FUN_140544590(void* object, void* type, PropertyGroup_140544590** groupPtr,
                   void* varNames, void* vm, const MatchPattern_140544590* pattern, uint64_t printHeader)
{
    bool printedProperties = false;
    int32_t length = FUN_141b42170(pattern);
    PropertyGroup_140544590* group = *groupPtr;
    bool filteringForVariables = length != 0;

    if (group->count > 0u)
    {
        bool localHeaderPrinted = false;
        HeaderPrinter_140544590 printLocalHeader(&localHeaderPrinted, printHeader, groupPtr);
        group->ForEach(PrintContext_140544590(&filteringForVariables, pattern, type, &printLocalHeader,
                                             object, vm, varNames, &printedProperties));
    }
    return printedProperties;
}
}   // namespace f4m_140544590

// @f4 0x1405446a0
namespace f4m_1405446a0 {
struct MatchPattern_140544590 {
    uint64_t unk00;
    uint64_t unk08;
};

struct PropertyEntry_140544590 {
    uint64_t unk00;
};

struct HeaderPrinter_140544590 {
    bool* headerPrinted;
    uint64_t printHeader;
    struct PropertyGroup_140544590** group;

    HeaderPrinter_140544590(bool* hp, uint64_t ph, struct PropertyGroup_140544590** g)
        : headerPrinted(hp), printHeader(ph), group(g) {}
};

struct PrintContext_140544590 {
    bool* volatile filtering;
    const MatchPattern_140544590* pattern;
    void* type;
    HeaderPrinter_140544590* printer;
    void* object;
    void* vm;
    void* varNames;
    bool* printed;

    PrintContext_140544590(bool* f, const MatchPattern_140544590* p, void* t,
                           HeaderPrinter_140544590* pr, void* o, void* v, void* vn, bool* pd)
        : filtering(f), pattern(p), type(t), printer(pr), object(o), vm(v), varNames(vn), printed(pd) {}
};

extern "C" uint32_t FUN_141b42170(const MatchPattern_140544590* pattern) throw();
extern "C" uint32_t FUN_140539840(const PrintContext_140544590* context, PropertyEntry_140544590* entry);

struct PropertyGroup_140544590 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PropertyEntry_140544590* entries;
    uint64_t unk28;
    uint32_t count;
    uint32_t unk34;

    bool empty() const { return count == 0; }
    PropertyEntry_140544590* begin() const { return empty() ? 0 : entries; }
    PropertyEntry_140544590* end() const { return empty() ? 0 : entries + count; }

    void ForEach(const PrintContext_140544590& func) const
    {
        PropertyEntry_140544590* entry = begin();
        PropertyEntry_140544590* endIt = end();
        while (entry != endIt)
        {
            if (FUN_140539840(&func, entry) != 1u)
                break;
            entry++;
        }
    }
};

bool FUN_1405446a0(void* object, void* type, PropertyGroup_140544590** groupPtr,
                   void* varNames, void* vm, const MatchPattern_140544590* pattern, uint64_t printHeader)
{
    bool printedProperties = false;
    int32_t length = FUN_141b42170(pattern);
    PropertyGroup_140544590* group = *groupPtr;
    bool filteringForVariables = length != 0;

    if (group->count > 0u)
    {
        bool localHeaderPrinted = false;
        HeaderPrinter_140544590 printLocalHeader(&localHeaderPrinted, printHeader, groupPtr);
        group->ForEach(PrintContext_140544590(&filteringForVariables, pattern, type, &printLocalHeader,
                                             object, vm, varNames, &printedProperties));
    }
    return printedProperties;
}
}   // namespace f4m_1405446a0

// @f4 0x1405447b0
namespace f4m_1405447b0 {
struct MatchPattern_140544590 {
    uint64_t unk00;
    uint64_t unk08;
};

struct PropertyEntry_140544590 {
    uint64_t unk00;
};

struct HeaderPrinter_140544590 {
    bool* headerPrinted;
    uint64_t printHeader;
    struct PropertyGroup_140544590** group;

    HeaderPrinter_140544590(bool* hp, uint64_t ph, struct PropertyGroup_140544590** g)
        : headerPrinted(hp), printHeader(ph), group(g) {}
};

struct PrintContext_140544590 {
    bool* volatile filtering;
    const MatchPattern_140544590* pattern;
    void* type;
    HeaderPrinter_140544590* printer;
    void* object;
    void* vm;
    void* varNames;
    bool* printed;

    PrintContext_140544590(bool* f, const MatchPattern_140544590* p, void* t,
                           HeaderPrinter_140544590* pr, void* o, void* v, void* vn, bool* pd)
        : filtering(f), pattern(p), type(t), printer(pr), object(o), vm(v), varNames(vn), printed(pd) {}
};

extern "C" uint32_t FUN_141b42170(const MatchPattern_140544590* pattern) throw();
extern "C" uint32_t FUN_14053a0c0(const PrintContext_140544590* context, PropertyEntry_140544590* entry);

struct PropertyGroup_140544590 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PropertyEntry_140544590* entries;
    uint64_t unk28;
    uint32_t count;
    uint32_t unk34;

    bool empty() const { return count == 0; }
    PropertyEntry_140544590* begin() const { return empty() ? 0 : entries; }
    PropertyEntry_140544590* end() const { return empty() ? 0 : entries + count; }

    void ForEach(const PrintContext_140544590& func) const
    {
        PropertyEntry_140544590* entry = begin();
        PropertyEntry_140544590* endIt = end();
        while (entry != endIt)
        {
            if (FUN_14053a0c0(&func, entry) != 1u)
                break;
            entry++;
        }
    }
};

bool FUN_1405447b0(void* object, void* type, PropertyGroup_140544590** groupPtr,
                   void* varNames, void* vm, const MatchPattern_140544590* pattern, uint64_t printHeader)
{
    bool printedProperties = false;
    int32_t length = FUN_141b42170(pattern);
    PropertyGroup_140544590* group = *groupPtr;
    bool filteringForVariables = length != 0;

    if (group->count > 0u)
    {
        bool localHeaderPrinted = false;
        HeaderPrinter_140544590 printLocalHeader(&localHeaderPrinted, printHeader, groupPtr);
        group->ForEach(PrintContext_140544590(&filteringForVariables, pattern, type, &printLocalHeader,
                                             object, vm, varNames, &printedProperties));
    }
    return printedProperties;
}
}   // namespace f4m_1405447b0

// @f4 0x1405448c0
namespace f4m_1405448c0 {
struct MatchPattern_140544590 {
    uint64_t unk00;
    uint64_t unk08;
};

struct PropertyEntry_140544590 {
    uint64_t unk00;
};

struct HeaderPrinter_140544590 {
    bool* headerPrinted;
    uint64_t printHeader;
    struct PropertyGroup_140544590** group;

    HeaderPrinter_140544590(bool* hp, uint64_t ph, struct PropertyGroup_140544590** g)
        : headerPrinted(hp), printHeader(ph), group(g) {}
};

struct PrintContext_140544590 {
    bool* volatile filtering;
    const MatchPattern_140544590* pattern;
    void* type;
    HeaderPrinter_140544590* printer;
    void* object;
    void* vm;
    void* varNames;
    bool* printed;

    PrintContext_140544590(bool* f, const MatchPattern_140544590* p, void* t,
                           HeaderPrinter_140544590* pr, void* o, void* v, void* vn, bool* pd)
        : filtering(f), pattern(p), type(t), printer(pr), object(o), vm(v), varNames(vn), printed(pd) {}
};

extern "C" uint32_t FUN_141b42170(const MatchPattern_140544590* pattern) throw();
extern "C" uint32_t FUN_140539400(const PrintContext_140544590* context, PropertyEntry_140544590* entry);

struct PropertyGroup_140544590 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PropertyEntry_140544590* entries;
    uint64_t unk28;
    uint32_t count;
    uint32_t unk34;

    bool empty() const { return count == 0; }
    PropertyEntry_140544590* begin() const { return empty() ? 0 : entries; }
    PropertyEntry_140544590* end() const { return empty() ? 0 : entries + count; }

    void ForEach(const PrintContext_140544590& func) const
    {
        PropertyEntry_140544590* entry = begin();
        PropertyEntry_140544590* endIt = end();
        while (entry != endIt)
        {
            if (FUN_140539400(&func, entry) != 1u)
                break;
            entry++;
        }
    }
};

bool FUN_1405448c0(void* object, void* type, PropertyGroup_140544590** groupPtr,
                   void* varNames, void* vm, const MatchPattern_140544590* pattern, uint64_t printHeader)
{
    bool printedProperties = false;
    int32_t length = FUN_141b42170(pattern);
    PropertyGroup_140544590* group = *groupPtr;
    bool filteringForVariables = length != 0;

    if (group->count > 0u)
    {
        bool localHeaderPrinted = false;
        HeaderPrinter_140544590 printLocalHeader(&localHeaderPrinted, printHeader, groupPtr);
        group->ForEach(PrintContext_140544590(&filteringForVariables, pattern, type, &printLocalHeader,
                                             object, vm, varNames, &printedProperties));
    }
    return printedProperties;
}
}   // namespace f4m_1405448c0
