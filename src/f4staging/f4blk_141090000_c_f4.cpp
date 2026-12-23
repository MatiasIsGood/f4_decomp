// src/f4staging/f4blk_141090000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14109cf80
namespace f4m_14109cf80 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject;

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);                      // src: symbol map (MemoryManager::Deallocate)

// Reference-counted object (count at 0x08), released through its first virtual function.
class Shared_14109cf80 {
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

// Owning reference to a Shared_14109cf80.
struct SharedRef_14109cf80 {
    SharedRef_14109cf80(Shared_14109cf80* target) : object(target)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->unk08));
    }
    ~SharedRef_14109cf80()
    {
        if (object)
            object->DecRef();
    }

    Shared_14109cf80* object;
};

// The 0xB0-byte request object, reference counted at 0x00.
struct Request_14109cf80 {
    uint32_t unk00;                 // 0x00  reference count
};

Request_14109cf80* FUN_14249c410(void* memory);         // constructs the request in memory
void FUN_14249c4f0(Request_14109cf80* request);         // destroys the request

// Owning reference to a request; the last one destroys and frees it.
struct RequestRef_14109cf80 {
    RequestRef_14109cf80(Request_14109cf80* target) : request(target)
    {
        if (request)
            _InterlockedIncrement(reinterpret_cast<long*>(&request->unk00));
    }
    ~RequestRef_14109cf80()
    {
        Request_14109cf80* held = request;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->unk00)) == 0) {
            FUN_14249c4f0(held);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(held), 0);
        }
    }

    Request_14109cf80* request;
};

// The object whose first field the request is made for.
struct Source_14109cf80 {
    Shared_14109cf80* target;       // 0x00
};

struct Queue_14109cf80;
struct Handler_14109cf80;

extern Queue_14109cf80* DAT_1458ceb18;
extern Handler_14109cf80* DAT_145a5c770;

bool FUN_14248c870(Queue_14109cf80* queue, const SharedRef_14109cf80& target, const RequestRef_14109cf80& request);
bool FUN_1411debe0(Handler_14109cf80* handler, void* argument, const SharedRef_14109cf80& target,
                   const RequestRef_14109cf80& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool FUN_14109cf80(Source_14109cf80* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    RequestRef_14109cf80 request(memory ? FUN_14249c410(memory) : 0);
    bool queued = FUN_14248c870(DAT_1458ceb18, source->target, request);
    return queued ? FUN_1411debe0(DAT_145a5c770, argument, source->target, request) : false;
}
}   // namespace f4m_14109cf80
