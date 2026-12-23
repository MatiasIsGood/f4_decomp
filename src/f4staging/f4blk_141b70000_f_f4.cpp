// src/f4staging/f4blk_141b70000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x141b7f0f0
namespace f4m_141b7f0f0 {
struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSResource {
enum ErrorCode {
    kErrorNone = 0,
    kErrorNotExist = 1,
    kErrorInvalidPath = 2
};

class Stream;
class LocationTraverser;

class Location {
public:
    virtual ~Location();
    virtual void Unknown08();  // slots +0x08 and +0x10 are not used here
    virtual void Unknown10();
    // Rejects a null path before asking the location.
    ErrorCode CreateStream(const char* apPath, BSTSmartPointer<Stream>& aspStream, Location*& aprLocation, bool abWritable, LocationTraverser* apTraverser)
    {
        return apPath ? DoCreateStream(apPath, aspStream, aprLocation, abWritable, apTraverser) : kErrorInvalidPath;
    }

    virtual ErrorCode DoCreateStream(const char* apPath, BSTSmartPointer<Stream>& aspStream, Location*& aprLocation, bool abWritable, LocationTraverser* apTraverser);  // +0x18
};

namespace {
// Opens a stream from the first location that has the path.
template <class T>
class TCreateStreamFunctor {
public:
    ErrorCode operator()(Location* apLocation, const char* apPath)
    {
        return apLocation->CreateStream(apPath, rspStream, rpLocation, bWritable, pTraverser);
    }

    T& rspStream;              // +0x00
    Location*& rpLocation;     // +0x08
    LocationTraverser* pTraverser;  // +0x10
    bool bWritable;            // +0x18
};

class GlobalLocations {
public:
    struct Node {
        Node* pNext;
        Location* pLocation;
    };

    template <class F>
    ErrorCode Traverse(const char* apPath, F& arFunctor);

    uint8_t auiData00[0x14];
    BSSpinLock kLock;  // +0x14
    uint32_t uiData1C;
    Node* pHead;       // +0x20
};
}

// src: PC_PDB_2019 0x141b7f0f0
template <>
ErrorCode GlobalLocations::Traverse<TCreateStreamFunctor<BSTSmartPointer<Stream> > >(const char* apPath, TCreateStreamFunctor<BSTSmartPointer<Stream> >& arFunctor)
{
    BSAutoLock<BSSpinLock> kAutoLock(kLock);
    ErrorCode eResult = kErrorNotExist;
    for (Node* pNode = pHead; pNode && eResult != kErrorNone; pNode = pNode->pNext)
        eResult = arFunctor(pNode->pLocation, apPath);
    return eResult;
}
}
}   // namespace f4m_141b7f0f0

// @f4 0x141b7f4f0
namespace f4m_141b7f4f0 {
struct S_141b7f4f0_Arg3
{
    uint64_t m_o0;
    uint64_t m_o8;
};

struct S_141b7f4f0_Item
{
    virtual ~S_141b7f4f0_Item() {}
    virtual void VFunc1() {}
    virtual void VFunc2() {}
    virtual void VFunc3() {}
    virtual void VFunc4() {}
    virtual void VFunc5() {}
    virtual void VFunc6() {}
    virtual uint32_t VFunc7(void*, uint64_t, uint64_t) { return 0; }
};

struct S_141b7f4f0_Node
{
    S_141b7f4f0_Node* m_o0;
    S_141b7f4f0_Item* m_o8;
};

struct S_141b7f4f0_LockGuard
{
    BSSpinLock* target;

    S_141b7f4f0_LockGuard(BSSpinLock* lock) : target(lock)
    {
        target->Lock(nullptr);
    }

    ~S_141b7f4f0_LockGuard()
    {
        if (target)
            target->Unlock();
    }
};

struct S_141b7f4f0
{
    uint64_t m_o0;
    uint64_t m_o8;
    uint32_t m_o10;
    BSSpinLock m_o14;
    uint32_t m_o1c;
    S_141b7f4f0_Node* m_o20;
};

uint32_t FUN_141b7f4f0(S_141b7f4f0* self, void* arg2, S_141b7f4f0_Arg3* arg3)
{
    S_141b7f4f0_LockGuard guard(&self->m_o14);
    uint32_t result = 1;
    for (S_141b7f4f0_Node* node = self->m_o20; node && result; node = node->m_o0)
    {
        result = node->m_o8->VFunc7(arg2, arg3->m_o0, arg3->m_o8);
    }
    return result;
}
}   // namespace f4m_141b7f4f0

// @f4 0x141b7f870
namespace f4m_141b7f870 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Elem_141b7f870 {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual uint32_t vf28(void* a, void* b);
};

struct Node_141b7f870 {
    Node_141b7f870* next;
    Elem_141b7f870* elem;
};

