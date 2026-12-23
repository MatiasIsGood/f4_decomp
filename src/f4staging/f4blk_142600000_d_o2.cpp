// src/f4staging/f4blk_142600000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <algorithm>

// @f4 0x14260d1c0
namespace f4m_14260d1c0 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
size_t FUN_14259b760(const char* str);
void FUN_14260d230(void* self, const char* src, size_t count);
}

void FUN_14260d1c0(void* self, const char* src) {
    if (!src) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = FUN_14259b760(src);
    FUN_14260d230(self, src, len);
}
}   // namespace f4m_14260d1c0

// @f4 0x14260d230
namespace f4m_14260d230 {
// Logging switches and the category tag the string code reports under.
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern const uint8_t DAT_1430383c0;
extern const char DAT_14303b180[];

void FUN_142577820(int level, const void* category, const char* message, ...);

// A wide string with room for 4048 characters in place; longer contents move to a heap block.
struct FixedString4048
{
    wchar_t* heapBegin;
    wchar_t* unk08;
    wchar_t* heapEnd;
    size_t length;
    wchar_t buffer[0xfd0];

    // Whether messages of this level are written.
    static bool ShouldLog(int level)
    {
        return DAT_1465a22c8 != 0 && DAT_1438b09d4 <= level && DAT_1438b09d8 >= 0;
    }

    size_t HeapCapacity() const
    {
        return heapEnd - heapBegin;
    }

    size_t MaxLength() const
    {
        size_t capacity = HeapCapacity();
        return capacity ? capacity - 1 : 0xfd0 - 1;
    }
};

// The heap-growth routine is shared by every string size; it is declared on the FixedString48 layout, whose header
// fields this string shares.
struct FixedString48;
void FUN_142610b40(FixedString48* string, size_t capacity);

// Appends count characters from source.
void FUN_14260d230(FixedString4048* string, const wchar_t* source, size_t count)
{
    if (source)
    {
        if (count)
        {
            size_t newLength = string->length + count;
            bool onHeap = string->HeapCapacity() != 0;
            if (!onHeap && newLength <= string->MaxLength())
            {
                if (string->MaxLength() < newLength && FixedString4048::ShouldLog(4))
                    FUN_142577820(4, &DAT_1430383c0, "Source is bigger than available space on buffer");
                size_t available = string->MaxLength() - string->length;
                size_t copied = std::min(available, count);
                memcpy(string->buffer + string->length, source, copied * sizeof(wchar_t));
                string->length += copied;
                string->buffer[string->length] = 0;
            }
            else
            {
                FUN_142610b40(reinterpret_cast<FixedString48*>(string), newLength + 1);
                if (!onHeap)
                {
                    if (FixedString4048::ShouldLog(4))
                        FUN_142577820(4, &DAT_1430383c0, DAT_14303b180);
                    memcpy(string->heapBegin, string->buffer, (string->length + 1) * sizeof(wchar_t));
                    string->buffer[0] = 0;
                }
                memcpy(string->heapBegin + string->length, source, count * sizeof(wchar_t));
                string->heapBegin[newLength] = 0;
                string->length = newLength;
            }
        }
    }
    else if (count && FixedString4048::ShouldLog(4))
    {
        return FUN_142577820(4, &DAT_1430383c0, "Appending FixedString with nullptr");
    }
}
}   // namespace f4m_14260d230

