// src/f4staging/f4blk_142670000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include <vector>
#include <cstddef>

// @f4 0x1426750a0
namespace f4m_1426750a0 {
void FUN_142676720(void* self, const char* format, __int64 value);

// Owns the text; its constructor leaves an empty string behind.
struct Buffer_1426750a0
{
    struct Range
    {
        void* first;
        void* last;
        void* end;
        Range() : first(0), last(0), end(0) {}
        void clear() { last = first; }
    };
    Range range;
    void* extra;
    char flags;

    Buffer_1426750a0() : extra(0), flags(0) { range.clear(); }
    ~Buffer_1426750a0();
};

struct Obj_1426750a0 : Buffer_1426750a0
{
    Obj_1426750a0(__int64 value);
};

Obj_1426750a0::Obj_1426750a0(__int64 value)
{
    FUN_142676720(this, "%I64i", value);
}
}   // namespace f4m_1426750a0

// @f4 0x1426750f0
namespace f4m_1426750f0 {
extern void (*DAT_1465a34c0)(void*);

struct Storage_1426750f0
{
    Storage_1426750f0() { memset(this, 0, offsetof(Storage_1426750f0, owned) + sizeof(owned)); current = begin; }
    ~Storage_1426750f0()
    {
        if (begin)
            DAT_1465a34c0(begin);
    }

    char* begin;        // 0x00
    char* current;      // 0x08
    char* limit;        // 0x10
    char* end;          // 0x18
    bool owned;         // 0x20
};

class Buffer_FUN_1426750f0
{
public:
    Buffer_FUN_1426750f0(unsigned long long value);
    void FUN_142676720(const char* format, unsigned long long value);

    Storage_1426750f0 storage;
};

Buffer_FUN_1426750f0::Buffer_FUN_1426750f0(unsigned long long value)
{
    FUN_142676720("%I64u", value);
}
}   // namespace f4m_1426750f0

// @f4 0x142675140
namespace f4m_142675140 {
struct Object
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    unsigned char m20;
};

extern "C" size_t FUN_14259b740(const char*);
extern "C" void FUN_1426074b0(void*, const char*, void*);

void* FUN_142675140(Object* apArg1, bool b)
{
    apArg1->m0 = 0;
    (&apArg1->m8)[0] = 0;
    (&apArg1->m10)[0] = 0;
    (&apArg1->m18)[0] = 0;
    (&apArg1->m20)[0] = 0;
    (&apArg1->m8)[0] = apArg1->m0;
    try
    {
        if (b)
        {
            size_t result = FUN_14259b740("true");
            FUN_1426074b0(apArg1, "true", (void*)result);
        }
        else
        {
            size_t result = FUN_14259b740("false");
            FUN_1426074b0(apArg1, "false", (void*)result);
        }
    }
    catch (...)
    {
        apArg1->m20 = 0;
        throw;
    }
    return apArg1;
}
}   // namespace f4m_142675140

// @f4 0x1426751c0
namespace f4m_1426751c0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1426751c0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426751c0

// @f4 0x1426751f0
namespace f4m_1426751f0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1426751f0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426751f0

// @f4 0x142675220
namespace f4m_142675220 {
struct BnetBuffer_142675220;
void FUN_142607250(BnetBuffer_142675220* self);
struct BnetBuffer_142675220 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer_142675220& Reset();
};
BnetBuffer_142675220& BnetBuffer_142675220::Reset() { Clear(); FUN_142607250(this); return *this; }
}   // namespace f4m_142675220

// @f4 0x142675250
namespace f4m_142675250 {
struct BnetBuffer_142675250;
void FUN_142675510(BnetBuffer_142675250* self);
struct BnetBuffer_142675250 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer_142675250& Reset();
};
BnetBuffer_142675250& BnetBuffer_142675250::Reset() { Clear(); FUN_142675510(this); return *this; }
}   // namespace f4m_142675250

// @f4 0x142675280
namespace f4m_142675280 {
struct BnetBuffer_142675280;
void FUN_142607250(BnetBuffer_142675280* self);
struct BnetBuffer_142675280 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer_142675280& Reset();
};
BnetBuffer_142675280& BnetBuffer_142675280::Reset() { Clear(); FUN_142607250(this); return *this; }
}   // namespace f4m_142675280

