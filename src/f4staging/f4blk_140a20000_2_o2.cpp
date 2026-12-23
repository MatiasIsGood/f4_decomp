// src/f4staging/f4blk_140a20000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSTEventSink.h"
#include "Scaleform_GFx_Value.h"
#include <memory>
#include "MemoryManager.h"
#include <string.h>
#include <stdarg.h>
#include <stdio.h>

// @f4 0x140a22000
namespace f4m_140a22000 {
// src: modding community (BSFixedString: equal strings share one pool entry)
class BSFixedString {
public:
    BSFixedString& FUN_141b42850(const BSFixedString& other);  // takes the other's entry

    void* data;
};

// src: reasoned name. Points the string at the other's entry; returns whether it changed.
bool FUN_140a22000(BSFixedString* string, const BSFixedString* other)
{
    if (string->data != other->data) {
        string->FUN_141b42850(*other);
        return true;
    }
    return false;
}
}   // namespace f4m_140a22000

// @f4 0x140a220e0
namespace f4m_140a220e0 {
extern "C" void __fastcall FUN_1420b9c30(void* p, void* dst, uint64_t f10);

struct _140a220e0_Tail {
    uint64_t f10;
    uint64_t f18;
};

struct _140a220e0_Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    _140a220e0_Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    _140a220e0_Obj(const _140a220e0_Obj& o);
};

_140a220e0_Obj::_140a220e0_Obj(const _140a220e0_Obj& o) {
    ptr = 0;
    flags = o.flags;
    tail = o.tail;
    if (o.IsOwned()) {
        void* p = o.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        FUN_1420b9c30(p, this, a3);
    }
}
}   // namespace f4m_140a220e0

// @f4 0x140a221a0
namespace f4m_140a221a0 {
// FUN_140a221a0: runs FUN_14210d590 on its part at +0xB8, then FUN_1420f16d0 on itself.
// src: reasoned (name unknown)
struct Inner_140a221a0 {
    uint64_t unk00;  // 00

    void FUN_14210d590();
};

struct Object_140a221a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    Inner_140a221a0 part;  // B8

    void FUN_1420f16d0();
    void FUN_140a221a0();
};

void Object_140a221a0::FUN_140a221a0()
{
    part.FUN_14210d590();
    FUN_1420f16d0();
}
}   // namespace f4m_140a221a0

// @f4 0x140a221d0
namespace f4m_140a221d0 {
struct Component
{
    virtual ~Component();
};

struct InternedName
{
    const wchar_t* text;
};

struct NamedResources
{
    uint8_t baseState[0xf0];
    InternedName name;
    InternedName description;
    Component* primary;
    Component* secondary;

    void FUN_140a221d0();
};

void FUN_141b427e0(InternedName* name);
void FUN_1420f16d0(NamedResources* resources);

void NamedResources::FUN_140a221d0()
{
    delete secondary;
    delete primary;
    FUN_141b427e0(&description);
    FUN_141b427e0(&name);
    FUN_1420f16d0(this);
}
}   // namespace f4m_140a221d0

// @f4 0x140a22240
namespace f4m_140a22240 {
struct _140a22240_Base {
    virtual void* ScalarDtor(uint32_t flags) = 0;
};

struct _140a22240_Ptr {
    _140a22240_Base* p;

    // src: reasoned name
    _140a22240_Ptr* __fastcall MoveAssign(_140a22240_Ptr* rhs);
};

_140a22240_Ptr* __fastcall _140a22240_Ptr::MoveAssign(_140a22240_Ptr* rhs) {
    if (this != rhs) {
        _140a22240_Base* np = rhs->p;
        rhs->p = 0;
        _140a22240_Base* cur = p;
        if (np != cur) {
            if (cur) {
                cur->ScalarDtor(1);
            }
            p = np;
        }
    }
    return this;
}
}   // namespace f4m_140a22240

// @f4 0x140a22338
namespace f4m_140a22338 {
// src: RTTI, display state inferred from the event sink's position
struct ApplyColorUpdateEvent;
class BSGFxDisplayObject : public Scaleform::GFx::Value
{
public:
    virtual ~BSGFxDisplayObject();

