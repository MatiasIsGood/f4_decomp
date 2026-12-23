// src/f4staging/f4blk_1411d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x1411d50b0
namespace f4m_1411d50b0 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());
void FUN_142bed510();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray_1411d50b0 {
    SingletonArray_1411d50b0() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long DAT_145ada318;
extern uint32_t DAT_145ada340;
extern SingletonArray_1411d50b0 DAT_145ada320;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray_1411d50b0* GetSingletonArray_1411d50b0()
{
    long state = DAT_145ada318;
    if (state != 2) {
        state = _InterlockedCompareExchange(&DAT_145ada318, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = DAT_145ada318;
            } while (state == 1);
        }
    }
    if (!(DAT_145ada340 & 1)) {
        DAT_145ada340 |= 1;
        DAT_145ada320.SingletonArray_1411d50b0::SingletonArray_1411d50b0();
        FUN_142936bcc(FUN_142bed510);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145ada318 = 2;
    }
    return &DAT_145ada320;
}
}   // namespace f4m_1411d50b0

// @f4 0x1411d5210
namespace f4m_1411d5210 {
struct RefTarget;
struct Holder {
    RefTarget* target;
};

extern "C" void* DAT_145a5c770;
extern "C" bool FUN_1411de900(void* a1, void* a2, RefTarget** a3);
extern "C" long _InterlockedIncrement(volatile long* addend);
extern "C" long _InterlockedDecrement(volatile long* addend);

struct RefTarget {
    volatile long refCount;   // +8 (vtable pointer is implicit at +0)
    virtual void Release(int destroy) = 0;
};

struct RefPtr {
    RefTarget* ptr;
    RefPtr(RefTarget* p);
    ~RefPtr();
};

inline RefPtr::RefPtr(RefTarget* p) : ptr(p)
{
    if (ptr)
        _InterlockedIncrement(&ptr->refCount);
}

inline RefPtr::~RefPtr()
{
    RefTarget* p = ptr;
    if (p) {
        if (_InterlockedDecrement(&p->refCount) == 0)
            p->Release(1);
    }
}

bool FUN_1411d5210(Holder* self, void* arg2)
{
    RefPtr tmp(self->target);
    bool result = FUN_1411de900(DAT_145a5c770, arg2, &tmp.ptr);
    return result;
}
}   // namespace f4m_1411d5210

// @f4 0x1411d5260
namespace f4m_1411d5260 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1411d5260(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 208);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1411d5260

// @f4 0x1411d52c0
namespace f4m_1411d52c0 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1411d52c0(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 152);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1411d52c0

// @f4 0x1411d5320
namespace f4m_1411d5320 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1411d5320(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1411d5320

// @f4 0x1411d5380
namespace f4m_1411d5380 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1411d5380(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 64);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1411d5380

// @f4 0x1411d5420
namespace f4m_1411d5420 {
extern "C" void FUN_1410c3af0(void* self);
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct Cls_1411d5420 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Buf_1411d5420 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t unk14;
};

extern "C" void FUN_1411d5420(Cls_1411d5420* self, Buf_1411d5420* buf)
{
    FUN_1410c3af0(&self->unk04);
    uint32_t value = self->unk08;
    uint32_t newCount = buf->unk14 + 4;
    if (newCount > buf->capacity) {
        FUN_140d0a110(buf, newCount);
    }
    uint32_t pos = buf->unk14;
    uint8_t* data = buf->data;
    *reinterpret_cast<uint32_t*>(data + pos) = value;
    buf->unk14 = newCount;
}
}   // namespace f4m_1411d5420

