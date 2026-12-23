// src/f4staging/f4blk_141b40000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <wchar.h>
#include "BSSpinLock.h"

// @f4 0x141b42010
namespace f4m_141b42010 {
struct Object_141b42010
{
    bool FUN_141b42010() const;

    void* value; // 0x00
};

// Compares the field with zero.
bool Object_141b42010::FUN_141b42010() const
{
    return value == NULL;
}
}   // namespace f4m_141b42010

// @f4 0x141b42020
namespace f4m_141b42020 {
struct ChainedEntry_141b45330;
char* ChainedEntry_GetData_141b45330(ChainedEntry_141b45330* entry);

struct StringEntry_141b42020 {
    uint8_t pad0[8];
    uint32_t flags;                     // 0x08
    uint32_t pad1;
    ChainedEntry_141b45330* chained;    // 0x10
    char data[1];                       // 0x18

    bool IsChained() const { return (flags >> 14) & 1; }

    const char* GetData()
    {
        if (IsChained())
            return ChainedEntry_GetData_141b45330(chained);
        return data;
    }
};

struct FixedString_141b42020 {
    StringEntry_141b42020* entry;

    const char* c_str() const { return entry ? entry->GetData() : 0; }

    bool FUN_141b42020(const char* other) const;
};

bool FixedString_141b42020::FUN_141b42020(const char* other) const
{
    bool result = false;
    if (!c_str())
        result = other == 0;
    else if (other)
        result = _stricmp(c_str(), other) == 0;
    return result;
}
}   // namespace f4m_141b42020

// @f4 0x141b42100
namespace f4m_141b42100 {
unsigned char FUN_141b42020();

bool FUN_141b42100()
{
    unsigned char result = FUN_141b42020();
    return result == 0;
}
}   // namespace f4m_141b42100

// @f4 0x141b42120
namespace f4m_141b42120 {
// src: reasoned name

void* FUN_141b42020(void*, void*);

void* FUN_141b42120(char* rcx, char* rdx)
{
    return FUN_141b42020(rdx, rcx);
}
}   // namespace f4m_141b42120

// @f4 0x141b42140
namespace f4m_141b42140 {
uint8_t FUN_141b42020(void*, void*);

bool FUN_141b42140(void* object, void* object2)
{
    return FUN_141b42020(object2, object) == 0;
}
}   // namespace f4m_141b42140

// @f4 0x141b42170
namespace f4m_141b42170 {
struct FUN_141b42170_Data
{
    bool IsIndirect() const { return indirect ? true : false; }
    uint64_t unk00;
    uint32_t unkLow : 14;
    uint32_t indirect : 1;
    uint32_t unkHigh : 17;
    uint32_t unk0c;
    union
    {
        uint32_t value;  // 0x10
        void*    source; // 0x10
    };
};

uint32_t FUN_141b452b0(void* source);

// Reasoned: the value, direct or through its source when flagged (bit 14 at 0x08); 0 without data.
struct FUN_141b42170_Ref
{
    uint32_t FUN_141b42170() const;
    FUN_141b42170_Data* data;
};

uint32_t FUN_141b42170_Ref::FUN_141b42170() const
{
    if (data)
    {
        if (data->IsIndirect())
            return FUN_141b452b0(data->source);
        return data->value;
    }
    return 0;
}
}   // namespace f4m_141b42170

// @f4 0x141b421a0
namespace f4m_141b421a0 {
struct RefCountedNode_141b421a0 {
    uint64_t unk00;            
    uint32_t refCount;         
    uint32_t unk0c;            
};

extern uint32_t DAT_145b67560;
extern RefCountedNode_141b421a0* DAT_145b67558;
extern uint8_t DAT_142e0f314;
extern uint8_t DAT_142bfdd20;

void FUN_141b443c0(RefCountedNode_141b421a0** slot, const void* source, int arg);
void FUN_142936bcc(void* object);

RefCountedNode_141b421a0** FUN_141b421a0(RefCountedNode_141b421a0** handle)
{
    uint32_t flags = DAT_145b67560;
    if (!(flags & 1))
    {
        flags |= 1;
        DAT_145b67558 = 0;
        DAT_145b67560 = flags;
        FUN_141b443c0(&DAT_145b67558, &DAT_142e0f314, 0);
        FUN_142936bcc(&DAT_142bfdd20);
    }

    RefCountedNode_141b421a0* ptr = DAT_145b67558;
    if (ptr != 0)
    {
        uint32_t observed = ptr->refCount;
        uint32_t expected;
        do
        {
            expected = observed;
            if ((observed & 0x3fff) >= 0x3fff)
                break;
            observed = _InterlockedCompareExchange((long*)&ptr->refCount, expected + 1, expected);
        } while (observed != expected);
    }

    *handle = ptr;
    return handle;
}
}   // namespace f4m_141b421a0

