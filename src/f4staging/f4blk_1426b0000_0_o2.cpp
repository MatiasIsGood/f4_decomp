// src/f4staging/f4blk_1426b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <vector>

// @f4 0x1426b0080
namespace f4m_1426b0080 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem_1426b0080 { uint64_t v[2]; };

struct DynArray_1426b0080;
extern void FUN_142630670(DynArray_1426b0080* self, size_t count);
extern void FUN_142630710(DynArray_1426b0080* self, size_t count);

static inline void Construct_1426b0080(Elem_1426b0080* dst, const Elem_1426b0080& src) { new (dst) Elem_1426b0080(src); }

struct DynArray_1426b0080 {
    Elem_1426b0080* m_first;
    Elem_1426b0080* m_last;
    Elem_1426b0080* m_end;
    size_t m_inlineSize;
    Elem_1426b0080 m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426b0080::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xfffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142630670(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem_1426b0080& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                FUN_142630710(this, 1);
            }
            Construct_1426b0080(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                FUN_142630710(this, 1);
            }
            Construct_1426b0080(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace f4m_1426b0080

// @f4 0x1426b0180
namespace f4m_1426b0180 {
// A 0x710-byte record.
struct LargeRecord
{
    uint8_t recordData[0x710];
};

// Owner of a record vector and a fixed block of records filled into it.
struct RecordSet
{
    std::vector<LargeRecord> records;  // 0x00
    uint64_t count;                    // 0x18
    LargeRecord pending[1];            // 0x20, count entries
};

void FUN_1426b15f0(std::vector<LargeRecord>* records, size_t capacity);
void FUN_1426b3df0(RecordSet* set, LargeRecord* record);
void FUN_142623790(RecordSet* set);

// Reserves room for capacity records, adds every pending record, then finishes the set.
void FUN_1426b0180(RecordSet* set, size_t capacity)
{
    if (set->records.capacity() < capacity)
    {
        if (set->records.max_size() < capacity)
            std::_Xlength_error("vector<T> too long");
        FUN_1426b15f0(&set->records, capacity);
    }
    for (uint64_t i = 0; i < set->count; ++i)
        FUN_1426b3df0(set, &set->pending[i]);
    FUN_142623790(set);
}
}   // namespace f4m_1426b0180

// @f4 0x1426b0230
namespace f4m_1426b0230 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

}

extern void (*DAT_1465a34c0)(void* ptr);


struct Elem_1426b0230 {
    void* ptr;
    void* last;
    void* end;
    uint8_t post[0x30];
};

struct DynArray_1426b0230;
extern void FUN_1426b16d0(DynArray_1426b0230* self, size_t count);
extern void FUN_1426b3ec0(DynArray_1426b0230* self, const Elem_1426b0230& val);

struct DynArray_1426b0230 {
    Elem_1426b0230* m_first;
    Elem_1426b0230* m_last;
    Elem_1426b0230* m_end;
    size_t m_inlineSize;
    Elem_1426b0230 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426b0230::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x38e38e38e38e38eULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426b16d0(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_1426b3ec0(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        if (m_inlineBuf[i].ptr) {
            DAT_1465a34c0(m_inlineBuf[i].ptr);
            m_inlineBuf[i].ptr = 0;
            m_inlineBuf[i].last = 0;
            m_inlineBuf[i].end = 0;
        }
    }
}
}   // namespace f4m_1426b0230

// @f4 0x1426b0310
namespace f4m_1426b0310 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem_1426b0310 {
    uint8_t raw[0x4a0];
};

struct DynArray_1426b0310;
extern void FUN_1426b17e0(DynArray_1426b0310* self, size_t count);
extern void FUN_1426b3f90(DynArray_1426b0310* self, const Elem_1426b0310& val);
extern void FUN_1426aa550(Elem_1426b0310* elem);

struct DynArray_1426b0310 {
    Elem_1426b0310* m_first;
    Elem_1426b0310* m_last;
    Elem_1426b0310* m_end;
    size_t m_inlineSize;
    Elem_1426b0310 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426b0310::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x3759f22983759fULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426b17e0(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_1426b3f90(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_1426aa550(&m_inlineBuf[i]);
    }
}
}   // namespace f4m_1426b0310

// @f4 0x1426b03f0
namespace f4m_1426b03f0 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem_1426b03f0 {
    uint8_t raw[0xbfe0];
};

struct DynArray_1426b03f0;
extern void FUN_1426b18d0(DynArray_1426b03f0* self, size_t count);
extern void FUN_1426b4060(DynArray_1426b03f0* self, const Elem_1426b03f0& val);
extern void FUN_142622920(Elem_1426b03f0* elem);

struct DynArray_1426b03f0 {
    Elem_1426b03f0* m_first;
    Elem_1426b03f0* m_last;
    Elem_1426b03f0* m_end;
    size_t m_inlineSize;
    Elem_1426b03f0 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426b03f0::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x1558e42606566ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426b18d0(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_1426b4060(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_142622920(&m_inlineBuf[i]);
    }
}
}   // namespace f4m_1426b03f0

// @f4 0x1426b04d0
namespace f4m_1426b04d0 {
struct StagedRecord
{
    uint8_t recordData[512];
};

struct StagedRecordVector
{
    StagedRecord* first;
    StagedRecord* last;
    StagedRecord* limit;
    size_t stagedCount;

