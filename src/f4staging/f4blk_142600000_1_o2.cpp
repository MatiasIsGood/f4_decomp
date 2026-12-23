// src/f4staging/f4blk_142600000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <memory>

// @f4 0x1426010d0
namespace f4m_1426010d0 {
void operator delete(void*, void*) throw();

// src: Handle constructor signature
struct Source
{
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
};

class Handle
{
public:
    explicit Handle(Source* source);
    ~Handle();

private:
    Source* source;
};

// src: reasoned names from the construction and registration sequence
struct RequestOptions
{
};

struct CallbackRegistry
{
    void* state;
};

struct RequestContext
{
    CallbackRegistry* callbacks;
};

struct RequestData;

struct RequestFlow_FUN_14264e830
{
    RequestFlow_FUN_14264e830(const RequestData* request, const RequestOptions& options, unsigned int count,
                const void* extra, unsigned int flags, bool enabled, const RequestContext& context, const void* callback);

    static void* operator new(size_t size, void* storage) throw();

    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uintptr_t unknown80;
    uintptr_t unknown88;
    uintptr_t unknown90;
    uintptr_t unknown98;
    uintptr_t unknownA0;
    uintptr_t unknownA8;
    uintptr_t unknownB0;
    uintptr_t unknownB8;
    uintptr_t unknownC0;
    uintptr_t unknownC8;
    uintptr_t unknownD0;
    uintptr_t unknownD8;
    uintptr_t unknownE0;
    uintptr_t unknownE8;
    uintptr_t unknownF0;
    uintptr_t unknownF8;
    uintptr_t unknown100;
    uintptr_t unknown108;
    uintptr_t unknown110;
    uintptr_t unknown118;
    Source source;
};

typedef RequestFlow_FUN_14264e830 RequestFlow;

class FlowQueue;

struct FlowOwner_FUN_1425aed20
{
    explicit FlowOwner_FUN_1425aed20(RequestFlow* flow);
    void Enqueue(FlowQueue& queue) const;
    RequestFlow* flow;
};

typedef FlowOwner_FUN_1425aed20 FlowOwner;

class FlowQueue
{
public:
    virtual void Submit(const FlowOwner& flow);
};

inline void FlowOwner::Enqueue(FlowQueue& queue) const
{
    queue.Submit(*this);
}

struct RequestManager
{
    uintptr_t unknown00;
    uintptr_t unknown08;
    FlowQueue queue;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uintptr_t unknown80;
    uintptr_t unknown88;
    uintptr_t unknown90;
    uintptr_t unknown98;
    uintptr_t unknownA0;
    uintptr_t unknownA8;
    uintptr_t unknownB0;
    uintptr_t unknownB8;
    uintptr_t unknownC0;
    uintptr_t unknownC8;
    uintptr_t unknownD0;
    uintptr_t unknownD8;
    uintptr_t unknownE0;
    uintptr_t unknownE8;
    uintptr_t unknownF0;
    uintptr_t unknownF8;
    uintptr_t unknown100;
    uintptr_t unknown108;
    uintptr_t unknown110;
    uintptr_t unknown118;
    uintptr_t unknown120;
    uintptr_t unknown128;
    uintptr_t unknown130;
    uintptr_t unknown138;
    uintptr_t unknown140;
    uintptr_t unknown148;
    uintptr_t unknown150;
    uintptr_t unknown158;
    uintptr_t unknown160;
    uintptr_t unknown168;
    uintptr_t unknown170;
    uintptr_t unknown178;
    uintptr_t unknown180;
    uintptr_t unknown188;
    uintptr_t unknown190;
    uintptr_t unknown198;
    uintptr_t unknown1A0;
    uintptr_t unknown1A8;
    uintptr_t unknown1B0;
    uintptr_t unknown1B8;
    uintptr_t unknown1C0;
    uintptr_t unknown1C8;
    uintptr_t unknown1D0;
    uintptr_t unknown1D8;
    uintptr_t unknown1E0;
    uintptr_t unknown1E8;
    uintptr_t unknown1F0;
    uintptr_t unknown1F8;
    uintptr_t unknown200;
    uintptr_t unknown208;
    uintptr_t unknown210;
    uintptr_t unknown218;
    uintptr_t unknown220;
    uintptr_t unknown228;
    uintptr_t unknown230;
    uintptr_t unknown238;
    uintptr_t unknown240;
    uintptr_t unknown248;
    uintptr_t unknown250;
    uintptr_t unknown258;
    uintptr_t unknown260;
    uintptr_t unknown268;
    uintptr_t unknown270;
    uintptr_t unknown278;
    uintptr_t unknown280;
    uintptr_t unknown288;
    uintptr_t unknown290;
    uintptr_t unknown298;
    uintptr_t unknown2A0;
    uintptr_t unknown2A8;
    uintptr_t unknown2B0;
    uintptr_t unknown2B8;
    uintptr_t unknown2C0;
    uintptr_t unknown2C8;
    uintptr_t unknown2D0;
    uintptr_t unknown2D8;
    uintptr_t unknown2E0;
    uintptr_t unknown2E8;
    uintptr_t unknown2F0;
    uintptr_t unknown2F8;
    uintptr_t unknown300;
    uintptr_t unknown308;
    uintptr_t unknown310;
    uintptr_t unknown318;
    uintptr_t unknown320;
    uintptr_t unknown328;
    uintptr_t unknown330;
    uintptr_t unknown338;
    uintptr_t unknown340;
    uintptr_t unknown348;
    uintptr_t unknown350;
    uintptr_t unknown358;
    uintptr_t unknown360;
    uintptr_t unknown368;
    uintptr_t unknown370;
    uintptr_t unknown378;
    uintptr_t unknown380;
    uintptr_t unknown388;
    uintptr_t unknown390;
    uintptr_t unknown398;
    uintptr_t unknown3A0;
    uintptr_t unknown3A8;
    CallbackRegistry callbacks;
};

extern RequestManager* DAT_1466a3978;
extern void* (*DAT_1465a34b8)(size_t size);

inline void* RequestFlow::operator new(size_t, void* storage) throw()
{
    return storage;
}

// FUN_1426010d0: the overload of 0x1426011d0 that also hands an extra argument to the request flow.
// src: reasoned implementation of request flow creation and registration
Handle FUN_1426010d0(const RequestData* request, unsigned int count, const void* extra, unsigned int flags,
                     bool enabled, const void* callback)
{
    RequestContext context = {&DAT_1466a3978->callbacks};
    RequestOptions options;
    void* storage = DAT_1465a34b8(sizeof(RequestFlow));
    RequestFlow* flow = new (storage) RequestFlow(request, options, count, extra, flags, enabled, context, callback);

    RequestManager* manager = DAT_1466a3978;
    FlowOwner(flow).Enqueue(manager->queue);

    return Handle(flow ? &flow->source : 0);
}
}   // namespace f4m_1426010d0

