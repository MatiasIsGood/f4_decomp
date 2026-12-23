// src/f4staging/f4blk_1411c0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1411cef00
namespace f4m_1411cef00 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject;

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);                      // src: symbol map (MemoryManager::Deallocate)

// Reference-counted object (count at 0x08), released through its first virtual function.
class Shared_1411cef00 {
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

// Owning reference to a Shared_1411cef00.
struct SharedRef_1411cef00 {
    SharedRef_1411cef00(Shared_1411cef00* target) : object(target)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->unk08));
    }
    ~SharedRef_1411cef00()
    {
        if (object)
            object->DecRef();
    }

    Shared_1411cef00* object;
};

// The 0xB0-byte request object, reference counted at 0x00.
struct Request_1411cef00 {
    uint32_t unk00;                 // 0x00  reference count
};

Request_1411cef00* FUN_14249c410(void* memory);         // constructs the request in memory
void FUN_14249c4f0(Request_1411cef00* request);         // destroys the request

// Owning reference to a request; the last one destroys and frees it.
struct RequestRef_1411cef00 {
    RequestRef_1411cef00(Request_1411cef00* target) : request(target)
    {
        if (request)
            _InterlockedIncrement(reinterpret_cast<long*>(&request->unk00));
    }
    ~RequestRef_1411cef00()
    {
        Request_1411cef00* held = request;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->unk00)) == 0) {
            FUN_14249c4f0(held);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(held), 0);
        }
    }

    Request_1411cef00* request;
};

// The object whose first field the request is made for.
struct Source_1411cef00 {
    Shared_1411cef00* target;       // 0x00
};

struct Queue_1411cef00;
struct Handler_1411cef00;

extern Queue_1411cef00* DAT_1458ceb18;
extern Handler_1411cef00* DAT_145a5c770;

bool FUN_14248c870(Queue_1411cef00* queue, const SharedRef_1411cef00& target, const RequestRef_1411cef00& request);
bool FUN_1411debe0(Handler_1411cef00* handler, void* argument, const SharedRef_1411cef00& target,
                   const RequestRef_1411cef00& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool FUN_1411cef00(Source_1411cef00* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    RequestRef_1411cef00 request(memory ? FUN_14249c410(memory) : 0);
    bool queued = FUN_14248c870(DAT_1458ceb18, source->target, request);
    return queued ? FUN_1411debe0(DAT_145a5c770, argument, source->target, request) : false;
}
}   // namespace f4m_1411cef00