// @f4 0x141b42240
namespace f4m_141b42240 {
void FUN_141b443c0(void* object, void* source, uint8_t flag);

void* FUN_141b42240(void* object, void* source)
{
    *static_cast<void**>(object) = nullptr;
    if (source)
        FUN_141b443c0(object, source, 0);
    return object;
}
}   // namespace f4m_141b42240

// @f4 0x141b422c0
namespace f4m_141b422c0 {
struct ChainedEntry_141b45350;
char* ChainedEntry_GetData_141b45350(ChainedEntry_141b45350* chained) throw();

struct StringEntry_141b422c0
{
    char pad00[8];
    uint32_t flags;                     // 0x08
    char pad0c[4];
    ChainedEntry_141b45350* chained;    // 0x10
    char chars[1];                      // 0x18

    bool IsChained() const { return (flags >> 14) & 1; }
    const char* GetData() { return IsChained() ? ChainedEntry_GetData_141b45350(chained) : chars; }
};

// A BSFixedString held in a local; released by FUN_141b42fd0.
class BSFixedString_FUN_141b42fd0
{
public:
    ~BSFixedString_FUN_141b42fd0() throw();

    StringEntry_141b422c0* data;
};

class BSFixedString_141b422c0
{
public:
    StringEntry_141b422c0* data;
};

void FUN_141b443c0(BSFixedString_141b422c0* self, const char* string, bool collapse) throw();

BSFixedString_141b422c0* FUN_141b422c0(BSFixedString_141b422c0* self, const BSFixedString_141b422c0* source) throw()
{
    self->data = 0;
    const char* string = (const char*)source->data;
    if (string)
    {
        StringEntry_141b422c0* entry = (StringEntry_141b422c0*)string;
        if (entry->IsChained())
            string = ChainedEntry_GetData_141b45350(entry->chained);
        else
            string = entry->chars;
    }
    BSFixedString_FUN_141b42fd0 previous;
    previous.data = self->data;
    if (string)
        FUN_141b443c0(self, string, false);
    else
        self->data = 0;
    return self;
}
}   // namespace f4m_141b422c0

// @f4 0x141b42370
namespace f4m_141b42370 {
extern "C" void FUN_141b443c0(void* self, void* ptr, uint32_t flags);
extern "C" void FUN_141b42fd0(void* self);

struct Cls_141b42370 {
    void* ptr;
};

extern "C" Cls_141b42370* FUN_141b42370(Cls_141b42370* self, void* ptr)
{
    void* old = self->ptr;
    if (ptr != nullptr) {
        FUN_141b443c0(self, ptr, 0);
        FUN_141b42fd0(&old);
    } else {
        self->ptr = nullptr;
        FUN_141b42fd0(&old);
    }
    return self;
}
}   // namespace f4m_141b42370

// @f4 0x141b423d0
namespace f4m_141b423d0 {
struct RefCountedNode {
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

void FUN_141b42fd0(RefCountedNode** slot);

RefCountedNode** FUN_141b423d0(RefCountedNode** handle, RefCountedNode** source)
{
    RefCountedNode* incoming = *source;
    RefCountedNode* previous = *handle;

    if (incoming != previous)
    {
        RefCountedNode* oldValue = previous;
        if (incoming != 0)
        {
            uint32_t observed = incoming->refCount;
            uint32_t expected;
            do
            {
                expected = observed;
                if ((observed & 0x3fff) >= 0x3fff)
                    break;
                observed = _InterlockedCompareExchange((long*)&incoming->refCount, expected + 1, expected);
            } while (observed != expected);
        }
        *handle = incoming;
        FUN_141b42fd0(&oldValue);
    }

    return handle;
}
}   // namespace f4m_141b423d0

// @f4 0x141b42440
namespace f4m_141b42440 {
extern "C" const wchar_t* FUN_141b45350(void* entry);
extern "C" void FUN_141b443c0(void* self, const wchar_t* data, int flag);
extern "C" void FUN_141b42fd0(void** entry);

struct Entry { uint8_t pad[8]; uint32_t flags; uint8_t pad2[4]; void* field10; };
struct Rhs { Entry* entry; };
struct BSFixedStringW { Entry* entry; BSFixedStringW& operator=(const Rhs& rhs); };

// src: PC_PDB_2019 0x141b42440
BSFixedStringW& BSFixedStringW::operator=(const Rhs& rhs)
{
    Entry* e = rhs.entry;
    const wchar_t* s = e ? (((unsigned char)((uint32_t)e->flags >> 14) & 1)
        ? FUN_141b45350(e->field10)
        : (const wchar_t*)((uint8_t*)e + 0x18)) : 0;
    Entry* old = this->entry;
    if (s)
    {
        FUN_141b443c0(this, s, 0);
        FUN_141b42fd0((void**)&old);
    }
    else
    {
        this->entry = 0;
        FUN_141b42fd0((void**)&old);
    }
    return *this;
}
}   // namespace f4m_141b42440

// @f4 0x141b42520
namespace f4m_141b42520 {
struct StringPoolEntry;
const wchar_t* FUN_141b45350(const StringPoolEntry* entry);

struct StringPoolEntry
{
    StringPoolEntry* next;
    uint32_t flags;
    uint32_t length;
    StringPoolEntry* forwardingEntry;
    wchar_t text[1];

