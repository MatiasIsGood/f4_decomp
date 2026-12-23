// src/f4staging/f4blk_1406f0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1406f9120
namespace f4m_1406f9120 {
struct SaveReader;
struct LoadContext;
struct Entry { unsigned formId, first, second, third, fourth; };
struct InternedName { const char* text; };
struct Procedure;
struct ProcedureFactory { virtual ~ProcedureFactory(); virtual Procedure* Create() = 0; };
struct Bucket { const char* key; ProcedureFactory* factory; Bucket* next; };
struct Registry;
struct BGSProcedureSandboxExecState;
struct PathReader { void** methods; SaveReader* reader; };

extern void FUN_140d06e20(SaveReader*, void*, unsigned, unsigned);
extern void FUN_140e8f200(void*, SaveReader*);
extern void FUN_140009f10(SaveReader*, void*);
extern unsigned FUN_140d06dc0(SaveReader*);
extern void FUN_1406fda10(void*, unsigned);
extern void FUN_1406fdab0(void*, unsigned);
extern void FUN_141b41ca0(InternedName*);
extern void FUN_141b41e60(InternedName*);
extern void FUN_140d06d40(SaveReader*, InternedName*);
extern Registry* FUN_140005480();
extern Registry* FUN_1406bf130();
extern void FUN_141b10830(unsigned*, const char*, unsigned);
extern void FUN_140f3fa20(PathReader*, SaveReader*);
extern void FUN_140f3fa40(PathReader*);
template<class T> inline T& member(void* object, size_t offset)
{
    return *reinterpret_cast<T*>(static_cast<char*>(object) + offset);
}
template<unsigned BucketOffset>
inline void FindEntry(Registry* registry, const InternedName& name, Bucket*& found)
{
    unsigned hash;
    FUN_141b10830(&hash, name.text, 0);
    Bucket* buckets = member<Bucket*>(registry, BucketOffset);
    Bucket* result = 0;
    if (buckets) {
        Bucket* entry = &buckets[hash & (member<unsigned>(registry, 0xc) - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == name.text) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != member<Bucket*>(registry, 0x18));
        }
    }
    found = result;
}
struct ProcedureMethods {
    void* baseMethods[7];
    void (*loadState)(Procedure*, SaveReader*, LoadContext*);
    void* procedureMethods[17];
    void (*loadProcedure)(Procedure*, SaveReader*);
};
struct Procedure { ProcedureMethods* methods; };
struct PathMethods {
    void* inherited[13];
    void (*readPath)(PathReader*, void*);
};

void FUN_1406f9120(BGSProcedureSandboxExecState* state, SaveReader* reader, LoadContext* context)
{
    FUN_140d06e20(reader, &member<unsigned>(state, 0x8), 4, 4);
    FUN_140d06e20(reader, &member<unsigned>(state, 0x68), 4, 4);
    FUN_140d06e20(reader, &member<unsigned>(state, 0x98), 4, 4);
    FUN_140d06e20(reader, &member<unsigned>(state, 0x9c), 4, 4);
    FUN_140d06e20(reader, &member<unsigned char>(state, 0xe3), 1, 1);
    FUN_140e8f200(&member<float>(state, 0xa0), reader);
    FUN_140e8f200(&member<float>(state, 0xa4), reader);
    FUN_140e8f200(&member<float>(state, 0xa8), reader);
    FUN_140d06e20(reader, &member<unsigned char>(state, 0xe4), 1, 1);
    FUN_140d06e20(reader, &member<unsigned char>(state, 0xe5), 1, 1);
    FUN_140d06e20(reader, &member<unsigned char>(state, 0xe6), 1, 1);
    FUN_140d06e20(reader, &member<unsigned char>(state, 0xe7), 1, 1);
    FUN_140d06e20(reader, &member<unsigned>(state, 0xac), 4, 4);
    FUN_140d06e20(reader, &member<unsigned char>(state, 0xbc), 1, 1);
    FUN_140d06e20(reader, &member<unsigned>(state, 0xc4), 4, 4);
    FUN_140d06e20(reader, &member<unsigned>(state, 0xc8), 4, 4);
    FUN_140d06e20(reader, &member<unsigned>(state, 0xcc), 4, 4);
    FUN_140d06e20(reader, &member<unsigned>(state, 0xd0), 4, 4);
    FUN_140d06e20(reader, &member<unsigned>(state, 0xd8), 4, 4);
    FUN_140d06e20(reader, &member<unsigned char>(state, 0xdc), 7, 1);
    FUN_140009f10(reader, &member<unsigned>(state, 0xb8));
    FUN_140009f10(reader, &member<unsigned>(state, 0xc0));
    unsigned count = FUN_140d06dc0(reader);
    Entry*& entries = member<Entry*>(state, 0x10);
    FUN_1406fda10(&entries, count);
    for (unsigned i = 0; i < count; ++i) {
        Entry& entry = entries[i];
        FUN_140d06e20(reader, &entry.first, 4, 4);
        FUN_140d06e20(reader, &entry.second, 4, 4);
        FUN_140d06e20(reader, &entry.fourth, 4, 4);
        FUN_140d06e20(reader, &entry.third, 4, 4);
        FUN_140009f10(reader, &entry.formId);
    }
    bool hasProcedure;
    FUN_140d06e20(reader, &hasProcedure, 1, 1);
    if (hasProcedure) {
        InternedName name;
        FUN_141b41ca0(&name);
        FUN_140d06d40(reader, &name);
        Procedure* procedure = 0;
        Bucket* entry;
        FindEntry<0x1a0>(FUN_140005480(), name, entry);
        if (entry && entry->factory) procedure = entry->factory->Create();
        procedure->methods->loadProcedure(procedure, reader);
        member<Procedure*>(state, 0x40) = procedure;
        FUN_141b41e60(&name);
    }
    {
    InternedName name;
    FUN_141b41ca0(&name);
    FUN_140d06d40(reader, &name);
    Procedure* child = 0;
        Bucket* entry;
        FindEntry<0x1820>(FUN_1406bf130(), name, entry);
        if (entry && entry->factory) child = entry->factory->Create();
    if (child) {
        child->methods->loadState(child, reader, context);
        member<Procedure*>(state, 0x70) = child;
    }
    FUN_141b41e60(&name);
    }
    FUN_140d06e20(reader, &member<unsigned>(state, 0x64), 4, 4);
    PathReader path;
    FUN_140f3fa20(&path, reader);
    reinterpret_cast<PathMethods*>(path.methods)->readPath(&path, &member<char>(state, 0x50));
    FUN_140d06e20(reader, &member<unsigned>(state, 0xd4), 4, 4);
    FUN_140d06e20(reader, &member<unsigned char>(state, 0xe9), 1, 1);
    FUN_140d06e20(reader, &member<unsigned char>(state, 0xeb), 1, 1);
    FUN_140d06e20(reader, &member<unsigned char>(state, 0xea), 1, 1);
    FUN_140d06e20(reader, &member<unsigned>(state, 0xb0), 4, 4);
    FUN_140d06e20(reader, &member<unsigned>(state, 0xb4), 4, 4);
    unsigned locations = FUN_140d06dc0(reader);
    char*& records = member<char*>(state, 0x28);
    FUN_1406fdab0(&records, locations);
    for (unsigned i = 0; i < locations; ++i) FUN_140d06e20(reader, records + i * size_t(0x50), 4, 4);
    member<bool>(state, 0xe8) = true;
    FUN_140f3fa40(&path);
}
}   // namespace f4m_1406f9120
