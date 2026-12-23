// src/f4staging/f4blk_140660000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <string.h>
#include <string>
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BaseFormComponent.h"

// @f4 0x14066b020
namespace f4m_14066b020 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

extern "C" void* DAT_142c176f8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Container_140273800 {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_14066b020(Container_140273800* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))DAT_142c176f8)(self);
    void* ptr = self->data;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace f4m_14066b020

// @f4 0x14066b0a0
namespace f4m_14066b0a0 {
// FUN_14066b0a0: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_14066b0a0()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14066b0a0

// @f4 0x14066b110
namespace f4m_14066b110 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A vector laid out as the runtime's vector: first, last, end of storage.
struct Vector_14066b110 : std::_Container_base0
{
	void** m_first;  // 00
	void** m_last;   // 08
	void** m_end;    // 10

	void FUN_14066b110();
};

// Empties the vector the way the runtime's vector::clear does: orphans the iterators, then last = first.
void Vector_14066b110::FUN_14066b110()
{
	_Orphan_all();
	m_last = m_first;
}
}   // namespace f4m_14066b110

// @f4 0x14066b130
namespace f4m_14066b130 {
// Forwards the string and its length.  src: traced callee
extern "C" void FUN_14066b170(void* self, int iMode, void* pField10,
                              const char* pString, size_t uLength);

// The object holding the target field.  src: reasoned name
struct Self {
    uint8_t m_pad00[0x10];
    void* m_pField10;   // +0x10
};

// Forwards the string with its length.  src: reasoned name
void FUN_14066b130(Self* self, const char* pString)
{
    size_t uLength;

    if (pString[0] == 0)
        uLength = 0;
    else
        uLength = strlen(pString);

    FUN_14066b170(self, 0, self->m_pField10, pString, uLength);
}
}   // namespace f4m_14066b130

// @f4 0x14066b170
namespace f4m_14066b170 {
extern const char DAT_142c67130[];  // "invalid string position"

extern "C" int FUN_142936d3e(const char* a, const char* b, size_t n);

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xout_of_range(const char* message);

    template<class T> struct char_traits;
    template<class T> class allocator;

    template<class _Elem, class _Traits, class _Ax>
    class basic_string
    {
    public:
        int compare(size_t off, size_t n0, const _Elem* ptr, size_t count) const;
    private:
        char buffer[16];
        size_t size;
        size_t capacity;
    };
}

// src: PC_PDB_2019 0x14066b170
int std::basic_string<char, std::char_traits<char>, std::allocator<char> >::compare(
    size_t offset, size_t length, const char* other, size_t count) const
{
    size_t mysize = this->size;
    if (mysize < offset)
        std::_Xout_of_range(DAT_142c67130);

    if (mysize - offset < length)
        length = mysize - offset;

    const char* data = this->capacity < 16 ? this->buffer : *reinterpret_cast<char* const*>(this->buffer);
    size_t n = length < count ? length : count;

    size_t ans = n == 0 ? 0 : FUN_142936d3e(data + offset, other, n);
    return ans != 0 ? static_cast<int>(ans) : (length < count ? -1 : (length == count ? 0 : 1));
}
}   // namespace f4m_14066b170

// @f4 0x14066b250
namespace f4m_14066b250 {
// std::_Container_base0 is the empty base of MSVC's non-debug STL containers.
// Declaring it dllimport keeps the _Orphan_all call that invalidates iterators.
namespace std {
    struct __declspec(dllimport) _Container_base0 {
        void _Orphan_all();
    };
}

// A one-pointer iterator, as returned by vector::erase.
struct Iter { char* p; };

// The two live pointers of the byte vector: first element and one-past-the-last.
struct ByteVec : std::_Container_base0 {
    char* first;
    char* last;
};

// src: reasoned name; this is the release-mode std::vector<char>::erase(first, last)
// body: erase everything, else copy the tail down over the hole, and hand the
// returned iterator back through ret.
Iter* FUN_14066b250(ByteVec* v, Iter* ret, Iter first, Iter last)
{
    char* f = first.p;
    char* l = last.p;
    if (f == v->first && l == v->last) {
        v->_Orphan_all();
        v->last = v->first;
    } else if (f != l) {
        size_t count = (size_t)(v->last - l);
        memmove(f, l, count);
        v->last = f + count;
    }
    ret->p = first.p;
    return ret;
}
}   // namespace f4m_14066b250

