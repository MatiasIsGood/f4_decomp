// src/f4staging/f4blk_1425e0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <stdint.h>

// @f4 0x1425e2020
namespace f4m_1425e2020 {
extern "C" {
    extern void* const DAT_1465a34b8;
}

namespace FUN_1426386b0 {
struct Obj {
    Obj(void*, void*, int, void*);
};
}

// src: reasoned -- placement-new factory, same allocator/placement-new pattern
// as the siblings in f4blk_1425e0000_o2.cpp (0x1425e15e0, 0x1425e1dd0).
// The third argument is dereferenced as a 32-bit value for the constructor.
FUN_1426386b0::Obj* FUN_1425e2020(void* a, void* b, int const* c, void* d)
{
    return new (((void* (*)(size_t))DAT_1465a34b8)(0x22668)) FUN_1426386b0::Obj(a, b, *c, d);
}
}   // namespace f4m_1425e2020

// @f4 0x1425e20a0
namespace f4m_1425e20a0 {
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

namespace FUN_14263db70 {
struct Obj {
    Obj(void* a, void* b, void* c, void* d);
};
}

// FUN_1425e20a0: allocate a 0x22668-byte object from the game allocator and
// construct it in place from three arguments and the word a pointer refers to.
// src: reasoned
void* FUN_1425e20a0(void* a, void* b, void** c, void* d)
{
    return new (DAT_1465a34b8(0x22668)) FUN_14263db70::Obj(a, b, *c, d);
}
}   // namespace f4m_1425e20a0

// @f4 0x1425e2120
namespace f4m_1425e2120 {
void operator delete(void*, void*) throw();

extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

class Big_FUN_14263ddc0
{
public:
    Big_FUN_14263ddc0(void* a1, void* a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7);
    static void* operator new(size_t size, void* ptr) { return ptr; }
    char data[0x22680];
};

Big_FUN_14263ddc0* FUN_1425e2120(void* a1, void* a2, const uint64_t& a3, const uint64_t& a4, const uint64_t& a5, const uint64_t& a6, uint64_t a7)
{
    void* mem = DAT_1465a34b8(sizeof(Big_FUN_14263ddc0));
    return new (mem) Big_FUN_14263ddc0(a1, a2, a3, a4, a5, a6, a7);
}
}   // namespace f4m_1425e2120

// @f4 0x1425e21d0
namespace f4m_1425e21d0 {
extern void* (*DAT_1465a34b8)(size_t);

class Object_FUN_14263de70
{
public:
    Object_FUN_14263de70(void* a, void* b, void* c, unsigned int d, void* e);
    static void* operator new(size_t, void* p) { return p; }
    char data[0x22668];
};

Object_FUN_14263de70* FUN_1425e21d0(void* a, void* b, void** c, unsigned int* d, void* e)
{
    return new (DAT_1465a34b8(sizeof(Object_FUN_14263de70))) Object_FUN_14263de70(a, b, *c, *d, e);
}
}   // namespace f4m_1425e21d0

// @f4 0x1425e2260
namespace f4m_1425e2260 {
extern "C" {
    extern void* const DAT_1465a34b8;
}

namespace FUN_14263e080 {
struct Obj {
    Obj(void*, void*, void*, int, void*);
};
}

// src: reasoned -- placement-new factory, same allocator/placement-new pattern
// as the siblings in f4blk_1425e0000_o2.cpp (0x1425e2020, 0x1425e15e0).
// The constructor's 4th argument is dereferenced as a qword, the 5th as a dword.
FUN_14263e080::Obj* FUN_1425e2260(void* a1, void* a2, void* const* a3, int const* a4, void* a5)
{
    return new (((void* (*)(size_t))DAT_1465a34b8)(0x22668)) FUN_14263e080::Obj(a1, a2, *a3, *a4, a5);
}
}   // namespace f4m_1425e2260

// @f4 0x1425e22f0
namespace f4m_1425e22f0 {
extern void* (*DAT_1465a34b8)(size_t);

class Object_FUN_14263f840
{
public:
    Object_FUN_14263f840(void* a, void* b, void* c, void* d, void* e);
    static void* operator new(size_t, void* p) { return p; }
    char data[0x22668];
};

Object_FUN_14263f840* FUN_1425e22f0(void* a, void* b, void** c, void** d, void* e)
{
    return new (DAT_1465a34b8(sizeof(Object_FUN_14263f840))) Object_FUN_14263f840(a, b, *c, *d, e);
}
}   // namespace f4m_1425e22f0