    BSGFxDisplayObject* parent;
    Scaleform::GFx::Value displayInfo;
};

class HUDCompassDirectionMarker : public BSGFxDisplayObject,
                                  public BSTEventSink<ApplyColorUpdateEvent>
{
public:
    virtual ~HUDCompassDirectionMarker();
};

// src: RTTI, virtual destruction through either base
inline HUDCompassDirectionMarker::~HUDCompassDirectionMarker()
{
}

// Q14: Instantiate construction and destruction so both virtual tables are emitted.
template class std::allocator<HUDCompassDirectionMarker>;
}   // namespace f4m_140a22338

// @f4 0x140a22344
namespace f4m_140a22344 {
struct HUDCompassMarkerPrimaryBase_140a22344 {
    virtual ~HUDCompassMarkerPrimaryBase_140a22344();
    char pad[0x48];
};

struct HUDCompassMarkerSecondaryBase_140a22344 {
    virtual ~HUDCompassMarkerSecondaryBase_140a22344();
};

class HUDCompassMarker : public HUDCompassMarkerPrimaryBase_140a22344, public HUDCompassMarkerSecondaryBase_140a22344 {
public:
    // src: RTTI 0x140a22344
    virtual ~HUDCompassMarker();
};


template <class T>
void InstantiateVtable_140a22344() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140a22344<HUDCompassMarker>();
}   // namespace f4m_140a22344

// @f4 0x140a22350
namespace f4m_140a22350 {
struct HUDCompassMarkerBasePrimaryBase_140a22350 {
    virtual ~HUDCompassMarkerBasePrimaryBase_140a22350();
    char pad[0x48];
};

struct HUDCompassMarkerBaseSecondaryBase_140a22350 {
    virtual ~HUDCompassMarkerBaseSecondaryBase_140a22350();
};

class HUDCompassMarkerBase : public HUDCompassMarkerBasePrimaryBase_140a22350, public HUDCompassMarkerBaseSecondaryBase_140a22350 {
public:
    // src: RTTI 0x140a22350
    virtual ~HUDCompassMarkerBase();
};


template <class T>
void InstantiateVtable_140a22350() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140a22350<HUDCompassMarkerBase>();
}   // namespace f4m_140a22350

// @f4 0x140a22360
namespace f4m_140a22360 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (HUDCompassDirectionMarker), seen only as the member destroyed at +0xb8.
struct HUDCompassDirectionMarkerView {
    char unk000[0xb8];
    char member[8];  // b8
};

void FUN_14210d590(void* member);  // the member's destructor
void FUN_1420f16d0(void* object);  // the base part (destructor of the base class)

// src: RTTI (slot 0 of HUDCompassDirectionMarker's vtable: its scalar deleting destructor, written out). Destroys the member at
// +0xb8 and the base part (destructor of the base class), then returns the memory to the engine heap when bit 0 of flags is set.
void* FUN_140a22360(HUDCompassDirectionMarkerView* object, unsigned int flags)
{
    FUN_14210d590(object->member);
    FUN_1420f16d0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140a22360

// @f4 0x140a223d0
namespace f4m_140a223d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xf0];
    unsigned char mf0; // +0xf0
    uint8_t padf1[0x7];
    unsigned char mf8; // +0xf8
    uint8_t padf9[0x7];
    Object3* m100; // +0x100
    Object2* m108; // +0x108
};

struct Object2
{
    virtual void* vf0(int);
};