    bool IsForwarding() const
    {
        return (flags >> 14) & 1;
    }

    const wchar_t* GetWideText() const
    {
        return IsForwarding() ? FUN_141b45350(forwardingEntry) : text;
    }
};

struct FixedWideString
{
    StringPoolEntry* entry;

    const wchar_t* Get() const { return entry ? entry->GetWideText() : 0; }
};

__forceinline bool EqualsIgnoringCase(const wchar_t* other, const FixedWideString& left)
{
    if (left.Get())
    {
        if (other)
            return _wcsicmp(left.Get(), other) == 0;
        return false;
    }
    return other == 0;
}

bool FUN_141b42520(const FixedWideString& left, const wchar_t* other)
{
    return EqualsIgnoringCase(other, left);
}
}   // namespace f4m_141b42520

// @f4 0x141b42600
namespace f4m_141b42600 {
unsigned char FUN_141b42520();

bool FUN_141b42600()
{
    unsigned char result = FUN_141b42520();
    return result == 0;
}
}   // namespace f4m_141b42600

// @f4 0x141b42640
namespace f4m_141b42640 {
uint8_t FUN_141b42520(void*, void*);

bool FUN_141b42640(void* object, void* object2)
{
    return FUN_141b42520(object2, object) == 0;
}
}   // namespace f4m_141b42640

// @f4 0x141b426a0
namespace f4m_141b426a0 {
struct RefCountedGlobal_141b426a0 {
    uint64_t unk00;                      
    uint32_t refCount;                   
};

struct ResultSlot_141b426a0 {
    RefCountedGlobal_141b426a0* object;  
};

extern uint32_t DAT_1458d0688;
extern RefCountedGlobal_141b426a0* DAT_1458d0680;
extern char DAT_142c4bb83;
extern char DAT_142b543f0;

void FUN_141b43db0(RefCountedGlobal_141b426a0** target, const char* name, bool flag);
void FUN_142936bcc(void* object);

ResultSlot_141b426a0* FUN_141b426a0(ResultSlot_141b426a0* result)
{
    uint32_t flags = DAT_1458d0688;
    if ((flags & 1) == 0)
    {
        flags |= 1;
        DAT_1458d0680 = 0;
        DAT_1458d0688 = flags;
        FUN_141b43db0(&DAT_1458d0680, &DAT_142c4bb83, true);
        FUN_142936bcc(&DAT_142b543f0);
    }

    RefCountedGlobal_141b426a0* object = DAT_1458d0680;
    if (object != 0)
    {
        uint32_t observed = object->refCount;
        uint32_t expected;
        do
        {
            expected = observed;
            if ((expected & 0x3fff) >= 0x3fff)
                break;
            observed = (uint32_t)_InterlockedCompareExchange((long*)&object->refCount, (long)(expected + 1), (long)expected);
        } while (observed != expected);
    }

    result->object = object;
    return result;
}
}   // namespace f4m_141b426a0

// @f4 0x141b42740
namespace f4m_141b42740 {
struct Object
{
    void* unknown000;
};

void FUN_141b43db0(Object* object, void* source, bool flag);

Object* FUN_141b42740(Object* object, void* source)
{
    object->unknown000 = NULL;
    if (source != NULL)
        FUN_141b43db0(object, source, true);
    return object;
}
}   // namespace f4m_141b42740

// @f4 0x141b42770
namespace f4m_141b42770 {
namespace BSStringPool {
struct Entry {
    Entry* next;
    volatile long flags;