    StagedRecord* StagedRecords()
    {
        return reinterpret_cast<StagedRecord*>(this + 1);
    }

    void FUN_1426b04d0(size_t capacity);
};

void FUN_1426b19c0(StagedRecordVector* records, size_t capacity);
void FUN_1426b4140(StagedRecordVector* records, const StagedRecord& record);
void FUN_142638a70(StagedRecord* record);

void StagedRecordVector::FUN_1426b04d0(size_t capacity)
{
    if (static_cast<size_t>(limit - first) < capacity)
    {
        if (capacity > size_t(-1) / sizeof(StagedRecord))
            std::_Xlength_error("vector<T> too long");
        FUN_1426b19c0(this, capacity);
    }

    for (size_t index = 0; index < stagedCount; ++index)
        FUN_1426b4140(this, StagedRecords()[index]);

    for (size_t index = 0; index < stagedCount; ++index)
        FUN_142638a70(&StagedRecords()[index]);
}
}   // namespace f4m_1426b04d0

// @f4 0x1426b0590
namespace f4m_1426b0590 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem_1426b0590 {
    uint8_t raw[0x330];
};

struct DynArray_1426b0590;
extern void FUN_1426b1a90(DynArray_1426b0590* self, size_t count);
extern void FUN_1426b41f0(DynArray_1426b0590* self, const Elem_1426b0590& val);
extern void FUN_142622cb0(Elem_1426b0590* elem);

struct DynArray_1426b0590 {
    Elem_1426b0590* m_first;
    Elem_1426b0590* m_last;
    Elem_1426b0590* m_end;
    size_t m_inlineSize;
    Elem_1426b0590 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426b0590::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x50505050505050ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426b1a90(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_1426b41f0(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_142622cb0(&m_inlineBuf[i]);
    }
}
}   // namespace f4m_1426b0590

// @f4 0x1426b0670
namespace f4m_1426b0670 {
struct Obj { char m_pad[1]; };
Obj* FUN_1426b0670(Obj* self) { return (Obj*)((char*)self + 0x2380); }
}   // namespace f4m_1426b0670

// @f4 0x1426b0680
namespace f4m_1426b0680 {
struct Obj { char m_pad[1]; };
Obj* FUN_1426b0680(Obj* self) { return (Obj*)((char*)self + 0x5500); }
}   // namespace f4m_1426b0680

// @f4 0x1426b0690
namespace f4m_1426b0690 {
// Returns its argument unchanged.
void* FUN_1426b0690(void* object)
{
    return object;
}
}   // namespace f4m_1426b0690

// @f4 0x1426b06a0
namespace f4m_1426b06a0 {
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
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint8_t unk60;
};

void* FUN_1426b06a0(UnkObject* self) {
    return &self->unk60;
}
}   // namespace f4m_1426b06a0

// @f4 0x1426b06b0
namespace f4m_1426b06b0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1426b06b0(Obj* self) { return (Obj*)((char*)self + 0x2128); }
}   // namespace f4m_1426b06b0

// @f4 0x1426b06c0
namespace f4m_1426b06c0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1426b06c0(Obj* self) { return (Obj*)((char*)self + 0x2f0); }
}   // namespace f4m_1426b06c0

// @f4 0x1426b06d0
namespace f4m_1426b06d0 {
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
    uint64_t unk48;
    uint64_t unk50;
    uint8_t unk58;
};

void* FUN_1426b06d0(UnkObject* self) {
    return &self->unk58;
}
}   // namespace f4m_1426b06d0

// @f4 0x1426b06e0
namespace f4m_1426b06e0 {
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
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint8_t unk60;
};

void* FUN_1426b06e0(UnkObject* self) {
    return &self->unk60;
}
}   // namespace f4m_1426b06e0