// @f4 0x1411d5480
namespace f4m_1411d5480 {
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
void FUN_1411bc6c0(void* element, void* arg);

// Resolves the source's element and forwards it.
void FUN_1411d5480(void* unused, LookupSource* source, void* arg)
{
    FUN_1411bc6c0(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace f4m_1411d5480

// @f4 0x1411d54a0
namespace f4m_1411d54a0 {
// Does nothing (an empty override or callback).
void FUN_1411d54a0()
{
}
}   // namespace f4m_1411d54a0

// @f4 0x1411d54b0
namespace f4m_1411d54b0 {
extern "C" void FUN_1410c3af0(void* self, void* src);
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct Cls_14115b450 {
    uint8_t unk00[0x08];
    void* data;
    uint32_t unk10;
    uint32_t size;
};

extern "C" void FUN_1411d54b0(void* self, Cls_14115b450* src, Cls_14115b450* dst)
{
    uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 0x120);
    uint8_t* base = static_cast<uint8_t*>(*reinterpret_cast<void**>(src)) + offset;
    FUN_1410c3af0(base + 4, dst);
    uint32_t value = *reinterpret_cast<uint32_t*>(base + 8);
    uint32_t newSize = dst->size + 4;
    if (newSize > dst->unk10) {
        FUN_140d0a110(dst, newSize);
    }
    uint32_t pos = dst->size;
    *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(dst->data) + pos) = value;
    dst->size = newSize;
}
}   // namespace f4m_1411d54b0

// @f4 0x1411d5510
namespace f4m_1411d5510 {
extern "C" void FUN_140e8f060(void* self, void* arg);
extern "C" void FUN_14108bbf0(void* self, void* arg);

extern "C" void FUN_1411d5510(void* self, void* arg2, void* arg3)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg2)));
    uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg2) + 0x120);
    uint8_t* obj = base + offset;
    FUN_140e8f060(obj + 4, arg3);
    FUN_140e8f060(obj + 0xC, arg3);
    void* value = *reinterpret_cast<void**>(obj + 0x18);
    FUN_14108bbf0(arg3, value);
}
}   // namespace f4m_1411d5510

// @f4 0x1411d5560
namespace f4m_1411d5560 {
extern "C" void FUN_140e8f060(void* self, void* arg);
extern "C" void FUN_14108bbf0(void* self, void* arg);

extern "C" void FUN_1411d5560(void* self, void* arg2, void* arg3)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg2)));
    uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg2) + 0x120);
    uint8_t* obj = base + offset;
    FUN_140e8f060(obj + 4, arg3);
    FUN_140e8f060(obj + 0xC, arg3);
    void* value = *reinterpret_cast<void**>(obj + 0x18);
    FUN_14108bbf0(arg3, value);
}
}   // namespace f4m_1411d5560

// @f4 0x1411d55b0
namespace f4m_1411d55b0 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void FUN_140e8f060(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void FUN_1411d55b0(Context* context, Blob* blob, Arg* arg)
{
    FUN_140e8f060(blob->base + blob->offset, arg);
}
}   // namespace f4m_1411d55b0

// @f4 0x1411d55d0
namespace f4m_1411d55d0 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void FUN_1411c09f0(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void FUN_1411d55d0(Context* context, Blob* blob, Arg* arg)
{
    FUN_1411c09f0(blob->base + blob->offset, arg);
}
}   // namespace f4m_1411d55d0

// @f4 0x1411d55f0
namespace f4m_1411d55f0 {
// Does nothing (an empty override or callback).
void FUN_1411d55f0()
{
}
}   // namespace f4m_1411d55f0

// @f4 0x1411d5600
namespace f4m_1411d5600 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void FUN_1411bd490(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void FUN_1411d5600(Context* context, Blob* blob, Arg* arg)
{
    FUN_1411bd490(blob->base + blob->offset, arg);
}
}   // namespace f4m_1411d5600

// @f4 0x1411d5620
namespace f4m_1411d5620 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void FUN_1411bd490(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void FUN_1411d5620(Context* context, Blob* blob, Arg* arg)
{
    FUN_1411bd490(blob->base + blob->offset, arg);
}
}   // namespace f4m_1411d5620

