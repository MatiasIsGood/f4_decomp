// src/f4staging/f4blk_142180000_1_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142181340
namespace f4m_142181340 {
struct __timeb64
{
    long long time;
    unsigned short millitm;
    short timezone;
    short dstflag;
};

extern "C" void __cdecl _ftime64(struct __timeb64* timeptr);
extern "C" __declspec(dllimport) unsigned long __stdcall GetTimeZoneInformation(void* lpTimeZoneInformation);

extern const double DAT_142c68010;

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    int32_t refCount;                   // 0x18
    void ReleaseNode() throw();
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->refCount; }
    ~ASString()
    {
        ASStringNode* node = pNode;
        if (--node->refCount == 0)
            node->ReleaseNode();
    }
    ASStringNode* pNode;
};

class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* pstr, size_t length) throw();
};

struct VMHeap { char pad[0x208]; ASStringManager* pStringManager; };
struct VMImpl { char pad[0x10]; VMHeap* pHeap; };
struct VMHolder { char pad[0x80]; VMImpl* pVM; };

namespace AS3 {

class Value
{
public:
    void Assign(const ASString& str) throw();
    char data[0x20];
};

namespace Instances { namespace fl {

class Date
{
public:
    static size_t formatDateTimeString(char* buf, size_t bufSize, double time, int tza, bool a, bool b, bool c) throw();
};

}}

struct TimeZoneInformation
{
    long Bias;
    char rest[0xac - 4];
};

namespace Classes { namespace fl {

class Date
{
public:
    virtual void Call(const Value&, Value& result, unsigned int argc, const Value* const argv);

    char pad[0x28 - 8];
    VMHolder* pTraits;                  // 0x28
};

static inline double GetCurrentTimeValue(int& tza)
{
    struct __timeb64 tb;
    _ftime64(&tb);
    TimeZoneInformation tz;
    GetTimeZoneInformation(&tz);
    tza = tz.Bias * -60000;
    return (double)tb.time * DAT_142c68010 + (double)tb.millitm;
}

// src: PC_PDB_2019 0x142181340
void Date::Call(const Value&, Value& result, unsigned int argc, const Value* const argv)
{
    int tza;
    double timeValue = GetCurrentTimeValue(tza);
    char buf[0x80];
    size_t len = Instances::fl::Date::formatDateTimeString(buf, 0x80, timeValue, tza, true, true, false);
    ASStringManager* mgr = pTraits->pVM->pHeap->pStringManager;
    result.Assign(ASString(mgr->CreateStringNode(buf, len)));
}

} }

} } }
}   // namespace f4m_142181340
