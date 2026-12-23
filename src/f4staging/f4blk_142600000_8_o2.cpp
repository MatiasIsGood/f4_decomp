// src/f4staging/f4blk_142600000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <algorithm>
#include <memory>
#include <new>
#include <cstdarg>
#include <type_traits>
#include <xmmintrin.h>

// @f4 0x142608120
namespace f4m_142608120 {
struct StringRef
{
    const char* data;
    size_t length;
};

struct FixedString
{
    uint64_t unk00;
    size_t length;
    char buffer[0x200];

    void Append(char c)
    {
        size_t available = 0x1ff - length;
        size_t copied = std::min(available, static_cast<size_t>(1));
        memcpy(buffer + length, &c, copied);
        length += copied;
        buffer[length] = 0;
    }
};

size_t FUN_142609350(const char* text, size_t length, FixedString& out);
char FUN_14260e980(char c);

void FUN_142608120(const StringRef& text, FixedString& out)
{
    const char* end = text.data + text.length;
    bool escaped = false;
    for (const char* p = text.data; p != end; ++p)
    {
        char c;
        if (escaped)
        {
            if (*p == 'u')
            {
                const char* start = p - 1;
                size_t consumed = FUN_142609350(start, 6, out);
                // continue after the decoded escape sequence
                p += consumed - 2;
                escaped = false;
                continue;
            }
            escaped = false;
            c = FUN_14260e980(*p);
        }
        else
        {
            if (*p == '\\')
            {
                escaped = true;
                continue;
            }
            c = *p;
        }
        out.Append(c);
    }
}
}   // namespace f4m_142608120

// @f4 0x142608200
namespace f4m_142608200 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142608710(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142608200(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142608710);
}
}   // namespace f4m_142608200

// @f4 0x142608230
namespace f4m_142608230 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_143050568[];
    extern void* (__fastcall *DAT_1465a34b8)(size_t, const void*, void*, void*, uint32_t);
    void FUN_142608200(void* self, void* cb);
}

template<size_t Cap>
struct RespText_142608230 {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp_142608230 {
    size_t status;
    uint64_t state;
    RespText_142608230<0x208> textBuf;
    RespText_142608230<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase_142608230 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp_142608230 resp;