// @f4 0x14066b430
namespace f4m_14066b430 {
// FUN_14066b430: whether the pointer at +0x48 is set.
// src: reasoned (name unknown)
struct Object_14066b430 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    void*    value;  // 48

    bool FUN_14066b430();
};

bool Object_14066b430::FUN_14066b430()
{
    return value != 0;
}
}   // namespace f4m_14066b430

// @f4 0x14066b440
namespace f4m_14066b440 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14066b440(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14066b440

// @f4 0x14066b450
namespace f4m_14066b450 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14066b450(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14066b450

// @f4 0x14066b4a0
namespace f4m_14066b4a0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_14066b4a0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14066b4a0

// @f4 0x14066b500
namespace f4m_14066b500 {
class BSFixedString {
public:
  BSFixedString(const char *text);
  const char *data;
};
struct TextSource {
  uint64_t context;
  std::string text;
};
struct KeyedFixedString {
  KeyedFixedString(const TextSource &source);
  uint32_t identifier;
  BSFixedString text;
};
// src: reasoned conversion from a standard string into a keyed fixed string.
KeyedFixedString::KeyedFixedString(const TextSource &source)
    : identifier(0), text(source.text.c_str()) {}
}   // namespace f4m_14066b500

// @f4 0x14066b650
namespace f4m_14066b650 {
extern "C" void FUN_14066bc00(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14066b650 {
    volatile long refCount;
};

extern "C" void FUN_14066b650(RefCounted_14066b650** self)
{
    RefCounted_14066b650* obj = *self;
    if (obj == nullptr) {
        return;
    }
    *self = nullptr;
    if (_InterlockedDecrement(&obj->refCount) != 0) {
        return;
    }
    FUN_14066bc00(obj);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, obj, false);
}
}   // namespace f4m_14066b650

// @f4 0x14066b6c0
namespace f4m_14066b6c0 {
bool FUN_14066b6c0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x58);
        if (!(value2 == 0)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2 + 0x8);
            return value3 == 1;
        }
        return static_cast<bool>(1);
    }
    return static_cast<bool>(1);
}
}   // namespace f4m_14066b6c0

// @f4 0x14066b6f0
namespace f4m_14066b6f0 {
struct ModelCache;
extern ModelCache* DAT_1458d08a0;

struct ModelPathKey
{
    uint64_t directory;
    uint64_t name;
};

struct RelativeModelPath
{
    char buffer[260];
    const char* relativePath;
};

const char* FUN_141b7cd40(char* buffer, size_t capacity, const char* path, const char* prefix);
ModelPathKey* FUN_141b6f0e0(ModelPathKey* key, const char* relativePath);
bool FUN_141b6d300(ModelCache* cache, const ModelPathKey* key);

bool FUN_14066b6f0(const char* path)
{
    RelativeModelPath modelPath;
    modelPath.relativePath = FUN_141b7cd40(modelPath.buffer, sizeof(modelPath.buffer), path, "meshes\\");
    ModelCache* cache = DAT_1458d08a0;
    ModelPathKey key;
    return FUN_141b6d300(cache, FUN_141b6f0e0(&key, modelPath.relativePath));
}
}   // namespace f4m_14066b6f0

// @f4 0x14066b750
namespace f4m_14066b750 {
struct Entry_14066b750;
struct RHandle_14066b750 { Entry_14066b750* pEntry; };

struct ArgsType_14066b750;
struct EntryDB_14066b750;

const char* FUN_141b7cd40(char* buffer, unsigned int size, const char* name, const char* prefix);
int FUN_140676450(EntryDB_14066b750* db, const char* name, RHandle_14066b750& result, bool a, unsigned int priority, const ArgsType_14066b750& args);
RHandle_14066b750& FUN_140670ec0(RHandle_14066b750& handle, Entry_14066b750* entry);

extern EntryDB_14066b750* DAT_1458d08a0;

// src: PC_PDB_2019 0x14066b750
int FUN_14066b750(const char* apNameText, RHandle_14066b750& arResult, const ArgsType_14066b750& arArgs, unsigned int auiPriority)
{
    if (!apNameText || !*apNameText)
        return 1;
    struct { char buffer[0x104]; const char* name; } ctx;
    ctx.name = FUN_141b7cd40(ctx.buffer, 0x104, apNameText, "meshes\\");
    int result = FUN_140676450(DAT_1458d08a0, ctx.name, arResult, true, auiPriority, arArgs);
    if (result != 0 && result != 6)
    {
        FUN_140670ec0(arResult, 0);
        return result;
    }
    return result;
}
}   // namespace f4m_14066b750

