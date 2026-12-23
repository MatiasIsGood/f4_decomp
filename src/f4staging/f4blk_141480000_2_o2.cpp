// src/f4staging/f4blk_141480000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x141482010
namespace f4m_141482010 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

extern "C" __declspec(dllimport) void __stdcall SteamAPI_RegisterCallResult(Object*, void*);
extern "C" __declspec(dllimport) void __stdcall SteamAPI_UnregisterCallResult(Object*, void*, void*, void*);

void FUN_141482010(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1->m10 != 0)
    {
        SteamAPI_UnregisterCallResult(apArg1, apArg1->m10, apArg3, apArg4);
    }
    apArg1->m10 = apArg2;
    apArg1->m18 = apArg3;
    apArg1->m20 = apArg4;
    if (apArg2 != 0)
    {
        SteamAPI_RegisterCallResult(apArg1, apArg2);
    }
}
}   // namespace f4m_141482010

// @f4 0x141482080
namespace f4m_141482080 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_14292d200(ConstructedObject* object);

extern const char DAT_142db63a8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141482080(ConstructedObject* object)
{
    FUN_14292d200(object);
    object->vtable = &DAT_142db63a8;
    return object;
}
}   // namespace f4m_141482080

// @f4 0x1414820b0
namespace f4m_1414820b0 {
class BSSteamAwardsSystemUtility;

void FUN_1414820b0(BSSteamAwardsSystemUtility*)
{
}
}   // namespace f4m_1414820b0

// @f4 0x1414820c0
namespace f4m_1414820c0 {
int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

// Steam's statistics and achievements interface.  src: Steamworks SDK (public header; order of the functions used)
class ISteamUserStats {
public:
    virtual bool RequestCurrentStats() = 0;
    virtual bool GetStat(const char* name, int32_t* data) = 0;
    virtual bool GetStat(const char* name, float* data) = 0;
    virtual bool SetStat(const char* name, int32_t data) = 0;
    virtual bool SetStat(const char* name, float data) = 0;
    virtual bool UpdateAvgRateStat(const char* name, float countThisSession, double sessionLength) = 0;
    virtual bool GetAchievement(const char* name, bool* achieved) = 0;
    virtual bool SetAchievement(const char* name) = 0;
    virtual bool ClearAchievement(const char* name) = 0;
    virtual bool GetAchievementAndUnlockTime(const char* name, bool* achieved, uint32_t* unlockTime) = 0;
    virtual bool StoreStats() = 0;
};

extern "C" __declspec(dllimport) ISteamUserStats* __cdecl SteamUserStats();

// The Steam side of the awards system.  src: RTTI (the class owning this virtual function)
class BSSteamAwardsSystemUtility {
public:
    void FUN_1414820c0(uint32_t award);
};

// Clears the Steam achievement that belongs to the award number and, when that worked, stores the change.
void BSSteamAwardsSystemUtility::FUN_1414820c0(uint32_t award)
{
    if (SteamUserStats()) {
        char name[32];
        FormatTextBuffer(name, sizeof(name), "NEW_ACHIEVEMENT_%d_0", award);
        if (SteamUserStats()->ClearAchievement(name)) {
            SteamUserStats()->StoreStats();
        }
    }
}
}   // namespace f4m_1414820c0

// @f4 0x141482120
namespace f4m_141482120 {
class BSSteamAwardsSystemUtility;

void FUN_141482120(BSSteamAwardsSystemUtility*)
{
}
}   // namespace f4m_141482120

// @f4 0x141482130
namespace f4m_141482130 {
struct SteamUserStatsInterface_141482130 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual bool unk38(const char* name);
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
};

typedef SteamUserStatsInterface_141482130* (__cdecl* SteamUserStatsFn_141482130)();

extern SteamUserStatsFn_141482130 DAT_142c18628;

int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);

extern const char DAT_142db63e0[];

void FUN_141482130(int unused, int achievementIndex)
{
    char name[0x20];

    if (DAT_142c18628() != 0) {
        FUN_1400431d0(name, 0x20, DAT_142db63e0, achievementIndex);
        SteamUserStatsInterface_141482130* stats = DAT_142c18628();
        if (stats->unk38(name)) {
            DAT_142c18628()->unk50();
        }
    }
}
}   // namespace f4m_141482130

// @f4 0x141482190
namespace f4m_141482190 {
class BSSteamAwardsSystemUtility;

bool FUN_141482190(const BSSteamAwardsSystemUtility*)
{
    return false;
}
}   // namespace f4m_141482190

