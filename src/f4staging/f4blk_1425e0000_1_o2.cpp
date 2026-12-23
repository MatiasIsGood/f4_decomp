// src/f4staging/f4blk_1425e0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1425e1090
namespace f4m_1425e1090 {
// Builds a Bethesda.net UGC browse request (0x22668 bytes) in memory from the bnet allocation hook, forwarding the
// session, tag, path, owner interfaces and callback to its constructor. Real name unknown.

extern void* (*DAT_1465a34b8)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    // src: symbol map (bnet::UgcBrowseRequest constructor)
    class UgcBrowseRequest
    {
    public:
        UgcBrowseRequest(void* apSession, void* apTag, void* apPath, void* apListener, void* apOwner, void* apContext,
            void* apCallback);

        char data[0x22668];
    };

    // The owner of a browse request: its listener and context interfaces sit at fixed offsets.
    struct OwnerBase
    {
        char header[0x1258];
    };
    struct OwnerContext
    {
        char context[0x60];
    };
    struct OwnerListener
    {
        void* listener;
    };
    struct Owner : public OwnerBase, public OwnerContext, public OwnerListener
    {
    };

    UgcBrowseRequest* FUN_1425e1090(void* apSession, void* apTag, const char* apPath, Owner*& arpListener,
        void*& arpOwner, Owner*& arpContext, void* apCallback)
    {
        return new (DAT_1465a34b8(sizeof(UgcBrowseRequest))) UgcBrowseRequest(apSession, apTag, (void*)apPath,
            static_cast<OwnerListener*>(arpListener), arpOwner, static_cast<OwnerContext*>(arpContext), apCallback);
    }
}
}   // namespace f4m_1425e1090

// @f4 0x1425e1160
namespace f4m_1425e1160 {
extern void* (*DAT_1465a34b8)(size_t);

struct Callback_FUN_142621da0 {
    Callback_FUN_142621da0(void* a, void* b, void* c, void* d, void* e, void* f, void* g);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char storage[0x22668];
};

Callback_FUN_142621da0* FUN_1425e1160(void* a, void* b, void* c, char* const* d, void* const* e, void* const* f, void* g)
{
    return new (DAT_1465a34b8(sizeof(Callback_FUN_142621da0))) Callback_FUN_142621da0(a, b, c, *d ? *d + 0x1258 : 0, *e, *f, g);
}
}   // namespace f4m_1425e1160

// @f4 0x1425e1220
namespace f4m_1425e1220 {
// Builds a Bethesda.net UGC browse request (0x22668 bytes) in memory from the bnet allocation hook, forwarding the
// session, tag, path, owner interfaces and callback to its constructor. Real name unknown.

extern void* (*DAT_1465a34b8)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    // src: symbol map (bnet::UgcBrowseRequest constructor)
    class UgcBrowseRequest
    {
    public:
        UgcBrowseRequest(void* apSession, void* apTag, void* apPath, void* apListener, void* apOwner, void* apContext,
            void* apCallback);

        char data[0x22668];
    };

    // The owner of a browse request: its listener and context interfaces sit at fixed offsets.
    struct OwnerBase
    {
        char header[0x1258];
    };
    struct OwnerContext
    {
        char context[0x60];
    };
    struct OwnerListener
    {
        void* listener;
    };
    struct Owner : public OwnerBase, public OwnerContext, public OwnerListener
    {
    };

    UgcBrowseRequest* FUN_1425e1220(void* apSession, void* apTag, const char* apPath, Owner*& arpListener,
        void*& arpOwner, Owner*& arpContext, void* apCallback)
    {
        return new (DAT_1465a34b8(sizeof(UgcBrowseRequest))) UgcBrowseRequest(apSession, apTag, (void*)apPath,
            static_cast<OwnerListener*>(arpListener), arpOwner, static_cast<OwnerContext*>(arpContext), apCallback);
    }
}
}   // namespace f4m_1425e1220

