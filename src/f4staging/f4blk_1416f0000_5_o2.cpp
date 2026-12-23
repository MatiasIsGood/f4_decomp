// src/f4staging/f4blk_1416f0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1416f5420
namespace f4m_1416f5420 {
class NiObject {
public:
    bool FUN_1416f5420(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1416f5420(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace f4m_1416f5420

// @f4 0x1416f5430
namespace f4m_1416f5430 {
// The object being compared.  src: reasoned name
struct Member {
    uint8_t m_auGap[0xc0];
    void* m_pTarget;   // 0xc0
};

// A holder whose second pointer is the object under test.  src: reasoned name
struct Holder {
    void* m_pField0;
    Member* m_pMember;  // 0x08
};

// Reports whether the holder's member exists and targets the given object.
// src: reasoned name
bool IsTarget(const Holder* self, const void* target)
{
    Member* member = self->m_pMember;
    return member != NULL && member->m_pTarget == target;
}
}   // namespace f4m_1416f5430

// @f4 0x1416f59b0
namespace f4m_1416f59b0 {
struct Inner_1416f59b0
{
    char pad[0x38];
    uint64_t tagged;
};

struct Created_1416f59b0
{
    char pad[0xc0];
    Inner_1416f59b0* inner;
};

struct Request_1416f59b0
{
    char pad[8];
    Created_1416f59b0* created;
};

struct Owner_1416f59b0
{
    bool FUN_1416f59b0(int id, Request_1416f59b0* request, void* target, void* extra, void* arg);
};

extern void* DAT_145b03590;

Created_1416f59b0* FUN_141710fa0(void* pool, Request_1416f59b0* request, void* arg) throw();
void FUN_1416f5a50(Owner_1416f59b0* owner, Request_1416f59b0* request) throw();
void FUN_1416f5dd0(Owner_1416f59b0* owner, Created_1416f59b0* created) throw();
void FUN_14189b350(void* target, int id, Inner_1416f59b0* inner, uint64_t tag) throw();

bool Owner_1416f59b0::FUN_1416f59b0(int id, Request_1416f59b0* request, void* target, void* extra, void* arg)
{
    request->created = FUN_141710fa0(DAT_145b03590, request, arg);
    if (!request->created)
        return false;
    FUN_1416f5a50(this, request);
    FUN_1416f5dd0(this, request->created);
    Inner_1416f59b0* inner = request->created->inner;
    if (inner && target && extra)
        FUN_14189b350(target, id, inner, inner->tagged & ~1ULL);
    return true;
}
}   // namespace f4m_1416f59b0