// @f4 0x14260d440
namespace f4m_14260d440 {
struct Input
{
    uint32_t field_0;
    uint32_t field_4;
};

struct Target
{
    uint8_t field_0[0x18];
    void* field_18;
};

struct Owner
{
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4(void* output, void* value);
    uint8_t field_8[0x22640];
    Target* target;
};

void FUN_14260f250(Owner* owner, Input* input, Input* again, void* extra, int flags);
uint32_t FUN_142682670(Input* input);
void* FUN_142679c70(uint32_t first, uint32_t second);
char FUN_142682e30(Input* input);
void FUN_1425fbba0(void* output, Target** target);

// Reads an input record, derives a value from it, then hands it to a virtual call or stores it in the target.
void* FUN_14260d440(Owner* owner, void* output, Input* input, void* extra)
{
    FUN_14260f250(owner, input, input, extra, 0);
    uint32_t first = input->field_4;
    uint32_t second = FUN_142682670(input);
    void* value = FUN_142679c70(first, second);
    if (FUN_142682e30(input))
    {
        owner->slot_4(output, value);
    }
    else
    {
        owner->target->field_18 = value;
        FUN_1425fbba0(output, &owner->target);
    }
    return output;
}
}   // namespace f4m_14260d440

// @f4 0x14260d4e0
namespace f4m_14260d4e0 {
struct Input
{
    uint32_t field_0;
    uint32_t field_4;
};

struct Target
{
    uint8_t field_0[0x18];
    void* field_18;
};

struct Owner
{
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4(void* output, void* value);
    uint8_t field_8[0x22640];
    Target* target;
};

void FUN_14260f250(Owner* owner, Input* input, Input* again, void* extra, int flags);
uint32_t FUN_142682670(Input* input);
void* FUN_142679c70(uint32_t first, uint32_t second);
char FUN_142682e30(Input* input);
void FUN_1425fbba0(void* output, Target** target);

// Reads an input record, derives a value from it, then hands it to a virtual call or stores it in the target.
void* FUN_14260d4e0(Owner* owner, void* output, Input* input, void* extra)
{
    FUN_14260f250(owner, input, input, extra, 0);
    uint32_t first = input->field_4;
    uint32_t second = FUN_142682670(input);
    void* value = FUN_142679c70(first, second);
    if (FUN_142682e30(input))
    {
        owner->slot_4(output, value);
    }
    else
    {
        owner->target->field_18 = value;
        FUN_1425fbba0(output, &owner->target);
    }
    return output;
}
}   // namespace f4m_14260d4e0

// @f4 0x14260d680
namespace f4m_14260d680 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_142684270(Url* url, const char* text);
void FUN_1426848d0(Url* url, const char* key, const char* value);

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text) { FUN_142684270(this, text); }
    ~FUN_14260c320();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
namespace EventLog
{
class CollectErrorRequest
{
public:
    static Url BuildUrl(const char* signatureHash);
};
}
}

// src: PDB 1.10.155 0x14260d680
Url bnet::EventLog::CollectErrorRequest::BuildUrl(const char* signatureHash)
{
    Url url("/log/collect_errordata");
    FUN_1426848d0(&url, "signature_hash", signatureHash);
    return url;
}
}   // namespace f4m_14260d680

// @f4 0x14260d6e0
namespace f4m_14260d6e0 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_142684270(Url* url, const char* text);
void FUN_1426848d0(Url* url, const char* key, const char* value);

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text) { FUN_142684270(this, text); }
    ~FUN_14260c320();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
namespace EventLog
{
class CollectLogRequest
{
public:
    static Url BuildUrl(const char* signatureHash);
};
}
}

// src: PDB 1.10.155 0x14260d6e0
Url bnet::EventLog::CollectLogRequest::BuildUrl(const char* signatureHash)
{
    Url url("/log/v3/collect_logdata");
    FUN_1426848d0(&url, "signature_hash", signatureHash);
    return url;
}
}   // namespace f4m_14260d6e0

// @f4 0x14260d740
namespace f4m_14260d740 {
// Does nothing (an empty override or callback).
void FUN_14260d740()
{
}
}   // namespace f4m_14260d740

// @f4 0x14260d750
namespace f4m_14260d750 {
// Does nothing (an empty override or callback).
void FUN_14260d750()
{
}
}   // namespace f4m_14260d750

// @f4 0x14260d760
namespace f4m_14260d760 {
// Does nothing (an empty override or callback).
void FUN_14260d760()
{
}
}   // namespace f4m_14260d760