// @f4 0x1414821a0
namespace f4m_1414821a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14292d1e0(void*, int);

void* FUN_1414821a0(void* apArg1, int apArg2)
{
    FUN_14292d1e0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1414821a0

// @f4 0x141482280
namespace f4m_141482280 {
namespace Json
{
    class Value
    {
    public:
        class CZString
        {
        public:
            CZString(const CZString& other);
            ~CZString();
            char padding[0x10];
        };

        Value(const Value& other);
        ~Value();
        char padding[0x28];
    };
}

struct FUN_141482280
{
    Json::Value::CZString first;
    Json::Value second;

    FUN_141482280(const Json::Value::CZString& val1, Json::Value&& val2, void** formal);
};

FUN_141482280::FUN_141482280(const Json::Value::CZString& val1, Json::Value&& val2, void** formal)
    : first(val1), second(val2)
{
}
}   // namespace f4m_141482280

// @f4 0x1414825f0
namespace f4m_1414825f0 {
struct Fn
{
    void (*m_pfn)(void* a1, void* a2);  // 0x00
    void* m_pArg;                        // 0x08
};

void* FUN_1414825f0(void* self, Fn* fn)
{
    void* p;
    if (self == NULL)
        p = self;
    else
        p = (char*)self + *(int*)(*(char**)self + 4);
    fn->m_pfn(p, fn->m_pArg);
    return self;
}
}   // namespace f4m_1414825f0

// @f4 0x141482850
namespace f4m_141482850 {
struct PathNode;

struct PathHolder {
    PathNode* node;
};

bool FUN_141483640(PathNode* node, PathHolder* holder, PathNode* other);

struct PathKey {
    PathHolder* holder;
    uint64_t id;
};

// Whether two keys refer to the same node and id.
bool FUN_141482850(const PathKey* key, const PathKey* other) {
    if (key->id == other->id) {
        PathHolder* otherHolder = other->holder;
        PathHolder* holder = key->holder;
        if (FUN_141483640(holder->node, holder, otherHolder->node)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141482850

// @f4 0x141482a10
namespace f4m_141482a10 {
struct Key_141482a10 { char pad[0x10]; char second[8]; };

bool FUN_14148c2e0(const Key_141482a10* a, const Key_141482a10* b);
bool FUN_14148c380(const void* a, const void* b);

bool FUN_141482a10(const Key_141482a10* a, const Key_141482a10* b)
{
    if (FUN_14148c2e0(a, b) || (!FUN_14148c2e0(b, a) && FUN_14148c380(a->second, b->second)))
        return true;
    return false;
}
}   // namespace f4m_141482a10

// @f4 0x141482a70
namespace f4m_141482a70 {
int FUN_141491ae0(void* a, void* b);

// src: reasoned; true when FUN_141491ae0 returns a negative value (a less-than comparison). Name unknown.
bool FUN_141482a70(void* a, void* b)
{
    return FUN_141491ae0(a, b) < 0;
}
}   // namespace f4m_141482a70

// @f4 0x141482b70
namespace f4m_141482b70 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 8-byte element
struct Element_141482b70 {
    char data[8];
};

// src: reasoned (std::_Allocate<T> for a 8-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_141482b70* FUN_141482b70(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_141482b70) < count || (p = FUN_1400030d0(count * sizeof(Element_141482b70))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_141482b70*>(p);
}
}   // namespace f4m_141482b70

// @f4 0x141482bb0
namespace f4m_141482bb0 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 8-byte element
struct Element_141482bb0 {
    char data[8];
};

// src: reasoned (std::_Allocate<T> for a 8-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_141482bb0* FUN_141482bb0(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_141482bb0) < count || (p = FUN_1400030d0(count * sizeof(Element_141482bb0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_141482bb0*>(p);
}
}   // namespace f4m_141482bb0

// @f4 0x141482bf0
namespace f4m_141482bf0 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 8-byte element
struct Element_141482bf0 {
    char data[8];
};

// src: reasoned (std::_Allocate<T> for a 8-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_141482bf0* FUN_141482bf0(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_141482bf0) < count || (p = FUN_1400030d0(count * sizeof(Element_141482bf0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_141482bf0*>(p);
}
}   // namespace f4m_141482bf0

// @f4 0x141482c30
namespace f4m_141482c30 {
void* AllocateDefaultAlignedBytes(size_t size);

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Element_141482c30
{
    void* data;
};

Element_141482c30* FUN_141482c30(size_t count)
{
    Element_141482c30* result = 0;
    if (count != 0)
    {
        if (count <= 0x1fffffffffffffffULL)
            result = (Element_141482c30*)AllocateDefaultAlignedBytes(count * sizeof(Element_141482c30));
        if (!result)
            std::_Xbad_alloc();
    }
    return result;
}
}   // namespace f4m_141482c30

