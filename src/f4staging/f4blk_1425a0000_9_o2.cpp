// src/f4staging/f4blk_1425a0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <utility>

// @f4 0x1425a9020
namespace f4m_1425a9020 {
// src: PC_PDB_2019 0x1425a9020
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1425a9020 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1425a9020();
};

void FUN_1425ab7e0(void* apThis);

FixedVectorImpl2_1425a9020::FixedVectorImpl2_1425a9020()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_1425ab7e0(this);
}
}   // namespace f4m_1425a9020

// @f4 0x1425a90d0
namespace f4m_1425a90d0 {
struct Object_1425a90d0
{
    Object_1425a90d0* FUN_1425a90d0(void* pointer, uint32_t value);

    void* pointer; // 0x00
    uint32_t value; // 0x08
};

// Constructor.
Object_1425a90d0* Object_1425a90d0::FUN_1425a90d0(void* pointer, uint32_t value)
{
    this->pointer = pointer;
    this->value = value;
    return this;
}
}   // namespace f4m_1425a90d0

// @f4 0x1425a90e0
namespace f4m_1425a90e0 {
struct ArrayBuffer
{
    void* data;
    uint64_t size;
    uint64_t capacity;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void FUN_1425a90e0(ArrayBuffer* buffer)
{
    if (buffer->data != NULL)
    {
        DAT_1465a34c0(buffer->data);
        buffer->data = NULL;
        buffer->size = 0;
        buffer->capacity = 0;
    }
}
}   // namespace f4m_1425a90e0

// @f4 0x1425a9110
namespace f4m_1425a9110 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1425a9110(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425a9110

// @f4 0x1425a9140
namespace f4m_1425a9140 {
struct Obj {
    void* m_value;
};

void FUN_1425a9140(Obj* self) { self->m_value = 0; }
}   // namespace f4m_1425a9140

// @f4 0x1425a9150
namespace f4m_1425a9150 {
struct Entry
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Array
{
    uint64_t count;
    Entry entries[1];
};

Array* FUN_1425a9150(Array* destination, Array* source)
{
    destination->count = 0;
    for (uint64_t index = 0; index < source->count; ++index)
    {
        Entry* entry = &destination->entries[index];
        if (entry)
            *entry = source->entries[index];
    }
    destination->count = source->count;
    source->count = 0;
    return destination;
}
}   // namespace f4m_1425a9150

// @f4 0x1425a91a0
namespace f4m_1425a91a0 {
// A global singleton instance.
extern char DAT_1425a7f00[];

// Returns the global instance at DAT_1425a7f00.
void* FUN_1425a91a0()
{
    return DAT_1425a7f00;
}
}   // namespace f4m_1425a91a0

// @f4 0x1425a91b0
namespace f4m_1425a91b0 {
// A global singleton instance.
extern char DAT_1425a7f30[];

// Returns the global instance at DAT_1425a7f30.
void* FUN_1425a91b0()
{
    return DAT_1425a7f30;
}
}   // namespace f4m_1425a91b0

// @f4 0x1425a91c0
namespace f4m_1425a91c0 {
struct Item { unsigned __int64 a; unsigned __int64 b; };
struct ItemRange { __int64 count; Item items[1];
};
extern void FUN_1425a89c0(Item* begin, Item* end, __int64 n, unsigned char flags);
void FUN_1425a91c0(void* ctx, ItemRange* range)
{
    (void)ctx;
    Item* end = range->items + range->count;
    Item* begin = range->items;
    FUN_1425a89c0(begin, end, end - begin, 0);
}
}   // namespace f4m_1425a91c0

// @f4 0x1425a91f0
namespace f4m_1425a91f0 {
struct CountryEntry {
    const char* code;
    int id;

    CountryEntry() {}
    CountryEntry(const char* c, int i) : code(c), id(i) {}
    CountryEntry* FUN_1425a90d0(const char* c, int i);
};

CountryEntry* FUN_1425a8ec0(CountryEntry* val);
CountryEntry* FUN_1425a80c0(CountryEntry* dst, const CountryEntry* src);

template <typename T, size_t N>
struct FixedArray {
    size_t count;
    unsigned char storage[N * sizeof(T)];

    FixedArray() : count(0) {}
    ~FixedArray() { count = 0; }

    T* At(size_t idx) {
        return reinterpret_cast<T*>(storage) + idx;
    }

    void PushBack(T&& val) {
        size_t next = count + 1;
        if (next <= N) {
            new (At(next - 1)) T(std::move(val));
            ++count;
        }
    }

    T* FUN_1425ac860(size_t idx);
    void FUN_1425ac970(const T* entry);
};

struct CountrySorter {
    void FUN_1425a91c0(FixedArray<CountryEntry, 237>& arr);
};

struct CountryBuilder {
    FixedArray<CountryEntry, 237> FUN_1425a91f0() const;
};

FixedArray<CountryEntry, 237> CountryBuilder::FUN_1425a91f0() const {
    FixedArray<CountryEntry, 237> result;
    result.PushBack(CountryEntry("AF", 0));
    result.PushBack(CountryEntry("AX", 1));
    result.PushBack(CountryEntry("AL", 2));
    result.PushBack(CountryEntry("DZ", 3));
    result.PushBack(CountryEntry("AS", 4));
    result.PushBack(CountryEntry("AD", 5));
    result.PushBack(CountryEntry("AO", 6));
    result.PushBack(CountryEntry("AI", 7));
    result.PushBack(CountryEntry("AG", 8));
    result.PushBack(CountryEntry("AR", 9));
    result.PushBack(CountryEntry("AM", 10));
    result.PushBack(CountryEntry("AW", 11));
    result.PushBack(CountryEntry("AU", 12));
    result.PushBack(CountryEntry("AT", 13));
    result.PushBack(CountryEntry("AZ", 14));
    result.PushBack(CountryEntry("BS", 15));
    result.PushBack(CountryEntry("BH", 16));
    result.PushBack(CountryEntry("BD", 17));
    result.PushBack(CountryEntry("BB", 18));
    result.PushBack(CountryEntry("BY", 19));
    result.PushBack(CountryEntry("BE", 20));
    result.PushBack(CountryEntry("BZ", 21));
    result.PushBack(CountryEntry("BJ", 22));
    result.PushBack(CountryEntry("BM", 23));
    result.PushBack(CountryEntry("BT", 24));
    result.PushBack(CountryEntry("BO", 25));
    result.PushBack(CountryEntry("BQ", 26));
    result.PushBack(CountryEntry("BA", 27));
    result.PushBack(CountryEntry("BW", 28));
    result.PushBack(CountryEntry("BR", 29));
    result.PushBack(CountryEntry("IO", 30));
    result.PushBack(CountryEntry("VG", 31));
    result.PushBack(CountryEntry("BN", 32));
    result.PushBack(CountryEntry("BG", 33));
    result.PushBack(CountryEntry("BF", 34));
    result.PushBack(CountryEntry("BI", 35));
    result.PushBack(CountryEntry("KH", 36));
    result.PushBack(CountryEntry("CM", 37));
    result.PushBack(CountryEntry("CA", 38));
    result.PushBack(CountryEntry("CV", 39));
    result.PushBack(CountryEntry("KY", 40));
    result.PushBack(CountryEntry("CF", 41));
    result.PushBack(CountryEntry("TD", 42));
    result.PushBack(CountryEntry("CL", 43));
    result.PushBack(CountryEntry("CN", 44));
    result.PushBack(CountryEntry("CX", 45));
    result.PushBack(CountryEntry("CC", 46));
    result.PushBack(CountryEntry("CO", 47));
    result.PushBack(CountryEntry("KM", 48));
    result.PushBack(CountryEntry("CK", 49));
    result.PushBack(CountryEntry("CR", 50));
    result.PushBack(CountryEntry("CI", 51));
    result.PushBack(CountryEntry("HR", 52));
    result.PushBack(CountryEntry("CW", 53));
    result.PushBack(CountryEntry("CY", 54));
    result.PushBack(CountryEntry("CZ", 55));
    result.PushBack(CountryEntry("CD", 56));
    result.PushBack(CountryEntry("DK", 57));
    result.PushBack(CountryEntry("DJ", 58));
    result.PushBack(CountryEntry("DM", 59));
    result.PushBack(CountryEntry("DO", 60));
    result.PushBack(CountryEntry("TL", 61));
    result.PushBack(CountryEntry("EC", 62));
    result.PushBack(CountryEntry("EG", 63));
    result.PushBack(CountryEntry("SV", 64));
    result.PushBack(CountryEntry("GQ", 65));
    result.PushBack(CountryEntry("ER", 66));
    result.PushBack(CountryEntry("EE", 67));
    result.PushBack(CountryEntry("ET", 68));
    result.PushBack(CountryEntry("FK", 69));
    result.PushBack(CountryEntry("FO", 70));
    result.PushBack(CountryEntry("FJ", 71));
    result.PushBack(CountryEntry("FI", 72));
    result.PushBack(CountryEntry("FR", 73));
    result.PushBack(CountryEntry("PF", 74));
    result.PushBack(CountryEntry("TF", 75));
    result.PushBack(CountryEntry("GA", 76));
    result.PushBack(CountryEntry("GE", 77));
    result.PushBack(CountryEntry("DE", 78));
    result.PushBack(CountryEntry("GH", 79));
    {
        CountryEntry entry("GI", 80);
        size_t next = result.count + 1;
        if (next <= 237) {
            FUN_1425a80c0(result.FUN_1425ac860(next - 1), FUN_1425a8ec0(&entry));
            ++result.count;
        }
    }
    {
        CountryEntry tmp;
        result.FUN_1425ac970(tmp.FUN_1425a90d0("GR", 81));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("GL", 82));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("GD", 83));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("GP", 84));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("GU", 85));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("GT", 86));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("GG", 87));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("GN", 88));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("GW", 89));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("GY", 90));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("HT", 91));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("HM", 92));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("HN", 93));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("HK", 94));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("HU", 95));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("IS", 96));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("IN", 97));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("ID", 98));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("IQ", 99));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("IE", 100));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("IM", 101));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("IL", 102));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("IT", 103));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("JM", 104));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("JP", 105));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("JE", 106));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("JO", 107));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("KZ", 108));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("KE", 109));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("KI", 110));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("KW", 111));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("KG", 112));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("LA", 113));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("LV", 114));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("LB", 115));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("LS", 116));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("LR", 117));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("LY", 118));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("LI", 119));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("LT", 120));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("LU", 121));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("MO", 122));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("MK", 123));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("MG", 124));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("MW", 125));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("MY", 126));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("MV", 127));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("ML", 128));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("MT", 129));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("MH", 130));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("MQ", 131));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("MR", 132));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("MU", 133));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("YT", 134));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("MX", 135));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("FM", 136));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("MD", 137));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("MC", 138));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("MN", 139));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("ME", 140));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("MS", 141));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("MA", 142));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("MZ", 143));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("MM", 144));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("NA", 145));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("NR", 146));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("NP", 147));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("NL", 148));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("NC", 149));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("NZ", 150));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("NI", 151));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("NE", 152));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("NG", 153));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("NU", 154));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("NF", 155));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("MP", 156));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("NO", 157));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("OM", 158));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("PK", 159));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("PW", 160));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("PS", 161));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("PA", 162));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("PG", 163));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("PY", 164));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("PE", 165));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("PH", 166));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("PN", 167));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("PL", 168));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("PT", 169));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("PR", 170));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("QA", 171));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("CG", 172));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("GM", 173));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("RO", 174));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("RU", 175));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("RW", 176));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("BL", 177));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("SH", 178));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("KN", 179));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("LC", 180));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("PM", 181));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("VC", 182));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("MF", 183));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("WS", 184));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("SM", 185));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("ST", 186));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("SA", 187));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("SN", 188));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("RS", 189));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("SC", 190));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("SL", 191));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("SG", 192));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("SX", 193));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("SK", 194));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("SI", 195));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("SB", 196));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("SO", 197));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("ZA", 198));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("GS", 199));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("KR", 200));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("ES", 201));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("LK", 202));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("SR", 203));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("SJ", 204));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("SZ", 205));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("SE", 206));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("CH", 207));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("TW", 208));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("TJ", 209));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("TZ", 210));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("TH", 211));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("TG", 212));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("TK", 213));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("TO", 214));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("TT", 215));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("TN", 216));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("TR", 217));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("TM", 218));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("TC", 219));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("TV", 220));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("VI", 221));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("UG", 222));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("UA", 223));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("AE", 224));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("GB", 225));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("US", 226));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("UY", 227));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("UZ", 228));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("VU", 229));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("VA", 230));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("VE", 231));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("VN", 232));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("WF", 233));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("YE", 234));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("ZM", 235));
        result.FUN_1425ac970(tmp.FUN_1425a90d0("ZW", 236));
    }
    CountrySorter sorter;
    sorter.FUN_1425a91c0(result);
    return result;
}
}   // namespace f4m_1425a91f0