// @f4 0x1425e12f0
namespace f4m_1425e12f0 {
// Builds a Bethesda.net UGC browse request (0x22668 bytes) in memory from the bnet allocation hook, forwarding the
// session, tag, path, owner interfaces and callback to its constructor. Real name unknown.

extern void* (*DAT_1465a34b8)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    // src: symbol map (bnet::UgcBrowseRequest constructor)
    class UgcBrowseRequest
    {
    public:
        UgcBrowseRequest(void* apSession, void* apTag, void* apPath, void* apListener, void* apOwner, void* apContext,
            void* apCallback);

        char data[0x22668];
    };

    // The owner of a browse request: its listener and context interfaces sit at fixed offsets.
    struct OwnerBase
    {
        char header[0x1258];
    };
    struct OwnerContext
    {
        char context[0x60];
    };
    struct OwnerListener
    {
        void* listener;
    };
    struct Owner : public OwnerBase, public OwnerContext, public OwnerListener
    {
    };

    UgcBrowseRequest* FUN_1425e12f0(void* apSession, void* apTag, const char* apPath, Owner*& arpListener,
        void*& arpOwner, Owner*& arpContext, void* apCallback)
    {
        return new (DAT_1465a34b8(sizeof(UgcBrowseRequest))) UgcBrowseRequest(apSession, apTag, (void*)apPath,
            static_cast<OwnerListener*>(arpListener), arpOwner, static_cast<OwnerContext*>(arpContext), apCallback);
    }
}
}   // namespace f4m_1425e12f0

// @f4 0x1425e13c0
namespace f4m_1425e13c0 {
extern void* (*DAT_1465a34b8)(size_t);

struct Callback_FUN_142625a70 {
    Callback_FUN_142625a70(void* a, void* b, void* c);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char storage[0x22668];
};

Callback_FUN_142625a70* FUN_1425e13c0(void* a, void* b, void* c)
{
    return new (DAT_1465a34b8(sizeof(Callback_FUN_142625a70))) Callback_FUN_142625a70(a, b, c);
}
}   // namespace f4m_1425e13c0

// @f4 0x1425e1430
namespace f4m_1425e1430 {
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

namespace FUN_142629a10 {
struct Obj {
    Obj(void* a, void* b, void* c, void* d);
};
}

// FUN_1425e1430: allocate a 0x22668-byte object from the game allocator and
// construct it in place from three arguments and the word a pointer refers to.
// src: reasoned
void* FUN_1425e1430(void* a, void* b, void** c, void* d)
{
    return new (DAT_1465a34b8(0x22668)) FUN_142629a10::Obj(a, b, *c, d);
}
}   // namespace f4m_1425e1430

// @f4 0x1425e14b0
namespace f4m_1425e14b0 {
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

namespace FUN_14262a5c0 {
struct Obj {
    Obj(void* a, void* b, void* c, void* d);
};
}

// FUN_1425e14b0: allocate a 0x22668-byte object from the game allocator and
// construct it in place from three arguments and the word a pointer refers to.
// src: reasoned
void* FUN_1425e14b0(void* a, void* b, void** c, void* d)
{
    return new (DAT_1465a34b8(0x22668)) FUN_14262a5c0::Obj(a, b, *c, d);
}
}   // namespace f4m_1425e14b0

// @f4 0x1425e1530
namespace f4m_1425e1530 {
extern void* (*DAT_1465a34b8)(size_t);

struct Callback_FUN_142627e60 {
    Callback_FUN_142627e60(void* a, void* b, void* c, void* d, void* e, void* f, void* g);
    static void* operator new(size_t, void* p) { return p; }
    char storage[0x22680];
};

Callback_FUN_142627e60* FUN_1425e1530(void* a, void* b, void* const& c, void* const& d, void* const& e, void* const& f, void* g)
{
    return new (DAT_1465a34b8(sizeof(Callback_FUN_142627e60))) Callback_FUN_142627e60(a, b, c, d, e, f, g);
}
}   // namespace f4m_1425e1530

