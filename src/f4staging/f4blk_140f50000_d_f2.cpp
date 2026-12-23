// src/f4staging/f4blk_140f50000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140f5d620
namespace f4m_140f5d620 {
// Returns the request's cached result (+0x28), asking the manager in DAT_145ad4930 (FUN_140f60810) to refresh it
// when there is none, or when the request has no fixed time (+0x4c == -FLT_MAX) and the result is older than the
// minimum age for this kind (DAT_14379b4b0[kind].minAge). A result older than the kind's maximum age is not
// returned. Real names unknown.

struct Time140f5d620
{
    Time140f5d620() {}
    Time140f5d620(float value) : seconds(value) {}

    float seconds;
};

struct AgeLimits140f5d620
{
    float minAge;   // 00
    float maxAge;   // 04
};

struct Result140f5d620
{
    char unk00[0x48];
    Time140f5d620 time;   // 48
};

struct Request140f5d620;
struct Manager140f5d620
{
    void FUN_140f60810(Request140f5d620* request, Time140f5d620 now);
};

extern float DAT_145ac7a08;                    // current time
extern const float DAT_142c4b1f4;              // -FLT_MAX: no fixed time
extern AgeLimits140f5d620 DAT_14379b4b0[];     // per-kind age limits
extern Manager140f5d620* DAT_145ad4930;

struct Request140f5d620
{
    Result140f5d620* GetResult(int kind);

    char unk00[0x28];
    Result140f5d620* result;   // 28
    char unk30[0x4c - 0x30];
    float fixedTime;           // 4c
};

Result140f5d620* Request140f5d620::GetResult(int kind)
{
    Result140f5d620* current = result;
    float now = DAT_145ac7a08;
    if (current) {
        if (fixedTime != DAT_142c4b1f4)
            return current;
        Time140f5d620 stamp = current->time;
        float age = now - stamp.seconds;
        if (age > DAT_14379b4b0[kind].maxAge)
            current = 0;
        else if (!(age > DAT_14379b4b0[kind].minAge))
            return current;
    }
    DAT_145ad4930->FUN_140f60810(this, Time140f5d620(now));
    return current;
}
}   // namespace f4m_140f5d620

// @f4 0x140f5dad0
namespace f4m_140f5dad0 {
extern float DAT_142c4b1f4;
extern void* DAT_145ad4930;

void FUN_140f60810(void* arg0, void* arg1, int arg2);

void FUN_140f5dad0(float* object)
{
    if (DAT_142c4b1f4 != object[19])
    {
        int previous = *(int*)&object[19];
        void* self = object;
        *(int*)&object[19] = 0xff7fffff;
        FUN_140f60810(DAT_145ad4930, self, previous);
    }
}
}   // namespace f4m_140f5dad0