    void Acquire()
    {
        long current = flags;
        long expected;
        do {
            expected = current;
            if (static_cast<unsigned long>(current & 0x3fff) >= 0x3fff)
                break;
            current = _InterlockedCompareExchange(&flags, current + 1, expected);
        } while (current != expected);
    }
};
}

class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS& other);

private:
    BSStringPool::Entry* entry;
};

// src: PC_PDB_2019 0x141b42770
BSFixedStringCS::BSFixedStringCS(const BSFixedStringCS& other)
{
    BSStringPool::Entry* value = other.entry;
    if (value)
        value->Acquire();
    entry = value;
}
}   // namespace f4m_141b42770

// @f4 0x141b427c0
namespace f4m_141b427c0 {
extern "C" void* FUN_141b427c0(void* dest, void* src)
{
    *(uint64_t*)dest = *(uint64_t*)src;
    *(uint64_t*)src = 0;

    return dest;
}
}   // namespace f4m_141b427c0

// @f4 0x141b427e0
namespace f4m_141b427e0 {
void FUN_141b42fd0();

void FUN_141b427e0(void)
{
    FUN_141b42fd0();
    return;
}
}   // namespace f4m_141b427e0

// @f4 0x141b427f0
namespace f4m_141b427f0 {
// src: reasoned name — interns text and stores the resulting handle in *self.
void** FUN_141b43db0(void** self, const char* text, bool caseSensitive);
// src: reasoned name — releases the handle stored at *slot.
void FUN_141b42fd0(void** slot);

// src: reasoned name — BSFixedString::operator=(const char*): replaces a string
// handle with the interned form of text and releases the previous handle.
void** AssignStringHandle(void** self, const char* text)
{
    void* previous = *self;
    if (text)
        FUN_141b43db0(self, text, true);
    else
        *self = nullptr;
    FUN_141b42fd0(&previous);
    return self;
}
}   // namespace f4m_141b427f0

// @f4 0x141b42850
namespace f4m_141b42850 {
struct RefCountedNode_141b41ed0;

struct RefCountedNode_141b42850 {
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};
void FUN_141b42fd0(RefCountedNode_141b41ed0**);

RefCountedNode_141b42850** FUN_141b42850(RefCountedNode_141b42850** handle, RefCountedNode_141b42850** source)
{
    RefCountedNode_141b42850* incoming = *source;
    RefCountedNode_141b42850* previous = *handle;

    if (incoming != previous)
    {
        RefCountedNode_141b42850* oldValue = previous;
        if (incoming != 0)
        {
            uint32_t observed = incoming->refCount;
            uint32_t expected;
            do
            {
                expected = observed;
                if ((observed & 0x3fff) >= 0x3fff)
                    break;
                observed = _InterlockedCompareExchange((long*)&incoming->refCount, expected + 1, expected);
            } while (observed != expected);
        }
        *handle = incoming;
        FUN_141b42fd0((RefCountedNode_141b41ed0**)&oldValue);
    }

    return handle;
}
}   // namespace f4m_141b42850

// @f4 0x141b428c0
namespace f4m_141b428c0 {
extern "C" void FUN_141b42fd0(void* self);

extern "C" void* FUN_141b428c0(void* self, void** other)
{
    void* value = *other;
    if (value != *reinterpret_cast<void**>(self)) {
        FUN_141b42fd0(self);
        *reinterpret_cast<void**>(self) = *other;
        *other = nullptr;
    }
    return self;
}
}   // namespace f4m_141b428c0

// @f4 0x141b42900
namespace f4m_141b42900 {
// A block whose data is either held inline after its header or reached through another object
// (bit 14 of the flags word says which).
struct DataBlock_141b42900
{
	void*        m_header;    // 00
	unsigned int m_flags;     // 08
	unsigned int m_unk0C;     // 0C
	void*        m_external;  // 10
	char         m_inline;    // 18 (start of the inline data)

	bool IsExternal() const { return (m_flags >> 14) & 1; }
};

void* FUN_141b45330(void* a_external);

struct BlockHandle_141b42900
{
	DataBlock_141b42900* m_block;  // 00

	void* FUN_141b42900();
};

// Returns the block's data: the external object's data when the block is external, else the
// inline data after the header; none without a block.
void* BlockHandle_141b42900::FUN_141b42900()
{
	DataBlock_141b42900* block = m_block;
	if (block)
	{
		if (block->IsExternal())
			return FUN_141b45330(block->m_external);
		return &block->m_inline;
	}
	return 0;
}
}   // namespace f4m_141b42900