// @f4 0x1425e15e0
namespace f4m_1425e15e0 {
extern "C" {
    extern void* const DAT_1465a34b8;
}

namespace FUN_14262bf40 {
struct Obj {
    Obj(void*, void*, void*, void*);
};
}

// src: reasoned -- placement-new factory; constructor binds by namespace name
FUN_14262bf40::Obj* FUN_1425e15e0(void* a, void* b, void* c, void* d)
{
    return new (((void* (*)(size_t))DAT_1465a34b8)(0x22668)) FUN_14262bf40::Obj(a, b, c, d);
}
}   // namespace f4m_1425e15e0

// @f4 0x1425e1660
namespace f4m_1425e1660 {
extern void* (*DAT_1465a34b8)(size_t);
class _FUN_14262d400 { public: _FUN_14262d400(void*,void*,void*,void*,void*); };
_FUN_14262d400* FUN_1425e1660(void* first,void* second,void* const& third,void* fourth,void* fifth) {
 return new(DAT_1465a34b8(0x22668)) _FUN_14262d400(first,second,third,fourth,fifth);
}
}   // namespace f4m_1425e1660

// @f4 0x1425e16f0
namespace f4m_1425e16f0 {
typedef unsigned __int64 (*AllocateFn)(unsigned __int64 size);
extern AllocateFn DAT_1465a34b8;

inline void* operator new(size_t, void* place) { return place; }
inline void operator delete(void*, void*) {}

namespace FUN_14262e120 {
struct UgcFlagRequest {
    char storage[0x22668];
    UgcFlagRequest(__int64 user, __int64 info, char* contentId, char* message, int abuseType, __int64 callback);
};
}

// bnet::_impl::Memory::New<bnet::UgcFlagRequest, ...>  // src: PDB 1.10.155
__int64 FUN_1425e16f0(__int64 user, __int64 info, char** contentId, char** message, int* abuseType, __int64 callback)
{
    void* memory = (void*)DAT_1465a34b8(0x22668);
    return (__int64)new (memory) FUN_14262e120::UgcFlagRequest(user, info, *contentId, *message, *abuseType, callback);
}
}   // namespace f4m_1425e16f0

// @f4 0x1425e1790
namespace f4m_1425e1790 {
extern void* (*DAT_1465a34b8)(size_t);
class _FUN_142628cf0 { public: _FUN_142628cf0(void*,void*,void*,void*,void*,void*,void*,void*); };
_FUN_142628cf0* FUN_1425e1790(void* first,void* second,void* const& third,void* const& fourth,void* const& fifth,void* const& sixth,void* const& seventh,void* eighth) {
 return new(DAT_1465a34b8(0x22680)) _FUN_142628cf0(first,second,third,fourth,fifth,sixth,seventh,eighth);
}
}   // namespace f4m_1425e1790

// @f4 0x1425e1850
namespace f4m_1425e1850 {
extern "C" { extern void* const DAT_1465a34b8; }

// src: placement-new with out-of-line throwing ctor (FUN_142628de0)
namespace FUN_142628de0 {
struct Obj {
  Obj(void*, void*, void*, void*, void*, void*, void*);
};
}

void* FUN_1425e1850(void* a1, void* a2, void** a3, void** a4,
                    void** a5, void** a6, void* a7) // src: reasoned
{
  return new (((void* (*)(unsigned long long))DAT_1465a34b8)(0x22680))
      FUN_142628de0::Obj(a1, a2, *a3, *a4, *a5, *a6, a7);
}
}   // namespace f4m_1425e1850

// @f4 0x1425e1900
namespace f4m_1425e1900 {
// Creates a bnet::UgcListBlacklistedRequest with the bnet allocator.
extern void* (*DAT_1465a34b8)(unsigned __int64 size); // bnet allocate
extern void (*DAT_1465a34c0)(void* p);                 // bnet free

namespace bnet {

class Session;
class BlacklistCallback;

class UgcListBlacklistedRequest
{
public:
    UgcListBlacklistedRequest(const Session* session, const BlacklistCallback& callback);
    char data[0x22668];
};

}

bnet::UgcListBlacklistedRequest* FUN_1425e1900(const bnet::Session* session, const bnet::BlacklistCallback& callback)
{
    void* mem = DAT_1465a34b8(sizeof(bnet::UgcListBlacklistedRequest));
    return new (mem) bnet::UgcListBlacklistedRequest(session, callback);
}
}   // namespace f4m_1425e1900

