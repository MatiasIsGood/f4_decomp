// src/f4staging/f4blk_141130000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x141137030
namespace f4m_141137030 {
extern "C" void FUN_14108bbf0(void* self, void* ptr);
extern "C" void FUN_140e8f060(void* self, void* ptr);

struct Cls_141137030 {
    uint8_t unk00[0x120];
    uint32_t offset120;
};

extern "C" void FUN_141137030(Cls_141137030* self, void* arg2, void* arg3)
{
    uint8_t* base = *reinterpret_cast<uint8_t**>(arg2);
    uint8_t* p = base + *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg2) + 0x120);
    FUN_14108bbf0(arg3, *reinterpret_cast<void**>(p));
    FUN_14108bbf0(arg3, *reinterpret_cast<void**>(p + 8));
    FUN_14108bbf0(arg3, *reinterpret_cast<void**>(p + 0x10));
    FUN_140e8f060(p + 0x18, arg3);
}
}   // namespace f4m_141137030

// @f4 0x141137080
namespace f4m_141137080 {
extern "C" void FUN_14108bbf0(void* self, void* ptr);

struct Cls_141137080 {
    uint8_t unk00[0x120];
    uint32_t offset;
};

extern "C" void FUN_141137080(Cls_141137080* self, void* arg, void* out)
{
    uint8_t* base = *reinterpret_cast<uint8_t**>(arg);
    uint8_t* p = base + *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg) + 0x120);
    FUN_14108bbf0(out, *reinterpret_cast<void**>(p));
    FUN_14108bbf0(out, *reinterpret_cast<void**>(p + 8));
    FUN_14108bbf0(out, *reinterpret_cast<void**>(p + 0x10));
    FUN_14108bbf0(out, *reinterpret_cast<void**>(p + 0x18));
}
}   // namespace f4m_141137080

// @f4 0x1411370d0
namespace f4m_1411370d0 {
// src: reasoned layout from this function: the behavior stack (byte data; the frame offset at +0x120)
struct FrameSaveStack {
    uint8_t* data;          // 00
    uint8_t unk08[0x118];
    uint32_t frame;         // 120
};

// src: reasoned layout from this function: the current frame (two values saved in turn)
struct FrameSaveEntry {
    void* first;    // 00
    void* second;   // 08
};

class FrameSaveStream;
void FUN_14108bbf0(FrameSaveStream* stream, void* first);    // saves the frame's first value
void FUN_14108bbf0(FrameSaveStream* stream, void* second);   // saves the frame's second value

// src: the function's name is not known. Saves the current frame's two values to the stream in its third argument.
void FUN_1411370d0(void* owner, FrameSaveStack* stack, FrameSaveStream* stream)
{
    FrameSaveEntry* entry = reinterpret_cast<FrameSaveEntry*>(stack->data + stack->frame);
    FUN_14108bbf0(stream, entry->first);
    FUN_14108bbf0(stream, entry->second);
}
}   // namespace f4m_1411370d0

// @f4 0x141137110
namespace f4m_141137110 {
extern "C" void FUN_140e8f060(void* self, void* arg);
extern "C" void FUN_14108bbf0(void* self, void* arg);

extern "C" void FUN_141137110(void* self, void* arg2, void* arg3)
{
    uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg2) + 0x120);
    uint8_t* obj = reinterpret_cast<uint8_t*>(*reinterpret_cast<uint8_t**>(arg2)) + offset;
    FUN_140e8f060(obj + 8, arg3);
    FUN_14108bbf0(arg3, *reinterpret_cast<void**>(obj));
    FUN_14108bbf0(arg3, *reinterpret_cast<void**>(obj + 0x10));
}
}   // namespace f4m_141137110