// @f4 0x1426b06f0
namespace f4m_1426b06f0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1426b06f0(Obj* self) { return (Obj*)((char*)self + 0xd0); }
}   // namespace f4m_1426b06f0

// @f4 0x1426b0700
namespace f4m_1426b0700 {
struct Obj { char m_pad[1]; };
Obj* FUN_1426b0700(Obj* self) { return (Obj*)((char*)self + 0x90); }
}   // namespace f4m_1426b0700

// @f4 0x1426b0710
namespace f4m_1426b0710 {
// Returns its argument unchanged.
void* FUN_1426b0710(void* object)
{
    return object;
}
}   // namespace f4m_1426b0710

// @f4 0x1426b0720
namespace f4m_1426b0720 {
struct Obj { char m_pad[1]; };
Obj* FUN_1426b0720(Obj* self) { return (Obj*)((char*)self + 0x1d0); }
}   // namespace f4m_1426b0720

// @f4 0x1426b0730
namespace f4m_1426b0730 {
void* FUN_1426b0730(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_1426b0730

// @f4 0x1426b0740
namespace f4m_1426b0740 {
struct Obj { char m_pad[1]; };
Obj* FUN_1426b0740(Obj* self) { return (Obj*)((char*)self + 0xd0); }
}   // namespace f4m_1426b0740

// @f4 0x1426b0750
namespace f4m_1426b0750 {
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
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint8_t unk78;
};

void* FUN_1426b0750(UnkObject* self) {
    return &self->unk78;
}
}   // namespace f4m_1426b0750

// @f4 0x1426b0760
namespace f4m_1426b0760 {
// Returns its argument unchanged.
void* FUN_1426b0760(void* object)
{
    return object;
}
}   // namespace f4m_1426b0760

// @f4 0x1426b0770
namespace f4m_1426b0770 {
// Returns its argument unchanged.
void* FUN_1426b0770(void* object)
{
    return object;
}
}   // namespace f4m_1426b0770

// @f4 0x1426b0780
namespace f4m_1426b0780 {
// Returns its argument unchanged.
void* FUN_1426b0780(void* object)
{
    return object;
}
}   // namespace f4m_1426b0780

// @f4 0x1426b0790
namespace f4m_1426b0790 {
// Returns its argument unchanged.
void* FUN_1426b0790(void* object)
{
    return object;
}
}   // namespace f4m_1426b0790

// @f4 0x1426b07a0
namespace f4m_1426b07a0 {
// Returns its argument unchanged.
void* FUN_1426b07a0(void* object)
{
    return object;
}
}   // namespace f4m_1426b07a0

// @f4 0x1426b07b0
namespace f4m_1426b07b0 {
// Returns its argument unchanged.
void* FUN_1426b07b0(void* object)
{
    return object;
}
}   // namespace f4m_1426b07b0

// @f4 0x1426b07c0
namespace f4m_1426b07c0 {
// Returns its argument unchanged.
void* FUN_1426b07c0(void* object)
{
    return object;
}
}   // namespace f4m_1426b07c0

// @f4 0x1426b07d0
namespace f4m_1426b07d0 {
// Returns its argument unchanged.
void* FUN_1426b07d0(void* object)
{
    return object;
}
}   // namespace f4m_1426b07d0

// @f4 0x1426b07e0
namespace f4m_1426b07e0 {
// Returns its argument unchanged.
void* FUN_1426b07e0(void* object)
{
    return object;
}
}   // namespace f4m_1426b07e0

// @f4 0x1426b07f0
namespace f4m_1426b07f0 {
// Returns its argument unchanged.
void* FUN_1426b07f0(void* object)
{
    return object;
}
}   // namespace f4m_1426b07f0

// @f4 0x1426b0800
namespace f4m_1426b0800 {
// Returns its argument unchanged.
void* FUN_1426b0800(void* object)
{
    return object;
}
}   // namespace f4m_1426b0800

// @f4 0x1426b0810
namespace f4m_1426b0810 {
// Returns its argument unchanged.
void* FUN_1426b0810(void* object)
{
    return object;
}
}   // namespace f4m_1426b0810

// @f4 0x1426b0820
namespace f4m_1426b0820 {
struct Obj { char m_pad[1]; };
Obj* FUN_1426b0820(Obj* self) { return (Obj*)((char*)self + 0xc8); }
}   // namespace f4m_1426b0820

// @f4 0x1426b0830
namespace f4m_1426b0830 {
// Returns its argument unchanged.
void* FUN_1426b0830(void* object)
{
    return object;
}
}   // namespace f4m_1426b0830

// @f4 0x1426b0840
namespace f4m_1426b0840 {
// Returns its argument unchanged.
void* FUN_1426b0840(void* object)
{
    return object;
}
}   // namespace f4m_1426b0840

// @f4 0x1426b0850
namespace f4m_1426b0850 {
struct Obj { char m_pad[1]; };
Obj* FUN_1426b0850(Obj* self) { return (Obj*)((char*)self + 0x2080); }
}   // namespace f4m_1426b0850

// @f4 0x1426b0860
namespace f4m_1426b0860 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_1426b0860(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1426b0860

// @f4 0x1426b0870
namespace f4m_1426b0870 {
struct Obj { char m_pad[1]; };
Obj* FUN_1426b0870(Obj* self) { return (Obj*)((char*)self + 0x1f0); }
}   // namespace f4m_1426b0870

// @f4 0x1426b0880
namespace f4m_1426b0880 {
struct Obj { char m_pad[1]; };
Obj* FUN_1426b0880(Obj* self) { return (Obj*)((char*)self + 0x298); }
}   // namespace f4m_1426b0880

// @f4 0x1426b0890
namespace f4m_1426b0890 {
struct Obj { char m_pad[1]; };
Obj* FUN_1426b0890(Obj* self) { return (Obj*)((char*)self + 0x2f0); }
}   // namespace f4m_1426b0890

// @f4 0x1426b08a0
namespace f4m_1426b08a0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1426b08a0(Obj* self) { return (Obj*)((char*)self + 0x188); }
}   // namespace f4m_1426b08a0

// @f4 0x1426b08b0
namespace f4m_1426b08b0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1426b08b0(Obj* self) { return (Obj*)((char*)self + 0x410); }
}   // namespace f4m_1426b08b0

