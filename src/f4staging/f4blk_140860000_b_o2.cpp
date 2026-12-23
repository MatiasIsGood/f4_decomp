// src/f4staging/f4blk_140860000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14086b1f0
namespace f4m_14086b1f0 {
// Request that is polled until it completes or its time budget runs out.
struct PolledRequest
{
    char pad000[0x110];
    void* result;        // 0x110
    void* pending;       // 0x118
    char pad120[0x8];
    int64_t startTime;   // 0x128
    int64_t timeLimit;   // 0x130

    void* FUN_14086b1f0();
};

void FUN_14086baf0(PolledRequest* request);
bool FUN_14086bb70(PolledRequest* request);
int64_t FUN_141b158f0();

// Starts the request and polls it; returns its result, or null if it was dropped or ran out of time.
void* PolledRequest::FUN_14086b1f0()
{
    FUN_14086baf0(this);
    do
    {
        if (!pending)
            return 0;
        if (timeLimit && FUN_141b158f0() - startTime > timeLimit)
            return 0;
    } while (!FUN_14086bb70(this));
    return result;
}
}   // namespace f4m_14086b1f0

// @f4 0x14086ba70
namespace f4m_14086ba70 {
// src: reasoned name

void* FUN_14086af10(void*, void*);

void* FUN_14086ba70(char* rcx)
{
    return FUN_14086af10(rcx + 272, rcx);
}
}   // namespace f4m_14086ba70

// @f4 0x14086ba80
namespace f4m_14086ba80 {
struct Object
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

void FUN_14086b080(uint8_t* field, Object* object);

void FUN_14086ba80(Object* object)
{
    FUN_14086b080(&object->unknown0d0, object);
}
}   // namespace f4m_14086ba80

// @f4 0x14086ba90
namespace f4m_14086ba90 {
// src: reasoned name

void* FUN_14086af10(void*, void*);

void* FUN_14086ba90(char* rcx)
{
    return FUN_14086af10(rcx + 216, rcx);
}
}   // namespace f4m_14086ba90

// @f4 0x14086baa0
namespace f4m_14086baa0 {
void FUN_14086b080(void* first, void* second);

struct Object
{
    uint8_t unknown000[0x98];
    uint8_t unknown098;
};

void FUN_14086baa0(Object* object)
{
    FUN_14086b080(&object->unknown098, object);
}
}   // namespace f4m_14086baa0

// @f4 0x14086bab0
namespace f4m_14086bab0 {
// src: reasoned name

void* FUN_14086af10(void*, void*);

void* FUN_14086bab0(char* rcx)
{
    return FUN_14086af10(rcx + 184, rcx);
}
}   // namespace f4m_14086bab0

// @f4 0x14086bac0
namespace f4m_14086bac0 {
struct ObjectData {
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

void FUN_14086b080(void* field, void* object);

void FUN_14086bac0(ObjectData* object)
{
    FUN_14086b080(&object->unknown078, object);
}
}   // namespace f4m_14086bac0

// @f4 0x14086bad0
namespace f4m_14086bad0 {
void FUN_14086af10(void* apA, void* apB);

void FUN_14086bad0(char* apThis)
{
	FUN_14086af10(apThis + 0x80, apThis);
}
}   // namespace f4m_14086bad0

// @f4 0x14086bae0
namespace f4m_14086bae0 {
struct Object040
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void FUN_14086b080(uint8_t* field, Object040* object);

void FUN_14086bae0(Object040* object)
{
    FUN_14086b080(&object->unknown040, object);
}
}   // namespace f4m_14086bae0

// @f4 0x14086baf0
namespace f4m_14086baf0 {
// addr: 0x1407881e0
// src: public PC_PDB_2019 0x1407881e0
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::BuildPathStart

struct AStarNode_1407881e0 {
    char pad00[0x58];
    void* prev;
    AStarNode_1407881e0* next;
};

struct AStarSearch_1407881e0 {
    char pad00[0x70];
    AStarNode_1407881e0* buckets[20];
    AStarNode_1407881e0* current;
    AStarNode_1407881e0* start;
};

void FUN_14086baf0(AStarSearch_1407881e0* self) {
    if (self->start) return;
    AStarNode_1407881e0* e = 0;
    AStarNode_1407881e0** p = self->buckets;
    for (unsigned int i = 0; i < 20; ++i, ++p) {
        if (*p) {
            e = *p;
            if ((*p)->next) {
                (*p)->next->prev = p;
                *p = (*p)->next;
            } else {
                *p = 0;
            }
            e->prev = 0;
            e->next = 0;
            break;
        }
    }
    self->start = e;
    self->current = e;
}
}   // namespace f4m_14086baf0

// @f4 0x14086bf00
namespace f4m_14086bf00 {
uint32_t* FUN_141b10470(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

// src: reasoned name (one instance of a template). Looks the name up and returns the id it gives.
uint32_t FUN_14086bf00(const char* name)
{
    uint32_t id;
    FUN_141b10470(&id, name, 0, 0);
    return id;
}
}   // namespace f4m_14086bf00

// @f4 0x14086bf20
namespace f4m_14086bf20 {
uint64_t FUN_141b10470(uint64_t, uint64_t, uint32_t, uint32_t);

uint32_t FUN_14086bf20(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    FUN_141b10470(reinterpret_cast<uintptr_t>(&outputValue1), arg1, 0, static_cast<uint32_t>(arg2));
    const uint32_t value2 = outputValue1;
    return value2;
}
}   // namespace f4m_14086bf20