// @f4 0x14066b7f0
namespace f4m_14066b7f0 {
struct Handle_14066b7f0 { void* unk00; };

struct IdLocal_14066b7f0 { unsigned char data[0x10]; };
struct ResultVal_14066b7f0 { unsigned int value; };
struct PtrPair_14066b7f0 { void* first; void* second; };

struct CallLocals_14066b7f0
{
    char buffer[0x104];
    uint32_t unk104;
    char const* prepared;
};

struct EntryDBGlobal_14066b7f0
{
    char pad000[0x100];
    uint64_t unk100[0x10];
    uint64_t unk180[0x20];
};

extern "C" unsigned char DAT_1458d0890[0x40];
extern "C" unsigned char DAT_142c57bc8[0x40];
extern "C" unsigned char DAT_1406744b0[0x40];

void FUN_140670ec0(void* handle, uint32_t flag);
char const* FUN_141b7cd40(char* buffer, uint32_t size, char const* name, char const* suffix);
bool FUN_141b6d6f0();
uint32_t FUN_140676450(EntryDBGlobal_14066b7f0* db, char const* name, void* handle, uint8_t flag, uint32_t count, void* context);
uint32_t FUN_140677f10(EntryDBGlobal_14066b7f0* db, void* handle, uint32_t arg2, uint32_t arg3);
void* FUN_141b6f0e0(void* id, char const* name);
void* FUN_14066d080(void* cache, void* id, void* callback);
uint32_t FUN_140673570(void* base, char const* name, void* entry, void* handle, void* context, uint8_t flag);

int FUN_14066b7f0(char const* name, Handle_14066b7f0* handle, void* context)
{
    ResultVal_14066b7f0 result = { 1 };
    FUN_140670ec0(handle, 0);

    if (name == 0 || *name == 0)
        return (int)result.value;

    IdLocal_14066b7f0 idStorage;
    CallLocals_14066b7f0 locals;
    locals.prepared = FUN_141b7cd40(locals.buffer, 0x104, name, "meshes\\");

    PtrPair_14066b7f0 scratch = { 0, 0 };

    if (FUN_141b6d6f0())
    {
        uint32_t status = FUN_140676450((*(EntryDBGlobal_14066b7f0**)(DAT_1458d0890 + 0x10)), locals.prepared, handle, (uint8_t)result.value, result.value, context);
        if (status != 6)
            return (int)status;
        return (int)FUN_140677f10((*(EntryDBGlobal_14066b7f0**)(DAT_1458d0890 + 0x10)), handle, 0, result.value + 6);
    }

    char const* idName = locals.prepared;
    scratch.first = (*(void**)(DAT_1458d0890 + 0x10));
    void* id = FUN_141b6f0e0(&idStorage, idName);
    EntryDBGlobal_14066b7f0* db = (*(EntryDBGlobal_14066b7f0**)(DAT_1458d0890 + 0x10));
    void* entry = FUN_14066d080(&((EntryDBGlobal_14066b7f0*)scratch.first)->unk180, id, (void*)(DAT_1406744b0 + 0x10));
    scratch.second = (void*)idName;
    if (entry != 0)
    {
        if (handle->unk00 == entry)
            FUN_140670ec0(handle, 0);
        result.value = FUN_140673570(&((EntryDBGlobal_14066b7f0*)scratch.first)->unk100, (char const*)scratch.second, entry, handle, context, (uint8_t)result.value);
    }
    return (int)result.value;
}
}   // namespace f4m_14066b7f0

// @f4 0x14066b940
namespace f4m_14066b940 {
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRhs);

    void Reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            if (_InterlockedDecrement(&pOld->uiRefCount) == 0)
            {
                pOld->~T();
                MemoryManager::Instance().Deallocate(pOld, false);
            }
        }
    }

    T* pPtr;
};