// @f4 0x1425e1960
namespace f4m_1425e1960 {
// src: reasoned. Bethesda.net job factory: allocates a 0x22668-byte request job through the library's allocation hook
// and constructs it from the five arguments (the third one a 16-byte value passed by reference). The job constructor is unnamed in the
// symbol map, so its class sits in a FUN_<address> namespace.

extern void* (*DAT_1465a34b8)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    // src: reasoned (16-byte value the job copies)
    struct RequestKey
    {
        const void* pFirst;
        const void* pSecond;
    };

    namespace FUN_14263d230
    {
        // The request job; its constructor is unnamed in the symbol map.
        struct Job
        {
            Job(const void* apArg1, const void* apArg2, const RequestKey& arKey, const void* apArg4, const void* apArg5);

            char data[0x22668];
        };
    }
    using FUN_14263d230::Job;

    Job* FUN_1425e1960(const void* apArg1, const void* apArg2, const RequestKey& arKey, const void* apArg4, const void* apArg5)
    {
        return new (DAT_1465a34b8(sizeof(Job))) Job(apArg1, apArg2, arKey, apArg4, apArg5);
    }
}
}   // namespace f4m_1425e1960

// @f4 0x1425e19f0
namespace f4m_1425e19f0 {
extern "C" {
    extern void* const DAT_1465a34b8;
}

namespace FUN_14263d140 {
struct Obj {
    Obj(void*, void*, void*, void*);
};
}

// src: reasoned -- placement-new factory; constructor binds by namespace name
FUN_14263d140::Obj* FUN_1425e19f0(void* a, void* b, void* c, void* d)
{
    return new (((void* (*)(size_t))DAT_1465a34b8)(0x22668)) FUN_14263d140::Obj(a, b, c, d);
}
}   // namespace f4m_1425e19f0

// @f4 0x1425e1a70
namespace f4m_1425e1a70 {
// src: REASONED (factory: allocate a fixed-size block through the game allocator and construct in place)

extern void* (*DAT_1465a34b8)(int numBytes);

// The request object lives at 0x22668 bytes and is constructed by 0x14262f850,
// which has no name of its own, so its class is named after that address and the
// construction call binds to it.
namespace FUN_14262f850
{
struct Object
{
    Object(void* arg1, unsigned char arg2, void* arg3);
    ~Object();
    static void* operator new(size_t numBytes, void* where) { return where; }
    static void operator delete(void* object, void* where) {}
    unsigned char storage[0x22668];
};
}

void* FUN_1425e1a70(void* arg1, unsigned char* arg2, void* arg3)
{
    FUN_14262f850::Object* object = (FUN_14262f850::Object*)DAT_1465a34b8(0x22668);
    return new (object) FUN_14262f850::Object(arg1, *arg2, arg3);
}
}   // namespace f4m_1425e1a70

// @f4 0x1425e1ae0
namespace f4m_1425e1ae0 {
extern "C" {
    extern void* const DAT_1465a34b8;
}

namespace FUN_14262e570 {
struct Obj {
    Obj(void*, void*, void*, void*);
};
}

// src: reasoned -- placement-new factory; constructor binds by namespace name
FUN_14262e570::Obj* FUN_1425e1ae0(void* a, void* b, void* c, void* d)
{
    return new (((void* (*)(size_t))DAT_1465a34b8)(0x22668)) FUN_14262e570::Obj(a, b, c, d);
}
}   // namespace f4m_1425e1ae0