struct Object3
{
    virtual void* vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b427e0(void*);
void* FUN_1420f16d0(void*);

void* FUN_140a223d0(Object* apArg1, int apArg2)
{
    if (apArg1->m108 != 0)
    {
        apArg1->m108->vf0(1);
    }
    if (apArg1->m100 != 0)
    {
        apArg1->m100->vf0(1);
    }
    FUN_141b427e0(&apArg1->mf8);
    FUN_141b427e0(&apArg1->mf0);
    FUN_1420f16d0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a223d0

// @f4 0x140a22470
namespace f4m_140a22470 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1420f16d0(void*, int);

void* FUN_140a22470(void* apArg1, int apArg2)
{
    FUN_1420f16d0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a22470

// @f4 0x140a224e0
namespace f4m_140a224e0 {
class HUDCompassDirectionMarker;

bool FUN_140a224e0(const HUDCompassDirectionMarker*)
{
    return true;
}
}   // namespace f4m_140a224e0

// @f4 0x140a224f0
namespace f4m_140a224f0 {
// FUN_140a224f0: whether the 32-bit value at +0xDC is not zero.
// src: reasoned (name unknown)
struct Object_140a224f0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint32_t unkD8;  // D8
    uint32_t value;  // DC

    bool FUN_140a224f0();
};

bool Object_140a224f0::FUN_140a224f0()
{
    return value != 0;
}
}   // namespace f4m_140a224f0

// @f4 0x140a22500
namespace f4m_140a22500 {
class HUDCompassDirectionMarker;

bool FUN_140a22500(const HUDCompassDirectionMarker*)
{
    return false;
}
}   // namespace f4m_140a22500

// @f4 0x140a22510
namespace f4m_140a22510 {
// src: reasoned name. An object with a 32-bit kind at +0xdc.
struct KindAtdc {
    char unk00[0xdc];
    uint32_t kind;  // dc
};

// src: reasoned name (one instance of a test template). Whether the kind is between 1 and 2.
bool FUN_140a22510(const KindAtdc* object)
{
    return object->kind - 1 <= 1;
}
}   // namespace f4m_140a22510

// @f4 0x140a22520
namespace f4m_140a22520 {
// A fixed-capacity buffer: data at 0x20, capacity at 0x2a.
struct Buffer_140a22520
{
    int FUN_140a22520(size_t offset, const char* source, size_t count);

    uint8_t  unk00[0x20];
    char*    data;     // 0x20
    uint8_t  unk28[2];
    uint16_t capacity; // 0x2a
};

// Copies into the buffer at offset, clamped to the space left; memmove when the ranges overlap.
int Buffer_140a22520::FUN_140a22520(size_t offset, const char* source, size_t count)
{
    size_t available = capacity - offset;
    size_t size = available < count ? available : count;
    char* destination = data + offset;
    if (source + count > destination && data + size > source)
    {
        return memmove_s(destination, size, source, count);
    }
    return memcpy_s(destination, size, source, count);
}
}   // namespace f4m_140a22520

// @f4 0x140a22560
namespace f4m_140a22560 {
// Clears the 64-bit slot pointed to by the second argument.
void FUN_140a22560(void* context, int64_t* value)
{
    *value = 0;
}
}   // namespace f4m_140a22560

// @f4 0x140a22570
namespace f4m_140a22570 {
// src: reasoned name. An object with a 32-bit kind at +0x24.
struct KindAt24 {
    char unk00[0x24];
    uint32_t kind;  // 24
};

// src: reasoned name (one instance of a test template). Whether the kind is between 1 and 3.
bool FUN_140a22570(const KindAt24* object)
{
    return object->kind - 1 <= 2;
}
}   // namespace f4m_140a22570

// @f4 0x140a22580
namespace f4m_140a22580 {
// src: reasoned name. The fields this function touches.
struct Record_140a22580 {
    char unk0[0x20];
    void* pointer;  // 20
    uint32_t count;  // 28
};

// src: reasoned name. Clears the pointer and the count.
void FUN_140a22580(Record_140a22580* record)
{
    record->pointer = 0;
    record->count = 0;
}
}   // namespace f4m_140a22580

// @f4 0x140a22590
namespace f4m_140a22590 {
class HUDCompassDirectionMarker;

bool FUN_140a22590(const HUDCompassDirectionMarker*)
{
    return true;
}
}   // namespace f4m_140a22590

// @f4 0x140a225a0
namespace f4m_140a225a0 {
class HUDCompassMarker;

bool FUN_140a225a0(const HUDCompassMarker*)
{
    return false;
}
}   // namespace f4m_140a225a0

// @f4 0x140a225b0
namespace f4m_140a225b0 {
// FUN_140a225b0: whether the 32-bit value at +0x24 is not zero.
// src: reasoned (name unknown)
struct Object_140a225b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t unk20;  // 20
    uint32_t value;  // 24

    bool FUN_140a225b0();
};

bool Object_140a225b0::FUN_140a225b0()
{
    return value != 0;
}
}   // namespace f4m_140a225b0

// @f4 0x140a225c0
namespace f4m_140a225c0 {
// src: reasoned name. An object with a float field at +0x108.
struct FieldHolder_f32_108 {
    char unk00[0x108];
    float field;  // 108
};

// src: reasoned name (one instance of a field getter). Returns the field.
float FUN_140a225c0(const FieldHolder_f32_108* holder)
{
    return holder->field;
}
}   // namespace f4m_140a225c0

// @f4 0x140a225d0
namespace f4m_140a225d0 {
// src: reasoned name. An object with a float field at +0xd0.
struct FieldHolder_f32_d0 {
    char unk00[0xd0];
    float field;  // d0
};

// src: reasoned name (one instance of a field getter). Returns the field.
float FUN_140a225d0(const FieldHolder_f32_d0* holder)
{
    return holder->field;
}
}   // namespace f4m_140a225d0

// @f4 0x140a225e0
namespace f4m_140a225e0 {
// src: reasoned name. An object with a uint8_t field at +0x35.
struct FieldHolder_u8_35 {
    char unk00[0x35];
    uint8_t field;  // 35
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t FUN_140a225e0(const FieldHolder_u8_35* holder)
{
    return holder->field;
}
}   // namespace f4m_140a225e0

// @f4 0x140a225f0
namespace f4m_140a225f0 {
// src: reasoned name. An object with a uint16_t field at +0x2a.
struct FieldHolder_u16_2a {
    char unk00[0x2a];
    uint16_t field;  // 2a
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint16_t FUN_140a225f0(const FieldHolder_u16_2a* holder)
{
    return holder->field;
}
}   // namespace f4m_140a225f0

// @f4 0x140a22600
namespace f4m_140a22600 {
// src: reasoned name. An object with a float field at +0x20.
struct FieldHolder_f32_20 {
    char unk00[0x20];
    float field;  // 20
};

// src: reasoned name (one instance of a field getter). Returns the field.
float FUN_140a22600(const FieldHolder_f32_20* holder)
{
    return holder->field;
}
}   // namespace f4m_140a22600

// @f4 0x140a22610
namespace f4m_140a22610 {
extern const char DAT_142c4bb83[];  // the empty text

// src: reasoned name. An object with an optional name at +0x20.
struct NamedAt20 {
    char unk00[0x20];
    const char* name;  // 20
};

// src: reasoned name. Returns the name, or the empty text when there is none.
const char* FUN_140a22610(const NamedAt20* object)
{
    const char* name = object->name;
    const char* result = DAT_142c4bb83;
    if (name) {
        result = name;
    }
    return result;
}
}   // namespace f4m_140a22610

// @f4 0x140a22630
namespace f4m_140a22630 {
void FUN_140a227b0(void* target, const char* format, va_list arguments);  // the va_list form

// src: reasoned name (one instance of a variadic forwarder). Collects the arguments after the format and hands
// them to 0x140a227b0.
void FUN_140a22630(void* target, const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    FUN_140a227b0(target, format, arguments);
}
}   // namespace f4m_140a22630

// @f4 0x140a22660
namespace f4m_140a22660 {
// src: PC_PDB_2019 0x140a22660

class FixedLengthMemoryManagementPol {
public:
    char m_storage[32];
};

template <typename CharT, int MaxLen, class MemoryPolicy>
class BSStringT : public MemoryPolicy {
public:
    CharT* pString;
    unsigned short sLen;
    unsigned short sMaxLen;

