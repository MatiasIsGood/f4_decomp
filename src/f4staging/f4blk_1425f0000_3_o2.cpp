// src/f4staging/f4blk_1425f0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <algorithm>
#include <vector>
#include <xutility>

// @f4 0x1425f3040
namespace f4m_1425f3040 {
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(void* module);

struct LoadedModule {
    void* handle;
};

extern void (*DAT_1465a34c0)(LoadedModule* module);  // the matching release function

// FUN_1425f3040: unloads a loaded module and releases its record.  src: reasoned name (placeholder kept)
void FUN_1425f3040(void* unused, LoadedModule* module)
{
    if (module) {
        FreeLibrary(module->handle);
        DAT_1465a34c0(module);
    }
}
}   // namespace f4m_1425f3040

// @f4 0x1425f30f0
namespace f4m_1425f30f0 {
struct CallbackWrapper
{
    const void* dispatch;
};

extern const void* DAT_143038348[];
void FUN_140003110(void* storage);

CallbackWrapper* FUN_1425f30f0(CallbackWrapper* callback, uint32_t deletionFlags)
{
    callback->dispatch = DAT_143038348;
    if (deletionFlags & 1)
        FUN_140003110(callback);
    return callback;
}
}   // namespace f4m_1425f30f0

// @f4 0x1425f3120
namespace f4m_1425f3120 {
void FUN_140003110(void *object);

extern void *DAT_143038348;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_1425f3120(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_143038348;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_1425f3120

// @f4 0x1425f3150
namespace f4m_1425f3150 {
extern const void* const DAT_143038348[];
void FUN_140003110(void* storage);

// src: RTTI BnetCallerVoidCdeclBnetNetworkLoopBnetNetworkLoop; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallerVoidCdeclBnetNetworkLoopBnetNetworkLoop(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_1425f3150

// @f4 0x1425f3180
namespace f4m_1425f3180 {
void FUN_1425f1f30(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1425f3180(void* apArg1, int apArg2)
{
    FUN_1425f1f30(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1425f3180

// @f4 0x1425f31b0
namespace f4m_1425f31b0 {
namespace bnet
{
    class ConfigurationEntry;

    namespace _impl
    {
        template<class Entry> class OneToManyObserver;
    }
}

typedef bnet::_impl::OneToManyObserver<bnet::ConfigurationEntry> ConfigurationObserver;

void FUN_1425f1f30(ConfigurationObserver* observer);
void FUN_140003110(void* storage);

ConfigurationObserver* FUN_1425f31b0(ConfigurationObserver* observer, uint32_t flags)
{
    FUN_1425f1f30(observer);
    if (flags & 1)
    {
        FUN_140003110(observer);
    }
    return observer;
}
}   // namespace f4m_1425f31b0

// @f4 0x1425f31e0
namespace f4m_1425f31e0 {
extern "C" void FUN_140003110(void* ptr);

struct Cls_1425f31e0 {
    void* unk00;
    void (*unk08)(void*);
};

extern "C" Cls_1425f31e0* FUN_1425f31e0(Cls_1425f31e0* self, uint32_t flags)
{
    void (*fn)(void*) = self->unk08;
    if (fn != nullptr) {
        fn(self->unk00);
    }
    self->unk00 = nullptr;
    if (flags & 1) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1425f31e0

// @f4 0x1425f3220
namespace f4m_1425f3220 {
struct DispatchReleaser1425f3220 { const void* dispatch; };
extern const char DAT_14304caa8[];
void FUN_140003110(DispatchReleaser1425f3220* self);

DispatchReleaser1425f3220* FUN_1425f3220(DispatchReleaser1425f3220* self, uint32_t flags)
{
    self->dispatch = DAT_14304caa8;
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1425f3220

// @f4 0x1425f3250
namespace f4m_1425f3250 {
struct DispatchReleaser1425f3250 { const void* dispatch; };
extern const char DAT_14304caa8[];
void FUN_140003110(DispatchReleaser1425f3250* self);

DispatchReleaser1425f3250* FUN_1425f3250(DispatchReleaser1425f3250* self, uint32_t flags)
{
    self->dispatch = DAT_14304caa8;
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1425f3250

// @f4 0x1425f3280
namespace f4m_1425f3280 {
struct DispatchReleaser1425f3280 { const void* dispatch; };
extern const char DAT_14304caa8[];
void FUN_140003110(DispatchReleaser1425f3280* self);

DispatchReleaser1425f3280* FUN_1425f3280(DispatchReleaser1425f3280* self, uint32_t flags)
{
    self->dispatch = DAT_14304caa8;
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1425f3280

// @f4 0x1425f32b0
namespace f4m_1425f32b0 {
struct DispatchReleaser1425f32b0 { const void* dispatch; };
extern const char DAT_14304caa8[];
void FUN_140003110(DispatchReleaser1425f32b0* self);

DispatchReleaser1425f32b0* FUN_1425f32b0(DispatchReleaser1425f32b0* self, uint32_t flags)
{
    self->dispatch = DAT_14304caa8;
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1425f32b0

// @f4 0x1425f32e0
namespace f4m_1425f32e0 {
struct DispatchReleaser1425f32e0 { const void* dispatch; };
extern const char DAT_14304caf8[];
void FUN_140003110(DispatchReleaser1425f32e0* self);

DispatchReleaser1425f32e0* FUN_1425f32e0(DispatchReleaser1425f32e0* self, uint32_t flags)
{
    self->dispatch = DAT_14304caf8;
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1425f32e0

// @f4 0x1425f3310
namespace f4m_1425f3310 {
struct DispatchReleaser1425f3310 { const void* dispatch; };
extern const char DAT_14304cb18[];
void FUN_140003110(DispatchReleaser1425f3310* self);

DispatchReleaser1425f3310* FUN_1425f3310(DispatchReleaser1425f3310* self, uint32_t flags)
{
    self->dispatch = DAT_14304cb18;
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1425f3310

// @f4 0x1425f3340
namespace f4m_1425f3340 {
void FUN_1425f22b0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1425f3340(void* apArg1, int apArg2)
{
    FUN_1425f22b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1425f3340

// @f4 0x1425f3370
namespace f4m_1425f3370 {
void FUN_1425ed7e0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1425f3370(void* apArg1, int apArg2)
{
    FUN_1425ed7e0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1425f3370

// @f4 0x1425f33a0
namespace f4m_1425f33a0 {
struct DispatchReleaser1425f33a0 { const void* dispatch; };
extern const char DAT_14304caa8[];
void FUN_140003110(DispatchReleaser1425f33a0* self);

DispatchReleaser1425f33a0* FUN_1425f33a0(DispatchReleaser1425f33a0* self, uint32_t flags)
{
    self->dispatch = DAT_14304caa8;
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1425f33a0

// @f4 0x1425f33d0
namespace f4m_1425f33d0 {
// The CRT exception destructor's import slot.  src: symbol (__imp_??1exception@std@@UEAA@XZ)
extern "C" void* DAT_142c17b10;

// Returns the block to the engine heap.  src: symbol (?FreeDefaultAlignedAllocation@@YAXPEAX@Z)
void FreeDefaultAlignedAllocation(void* aBlock);

// Destroys the base sub-object and frees the block when the flag asks for it.
// src: reasoned name
void* FUN_1425f33d0(void* self, unsigned int aFlags)
{
    ((void (*)(void*))DAT_142c17b10)(self);
    if (aFlags & 1)
        FreeDefaultAlignedAllocation(self);
    return self;
}
}   // namespace f4m_1425f33d0

// @f4 0x1425f3400
namespace f4m_1425f3400 {
struct LockState_1425f3400
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void FUN_1425ddfd0(void* apLock);
void FUN_1425ddfe0(void* apLock);

struct ScopedLock_1425f3400
{
    LockState_1425f3400* pLock;

    ScopedLock_1425f3400(LockState_1425f3400* apLock) : pLock(apLock)
    {
        if (pLock)
            FUN_1425ddfd0(&pLock->unk10);
    }

    ~ScopedLock_1425f3400()
    {
        if (pLock)
            FUN_1425ddfe0(&pLock->unk10);
    }
};

struct Holder_1425f3400;

void FUN_1425f6a00(Holder_1425f3400* holder, uint64_t growBy);
void FUN_1425f3bf0(Holder_1425f3400* holder, uint64_t newCount);
void FUN_1425f81f0(Holder_1425f3400* holder, void* const* value);

struct Holder_1425f3400
{
    void** first;
    void** last;
    void** capacityEnd;
    uint64_t count;
    void* inlineSlots[10];

    bool IsHeap() const { return first != last; }

    void** Begin() { return IsHeap() ? first : inlineSlots; }
    void** End() { return IsHeap() ? (first + count) : (inlineSlots + count); }

    uint64_t Capacity() const
    {
        return IsHeap() ? static_cast<uint64_t>(capacityEnd - first) : 10;
    }

    static void Construct(void** dst, void* const& src)
    {
        if (dst)
            *dst = src;
    }
};

struct Container_1425f3400
{
    uint64_t unk00;
    Holder_1425f3400 holder;
    LockState_1425f3400* lock;
};

void FUN_1425f3400(Container_1425f3400* container, void* value)
{
    void* item = value;
    ScopedLock_1425f3400 guard(container->lock);

    Holder_1425f3400& holder = container->holder;
    struct EndRef { void** p; void* dummy; };
    void** it = holder.Begin();
    EndRef end = { holder.End(), 0 };
    for (; it != end.p; ++it)
    {
        if (*it == item)
            return;
    }

    if (holder.IsHeap())
    {
        if (&value < holder.last && holder.first <= &value)
        {
            uint64_t index = &value - holder.first;
            if (holder.last == holder.capacityEnd)
                FUN_1425f6a00(&holder, 1);
            Holder_1425f3400::Construct(holder.last, holder.first[index]);
            ++holder.last;
        }
        else
        {
            if (holder.last == holder.capacityEnd)
                FUN_1425f6a00(&holder, 1);
            Holder_1425f3400::Construct(holder.last, item);
            ++holder.last;
        }
        holder.count = holder.last - holder.first;
    }
    else
    {
        Holder_1425f3400* h2 = &container->holder;
        uint64_t newCount = h2->count + 1;
        uint64_t capacity = (h2->first != h2->last) ? (uint64_t)(h2->capacityEnd - h2->first) : 10;
        if (newCount > capacity)
        {
            FUN_1425f3bf0(&holder, newCount);
            FUN_1425f81f0(&holder, &value);
            holder.count = holder.last - holder.first;
        }
        else
        {
            Holder_1425f3400::Construct(&holder.inlineSlots[newCount - 1], item);
            ++holder.count;
        }
    }
}
}   // namespace f4m_1425f3400

// @f4 0x1425f35b0
namespace f4m_1425f35b0 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
size_t FUN_14259b740(const char* str);
void FUN_14257a330(void* self, const char* src, size_t count);
}

void FUN_1425f35b0(void* self, const char* src) {
    if (!src) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = FUN_14259b740(src);
    FUN_14257a330(self, src, len);
}
}   // namespace f4m_1425f35b0

// @f4 0x1425f3620
namespace f4m_1425f3620 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
size_t FUN_14259b740(const char* str);
void FUN_1425f3690(void* self, const char* src, size_t count);
}

void FUN_1425f3620(void* self, const char* src) {
    if (!src) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = FUN_14259b740(src);
    FUN_1425f3690(self, src, len);
}
}   // namespace f4m_1425f3620

// @f4 0x1425f3690
namespace f4m_1425f3690 {
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern const char DAT_1430383c0;

extern void FUN_142577820(int aLevel, const char* aCategory, const char* aMessage);

struct FixedString {
    size_t reserved;
    size_t length;
    char buffer[0x100];
};

void FUN_1425f3690(FixedString* self, const char* source, size_t count)
{
    if (source) {
        if (!count)
            return;

        if (self->length + count > 0x100) {
            if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
                FUN_142577820(4, &DAT_1430383c0, "Source is bigger than available space on buffer");
        }

        const size_t available = 0x100 - self->length;
        const size_t toCopy = std::min(available, count);
        memcpy(self->buffer + self->length, source, toCopy);
        self->length += toCopy;
        self->buffer[self->length] = 0;
    } else {
        if (count && DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
            FUN_142577820(4, &DAT_1430383c0, "Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1425f3690

// @f4 0x1425f37d0
namespace f4m_1425f37d0 {
struct UniquePtr
{
    uint64_t m_pObject;
    uint64_t m_pDeleter;
};

struct Local
{
    volatile uint32_t value;
    uint32_t a;
    uint64_t b;
};

struct Caller
{
    UniquePtr FUN_1425f37d0() const;
};

UniquePtr Caller::FUN_1425f37d0() const
{
    Local local;
    local.value = 0;

    UniquePtr result;
    result.m_pObject = 0;
    result.m_pDeleter = 0;
    return result;
}
}   // namespace f4m_1425f37d0

// @f4 0x1425f37f0
namespace f4m_1425f37f0 {
// Does nothing (an empty override or callback).
void FUN_1425f37f0()
{
}
}   // namespace f4m_1425f37f0

// @f4 0x1425f3800
namespace f4m_1425f3800 {
// Does nothing (an empty override or callback).
void FUN_1425f3800()
{
}
}   // namespace f4m_1425f3800

// @f4 0x1425f3810
namespace f4m_1425f3810 {
struct Caller {
  void *unk00;
  void (*callback)(void *context);
  void *context;
};

void FUN_1425f3810(Caller *caller) { caller->callback(caller->context); }
}   // namespace f4m_1425f3810

// @f4 0x1425f3820
namespace f4m_1425f3820 {
// A pending value: a handle, a length and an inline byte buffer.
struct PendingResult {
    void* handle;
    uint64_t field_08;
    uint64_t length;
    uint8_t buffer;
};

struct ResultText {
    uint64_t field_00;
    uint64_t length;
    uint8_t terminator;
};

struct ResultTarget {
    virtual ~ResultTarget();
    virtual void Release();

    uint64_t field_08;
    uint8_t ready;
    void* handle;
    ResultText text;
    uint8_t field_38[0xF8];
    void* sourceHandle;
};

struct ResultOwner {
    ResultTarget* target;
};

void FUN_14257a330(ResultText* text, uint8_t* buffer, uint64_t length);

void FUN_1425f3820(ResultOwner* owner, PendingResult* result)
{
    if (owner->target) {
        owner->target->sourceHandle = result->handle;
        ResultTarget* target = owner->target;
        target->ready = 1;
        target->handle = result->handle;
        ResultText* text = &target->text;
        text->length = 0;
        text->terminator = 0;
        FUN_14257a330(text, &result->buffer, result->length);
        result->length = 0;
        result->buffer = 0;
        owner->target->Release();
    }
}
}   // namespace f4m_1425f3820

// @f4 0x1425f3a20
namespace f4m_1425f3a20 {
class CallbackWrapper_1425f3a20;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1425f3a20Ptr
{
public:
    ~CallbackWrapper_1425f3a20Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1425f3a20* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425f3a20*);
};

CallbackWrapper_1425f3a20Ptr FUN_1425ee200(const CallbackWrapper_1425f3a20& source);
FUN_142590ef0 FUN_1425eed20(CallbackWrapper_1425f3a20Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425f3a20.
class CallbackWrapper_1425f3a20
{
public:
    virtual FUN_142590ef0 Clone() const;
};

// src: PDB 1.10.155 0x1425f3a20
FUN_142590ef0 CallbackWrapper_1425f3a20::Clone() const
{
    return FUN_1425eed20(FUN_1425ee200(*this));
}
}   // namespace f4m_1425f3a20

// @f4 0x1425f3a80
namespace f4m_1425f3a80 {
class CallbackWrapper_1425f3a80;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1425f3a80Ptr
{
public:
    ~CallbackWrapper_1425f3a80Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1425f3a80* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425f3a80*);
};

CallbackWrapper_1425f3a80Ptr FUN_1425ee370(const CallbackWrapper_1425f3a80& source);
FUN_142590ef0 FUN_1425eed80(CallbackWrapper_1425f3a80Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425f3a80.
class CallbackWrapper_1425f3a80
{
public:
    virtual FUN_142590ef0 Clone() const;
};

// src: PDB 1.10.155 0x1425f3a80
FUN_142590ef0 CallbackWrapper_1425f3a80::Clone() const
{
    return FUN_1425eed80(FUN_1425ee370(*this));
}
}   // namespace f4m_1425f3a80

// @f4 0x1425f3ae0
namespace f4m_1425f3ae0 {
extern "C" __declspec(dllimport) int __stdcall WSACleanup();

// Reasoned: shuts down sockets if they were started.
struct FUN_1425f3ae0_Network
{
    int32_t FUN_1425f3ae0();

    bool started; // 0x00
};

int32_t FUN_1425f3ae0_Network::FUN_1425f3ae0()
{
    if (started)
    {
        WSACleanup();
        started = false;
    }
    return 0;
}
}   // namespace f4m_1425f3ae0

// @f4 0x1425f3b00
namespace f4m_1425f3b00 {
struct _1425f3b00_Holder {
    uint32_t* myfirst;
    uint32_t* mylast;
    uint32_t* myend;
    size_t count;
    uint32_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall FUN_1425c2090(_1425f3b00_Holder* self, size_t n);
extern "C" void __fastcall FUN_1425c2130(_1425f3b00_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _1425f3b00_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x3fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1425c2090(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint32_t* ptr = &items[i];
        uint32_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                FUN_1425c2130(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                FUN_1425c2130(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace f4m_1425f3b00

// @f4 0x1425f3bf0
namespace f4m_1425f3bf0 {
struct _1425f3bf0_Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall FUN_1425f6710(_1425f3bf0_Holder* self, size_t n);
extern "C" void __fastcall FUN_1425f6a00(_1425f3bf0_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _1425f3bf0_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1425f6710(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                FUN_1425f6a00(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                FUN_1425f6a00(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace f4m_1425f3bf0

// @f4 0x1425f3ce0
namespace f4m_1425f3ce0 {
struct VectorEntry
{
    uint8_t storage[0x118];
};

struct EntryVector
{
    VectorEntry* begin;
    VectorEntry* end;
    VectorEntry* capacityEnd;
};

struct EntryBatch
{
    EntryVector output;
    size_t pendingCount;
    const VectorEntry* Pending() const
    {
        return reinterpret_cast<const VectorEntry*>(this + 1);
    }
};

void FUN_1425f6880(EntryVector* vector, size_t capacity);
void FUN_1425f8310(EntryVector* vector, const VectorEntry& value);

void FUN_1425f3ce0(EntryBatch* batch, size_t capacity)
{
    EntryVector& output = batch->output;
    if (static_cast<size_t>(output.capacityEnd - output.begin) < capacity)
    {
        if (capacity > SIZE_MAX / sizeof(VectorEntry))
        {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1425f6880(&output, capacity);
    }

    for (size_t index = 0; index < batch->pendingCount; ++index)
    {
        FUN_1425f8310(&output, batch->Pending()[index]);
    }
}
}   // namespace f4m_1425f3ce0

// @f4 0x1425f3d80
namespace f4m_1425f3d80 {
extern const char DAT_142c67f50[];  // "vector<T> too long"

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char* message);
}

// Storage layout of bnet::_impl::FixedVector<unsigned __int64,4,1,StdAllocator<unsigned __int64> > (src: PDB 1.10.155)
struct FixedVectorU64
{
    unsigned __int64* first;            // 0x00
    unsigned __int64* lastElt;          // 0x08
    unsigned __int64* storageEnd;       // 0x10
    size_t staticCount;                 // 0x18
    unsigned __int64 staticData[4];     // 0x20
};

extern "C" void FUN_1425f6940(FixedVectorU64* self, size_t n);  // _Reallocate  // src: PDB 1.10.155
extern "C" void FUN_1425f6bc0(FixedVectorU64* self, size_t n);  // _Reserve     // src: PDB 1.10.155

// CopyStaticToDynamic (src: PDB 1.10.155)
void FUN_1425f3d80(FixedVectorU64* self, size_t n)
{
    if ((size_t)(self->storageEnd - self->first) < n)
    {
        if (n > 0x1FFFFFFFFFFFFFFFULL)
            std::_Xlength_error(DAT_142c67f50);
        FUN_1425f6940(self, n);
    }

    for (size_t i = 0; i < self->staticCount; ++i)
    {
        unsigned __int64* staticPtr = self->staticData + i;
        unsigned __int64* lastPtr = self->lastElt;
        if (staticPtr < lastPtr && self->first <= staticPtr)
        {
            size_t index = staticPtr - self->first;
            if (lastPtr == self->storageEnd)
                FUN_1425f6bc0(self, 1);
            if (self->lastElt != nullptr)
                *self->lastElt = self->first[index];
        }
        else
        {
            if (lastPtr == self->storageEnd)
                FUN_1425f6bc0(self, 1);
            if (self->lastElt != nullptr)
                *self->lastElt = *staticPtr;
        }
        ++self->lastElt;
    }
}
}   // namespace f4m_1425f3d80

// @f4 0x1425f3e70
namespace f4m_1425f3e70 {
class LargeArrayElement
{
public:
    virtual ~LargeArrayElement();
    char data[0xd588];
};

extern void (*DAT_1465a34c0)(void* block);

// src: reasoned name (destroys each element in place, then frees the block)
void LargeArray_DestroyAndFree(void* owner, LargeArrayElement* elements, size_t count)
{
    if (count) {
        LargeArrayElement* element = elements;
        size_t remaining = count;
        do {
            if (element)
                element->~LargeArrayElement();
            ++element;
        } while (--remaining);
    }
    DAT_1465a34c0(elements);
}
}   // namespace f4m_1425f3e70

// @f4 0x1425f3ed0
namespace f4m_1425f3ed0 {
extern "C" void FUN_1425ed7e0(void* self);
extern "C" void* DAT_1465a34c0;

extern "C" void FUN_1425f3ed0(void* a, void* b, uint64_t count)
{
    if (count != 0) {
        uint8_t* p = static_cast<uint8_t*>(b);
        do {
            if (p != nullptr) {
                FUN_1425ed7e0(p);
            }
            p += 0x20;
            --count;
        } while (count != 0);
    }
    void (*fn)(void*) = reinterpret_cast<void (*)(void*)>(DAT_1465a34c0);
    fn(b);
}
}   // namespace f4m_1425f3ed0

// @f4 0x1425f3f30
namespace f4m_1425f3f30 {
extern "C" void FUN_1425ddfd0(void* self);
extern "C" void FUN_1425ddfe0(void* self);
extern "C" void FUN_1425f4010(void* self, void* arg);

extern "C" void FUN_1425f3f30(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_1425ddfd0(p + 0x10);
    FUN_1425ddfd0(p + 0x50);
    int64_t index = *reinterpret_cast<int32_t*>(p + 8);
    FUN_1425f4010(p + 0x10 + (index << 6), arg);
    FUN_1425ddfe0(p + 0x50);
    FUN_1425ddfe0(p + 0x10);
}
}   // namespace f4m_1425f3f30

// @f4 0x1425f3fa0
namespace f4m_1425f3fa0 {
// src: reasoned (a 64-byte lockable slot)
struct Slot_1425f3fa0
{
    uint8_t data[0x40];
};

void FUN_1425ddfd0(Slot_1425f3fa0* slot);                // lock
void FUN_1425ddfe0(Slot_1425f3fa0* slot);                // unlock
void FUN_1425f40b0(Slot_1425f3fa0* slot, void* job);     // pushes the job

// src: RTTI (bnet::ProducerConsumerQueue<bnet::UniquePtr<bnet::Job>, ThreadSafe>)
struct ProducerConsumerQueue_1425f3fa0
{
    void FUN_1425f3fa0(void* job);

    void*          vtable;
    int32_t        current;  // 0x08
    uint32_t       unk0C;
    Slot_1425f3fa0 slots[2]; // 0x10
};

// Virtual slot 3: pushes the job into the current slot with both slots locked.
void ProducerConsumerQueue_1425f3fa0::FUN_1425f3fa0(void* job)
{
    FUN_1425ddfd0(&slots[0]);
    FUN_1425ddfd0(&slots[1]);
    FUN_1425f40b0(&slots[current], job);
    FUN_1425ddfe0(&slots[1]);
    FUN_1425ddfe0(&slots[0]);
}
}   // namespace f4m_1425f3fa0
