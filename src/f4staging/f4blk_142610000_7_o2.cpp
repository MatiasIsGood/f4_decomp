// src/f4staging/f4blk_142610000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include <intrin.h>
#include <utility>

// @f4 0x142617020
namespace f4m_142617020 {
void FUN_142616c70(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142617020(void* apArg1, int apArg2)
{
    FUN_142616c70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142617020

// @f4 0x142617050
namespace f4m_142617050 {
void FUN_1425e03b0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142617050(void* apArg1, int apArg2)
{
    FUN_1425e03b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142617050

// @f4 0x142617080
namespace f4m_142617080 {
// src: PC_PDB_2019 0x142617080

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_142617080 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_142617080> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_142617080::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_142617080

// @f4 0x1426170f0
namespace f4m_1426170f0 {
typedef void (*Callback)(uint8_t*, uint64_t, uint8_t*, uint64_t, uint8_t*);

struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012[6];
    uint64_t unknown018;
    uint8_t unknown020;
    uint8_t unknown021[0x427];
    uint8_t* base448;
    Callback callback450;
    int32_t index458;
};

void FUN_1426170f0(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace f4m_1426170f0

// @f4 0x142617130
namespace f4m_142617130 {
struct FUN_142617130_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11[7];
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28[0x428];
    uint64_t unk450;
    void* unk458;
    int32_t unk460;
};

extern "C" void FUN_142617130(FUN_142617130_Struct* self)
{
    FUN_142617130_Struct* r10 = self;
    if (self->unk10 == 0) {
        self->unk18 = 0;
    }
    uint64_t r9 = r10->unk20;
    uint64_t r8 = r10->unk18;
    uint64_t rdx = r10->unk08;
    void* rax = reinterpret_cast<uint8_t*>(self) + 0x28;
    int64_t rcx = static_cast<int64_t>(self->unk460);
    rcx += r10->unk450;
    typedef void (*Func)(int64_t, uint64_t, uint64_t, uint64_t, void*);
    Func func = reinterpret_cast<Func>(r10->unk458);
    func(rcx, rdx, r8, r9, rax);
}
}   // namespace f4m_142617130

// @f4 0x142617340
namespace f4m_142617340 {
class CallbackBind_142617340;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142617340Ptr
{
public:
    ~CallbackBind_142617340Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142617340* m_ptr;
    void (*m_deleter)(CallbackBind_142617340*);
};

CallbackBind_142617340Ptr FUN_1426153c0(const CallbackBind_142617340& source);
FUN_142590ef0 FUN_142615fb0(CallbackBind_142617340Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142617340.
class CallbackBind_142617340
{
public:
    virtual FUN_142590ef0 Clone() const;
};

// src: PDB 1.10.155 0x142617340
FUN_142590ef0 CallbackBind_142617340::Clone() const
{
    return FUN_142615fb0(FUN_1426153c0(*this));
}
}   // namespace f4m_142617340

// @f4 0x1426173a0
namespace f4m_1426173a0 {
class CallbackBind_1426173a0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142616bb0
{
public:
    ~FUN_142616bb0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426173a0Ptr
{
public:
    ~CallbackBind_1426173a0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426173a0* m_ptr;
    void (*m_deleter)(CallbackBind_1426173a0*);
};

CallbackBind_1426173a0Ptr FUN_1426154e0(const CallbackBind_1426173a0& source);
FUN_142616bb0 FUN_142616010(CallbackBind_1426173a0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426173a0.
class CallbackBind_1426173a0
{
public:
    virtual FUN_142616bb0 Clone() const;
};

// src: PDB 1.10.155 0x1426173a0
FUN_142616bb0 CallbackBind_1426173a0::Clone() const
{
    return FUN_142616010(FUN_1426154e0(*this));
}
}   // namespace f4m_1426173a0

// @f4 0x142617400
namespace f4m_142617400 {
struct Object {
  virtual void Destroy();
  virtual void Release();
};

struct Guard {
  Object* arg;
  void (*release)(void*);
  Guard(struct Factory* factory);
  Guard() {}
  ~Guard() {
    if (release) release(arg);
  }
};

// The task made from an item, on its way to the sink.
struct TaskGuard {
  Object* arg;
  void (*release)(void*);
  void Submit(struct Sink* sink);
  ~TaskGuard() {
    if (release) release(arg);
  }
};

void FUN_1425fc510(struct NameBuf* dst, const char* src, unsigned long long len);

struct NameBuf {
  void* data;
  unsigned long long length;
  bool owned;
};

struct Item {
  char pad0[0x28];
  void* owner;
  unsigned int a;
  unsigned int b;
  NameBuf name;
  char pad1[0x248 - 0x38 - sizeof(NameBuf)];
  NameBuf path;

};

struct Info {
  unsigned int a;
  unsigned int b;
  unsigned long long pad;
  unsigned long long nameLen;
  char name[0x208];
  unsigned long long pathLen;
  char path[1];
};

struct Factory {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void Create(Guard* out);
};

struct Sink {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void Add(TaskGuard* h);
};

TaskGuard FUN_142616070(Guard* src);


struct Owner {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void Set(void* p);
  char pad[0x2d0 - 8];
  Sink* sink;
  char pad2[0x340 - 0x2d8];
  Factory* factory;
  char pad3[0x361 - 0x348];
  bool flag;
  char pad4[6];
  void* ptr;
  void FUN_142617400(void* p, Info* info);
};

Guard::Guard(Factory* factory) {
  factory->Create(this);
}

void TaskGuard::Submit(Sink* sink) {
  if (sink)
    sink->Add(this);
  else
    arg->Release();
}

void Owner::FUN_142617400(void* p, Info* info) {
  ptr = p;
  Guard created(factory);
  Item* item = (Item*)created.arg;
  item->owner = p;
  item = (Item*)created.arg;
  item->a = info->a;
  item->b = info->b;
  NameBuf* name = &item->name;
  name->length = 0;
  name->owned = false;
  FUN_1425fc510(name, info->name, info->nameLen);
  NameBuf* path = &item->path;
  path->length = 0;
  path->owned = false;
  FUN_1425fc510(path, info->path, info->pathLen);
  Set(p);
  FUN_142616070(&created).Submit(sink);
  flag = true;
}
}   // namespace f4m_142617400

// @f4 0x142617520
namespace f4m_142617520 {
extern "C" void FUN_1425ddfd0(void* self);
extern "C" void FUN_1425ddfe0(void* self);

struct Cls_142617520 {
    uint8_t unk00[0x350];
    void** ptr350;
    void* ptr358;
};

extern "C" void FUN_142617520(Cls_142617520* self)
{
    void* rbx = self->ptr358;
    if (rbx != nullptr) {
        FUN_1425ddfd0(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    }
    void** rax = self->ptr350;
    if (rax != nullptr) {
        *rax = nullptr;
        self->ptr350 = nullptr;
    }
    if (rbx != nullptr) {
        FUN_1425ddfe0(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    }
}
}   // namespace f4m_142617520

// @f4 0x142617590
namespace f4m_142617590 {
struct Object
{
    uint8_t pad0[0x361];
    unsigned char m361;
};

void FUN_1425faf10(void*, void*);
unsigned char FUN_1425ecc30(void*);
void FUN_142649b60(void*);

struct LockGuard
{
    void* mLock;

    LockGuard(void* owner) { FUN_1425faf10(owner, &mLock); }
    ~LockGuard() { if (mLock != 0) FUN_142649b60(mLock); }
};

bool FUN_142617590(Object* apArg1)
{
    if (apArg1->m361 != 0)
    {
        unsigned char result;
        {
            LockGuard guard(apArg1);
            result = FUN_1425ecc30(apArg1);
        }
        if (result != 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_142617590

// @f4 0x1426175e0
namespace f4m_1426175e0 {
void FUN_142649b50(void* srwLock);

// Exclusive SRW lock held for a scope; released only when one was taken.
struct ScopedExclusiveLock
{
    ~ScopedExclusiveLock()
    {
        if (lock)
        {
            FUN_142649b50(lock);
        }
    }

    void* lock;
};

struct SequenceTask
{
    void FUN_142642890();

    const void* const* vtable;
    volatile __int64 error;

    __int64 GetError() { return _InterlockedOr64(&error, 0); }
};

struct SequenceEntry
{
    SequenceTask* task;
    void* unk08;
};

// Task list: heap block when one is allocated, inline storage otherwise.
struct SequenceTaskList
{
    SequenceEntry* Data() { return first == last ? local : first; }
    SequenceEntry* begin() { return first != last ? first : local; }
    SequenceEntry* end() { return first != last ? first + count : &local[count]; }
    SequenceEntry& front() { return *Data(); }

    SequenceEntry* first;
    SequenceEntry* last;
    SequenceEntry* capacityEnd;
    size_t count;
    SequenceEntry local[1];
};

// bnet::Sequence<bnet::ta::ThreadSafe, bnet::ta::ErrorPropagation>  // src: RTTI
class Sequence
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void FUN_1426175e0();
    virtual void Unknown03();
    virtual void OnError(__int64 error);
    virtual void Unknown05();
    virtual void Finish();

    ScopedExclusiveLock FUN_1425faee0();
    void FUN_1425ecc80();

    void* unk08;
    void* unk10;
    void* unk18;
    SequenceTaskList tasks;
};

void Sequence::FUN_1426175e0()
{
    {
        ScopedExclusiveLock lock = FUN_1425faee0();
        FUN_1425ecc80();
    }
    SequenceTaskList& list = tasks;
    if (list.begin() != list.end())
    {
        SequenceTask* task = list.front().task;
        task->FUN_142642890();
        if (task->GetError() != 0)
        {
            OnError(task->GetError());
        }
    }
    Finish();
}
}   // namespace f4m_1426175e0

// @f4 0x1426176d0
namespace f4m_1426176d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_1426176d0(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1426176d0

// @f4 0x1426176e0
namespace f4m_1426176e0 {
// Answers the block's secondary link.
void* FUN_1426176e0(void** block)
{
    return block[1];
}
}   // namespace f4m_1426176e0

// @f4 0x1426176f0
namespace f4m_1426176f0 {
extern const float DAT_142c48d60;
extern const float DAT_142cc01d4;

struct LoadTimer {
    float FUN_1425ade90();
};

struct LoadProgress {
    float FUN_1426176f0();

    uint8_t unk00[0x120];
    uint64_t loaded;
    LoadTimer timer;
    uint8_t unk129[0x1f];
    uint64_t total;
    uint64_t base;
    uint8_t unk158[0x91];
    bool finished;
};

// Fraction of loading done, capped at the maximum.
float LoadProgress::FUN_1426176f0() {
    if (finished) {
        return DAT_142c48d60;
    }
    float progress = (timer.FUN_1425ade90() * static_cast<float>(loaded) + static_cast<float>(base)) / static_cast<float>(total);
    if (progress > DAT_142cc01d4) {
        progress = DAT_142cc01d4;
    }
    return progress;
}
}   // namespace f4m_1426176f0

// @f4 0x142617ae0
namespace f4m_142617ae0 {
// FUN_142617ae0: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_142617ae0 {
    Result_142617ae0();
    Result_142617ae0(const Result_142617ae0& a_other);

    uint64_t unk00;  // 00
};

class Object_142617ae0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_142617ae0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_142617ae0 FUN_142617ae0(void* a_arg1, void* a_arg2);
};

Result_142617ae0 Object_142617ae0::FUN_142617ae0(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_142617ae0

// @f4 0x142617b00
namespace f4m_142617b00 {
namespace BSPlatform { class BSCreationClubManager; }
namespace bnet_std { struct void_t {}; }
namespace bnet {
class HttpResponseInfo;
namespace _impl {
template <class T> class StdAllocator {};
template <class T, int N, int G, class A> class FixedVector {};
}
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);
    ~UniquePtr() {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
    T* m_ptr;
    Deleter m_deleter;
};
namespace _impl {
struct UniquePtrFactory {
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& p);
};
}
class CallbackFactory {
public:
    template <class T, class A>
    static UniquePtr<T> Create(A&& arg);
};
class BaseCallback {
public:
    virtual ~BaseCallback();
};
template <class T, class S>
class Callback : public BaseCallback {
public:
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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
};
template <class CB, class L>
class CallbackBind : public CB {
public:
    virtual UniquePtr<CB> MakePtr();
    UniquePtr<CB> FUN_142617b00();
    L* m_listener;   // 458
    void* m_fct;     // 460
};
}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> LegalCallback;
typedef bnet::CallbackBind<LegalCallback, BSPlatform::BSCreationClubManager> LegalCallbackBind;

bnet::UniquePtr<LegalCallbackBind> FUN_142615480(LegalCallbackBind&& arBind);              // CallbackFactory::Create<...>
bnet::UniquePtr<LegalCallback> FUN_142615fb0(bnet::UniquePtr<LegalCallbackBind>&& arPtr);   // UniquePtrFactory::StaticCast<...>

// unnamed CallbackBind<...>::MakePtr instantiation (same shape as 0x1425d6380)
template <>
bnet::UniquePtr<LegalCallback> LegalCallbackBind::FUN_142617b00() {
    return FUN_142615fb0(FUN_142615480(std::move(*this)));
}
}   // namespace f4m_142617b00

// @f4 0x142617b60
namespace f4m_142617b60 {
class CallbackBind_142617b60;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142616bb0
{
public:
    ~FUN_142616bb0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142617b60Ptr
{
public:
    ~CallbackBind_142617b60Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142617b60* m_ptr;
    void (*m_deleter)(CallbackBind_142617b60*);
};

CallbackBind_142617b60Ptr FUN_1426155a0(CallbackBind_142617b60& source);
FUN_142616bb0 FUN_142616010(CallbackBind_142617b60Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142617b60.
class CallbackBind_142617b60
{
public:
    virtual FUN_142616bb0 MakePtr();
};

// src: PDB 1.10.155 0x142617b60
FUN_142616bb0 CallbackBind_142617b60::MakePtr()
{
    return FUN_142616010(FUN_1426155a0(*this));
}
}   // namespace f4m_142617b60