// @f4 0x1426b08c0
namespace f4m_1426b08c0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1426b08c0(Obj* self) { return (Obj*)((char*)self + 0x390); }
}   // namespace f4m_1426b08c0

// @f4 0x1426b08d0
namespace f4m_1426b08d0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1426b08d0(Obj* self) { return (Obj*)((char*)self + 0x2a0); }
}   // namespace f4m_1426b08d0

// @f4 0x1426b08e0
namespace f4m_1426b08e0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1426b08e0(Obj* self) { return (Obj*)((char*)self + 0x66a0); }
}   // namespace f4m_1426b08e0

// @f4 0x1426b08f0
namespace f4m_1426b08f0 {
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
    uint64_t unk48;
    uint8_t unk50;
};

void* FUN_1426b08f0(UnkObject* self) {
    return &self->unk50;
}
}   // namespace f4m_1426b08f0

// @f4 0x1426b0900
namespace f4m_1426b0900 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1426b0900(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1426b0900

// @f4 0x1426b0910
namespace f4m_1426b0910 {
// Returns its argument unchanged.
void* FUN_1426b0910(void* object)
{
    return object;
}
}   // namespace f4m_1426b0910

// @f4 0x1426b0920
namespace f4m_1426b0920 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_1426b0920(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1426b0920

// @f4 0x1426b0930
namespace f4m_1426b0930 {
struct Obj { char m_pad[1]; };
Obj* FUN_1426b0930(Obj* self) { return (Obj*)((char*)self + 0x458); }
}   // namespace f4m_1426b0930

// @f4 0x1426b0940
namespace f4m_1426b0940 {
struct Obj { char m_pad[1]; };
Obj* FUN_1426b0940(Obj* self) { return (Obj*)((char*)self + 0x3d8); }
}   // namespace f4m_1426b0940

// @f4 0x1426b0950
namespace f4m_1426b0950 {
struct Obj { char m_pad[1]; };
Obj* FUN_1426b0950(Obj* self) { return (Obj*)((char*)self + 0x2e8); }
}   // namespace f4m_1426b0950

// @f4 0x1426b0960
namespace f4m_1426b0960 {
struct Obj { char m_pad[1]; };
Obj* FUN_1426b0960(Obj* self) { return (Obj*)((char*)self + 0x1e8); }
}   // namespace f4m_1426b0960

// @f4 0x1426b0970
namespace f4m_1426b0970 {
// FUN_1426b0970: returns the address of the sub-object at offset 0x68.
// src: reasoned name from the field-address-return shape.
struct Self1426b0970 {
    void* f00; void* f08; void* f10; void* f18; void* f20; void* f28; void* f30;
    void* f38; void* f40; void* f48; void* f50; void* f58; void* f60;
    char  value68;
};

void* FUN_1426b0970(Self1426b0970* self) {
    return &self->value68;
}
}   // namespace f4m_1426b0970

// @f4 0x1426b0980
namespace f4m_1426b0980 {
struct Obj { char m_pad[1]; };
Obj* FUN_1426b0980(Obj* self) { return (Obj*)((char*)self + 0x21e8); }
}   // namespace f4m_1426b0980

// @f4 0x1426b0990
namespace f4m_1426b0990 {
// Returns its argument unchanged.
void* FUN_1426b0990(void* object)
{
    return object;
}
}   // namespace f4m_1426b0990

// @f4 0x1426b09a0
namespace f4m_1426b09a0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1426b09a0(Obj* self) { return (Obj*)((char*)self + 0x2170); }
}   // namespace f4m_1426b09a0

// @f4 0x1426b09b0
namespace f4m_1426b09b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

void* FUN_1426b09b0(UnkObject* self) {
    return &self->unk38;
}
}   // namespace f4m_1426b09b0