// @f4 0x1426752b0
namespace f4m_1426752b0 {
struct BnetBuffer_1426752b0;
void FUN_142675510(BnetBuffer_1426752b0* self);
struct BnetBuffer_1426752b0 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer_1426752b0& Reset();
};
BnetBuffer_1426752b0& BnetBuffer_1426752b0::Reset() { Clear(); FUN_142675510(this); return *this; }
}   // namespace f4m_1426752b0

// @f4 0x1426752e0
namespace f4m_1426752e0 {
void FUN_142675510(void* apThis);

void* FUN_1426752e0(void* apThis)
{
	FUN_142675510(apThis);
	return apThis;
}
}   // namespace f4m_1426752e0

// @f4 0x142675300
namespace f4m_142675300 {
extern const char DAT_142db94f8[];
extern const char DAT_1430604c8[];

void* FUN_14259b740(const char*);
void FUN_142607250(void*, void*);
void FUN_1426072c0(void*, const char*, void*);

void FUN_142675300(void* object, void* object2)
{
    FUN_1426072c0(object, DAT_142db94f8, FUN_14259b740(DAT_142db94f8));
    FUN_142607250(object, object2);
    FUN_1426072c0(object, DAT_1430604c8, FUN_14259b740(DAT_1430604c8));
}
}   // namespace f4m_142675300

// @f4 0x142675370
namespace f4m_142675370 {
extern const char DAT_142db94f8[];
extern const char DAT_1430604c8[];

void* FUN_14259b740(const char*);
void FUN_142607250(void*, void*);
void FUN_1426072c0(void*, const char*, void*);
void FUN_142675480(void*);

void FUN_142675370(void* object, void* object2, void* object3)
{
    FUN_142675480(object);
    FUN_1426072c0(object, DAT_142db94f8, FUN_14259b740(DAT_142db94f8));
    FUN_142607250(object, object2);
    FUN_1426072c0(object, DAT_1430604c8, FUN_14259b740(DAT_1430604c8));
    FUN_142607250(object, object3);
}
}   // namespace f4m_142675370

// @f4 0x1426753f0
namespace f4m_1426753f0 {
extern const char DAT_142db94f8[];
extern const char DAT_1430604c8[];

void FUN_142675480(void* jsonBuilder);
size_t FUN_14259b740(const char* str);
void FUN_1426072c0(void* jsonBuilder, const char* str, size_t len);
void FUN_142607250(void* jsonBuilder, const char* str);

struct StringView
{
    const char* m_data;
    char pad[8];
    const char* m_end;
    char pad2[8];
    char m_smallString[0x20];
};

void FUN_1426753f0(void* jsonBuilder, const char* value, StringView* strView)
{
    FUN_142675480(jsonBuilder);
    size_t len1 = FUN_14259b740(DAT_142db94f8);
    FUN_1426072c0(jsonBuilder, DAT_142db94f8, len1);
    FUN_142607250(jsonBuilder, value);
    size_t len2 = FUN_14259b740(DAT_1430604c8);
    FUN_1426072c0(jsonBuilder, DAT_1430604c8, len2);
    const char* data = strView->m_data;
    if (strView->m_end == strView->m_data)
    {
        data = strView->m_smallString;
    }
    FUN_142607250(jsonBuilder, data);
}
}   // namespace f4m_1426753f0

// @f4 0x142675480
namespace f4m_142675480 {
extern const char DAT_142ca0300[];
size_t FUN_14259b740(const char*);
void FUN_1426072c0(void*,const char*,size_t);
namespace bnet { namespace _impl {
struct JsonContainerState {
    unsigned int kind;
    bool hasValue;
};
struct JsonContainerStack {
    JsonContainerState* data;
    JsonContainerState* inlineMarker;
    size_t capacity;
    size_t count;
    JsonContainerState inlineBuffer[16];
    JsonContainerState& Back() {
        if(data!=inlineMarker) return data[count-1];
        return inlineBuffer[count-1];
    }
};
class JsonBuilder {
public:
    unsigned char textStorage[4128];
    JsonContainerStack containers;
    void AddSeparator();
};
// src: PDB 1.10.155, Library linked identity 0x142675480
void JsonBuilder::AddSeparator() {
    if(containers.Back().hasValue) {
        size_t length=FUN_14259b740(DAT_142ca0300);
        FUN_1426072c0(this,DAT_142ca0300,length);
    }
    containers.Back().hasValue=true;
}
} }
}   // namespace f4m_142675480

// @f4 0x142675510
namespace f4m_142675510 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
size_t FUN_14259b740(const char* str);
void FUN_1426074b0(void* self, const char* src, size_t count);
}