namespace BSFaceGenDB
{
    namespace TRI
    {
        class TriData
        {
        public:
            ~TriData();

            volatile long uiRefCount;
        };

        struct DBTraits
        {
            struct ArgsType
            {
                BSFixedString WrinkleMapPath;
                unsigned int uiBaseVertexCount;
                bool bHair;
                bool bOverrideBaseVertexCount;
                bool bHasWrinkleData;
            };
        };
    }
}

namespace BSResource
{
    enum ErrorCode
    {
        EC_NONE = 0
    };

    struct EntryBase
    {
        unsigned long long unk00;
        unsigned long long unk08;
        unsigned long long unk10;
        unsigned long long unk18;
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class D>
    class EntryDB;

    template <class D, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class A>
    class Entry : public EntryBase
    {
    public:
        T Result;
    };

    template <class T, class DB>
    class RHandleType
    {
    public:
        T* pEntry;
    };

    template <class T>
    class EntryQueue
    {
    public:
        void* pHead;
        void* pTail;
        unsigned int uiCount;
        unsigned int uiPad;

        void Push(T* apEntry);
    };
}

typedef BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount> TriDataPtr;
typedef BSResource::Entry<
    TriDataPtr,
    BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs
> TriEntry;
typedef BSResource::RHandleType<TriEntry, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > TriHandle;

namespace BSResource
{
    template <>
    class EntryDB<BSFaceGenDB::TRI::DBTraits>
    {
    public:
        struct Pad64 { unsigned long long q0, q1, q2, q3, q4, q5, q6, q7; };
        struct Pad512 { Pad64 b0, b1, b2, b3, b4, b5, b6, b7; };
        struct Pad4K { Pad512 b0, b1, b2, b3, b4, b5, b6, b7; };
        struct Pad32K { Pad4K b0, b1, b2, b3, b4, b5, b6, b7; };

        Pad32K p00000;
        Pad32K p08000;
        Pad4K p10000;
        Pad512 p11000;
        Pad512 p11200;
        Pad512 p11400;
        Pad64 p11600;
        Pad64 p11640;
        Pad64 p11680;
        Pad64 p116c0;
        struct QueueRing
        {
            EntryQueue<TriEntry> aQueues[32];
            unsigned int uiQueueIndex;
            void PushPrev(TriEntry* apEntry)
            {
                const unsigned long long& uiPrev = uiQueueIndex + 31;  // Q14: preserves add ecx, 0x1f instead of dec eax
                aQueues[uiPrev & 31].Push(apEntry);
            }
        } ring;

        void QueueRelease(TriEntry* apEntry)
        {
            ring.PushPrev(apEntry);
        }
    };
}

extern BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* DAT_1458d08a0;

namespace BSFaceGenDB
{
    namespace TRI
    {
        BSResource::ErrorCode Demand(const char* apNameText, TriHandle& arHandle, const DBTraits::ArgsType& arArgs);

        // src: PC_PDB_2019 0x14066b940
        BSResource::ErrorCode Demand(const char* apNameText, TriDataPtr& arResult, const DBTraits::ArgsType& arArgs)
        {
            TriHandle handle;
            handle.pEntry = 0;
            BSResource::ErrorCode eResult = Demand(apNameText, handle, arArgs);
            TriEntry* pEntry;
            if (eResult == BSResource::EC_NONE)
            {
                pEntry = handle.pEntry;
                arResult = pEntry->Result;
            }
            else
            {
                arResult.Reset();
                pEntry = handle.pEntry;
            }
            if (pEntry)
            {
                BSResource::EntryDB<DBTraits>* pDB = DAT_1458d08a0;
                if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntry))
                {
                    pDB->QueueRelease(handle.pEntry);
                }
            }
            return eResult;
        }
    }
}
}   // namespace f4m_14066b940

// @f4 0x14066ba30
namespace f4m_14066ba30 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();

extern void FUN_141b10fd0(BSTArrayHeapAllocator*) throw();
extern void FUN_141b10d00(BSTArrayBase*) throw();