// @f4 0x1426011d0
namespace f4m_1426011d0 {
void operator delete(void*, void*) throw();

// src: Handle constructor signature
struct Source
{
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
};

class Handle
{
public:
    explicit Handle(Source* source);
    ~Handle();

private:
    Source* source;
};

// src: reasoned names from the construction and registration sequence
struct RequestOptions
{
};

struct CallbackRegistry
{
    void* state;
};

struct RequestContext
{
    CallbackRegistry* callbacks;
};

struct RequestData;

struct RequestFlow_FUN_14264ea90
{
    RequestFlow_FUN_14264ea90(const RequestData* request, const RequestOptions& options, unsigned int count,
                unsigned int flags, bool enabled, const RequestContext& context, const void* callback);

    static void* operator new(size_t size, void* storage) throw();

    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uintptr_t unknown80;
    uintptr_t unknown88;
    uintptr_t unknown90;
    uintptr_t unknown98;
    uintptr_t unknownA0;
    uintptr_t unknownA8;
    uintptr_t unknownB0;
    uintptr_t unknownB8;
    uintptr_t unknownC0;
    uintptr_t unknownC8;
    uintptr_t unknownD0;
    uintptr_t unknownD8;
    uintptr_t unknownE0;
    uintptr_t unknownE8;
    uintptr_t unknownF0;
    uintptr_t unknownF8;
    uintptr_t unknown100;
    uintptr_t unknown108;
    uintptr_t unknown110;
    uintptr_t unknown118;
    Source source;
};

typedef RequestFlow_FUN_14264ea90 RequestFlow;

class FlowQueue;

struct FlowOwner_FUN_1425aed20
{
    explicit FlowOwner_FUN_1425aed20(RequestFlow* flow);
    void Enqueue(FlowQueue& queue) const;
    RequestFlow* flow;
};

typedef FlowOwner_FUN_1425aed20 FlowOwner;

class FlowQueue
{
public:
    virtual void Submit(const FlowOwner& flow);
};

inline void FlowOwner::Enqueue(FlowQueue& queue) const
{
    queue.Submit(*this);
}

struct RequestManager
{
    uintptr_t unknown00;
    uintptr_t unknown08;
    FlowQueue queue;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uintptr_t unknown80;
    uintptr_t unknown88;
    uintptr_t unknown90;
    uintptr_t unknown98;
    uintptr_t unknownA0;
    uintptr_t unknownA8;
    uintptr_t unknownB0;
    uintptr_t unknownB8;
    uintptr_t unknownC0;
    uintptr_t unknownC8;
    uintptr_t unknownD0;
    uintptr_t unknownD8;
    uintptr_t unknownE0;
    uintptr_t unknownE8;
    uintptr_t unknownF0;
    uintptr_t unknownF8;
    uintptr_t unknown100;
    uintptr_t unknown108;
    uintptr_t unknown110;
    uintptr_t unknown118;
    uintptr_t unknown120;
    uintptr_t unknown128;
    uintptr_t unknown130;
    uintptr_t unknown138;
    uintptr_t unknown140;
    uintptr_t unknown148;
    uintptr_t unknown150;
    uintptr_t unknown158;
    uintptr_t unknown160;
    uintptr_t unknown168;
    uintptr_t unknown170;
    uintptr_t unknown178;
    uintptr_t unknown180;
    uintptr_t unknown188;
    uintptr_t unknown190;
    uintptr_t unknown198;
    uintptr_t unknown1A0;
    uintptr_t unknown1A8;
    uintptr_t unknown1B0;
    uintptr_t unknown1B8;
    uintptr_t unknown1C0;
    uintptr_t unknown1C8;
    uintptr_t unknown1D0;
    uintptr_t unknown1D8;
    uintptr_t unknown1E0;
    uintptr_t unknown1E8;
    uintptr_t unknown1F0;
    uintptr_t unknown1F8;
    uintptr_t unknown200;
    uintptr_t unknown208;
    uintptr_t unknown210;
    uintptr_t unknown218;
    uintptr_t unknown220;
    uintptr_t unknown228;
    uintptr_t unknown230;
    uintptr_t unknown238;
    uintptr_t unknown240;
    uintptr_t unknown248;
    uintptr_t unknown250;
    uintptr_t unknown258;
    uintptr_t unknown260;
    uintptr_t unknown268;
    uintptr_t unknown270;
    uintptr_t unknown278;
    uintptr_t unknown280;
    uintptr_t unknown288;
    uintptr_t unknown290;
    uintptr_t unknown298;
    uintptr_t unknown2A0;
    uintptr_t unknown2A8;
    uintptr_t unknown2B0;
    uintptr_t unknown2B8;
    uintptr_t unknown2C0;
    uintptr_t unknown2C8;
    uintptr_t unknown2D0;
    uintptr_t unknown2D8;
    uintptr_t unknown2E0;
    uintptr_t unknown2E8;
    uintptr_t unknown2F0;
    uintptr_t unknown2F8;
    uintptr_t unknown300;
    uintptr_t unknown308;
    uintptr_t unknown310;
    uintptr_t unknown318;
    uintptr_t unknown320;
    uintptr_t unknown328;
    uintptr_t unknown330;
    uintptr_t unknown338;
    uintptr_t unknown340;
    uintptr_t unknown348;
    uintptr_t unknown350;
    uintptr_t unknown358;
    uintptr_t unknown360;
    uintptr_t unknown368;
    uintptr_t unknown370;
    uintptr_t unknown378;
    uintptr_t unknown380;
    uintptr_t unknown388;
    uintptr_t unknown390;
    uintptr_t unknown398;
    uintptr_t unknown3A0;
    uintptr_t unknown3A8;
    CallbackRegistry callbacks;
};

extern RequestManager* DAT_1466a3978;
extern void* (*DAT_1465a34b8)(size_t size);

inline void* RequestFlow::operator new(size_t, void* storage) throw()
{
    return storage;
}

// src: reasoned implementation of request flow creation and registration
Handle FUN_1426011d0(const RequestData* request, unsigned int count, unsigned int flags,
                     bool enabled, const void* callback)
{
    RequestContext context = {&DAT_1466a3978->callbacks};
    RequestOptions options;
    void* storage = DAT_1465a34b8(sizeof(RequestFlow));
    RequestFlow* flow = new (storage) RequestFlow(request, options, count, flags, enabled, context, callback);

    RequestManager* manager = DAT_1466a3978;
    FlowOwner(flow).Enqueue(manager->queue);

    return Handle(flow ? &flow->source : 0);
}
}   // namespace f4m_1426011d0

