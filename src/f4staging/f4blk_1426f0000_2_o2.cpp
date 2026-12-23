// src/f4staging/f4blk_1426f0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>

// @f4 0x1426f2010
namespace f4m_1426f2010 {
extern void* DAT_143079d78[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1426f2010(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143079d78;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1426f2010

// @f4 0x1426f2050
namespace f4m_1426f2050 {
extern void* DAT_143079df0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1426f2050(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143079df0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1426f2050

// @f4 0x1426f20e0
namespace f4m_1426f20e0 {
struct Node_1426f20e0 {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node_1426f20e0* next;
    };
    uint32_t count;
};

struct Tree_1426f20e0;
extern "C" void FUN_1426f14b0(Tree_1426f20e0* self, void** child, void* scratch, bool flag);
extern "C" void FUN_141b138c0(Tree_1426f20e0* self, void* node);
extern "C" void FUN_141b13890(Tree_1426f20e0* self);

struct Tree_1426f20e0 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_1426f20e0* root;
    Node_1426f20e0* freeList;

    void FUN_1426f20e0();
};

void Tree_1426f20e0::FUN_1426f20e0() {
    Node_1426f20e0* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                FUN_1426f14b0(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            FUN_1426f14b0(this, p, &scratch, true);
        }
        FUN_141b138c0(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_1426f20e0* cur = freeList; cur != nullptr; ) {
        Node_1426f20e0* p = cur;
        cur = cur->next;
        FUN_141b138c0(this, p);
    }
    size = 0;
    FUN_141b13890(this);
}
}   // namespace f4m_1426f20e0

// @f4 0x1426f21c0
namespace f4m_1426f21c0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1426f21c0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1426f21c0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1426f21c0

// @f4 0x1426f21e0
namespace f4m_1426f21e0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1426f21e0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1426f21e0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1426f21e0

// @f4 0x1426f2200
namespace f4m_1426f2200 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1426f2200();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1426f2200()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1426f2200

// @f4 0x1426f2220
namespace f4m_1426f2220 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1426f2220();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1426f2220()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1426f2220

// @f4 0x1426f2240
namespace f4m_1426f2240 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1426f2240();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1426f2240()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1426f2240

// @f4 0x1426f2260
namespace f4m_1426f2260 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1426f2260();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1426f2260()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1426f2260

// @f4 0x1426f2350
namespace f4m_1426f2350 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_1426f2350(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_1426f2350

// @f4 0x1426f2390
namespace f4m_1426f2390 {
// Releases the object held by a smart pointer and reports the release to the
// allocation tracker.  The tracker is bypassed while its state is 2.

extern "C" {
void FUN_142718050(void* ptr);
void FUN_141b0f450(void* tracker, void* state);
void FUN_141b0f2e0(void* tracker, void* ptr, void* tag);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
}

extern "C" long _InterlockedDecrement(volatile long* value);

struct RefCounted {
    long refCount;
};

struct ManagedPointer {
    RefCounted* object;

    ManagedPointer* FUN_1426f2390(unsigned int flags);
};

ManagedPointer* ManagedPointer::FUN_1426f2390(unsigned int flags) {
    RefCounted* object = this->object;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            FUN_142718050(object);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, object, 0);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1426f2390

// @f4 0x1426f2430
namespace f4m_1426f2430 {
// Releases the object held by a smart pointer and reports the release to the
// allocation tracker.  The tracker is bypassed while its state is 2.

extern "C" {
void FUN_14271b7e0(void* ptr);
void FUN_141b0f450(void* tracker, void* state);
void FUN_141b0f2e0(void* tracker, void* ptr, void* tag);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
}

extern "C" long _InterlockedDecrement(volatile long* value);

struct RefCounted {
    long refCount;
};

struct ManagedPointer {
    RefCounted* object;

    ManagedPointer* FUN_1426f2430(unsigned int flags);
};

ManagedPointer* ManagedPointer::FUN_1426f2430(unsigned int flags) {
    RefCounted* object = this->object;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            FUN_14271b7e0(object);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, object, 0);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1426f2430

// @f4 0x1426f24d0
namespace f4m_1426f24d0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_312354d4 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_312354d4* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_312354d4* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_312354d4* CachedErrorMessageImpl_312354d4::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1426f24d0

// @f4 0x1426f2540
namespace f4m_1426f2540 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_37f85511 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_37f85511* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_37f85511* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_37f85511* CachedErrorMessageImpl_37f85511::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1426f2540

// @f4 0x1426f25b0
namespace f4m_1426f25b0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_4db643e3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_4db643e3* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_4db643e3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_4db643e3* CachedErrorMessageImpl_4db643e3::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1426f25b0

// @f4 0x1426f2620
namespace f4m_1426f2620 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_659ba9f0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_659ba9f0* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_659ba9f0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_659ba9f0* CachedErrorMessageImpl_659ba9f0::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1426f2620

// @f4 0x1426f2690
namespace f4m_1426f2690 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_e0c11438 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_e0c11438* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_e0c11438* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_e0c11438* CachedErrorMessageImpl_e0c11438::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1426f2690

// @f4 0x1426f2700
namespace f4m_1426f2700 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_StdFunction {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_StdFunction* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_StdFunction* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<std::function<void(BSFixedString&)>>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_StdFunction* CachedErrorMessageImpl_StdFunction::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1426f2700

// @f4 0x1426f2770
namespace f4m_1426f2770 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1426f2770(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_1426f2770

// @f4 0x1426f27e0
namespace f4m_1426f27e0 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void FUN_1426f27e0(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace f4m_1426f27e0

// @f4 0x1426f2830
namespace f4m_1426f2830 {
struct PooledTreeNode {
    uint64_t keys[6];
    PooledTreeNode* children[7];
    uint32_t keyCount;
};

struct PooledSearchTree {
    void* allocatorState;
    uint32_t size;
    uint32_t capacity;
    PooledTreeNode* root;
    PooledTreeNode* freeNodes;

    void Clear(bool releaseCachedNodes);
};

extern void FUN_1426f14b0(PooledSearchTree* tree, PooledTreeNode** root,
                         uint32_t* scratch, bool releaseNodes);
extern void FUN_141b138c0(PooledSearchTree* tree, PooledTreeNode* node);

// src: reasoned name from recursive tree clearing and cached-node release.
void PooledSearchTree::Clear(bool releaseCachedNodes) {
    uint32_t scratch;
    FUN_1426f14b0(this, &root, &scratch, releaseCachedNodes);
    if (releaseCachedNodes) {
        PooledTreeNode* node = freeNodes;
        while (node) {
            PooledTreeNode* removed = node;
            node = node->children[0];
            FUN_141b138c0(this, removed);
        }
    }
    size = 0;
}
}   // namespace f4m_1426f2830

// @f4 0x1426f2890
namespace f4m_1426f2890 {
void FUN_141b138c0(void);

void FUN_1426f2890(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        FUN_141b138c0();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_1426f2890

// @f4 0x1426f28d0
namespace f4m_1426f28d0 {
namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::IComplexType: its raw type in vtable slot 1)
    class IComplexType
    {
    public:
        virtual ~IComplexType();
        virtual int GetRawType() const;
    };

    // src: PC_PDB_2019 (BSScript::TypeInfo: one word, a raw type below kTypeCount or a complex type pointer whose low bit
    // marks an array of it)
    class TypeInfo
    {
    public:
        enum RawType : unsigned int
        {
            kNone = 0,
            kObject = 1,
            kString = 2,
            kInt = 3,
            kFloat = 4,
            kBool = 5,
            kVar = 6,
            kStruct = 7,
            kArrayObject = 11,
            kArrayString = 12,
            kArrayInt = 13,
            kArrayFloat = 14,
            kArrayBool = 15,
            kArrayVar = 16,
            kArrayStruct = 17,
            kTypeCount = 18,
        };

        enum
        {
            kArrayOffset = kArrayObject - kObject,
        };

        bool IsArray() const
        {
            return (eRawType >= kArrayObject && eRawType <= kArrayStruct) || (eRawType >= kTypeCount && (uiData & 1) != 0);
        }

        IComplexType* GetComplexType() const
        {
            return reinterpret_cast<IComplexType*>(IsArray() ? uiData & ~(uintptr_t)1 : uiData);
        }

        RawType GetRawType() const
        {
            if (eRawType < kTypeCount)
                return eRawType;
            return (RawType)(GetComplexType()->GetRawType() + (IsArray() ? kArrayOffset : 0));
        }

        static RawType GetElementType(RawType aeType)
        {
            return (unsigned int)(aeType - kArrayObject) <= kArrayStruct - kArrayObject ? (RawType)(aeType - kArrayOffset) : aeType;
        }

        RawType GetArrayRawType() const;

        union
        {
            RawType eRawType;
            uintptr_t uiData;
        };
    };

    // The raw type of the elements of an array type (kNone when it is not an array).
    // src: PC_PDB_2019 0x1426f28d0
    TypeInfo::RawType TypeInfo::GetArrayRawType() const
    {
        return IsArray() ? GetElementType(GetRawType()) : kNone;
    }
}
}   // namespace f4m_1426f28d0

// @f4 0x1426f2960
namespace f4m_1426f2960 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void FUN_141b41ed0(BSFixedString* out, const BSFixedString* source);
extern "C" int FUN_142936bcc(void (*function)());
void FUN_142b57d10();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern const char DAT_143079c50[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_312354d41c9d53b3e3cca87bbffefe1f>
class CachedErrorMessage_1426f2960 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_312354d4...>; format "Array handle 0x%016I64X is missing from the array table -...")
void CachedErrorMessage_1426f2960::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, DAT_143079c50, **capture);
        message = buffer;
    }
    FUN_141b41ed0(out, &message);
}
}   // namespace f4m_1426f2960

// @f4 0x1426f2a10
namespace f4m_1426f2a10 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void FUN_141b41ed0(BSFixedString* out, const BSFixedString* source);
extern "C" int FUN_142936bcc(void (*function)());
void FUN_142b57d10();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern const char DAT_143079cb0[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_37f85511682b6eea3f9aa523eb769f40>
class CachedErrorMessage_1426f2a10 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_37f85511...>; format "Object handle 0x%016I64X is missing from the object table...")
void CachedErrorMessage_1426f2a10::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, DAT_143079cb0, **capture);
        message = buffer;
    }
    FUN_141b41ed0(out, &message);
}
}   // namespace f4m_1426f2a10

// @f4 0x1426f2b70
namespace f4m_1426f2b70 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void FUN_141b41ed0(BSFixedString* out, const BSFixedString* source);
extern "C" int FUN_142936bcc(void (*function)());
void FUN_142b57d10();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern const char DAT_143079d10[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_659ba9f00f15e9e5bf969b0686b6d7f5>
class CachedErrorMessage_1426f2b70 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_659ba9f0...>; format "Struct handle 0x%016I64X is missing from the struct table...")
void CachedErrorMessage_1426f2b70::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, DAT_143079d10, **capture);
        message = buffer;
    }
    FUN_141b41ed0(out, &message);
}
}   // namespace f4m_1426f2b70