struct Obj_141b7f870 {
    uint8_t unk00[0x14];
    BSSpinLock lock;
    uint8_t unk1c[4];
    Node_141b7f870* head;
};

uint32_t FUN_141b7f870(Obj_141b7f870* self, void* arg1, void** arg2) {
    LockGuard guard(&self->lock);
    uint32_t ok = 1;
    for (Node_141b7f870* n = self->head; n && ok; n = n->next) {
        ok = n->elem->vf28(arg1, *arg2);
    }
    return ok;
}
}   // namespace f4m_141b7f870

// @f4 0x141b7fa20
namespace f4m_141b7fa20 {
extern "C" {
extern uint8_t DAT_142e138c8[];
extern uint8_t DAT_142e13ae8[];
extern uint8_t DAT_142e13828[];
extern uint8_t DAT_142c5bb68[];
extern void* DAT_145c07ec0;
extern void (__cdecl *DAT_142c5bb78)(void*);
void FUN_141b7da70(const char* prefix, void* a, void* b);
void FUN_141b71750(void* outWriter);
void* FUN_14125a350();
void FUN_141b71640(void* writer);
}

struct PrefixStream_141b7fa20 {
    void* vftable;
    uint8_t opened;
    uint8_t pad[7];
    void* context;
    void* allocator;

    PrefixStream_141b7fa20(void* ctx)
        : vftable(DAT_142e138c8), opened(0), context(ctx), allocator(DAT_145c07ec0) {}

    ~PrefixStream_141b7fa20() {
        vftable = DAT_142c5bb68;
        if (opened) {
            DAT_142c5bb78(this);
        }
    }

    void Process(const char* prefix, void* visitor) {
        typedef void (*ProcessFn)(PrefixStream_141b7fa20*, const char*, void*);
        ProcessFn* vt = reinterpret_cast<ProcessFn*>(vftable);
        vt[5](this, prefix, visitor);
    }
};

struct DirectoryVisitor_141b7fa20 {
    void* vftable;
    void* writer;
    void* target;
    void* remapTable;

    DirectoryVisitor_141b7fa20(void* targetPtr) : vftable(DAT_142e13ae8) {
        FUN_141b71750(&writer);
        target = targetPtr;
        remapTable = FUN_14125a350();
    }

    ~DirectoryVisitor_141b7fa20() {
        vftable = DAT_142e13ae8;
        FUN_141b71640(writer);
        vftable = DAT_142e13828;
    }
};

struct RegisterPrefixCtx_141b7fa20 {
    void* target;
    void* streamArg;
};

static __forceinline void ProcessFinalPrefix_141b7fa20(const char* prefix, RegisterPrefixCtx_141b7fa20* ctx) {
    void* target = ctx->target;
    PrefixStream_141b7fa20 stream(ctx->streamArg);
    DirectoryVisitor_141b7fa20 visitor(target);
    stream.Process(prefix, &visitor);
}

// Parses a comma-separated resource prefix list, registering intermediate prefixes and processing the final prefix.
// src: PC_PDB_2019 0x141b7fa20
void RegisterResourcePrefixes_141b7fa20(const char* str, RegisterPrefixCtx_141b7fa20* ctx) {
    char buf[260];
    char* out = nullptr;
    int ch = 0;
    int state = 0;
    while (state != 2) {
        switch (state) {
        case 0:
            ch = *str++;
            if (ch == 0) {
                state = 2;
            } else if (ch != '\t' && ch != ' ') {
                state = 1;
                out = buf;
            }
            break;
        case 1:
            switch (ch) {
            case 0:
                *out = 0;
                ProcessFinalPrefix_141b7fa20(buf, ctx);
                state = 2;
                break;
            case ',':
                *out = 0;
                FUN_141b7da70(buf, ctx->target, ctx->streamArg);
                state = 0;
                break;
            default:
                *out++ = static_cast<char>(ch);
                ch = *str++;
                break;
            }
            break;
        }
    }
}
}   // namespace f4m_141b7fa20

// @f4 0x141b7fb70
namespace f4m_141b7fb70 {
// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes with no
// member names are gaps named by their offset)

template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;

namespace BSResource
{
    enum ErrorCode;
    class Location;
    class LocationTraverser;
    struct Info;
    class Stream;
    class AsyncStream;
    class ArchiveFoundStreamCB;