// @f4 0x14260d770
namespace f4m_14260d770 {
// Does nothing (an empty override or callback).
void FUN_14260d770()
{
}
}   // namespace f4m_14260d770

// @f4 0x14260d780
namespace f4m_14260d780 {
// Does nothing (an empty override or callback).
void FUN_14260d780()
{
}
}   // namespace f4m_14260d780

// @f4 0x14260d790
namespace f4m_14260d790 {
extern void (*DAT_1465a34c0)(void* object);

struct ResourcePair_14260d790 {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[0x68];
    void* unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint8_t unk98[0x1FA8];
};

struct ResourceTable_14260d790 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t count;
    ResourcePair_14260d790 entries[1];
};

void FUN_14260d790(ResourceTable_14260d790* table)
{
    for (uint64_t i = 0; i < table->count; ++i) {
        ResourcePair_14260d790* entry = &table->entries[i];
        if (entry->unk80 != 0) {
            DAT_1465a34c0(entry->unk80);
            entry->unk80 = 0;
            entry->unk88 = 0;
            entry->unk90 = 0;
        }
        if (entry->unk00 != 0) {
            DAT_1465a34c0(entry->unk00);
            entry->unk00 = 0;
            entry->unk08 = 0;
            entry->unk10 = 0;
        }
    }
}
}   // namespace f4m_14260d790

// @f4 0x14260d820
namespace f4m_14260d820 {
class CallbackWrapper_14260d820;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_14260d820Ptr
{
public:
    ~CallbackWrapper_14260d820Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_14260d820* m_ptr;
    void (*m_deleter)(CallbackWrapper_14260d820*);
};

CallbackWrapper_14260d820Ptr FUN_142608230(const CallbackWrapper_14260d820& source);
FUN_142590ef0 FUN_142609260(CallbackWrapper_14260d820Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x14260d820.
class CallbackWrapper_14260d820
{
public:
    virtual FUN_142590ef0 Clone() const;
};

// src: PDB 1.10.155 0x14260d820
FUN_142590ef0 CallbackWrapper_14260d820::Clone() const
{
    return FUN_142609260(FUN_142608230(*this));
}
}   // namespace f4m_14260d820

// @f4 0x14260d880
namespace f4m_14260d880 {
class CallbackWrapper_14260d880;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_14260d880Ptr
{
public:
    ~CallbackWrapper_14260d880Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_14260d880* m_ptr;
    void (*m_deleter)(CallbackWrapper_14260d880*);
};

CallbackWrapper_14260d880Ptr FUN_1426083a0(const CallbackWrapper_14260d880& source);
FUN_142590ef0 FUN_1426092c0(CallbackWrapper_14260d880Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x14260d880.
class CallbackWrapper_14260d880
{
public:
    virtual FUN_142590ef0 Clone() const;
};

// src: PDB 1.10.155 0x14260d880
FUN_142590ef0 CallbackWrapper_14260d880::Clone() const
{
    return FUN_1426092c0(FUN_1426083a0(*this));
}
}   // namespace f4m_14260d880

// @f4 0x14260d8e0
namespace f4m_14260d8e0 {
class CallbackWrapper_14260d8e0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_14260d8e0Ptr
{
public:
    ~CallbackWrapper_14260d8e0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_14260d8e0* m_ptr;
    void (*m_deleter)(CallbackWrapper_14260d8e0*);
};

CallbackWrapper_14260d8e0Ptr FUN_142608510(const CallbackWrapper_14260d8e0& source);
FUN_142590ef0 FUN_142609320(CallbackWrapper_14260d8e0Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x14260d8e0.
class CallbackWrapper_14260d8e0
{
public:
    virtual FUN_142590ef0 Clone() const;
};

// src: PDB 1.10.155 0x14260d8e0
FUN_142590ef0 CallbackWrapper_14260d8e0::Clone() const
{
    return FUN_142609320(FUN_142608510(*this));
}
}   // namespace f4m_14260d8e0