// @f4 0x1425e1b60
namespace f4m_1425e1b60 {
extern "C" {
    extern void* const DAT_1465a34b8;
}

namespace FUN_14262e570 {
struct Obj {
    Obj(void*, void*, void*, void*);
};
}

// src: reasoned -- placement-new factory; constructor binds by namespace name
FUN_14262e570::Obj* FUN_1425e1b60(void* a, void* b, void* c, void* d)
{
    return new (((void* (*)(size_t))DAT_1465a34b8)(0x22668)) FUN_14262e570::Obj(a, b, c, d);
}
}   // namespace f4m_1425e1b60

// @f4 0x1425e1be0
namespace f4m_1425e1be0 {
extern "C" {
    extern void* const DAT_1465a34b8;
}

namespace FUN_14262e570 {
struct Obj {
    Obj(void*, void*, void*, void*);
};
}

// src: reasoned -- placement-new factory; constructor binds by namespace name
FUN_14262e570::Obj* FUN_1425e1be0(void* a, void* b, void* c, void* d)
{
    return new (((void* (*)(size_t))DAT_1465a34b8)(0x22668)) FUN_14262e570::Obj(a, b, c, d);
}
}   // namespace f4m_1425e1be0

// @f4 0x1425e1c60
namespace f4m_1425e1c60 {
typedef unsigned __int64 (*AllocateFn)(unsigned __int64 size);
extern AllocateFn DAT_1465a34b8;

inline void* operator new(size_t, void* place) { return place; }
inline void operator delete(void*, void*) {}

namespace FUN_142631aa0 {
struct UgcListDlcRequest {
    char storage[0x22668];
    UgcListDlcRequest(void* globalInfo, void* callback);
};
}

// bnet::_impl::Memory::New<bnet::UgcListDlcRequest>  // src: PDB 1.10.155
void* FUN_1425e1c60(void* globalInfo, void* callback)
{
    void* memory = (void*)DAT_1465a34b8(0x22668);
    return new (memory) FUN_142631aa0::UgcListDlcRequest(globalInfo, callback);
}
}   // namespace f4m_1425e1c60

// @f4 0x1425e1cc0
namespace f4m_1425e1cc0 {
extern void* (*DAT_1465a34b8)(size_t);

struct UgcListFeaturedContentRequest_FUN_14263c910 {
    UgcListFeaturedContentRequest_FUN_14263c910(void* a, void* b, void* c, void* d, void* e);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char storage[0x22668];
};

UgcListFeaturedContentRequest_FUN_14263c910* FUN_1425e1cc0(void* a, void* b, void* c, void* d, void* e)
{
    return new (DAT_1465a34b8(sizeof(UgcListFeaturedContentRequest_FUN_14263c910))) UgcListFeaturedContentRequest_FUN_14263c910(a, b, c, d, e);
}
}   // namespace f4m_1425e1cc0

// @f4 0x1425e1d50
namespace f4m_1425e1d50 {
namespace bnet { class Session; }
namespace bnet { class UgcContentListCallback; }
namespace bnet { class UgcListFeaturedContentRequest {
public:
    UgcListFeaturedContentRequest(char const *, bnet::Session const *, char const *, bnet::UgcContentListCallback const &);
}; }
extern void* (*DAT_1465a34b8)(size_t);

// src: reasoned from the allocation and UgcListFeaturedContentRequest constructor
bnet::UgcListFeaturedContentRequest* CreateUgcListFeaturedContentRequest(char const * first, bnet::Session const * second, char const * third, bnet::UgcContentListCallback const & fourth) {
    void* storage = DAT_1465a34b8(140904);
    return new (storage) bnet::UgcListFeaturedContentRequest(first, second, third, fourth);
}
}   // namespace f4m_1425e1d50