// @f4 0x142601620
namespace f4m_142601620 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142601a80(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142601620(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142601a80);
}
}   // namespace f4m_142601620

// @f4 0x142601650
namespace f4m_142601650 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142601ab0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142601650(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142601ab0);
}
}   // namespace f4m_142601650

// @f4 0x142601680
namespace f4m_142601680 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142601ae0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142601680(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142601ae0);
}
}   // namespace f4m_142601680

// @f4 0x1426016b0
namespace f4m_1426016b0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142601b10(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426016b0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142601b10);
}
}   // namespace f4m_1426016b0

// @f4 0x1426016e0
namespace f4m_1426016e0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142601b40(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426016e0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142601b40);
}
}   // namespace f4m_1426016e0

// @f4 0x142601710
namespace f4m_142601710 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142601b70(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142601710(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142601b70);
}
}   // namespace f4m_142601710

// @f4 0x142601740
namespace f4m_142601740 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142601ba0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142601740(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142601ba0);
}
}   // namespace f4m_142601740

// @f4 0x142601770
namespace f4m_142601770 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142601bd0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142601770(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142601bd0);
}
}   // namespace f4m_142601770

// @f4 0x1426017a0
namespace f4m_1426017a0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142601c00(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426017a0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142601c00);
}
}   // namespace f4m_1426017a0