// @f4 0x1426b09c0
namespace f4m_1426b09c0 {
// src: reasoned name
struct Range {
    void* unknown000;
    uint64_t size;
};

template <class T> inline const T& Smaller(const T& left, const T& right)
{
    return right < left ? right : left;
}

// The smaller of the two sizes.
uint64_t FUN_1426b09c0(const Range* first, const Range* second)
{
    uint64_t b = second->size; uint64_t a = first->size; return Smaller(a, b);
}

}   // namespace f4m_1426b09c0

// @f4 0x1426b09f0
namespace f4m_1426b09f0 {
// Always true (a trivial override).
bool FUN_1426b09f0()
{
    return true;
}
}   // namespace f4m_1426b09f0

// @f4 0x1426b0a00
namespace f4m_1426b0a00 {
// Always true (a trivial override).
bool FUN_1426b0a00()
{
    return true;
}
}   // namespace f4m_1426b0a00

// @f4 0x1426b0a10
namespace f4m_1426b0a10 {
// Always true (a trivial override).
bool FUN_1426b0a10()
{
    return true;
}
}   // namespace f4m_1426b0a10

// @f4 0x1426b0a20
namespace f4m_1426b0a20 {
// Always true (a trivial override).
bool FUN_1426b0a20()
{
    return true;
}
}   // namespace f4m_1426b0a20

// @f4 0x1426b0a30
namespace f4m_1426b0a30 {
// Always true (a trivial override).
bool FUN_1426b0a30()
{
    return true;
}
}   // namespace f4m_1426b0a30

// @f4 0x1426b0a40
namespace f4m_1426b0a40 {
// Always true (a trivial override).
bool FUN_1426b0a40()
{
    return true;
}
}   // namespace f4m_1426b0a40

// @f4 0x1426b0a50
namespace f4m_1426b0a50 {
// Always true (a trivial override).
bool FUN_1426b0a50()
{
    return true;
}
}   // namespace f4m_1426b0a50

// @f4 0x1426b0a60
namespace f4m_1426b0a60 {
// Always true (a trivial override).
bool FUN_1426b0a60()
{
    return true;
}
}   // namespace f4m_1426b0a60

// @f4 0x1426b0a70
namespace f4m_1426b0a70 {
// Always true (a trivial override).
bool FUN_1426b0a70()
{
    return true;
}
}   // namespace f4m_1426b0a70

// @f4 0x1426b0a80
namespace f4m_1426b0a80 {
// Always true (a trivial override).
bool FUN_1426b0a80()
{
    return true;
}
}   // namespace f4m_1426b0a80

// @f4 0x1426b0a90
namespace f4m_1426b0a90 {
// Always true (a trivial override).
bool FUN_1426b0a90()
{
    return true;
}
}   // namespace f4m_1426b0a90

// @f4 0x1426b0aa0
namespace f4m_1426b0aa0 {
// Always true (a trivial override).
bool FUN_1426b0aa0()
{
    return true;
}
}   // namespace f4m_1426b0aa0

// @f4 0x1426b0ab0
namespace f4m_1426b0ab0 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_1426b0ab0() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_1426b0ab0() const
{
    return current - start != 0;
}
}   // namespace f4m_1426b0ab0