// @f4 0x141b42930
namespace f4m_141b42930 {
struct Object_141b42930
{
    bool FUN_141b42930() const;

    void* value; // 0x00
};

// Compares the field with zero.
bool Object_141b42930::FUN_141b42930() const
{
    return value == NULL;
}
}   // namespace f4m_141b42930

// @f4 0x141b42940
namespace f4m_141b42940 {
struct StringEntry
{
    StringEntry* next;
    uint32_t flags;
    StringEntry* target;
    char text[1];

    bool IsIndirect() const
    {
        return (flags & 0x4000) ? true : false;
    }
};

const char* FUN_141b45330(const StringEntry* entry);

struct FixedString
{
    const StringEntry* entry;

    const char* Data() const
    {
        return entry ? (entry->IsIndirect() ? FUN_141b45330(entry->target) : entry->text) : 0;
    }
};

__forceinline bool EqualText(const char* text, const FixedString* string)
{
    if (string->Data())
    {
        if (text)
            return _stricmp(string->Data(), text) == 0;
        return false;
    }
    return text == 0;
}

bool FUN_141b42940(const FixedString* string, const char* text)
{
    return EqualText(text, string);
}
}   // namespace f4m_141b42940

// @f4 0x141b42a20
namespace f4m_141b42a20 {
unsigned char FUN_141b42940();

bool FUN_141b42a20()
{
    unsigned char result = FUN_141b42940();
    return result == 0;
}
}   // namespace f4m_141b42a20

// @f4 0x141b42a40
namespace f4m_141b42a40 {
// src: reasoned name

void* FUN_141b42940(void*, void*);

void* FUN_141b42a40(char* rcx, char* rdx)
{
    return FUN_141b42940(rdx, rcx);
}
}   // namespace f4m_141b42a40

// @f4 0x141b42a60
namespace f4m_141b42a60 {
uint8_t FUN_141b42940(void*, void*);

bool FUN_141b42a60(void* object, void* object2)
{
    return FUN_141b42940(object2, object) == 0;
}
}   // namespace f4m_141b42a60

// @f4 0x141b42a90
namespace f4m_141b42a90 {
struct FUN_141b42a90_Data
{
    bool IsIndirect() const { return indirect ? true : false; }
    uint64_t unk00;
    uint32_t unkLow : 14;
    uint32_t indirect : 1;
    uint32_t unkHigh : 17;
    uint32_t unk0c;
    union
    {
        uint32_t value;  // 0x10
        void*    source; // 0x10
    };
};

uint32_t FUN_141b452b0(void* source);

// Reasoned: the value, direct or through its source when flagged (bit 14 at 0x08); 0 without data.
struct FUN_141b42a90_Ref
{
    uint32_t FUN_141b42a90() const;
    FUN_141b42a90_Data* data;
};

uint32_t FUN_141b42a90_Ref::FUN_141b42a90() const
{
    if (data)
    {
        if (data->IsIndirect())
            return FUN_141b452b0(data->source);
        return data->value;
    }
    return 0;
}
}   // namespace f4m_141b42a90

// @f4 0x141b42ac0
namespace f4m_141b42ac0 {
struct RefCountedNode_141b42ac0
{
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
};

extern uint32_t DAT_145b67570;
extern RefCountedNode_141b42ac0* DAT_145b67568;
extern uint8_t DAT_142e0f314;
extern uint8_t DAT_142bfdd30;

void FUN_141b443c0(void* destination, void* source, uint8_t flag);
void FUN_142936bcc(void* arg);

RefCountedNode_141b42ac0** FUN_141b42ac0(RefCountedNode_141b42ac0** out)
{
    uint32_t flags = DAT_145b67570;
    if (!(flags & 1))
    {
        flags |= 1;
        DAT_145b67568 = 0;
        DAT_145b67570 = flags;
        FUN_141b443c0(&DAT_145b67568, &DAT_142e0f314, 1);
        FUN_142936bcc(&DAT_142bfdd30);
    }

    RefCountedNode_141b42ac0* node = DAT_145b67568;
    if (node != 0)
    {
        uint32_t observed = node->refCount;
        uint32_t expected;
        do
        {
            expected = observed;
            if ((observed & 0x3fff) >= 0x3fff)
                break;
            observed = _InterlockedCompareExchange((long*)&node->refCount, expected + 1, expected);
        } while (observed != expected);
    }

    *out = node;
    return out;
}
}   // namespace f4m_141b42ac0