class BSFixedString {
public:
    BSFixedString(const char* apString) throw();
    const char* QString() const throw();
    void* pData;
};

struct BSTArrayAllocation : BSTArrayHeapAllocator {
    BSTArrayAllocation() throw() { FUN_141b10fd0(this); }
};
struct BSTArrayCount : BSTArrayBase {
    BSTArrayCount() throw() { FUN_141b10d00(this); }
};
template<class T> class BSTArray : public BSTArrayAllocation, public BSTArrayCount {
};

struct FffTriFileDataS {
    BSTArray<NiPoint3> Verts;
    BSTArray<unsigned int> Tris;
    BSTArray<NiPoint3> Morphs;
};

class NiRefObject {
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();
    long m_uiRefCount;
    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() throw() {
        unsigned int uiCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiCount == 0)
            DeleteThis();
    }
};

template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    NiPointer& operator=(T* pObject) throw() {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const throw() { return m_pObject; }
};

class BSFaceGenMorphData : public NiRefObject {
public:
    static void* operator new(size_t aSize) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        return DAT_1438cc980.Allocate(aSize, 0, false);
    }
    static void operator delete(void*) throw();
};
class BSFaceGenMorphDataHead : public BSFaceGenMorphData {
public:
    BSFaceGenMorphDataHead(const FffTriFileDataS& arData) throw();
    void LoadMorphWrinkleData(const char* apPath, const char* apWrinkleMapPath) throw();
    char headData[0x98];
};
class BSFaceGenMorphDataHair : public BSFaceGenMorphData {
public:
    BSFaceGenMorphDataHair(const FffTriFileDataS& arData) throw();
    char hairData[0x10];
};

class FutBinaryFileC {
public:
    virtual ~FutBinaryFileC();
    std::string m_name;
};
bool fffReadTriFile(FutBinaryFileC& file, FffTriFileDataS& triData, unsigned int auiBaseVerts) throw();

class BSResourceFaceGenBinaryFile : public FutBinaryFileC {};

namespace BSFaceGenDB {
    struct BaseData {
        unsigned int uiRefCount;
        BSFixedString Name;
        BaseData(const std::string& arName) throw() : uiRefCount(0), Name(arName.c_str()) {}
    };
    namespace TRI {
        struct DBTraits {
            struct ArgsType {
                BSFixedString WrinkleMapPath;
                unsigned int uiBaseVerts;
                bool bHair;
                bool bNoBaseVerts;
                bool bLoadWrinkleData;
            };
        };
        class TriData : public BaseData {
        public:
            TriData(BSResourceFaceGenBinaryFile& arFile, const char* apNameText, const DBTraits::ArgsType& arArgs);
            FffTriFileDataS Data;
            NiPointer<BSFaceGenMorphData> spMorphData;
        };
    }
}

// src: PC_PDB_2019 0x14066ba30
BSFaceGenDB::TRI::TriData::TriData(BSResourceFaceGenBinaryFile& arFile, const char* apNameText, const DBTraits::ArgsType& arArgs)
    : BaseData(arFile.m_name)
{
    fffReadTriFile(arFile, Data, arArgs.bNoBaseVerts ? 0 : arArgs.uiBaseVerts);
    if (arArgs.bHair) {
        spMorphData = new BSFaceGenMorphDataHair(Data);
    } else {
        spMorphData = new BSFaceGenMorphDataHead(Data);
        if (arArgs.bLoadWrinkleData)
            static_cast<BSFaceGenMorphDataHead*>(static_cast<BSFaceGenMorphData*>(spMorphData))->LoadMorphWrinkleData(apNameText, arArgs.WrinkleMapPath.QString());
    }
}
}   // namespace f4m_14066ba30

// @f4 0x14066bc00
namespace f4m_14066bc00 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_14066bc00 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_14066bc00() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();

    const char* data;
};

class Table_FUN_14066fe60
{
public:
    ~Table_FUN_14066fe60() throw();

    void* storage[3];
};

class Table_FUN_14066ff10
{
public:
    ~Table_FUN_14066ff10() throw();

    void* storage[3];
};

// Intrusively reference-counted object (count at +8, DeleteThis in slot 1).
class RefCounted_14066bc00
{
public:
    virtual void Unk00();
    virtual void DeleteThis();          // 0x08