// @f4 0x1425e1dd0
namespace f4m_1425e1dd0 {
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

namespace bnet {
class Session;
struct UgcListFeaturedContentOptions;
class UgcContentListCallback;
class UgcListFeaturedContentRequest {
public:
    UgcListFeaturedContentRequest(Session const*, char const*, UgcListFeaturedContentOptions const&, UgcContentListCallback const&);
};
}

// FUN_1425e1dd0: allocate a 0x22668-byte request and construct it in place.
// src: reasoned (same allocator/placement-new pattern as 0x1426587d0).
void* FUN_1425e1dd0(bnet::Session const* a1, char const* a2,
                    bnet::UgcListFeaturedContentOptions const& a3,
                    bnet::UgcContentListCallback const& a4)
{
    return new (DAT_1465a34b8(0x22668)) bnet::UgcListFeaturedContentRequest(a1, a2, a3, a4);
}
}   // namespace f4m_1425e1dd0

// @f4 0x1425e1e50
namespace f4m_1425e1e50 {
namespace bnet { class Session; }
namespace bnet { class UgcContentListCallback; }
namespace bnet { class UgcListFeaturedContentRequest {
public:
    UgcListFeaturedContentRequest(bnet::Session const *, char const *, bnet::UgcContentListCallback const &);
}; }
extern void* (*DAT_1465a34b8)(size_t);

// src: reasoned from the allocation and UgcListFeaturedContentRequest constructor
bnet::UgcListFeaturedContentRequest* CreateUgcListFeaturedContentRequest(bnet::Session const * first, char const * second, bnet::UgcContentListCallback const & third) {
    void* storage = DAT_1465a34b8(140904);
    return new (storage) bnet::UgcListFeaturedContentRequest(first, second, third);
}
}   // namespace f4m_1425e1e50

// @f4 0x1425e1ec0
namespace f4m_1425e1ec0 {
namespace bnet { class Session; }
namespace bnet { struct UgcListFeaturedContentOptions; }
namespace bnet { class UgcContentListCallback; }
namespace bnet { class UgcListFeaturedContentRequest {
public:
    UgcListFeaturedContentRequest(bnet::Session const *, char const *, bnet::UgcListFeaturedContentOptions const &, bnet::UgcContentListCallback const &);
}; }
extern void* (*DAT_1465a34b8)(size_t);

// src: reasoned from the allocation and UgcListFeaturedContentRequest constructor
bnet::UgcListFeaturedContentRequest* CreateUgcListFeaturedContentRequest(bnet::Session const * first, char const * second, bnet::UgcListFeaturedContentOptions const & third, bnet::UgcContentListCallback const & fourth) {
    void* storage = DAT_1465a34b8(140904);
    return new (storage) bnet::UgcListFeaturedContentRequest(first, second, third, fourth);
}
}   // namespace f4m_1425e1ec0

// @f4 0x1425e1f40
namespace f4m_1425e1f40 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace bnet { class Session; }
namespace bnet { class UgcContentListCallback; }
namespace bnet { class UgcListFeaturedContentRequest {
public:
    UgcListFeaturedContentRequest(bnet::Session const *, char const *, bnet::UgcContentListCallback const &);
}; }
extern void* (*DAT_1465a34b8)(size_t);

// src: reasoned from the allocation and UgcListFeaturedContentRequest constructor
bnet::UgcListFeaturedContentRequest* CreateUgcListFeaturedContentRequest_1425e1f40(bnet::Session const * first, char const * second, bnet::UgcContentListCallback const & third) {
    void* storage = DAT_1465a34b8(140904);
    return new (storage) bnet::UgcListFeaturedContentRequest(first, second, third);
}
}   // namespace f4m_1425e1f40

// @f4 0x1425e1fb0
namespace f4m_1425e1fb0 {
namespace bnet { class Session; }
namespace bnet { class UgcContentListCallback; }
class Obj_FUN_1426374b0 {
public:
    Obj_FUN_1426374b0(bnet::Session const *, char const *, bnet::UgcContentListCallback const &);
};
extern void* (*DAT_1465a34b8)(size_t);

// reasoned from the allocation and constructor
Obj_FUN_1426374b0* FUN_1425e1fb0(bnet::Session const * first, char const * second, bnet::UgcContentListCallback const & third) {
    void* storage = DAT_1465a34b8(140904);
    return new (storage) Obj_FUN_1426374b0(first, second, third);
}
}   // namespace f4m_1425e1fb0