// @f4 0x1425e2380
namespace f4m_1425e2380 {
extern "C" void* (*DAT_1465a34b8)(unsigned long long);
namespace FUN_14263f580 {
struct Stack { void* value; unsigned char flag; };
struct Obj {
    Obj(void* a, void* b, void* c, void* d, void* e, Stack* s, void* g);
};
}
// FUN_1425e2380: allocate a 0x22668-byte object and construct it in place. src: reasoned
void* FUN_1425e2380(void* a1, void* a2, void** a3, void** a4, void** a5, void** a6, void* a7)
{
    FUN_14263f580::Stack s;
    return new (DAT_1465a34b8(0x22668)) FUN_14263f580::Obj(
        a1, a2, *a3, *a4, *a5, (s.flag = 1, s.value = *a6, &s), a7);
}
}   // namespace f4m_1425e2380

// @f4 0x1425e2440
namespace f4m_1425e2440 {
void operator delete(void*, void*) throw();

extern "C" {
    extern void* (*DAT_1465a34b8)(size_t);
}

struct InitParam {
    uint64_t field0;
    bool flag;
    InitParam() : flag(false) {}
};

struct _FUN_14263f580 {
    uint8_t body[0x22668];

    static void* operator new(size_t, void* p) {
        return p;
    }

    _FUN_14263f580(void* a1, void* a2, void* a3, void* a4, void* a5, const InitParam& a6, void* a7);
};

// src: reasoned name 0x1425e2440
_FUN_14263f580* CreateAllocatedObject(void* a1, void* a2, void** a3, void** a4, void** a5, void* a6, void* a7) {
    (void)a6;
    void* mem = DAT_1465a34b8(sizeof(_FUN_14263f580));
    return new (mem) _FUN_14263f580(a1, a2, *a3, *a4, *a5, InitParam(), a7);
}
}   // namespace f4m_1425e2440

// @f4 0x1425e2780
namespace f4m_1425e2780 {
// src: PC_PDB_2019 0x1425e2780
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1425e2780 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1425e2780();
};

void FUN_1425942c0(void* apThis);

FixedVectorImpl2_1425e2780::FixedVectorImpl2_1425e2780()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_1425942c0(this);
}
}   // namespace f4m_1425e2780

// @f4 0x1425e27c0
namespace f4m_1425e27c0 {

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { last = first; }

    char* first;
    char* last;
    char* end;
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const char* text) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(text);
    }
    void Append(const char* text);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString<char, 10, 1, 1, StdAllocator<char>>::FixedString(const char*);
}  // namespace _detail
}  // namespace _impl
}  // namespace bnet

}   // namespace f4m_1425e27c0

// @f4 0x1425e28a0
namespace f4m_1425e28a0 {
extern const char DAT_142c4c18c;

namespace bnet
{
namespace _impl
{
    template <class T>
    class StdAllocator
    {
    };

namespace _detail
{
    template <class CharT, class Alloc>
    struct DynBuffer
    {
        CharT* pFirst;
        CharT* pLast;
        CharT* pEnd;

        DynBuffer()
            : pFirst(0)
            , pLast(0)
            , pEnd(0)
        {
        }

        void Clear()
        {
            pLast = pFirst;
        }

        ~DynBuffer();
    };

    template <class CharT, int N, int A, int B, class Alloc>
    class FixedString
    {
    private:
        DynBuffer<CharT, Alloc> kDynBuf;
        size_t ulLength;
        CharT cBuf[N];

        void Clear()
        {
            ulLength = 0;
            cBuf[0] = 0;
            kDynBuf.Clear();
        }

        void Append(const char* apText);

    public:
        FixedString()
            : ulLength(0)
        {
            Clear();
        }

        explicit FixedString(const char* apText)
            : ulLength(0)
        {
            Clear();
            Append(apText);
        }

        ~FixedString();
    };
}
}
}

typedef bnet::_impl::_detail::FixedString<char, 10, 1, 1, bnet::_impl::StdAllocator<char> > BnetFixedString10;
typedef bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> > BnetFixedString32;

BnetFixedString32* FUN_1425e5c50(BnetFixedString32* apStr, const char* apFmt, ...);

class BnetRecordEntry
{
public:
    BnetRecordEntry(const char* apText, uint32_t auiFirstValue, uint32_t auiSecondValue);

    BnetFixedString10 kFirst;
    BnetFixedString32 kSecond;
    BnetFixedString32 kThird;
};

// src: reasoned (bnet FixedString record constructor)
BnetRecordEntry::BnetRecordEntry(const char* apText, uint32_t auiFirstValue, uint32_t auiSecondValue)
    : kFirst(apText)
{
    FUN_1425e5c50(&kSecond, &DAT_142c4c18c, auiFirstValue);
    FUN_1425e5c50(&kThird, &DAT_142c4c18c, auiSecondValue);
}
}   // namespace f4m_1425e28a0