// @f4 0x1411d5640
namespace f4m_1411d5640 {
// src: RTTI (class key)
class BGSSaveGameBuffer {
};

// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)
class BGSLoadGameBuffer;

// class key unknown (no RTTI)
class AITimer {
public:
    // AITimer::SaveGame  // src: modding community (Buffout 4 PDB)
    void FUN_140e8f060(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// src: RTTI (class key)
class CombatObject;
// class key unknown (no RTTI)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void FUN_14108bbf0(BGSSaveGameBuffer* buffer, CombatObject* object);
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorCoverPairedRush {
public:
    CombatObject* combatObject00;
    AITimer aiTimer08;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorCoverPairedRush's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorCoverPairedRush* object = thread->GetObject<CombatBehaviorCoverPairedRush>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::FUN_14108bbf0(buffer, object->combatObject00);
    object->aiTimer08.FUN_140e8f060(buffer);
}
}   // namespace f4m_1411d5640

// @f4 0x1411d5680
namespace f4m_1411d5680 {
// src: RTTI (class key)
class BGSSaveGameBuffer {
};

// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)
class BGSLoadGameBuffer;

// class key unknown (no RTTI)
class AITimer {
public:
    // AITimer::SaveGame  // src: modding community (Buffout 4 PDB)
    void FUN_140e8f060(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// src: RTTI (class key)
class CombatObject;
// class key unknown (no RTTI)
class CombatObjectSaveLoadManager;
// class key unknown (no RTTI)
class CombatObjectSharedSaveLoadManager;
// src: RTTI (class key)
class CombatSharedObject;

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void FUN_14108bbf0(BGSSaveGameBuffer* buffer, CombatObject* object);
};

template <>
class CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatSharedObject,CombatObjectSharedSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void FUN_14108bd10(BGSSaveGameBuffer* buffer, CombatSharedObject* object);
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorCoverRush {
public:
    CombatObject* combatObject00;
    CombatSharedObject* combatSharedObject08;
    AITimer aiTimer10;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorCoverRush's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorCoverRush* object = thread->GetObject<CombatBehaviorCoverRush>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::FUN_14108bbf0(buffer, object->combatObject00);
    CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::FUN_14108bd10(buffer, object->combatSharedObject08);
    object->aiTimer10.FUN_140e8f060(buffer);
}
}   // namespace f4m_1411d5680

// @f4 0x1411d56d0
namespace f4m_1411d56d0 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void FUN_1411bd490(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void FUN_1411d56d0(Context* context, Blob* blob, Arg* arg)
{
    FUN_1411bd490(blob->base + blob->offset, arg);
}
}   // namespace f4m_1411d56d0

// @f4 0x1411d56f0
namespace f4m_1411d56f0 {
// Does nothing (an empty override or callback).
void FUN_1411d56f0()
{
}
}   // namespace f4m_1411d56f0

// @f4 0x1411d5700
namespace f4m_1411d5700 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void FUN_1410c3700(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void FUN_1411d5700(Context* context, Blob* blob, Arg* arg)
{
    FUN_1410c3700(blob->base + blob->offset, arg);
}
}   // namespace f4m_1411d5700

// @f4 0x1411d5720
namespace f4m_1411d5720 {
extern "C" void FUN_140e8f060(void* self, void* arg);
extern "C" void FUN_14108bbf0(void* self, void* arg);

extern "C" void FUN_1411d5720(void* self, void* arg2, void* arg3)
{
    uint8_t* base = *reinterpret_cast<uint8_t**>(arg2);
    uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg2) + 0x120);
    uint8_t* obj = base + offset;

