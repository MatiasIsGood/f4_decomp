// src/f4staging/f4blk_1405c0000_2_f2_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"

// @f4 0x1405c2740
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1405c2740 {
#define NIPOINT3OPS_SPECIAL_MEMBERS

struct NiAVObject : NiRefObject { BSFixedString m_kName; };
extern const char DAT_142cbb024[];
struct VertexBlend;
struct NoOpPreviousValueFunctor {};
extern const NiPoint3 DAT_1438487d0;
extern char DAT_1436e408c;
extern const char* FUN_141b41fe0(const BSFixedString*);
extern void FUN_141b41d40(BSFixedString*, const char*);
extern void FUN_141b41e60(BSFixedString*);
extern void FUN_141b10830(unsigned&, uint64_t, unsigned);
extern void FUN_1405c24f0(VertexBlend*, const BSFixedString&, const NiPoint3*);
extern void* AllocateDefaultAlignedBytes(size_t);

struct VertexEntry {
    BSFixedString key;
    const NiPoint3* value;
    VertexEntry* next;
};
template <class Entry> struct ScatterKernel {
    unsigned state, capacity, freeCount, freeOffset;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
};
struct VertexMap {
    void* traits;
    ScatterKernel<VertexEntry> kernel;
    __forceinline bool Get(const BSFixedString& key, const NiPoint3*& value) const {
        unsigned hash;
        FUN_141b10830(hash, reinterpret_cast<uint64_t>(key.pData), 0);
        VertexEntry* found = 0;
        if (kernel.entries) {
            VertexEntry* entry = kernel.entries + (hash & (kernel.capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != kernel.sentinel);
            }
        }
        const bool valid = found != 0;
        if (valid)
            value = found->value;
        return valid;
    }
};
struct PositionEntry {
    BSFixedString key;
    NiPoint3 value;
    PositionEntry* next;
};
struct PositionKernel : ScatterKernel<PositionEntry> {
    void SetAt(const BSFixedString& key, const NiPoint3& position);
};
extern bool FUN_14032fd40(PositionKernel*, PositionEntry*, unsigned, const BSFixedString&, const NiPoint3&, NoOpPreviousValueFunctor&);
extern void FUN_1403306e0(PositionKernel*);
__forceinline void PositionKernel::SetAt(const BSFixedString& key, const NiPoint3& position) {
    unsigned crc;
    FUN_141b10830(crc, reinterpret_cast<uint64_t>(key.pData), 0);
    const unsigned hash = crc;
    NoOpPreviousValueFunctor handler;
    while (!FUN_14032fd40(this, entries, hash, key, position, handler))
        FUN_1403306e0(this);
}

struct PositionMap {
    void* traits;
    PositionKernel kernel;
    static void* operator new(size_t size) throw() { return AllocateDefaultAlignedBytes(size); }
    PositionMap() {
        kernel.capacity = 0;
        kernel.freeCount = 0;
        kernel.freeOffset = 0;
        kernel.sentinel = reinterpret_cast<PositionEntry*>(&DAT_1436e408c);
        kernel.entries = 0;
    }

};
struct lambda_7ea81543200614987cce10756ce56dcb {
    VertexMap*& vertices;
    VertexBlend& blend;
    NiPoint3& position;
    PositionMap*& positions;
    unsigned operator()(NiAVObject* apObj) const;
};

// src: PC_PDB_2019 0x1405c2740
unsigned lambda_7ea81543200614987cce10756ce56dcb::operator()(NiAVObject* apObj) const {
    if (apObj) {
        const char* cname = FUN_141b41fe0(&apObj->m_kName);
        if (cname) {
            size_t length = strlen(cname);
            if (length > 5 && !_stricmp(cname + length - 5, DAT_142cbb024)) {
                BSFixedString name;
                FUN_141b41d40(&name, cname);
                const NiPoint3* value;
                if (vertices->Get(name, value)) {
                    FUN_1405c24f0(&blend, name, value);
                    if (position != DAT_1438487d0) {
                        if (!positions)
                            positions = new PositionMap;
                        positions->kernel.SetAt(name, position);
                    }
                }
                FUN_141b41e60(&name);
            }
        }
    }
    return 0;
}
}   // namespace f4m_1405c2740
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