// @f4 0x1425e2970
namespace f4m_1425e2970 {
// An object with a flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    bool flag;

    void FUN_1425e2970();
};

// Clears the flag if it is set.
void Object::FUN_1425e2970()
{
    if (flag)
        flag = false;
}
}   // namespace f4m_1425e2970

// @f4 0x1425e2980
namespace f4m_1425e2980 {
// An object with a flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    bool flag;

    void FUN_1425e2980();
};

// Clears the flag if it is set.
void Object::FUN_1425e2980()
{
    if (flag)
        flag = false;
}
}   // namespace f4m_1425e2980

// @f4 0x1425e2990
namespace f4m_1425e2990 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void FUN_1425e2990(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_1425e2990

// @f4 0x1425e29a0
namespace f4m_1425e29a0 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void FUN_1425e29a0(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_1425e29a0

// @f4 0x1425e29b0
namespace f4m_1425e29b0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425e29b0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425e29b0

// @f4 0x1425e29f0
namespace f4m_1425e29f0 {
extern uint64_t (*DAT_1465a34c0)(uint64_t);

void FUN_1425e29f0(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x70);
    if (!(value131 == 0)) {
        DAT_1465a34c0(value131);
        *reinterpret_cast<uint64_t*>(arg1 + 0x70) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x78) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x80) = static_cast<uint64_t>(0);
    }
    const uint64_t value451 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value451 == 0)) {
        DAT_1465a34c0(value451);
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x38) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x40) = static_cast<uint64_t>(0);
    }
    const uint64_t value721 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value721 == 0)) {
        DAT_1465a34c0(value721);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_1425e29f0

// @f4 0x1425e2a60
namespace f4m_1425e2a60 {
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace FUN_14263db70
    {
        struct Job
        {
            Job(const void* apArg1, Tag akTag, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using FUN_14263db70::Job;

    namespace FUN_1425e0700
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using FUN_1425e0700::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy FUN_1425f5910(const JobPtr& arJob);
    };
}

extern bnet::JobManager* DAT_1466a3978;

namespace bnet
{
AsyncOperationProxy FUN_1425e2a60(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return DAT_1466a3978->FUN_1425f5910(JobPtr(new (DAT_1465a34b8(sizeof(Job)))
        Job(apArg1, Tag(), apArg2, apArg3)));
}
}
}   // namespace f4m_1425e2a60

// @f4 0x1425e2b20
namespace f4m_1425e2b20 {
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag_1425e2b20
    {
        Tag_1425e2b20() {}
        Tag_1425e2b20(const Tag_1425e2b20&) {}
    };

    struct Session;

    namespace FUN_14263e490
    {
        struct Job_1425e2b20
        {
            Job_1425e2b20(Session* apSession, Tag_1425e2b20 akTag, const void* apArg1, const void* apArg2, int aiArg3, const void* apArg4);

            char data[0x22668];
        };
    }
    using FUN_14263e490::Job_1425e2b20;

    namespace FUN_1425e0700
    {
    struct JobPtr_1425e2b20
    {
        JobPtr_1425e2b20(Job_1425e2b20* apJob);
        ~JobPtr_1425e2b20()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job_1425e2b20* pJob;
        void (*pDeleter)(Job_1425e2b20*);
    };
    }
    using FUN_1425e0700::JobPtr_1425e2b20;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager_1425e2b20
    {
        AsyncOperationProxy FUN_1425f5910(const JobPtr_1425e2b20& arJob);
    };
}

extern bnet::JobManager_1425e2b20* DAT_1466a3978;

namespace bnet
{
AsyncOperationProxy FUN_1425e2b20(Session* apSession, const void* apArg1, const void* apArg2, int aiArg3, const void* apArg4)
{
    return DAT_1466a3978->FUN_1425f5910(JobPtr_1425e2b20(new (DAT_1465a34b8(sizeof(Job_1425e2b20)))
        Job_1425e2b20(apSession, Tag_1425e2b20(), apArg1, apArg2, aiArg3, apArg4)));
}
}
}   // namespace f4m_1425e2b20

// @f4 0x1425e2bf0
namespace f4m_1425e2bf0 {
struct _FUN_142628ef0;
struct _FUN_1425e0700;
struct InitTag {
    InitTag() {}
};

namespace bnet {
class AsyncOperationProxy {
public:
    void* ptr;
    void (*deleter)(void*);
    ~AsyncOperationProxy();
};
}

struct ObjectManager {
    bnet::AsyncOperationProxy FUN_1425f5910(const _FUN_1425e0700& handle);
};

extern "C" {
extern void* (*DAT_1465a34b8)(size_t);
extern ObjectManager* DAT_1466a3978;
}

void operator delete(void*, void*) throw();

struct _FUN_142628ef0 {
    uint8_t data[0x22668];

    _FUN_142628ef0(void* a1, const InitTag& a2, void* a3, void* a4, void* a5);

    static void* operator new(size_t, void* p) {
        return p;
    }
};

struct _FUN_1425e0700 {
    void* ptr;
    void (*dtor)(void*);

    _FUN_1425e0700(_FUN_142628ef0* obj);
    ~_FUN_1425e0700() {
        if (dtor) {
            dtor(ptr);
        }
    }
};

// src: PC_PDB_2019 0x1425e2bf0
bnet::AsyncOperationProxy FUN_1425e2bf0(void* a1, void* a2, void* a3, void* a4) {
    return DAT_1466a3978->FUN_1425f5910(
        _FUN_1425e0700(new (DAT_1465a34b8(sizeof(_FUN_142628ef0))) _FUN_142628ef0(a1, InitTag(), a2, a3, a4)));
}
}   // namespace f4m_1425e2bf0

// @f4 0x1425e2cd0
namespace f4m_1425e2cd0 {
// src: string "/ugc-workshop/list" in 0x1425e2cd0
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
    };

    class UgcBrowseRequest
    {
    public:
        UgcBrowseRequest(void* apSession, void* apTag, void* apPath, void* apListener, void* apOwner, void* apContext,
            void* apCallback);

        char data[0x22668];
    };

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

    namespace FUN_1425e0700
    {
        struct JobPtr
        {
            JobPtr(UgcBrowseRequest* apJob);
            ~JobPtr()
            {
                if (pDeleter)
                    pDeleter(pJob);
                pJob = 0;
            }

            UgcBrowseRequest* pJob;
            void (*pDeleter)(UgcBrowseRequest*);
        };
    }
    using FUN_1425e0700::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy FUN_1425f5910(const JobPtr& arJob);
    };
}