// @f4 0x141b42b60
namespace f4m_141b42b60 {
namespace BSStringPool {
struct Entry;
}

void FUN_141b443c0(BSStringPool::Entry*& result, const wchar_t* string, bool unk);

// A pooled string: the pool entry it holds.  src: Fallout 3 twin (BSFixedString), modding community (F4SE StringCache::Ref)
class BSFixedString {
public:
    BSFixedString(const wchar_t* string);

    BSStringPool::Entry* data;
};

// Looks the wide text up in the string pool (empty for a null pointer).  src: modding community (F4SE 0.6.23, Ref::ctor_w)
BSFixedString::BSFixedString(const wchar_t* string)
    : data(0)
{
    if (string) {
        FUN_141b443c0(data, string, true);
    }
}
}   // namespace f4m_141b42b60

// @f4 0x141b42b90
namespace f4m_141b42b90 {
struct BSStringPoolEntry {
    uint8_t pad00[8];
    volatile long refCount;
};

class BSFixedStringWCS
{
public:
    BSStringPoolEntry* pData;
    BSFixedStringWCS(const BSFixedStringWCS& aRhs);
};

// src: PC_PDB_2019 0x141b42b90
BSFixedStringWCS::BSFixedStringWCS(const BSFixedStringWCS& aRhs)
{
    BSStringPoolEntry* entry = aRhs.pData;
    if (entry)
    {
        long count = entry->refCount;
        long originalCount;
        do
        {
            originalCount = count;
            if (((uint32_t)originalCount & 0x3fff) >= 0x3fff)
                break;
            count = _InterlockedCompareExchange(&entry->refCount, originalCount + 1, originalCount);
        } while (count != originalCount);
    }
    pData = entry;
}
}   // namespace f4m_141b42b90

// @f4 0x141b42be0
namespace f4m_141b42be0 {
extern "C" void* FUN_141b42be0(void* dest, void* src)
{
    *(uint64_t*)dest = *(uint64_t*)src;
    *(uint64_t*)src = 0;

    return dest;
}
}   // namespace f4m_141b42be0

// @f4 0x141b42c00
namespace f4m_141b42c00 {
void FUN_141b42fd0();

void FUN_141b42c00(void)
{
    FUN_141b42fd0();
    return;
}
}   // namespace f4m_141b42c00

// @f4 0x141b42c10
namespace f4m_141b42c10 {
namespace BSStringPool {
struct Entry;
}

void FUN_141b443c0(BSStringPool::Entry*& result, const wchar_t* string, bool unk);
void FUN_141b42fd0(BSStringPool::Entry** entry);

// A pooled string: the pool entry it holds.  src: Fallout 3 twin (BSFixedString), modding community (F4SE StringCache::Ref)
class BSFixedString {
public:
    BSFixedString& operator=(const wchar_t* string);

    BSStringPool::Entry* data;
};

// Points the string at the pooled copy of the wide text (empty for a null pointer), then releases the old entry.  src: modding community (F4SE 0.6.23, SetWideString)
BSFixedString& BSFixedString::operator=(const wchar_t* string)
{
    BSStringPool::Entry* old = data;
    if (string) {
        FUN_141b443c0(data, string, true);
    } else {
        data = 0;
    }
    FUN_141b42fd0(&old);
    return *this;
}
}   // namespace f4m_141b42c10

// @f4 0x141b42c70
namespace f4m_141b42c70 {
struct RefCountedNode_141b41ed0;

struct RefCountedNode_141b42c70 {
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};
void FUN_141b42fd0(RefCountedNode_141b41ed0**);

RefCountedNode_141b42c70** FUN_141b42c70(RefCountedNode_141b42c70** handle, RefCountedNode_141b42c70** source)
{
    RefCountedNode_141b42c70* incoming = *source;
    RefCountedNode_141b42c70* previous = *handle;

    if (incoming != previous)
    {
        RefCountedNode_141b42c70* oldValue = previous;
        if (incoming != 0)
        {
            uint32_t observed = incoming->refCount;
            uint32_t expected;
            do
            {
                expected = observed;
                if ((observed & 0x3fff) >= 0x3fff)
                    break;
                observed = _InterlockedCompareExchange((long*)&incoming->refCount, expected + 1, expected);
            } while (observed != expected);
        }
        *handle = incoming;
        FUN_141b42fd0((RefCountedNode_141b41ed0**)&oldValue);
    }

    return handle;
}
}   // namespace f4m_141b42c70