// @f4 0x141137160
namespace f4m_141137160 {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void FUN_14116d020(void* element, void* arg);

// Resolves the source's element and forwards it.
void FUN_141137160(void* unused, LookupSource* source, void* arg)
{
    FUN_14116d020(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace f4m_141137160

// @f4 0x141137180
namespace f4m_141137180 {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void FUN_140f3fe10(Handler* handler);
void FUN_140f3fe30(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void FUN_141137180(Holder* holder)
{
    Handler handler;
    FUN_140f3fe10(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    FUN_140f3fe30(&handler);
}
}   // namespace f4m_141137180

// @f4 0x1411371e0
namespace f4m_1411371e0 {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void FUN_140f3fe10(Handler* handler);
void FUN_140f3fe30(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void FUN_1411371e0(Holder* holder)
{
    Handler handler;
    FUN_140f3fe10(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    FUN_140f3fe30(&handler);
}
}   // namespace f4m_1411371e0

// @f4 0x141137240
namespace f4m_141137240 {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void FUN_140f3fe10(Handler* handler);
void FUN_140f3fe30(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void FUN_141137240(Holder* holder)
{
    Handler handler;
    FUN_140f3fe10(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    FUN_140f3fe30(&handler);
}
}   // namespace f4m_141137240

// @f4 0x1411372a0
namespace f4m_1411372a0 {
struct RefObject_1411372a0
{
    virtual void Release(int flags) = 0;
    long refCount;                          
};

struct Local_1411372a0;

struct LocalVtable_1411372a0
{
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
    void (*unk60)(Local_1411372a0* self, RefObject_1411372a0** slot); 
};

struct Local_1411372a0
{
    LocalVtable_1411372a0* vtable;          
    uint64_t unk08;                         
};

struct Object_1411372a0
{
    RefObject_1411372a0* ptr;               
    uint64_t unk08;                         
    uint64_t unk10;                         
    uint64_t unk18;                         
    uint64_t unk20;                         
    uint64_t unk28;                         
    void* unk30;                            
    void* unk38;                            
    uint64_t unk40;                         
    uint64_t unk48;                         
    void* unk50;                            
    void* unk58;                            
};

void FUN_140f3fe10(Local_1411372a0* local);
void FUN_140f3fe30(Local_1411372a0* local);
void FUN_14108bbf0(void* context, void* value);
void FUN_1411ece80(void* field, void* context);

void FUN_1411372a0(Object_1411372a0* object, void* context)
{
    {
        Local_1411372a0 local;
        FUN_140f3fe10(&local);

        RefObject_1411372a0* slot = object->ptr;
        if (slot != 0)
            _InterlockedIncrement(&slot->refCount);

        local.vtable->unk60(&local, &slot);

        RefObject_1411372a0* released = slot;
        if (released != 0 && _InterlockedDecrement(&released->refCount) == 0)
            released->Release(1);

        FUN_140f3fe30(&local);
    }

    FUN_14108bbf0(context, object->unk30);
    FUN_1411ece80(&object->unk38, context);
    FUN_14108bbf0(context, object->unk58);
    return FUN_14108bbf0(context, object->unk50);
}
}   // namespace f4m_1411372a0

// @f4 0x141137490
namespace f4m_141137490 {
extern "C" {
void FUN_14087bfb0(void* p, void* arg);
void FUN_1411372a0(void* p, void* arg);
void FUN_1411de330(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_141137490(uint8_t* self, void* arg)
{
    FUN_14087bfb0(self, arg);
    FUN_1411372a0(self + 272, arg);
    FUN_1411de330(self + 208, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_141137490

// @f4 0x141137570
namespace f4m_141137570 {
extern "C" {
void FUN_14087bfb0(void* p, void* arg);
void FUN_141137340(void* p, void* arg);
void FUN_1411de330(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_141137570(uint8_t* self, void* arg)
{
    FUN_14087bfb0(self, arg);
    FUN_141137340(self + 272, arg);
    FUN_1411de330(self + 208, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_141137570

// @f4 0x141137650
namespace f4m_141137650 {
extern "C" {
void FUN_14087bfb0(void* p, void* arg);
void FUN_141137400(void* p, void* arg);
void FUN_1411dd550(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_141137650(uint8_t* self, void* arg)
{
    FUN_14087bfb0(self, arg);
    FUN_141137400(self + 208, arg);
    FUN_1411dd550(self + 280, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_141137650

// @f4 0x141137730
namespace f4m_141137730 {
extern "C" {
void FUN_14087c1b0(void* p, void* arg);
void FUN_1411372a0(void* p, void* arg);
void FUN_1411de330(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_141137730(uint8_t* self, void* arg)
{
    FUN_14087c1b0(self, arg);
    FUN_1411372a0(self + 216, arg);
    FUN_1411de330(self + 152, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_141137730

// @f4 0x141137810
namespace f4m_141137810 {
extern "C" {
void FUN_14087c1b0(void* p, void* arg);
void FUN_141137340(void* p, void* arg);
void FUN_1411de330(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_141137810(uint8_t* self, void* arg)
{
    FUN_14087c1b0(self, arg);
    FUN_141137340(self + 216, arg);
    FUN_1411de330(self + 152, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_141137810

// @f4 0x1411378f0
namespace f4m_1411378f0 {
extern "C" {
void FUN_14087c1b0(void* p, void* arg);
void FUN_141137400(void* p, void* arg);
void FUN_1411dd550(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_1411378f0(uint8_t* self, void* arg)
{
    FUN_14087c1b0(self, arg);
    FUN_141137400(self + 152, arg);
    FUN_1411dd550(self + 224, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_1411378f0

// @f4 0x1411379d0
namespace f4m_1411379d0 {
// src: RTTI. CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract,
// CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>::Save, virtual slot 3.
// Saves the path's state into a pathing stream.

void FUN_1408abc70(void* path, void* stream);
void FUN_1411372a0(void* coveredPath, void* stream);
void FUN_1411de330(void* request, void* stream);
void FUN_140f3fe10(void* writer, void* stream);
void FUN_140f3fe30(void* writer);
bool FUN_1411decc0(void* manager, void* path, void** result);
void FUN_14249c4f0(void* object);
void FUN_141b0f450(void* lock, void* flag);
void FUN_141b0f2e0(void* allocator, void* object, unsigned char freeFlags);

extern void* DAT_145a5c770;
extern int DAT_1438cce00;
extern char DAT_1438cc980[];

typedef volatile long AtomicRefCount;

struct WriterArea {
    void* vtable;
    void* stream;
};

// Stream writer with a vtable; the vtable slot used below writes an object reference into the stream.
class BSPathingStreamWrite {
public:
    virtual void streamOperation00() = 0;
    virtual void streamOperation01() = 0;
    virtual void streamOperation02() = 0;
    virtual void streamOperation03() = 0;
    virtual void streamOperation04() = 0;
    virtual void streamOperation05() = 0;
    virtual void streamOperation06() = 0;
    virtual void streamOperation07() = 0;
    virtual void streamOperation08() = 0;
    virtual void streamOperation09() = 0;
    virtual void streamOperation10() = 0;
    virtual void streamOperation11() = 0;
    virtual void streamOperation12() = 0;
    virtual void writeObject(void** result) = 0;
};

// The subset of the path layout this function touches.
class CombatPathTDistract {
public:
    char beforeState[0x40];
    uint32_t state;
    char beforeRequest[0x34];
    char request[0x40];
    char destination[0x40];

    void Save(BSPathingStreamWrite* stream);
};

void CombatPathTDistract::Save(BSPathingStreamWrite* stream) {
    FUN_1408abc70(this, stream);
    FUN_1411372a0(destination, stream);
    FUN_1411de330(request, stream);

    if (state != 8)
        return;

    WriterArea writerArea;
    FUN_140f3fe10(&writerArea, stream);

    void* result = nullptr;
    FUN_1411decc0(DAT_145a5c770, this, &result);
    reinterpret_cast<BSPathingStreamWrite*>(&writerArea)->writeObject(&result);

    void* object = result;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<AtomicRefCount*>(object)) == 0) {
            FUN_14249c4f0(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, object, 0);
        }
    }

    FUN_140f3fe30(&writerArea);
}
}   // namespace f4m_1411379d0

// @f4 0x141137aa0
namespace f4m_141137aa0 {
extern "C" {
void FUN_1408abc70(void* p, void* arg);
void FUN_141137340(void* p, void* arg);
void FUN_1411de330(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_141137aa0(uint8_t* self, void* arg)
{
    FUN_1408abc70(self, arg);
    FUN_141137340(self + 184, arg);
    FUN_1411de330(self + 120, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_141137aa0

// @f4 0x141137b70
namespace f4m_141137b70 {
extern "C" {
void FUN_1408abc70(void* p, void* arg);
void FUN_141137400(void* p, void* arg);
void FUN_1411dd550(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_141137b70(uint8_t* self, void* arg)
{
    FUN_1408abc70(self, arg);
    FUN_141137400(self + 120, arg);
    FUN_1411dd550(self + 192, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_141137b70

// @f4 0x141137c40
namespace f4m_141137c40 {
extern "C" {
void FUN_1411dad90(void* p, void* arg);
void FUN_1411372a0(void* p, void* arg);
void FUN_1411de330(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_141137c40(uint8_t* self, void* arg)
{
    FUN_1411dad90(self, arg);
    FUN_1411372a0(self + 128, arg);
    FUN_1411de330(self + 64, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_141137c40

// @f4 0x141137d10
namespace f4m_141137d10 {
extern "C" {
void FUN_1411dad90(void* p, void* arg);
void FUN_141137340(void* p, void* arg);
void FUN_1411de330(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_141137d10(uint8_t* self, void* arg)
{
    FUN_1411dad90(self, arg);
    FUN_141137340(self + 128, arg);
    FUN_1411de330(self + 64, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_141137d10

// @f4 0x141137de0
namespace f4m_141137de0 {
extern "C" {
void FUN_1411dad90(void* p, void* arg);
void FUN_141137400(void* p, void* arg);
void FUN_1411dd550(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_141137de0(uint8_t* self, void* arg)
{
    FUN_1411dad90(self, arg);
    FUN_141137400(self + 64, arg);
    FUN_1411dd550(self + 136, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_141137de0

// @f4 0x141137eb0
namespace f4m_141137eb0 {
struct Object;

struct Member198_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x190];
	unsigned __int64 u190;
	Member198_Object k198;
	unsigned __int64 u1b0;
	unsigned __int64 u1b8;
};

void FUN_1411ee360();
void FUN_14108bbf0(unsigned __int64, unsigned __int64);
void FUN_1411ece80(void*, unsigned __int64);

void FUN_141137eb0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1411ee360();
	FUN_14108bbf0(auiArg1, apThis->u190);
	FUN_1411ece80(&apThis->k198, auiArg1);
	FUN_14108bbf0(auiArg1, apThis->u1b8);
	FUN_14108bbf0(auiArg1, apThis->u1b0);
}
}   // namespace f4m_141137eb0

// @f4 0x141137f10
namespace f4m_141137f10 {
// src: PDB 1.10.155

class BGSSaveGameBuffer;
extern "C" void FUN_1411ee360(const void* self, BGSSaveGameBuffer* buf);
extern "C" void FUN_141096310(const void* goal, BGSSaveGameBuffer* buf);
extern "C" void FUN_14108bbf0(BGSSaveGameBuffer* buf, void* ptr);
extern "C" void FUN_1411ece80(const void* search, BGSSaveGameBuffer* buf);

class CombatPathingGoalPolicyFlank {
public:
    uint8_t base[0x30];
    void* obj;
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        FUN_141096310(base, buf);
        FUN_14108bbf0(buf, obj);
    }
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t base[0x18];
    void* obj1;
    void* obj2;
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        FUN_1411ece80(base, buf);
        FUN_14108bbf0(buf, obj2);
        FUN_14108bbf0(buf, obj1);
    }
};

template <class GoalT, class SearchT>
class CombatPathingRequestGeneric {
public:
    uint8_t unk00[0x160];
    GoalT goalPolicy;
    SearchT searchPolicy;

    virtual void SaveGame_141137f10(BGSSaveGameBuffer* buf) const;
};

template <>
void CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::SaveGame_141137f10(BGSSaveGameBuffer* buf) const {
    FUN_1411ee360(this, buf);
    goalPolicy.SaveGame(buf);
    searchPolicy.SaveGame(buf);
}
}   // namespace f4m_141137f10

// @f4 0x141137f90
namespace f4m_141137f90 {
struct Object;

struct Member168_Object
{
	char data[0x28];
};

struct Member190_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x168];
	Member168_Object k168;
	Member190_Object k190;
};

void FUN_1411ee360();
void FUN_14111c990(void*, unsigned __int64);
void FUN_1411ece80(void*, unsigned __int64);

void FUN_141137f90(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1411ee360();
	FUN_14111c990(&apThis->k168, auiArg1);
	FUN_1411ece80(&apThis->k190, auiArg1);
}
}   // namespace f4m_141137f90

// @f4 0x141137fd0
namespace f4m_141137fd0 {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* FUN_1411367e0(Owner* owner);
void* FUN_141b41fe0(void* object);
void FUN_140d09b30(Stream* stream, void* value, int flag);
uint32_t FUN_140d09c10(Stream* stream);
void FUN_140d09c70(Stream* stream, uint32_t count);
void FUN_140d09d80(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void FUN_141137fd0(Owner* owner, Stream* stream)
{
    EntryList* list = FUN_1411367e0(owner);
    FUN_140d09c70(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        FUN_140d09b30(stream, FUN_141b41fe0(&entry->field_08), 0);
        uint32_t mark = FUN_140d09c10(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        FUN_140d09d80(stream, stream->position - start, mark);
    }
}
}   // namespace f4m_141137fd0