void FUN_142675510(void* self, const char* src) {
    if (!src) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = FUN_14259b740(src);
    FUN_1426074b0(self, src, len);
}
}   // namespace f4m_142675510

// @f4 0x142675580
namespace f4m_142675580 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 3999;
    }

    void FUN_142675580(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[4000];
};

void FixedString::FUN_142675580(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_142675580

// @f4 0x142675770
namespace f4m_142675770 {
// One open JSON scope: its kind and whether it already holds a value.
struct JsonFrame
{
    int kind;
    bool hasItems;
};

// The heap part of the frame stack (a vector: first, last, end of storage).
struct JsonFrameVector
{
    bool Inside(const JsonFrame* apFrame) const { return apFrame < end && begin <= apFrame; }
    uint64_t Size() const { return end - begin; }

    void FUN_142676530(uint64_t aCount);   // reserve (no map name)

    void FUN_142676870(const JsonFrame& arFrame);   // adds a frame after a reserve (no map name)

    void push_back(const JsonFrame& arFrame)
    {
        if (Inside(&arFrame))
        {
            uint64_t index = &arFrame - begin;
            if (end == heapEnd)
                FUN_142676530(1);
            ::new (end) JsonFrame(begin[index]);
            ++end;
        }
        else
        {
            if (end == heapEnd)
                FUN_142676530(1);
            ::new (end) JsonFrame(arFrame);
            ++end;
        }
    }

    JsonFrame* begin;
    JsonFrame* end;
    JsonFrame* heapEnd;
};

// Small vector of frames with six inline slots.
struct _142675b10_Holder
{
    void ReserveAndCopy(uint64_t n);

    void PushBack(const JsonFrame& arFrame)
    {
        if (frames.begin != frames.end)
        {
            frames.push_back(arFrame);
            count = frames.Size();
        }
        else
        {
            const uint64_t newCount = count + 1;
            if (newCount > 6)
            {
                ReserveAndCopy(newCount);
                frames.FUN_142676870(arFrame);
                count = frames.Size();
            }
            else
            {
                JsonFrame* pSlot = &inlineItems[newCount - 1];
                ::new (pSlot) JsonFrame(arFrame);
                ++count;
            }
        }
    }

    JsonFrameVector frames;
    uint64_t count;
    JsonFrame inlineItems[6];
};

namespace bnet {
namespace _impl {
struct JsonBuilder {
    char buffer[0x1020];
    _142675b10_Holder frames;

    void AddSeparator();
};
}
}

uint64_t FUN_14259b740(const void* s);
void* FUN_1426072c0(bnet::_impl::JsonBuilder* b, const void* s, uint64_t len);
void FUN_142607250(bnet::_impl::JsonBuilder* b, const void* key);
extern char DAT_142db94f8[];
extern char DAT_1430604c8[];
extern char DAT_142db9598[];

// Opens a JSON object scope and writes its first members (no map name; the builder and frame-stack names are the
// map names of the callees it calls).
void* FUN_142675770(bnet::_impl::JsonBuilder* self, const void* key)
{
    self->AddSeparator();
    {
        JsonFrame frame;
        frame.kind = 1;
        frame.hasItems = false;
        self->frames.PushBack(frame);
    }
    FUN_1426072c0(self, DAT_142db94f8, FUN_14259b740(DAT_142db94f8));
    FUN_142607250(self, key);
    FUN_1426072c0(self, DAT_1430604c8, FUN_14259b740(DAT_1430604c8));
    return FUN_1426072c0(self, DAT_142db9598, FUN_14259b740(DAT_142db9598));
}
}   // namespace f4m_142675770

// @f4 0x142675900
namespace f4m_142675900 {
struct SmallVecItem
{
    int iValue;
    bool bFlag;
};

struct SmallVecHolder
{
    SmallVecItem* pBegin;
    SmallVecItem* pEnd;
    SmallVecItem* pCapEnd;
    union
    {
        uint64_t uiCount;
        SmallVecItem aInline[7];
    };

    void PushBackVec(const SmallVecItem& arVal);
};

struct SmallVecOwner
{
    uint8_t aPrefix[0x1020];
    SmallVecHolder kItems;
};

struct SignalData
{
    uint8_t ucState;
};

extern SignalData DAT_142db9598;

extern "C" {
void FUN_142675b10(SmallVecHolder* apHolder, uint64_t auiNewSize);
void FUN_142676530(SmallVecHolder* apHolder, uint64_t auiExtra);
void FUN_142676870(SmallVecHolder* apHolder, const SmallVecItem& arVal);
uint64_t FUN_14259b740(SignalData* apSignal);
void FUN_1426072c0(SmallVecOwner* apOwner, SignalData* apSignal, uint64_t auiVal);
}

inline void SmallVecHolder::PushBackVec(const SmallVecItem& arVal)
{
    if (&arVal < pEnd && pBegin <= &arVal) {
        int64_t iIdx = &arVal - pBegin;
        if (pEnd == pCapEnd)
            FUN_142676530(this, 1);
        ::new (static_cast<void*>(pEnd)) SmallVecItem(pBegin[iIdx]);
        ++pEnd;
    } else {
        if (pEnd == pCapEnd)
            FUN_142676530(this, 1);
        ::new (static_cast<void*>(pEnd)) SmallVecItem(arVal);
        ++pEnd;
    }
}

void FUN_142675900(SmallVecOwner* apOwner)
{
    {
        SmallVecHolder* pHolder = &apOwner->kItems;
        SmallVecItem kItem;
        kItem.iValue = 1;
        kItem.bFlag = false;

        if (pHolder->pBegin != pHolder->pEnd) {
            pHolder->PushBackVec(kItem);
            pHolder->uiCount = static_cast<uint64_t>(pHolder->pEnd - pHolder->pBegin);
        } else {
            uint64_t uiNewCount = pHolder->uiCount + 1;
            if (uiNewCount > 6) {
                FUN_142675b10(pHolder, uiNewCount);
                FUN_142676870(pHolder, kItem);
                pHolder->uiCount = static_cast<uint64_t>(pHolder->pEnd - pHolder->pBegin);
            } else {
                ::new (static_cast<void*>(&pHolder->aInline[uiNewCount])) SmallVecItem(kItem);
                ++pHolder->uiCount;
            }
        }
    }

    uint64_t uiCtx = FUN_14259b740(&DAT_142db9598);
    FUN_1426072c0(apOwner, &DAT_142db9598, uiCtx);
}
}   // namespace f4m_142675900

// @f4 0x142675a40
namespace f4m_142675a40 {
extern "C" void* DAT_1430604c4;
extern "C" void* FUN_14259b740(void* str);
extern "C" void FUN_1426072c0(void* self, void* str, void* arg);

struct Cls_142675a40 {
    uint8_t unk00[0x1020];
    void* p1020;
    void* p1028;
    uint8_t unk1030[0x8];
    uint64_t count1038;
};

extern "C" void FUN_142675a40(Cls_142675a40* self)
{
    void* s = FUN_14259b740(&DAT_1430604c4);
    FUN_1426072c0(self, &DAT_1430604c4, s);
    if (self->count1038 != 0) {
        void* p = self->p1028;
        if (self->p1020 != p) {
            p = reinterpret_cast<uint8_t*>(p) - 8;
            self->p1028 = p;
        }
        self->count1038 = self->count1038 - 1;
    }
}
}   // namespace f4m_142675a40

// @f4 0x142675b10
namespace f4m_142675b10 {
struct _142675b10_Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall FUN_142676490(_142675b10_Holder* self, size_t n);
extern "C" void __fastcall FUN_142676530(_142675b10_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _142675b10_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142676490(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                FUN_142676530(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                FUN_142676530(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace f4m_142675b10

// @f4 0x142675c00
namespace f4m_142675c00 {
// 0x142675c00

extern "C" void FUN_142675c00(const char* ch, const char** outStr, size_t* outLen) {
    *outStr = ch;
    *outLen = 1;
    switch (*ch) {
    case '"':
        *outStr = "\\\"";
        *outLen = 2;
        break;
    case '\\':
        *outStr = "\\\\";
        *outLen = 2;
        break;
    case '/':
        *outStr = "\\/";
        *outLen = 2;
        break;
    case '\n':
        *outStr = "\\n";
        *outLen = 2;
        break;
    case '\r':
        *outStr = "\\r";
        *outLen = 2;
        break;
    case '\t':
        *outStr = "\\t";
        *outLen = 2;
        break;
    }
}
}   // namespace f4m_142675c00

// @f4 0x142675d20
namespace f4m_142675d20 {
struct TargetStruct
{
    uint8_t unk00[0x18];
    uint64_t unk18;
    uint8_t unk20[0x1038 - 0x20];
    uint64_t unk1038;
};

extern "C" bool FUN_142675d20(TargetStruct* self)
{
    if (self->unk1038 != 0 || self->unk18 != 0)
    {
        return false;
    }
    return true;
}
}   // namespace f4m_142675d20

// @f4 0x142675d40
namespace f4m_142675d40 {
// Always true (a trivial override).
bool FUN_142675d40()
{
    return true;
}
}   // namespace f4m_142675d40

// @f4 0x142675d50
namespace f4m_142675d50 {
// One entry of the small array: a 32-bit key and a flag byte.  src: reasoned name
struct SmallArrayEntry {
    uint32_t m_key;   // +0x00
    uint8_t m_flag;   // +0x04
    uint8_t m_pad05[3];
};

// A small array that stores its elements inline until it grows to the heap.
// The heap pointer and its limit sit at +0x1020/+0x1028, the count at +0x1038
// and the inline elements at +0x1040.  src: reasoned name
struct SmallArrayList {
    uint8_t m_pad0000[0x1020];
    SmallArrayEntry* m_pItems;  // +0x1020
    SmallArrayEntry* m_pLimit;  // +0x1028
    uint8_t m_pad1030[0x08];
    uint64_t m_uiCount;         // +0x1038
    SmallArrayEntry m_inline[1];// +0x1040
};

// Returns the flag of the current (last) entry, from the heap block when the
// array has grown and from the inline storage otherwise.  src: reasoned name
uint8_t GetCurrentFlag(const SmallArrayList* self)
{
    const SmallArrayEntry* items;
    if (self->m_pItems != self->m_pLimit)
        items = self->m_pItems;
    else
        items = self->m_inline;
    return items[self->m_uiCount - 1].m_flag;
}
}   // namespace f4m_142675d50

// @f4 0x142675d80
namespace f4m_142675d80 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_142675d80() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_142675d80() const
{
    return current - start != 0;
}
}   // namespace f4m_142675d80

// @f4 0x142675d90
namespace f4m_142675d90 {
// One open JSON scope: its kind and whether it already holds a value.
struct JsonFrame
{
    int kind;
    bool hasItems;
};

// The heap part of the frame stack (a vector: first, last, end of storage).
struct JsonFrameVector
{
    bool Inside(const JsonFrame* apFrame) const { return apFrame < end && begin <= apFrame; }
    uint64_t Size() const { return end - begin; }

    void FUN_142676530(uint64_t aCount);   // reserve (no map name)

    void FUN_142676870(const JsonFrame& arFrame);   // adds a frame after a reserve (no map name)

    void push_back(const JsonFrame& arFrame)
    {
        if (Inside(&arFrame))
        {
            uint64_t index = &arFrame - begin;
            if (end == heapEnd)
                FUN_142676530(1);
            ::new (end) JsonFrame(begin[index]);
            ++end;
        }
        else
        {
            if (end == heapEnd)
                FUN_142676530(1);
            ::new (end) JsonFrame(arFrame);
            ++end;
        }
    }

    JsonFrame* begin;
    JsonFrame* end;
    JsonFrame* heapEnd;
};

// Small vector of frames with six inline slots.
struct _142675b10_Holder
{
    void ReserveAndCopy(uint64_t n);

    void PushBack(const JsonFrame& arFrame)
    {
        if (frames.begin != frames.end)
        {
            frames.push_back(arFrame);
            count = frames.Size();
        }
        else
        {
            const uint64_t newCount = count + 1;
            if (newCount > 6)
            {
                ReserveAndCopy(newCount);
                frames.FUN_142676870(arFrame);
                count = frames.Size();
            }
            else
            {
                JsonFrame* pSlot = &inlineItems[newCount - 1];
                ::new (pSlot) JsonFrame(arFrame);
                ++count;
            }
        }
    }

    JsonFrameVector frames;
    uint64_t count;
    JsonFrame inlineItems[6];
};

namespace bnet {
namespace _impl {
struct JsonBuilder {
    char buffer[0x1020];
    _142675b10_Holder frames;

    void AddSeparator();
};
}
}

uint64_t FUN_14259b740(const void* s);
void* FUN_1426072c0(bnet::_impl::JsonBuilder* b, const void* s, uint64_t len);
void FUN_142607250(bnet::_impl::JsonBuilder* b, const void* key);
extern char DAT_142db94f8[];   // "\""
extern char DAT_1430604c8[];   // "\": "
extern char DAT_1430604bc[];   // "{ "

// Writes a key and opens a JSON object as its value: pushes an object frame, then writes "key": { (no map name;
// the builder and frame-stack names are the map names of the callees it calls). Sibling of 0x142675770 (array).
void* FUN_142675d90(bnet::_impl::JsonBuilder* self, const void* key)
{
    self->AddSeparator();
    {
        JsonFrame frame;
        frame.kind = 0;
        frame.hasItems = false;
        self->frames.PushBack(frame);
    }
    FUN_1426072c0(self, DAT_142db94f8, FUN_14259b740(DAT_142db94f8));
    FUN_142607250(self, key);
    FUN_1426072c0(self, DAT_1430604c8, FUN_14259b740(DAT_1430604c8));
    return FUN_1426072c0(self, DAT_1430604bc, FUN_14259b740(DAT_1430604bc));
}
}   // namespace f4m_142675d90

// @f4 0x142675f20
namespace f4m_142675f20 {
// One open JSON scope: its kind and whether a value was already written in it
// (FUN_142675480 writes the ", " separator when bHasValue is set, then sets it).
struct JsonScope
{
    enum Type { kObject = 0, kArray = 1 };   // guess: "{ " pushes 0, "[ " pushes 1

    uint32_t eType;
    bool bHasValue;

    JsonScope(uint32_t aeType, bool abHasValue) : eType(aeType), bHasValue(abHasValue) {}
};

struct _142675b10_Holder;

void FUN_142676530(_142675b10_Holder* apStack, uint64_t auiCount);          // grow heap storage
void FUN_142676870(_142675b10_Holder* apStack, const JsonScope& arValue);   // heap push_back

// Small vector of JSON scopes: six inline entries, then heap storage
// (bnet fixed vector layout). Class name from the shared symbol map.
struct _142675b10_Holder
{
    JsonScope* pFirst;
    JsonScope* pLast;
    JsonScope* pEnd;
    uint64_t uiSize;
    JsonScope aStorage[6];

    void ReserveAndCopy(uint64_t auiCount);

    // Same body as the game's out-of-line copy FUN_142676870.
    void HeapPushBack(const JsonScope& arValue)
    {
        if (&arValue < pLast && pFirst <= &arValue)
        {
            uint64_t uiIndex = &arValue - pFirst;
            if (pLast == pEnd)
                FUN_142676530(this, 1);
            ::new ((void*)pLast) JsonScope(pFirst[uiIndex]);
            ++pLast;
        }
        else
        {
            if (pLast == pEnd)
                FUN_142676530(this, 1);
            ::new ((void*)pLast) JsonScope(arValue);
            ++pLast;
        }
    }

    void push_back(const JsonScope& arValue)
    {
        if (pFirst != pLast)
        {
            HeapPushBack(arValue);
            uiSize = pLast - pFirst;
        }
        else
        {
            uint64_t uiNewSize = uiSize + 1;
            if (uiNewSize > 6)
            {
                ReserveAndCopy(uiNewSize);
                FUN_142676870(this, arValue);
                uiSize = pLast - pFirst;
            }
            else
            {
                ::new ((void*)(aStorage + uiNewSize - 1)) JsonScope(arValue);
                ++uiSize;
            }
        }
    }
};

// Output text: bnet fixed string layout with 4096 characters of inline storage.
struct JsonText
{
    char* pFirst;
    char* pLast;
    char* pEnd;
    uint64_t uiSize;
    char aStorage[4096];   // real fixed-size text buffer (the append routine caps at 0xfff characters)
};

struct JsonWriter;

void FUN_142675480(JsonWriter* apWriter);   // writes ", " if the open scope already has a value
uint64_t FUN_14259b740(const char* apString);   // string length
void FUN_1426072c0(JsonWriter* apWriter, const char* apText, uint64_t auiLength);   // append text

struct JsonWriter
{
    JsonText kText;
    _142675b10_Holder kScopes;

    void BeginObject();
    void BeginObjectValue();
    void BeginArray();
};

// src: reasoned from the "{ " literal it appends and the object scope it pushes
// (no separator call: the object is not written as a value of an open scope)
void JsonWriter::BeginObject()
{
    kScopes.push_back(JsonScope(JsonScope::kObject, false));
    FUN_1426072c0(this, "{ ", FUN_14259b740("{ "));
}
}   // namespace f4m_142675f20