// @f4 0x141b42ce0
namespace f4m_141b42ce0 {
extern "C" void FUN_141b42fd0(void* self);

extern "C" void* FUN_141b42ce0(void* self, void** other)
{
    void* value = *other;
    if (value != *reinterpret_cast<void**>(self)) {
        FUN_141b42fd0(self);
        *reinterpret_cast<void**>(self) = *other;
        *other = nullptr;
    }
    return self;
}
}   // namespace f4m_141b42ce0

// @f4 0x141b42d20
namespace f4m_141b42d20 {
struct FUN_141b42d20_Data
{
    bool IsIndirect() const { return indirect ? true : false; }
    uint64_t unk00;
    uint32_t unkLow : 14;
    uint32_t indirect : 1;
    uint32_t unkHigh : 17;
    uint32_t unk0c;
    void*    source; // 0x10
    uint8_t  value[8]; // 0x18
};

void* FUN_141b45350(void* source);

// Reasoned: the value storage, direct (0x18) or through its source when flagged (bit 14 at 0x08); none without data.
struct FUN_141b42d20_Ref
{
    void* FUN_141b42d20() const;
    FUN_141b42d20_Data* data;
};

void* FUN_141b42d20_Ref::FUN_141b42d20() const
{
    if (data)
    {
        if (data->IsIndirect())
            return FUN_141b45350(data->source);
        return data->value;
    }
    return NULL;
}
}   // namespace f4m_141b42d20

// @f4 0x141b42d50
namespace f4m_141b42d50 {
struct Object_141b42d50
{
    bool FUN_141b42d50() const;

    void* value; // 0x00
};

// Compares the field with zero.
bool Object_141b42d50::FUN_141b42d50() const
{
    return value == NULL;
}
}   // namespace f4m_141b42d50

// @f4 0x141b42d60
namespace f4m_141b42d60 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct StringPoolEntry;
const wchar_t* FUN_141b45350(const StringPoolEntry* entry);

struct StringPoolEntry
{
    StringPoolEntry* next;
    uint32_t flags;
    uint32_t length;
    StringPoolEntry* forwardingEntry;
    wchar_t text[1];

    bool IsForwarding() const
    {
        return (flags >> 14) & 1;
    }

    const wchar_t* GetWideText() const
    {
        return IsForwarding() ? FUN_141b45350(forwardingEntry) : text;
    }
};

struct FixedWideString
{
    StringPoolEntry* entry;

    const wchar_t* Get() const { return entry ? entry->GetWideText() : 0; }
};

__forceinline bool EqualsIgnoringCase(const wchar_t* other, const FixedWideString& left)
{
    if (left.Get())
    {
        if (other)
            return _wcsicmp(left.Get(), other) == 0;
        return false;
    }
    return other == 0;
}

// operator== in the 2019 PC symbols; placeholder name kept (unspellable name (lambda/anonymous/operator): operator==)
bool FUN_141b42d60(const FixedWideString& left, const wchar_t* other)
{
    return EqualsIgnoringCase(other, left);
}
}   // namespace f4m_141b42d60

// @f4 0x141b42e40
namespace f4m_141b42e40 {
unsigned char FUN_141b42d60();

bool FUN_141b42e40()
{
    unsigned char result = FUN_141b42d60();
    return result == 0;
}
}   // namespace f4m_141b42e40

// @f4 0x141b42e80
namespace f4m_141b42e80 {
uint8_t FUN_141b42d60(void*, void*);

bool FUN_141b42e80(void* object, void* object2)
{
    return FUN_141b42d60(object2, object) == 0;
}
}   // namespace f4m_141b42e80

// @f4 0x141b42eb0
namespace f4m_141b42eb0 {
struct Data_141b42eb0
{
    char pad00[8];
    uint32_t flags;         // 0x08
    uint32_t pad0c;
    union
    {
        void* ptr;
        uint32_t value;
    };                      // 0x10

    bool IsPtr() const { return (flags >> 14) & 1; }
};

uint32_t FUN_141b452b0(void* ptr);

struct Handle_141b42eb0
{
    Data_141b42eb0* data;   // 0x00

    uint32_t FUN_141b42eb0();
};

uint32_t Handle_141b42eb0::FUN_141b42eb0()
{
    Data_141b42eb0* d = data;
    if (d)
    {
        if (d->IsPtr())
            return FUN_141b452b0(d->ptr);
        return d->value;
    }
    return 0;
}
}   // namespace f4m_141b42eb0

