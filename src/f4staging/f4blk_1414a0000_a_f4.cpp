// src/f4staging/f4blk_1414a0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1414aa3b0
namespace f4m_1414aa3b0 {
// Vtable of the BShkbHkxDB entry database.  src: RTTI (class key)
extern "C" char DAT_142db9868[];

// Global database lock word.  src: reasoned name
extern "C" uint64_t DAT_1438ccfd0;

// Base constructor of the database body.  src: reasoned name
void FUN_1414ac3b0(void* body);

// Destroys one bucket of the fixed entry table.  src: reasoned name
void FUN_1414a8740(void* bucket, void** context);

// Destroys the resource collection at +0x80.  src: reasoned name
void FUN_140127750(void* collection);

// Releases the handle stored at +0x88.  src: reasoned name
void FUN_141b7dbe0(void* handle);

// Base class of the database; its destructor is the remaining teardown.  src: reasoned name
class _FUN_141b6d1a0 {
public:
    ~_FUN_141b6d1a0() throw();
};

// Fixed string member.  src: reasoned name
class BSFixedString {
public:
    ~BSFixedString() throw();

    void* data;
};

// One entry of the fixed chunk table: two fixed strings and a link.  src: reasoned name
struct ChunkEntry {
    BSFixedString name;     // +0
    BSFixedString path;     // +8
    void* link;             // +0x10
};

// Database object torn down here.  src: reasoned name
class HkxDatabase : public _FUN_141b6d1a0 {
public:
    ~HkxDatabase();

    void** vtable;          // +0
    char pad008[0xf8];
    char body[1];           // +0x100
};

// Destroys the BShkbHkxDB entry database.  src: reasoned name
HkxDatabase::~HkxDatabase()
{
    char* data = (char*)this + 0x100;
    vtable = (void**)DAT_142db9868;
    FUN_1414ac3b0(data);

    void* context = data;
    uint64_t buckets = 0x20;
    do {
        FUN_1414a8740(data + 0x22600, &context);
    } while (--buckets);

    DAT_1438ccfd0 = buckets;

    ChunkEntry* entry = (ChunkEntry*)(data + 0x22508);
    int32_t remaining = 0x3ff;
    do {
        --entry;
        entry->~ChunkEntry();
    } while (--remaining >= 0);

    FUN_140127750(data + 0x80);
    FUN_141b7dbe0(*(void**)(data + 0x88));
}
}   // namespace f4m_1414aa3b0