// @f4 0x1426b0ac0
namespace f4m_1426b0ac0 {
class TESForm {
public:
    bool FUN_1426b0ac0();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_1426b0ac0()
{
    return vtable != unk08;
}
}   // namespace f4m_1426b0ac0

// @f4 0x1426b0ad0
namespace f4m_1426b0ad0 {
class TESForm {
public:
    bool FUN_1426b0ad0();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_1426b0ad0()
{
    return vtable != unk08;
}
}   // namespace f4m_1426b0ad0

// @f4 0x1426b0ae0
namespace f4m_1426b0ae0 {
class TESForm {
public:
    bool FUN_1426b0ae0();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_1426b0ae0()
{
    return vtable != unk08;
}
}   // namespace f4m_1426b0ae0

// @f4 0x1426b0af0
namespace f4m_1426b0af0 {
class TESForm {
public:
    bool FUN_1426b0af0();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_1426b0af0()
{
    return vtable != unk08;
}
}   // namespace f4m_1426b0af0

// @f4 0x1426b0b00
namespace f4m_1426b0b00 {
class TESForm {
public:
    bool FUN_1426b0b00();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_1426b0b00()
{
    return vtable != unk08;
}
}   // namespace f4m_1426b0b00

// @f4 0x1426b0b10
namespace f4m_1426b0b10 {
class TESForm {
public:
    bool IsInitialized();

