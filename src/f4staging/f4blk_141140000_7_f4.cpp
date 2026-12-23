// src/f4staging/f4blk_141140000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141147d20
namespace f4m_141147d20 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject;

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);                      // src: symbol map (MemoryManager::Deallocate)

// Reference-counted object (count at 0x08), released through its first virtual function.
class Shared_141147d20 {
public:
    virtual void Unk00(uint32_t flags);     // called with 1 when the last reference goes

    // Drops one reference; the last one releases the object.
    void DecRef()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&unk08)) == 0)
            Unk00(1);
    }

    uint32_t unk08;                 // 0x08  reference count
};

// Owning reference to a Shared_141147d20.
struct SharedRef_141147d20 {
    SharedRef_141147d20(Shared_141147d20* target) : object(target)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->unk08));
    }
    ~SharedRef_141147d20()
    {
        if (object)
            object->DecRef();
    }

    Shared_141147d20* object;
};

// The 0xB0-byte request object, reference counted at 0x00.
struct Request_141147d20 {
    uint32_t unk00;                 // 0x00  reference count
};

Request_141147d20* FUN_14249c410(void* memory);         // constructs the request in memory
void FUN_14249c4f0(Request_141147d20* request);         // destroys the request

// Owning reference to a request; the last one destroys and frees it.
struct RequestRef_141147d20 {
    RequestRef_141147d20(Request_141147d20* target) : request(target)
    {
        if (request)
            _InterlockedIncrement(reinterpret_cast<long*>(&request->unk00));
    }
    ~RequestRef_141147d20()
    {
        Request_141147d20* held = request;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->unk00)) == 0) {
            FUN_14249c4f0(held);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(held), 0);
        }
    }

    Request_141147d20* request;
};

// The object whose first field the request is made for.
struct Source_141147d20 {
    Shared_141147d20* target;       // 0x00
};

struct Queue_141147d20;
struct Handler_141147d20;

extern Queue_141147d20* DAT_1458ceb18;
extern Handler_141147d20* DAT_145a5c770;

bool FUN_14248c870(Queue_141147d20* queue, const SharedRef_141147d20& target, const RequestRef_141147d20& request);
bool FUN_1411debe0(Handler_141147d20* handler, void* argument, const SharedRef_141147d20& target,
                   const RequestRef_141147d20& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool FUN_141147d20(Source_141147d20* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    RequestRef_141147d20 request(memory ? FUN_14249c410(memory) : 0);
    bool queued = FUN_14248c870(DAT_1458ceb18, source->target, request);
    return queued ? FUN_1411debe0(DAT_145a5c770, argument, source->target, request) : false;
}
}   // namespace f4m_141147d20

// @f4 0x141147e90
namespace f4m_141147e90 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, size_t flags);

struct SharedObject {
    int refCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0) {
            Destroy();
        }
    }
    void Destroy();
};

void FUN_14249c4f0(SharedObject* object);

inline void SharedObject::Destroy()
{
    FUN_14249c4f0(this);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, this, 0);
}

struct SharedPointer {
    SharedObject* object;
    void Release() {
        if (object) {
            object->Release();
        }
    }
};

struct CountedBase {
    virtual void* DeleteThis(uint32_t flags);
    virtual int GetType();
    int field_08;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&field_08)) == 0) {
            DeleteThis(1);
        }
    }
};

struct CountedPointer {
    CountedBase* object;
    CountedPointer(const CountedPointer& other) {
        object = other.object;
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->field_08));
        }
    }
    ~CountedPointer() {
        if (object) {
            object->Release();
        }
    }
};

struct Owner {
    int field_00;
    int field_04;
    char member[8];
};

int FUN_14114a5a0();
bool FUN_1411ef000(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool FUN_141147e90(Owner* owner, const CountedPointer& holder, SharedPointer& shared)
{
    bool result;
    if (holder.object && holder.object->GetType() == FUN_14114a5a0()) {
        CountedPointer local(holder);
        result = FUN_1411ef000(owner->member, CountedPointer(local), shared);
    } else {
        result = false;
    }
    shared.Release();
    return result;
}
}   // namespace f4m_141147e90