    namespace Archive2
    {
        // src: PC_PDB_2019 0x141b6f6c0
        void Register(const char* apNameText, Location* apStart, ArchiveFoundStreamCB* apCB);
    }
}

// a .data pointer with no name in the shared map: a Location* the game's LocationTree construction reads (src: PDB 1.10.155)
extern BSResource::Location* DAT_145c07ec0;

namespace BSResource
{
    // src: PDB 1.10.155 (the destructor, the constructors, virtual slots 1 to 11 (overload groups in descending slot order), methods operator= and Unmount, static members, the size, 0x10, the member bMounted at its offset)
    class Location
    {
    public:
        Location(const BSResource::Location&);
        Location() : bMounted(false) {}
        void Unmount()
        {
            if (bMounted)
                DoUnmount();
        }
        BSResource::Location& operator=(const BSResource::Location&);

        virtual ~Location();
        virtual BSResource::ErrorCode DoMount();
        virtual void DoUnmount();
        virtual BSResource::ErrorCode DoCreateStream(const char*, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*) = 0;
        virtual BSResource::ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*);
        virtual BSResource::ErrorCode DoTraversePrefix(const char*, BSResource::LocationTraverser&) = 0;
        virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::LocationTraverser*);
        virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::Location*&);
        virtual BSResource::ErrorCode DoDelete(const char*);
        virtual const char* DoGetName() const;
        virtual unsigned int DoQBufferHint() const;
        virtual unsigned int DoGetMinimumAsyncPacketSize() const;

        static const unsigned int uiDefaultBufferHint;

        bool bMounted;
        uint8_t unknown009[0x7];
    };

    namespace
    {
        // src: PDB 1.10.155 (base, the constructor with its parameters apLhs and apRhs, the destructor, members at their offsets, the size, 0x20; virtual slots 0 to 11)
        struct LocationTree : public BSResource::Location
        {
            LocationTree(BSResource::Location* apLhs, BSResource::Location* apRhs) : pLhs(apLhs), pRhs(apRhs) {}
            virtual ~LocationTree() {}

            virtual BSResource::ErrorCode DoCreateStream(const char*, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*);
            virtual BSResource::ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*);
            virtual BSResource::ErrorCode DoTraversePrefix(const char*, BSResource::LocationTraverser&);
            virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::LocationTraverser*);
            virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::Location*&);
            virtual BSResource::ErrorCode DoDelete(const char*);

            BSResource::Location* pLhs;
            BSResource::Location* pRhs;
        };
    }

    // src: PDB 1.10.155
    // @f4-second-body 0x140195650
    Location::~Location()
    {
        Unmount();
    }

    // The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
    // The function is BSResource::RegisterArchive2List.
    // src: PDB 1.10.155 (the lambda type and its captures)
    class lambda_b53adc3627b1b03517965ef1a2189f62
    {
    public:
        void operator()(const char* apPath) const
        {
            LocationTree locs(apOptionalStart, DAT_145c07ec0);
            Archive2::Register(apPath, &locs, apCB);
        }

        BSResource::Location* apOptionalStart;
        BSResource::ArchiveFoundStreamCB* apCB;
    };
}

// BSResource::TraverseNameTextList<lambda_b53adc3627b1b03517965ef1a2189f62> (src: PDB 1.10.155): a function-template instance over a lambda type, written under its address placeholder.
void FUN_141b7fb70(const char* apNameTextList, const BSResource::lambda_b53adc3627b1b03517965ef1a2189f62& arFunctor)
{
    char name[260];
    char* pNamePtr = 0;
    int cCurrent = 0;
    const char* pPtr = apNameTextList;
    enum
    {
        EATWHITE = 0,
        PARSENAME = 1,
        DONE = 2
    } eState = EATWHITE;

    while (eState != DONE)
    {
        switch (eState)
        {
        case PARSENAME:
            if (cCurrent && cCurrent != ',')
            {
                *pNamePtr++ = (char)cCurrent;
                cCurrent = *pPtr++;
                break;
            }
            if (!cCurrent)
            {
                *pNamePtr = '\0';
                arFunctor(name);
                eState = DONE;
                break;
            }
            *pNamePtr = '\0';
            arFunctor(name);
            eState = EATWHITE;
            break;
        case EATWHITE:
            cCurrent = *pPtr++;
            if (!cCurrent)
            {
                eState = DONE;
                break;
            }
            if (cCurrent == '\t' || cCurrent == ' ')
                break;
            eState = PARSENAME;
            pNamePtr = name;
            break;
        case DONE:
            break;
        }
    }
}
}   // namespace f4m_141b7fb70

// @f4 0x141b7fcc0
namespace f4m_141b7fcc0 {
// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes with no
// member names are gaps named by their offset)

template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;

namespace BSResource
{
    enum ErrorCode;
    class Location;
    class LocationTraverser;
    struct Info;
    class Stream;
    class AsyncStream;
    class ArchiveFoundStreamCB;