    void* vtable;
    void* unk08;
};

bool TESForm::IsInitialized()
{
    return vtable != unk08;
}
}   // namespace f4m_1426b0b10

// @f4 0x1426b0b20
namespace f4m_1426b0b20 {
// Returns the record unchanged; no field is read.
void* FUN_1426b0b20(void* self)
{
    return self;
}
}   // namespace f4m_1426b0b20

// @f4 0x1426b0b30
namespace f4m_1426b0b30 {
// Returns its argument unchanged.
void* FUN_1426b0b30(void* object)
{
    return object;
}
}   // namespace f4m_1426b0b30

// @f4 0x1426b0b40
namespace f4m_1426b0b40 {
// Returns its argument unchanged.
void* FUN_1426b0b40(void* object)
{
    return object;
}
}   // namespace f4m_1426b0b40

// @f4 0x1426b0b50
namespace f4m_1426b0b50 {
// Returns its argument unchanged.
void* FUN_1426b0b50(void* object)
{
    return object;
}
}   // namespace f4m_1426b0b50

// @f4 0x1426b0b60
namespace f4m_1426b0b60 {
// Returns its argument unchanged.
void* FUN_1426b0b60(void* object)
{
    return object;
}
}   // namespace f4m_1426b0b60

// @f4 0x1426b0b70
namespace f4m_1426b0b70 {
// Returns its argument unchanged.
void* FUN_1426b0b70(void* object)
{
    return object;
}
}   // namespace f4m_1426b0b70

// @f4 0x1426b0b80
namespace f4m_1426b0b80 {
// Returns its argument unchanged.
void* FUN_1426b0b80(void* object)
{
    return object;
}
}   // namespace f4m_1426b0b80

// @f4 0x1426b0b90
namespace f4m_1426b0b90 {
// Returns the record unchanged; no field is read.
void* FUN_1426b0b90(void* self)
{
    return self;
}
}   // namespace f4m_1426b0b90

// @f4 0x1426b0ba0
namespace f4m_1426b0ba0 {
// Returns its argument unchanged.
void* FUN_1426b0ba0(void* object)
{
    return object;
}
}   // namespace f4m_1426b0ba0

// @f4 0x1426b0bb0
namespace f4m_1426b0bb0 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void FUN_1426b0bb0(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace f4m_1426b0bb0

// @f4 0x1426b0bd0
namespace f4m_1426b0bd0 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void FUN_1426b0bd0(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace f4m_1426b0bd0

// @f4 0x1426b0bf0
namespace f4m_1426b0bf0 {
struct Obj {
    char m_pad_0x0[0x21d4];
    int m_value;
};

void FUN_1426b0bf0(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_1426b0bf0

// @f4 0x1426b0c00
namespace f4m_1426b0c00 {
struct Obj {
    char m_pad_0x0[0x2120];
    int m_value;
};

void FUN_1426b0c00(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_1426b0c00

// @f4 0x1426b0c10
namespace f4m_1426b0c10 {
struct Obj {
    char m_pad_0x0[0x21e0];
    void* m_value;
};

void FUN_1426b0c10(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1426b0c10

// @f4 0x1426b0c20
namespace f4m_1426b0c20 {
// Holder whose 32-bit value lives at byte offset 0x2314.  // src: reasoned
struct ValueHolder
{
    char m_padding[0x2314];
    int m_value;
};

// Stores the supplied value into the holder.
void FUN_1426b0c20(ValueHolder* holder, int value)
{
    holder->m_value = value;
}
}   // namespace f4m_1426b0c20

// @f4 0x1426b0c30
namespace f4m_1426b0c30 {
struct Obj {
    char m_pad_0x0[0x237c];
    unsigned char m_value;
};

void FUN_1426b0c30(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1426b0c30

// @f4 0x1426b0c40
namespace f4m_1426b0c40 {
struct Obj {
    char m_pad_0x0[0x2326];
    unsigned char m_value;
};

void FUN_1426b0c40(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1426b0c40

// @f4 0x1426b0c50
namespace f4m_1426b0c50 {
struct Obj {
    char m_pad_0x0[0x2324];
    unsigned char m_value;
};

void FUN_1426b0c50(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1426b0c50

// @f4 0x1426b0c60
namespace f4m_1426b0c60 {
struct Obj {
    char m_pad_0x0[0x2325];
    unsigned char m_value;
};

void FUN_1426b0c60(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1426b0c60

// @f4 0x1426b0c70
namespace f4m_1426b0c70 {
struct Obj {
    char m_pad_0x0[0x2318];
    int m_value;
};

void FUN_1426b0c70(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_1426b0c70

// @f4 0x1426b0c80
namespace f4m_1426b0c80 {
struct Obj {
    char m_pad_0x0[0x2308];
    void* m_value;
};

void FUN_1426b0c80(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1426b0c80

// @f4 0x1426b0c90
namespace f4m_1426b0c90 {
struct Obj {
    char m_pad_0x0[0x21d0];
    int m_value;
};

void FUN_1426b0c90(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_1426b0c90

// @f4 0x1426b0ca0
namespace f4m_1426b0ca0 {
void FUN_1426b0ca0(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x231c) = value;
}
}   // namespace f4m_1426b0ca0

// @f4 0x1426b0cb0
namespace f4m_1426b0cb0 {
struct Obj {
    char m_pad_0x0[0x2320];
    int m_value;
};

void FUN_1426b0cb0(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_1426b0cb0

// @f4 0x1426b0cc0
namespace f4m_1426b0cc0 {
struct Obj {
    char m_pad_0x0[0x2374];
    int m_value;
};

void FUN_1426b0cc0(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_1426b0cc0

// @f4 0x1426b0cd0
namespace f4m_1426b0cd0 {
struct Obj {
    char m_pad_0x0[0x21d8];
    int m_value;
};

void FUN_1426b0cd0(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_1426b0cd0

// @f4 0x1426b0ce0
namespace f4m_1426b0ce0 {
struct Object_1426b0ce0
{
    uint8_t unk00[0x30];
    uint32_t value; // 0x30
};

// Sets the 32-bit field at offset 0x30.
void FUN_1426b0ce0(Object_1426b0ce0* object, uint32_t value)
{
    object->value = value;
}
}   // namespace f4m_1426b0ce0

// @f4 0x1426b0cf0
namespace f4m_1426b0cf0 {
struct Obj {
    char m_pad_0x0[0x2310];
    int m_value;
};

void FUN_1426b0cf0(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_1426b0cf0

// @f4 0x1426b0d00
namespace f4m_1426b0d00 {
struct Obj {
    char m_pad_0x0[0x2378];
    int m_value;
};

void FUN_1426b0d00(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_1426b0d00

// @f4 0x1426b0d10
namespace f4m_1426b0d10 {
uintptr_t FUN_1426b0d10(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}
}   // namespace f4m_1426b0d10

// @f4 0x1426b0d20
namespace f4m_1426b0d20 {
uintptr_t FUN_1426b0d20(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}
}   // namespace f4m_1426b0d20

// @f4 0x1426b0d30
namespace f4m_1426b0d30 {
uintptr_t FUN_1426b0d30(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}
}   // namespace f4m_1426b0d30

// @f4 0x1426b0d40
namespace f4m_1426b0d40 {
uintptr_t FUN_1426b0d40(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}
}   // namespace f4m_1426b0d40

// @f4 0x1426b0d50
namespace f4m_1426b0d50 {
uintptr_t FUN_1426b0d50(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}
}   // namespace f4m_1426b0d50

// @f4 0x1426b0d60
namespace f4m_1426b0d60 {
uintptr_t FUN_1426b0d60(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}
}   // namespace f4m_1426b0d60

// @f4 0x1426b0d70
namespace f4m_1426b0d70 {
uintptr_t FUN_1426b0d70(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}
}   // namespace f4m_1426b0d70

// @f4 0x1426b0d80
namespace f4m_1426b0d80 {
struct Entry10
{
	void* pA;
	void* pB;
};

Entry10* FUN_1426b0d80(Entry10* apThis, __int64 aiIndex)
{
	return &apThis[aiIndex + 2];
}
}   // namespace f4m_1426b0d80

// @f4 0x1426b0d90
namespace f4m_1426b0d90 {
struct Entry10
{
	void* pA;
	void* pB;
};

Entry10* FUN_1426b0d90(Entry10* apThis, __int64 aiIndex)
{
	return &apThis[aiIndex + 2];
}
}   // namespace f4m_1426b0d90

// @f4 0x1426b0da0
namespace f4m_1426b0da0 {
struct Entry10
{
	void* pA;
	void* pB;
};

Entry10* FUN_1426b0da0(Entry10* apThis, __int64 aiIndex)
{
	return &apThis[aiIndex + 2];
}
}   // namespace f4m_1426b0da0

// @f4 0x1426b0db0
namespace f4m_1426b0db0 {
struct Obj {
    char m_pad[1];
};
void* FUN_1426b0db0(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x4a0; }
}   // namespace f4m_1426b0db0

// @f4 0x1426b0dc0
namespace f4m_1426b0dc0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_1426b0dc0(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;

    src->unk00 = 0;
    src->unk08 = 0;
    src->unk10 = 0;
}
}   // namespace f4m_1426b0dc0

// @f4 0x1426b0df0
namespace f4m_1426b0df0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_1426b0df0(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;

    src->unk00 = 0;
    src->unk08 = 0;
    src->unk10 = 0;
}
}   // namespace f4m_1426b0df0

// @f4 0x1426b0e20
namespace f4m_1426b0e20 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_1426b0e20(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;

    src->unk00 = 0;
    src->unk08 = 0;
    src->unk10 = 0;
}
}   // namespace f4m_1426b0e20

// @f4 0x1426b0e50
namespace f4m_1426b0e50 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_1426b0e50(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;

    src->unk00 = 0;
    src->unk08 = 0;
    src->unk10 = 0;
}
}   // namespace f4m_1426b0e50

// @f4 0x1426b0e80
namespace f4m_1426b0e80 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_1426b0e80(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;

    src->unk00 = 0;
    src->unk08 = 0;
    src->unk10 = 0;
}
}   // namespace f4m_1426b0e80

// @f4 0x1426b0eb0
namespace f4m_1426b0eb0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_1426b0eb0(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;

    src->unk00 = 0;
    src->unk08 = 0;
    src->unk10 = 0;
}
}   // namespace f4m_1426b0eb0

// @f4 0x1426b0ee0
namespace f4m_1426b0ee0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_1426b0ee0(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;

    src->unk00 = 0;
    src->unk08 = 0;
    src->unk10 = 0;
}
}   // namespace f4m_1426b0ee0

// @f4 0x1426b0f10
namespace f4m_1426b0f10 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_1426b0f10(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;

    src->unk00 = 0;
    src->unk08 = 0;
    src->unk10 = 0;
}
}   // namespace f4m_1426b0f10

// @f4 0x1426b0f40
namespace f4m_1426b0f40 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_1426b0f40(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;

    src->unk00 = 0;
    src->unk08 = 0;
    src->unk10 = 0;
}
}   // namespace f4m_1426b0f40

// @f4 0x1426b0f70
namespace f4m_1426b0f70 {
// The allocator function the vector storage is obtained from.  src: reasoned name
extern "C" void* (*DAT_1465a34b8)(size_t size);

// One element of the vector.  src: reasoned name
struct BigElement {
    uint8_t data[0x178];
};

// The three-pointer vector storage.  src: reasoned name
struct BigVector {
    BigElement* begin;  // 0x00
    BigElement* end;    // 0x08
    BigElement* cap;    // 0x10
};

// std::vector<T>::_Buy — allocates zero-initialised storage for `capacity`
// elements.  src: VC11 <vector> source; string "vector<T> too long"
bool FUN_1426b0f70(BigVector* self, size_t capacity)
{
    self->begin = NULL;
    self->end = NULL;
    self->cap = NULL;

    if (capacity == 0)
        return false;
    else if (0xae4c415c9882b9ull < capacity)
        std::_Xlength_error("vector<T> too long");
    else {
        BigElement* storage =
            (BigElement*)DAT_1465a34b8(capacity * sizeof(BigElement));
        self->begin = storage;
        self->end = storage;
        self->cap = storage + capacity;
    }
    return true;
}
}   // namespace f4m_1426b0f70