    bool Set(CharT const* apString, unsigned __int64 auiMaxLen);
};

typedef BSStringT<char, 32, FixedLengthMemoryManagementPol> BSString;

bool BSString::Set(char const* apString, unsigned __int64 auiMaxLen)
{
    size_t len;
    if (apString) {
        len = strlen(apString);
    } else { len = 0; }

    if (auiMaxLen == 0)
        auiMaxLen = len + 1;
    else
        ++auiMaxLen;

    if (auiMaxLen > sMaxLen) {
        unsigned short newMax = 32;
        pString = m_storage;
        if (auiMaxLen > newMax)
            auiMaxLen = newMax;
        sMaxLen = newMax;
    }

    if (auiMaxLen <= len)
        len = auiMaxLen - 1;

    if (pString == 0)
        return len != 0;

    if (apString) {
        if (sMaxLen >= 1) {
            size_t copyLen = len;
            if (sMaxLen < copyLen)
                copyLen = sMaxLen;
            if (apString + len <= pString || pString + copyLen <= apString)
                memcpy_s(pString, copyLen, apString, len);
            else
                memmove_s(pString, copyLen, apString, len);
            pString[len] = '\0';
            sLen = (unsigned short)((len <= 0xffff) ? len : 0xffff);
        } else {
            sLen = 0;
        }
    } else {
        if (auiMaxLen) {
            *pString = '\0';
            sLen = 0;
        } else {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }
    }
    return len != 0;
}
}   // namespace f4m_140a22660

// @f4 0x140a227b0
namespace f4m_140a227b0 {
struct _140a227b0_BSString {
    uint8_t inlineBuf[0x20];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Formats into a stack buffer, truncating oversized format strings, and assigns into inline or heap storage.
    // src: reasoned name
    int Format_140a227b0(char* fmt, va_list args);
};

int _140a227b0_BSString::Format_140a227b0(char* fmt, va_list args) {
    char buf[0x1000];
    if (strlen(fmt) > 0x1000) {
        fmt[0xfff] = '\0';
    }
    int r = vsprintf_s(buf, 0x1000, fmt, args);
    size_t slen = strlen(buf);
    size_t needed = slen + 1;
    if (needed > cap) {
        size_t target = 0x20;
        data = (char*)this;
        cap = (uint16_t)target;
        if (needed > target) {
            needed = target;
        }
    }
    if (needed <= slen) {
        slen = needed - 1;
    }
    if (data) {
        if (cap >= 1) {
            size_t dstSize = (cap < slen) ? cap : slen;
            if (buf + slen > data && data + dstSize > buf) {
                memmove_s(data, dstSize, buf, slen);
            } else {
                memcpy_s(data, dstSize, buf, slen);
            }
            data[slen] = '\0';
            len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
        } else {
            len = 0;
        }
    }
    return r;
}
}   // namespace f4m_140a227b0

// @f4 0x140a22920
namespace f4m_140a22920 {
struct Deletable
{
	virtual void* Dtor(unsigned int auiFlags);
};

void FUN_140a22920(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			(*apThis)->Dtor(1);
		*apThis = apObject;
	}
}
}   // namespace f4m_140a22920

// @f4 0x140a229d0
namespace f4m_140a229d0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a229d0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a229d0

// @f4 0x140a22a20
namespace f4m_140a22a20 {
struct Item_140a22a20
{
    uint8_t  unk00[0x0C];
    volatile uint32_t flags; // 0x0C, bits 28-30: state
};

struct Manager_140a22a20
{
    uint8_t unk000[0x100];
    uint8_t queue[1]; // 0x100
};

extern Manager_140a22a20* DAT_1458cd0a0;

void FUN_14000e040(void* queue, Item_140a22a20* item);

struct Visitor_140a22a20
{
    bool FUN_140a22a20(Item_140a22a20* const& item);
};

// Queues items in state 1 or 2; always asks to continue.
bool Visitor_140a22a20::FUN_140a22a20(Item_140a22a20* const& item)
{
    Item_140a22a20* current = item;
    Manager_140a22a20* manager = DAT_1458cd0a0;
    uint32_t state = current->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->queue, current);
        current->flags; // read again and dropped in the original
    }
    return true;
}
}   // namespace f4m_140a22a20