extern bnet::JobManager* DAT_1466a3978;

namespace bnet
{
    AsyncOperationProxy FUN_1425e2cd0(void* apSession, Owner* apOwner, void* apCallback)
    {
        Tag kTag;
        return DAT_1466a3978->FUN_1425f5910(JobPtr(new (DAT_1465a34b8(sizeof(UgcBrowseRequest)))
            UgcBrowseRequest(apSession, &kTag, const_cast<char*>("/ugc-workshop/list"), static_cast<OwnerListener*>(apOwner), apOwner,
                static_cast<OwnerContext*>(apOwner), apCallback)));
    }
}
}   // namespace f4m_1425e2cd0

// @f4 0x1425e2dc0
namespace f4m_1425e2dc0 {
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace FUN_14262bf40
    {
        struct Job
        {
            Job(const void* apArg1, Tag akTag, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using FUN_14262bf40::Job;

    namespace FUN_1425e0700
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using FUN_1425e0700::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy FUN_1425f5910(const JobPtr& arJob);
    };
}

extern bnet::JobManager* DAT_1466a3978;

namespace bnet
{
AsyncOperationProxy FUN_1425e2dc0(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return DAT_1466a3978->FUN_1425f5910(JobPtr(new (DAT_1465a34b8(sizeof(Job)))
        Job(apArg1, Tag(), apArg2, apArg3)));
}
}
}   // namespace f4m_1425e2dc0

// @f4 0x1425e2e80
namespace f4m_1425e2e80 {
// src: string in the exe ("/ugc-content/remove"), reasoned name bnet::UgcContentRemove (0x1425e2e80)
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;
    struct SessionRef
    {
        Session* pSession;
    };

    namespace FUN_1426249a0
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const char* apPath, int aiMethod, const void* apArg2);

            char data[0x22668];
        };
    }
    using FUN_1426249a0::Job;

    namespace FUN_1425e0700
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using FUN_1425e0700::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy FUN_1425f5910(const JobPtr& arJob);
    };
}

extern bnet::JobManager* DAT_1466a3978;

namespace bnet
{
AsyncOperationProxy FUN_1425e2e80(const SessionRef& arSession, const void* apArg1, const void* apArg2)
{
    Session* pSession = arSession.pSession;
    return DAT_1466a3978->FUN_1425f5910(JobPtr(new (DAT_1465a34b8(sizeof(Job)))
        Job(pSession, Tag(), apArg1, "/ugc-content/remove", 3, apArg2)));
}
}
}   // namespace f4m_1425e2e80