    namespace Archive2
    {
        // src: PC_PDB_2019 0x141b6f6c0
        void Register(const char* apNameText, Location* apStart, ArchiveFoundStreamCB* apCB);
    }
}

// a .data pointer with no name in the shared map: a Location* the game's LocationTree construction reads (src: PDB 1.10.155)
extern BSResource::Location* DAT_145c07ec0;

namespace BSResource
{
    // src: PDB 1.10.155 (the destructor, the constructors, virtual slots 1 to 11 (overload groups in descending slot order), methods operator= and Unmount, static members, the size, 0x10, the member bMounted at its offset)
    class Location
    {
    public:
        Location(const BSResource::Location&);
        Location() : bMounted(false) {}
        void Unmount()
        {
            if (bMounted)
                DoUnmount();
        }
        BSResource::Location& operator=(const BSResource::Location&);

        virtual ~Location();
        virtual BSResource::ErrorCode DoMount();
        virtual void DoUnmount();
        virtual BSResource::ErrorCode DoCreateStream(const char*, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*) = 0;
        virtual BSResource::ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*);
        virtual BSResource::ErrorCode DoTraversePrefix(const char*, BSResource::LocationTraverser&) = 0;
        virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::LocationTraverser*);
        virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::Location*&);
        virtual BSResource::ErrorCode DoDelete(const char*);
        virtual const char* DoGetName() const;
        virtual unsigned int DoQBufferHint() const;
        virtual unsigned int DoGetMinimumAsyncPacketSize() const;

        static const unsigned int uiDefaultBufferHint;

        bool bMounted;
        uint8_t unknown009[0x7];
    };

    namespace
    {
        // src: PDB 1.10.155 (base, the constructor with its parameters apLhs and apRhs, the destructor, members at their offsets, the size, 0x20; virtual slots 0 to 11)
        struct LocationTree : public BSResource::Location
        {
            LocationTree(BSResource::Location* apLhs, BSResource::Location* apRhs) : pLhs(apLhs), pRhs(apRhs) {}
            virtual ~LocationTree() {}

            virtual BSResource::ErrorCode DoCreateStream(const char*, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*);
            virtual BSResource::ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*);
            virtual BSResource::ErrorCode DoTraversePrefix(const char*, BSResource::LocationTraverser&);
            virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::LocationTraverser*);
            virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::Location*&);
            virtual BSResource::ErrorCode DoDelete(const char*);

            BSResource::Location* pLhs;
            BSResource::Location* pRhs;
        };
    }

    // src: PDB 1.10.155
    // @f4-second-body 0x140195650
    Location::~Location()
    {
        Unmount();
    }

    // The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
    // It registers each non-empty archive name over a tree of the optional start location and the default one.
    // src: PDB 1.10.155 (the lambda type and its captures)
    class lambda_b84b2d7c5718d0dd3dbbd6fa14dd7d62
    {
    public:
        void operator()(const char* apPath) const
        {
            // Q14: local aggregate copy keeps load schedule before terminator
            lambda_b84b2d7c5718d0dd3dbbd6fa14dd7d62 a = { apOptionalStart, apCB };
            if (*apPath)
            {
                LocationTree locs(a.apOptionalStart, DAT_145c07ec0);
                Archive2::Register(apPath, &locs, a.apCB);
            }
        }

        BSResource::Location* apOptionalStart;
        BSResource::ArchiveFoundStreamCB* apCB;
    };
}

namespace BSResource
{
    template <class Fn>
    void TraverseNameTextList(const char* apNameTextList, const Fn& arFunctor);
}

// src: PC_PDB_2019 0x141b7fcc0
template <>
void BSResource::TraverseNameTextList<BSResource::lambda_b84b2d7c5718d0dd3dbbd6fa14dd7d62>(const char* apNameTextList, const BSResource::lambda_b84b2d7c5718d0dd3dbbd6fa14dd7d62& arFunctor)
{
    char name[260];
    char* pNamePtr = 0;
    int cCurrent = 0;
    const char* pPtr = apNameTextList;
    enum State { EATWHITE = 0, PARSENAME = 1, DONE = 2 };
    State eState = EATWHITE;

    while (eState != DONE)
    {
        switch (eState)
        {
        case PARSENAME:
            if (cCurrent && cCurrent != ',')
            {
                *pNamePtr++ = (char)cCurrent;
                cCurrent = *pPtr++;
                break;
            }
            if (!cCurrent)
            {
                *pNamePtr = '\0';
                arFunctor(name);
                eState = DONE;
                break;
            }
            *pNamePtr = '\0';
            arFunctor(name);
            eState = EATWHITE;
            break;
        case EATWHITE:
            cCurrent = *pPtr++;
            if (!cCurrent)
            {
                eState = DONE;
                break;
            }
            if (cCurrent == '\t' || cCurrent == ' ')
                break;
            eState = PARSENAME;
            pNamePtr = name;
            break;
        case DONE:
            break;
        }
    }
}
}   // namespace f4m_141b7fcc0