// @f4 0x140a22c10
namespace f4m_140a22c10 {
struct MeterControl_140a22c10 {
    char unknown[0x24];
};

struct HUDActionPointMeter;

struct MeterUpdate_FUN_14210dd70 {
    char unknown[0x1c8];

    ~MeterUpdate_FUN_14210dd70() throw();
    void FUN_14210def0(float percentage) throw();
};

void FUN_140a4f390(MeterControl_140a22c10* control);
MeterUpdate_FUN_14210dd70* FUN_14210dbe0(MeterUpdate_FUN_14210dd70* update,
                                       HUDActionPointMeter* meter) throw();

struct HUDActionPointMeter {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual uint8_t ReadMeterState();

    char unknown[0xc0];
    MeterControl_140a22c10 control;
    uint32_t displayState;

    void FUN_140a22c10();
};

void HUDActionPointMeter::FUN_140a22c10()
{
    FUN_140a4f390(&control);
    const uint8_t state = ReadMeterState();
    const float percentage = state ? 100.0f : 0.0f;
    {
        MeterUpdate_FUN_14210dd70 update;
        FUN_14210dbe0(&update, this)->FUN_14210def0(percentage);
    }
    displayState = state == 0;
}
}   // namespace f4m_140a22c10

// @f4 0x140a22ca0
namespace f4m_140a22ca0 {
// src: reasoned name. An object with a byte at +0xf2.
struct ByteAtf2 {
    char unk00[0xf2];
    uint8_t value;  // f2
};

void FUN_1420f1d40(ByteAtf2* object, uint8_t value);  // takes the object and the byte

// src: reasoned name (one instance of a forwarding template). Calls 0x1420f1d40 with the object and its byte at +0xf2.
void FUN_140a22ca0(ByteAtf2* object)
{
    FUN_1420f1d40(object, object->value);
}
}   // namespace f4m_140a22ca0