    void DecRef()
    {
        if (AtomicDecrement((long*)&refCount) == 0)
            DeleteThis();
    }

    uint32_t refCount;                  // 0x08
};

template <class T>
class SmartPointer_14066bc00
{
public:
    ~SmartPointer_14066bc00() throw()
    {
        if (pointer)
            pointer->DecRef();
    }

    void reset()
    {
        T* old = pointer;
        if (old)
        {
            pointer = 0;
            old->DecRef();
        }
    }

    T* pointer;
};

// The tables and item array; clearing it on destruction is FUN_1406781c0.
class Contents_14066bc00
{
public:
    ~Contents_14066bc00() throw() { FUN_1406781c0(); }
    void FUN_1406781c0() throw();       // clear

    Table_FUN_14066fe60 first;                          // 0x00
    Table_FUN_14066ff10 second;                         // 0x18
    BSTArray_14066bc00<void*> items;                    // 0x30
};

class Owner_FUN_14066bc00
{
public:
    ~Owner_FUN_14066bc00() throw();

    void* unknown00;                                    // 0x00
    BSFixedString_FUN_141b41e60 name;                   // 0x08
    Contents_14066bc00 contents;                        // 0x10
    SmartPointer_14066bc00<RefCounted_14066bc00> object;    // 0x58
};

Owner_FUN_14066bc00::~Owner_FUN_14066bc00() throw()
{
    object.reset();
}
}   // namespace f4m_14066bc00