// @f4 0x1426f2cd0
namespace f4m_1426f2cd0 {
struct BSFixedString_1426f2cd0 {
    const char* data;
    bool operator==(const BSFixedString_1426f2cd0& rhs) const { return data == rhs.data; }
};

struct Provider_1426f2cd0 {
    void (**vtbl)(...);
    void GetMsg(BSFixedString_1426f2cd0* dst) {
        reinterpret_cast<void (*)(Provider_1426f2cd0*, BSFixedString_1426f2cd0*)>(vtbl[2])(this, dst);
    }
};

struct Holder_1426f2cd0 {
    uint8_t pad0[0x18];
    Provider_1426f2cd0* provider;
};

extern "C" {
    extern uint32_t DAT_1458d4178;
    extern BSFixedString_1426f2cd0 DAT_1458d4170;
    extern const char DAT_142c4bb83[];
    extern void (__cdecl *DAT_142c178d0)();
    void FUN_142b57d10();
    int atexit(void (*fn)());
    BSFixedString_1426f2cd0* FUN_141b41d40(BSFixedString_1426f2cd0* self, const char* s);
    BSFixedString_1426f2cd0* FUN_141b41ed0(BSFixedString_1426f2cd0* self, const BSFixedString_1426f2cd0& rhs);
}

__declspec(noreturn) static inline void NoreturnCall_1426f2cd0() {
    DAT_142c178d0();
}

struct CachedErrorMessageImpl_1426f2cd0 {
    void* vtbl;
    Holder_1426f2cd0* holder;
    BSFixedString_1426f2cd0 cachedMsg;
    void GetErrorMsg(BSFixedString_1426f2cd0* arMessage) const;
};

// Formats and caches the error message string from the provider on first query.
// src: PC_PDB_2019 0x1426f2cd0
void CachedErrorMessageImpl_1426f2cd0::GetErrorMsg(BSFixedString_1426f2cd0* arMessage) const {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    if (cachedMsg == DAT_1458d4170) {
        Provider_1426f2cd0* p = holder->provider;
        if (!p) {
            NoreturnCall_1426f2cd0();
        }
        p->GetMsg(const_cast<BSFixedString_1426f2cd0*>(&cachedMsg));
    }
    FUN_141b41ed0(arMessage, cachedMsg);
}
}   // namespace f4m_1426f2cd0