// @f4 0x141482c70
namespace f4m_141482c70 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 8-byte element
struct Element_141482c70 {
    char data[8];
};

// src: reasoned (std::_Allocate<T> for a 8-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_141482c70* FUN_141482c70(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_141482c70) < count || (p = FUN_1400030d0(count * sizeof(Element_141482c70))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_141482c70*>(p);
}
}   // namespace f4m_141482c70

// @f4 0x141482cb0
namespace f4m_141482cb0 {
namespace std {
    __declspec(dllimport, noreturn) void _Xbad_alloc();
}

extern "C" void* FUN_1400030d0(size_t bytes);

// FUN_141482cb0: allocates an array of 0x58-byte records from the engine's
// aligned-byte allocator.  src: reasoned name
void* FUN_141482cb0(size_t count)
{
    void* block = nullptr;
    if (count == 0)
        ;
    else if (count > (size_t)-1 / 0x58 || (block = FUN_1400030d0(count * 0x58)) == nullptr)
        std::_Xbad_alloc();
    return block;
}
}   // namespace f4m_141482cb0

// @f4 0x141482cf0
namespace f4m_141482cf0 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct Element_141482cf0 {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_141482cf0* FUN_141482cf0(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_141482cf0) < count || (p = FUN_1400030d0(count * sizeof(Element_141482cf0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_141482cf0*>(p);
}
}   // namespace f4m_141482cf0

// @f4 0x141482d30
namespace f4m_141482d30 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 48-byte element
struct Element_141482d30 {
    char data[48];
};

// src: reasoned (std::_Allocate<T> for a 48-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_141482d30* FUN_141482d30(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_141482d30) < count || (p = FUN_1400030d0(count * sizeof(Element_141482d30))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_141482d30*>(p);
}
}   // namespace f4m_141482d30

// @f4 0x141482d70
namespace f4m_141482d70 {
void* AllocateDefaultAlignedBytes(size_t size);

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Element_141482d70
{
    char data[0x30];
};

Element_141482d70* FUN_141482d70(size_t count)
{
    Element_141482d70* result = 0;
    if (count != 0)
    {
        if (count <= 0x555555555555555ULL)
            result = (Element_141482d70*)AllocateDefaultAlignedBytes(count * sizeof(Element_141482d70));
        if (!result)
            std::_Xbad_alloc();
    }
    return result;
}
}   // namespace f4m_141482d70

// @f4 0x141482db0
namespace f4m_141482db0 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 16-byte element
struct Element_141482db0 {
    char data[16];
};

// src: reasoned (std::_Allocate<T> for a 16-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_141482db0* FUN_141482db0(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_141482db0) < count || (p = FUN_1400030d0(count * sizeof(Element_141482db0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_141482db0*>(p);
}
}   // namespace f4m_141482db0

// @f4 0x141482df0
namespace f4m_141482df0 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 32-byte element
struct Element_141482df0 {
    char data[32];
};

// src: reasoned (std::_Allocate<T> for a 32-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_141482df0* FUN_141482df0(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_141482df0) < count || (p = FUN_1400030d0(count * sizeof(Element_141482df0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_141482df0*>(p);
}
}   // namespace f4m_141482df0

// @f4 0x141482e30
namespace f4m_141482e30 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct Element_141482e30 {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_141482e30* FUN_141482e30(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_141482e30) < count || (p = FUN_1400030d0(count * sizeof(Element_141482e30))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_141482e30*>(p);
}
}   // namespace f4m_141482e30

// @f4 0x141482e70
namespace f4m_141482e70 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct Element_141482e70 {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_141482e70* FUN_141482e70(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_141482e70) < count || (p = FUN_1400030d0(count * sizeof(Element_141482e70))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_141482e70*>(p);
}
}   // namespace f4m_141482e70

// @f4 0x141482eb0
namespace f4m_141482eb0 {
void* FUN_1400030d0(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 40-byte element
struct Element_141482eb0 {
    char data[40];
};

// src: reasoned (std::_Allocate<T> for a 40-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_141482eb0* FUN_141482eb0(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_141482eb0) < count || (p = FUN_1400030d0(count * sizeof(Element_141482eb0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_141482eb0*>(p);
}
}   // namespace f4m_141482eb0