// @f4 0x14066bcb0
namespace f4m_14066bcb0 {
namespace BSResource {
enum ErrorCode { Success, NotFound, Busy = 6 };
struct ID {
  unsigned file, extension, directory;
  ID(const char *name) throw();
};
struct EntryBase;
} // namespace BSResource
using namespace BSResource;
extern BSFixedString *FUN_141b41d40(BSFixedString *, const char *) throw();
extern BSFixedString *FUN_141b41e40(BSFixedString *, BSFixedString &&) throw();
extern void FUN_141b41e60(BSFixedString *) throw();
class InternedName : public BSFixedString {
public:
  InternedName(BSFixedString &&rhs) throw() {
    FUN_141b41e40(this, static_cast<BSFixedString &&>(rhs));
  }
  ~InternedName() throw() { FUN_141b41e60(this); }
};
struct EntryQueue {
  unsigned long long lock;
  EntryBase *head;
  EntryBase **tail;
};
extern void FUN_1400f0620(EntryQueue *, EntryBase *) throw();

struct Cache {
  char table[24];
};
struct EntryDBBase {
  char entryDB[0x80];
  Cache cache;
};
struct EntryDB {
  char database[0x100];
  EntryDBBase base;
  char cacheStorage[0x11700 - 0x180 - sizeof(Cache)];
  struct {
    EntryQueue queues[32];
    volatile unsigned step;
    void Push(EntryBase *e, unsigned delay) {
      delay += step;
      delay &= 31;
      FUN_1400f0620(&queues[delay], e);
    }
  } releaseQueue;
};
extern EntryDB *DAT_1458d08a0;
extern bool FUN_141b6e100(EntryBase *) throw();
struct Handle {
  EntryBase *entry;
  Handle() : entry(0) {}
  Handle(Handle &&other) throw() : entry(other.entry) { other.entry = 0; }
  static void Release(EntryBase *entry) {
    if (entry) {
      EntryDB *db = DAT_1458d08a0;
      if (FUN_141b6e100(entry))
        db->releaseQueue.Push(entry, 31);
    }
  }
  ~Handle() throw() { Release(entry); }
  void reset(EntryBase *value) {
    if (value != entry) {
      EntryBase *old = entry;
      entry = value;
      Release(old);
    }
  }
};
struct HandleEntry {
  Handle handle;
  InternedName name;
  unsigned nextBusy;
  HandleEntry(Handle &&h, BSFixedString &&n) throw()
      : handle(static_cast<Handle &&>(h)),
        name(static_cast<BSFixedString &&>(n)), nextBusy(~0u) {}
};

struct HandleArray {
  unsigned capacity;
  union {
    char local[48];
    HandleEntry *heap;
  } storage;
  BSTArrayBase count;
  HandleEntry *data() {
    return capacity & 0x80000000
               ? reinterpret_cast<HandleEntry *>(storage.local)
               : storage.heap;
  }
};

class TESModel : public BaseFormComponent {
public:
  virtual const char *GetModel() const;
};
class TESModelTri : public TESModel {};
namespace BSFaceGenDB {
namespace TRI {
struct DBTraits {
  struct ArgsType;
};
extern EntryBase *FUN_14066d080(Cache *, const ID &,
                                void (*)(const EntryBase &)) throw();
extern void DAT_1406744c0(const EntryBase &);
extern ErrorCode FUN_141b6d750(EntryDBBase *, EntryBase *, int &,
                               unsigned) throw();
extern ErrorCode FUN_140675760(EntryDBBase *, const char *, EntryBase *,
                               unsigned, const DBTraits::ArgsType &) throw();
extern unsigned FUN_140671f50(HandleArray *, HandleEntry &&) throw();
extern void (*DAT_1436d8c38)();
extern const char *FUN_141b7cd40(char *, unsigned, const char *,
                                 const char *) throw();
extern const char DAT_142c57bd8[]; // Mesh resource path prefix.
struct NameContext {
  char cBuff[260];
  const char *pName;
  explicit NameContext(const char *model)
      : pName(FUN_141b7cd40(cBuff, sizeof(cBuff), model, DAT_142c57bd8)) {}
};
class QueuedHandles {
  char taskHeader[15];
  unsigned char priority;
  char collection[0x78 - 16];
  unsigned uiBusyCount;
  int ePreviousPriority;
  bool bWarnOnError;
  HandleArray HandlesA;
  unsigned BusyList;
  static __forceinline ErrorCode Request(const ID &id, const char *requestName,
                                         EntryDB *db, Handle &h,
                                         unsigned requestPriority,
                                         const DBTraits::ArgsType &arArgs) {
    EntryBase *entry = FUN_14066d080(&db->base.cache, id, DAT_1406744c0);
    if (!entry)
      return NotFound;
    h.reset(entry);
    int action = 0;
    ErrorCode result = FUN_141b6d750(&db->base, entry, action, requestPriority);
    if (action == 1)
      result =
          FUN_140675760(&db->base, requestName, entry, requestPriority, arArgs);
    if (result == Busy)
      DAT_1436d8c38();
    return result;
  }
  __forceinline unsigned AddHandle(Handle &&h, BSFixedString &&name) {
    return FUN_140671f50(&HandlesA,
                         HandleEntry(static_cast<Handle &&>(h),
                                     static_cast<BSFixedString &&>(name)));
  }

public:
  void AddRequest(TESModelTri *apTESModelTri,
                  const DBTraits::ArgsType &arArgs) throw();
};
// src: PC_PDB_2019 0x14066bcb0
void QueuedHandles::AddRequest(TESModelTri *apTESModelTri,
                               const DBTraits::ArgsType &arArgs) throw() {
  const char *model = apTESModelTri->GetModel();
  if (!model || !*model)
    return;
  NameContext ctx(model);
  Handle h;
  ErrorCode result =
      Request(ID(ctx.pName), ctx.pName, DAT_1458d08a0, h, priority, arArgs);
  if (result == Success || result == Busy) {
    if (result == Success) {
      BSFixedString storage;
      BSFixedString &name = *FUN_141b41d40(&storage, ctx.pName);
      AddHandle(static_cast<Handle &&>(h), static_cast<BSFixedString &&>(name));
      FUN_141b41e60(&storage);
    } else {
      BSFixedString storage;
      BSFixedString &name = *FUN_141b41d40(&storage, ctx.pName);
      unsigned index = AddHandle(static_cast<Handle &&>(h),
                                 static_cast<BSFixedString &&>(name));
      ++uiBusyCount;
      HandlesA.data()[index].nextBusy = BusyList;
      BusyList = index;
      FUN_141b41e60(&storage);
    }
  }
}
} // namespace TRI
} // namespace BSFaceGenDB
}   // namespace f4m_14066bcb0

// @f4 0x14066bf90
namespace f4m_14066bf90 {
// Does nothing (an empty override or callback).
void FUN_14066bf90()
{
}
}   // namespace f4m_14066bf90