// @f4 0x140a22cc0
namespace f4m_140a22cc0 {
// src: reasoned name. An object with a flag at +0xf1 and one at +0xc0.
struct TwoFlags_f1_c0 {
    char unk00[0xc0];
    bool second;  // c0
    char unkc1[0x30];
    bool first;   // f1
};

// src: reasoned name (one instance of a template). Sets the flag at +0xf1 to 1 and clears the one at +0xc0.
void FUN_140a22cc0(TwoFlags_f1_c0* object)
{
    object->first = true;
    object->second = false;
}
}   // namespace f4m_140a22cc0

// @f4 0x140a22ce0
namespace f4m_140a22ce0 {
// src: reasoned name. An object with a flag at +0xf1 and one at +0xc0.
struct TwoFlags_f1_c0 {
    char unk00[0xc0];
    bool second;  // c0
    char unkc1[0x30];
    bool first;   // f1
};

// src: reasoned name (one instance of a template). Sets the flag at +0xf1 to 0 and clears the one at +0xc0.
void FUN_140a22ce0(TwoFlags_f1_c0* object)
{
    object->first = false;
    object->second = false;
}
}   // namespace f4m_140a22ce0

// @f4 0x140a22d00
namespace f4m_140a22d00 {
extern uint64_t DAT_145b5b6d8;  // the current time stamp

// src: reasoned name. A timer: start and end stamps at +0xb0/+0xb8, a running flag at +0xc0, a done flag at +0xf1.
struct StampTimer {
    char unk00[0xb0];
    uint64_t start;   // B0
    uint64_t end;     // B8
    bool running;     // C0
    char unkC1[0x30];
    bool done;        // F1
};

// src: reasoned name. Starts the timer for the duration from now.
void FUN_140a22d00(StampTimer* timer, uint32_t duration)
{
    timer->done = false;
    timer->start = DAT_145b5b6d8;
    timer->end = DAT_145b5b6d8 + duration;
    timer->running = true;
}
}   // namespace f4m_140a22d00

// @f4 0x140a22d40
namespace f4m_140a22d40 {
void FUN_140a22d40(int64_t argument1,char argument2)
{
  if (argument2 != '\0') {
    *(uint8_t *)(argument1 + 0xc0) = 0;
    *(uint8_t *)(argument1 + 0xf1) = 1;
    return;
  }
  *(uint8_t *)(argument1 + 0xc0) = 0;
  *(uint8_t *)(argument1 + 0xf1) = 0;
  return;
}
}   // namespace f4m_140a22d40

// @f4 0x140a22d70
namespace f4m_140a22d70 {
extern uint64_t DAT_145b5b6d8;  // the current time stamp

// src: reasoned name. An entry with a deadline at +0xb8, a deadline-enabled flag at +0xc0 and a forced flag at
// +0xf1.
class TimedEntry {
public:
    bool FUN_140a22d70() const;