// @f4 0x141b42ee0
namespace f4m_141b42ee0 {
// Does nothing (an empty override or callback).
void UnitTestBSFixedString()
{
}
}   // namespace f4m_141b42ee0

// @f4 0x141b42ef0
namespace f4m_141b42ef0 {
extern uint32_t DAT_145be7d90;
extern uint8_t DAT_145be7d80;
extern uint8_t DAT_145be7580[128 * 16];
extern uint8_t DAT_145b67580[0x80000];
extern void DAT_142bfdd40();
extern "C" void* memset(void*, int, size_t);
extern "C" int atexit(void (*)());

namespace A0xa4725341 {
class BucketTable
{
public:
    uint8_t buckets[0x80000];
};
}

namespace {
A0xa4725341::BucketTable& GetBucketTable()
{
    if (!(DAT_145be7d90 & 1))
    {
        DAT_145be7d90 |= 1;
        int count = 0x7f;
        uint32_t value = 0;
        uint32_t* lock = (uint32_t*)DAT_145be7580;
        do
        {
            --count;
            *lock = value;
            lock = (uint32_t*)((uint8_t*)lock + 0x10);
        } while (count >= 0);

        DAT_145be7d80 = 1;
        memset(DAT_145b67580, 0, 0x80000);
        atexit(DAT_142bfdd40);
    }
    return *(A0xa4725341::BucketTable*)DAT_145b67580;
}
}
}   // namespace f4m_141b42ef0

// @f4 0x141b42fd0
namespace f4m_141b42fd0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSStringPool {
    class Entry {
    public:
        enum {
            kRefCountMask = 0x3FFF,
            kShallow = 1 << 14
        };

        static void Release(Entry*& arpEntry);
        bool IsShallow() const { return (uiFlags >> 14) & 1; }

    private:
        static void Free(Entry* apEntry);

    public:
        Entry* pLeft;
        volatile unsigned int uiFlags;
        unsigned __int64 uiLengthOrPtr;
    };
};

struct BSSafeSleep {
    BSSafeSleep() : uiAttempts(0) {}
    void Wait() {
        if (uiAttempts < 10000) {
            ++uiAttempts;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    unsigned int uiAttempts;
};

struct BucketLock {
    void Lock() {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange(&lLock, (long)0x80000000, 0) != 0) {
            sleeper.Wait();
        }
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }

    volatile long lLock;
    char pad[12];
};

struct BucketTable {
    BSStringPool::Entry* pBuckets[0x10000];
    BucketLock Locks[0x80];
    bool bInitialized;
};

extern BucketTable& FUN_141b42ef0();

// src: PC_PDB_2019 0x141b42fd0
void BSStringPool::Entry::Release(Entry*& arpEntry) {
    if (arpEntry) {
        BucketTable& table = FUN_141b42ef0();
        if (table.bInitialized) {
            bool bFreed = false;
            unsigned int uiFlags = arpEntry->uiFlags;
            bool bDone;
            do {
                unsigned int uiExpected = uiFlags;
                if ((uiExpected & kRefCountMask) == 1) {
                    unsigned __int64 uiIndex = (unsigned short)(uiFlags >> 16);
                    BSAutoLock<BucketLock> lock(table.Locks[uiIndex & 0x7F]);
                    uiExpected = arpEntry->uiFlags;
                    if ((uiExpected & kRefCountMask) == 1) {
                        Entry** ppEntry = &table.pBuckets[uiIndex];
                        while (!bFreed && *ppEntry) {
                            if (*ppEntry == arpEntry) {
                                *ppEntry = (*ppEntry)->pLeft;
                                bFreed = true;
                            } else {
                                ppEntry = &(*ppEntry)->pLeft;
                            }
                        }
                        bDone = true;
                    } else {
                        uiFlags = _InterlockedCompareExchange((long*)&arpEntry->uiFlags, uiExpected - 1, uiExpected);
                        bDone = uiFlags == uiExpected;
                    }
                } else {
                    if ((uiExpected & kRefCountMask) >= kRefCountMask) {
                        break;
                    }
                    uiFlags = _InterlockedCompareExchange((long*)&arpEntry->uiFlags, uiExpected - 1, uiExpected);
                    bDone = uiFlags == uiExpected;
                }
            } while (!bDone);

            if (bFreed) {
                if (arpEntry->IsShallow()) {
                    Entry* premoteEntry = (Entry*)arpEntry->uiLengthOrPtr;
                    Release(premoteEntry);
                }
                Free(arpEntry);
            }
        }
    }
    arpEntry = 0;
}
}   // namespace f4m_141b42fd0