    CallbackBase_142608230(const CallbackBase_142608230& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB_142608230 : CallbackBase_142608230 {
    DerivedCB_142608230(const CallbackBase_142608230& o)
        : CallbackBase_142608230(o)
    {
        vtbl = DAT_143050568;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return DAT_1465a34b8(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle_142608230 {
    void* cb;

    // src: reasoned name
    CallbackHandle_142608230(const CallbackBase_142608230* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle_142608230::CallbackHandle_142608230(const CallbackBase_142608230* src, void* a3, void* a4)
{
    FUN_142608200(this, new (src, a3, a4, 0) DerivedCB_142608230(*src));
}
}   // namespace f4m_142608230

// @f4 0x1426082d0
namespace f4m_1426082d0 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_143050568[];
    extern void* (__fastcall *DAT_1465a34b8)(size_t, const void*, void*, void*, uint32_t);
    void FUN_142608200(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1426082d0 {
    size_t len;
    char text[Cap];

    void Clear() {
        len = 0;
        text[0] = '\0';
    }
};

struct HdrBuf_1426082d0 {
    size_t len;
    char text[0x208];

    HdrBuf_1426082d0() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase_1426082d0 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText_1426082d0<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase_1426082d0(const CallbackBase_1426082d0& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB_1426082d0 : CallbackBase_1426082d0 {
    HdrBuf_1426082d0 headerBuf;

    DerivedCB_1426082d0(const CallbackBase_1426082d0& o)
        : CallbackBase_1426082d0(o)
    {
        vtbl = DAT_143050568;
    }
};


struct CallbackHandle_1426082d0 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1426082d0(const CallbackBase_1426082d0* src, void* a3, void* a4);
};


// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle_1426082d0::CallbackHandle_1426082d0(const CallbackBase_1426082d0* src, void* a3, void* a4) {
    void* mem = DAT_1465a34b8(sizeof(DerivedCB_1426082d0), src, a3, a4, 0);
    DerivedCB_1426082d0* p = mem ? new (mem) DerivedCB_1426082d0(*src) : 0;
    FUN_142608200(this, p);
}
}   // namespace f4m_1426082d0

// @f4 0x142608370
namespace f4m_142608370 {
// The callback handle stores a heap object and the routine that releases it.
// src: vtable names in the constructing caller (bnet::CallbackWrapper<>).
struct VolatileSlot {
    volatile int value;
    char unused[12];
};

struct CallbackHandle {
    void* object;
    void (*release)(CallbackHandle*);

    CallbackHandle(void* anObject);
};

void FUN_142608740(CallbackHandle*);

CallbackHandle::CallbackHandle(void* anObject)
{
    VolatileSlot slot;
    slot.value = 0;
    object = anObject;
    release = &FUN_142608740;
}
}   // namespace f4m_142608370

// @f4 0x1426083a0
namespace f4m_1426083a0 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_1430504c8[];
    extern void* (__fastcall *DAT_1465a34b8)(size_t, const void*, void*, void*, uint32_t);
    void FUN_142608370(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1426083a0 {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp_1426083a0 {
    size_t status;
    uint64_t state;
    RespText_1426083a0<0x208> textBuf;
    RespText_1426083a0<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase_1426083a0 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp_1426083a0 resp;

    CallbackBase_1426083a0(const CallbackBase_1426083a0& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB_1426083a0 : CallbackBase_1426083a0 {
    DerivedCB_1426083a0(const CallbackBase_1426083a0& o)
        : CallbackBase_1426083a0(o)
    {
        vtbl = DAT_1430504c8;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return DAT_1465a34b8(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle_1426083a0 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1426083a0(const CallbackBase_1426083a0* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle_1426083a0::CallbackHandle_1426083a0(const CallbackBase_1426083a0* src, void* a3, void* a4)
{
    FUN_142608370(this, new (src, a3, a4, 0) DerivedCB_1426083a0(*src));
}
}   // namespace f4m_1426083a0

// @f4 0x142608440
namespace f4m_142608440 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_1430504c8[];
    extern void* (__fastcall *DAT_1465a34b8)(size_t, const void*, void*, void*, uint32_t);
    void FUN_142608370(void* self, void* cb);
}

template<size_t Cap>
struct RespText_142608440 {
    size_t len;
    char text[Cap];

    void Clear() {
        len = 0;
        text[0] = '\0';
    }
};

struct HdrBuf_142608440 {
    size_t len;
    char text[0x208];

    HdrBuf_142608440() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase_142608440 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText_142608440<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase_142608440(const CallbackBase_142608440& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB_142608440 : CallbackBase_142608440 {
    HdrBuf_142608440 headerBuf;

    DerivedCB_142608440(const CallbackBase_142608440& o)
        : CallbackBase_142608440(o)
    {
        vtbl = DAT_1430504c8;
    }
};


struct CallbackHandle_142608440 {
    void* cb;

    // src: reasoned name
    CallbackHandle_142608440(const CallbackBase_142608440* src, void* a3, void* a4);
};


// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle_142608440::CallbackHandle_142608440(const CallbackBase_142608440* src, void* a3, void* a4) {
    void* mem = DAT_1465a34b8(sizeof(DerivedCB_142608440), src, a3, a4, 0);
    DerivedCB_142608440* p = mem ? new (mem) DerivedCB_142608440(*src) : 0;
    FUN_142608370(this, p);
}
}   // namespace f4m_142608440

// @f4 0x1426084e0
namespace f4m_1426084e0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142608770(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426084e0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142608770);
}
}   // namespace f4m_1426084e0

// @f4 0x142608510
namespace f4m_142608510 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_143050668[];
    extern void* (__fastcall *DAT_1465a34b8)(size_t, const void*, void*, void*, uint32_t);
    void FUN_1426084e0(void* self, void* cb);
}

template<size_t Cap>
struct RespText_142608510 {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp_142608510 {
    size_t status;
    uint64_t state;
    RespText_142608510<0x208> textBuf;
    RespText_142608510<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase_142608510 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp_142608510 resp;

    CallbackBase_142608510(const CallbackBase_142608510& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB_142608510 : CallbackBase_142608510 {
    DerivedCB_142608510(const CallbackBase_142608510& o)
        : CallbackBase_142608510(o)
    {
        vtbl = DAT_143050668;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return DAT_1465a34b8(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle_142608510 {
    void* cb;

    // src: reasoned name
    CallbackHandle_142608510(const CallbackBase_142608510* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle_142608510::CallbackHandle_142608510(const CallbackBase_142608510* src, void* a3, void* a4)
{
    FUN_1426084e0(this, new (src, a3, a4, 0) DerivedCB_142608510(*src));
}
}   // namespace f4m_142608510

// @f4 0x1426085b0
namespace f4m_1426085b0 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_143050668[];
    extern void* (__fastcall *DAT_1465a34b8)(size_t, const void*, void*, void*, uint32_t);
    void FUN_1426084e0(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1426085b0 {
    size_t len;
    char text[Cap];

    void Clear() {
        len = 0;
        text[0] = '\0';
    }
};

struct HdrBuf_1426085b0 {
    size_t len;
    char text[0x208];

    HdrBuf_1426085b0() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase_1426085b0 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText_1426085b0<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase_1426085b0(const CallbackBase_1426085b0& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB_1426085b0 : CallbackBase_1426085b0 {
    HdrBuf_1426085b0 headerBuf;

    DerivedCB_1426085b0(const CallbackBase_1426085b0& o)
        : CallbackBase_1426085b0(o)
    {
        vtbl = DAT_143050668;
    }
};


struct CallbackHandle_1426085b0 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1426085b0(const CallbackBase_1426085b0* src, void* a3, void* a4);
};


// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle_1426085b0::CallbackHandle_1426085b0(const CallbackBase_1426085b0* src, void* a3, void* a4) {
    void* mem = DAT_1465a34b8(sizeof(DerivedCB_1426085b0), src, a3, a4, 0);
    DerivedCB_1426085b0* p = mem ? new (mem) DerivedCB_1426085b0(*src) : 0;
    FUN_1426084e0(this, p);
}
}   // namespace f4m_1426085b0

// @f4 0x142608680
namespace f4m_142608680 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142608680(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142608680

// @f4 0x1426086b0
namespace f4m_1426086b0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426086b0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426086b0

// @f4 0x1426086e0
namespace f4m_1426086e0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426086e0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426086e0

// @f4 0x142608710
namespace f4m_142608710 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142608710(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142608710

// @f4 0x142608740
namespace f4m_142608740 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142608740(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142608740

// @f4 0x142608770
namespace f4m_142608770 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142608770(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142608770

// @f4 0x1426087a0
namespace f4m_1426087a0 {
extern unsigned char DAT_1438b09c3;
extern int DAT_1438b09d0;

void FUN_1425a7380(int, int, const char*, const char*, void*);

void FUN_1426087a0(int severity, const char* fmt, ...)
{
    if (DAT_1438b09c3 != 0)
    {
        va_list ap;
        va_start(ap, fmt);
        FUN_1425a7380(severity, DAT_1438b09d0, "EventLogging", fmt, ap);
        va_end(ap);
    }
}
}   // namespace f4m_1426087a0

// @f4 0x1426087e0
namespace f4m_1426087e0 {
// Virtual table of the callback wrapper (bnet::CallbackWrapper<...>::vftable).
extern const unsigned char DAT_143050568[];

typedef volatile int64_t vint64;
typedef volatile uint8_t vuint8;

struct VolLocal { volatile uint32_t count; char rest[8]; };

// bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >
// src: PDB 1.10.155
struct CallbackObject
{
    const void* vtable;   // +0x000
    vint64 operationId;   // +0x008
    vuint8 dataSet;       // +0x010
    char pad11[7];
    vint64 field18;       // +0x018
    vint64 field20;       // +0x020
    vint64 pad28;
    vint64 field30;       // +0x030
    vuint8 field38;       // +0x038
    char pad39[0x207];
    vint64 field240;      // +0x240
    vuint8 field248;      // +0x248
    char pad249[0x1b7];
};

// bnet::MakeCallback<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >  // src: PDB 1.10.155
CallbackObject* FUN_1426087e0(CallbackObject* self, const void* lambda)
{
    VolLocal vl;
    self->operationId = -1;
    memset((void*)&self->dataSet, 0, 1);
    self->field18 = 0;
    self->field20 = -1;
    self->field30 = 0;
    self->field38 = 0;
    self->field240 = 0;
    self->field248 = 0;
    vl.count = 0;
    self->vtable = DAT_143050568;
    return self;
}
}   // namespace f4m_1426087e0

// @f4 0x142608830
namespace f4m_142608830 {
// Virtual table of the callback wrapper (bnet::CallbackWrapper<...>::vftable).
extern const unsigned char DAT_1430504c8[];

typedef volatile int64_t vint64;
typedef volatile uint8_t vuint8;

struct VolLocal { volatile uint32_t count; char rest[8]; };

// bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >
// src: PDB 1.10.155
struct CallbackObject
{
    const void* vtable;   // +0x000
    vint64 operationId;   // +0x008
    vuint8 dataSet;       // +0x010
    char pad11[7];
    vint64 field18;       // +0x018
    vint64 field20;       // +0x020
    vint64 pad28;
    vint64 field30;       // +0x030
    vuint8 field38;       // +0x038
    char pad39[0x207];
    vint64 field240;      // +0x240
    vuint8 field248;      // +0x248
    char pad249[0x1b7];
};

// bnet::MakeCallback<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >  // src: PDB 1.10.155
CallbackObject* FUN_142608830(CallbackObject* self, const void* lambda)
{
    VolLocal vl;
    self->operationId = -1;
    memset((void*)&self->dataSet, 0, 1);
    self->field18 = 0;
    self->field20 = -1;
    self->field30 = 0;
    self->field38 = 0;
    self->field240 = 0;
    self->field248 = 0;
    vl.count = 0;
    self->vtable = DAT_1430504c8;
    return self;
}
}   // namespace f4m_142608830

// @f4 0x142608880
namespace f4m_142608880 {
// Virtual table of the callback wrapper (bnet::CallbackWrapper<...>::vftable).
extern const unsigned char DAT_143050668[];

typedef volatile int64_t vint64;
typedef volatile uint8_t vuint8;

struct VolLocal { volatile uint32_t count; char rest[8]; };

// bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >
// src: PDB 1.10.155
struct CallbackObject
{
    const void* vtable;   // +0x000
    vint64 operationId;   // +0x008
    vuint8 dataSet;       // +0x010
    char pad11[7];
    vint64 field18;       // +0x018
    vint64 field20;       // +0x020
    vint64 pad28;
    vint64 field30;       // +0x030
    vuint8 field38;       // +0x038
    char pad39[0x207];
    vint64 field240;      // +0x240
    vuint8 field248;      // +0x248
    char pad249[0x1b7];
};

// bnet::MakeCallback<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >  // src: PDB 1.10.155
CallbackObject* FUN_142608880(CallbackObject* self, const void* lambda)
{
    VolLocal vl;
    self->operationId = -1;
    memset((void*)&self->dataSet, 0, 1);
    self->field18 = 0;
    self->field20 = -1;
    self->field30 = 0;
    self->field38 = 0;
    self->field240 = 0;
    self->field248 = 0;
    vl.count = 0;
    self->vtable = DAT_143050668;
    return self;
}
}   // namespace f4m_142608880

// @f4 0x142608c20
namespace f4m_142608c20 {
extern void* (*DAT_1465a34b8)(size_t);
extern const void* const DAT_14303b2f8[];
extern const void* const DAT_143050568[];

// src: reasoned name from the callback's inline callable storage.
struct CallbackFunctionStorage
{
    void* callable;
    bool ownsCallable;
    __declspec(align(16)) std::aligned_storage<512, 16>::type inlineCallable;

    CallbackFunctionStorage() : callable(nullptr), ownsCallable(false) {}
};

// src: RTTI identifies the HTTP response callback and its wrapper.
struct HttpResponseCallback
{
    const void* const* virtualTable;
    void* context;
    bool enabled;

    HttpResponseCallback(const HttpResponseCallback& callback)
        : virtualTable(DAT_14303b2f8), context(callback.context), enabled(callback.enabled)
    {
    }
};

// src: reasoned name for the pending request pointer and its invalid ID.
struct CallbackRequestState
{
    CallbackRequestState()
    {
        // Q14: Clear the stored request pointer before setting the invalid ID.
        memset(&request, 0, sizeof(request));
        id = -1;
    }

    void* request;
    int64_t id;
};

// src: RTTI identifies the wrapper for the HTTP response callback.
struct HttpResponseCallbackWrapper_761a9567 : HttpResponseCallback
{
    CallbackRequestState pendingRequest;
    CallbackFunctionStorage onResponse;
    CallbackFunctionStorage onError;

    static void* operator new(size_t bytes) throw()
    {
        return DAT_1465a34b8(bytes);
    }

    static void operator delete(void* memory);

    explicit HttpResponseCallbackWrapper_761a9567(const HttpResponseCallback& callback)
        : HttpResponseCallback(callback)
    {
        virtualTable = DAT_143050568;
    }
};

// src: reasoned name for allocating and initializing an HTTP response callback wrapper.
HttpResponseCallbackWrapper_761a9567* CreateHttpResponseWrapper_761a9567(const HttpResponseCallback* callback)
{
    return new HttpResponseCallbackWrapper_761a9567(*callback);
}
}   // namespace f4m_142608c20

// @f4 0x142608c90
namespace f4m_142608c90 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate DAT_1465a34b8;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* DAT_14303b2f8[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* DAT_143050568[];

// bnet::Callback<void_t, HttpResponseInfo>.  src: RTTI
struct ResponseCallback {
    void** vtable;

    ResponseCallback() { vtable = DAT_14303b2f8; }
};

// The captured state of the HTTP response lambda.  src: reasoned name
struct ResponseLambda {
    void* owner;
    bool flag;
    void* context;

    ResponseLambda(const ResponseLambda& other) : owner(other.owner), flag(other.flag), context(other.context) {}
};

// One buffer of the response (pointer, flag and inline storage).  src: reasoned name
struct ResponseBuffer {
    void* data;
    bool owned;
    char storage[0x207];

    ResponseBuffer() : data(0), owned(false) {}
};

// The result slot the wrapper fills in.  src: reasoned name
struct ResponseResult {
    int64_t status;
    int64_t unknown008;
    ResponseBuffer header;
    ResponseBuffer body;

    ResponseResult() : status(-1) {}
};

// bnet::CallbackWrapper holding an HTTP response lambda.  src: RTTI
struct ResponseCallbackWrapper : ResponseCallback {
    ResponseLambda lambda;
    ResponseResult result;

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = DAT_143050568; }

    ResponseCallbackWrapper* FUN_142608c90() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::FUN_142608c90() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = DAT_1465a34b8(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace f4m_142608c90

// @f4 0x142608d10
namespace f4m_142608d10 {
extern void* (*DAT_1465a34b8)(size_t);
extern const void* DAT_14303b2f8;
extern const void* DAT_1430504c8;

// src: reasoned names for the callback allocation and its captured response state.
namespace bnet
{
    struct CallbackStringAllocator
    {
    };

    struct CallbackResponseString
    {
        CallbackStringAllocator allocator;
        size_t length;
        char text[512];

        void Clear()
        {
            length = 0;
            text[length] = '\0';
        }
    };

    struct CallbackResponseState
    {
        void* response;
        int64_t status;
        CallbackResponseString headers;
        CallbackResponseString body;
        void* context;

        void Reset()
        {
            memset(&response, 0, sizeof(response));
            status = -1;
            headers.Clear();
            body.Clear();
        }
    };

    // src: RTTI for the response callback and its wrapper.
    struct HttpResponseCallback
    {
        const void* vtable;
        void* target;
        bool ownsTarget;

        HttpResponseCallback(const HttpResponseCallback& callback)
            : vtable(&DAT_14303b2f8), target(callback.target), ownsTarget(callback.ownsTarget)
        {
        }
    };

    struct HttpResponseCallbackWrapper : HttpResponseCallback
    {
        CallbackResponseState responseState;

        static void* operator new(size_t size) throw()
        {
            return DAT_1465a34b8(size);
        }

        explicit HttpResponseCallbackWrapper(const HttpResponseCallback& callback)
            : HttpResponseCallback(callback)
        {
            responseState.Reset();
            vtable = &DAT_1430504c8;
        }
    };
}

// src: reasoned name for an allocating callback copy.
bnet::HttpResponseCallback* FUN_142608d10(const bnet::HttpResponseCallback* callback)
{
    return new bnet::HttpResponseCallbackWrapper(*callback);
}
}   // namespace f4m_142608d10

// @f4 0x142608d80
namespace f4m_142608d80 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate DAT_1465a34b8;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* DAT_14303b2f8[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* DAT_1430504c8[];

// bnet::Callback<void_t, HttpResponseInfo>.  src: RTTI
struct ResponseCallback {
    void** vtable;

    ResponseCallback() { vtable = DAT_14303b2f8; }
};

// The captured state of the HTTP response lambda.  src: reasoned name
struct ResponseLambda {
    void* owner;
    bool flag;
    void* context;

    ResponseLambda(const ResponseLambda& other) : owner(other.owner), flag(other.flag), context(other.context) {}
};

// One buffer of the response (pointer, flag and inline storage).  src: reasoned name
struct ResponseBuffer {
    void* data;
    bool owned;
    char storage[0x207];

    ResponseBuffer() : data(0), owned(false) {}
};

// The result slot the wrapper fills in.  src: reasoned name
struct ResponseResult {
    int64_t status;
    int64_t unknown008;
    ResponseBuffer header;
    ResponseBuffer body;

    ResponseResult() : status(-1) {}
};

// bnet::CallbackWrapper holding an HTTP response lambda.  src: RTTI
struct ResponseCallbackWrapper : ResponseCallback {
    ResponseLambda lambda;
    ResponseResult result;

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = DAT_1430504c8; }

    ResponseCallbackWrapper* FUN_142608d80() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::FUN_142608d80() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = DAT_1465a34b8(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace f4m_142608d80

// @f4 0x142608e00
namespace f4m_142608e00 {
extern void* (*DAT_1465a34b8)(size_t);
extern const void* const DAT_14303b2f8[];
extern const void* const DAT_143050668[];

// src: reasoned name from the callback's inline callable storage.
struct CallbackFunctionStorage
{
    void* callable;
    bool ownsCallable;
    __declspec(align(16)) std::aligned_storage<512, 16>::type inlineCallable;

    CallbackFunctionStorage() : callable(nullptr), ownsCallable(false) {}
};

// src: RTTI identifies the HTTP response callback and its wrapper.
struct HttpResponseCallback
{
    const void* const* virtualTable;
    void* context;
    bool enabled;

    HttpResponseCallback(const HttpResponseCallback& callback)
        : virtualTable(DAT_14303b2f8), context(callback.context), enabled(callback.enabled)
    {
    }
};

// src: reasoned name for the pending request pointer and its invalid ID.
struct CallbackRequestState
{
    CallbackRequestState()
    {
        // Q14: Clear the stored request pointer before setting the invalid ID.
        memset(&request, 0, sizeof(request));
        id = -1;
    }

    void* request;
    int64_t id;
};

// src: RTTI identifies the wrapper for the HTTP response callback.
struct HttpResponseCallbackWrapper_cb01a838 : HttpResponseCallback
{
    CallbackRequestState pendingRequest;
    CallbackFunctionStorage onResponse;
    CallbackFunctionStorage onError;

    static void* operator new(size_t bytes) throw()
    {
        return DAT_1465a34b8(bytes);
    }

    static void operator delete(void* memory);

    explicit HttpResponseCallbackWrapper_cb01a838(const HttpResponseCallback& callback)
        : HttpResponseCallback(callback)
    {
        virtualTable = DAT_143050668;
    }
};

// src: reasoned name for allocating and initializing an HTTP response callback wrapper.
HttpResponseCallbackWrapper_cb01a838* CreateHttpResponseWrapper_cb01a838(const HttpResponseCallback* callback)
{
    return new HttpResponseCallbackWrapper_cb01a838(*callback);
}
}   // namespace f4m_142608e00

// @f4 0x142608e70
namespace f4m_142608e70 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate DAT_1465a34b8;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* DAT_14303b2f8[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* DAT_143050668[];

// bnet::Callback<void_t, HttpResponseInfo>.  src: RTTI
struct ResponseCallback {
    void** vtable;

    ResponseCallback() { vtable = DAT_14303b2f8; }
};

// The captured state of the HTTP response lambda.  src: reasoned name
struct ResponseLambda {
    void* owner;
    bool flag;
    void* context;

    ResponseLambda(const ResponseLambda& other) : owner(other.owner), flag(other.flag), context(other.context) {}
};

// One buffer of the response (pointer, flag and inline storage).  src: reasoned name
struct ResponseBuffer {
    void* data;
    bool owned;
    char storage[0x207];

    ResponseBuffer() : data(0), owned(false) {}
};

// The result slot the wrapper fills in.  src: reasoned name
struct ResponseResult {
    int64_t status;
    int64_t unknown008;
    ResponseBuffer header;
    ResponseBuffer body;

    ResponseResult() : status(-1) {}
};

// bnet::CallbackWrapper holding an HTTP response lambda.  src: RTTI
struct ResponseCallbackWrapper : ResponseCallback {
    ResponseLambda lambda;
    ResponseResult result;

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = DAT_143050668; }

    ResponseCallbackWrapper* FUN_142608e70() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::FUN_142608e70() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = DAT_1465a34b8(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace f4m_142608e70

// @f4 0x142608ef0
namespace f4m_142608ef0 {
extern void* (*DAT_1465a34b8)(size_t);
class _FUN_14260b1f0 { public: _FUN_14260b1f0(void*,void*,void*,void*,void*); };
_FUN_14260b1f0* FUN_142608ef0(void* first,void* const& second,void* const& third,void* const& fourth,void* fifth) {
 return new(DAT_1465a34b8(0x23628)) _FUN_14260b1f0(first,second,third,fourth,fifth);
}
}   // namespace f4m_142608ef0

// @f4 0x142608f80
namespace f4m_142608f80 {
extern "C" void* (*DAT_1465a34b8)(unsigned long long);
namespace FUN_14260b3b0 {
struct Stack16 { __m128 m; };
struct Obj { Obj(void* a1, void* a2, void* a3, unsigned int a4, FUN_14260b3b0::Stack16* s, void* a6); };
}
// FUN_142608f80: allocate a 0x23628-byte object, copy a 16-byte stack record, construct in place. src: reasoned
void* FUN_142608f80(void* a1, void** a2, void** a3, unsigned int* a4, void const* a5, void* a6)
{
    FUN_14260b3b0::Stack16 s;
    return new (DAT_1465a34b8(0x23628)) FUN_14260b3b0::Obj(
        a1, *a2, *a3, *a4, (memcpy(&s, a5, 16), &s), a6);
}
}   // namespace f4m_142608f80