// @f4 0x1426f2d90
namespace f4m_1426f2d90 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void FUN_1426f2d90(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_1426f2d90

// @f4 0x1426f2e10
namespace f4m_1426f2e10 {
extern void* FUN_141b138a0(void* pool, uint32_t size);

void* FUN_1426f2e10(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(FUN_141b138a0(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_1426f2e10

// @f4 0x1426f2e70
namespace f4m_1426f2e70 {
struct BTreeNode_1426f2e70
{
    uint64_t keys[6];
    BTreeNode_1426f2e70* children[7];
    uint32_t count;
};

struct BTreeSet_1426f2e70
{
    uint64_t unk00;
    uint64_t unk08;
    BTreeNode_1426f2e70* root;
};
bool FUN_1426f2e70(BTreeSet_1426f2e70* set, const uint64_t& key)
{
    if (set->root)
    {
        bool found = false;
        BTreeNode_1426f2e70* node = set->root;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            while (lo < hi)
            {
                uint32_t mid = (lo + hi) >> 1;
                if (key <= node->keys[mid])
                    hi = mid;
                else
                    lo = mid + 1;
            }
            if (hi < count && node->keys[hi] == key)
            {
                found = true;
                break;
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace f4m_1426f2e70

// @f4 0x1426f2f60
namespace f4m_1426f2f60 {
struct BTreeNode {
    uint64_t keys[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct BTree {
    void* field_0;
    uint32_t size;
    uint32_t nodeCount;
    BTreeNode* root;
    BTreeNode* freeList;
};

struct BTreeSplit {
    uint64_t key;
    BTreeNode* right;
};

struct BTreeInsertState {
    bool* owner;
    uint32_t added;
};

BTreeNode* FUN_141b138a0(BTree* tree, uint32_t size);
bool FUN_1426f1590(BTree* tree, BTreeNode* node, int* split, BTreeSplit* result, const uint64_t* key, void* value,
                   BTreeInsertState* state, bool replace);

bool FUN_1426f2f60(BTree* tree, const uint64_t* key, void* value)
{
    if (!tree->root) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = FUN_141b138a0(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 0;
        tree->root = node;
        node->children[0] = 0;
    }
    BTreeNode* root = tree->root;
    bool seen;
    BTreeSplit result;
    result.right = 0;
    int split = 0;
    BTreeInsertState state = { &seen, 1 };
    bool added = FUN_1426f1590(tree, root, &split, &result, key, value, &state, false);
    if (split) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = FUN_141b138a0(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 1;
        node->children[0] = root;
        node->keys[0] = result.key;
        node->children[1] = result.right;
        tree->root = node;
    }
    tree->size += state.added;
    return added;
}
}   // namespace f4m_1426f2f60