    FUN_140e8f060(obj + 0x18, arg3);
    FUN_14108bbf0(arg3, *reinterpret_cast<void**>(obj + 0x10));
    FUN_14108bbf0(arg3, *reinterpret_cast<void**>(obj + 0x8));
}
}   // namespace f4m_1411d5720

// @f4 0x1411d5770
namespace f4m_1411d5770 {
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
void FUN_1411d5770(Holder* holder)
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
}   // namespace f4m_1411d5770

// @f4 0x1411d5890
namespace f4m_1411d5890 {
extern "C" {
void FUN_14087bfb0(void* p, void* arg);
void FUN_1411d57d0(void* p, void* arg);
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

void FUN_1411d5890(uint8_t* self, void* arg)
{
    FUN_14087bfb0(self, arg);
    FUN_1411d57d0(self + 208, arg);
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
}   // namespace f4m_1411d5890

// @f4 0x1411d5960
namespace f4m_1411d5960 {
extern "C" {
void FUN_14087c1b0(void* p, void* arg);
void FUN_1411d57d0(void* p, void* arg);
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

void FUN_1411d5960(uint8_t* self, void* arg)
{
    FUN_14087c1b0(self, arg);
    FUN_1411d57d0(self + 152, arg);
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
}   // namespace f4m_1411d5960

// @f4 0x1411d5a30
namespace f4m_1411d5a30 {
// The covered combat path's save step: writes the path's own data, then the
// destination block, and for pathing format 8 also hands the pathing object
// that belongs to this path to a save-game stream wrapper.
// src: RTTI (?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindFlankCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@,
// virtual function slot 3; slot 4 is the matching load).

class BSPathingStreamWrite;

// The destination block at +0x78 of the path.
// src: RTTI (the class's third template argument, CombatPathDestinationNone)
struct CombatPathDestination {
    void* target;       // +0x00 ref-counted target the destination save hands to the stream
    void* unk08;        // +0x08
    uint64_t unk10;     // +0x10
    float unk18;        // +0x18 written to the stream directly
    uint64_t unk20;     // +0x20 sub-object with its own save
};

// A stream writer that also remembers the write stream it serialises into.
// src: RTTI (??_7PathingStreamSaveGame@@6B@ over ??_7BSPathingStreamWrite@@6B@)
struct PathingStreamSaveGame {
    void** vtable;      // +0x00 ??_7PathingStreamSaveGame@@6B@
    void* stream;       // +0x08 the BSPathingStreamWrite it was made from
};

// A ref-counted pathing object held by the pathing manager.
// src: reasoned (the object the manager keeps per combat path)
struct PathingObject {
    long refCount;      // +0x00

    void Release();
};

void FUN_14249c4f0(PathingObject* object);
void FUN_141b0f450(void* manager, uint32_t* state);
void FUN_141b0f2e0(void* manager, void* object, bool aligned);

extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;

// Drops one reference and frees the object with the heap guard once the count
// reaches zero.  src: reasoned (the release the neighbouring pathing code performs)
inline void PathingObject::Release()
{
    if (_InterlockedDecrement(&refCount) == 0) {
        FUN_14249c4f0(this);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
}

// The covered combat path.  src: RTTI (??_7?$CombatPathT@VCombatCoveredPath@@...@@6B@)
class CombatPathT {
public:
    void Save(BSPathingStreamWrite* stream);

private:
    void* vtable;                       // +0x00
    uint64_t unk08;                     // +0x08
    uint32_t unk10;                     // +0x10
    uint32_t unk14;                     // +0x14
    uint32_t unk18;                     // +0x18
    uint32_t unk1C;                     // +0x1C
    void* unk20;                        // +0x20
    uint64_t unk28;                     // +0x28
    void* unk30;                        // +0x30
    uint64_t unk38;                     // +0x38
    uint32_t mode;                      // +0x40 the path state; 8 asks for the pathing object
    uint32_t unk44;                     // +0x44
    void* unk48;                        // +0x48
    void* unk50;                        // +0x50
    void* unk58;                        // +0x58
    void* unk60;                        // +0x60
    void* unk68;                        // +0x68
    uint64_t unk70;                     // +0x70
    CombatPathDestination destination;  // +0x78
};

void FUN_1408abc70(CombatPathT* path, BSPathingStreamWrite* stream);
void FUN_1411d57d0(CombatPathDestination* destination, BSPathingStreamWrite* stream);
void FUN_140f3fe10(PathingStreamSaveGame* saveGame, BSPathingStreamWrite* stream);
void FUN_140f3fe30(PathingStreamSaveGame* saveGame);
bool FUN_1411decc0(void* manager, CombatPathT* path, PathingObject** object);

// The pathing manager.
extern void* DAT_145a5c770;

typedef void (*PathingSaveGameWrite)(PathingStreamSaveGame* saveGame, PathingObject** object);

void CombatPathT::Save(BSPathingStreamWrite* stream)
{
    FUN_1408abc70(this, stream);
    FUN_1411d57d0(&this->destination, stream);

    if (this->mode != 8)
        return;

    PathingStreamSaveGame saveGame;
    FUN_140f3fe10(&saveGame, stream);

    PathingObject* object = 0;
    FUN_1411decc0(DAT_145a5c770, this, &object);
    // Slot 13 (+0x68) of the save-game stream hands the pathing object to the stream.
    ((PathingSaveGameWrite)saveGame.vtable[13])(&saveGame, &object);

    if (object)
        object->Release();

    FUN_140f3fe30(&saveGame);
}
}   // namespace f4m_1411d5a30

// @f4 0x1411d5b00
namespace f4m_1411d5b00 {
extern "C" {
void FUN_1411dad90(void* p, void* arg);
void FUN_1411d57d0(void* p, void* arg);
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

void FUN_1411d5b00(uint8_t* self, void* arg)
{
    FUN_1411dad90(self, arg);
    FUN_1411d57d0(self + 64, arg);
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
}   // namespace f4m_1411d5b00

// @f4 0x1411d5bd0
namespace f4m_1411d5bd0 {
// src: PDB 1.10.155

class BGSSaveGameBuffer;
extern "C" void FUN_140d0a110(BGSSaveGameBuffer* buf, uint32_t req);
extern "C" void FUN_1411ee360(const void* self, BGSSaveGameBuffer* buf);
extern "C" void FUN_1410122a0(const void* goal, BGSSaveGameBuffer* buf);
extern "C" void FUN_1411ece80(const void* search, BGSSaveGameBuffer* buf);

class BGSSaveGameBuffer {
public:
    uint8_t unk00[0x08];
    uint8_t* data;
    uint32_t capacity;
    uint32_t pos;
    __forceinline void WriteFloat(float v) {
        uint32_t nextPos = pos + sizeof(float);
        if (nextPos > capacity) {
            FUN_140d0a110(this, nextPos);
        }
        *reinterpret_cast<float*>(data + pos) = v;
        pos = nextPos;
    }
};

class CombatPathingGoalPolicyFindFlankCover {
public:
    uint8_t base[0x10];
    float dist;
    uint32_t unk14;
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        FUN_1410122a0(base, buf);
        buf->WriteFloat(dist);
    }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t base[0x18];
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        FUN_1411ece80(base, buf);
    }
};

template <class GoalT, class SearchT>
class CombatPathingRequestGeneric {
public:
    uint8_t unk00[0x160];
    GoalT goalPolicy;
    SearchT searchPolicy;

    virtual void SaveGame_1411d5bd0(BGSSaveGameBuffer* buf) const;
};

template <>
void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::SaveGame_1411d5bd0(BGSSaveGameBuffer* buf) const {
    FUN_1411ee360(this, buf);
    goalPolicy.SaveGame(buf);
    searchPolicy.SaveGame(buf);
}
}   // namespace f4m_1411d5bd0

// @f4 0x1411d5c50
namespace f4m_1411d5c50 {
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

EntryList* FUN_1411d50b0(Owner* owner);
void* FUN_141b41fe0(void* object);
void FUN_140d09b30(Stream* stream, void* value, int flag);
uint32_t FUN_140d09c10(Stream* stream);
void FUN_140d09c70(Stream* stream, uint32_t count);
void FUN_140d09d80(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void FUN_1411d5c50(Owner* owner, Stream* stream)
{
    EntryList* list = FUN_1411d50b0(owner);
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
}   // namespace f4m_1411d5c50

// @f4 0x1411d5d10
namespace f4m_1411d5d10 {
uint64_t FUN_1411de7e0();
uint64_t FUN_140d0a110(uint64_t, uint32_t);

uint64_t FUN_1411d5d10(uint64_t arg1, uint64_t arg2)
{
    FUN_1411de7e0();
    const uint32_t value261 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    const uint32_t value291 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint32_t value351 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if (!((value291 + 4) <= value351)) {
        FUN_140d0a110(arg2, (value291 + 4));
    }
    const uint32_t value501 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint64_t value531 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(static_cast<uint64_t>(value501) + value531) = value261;
    *reinterpret_cast<uint32_t*>(arg2 + 0x14) = (value291 + 4);
    return value531;
}
}   // namespace f4m_1411d5d10

// @f4 0x1411d5d60
namespace f4m_1411d5d60 {
extern uint8_t DAT_145a5cfb4;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void StartedSearch();
    void FinishedSearch();
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(DAT_145a5cfb4), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t FUN_1411c7b40(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return FUN_1411c7b40(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (FUN_1411c7b40(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFindFlankCover {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1411d5d60
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
            if (bStarted) {
                this->pCoverSearch->StartedSearch();
            }
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING) {
        if (!spRequest->CheckSearchCompleted(this)) {
            eState = STATE_FAILED;
        }
        this->pCoverSearch->FinishedSearch();
    }
    return eState;
}
}   // namespace f4m_1411d5d60