// @f4 0x1426017d0
namespace f4m_1426017d0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142601c30(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426017d0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142601c30);
}
}   // namespace f4m_1426017d0

// @f4 0x1426018a0
namespace f4m_1426018a0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426018a0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426018a0

// @f4 0x1426018d0
namespace f4m_1426018d0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426018d0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426018d0

// @f4 0x142601900
namespace f4m_142601900 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142601900(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601900

// @f4 0x142601930
namespace f4m_142601930 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142601930(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601930

// @f4 0x142601960
namespace f4m_142601960 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142601960(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601960

// @f4 0x142601990
namespace f4m_142601990 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142601990(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601990

// @f4 0x1426019c0
namespace f4m_1426019c0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426019c0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426019c0

// @f4 0x1426019f0
namespace f4m_1426019f0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426019f0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426019f0

// @f4 0x142601a20
namespace f4m_142601a20 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142601a20(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601a20

// @f4 0x142601a50
namespace f4m_142601a50 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142601a50(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601a50

// @f4 0x142601a80
namespace f4m_142601a80 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142601a80(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601a80

// @f4 0x142601ab0
namespace f4m_142601ab0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142601ab0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601ab0

// @f4 0x142601ae0
namespace f4m_142601ae0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142601ae0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601ae0

// @f4 0x142601b10
namespace f4m_142601b10 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142601b10(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601b10

// @f4 0x142601b40
namespace f4m_142601b40 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142601b40(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601b40

// @f4 0x142601b70
namespace f4m_142601b70 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142601b70(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601b70

// @f4 0x142601ba0
namespace f4m_142601ba0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142601ba0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601ba0

// @f4 0x142601bd0
namespace f4m_142601bd0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142601bd0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601bd0

// @f4 0x142601c00
namespace f4m_142601c00 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142601c00(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601c00

// @f4 0x142601c30
namespace f4m_142601c30 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142601c30(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601c30

// @f4 0x142601c60
namespace f4m_142601c60 {
extern void* (*DAT_1465a34b8)(size_t);   // allocator hook

// stand-in for the class constructed by FUN_142655b60
struct Obj_FUN_142655b60 {
	char data[0x22668];
	Obj_FUN_142655b60(void* a, void* b, void* c);
	static void* operator new(size_t size, void* where) { return where; }
	static void operator delete(void* p, void* where) {}
};
Obj_FUN_142655b60* FUN_142601c60(void* a, void* b, void* c)
{
	return new (DAT_1465a34b8(sizeof(Obj_FUN_142655b60))) Obj_FUN_142655b60(a, b, c);
}
}   // namespace f4m_142601c60

// @f4 0x142601cd0
namespace f4m_142601cd0 {
extern void* (*DAT_1465a34b8)(size_t);   // allocator hook

struct Obj_FUN_1426604e0 {
	char data[0x22668];
	Obj_FUN_1426604e0(void* a, void* b, void* c);
	static void* operator new(size_t size, void* where) { return where; }
	static void operator delete(void* p, void* where) {}
};
Obj_FUN_1426604e0* FUN_142601cd0(void* a, void* b, void* c)
{
	return new (DAT_1465a34b8(sizeof(Obj_FUN_1426604e0))) Obj_FUN_1426604e0(a, b, c);
}
}   // namespace f4m_142601cd0

// @f4 0x142601d40
namespace f4m_142601d40 {
class Obj_FUN_142650410
{
public:
    Obj_FUN_142650410(void* a1, void* a2, void* a3, uint32_t a4, void* a5);
    char storage[0x22668];
};

extern void* (*DAT_1465a34b8)(size_t);

Obj_FUN_142650410* FUN_142601d40(void* a1, void* a2, void* a3, const uint32_t& a4, void* a5)
{
    return new (DAT_1465a34b8(sizeof(Obj_FUN_142650410))) Obj_FUN_142650410(a1, a2, a3, a4, a5);
}
}   // namespace f4m_142601d40

// @f4 0x142601dd0
namespace f4m_142601dd0 {
extern void* (*DAT_1465a34b8)(size_t);
struct PrefixA { unsigned __int64 field00; };
struct InterfaceA { unsigned __int64 field00; };
struct ContextA:public PrefixA,public InterfaceA {};
struct PrefixB { unsigned __int64 field00,field08; };
struct InterfaceB { unsigned __int64 field00; };
struct ContextB:public PrefixB,public InterfaceB {};
class _FUN_1426523d0 { public: _FUN_1426523d0(void*,InterfaceA*,void*,unsigned int,InterfaceB*,void*,void*); };
_FUN_1426523d0* FUN_142601dd0(void* first,ContextA* const& second,void* third,const unsigned int& fourth,ContextB* fifth,void* sixth,void* seventh) {
 return new(DAT_1465a34b8(0x5c8)) _FUN_1426523d0(first,static_cast<InterfaceA*>(second),third,fourth,static_cast<InterfaceB*>(fifth),sixth,seventh);
}
}   // namespace f4m_142601dd0

// @f4 0x142601e90
namespace f4m_142601e90 {
// src: reasoned (Bethesda.net request factory: allocates a 0x22668-byte request with the
// bnet allocation function and constructs it from the four forwarded arguments)

extern void* (*DAT_1465a34b8)(size_t size);   // the Bethesda.net allocation function

namespace FUN_142667b20
{
    class Request
    {
    public:
        Request(void* apSession, void* apArg1, void* apArg2, void* apArg3);
    };
}

FUN_142667b20::Request* FUN_142601e90(void* apSession, void* apArg1, void* apArg2, void* apArg3)
{
    return new (DAT_1465a34b8(0x22668)) FUN_142667b20::Request(apSession, apArg1, apArg2, apArg3);
}
}   // namespace f4m_142601e90

// @f4 0x142601f10
namespace f4m_142601f10 {
namespace bnet { class Session; }
namespace bnet { class UgcContentListCallback; }
class Obj_FUN_142655e30 {
public:
    Obj_FUN_142655e30(bnet::Session const *, char const *, bnet::UgcContentListCallback const &);
};
extern void* (*DAT_1465a34b8)(size_t);

// reasoned from the allocation and constructor
Obj_FUN_142655e30* FUN_142601f10(bnet::Session const * first, char const * second, bnet::UgcContentListCallback const & third) {
    void* storage = DAT_1465a34b8(140904);
    return new (storage) Obj_FUN_142655e30(first, second, third);
}
}   // namespace f4m_142601f10

// @f4 0x142601f80
namespace f4m_142601f80 {
typedef void* (*AllocateFunction)(size_t size);
extern AllocateFunction DAT_1465a34b8;   // the library's allocation hook

struct Context_FUN_142601f80;
struct Handle_FUN_142601f80;

struct HeadA_FUN_142601f80 { uint64_t head; };
struct InterfaceA_FUN_142601f80 { void* p; };
struct OwnerA_FUN_142601f80 : HeadA_FUN_142601f80, InterfaceA_FUN_142601f80 {};

struct HeadB_FUN_142601f80 { uint64_t head[2]; };
struct InterfaceB_FUN_142601f80 { void* p; };
struct OwnerB_FUN_142601f80 : HeadB_FUN_142601f80, InterfaceB_FUN_142601f80 {};

// A library object built through the library's allocation hook.
class Instance_FUN_142654240 {
public:
	Instance_FUN_142654240(Context_FUN_142601f80* context, InterfaceA_FUN_142601f80* a, Handle_FUN_142601f80* handle, int id,
		InterfaceB_FUN_142601f80* b, void* user0, void* user1);

	uint8_t data[0x180];
};

// Creates an instance; null when the allocation fails.
Instance_FUN_142654240* FUN_142601f80(Context_FUN_142601f80* context, OwnerA_FUN_142601f80* const& owner, Handle_FUN_142601f80* const& handle,
	const int& id, OwnerB_FUN_142601f80* other, void* user0, void* user1)
{
	return new (DAT_1465a34b8(sizeof(Instance_FUN_142654240))) Instance_FUN_142654240(context, owner, handle, id, other, user0, user1);
}
}   // namespace f4m_142601f80
