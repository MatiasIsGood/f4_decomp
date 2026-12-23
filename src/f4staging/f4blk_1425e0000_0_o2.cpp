// src/f4staging/f4blk_1425e0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <memory>
#include <new>

// @f4 0x1425e0030
namespace f4m_1425e0030 {
struct RefCounted_1425e0030 {
    virtual void FUN_0000();
    virtual void FUN_0008();
    volatile long refCount08;
    volatile long refCount0c;
};

extern "C" void FUN_1425e0030(RefCounted_1425e0030* self)
{
    if (_InterlockedDecrement(&self->refCount08) == 0) {
        self->FUN_0000();
        if (_InterlockedDecrement(&self->refCount0c) == 0) {
            self->FUN_0008();
        }
    }
}
}   // namespace f4m_1425e0030

// @f4 0x1425e02c0
namespace f4m_1425e02c0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425e02c0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425e02c0

// @f4 0x1425e0300
namespace f4m_1425e0300 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425e0300(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425e0300

// @f4 0x1425e0340
namespace f4m_1425e0340 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425e0340(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425e0340

// @f4 0x1425e03b0
namespace f4m_1425e03b0 {
struct Mutex
{
	void FUN_1425ddfd0();  // lock
	void FUN_1425ddfe0();  // unlock
};

class SharedLock
{
public:
	virtual void Destroy(uint32_t a_flags);  // 00

	long     refCount;  // 08
	uint32_t pad0C;     // 0C
	Mutex    mutex;     // 10
};

typedef void (*FreeFunc)(void* a_memory);
extern FreeFunc DAT_1465a34c0;

struct ScopedLock
{
	explicit ScopedLock(SharedLock* a_lock) : lock(a_lock)
	{
		if (lock)
			lock->mutex.FUN_1425ddfd0();
	}
	~ScopedLock()
	{
		if (lock)
			lock->mutex.FUN_1425ddfe0();
	}
	SharedLock* lock;
};

struct Node;
class Owner
{
public:
	virtual void Unk00();
	virtual void Remove(Node* a_node);
};

struct Node
{
	Owner* owner;      // 00
	uint64_t unk08;    // 08
	uint64_t unk10;    // 10
	uint64_t unk18;    // 18
	SharedLock* lock;  // 20

	void FUN_1425e03b0();
};

void Node::FUN_1425e03b0()
{
	{
		ScopedLock guard(lock);
		if (owner)
			owner->Remove(this);
	}
	SharedLock* l = lock;
	if (_InterlockedDecrement(&l->refCount) <= 0 && l)
	{
		l->Destroy(0);
		DAT_1465a34c0(l);
	}
}
}   // namespace f4m_1425e03b0

// @f4 0x1425e0430
namespace f4m_1425e0430 {
struct Lockable_1425e0430
{
    uint8_t pad00[0x10];
    uint8_t lock[0x10];         // 0x10
};

void FUN_1425ddfd0(void* lock);
void FUN_1425ddfe0(void* lock);

struct Guard_1425e0430
{
    Lockable_1425e0430* owner;
    explicit Guard_1425e0430(Lockable_1425e0430* o) : owner(o) { if (owner) FUN_1425ddfd0(owner->lock); }
    ~Guard_1425e0430() { if (owner) FUN_1425ddfe0(owner->lock); }
};

struct Target_1425e0430
{
    virtual uint64_t Invoke(uint64_t a, uint64_t b);
};

struct Obj_1425e0430
{
    Target_1425e0430* target;   // 0x00
    uint8_t pad08[0x18];
    Lockable_1425e0430* owner;  // 0x20

    uint64_t FUN_1425e0430(uint64_t a, uint64_t b);
};

uint64_t Obj_1425e0430::FUN_1425e0430(uint64_t a, uint64_t b)
{
    Guard_1425e0430 guard(owner);
    if (target)
        return target->Invoke(a, b);
    return 0x17000000000002ull;
}
}   // namespace f4m_1425e0430

// @f4 0x1425e0700
namespace f4m_1425e0700 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1425e0770(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1425e0700(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1425e0770);
}
}   // namespace f4m_1425e0700

// @f4 0x1425e0740
namespace f4m_1425e0740 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425e0740(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425e0740

// @f4 0x1425e0770
namespace f4m_1425e0770 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425e0770(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425e0770

// @f4 0x1425e07a0
namespace f4m_1425e07a0 {
extern void* (*DAT_1465a34b8)(size_t);
struct EmptyOptional {};
struct OptionalUnsigned {unsigned value;bool present;OptionalUnsigned(unsigned const& v):present(true){value=v;}};
class _FUN_142616660 {public:_FUN_142616660(void*,void*,void*,OptionalUnsigned const&,void*,void*,void*,void*,void*,void*,void*);};
// src: allocation and constructor call, 0x1425e07a0
_FUN_142616660* FUN_1425e07a0(void* a,void* b,void* const& c,unsigned const& d,void* const& e,void* const& f,void* const& g,void* const& h,void* const& i,void* j,void* k){return new(DAT_1465a34b8(0x370)) _FUN_142616660(a,b,c,OptionalUnsigned(d),e,f,g,h,i,j,k);}
}   // namespace f4m_1425e07a0

// @f4 0x1425e08a0
namespace f4m_1425e08a0 {
extern void* (*DAT_1465a34b8)(size_t);
struct EmptyOptional {};
struct OptionalUnsigned {unsigned value;bool present;OptionalUnsigned(EmptyOptional const&):present(false){}};
class _FUN_142616660 {public:_FUN_142616660(void*,void*,void*,OptionalUnsigned const&,void*,void*,void*,void*,void*,void*,void*);};
// src: allocation and constructor call, 0x1425e08a0
_FUN_142616660* FUN_1425e08a0(void* a,void* b,void* const& c,EmptyOptional const& d,void* const& e,void* const& f,void* const& g,void* const& h,void* const& i,void* j,void* k){return new(DAT_1465a34b8(0x370)) _FUN_142616660(a,b,c,OptionalUnsigned(d),e,f,g,h,i,j,k);}
}   // namespace f4m_1425e08a0

// @f4 0x1425e0990
namespace f4m_1425e0990 {
extern void* (*DAT_1465a34b8)(size_t);
struct FirstInterface {virtual void First()=0;};
struct SecondInterface {virtual void Second()=0;};
struct DownloadSource:FirstInterface,SecondInterface {};
class _FUN_14261b160 {public:_FUN_14261b160(void*,void*,SecondInterface*,void*,void*,unsigned,void*,void*,void*,void*,void*);};
// src: allocation and DownloadFlow constructor call, 0x1425e0990
_FUN_14261b160* FUN_1425e0990(void* a,void* const& b,DownloadSource* const& c,void* d,void* e,unsigned const& f,void* const& g,void* const& h,void* const& i,void* j,void* k){return new(DAT_1465a34b8(0x101940)) _FUN_14261b160(a,b,static_cast<SecondInterface*>(c),d,e,f,g,h,i,j,k);}
}   // namespace f4m_1425e0990

// @f4 0x1425e0a90
namespace f4m_1425e0a90 {
extern void* (*DAT_1465a34b8)(unsigned __int64 size);   // bnet allocation hook
extern void (*DAT_1465a34c0)(void* p);                   // bnet free hook

namespace bnet
{
    // The 0x408-byte object this factory builds; its constructor is unnamed in the symbol map.
    namespace FUN_14261f260
    {
        struct Object
        {
            Object(void* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, void* apArg7);


            char data[0x408];
        };
    }
    using FUN_14261f260::Object;

    // Allocates the object through the bnet allocation hook and constructs it from the arguments. Real name unknown.
    Object* FUN_1425e0a90(void* const& arArg1, void* const& arArg2, void* const& arArg3, void* const& arArg4,
                          void* apArg5, void* apArg6, void* apArg7)
    {
        Object* pObject = new (DAT_1465a34b8(sizeof(Object))) Object(arArg1, arArg2, arArg3, arArg4, apArg5, apArg6, apArg7);
        return pObject;
    }
}
}   // namespace f4m_1425e0a90

// @f4 0x1425e0b40
namespace f4m_1425e0b40 {
extern void* (*DAT_1465a34b8)(size_t);

struct Callback_FUN_142633a70 {
    Callback_FUN_142633a70(void* a, void* b);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char storage[0x22668];
};

Callback_FUN_142633a70* FUN_1425e0b40(void* a, void* b)
{
    return new (DAT_1465a34b8(sizeof(Callback_FUN_142633a70))) Callback_FUN_142633a70(a, b);
}
}   // namespace f4m_1425e0b40

// @f4 0x1425e0ba0
namespace f4m_1425e0ba0 {
extern void* (*DAT_1465a34b8)(size_t);

struct Callback_FUN_1426358a0 {
    Callback_FUN_1426358a0(void* a, void* b);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char storage[0x22668];
};

Callback_FUN_1426358a0* FUN_1425e0ba0(void* a, void* b)
{
    return new (DAT_1465a34b8(sizeof(Callback_FUN_1426358a0))) Callback_FUN_1426358a0(a, b);
}
}   // namespace f4m_1425e0ba0

// @f4 0x1425e0c00
namespace f4m_1425e0c00 {
extern void* (*DAT_1465a34b8)(size_t size);   // allocation hook

// Sixteen bytes of identifying data passed by value to the object's constructor.
struct ObjectKey
{
    uint64_t low;
    uint64_t high;
};

namespace FUN_14263fab0
{
    class LargeObject
    {
    public:

        LargeObject(void* owner, void* context, ObjectKey key, void* callback);

        unsigned char storage[0x22668];
    };
}

// Allocates and constructs the object through the allocation hooks.
FUN_14263fab0::LargeObject* FUN_1425e0c00(void* owner, void* context, const ObjectKey& key, void* callback)
{
    return new (DAT_1465a34b8(sizeof(FUN_14263fab0::LargeObject))) FUN_14263fab0::LargeObject(owner, context, key, callback);
}
}   // namespace f4m_1425e0c00

// @f4 0x1425e0c80
namespace f4m_1425e0c80 {
extern void* (*DAT_1465a34b8)(size_t size);  // src: reasoned, allocator pointer

namespace bnet {
enum Platform { PLATFORM_DUMMY };
class UgcAddReleaseNoteRequest {
public:
    uint8_t pad[0x22668];
    UgcAddReleaseNoteRequest(const void* a, void* b, const char* c, const char* d, Platform e, void* f);
    static void* operator new(size_t size) { return DAT_1465a34b8(size); }
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*) {}
    static void operator delete(void*, void*) {}
};
}

// src: reasoned
bnet::UgcAddReleaseNoteRequest* FUN_1425e0c80(const void* a, void* b, const char* const& c, const char* const& d, const bnet::Platform& e, void* f) {
    return new (DAT_1465a34b8(sizeof(bnet::UgcAddReleaseNoteRequest))) bnet::UgcAddReleaseNoteRequest(a, b, c, d, e, f);
}
}   // namespace f4m_1425e0c80

// @f4 0x1425e0d20
namespace f4m_1425e0d20 {
namespace bnet { class UgcAddVideoRequest {
public:
    UgcAddVideoRequest(void *, void *, void *, void *, void *);
}; }
extern void* (*DAT_1465a34b8)(size_t);

// src: reasoned from the allocation and UgcAddVideoRequest constructor
bnet::UgcAddVideoRequest* CreateUgcAddVideoRequest(void * first, void * second, void * const& third, void * const& fourth, void * fifth) {
    void* storage = DAT_1465a34b8(140904);
    return new (storage) bnet::UgcAddVideoRequest(first, second, third, fourth, fifth);
}
}   // namespace f4m_1425e0d20

// @f4 0x1425e0db0
namespace f4m_1425e0db0 {
// src: reasoned -- allocator + out-of-line constructor family
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

namespace FUN_1426249a0 {
struct Obj {
    Obj(void* a, void* b, void* c, void* d, unsigned int e, void* f);
};
}

void* FUN_1425e0db0(void* p1, void* p2, void** p3, void* p4, int* p5, void* p6)
{
    return new (DAT_1465a34b8(0x22668))
        FUN_1426249a0::Obj(p1, p2, *p3, p4, (unsigned int)*p5, p6);
}
}   // namespace f4m_1425e0db0

// @f4 0x1425e0e40
namespace f4m_1425e0e40 {
// src: reasoned -- placement-new + out-of-line throwing constructor family
// (byte-identical twins at 0x1425e0db0 and 0x1425e0ed0).
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

namespace FUN_1426249a0 {
struct Obj {
    Obj(void* a, void* b, void* c, void* d, unsigned int e, void* f);
};
}

void* FUN_1425e0e40(void* a, void* b, void** c, void* d, unsigned int* e, void* f)
{
    return new (DAT_1465a34b8(0x22668)) FUN_1426249a0::Obj(a, b, *c, d, *e, f);
}
}   // namespace f4m_1425e0e40

// @f4 0x1425e0ed0
namespace f4m_1425e0ed0 {
// src: reasoned -- allocator + out-of-line constructor family
// (byte-identical twin of 0x1425e0db0; same allocator/callee as 0x14264d850)
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

namespace FUN_1426249a0 {
struct Obj {
    Obj(void* a, void* b, void* c, void* d, int e, void* f);
};
}

void* FUN_1425e0ed0(void* p1, void* p2, void** p3, void* p4, int* p5, void* p6)
{
    return new (DAT_1465a34b8(0x22668))
        FUN_1426249a0::Obj(p1, p2, *p3, p4, *p5, p6);
}
}   // namespace f4m_1425e0ed0

// @f4 0x1425e0f60
namespace f4m_1425e0f60 {
// src: reasoned -- allocator + out-of-line constructor family
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

namespace FUN_1426249a0 {
struct Obj {
    Obj(void* a, void* b, void* c, void* d, unsigned int e, void* f);
};
}

void* FUN_1425e0f60(void* p1, void* p2, void** p3, void* p4, int* p5, void* p6)
{
    return new (DAT_1465a34b8(0x22668))
        FUN_1426249a0::Obj(p1, p2, *p3, p4, (unsigned int)*p5, p6);
}
}   // namespace f4m_1425e0f60

// @f4 0x1425e0ff0
namespace f4m_1425e0ff0 {
extern void* (*DAT_1465a34b8)(size_t);

struct Callback_FUN_142621ca0 {
    Callback_FUN_142621ca0(void* a, void* b, void* c, void* d, void* e, void* f);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char storage[0x22668];
};

Callback_FUN_142621ca0* FUN_1425e0ff0(void* a, void* b, void* c, void* d, void* const& e, void* f)
{
    return new (DAT_1465a34b8(sizeof(Callback_FUN_142621ca0))) Callback_FUN_142621ca0(a, b, c, d, e, f);
}
}   // namespace f4m_1425e0ff0