    char unk00[0xb8];
    uint64_t deadline;  // b8
    bool timed;         // c0
    char unkc1[0xf1 - 0xc1];
    bool forced;  // f1
};

// Whether the entry is still active: forced, or timed with its deadline not yet reached.
bool TimedEntry::FUN_140a22d70() const
{
    return forced || (timed && DAT_145b5b6d8 < deadline);
}
}   // namespace f4m_140a22d70

// @f4 0x140a22da0
namespace f4m_140a22da0 {
// Stand-in for the unidentified class this flag setter belongs to;
// only the byte field at 0xF0 is known so far.
struct UnkA22DA0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    unsigned char unkF0;

    void FUN_140a22da0();
};

// Sets the one-byte flag at 0xF0.
void UnkA22DA0::FUN_140a22da0()
{
    unkF0 = 1;
}
}   // namespace f4m_140a22da0

// @f4 0x140a22db0
namespace f4m_140a22db0 {
class HUDComponentBase;

struct HUDComponentBase_vtbl {
    void* unk00[8];
    bool (*CanShow)(HUDComponentBase* self);
};

// The player as the HUD asks it: slot 192 answers whether the HUD is hidden for the given reason.
class PlayerHUDState;
struct PlayerHUDState_vtbl {
    void* unk000[192];
    bool (*IsHUDHidden)(PlayerHUDState* self, int reason);
};
class PlayerHUDState {
public:
    PlayerHUDState_vtbl* vtbl;
};

extern PlayerHUDState* DAT_145aa4388;
extern uint64_t DAT_145b5b6d8;       // the frame counter the components' fade-in time is compared against

// A HUD element: always shown when forced, else only while its fade-in is pending.  src: F4SE 0.6.23 (GameMenus.h)
class HUDComponentBase {
public:
    HUDComponentBase_vtbl* vtbl;
    char unk08[0xb8 - 0x08];
    uint64_t showUntil;
    bool fading;
    char unkC1[0xf1 - 0xc1];
    bool forceVisible;

    bool Impl_IsVisible();
};

bool HUDComponentBase::Impl_IsVisible()
{
    if (forceVisible || (fading && DAT_145b5b6d8 < showUntil)) {
        if (vtbl->CanShow(this) && !DAT_145aa4388->vtbl->IsHUDHidden(DAT_145aa4388, 0))
            return true;
    }
    return false;
}
}   // namespace f4m_140a22db0

// @f4 0x140a22e10
namespace f4m_140a22e10 {
// src: reasoned name. An object with a uint8_t field at +0xe4.
struct FieldHolder_u8_e4 {
    char unk00[0xe4];
    uint8_t field;  // e4
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t FUN_140a22e10(const FieldHolder_u8_e4* holder)
{
    return holder->field;
}
}   // namespace f4m_140a22e10

// @f4 0x140a22e20
namespace f4m_140a22e20 {
struct Object_140a22e20
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void Update(); // slot 6

    void FUN_140a22e20(bool value);

    uint8_t unk08[0xEA];
    bool    flag; // 0xF2
};

// Sets the flag and updates the object when it changes.
void Object_140a22e20::FUN_140a22e20(bool value)
{
    if (flag != value)
    {
        flag = value;
        Update();
    }
}
}   // namespace f4m_140a22e20

// @f4 0x140a22e40
namespace f4m_140a22e40 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& FUN_140a22e40(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::FUN_140a22e40(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_140a22e40

// @f4 0x140a22e50
namespace f4m_140a22e50 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a22e50(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a22e50

// @f4 0x140a22ed0
namespace f4m_140a22ed0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a22ed0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a22ed0

// @f4 0x140a22f60
namespace f4m_140a22f60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a22f60(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a22f60

// @f4 0x140a22f80
namespace f4m_140a22f80 {
struct ResourceRegistry;
struct ResourceHandle;

extern ResourceRegistry* DAT_1438ccfd8;
bool FUN_140004050(ResourceRegistry* registry, const ResourceHandle& handle);

bool FUN_140a22f80(const ResourceHandle& handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a22f80

// @f4 0x140a22fd0
namespace f4m_140a22fd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a22fd0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a22fd0
