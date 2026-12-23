// src/f4staging/f4blk_141420000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>

// @f4 0x141420210
namespace f4m_141420210 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_141401d10(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_141420210(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_141401d10(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_141420210(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141420210

// @f4 0x1414202f0
namespace f4m_1414202f0 {
// src: PC_PDB_2019 0x1414202f0
// BSStorage::Write<float>: appends a float to the storage, through the stream buffer when it is in use.

namespace BSStorageDefs
{
    // src: PC_PDB_2019
    enum ErrorCode
    {
        kSuccess = 0
    };

    enum SeekMode
    {
    };

    struct StreamBuffer
    {
        char* pStart;      // 00
        char* pEnd;        // 08
        char* pCurrent;    // 10
    };
}

// src: PC_PDB_2019 (BSStorage, reduced to the members this writer uses)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(size_t auiOffset, BSStorageDefs::SeekMode aeMode) const;
    virtual BSStorageDefs::ErrorCode Read(size_t auiBytes, char* apBuffer) const;
    virtual BSStorageDefs::ErrorCode Write(size_t auiBytes, const char* apBuffer);

    // BSStorage::Write<float> (src: PC_PDB_2019); a plain member here so the target is found by name
    BSStorageDefs::ErrorCode FUN_1414202f0(float akValue);

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t auiBytes);

public:
    uint32_t uiRefCount;                          // 08
    BSStorageDefs::StreamBuffer* upStreamBuffer;  // 10
    bool UseStreamBuffer;                         // 18
};

BSStorageDefs::ErrorCode BSStorage::FUN_1414202f0(float akValue)
{
    if (UseStreamBuffer && upStreamBuffer)
    {
        BSStorageDefs::ErrorCode eResult = PrepareStreamBuffer(sizeof(float));
        if (eResult == BSStorageDefs::kSuccess)
        {
            BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
            float fValue = akValue;
            char* pNext = pBuffer->pCurrent + sizeof(float);
            pBuffer->pCurrent = pNext;
            *(float*)(pNext - sizeof(float)) = fValue;
        }
        return eResult;
    }
    return Write(sizeof(float), (const char*)&akValue);
}
}   // namespace f4m_1414202f0

// @f4 0x141420370
namespace f4m_141420370 {
// Writes one bool to a storage: through the stream buffer when the storage uses one (after making room for it), and
// otherwise through the storage's own Write of a byte block; answers the error code.
// Names from the PDB (src: PDB 1.10.155): BSStorage with Write, PrepareStreamBuffer (in a comment), upStreamBuffer,
// UseStreamBuffer and its virtual slots up to Write, BSIntrusiveRefCounted with uiRefCount, BSStorageDefs with
// ErrorCode and its values, SeekMode and StreamBuffer with its members. The types are private stand-ins until
// include/ has them.

namespace BSStorageDefs {

// src: PDB 1.10.155
enum ErrorCode
{
    NONE = 0,
    FAILED = 1,
    NOTSUPPORTED = 2
};

enum SeekMode {};   // src: PDB 1.10.155

// src: PDB 1.10.155 (members)
struct StreamBuffer
{
    uint64_t Capacity;
    uint8_t  Buffer[0x8];
    uint8_t* pHead;
};

}

// src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
    uint32_t uiRefCount;
};

// src: RTTI; slots and members from PDB 1.10.155
class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const = 0;
    virtual uint64_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode mode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(uint64_t size, uint8_t* data) const = 0;
    virtual BSStorageDefs::ErrorCode Write(uint64_t size, const uint8_t* data) = 0;

    template <class T>
    BSStorageDefs::ErrorCode Write(T value);

    BSStorageDefs::ErrorCode FUN_140466520(uint64_t size);   // PrepareStreamBuffer (src: PDB 1.10.155)

    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool                                         UseStreamBuffer;
};

template <>
BSStorageDefs::ErrorCode BSStorage::Write<bool>(bool value)
{
    if (UseStreamBuffer && upStreamBuffer)
    {
        BSStorageDefs::ErrorCode result = FUN_140466520(sizeof(value));
        if (result == BSStorageDefs::NONE)
        {
            BSStorageDefs::StreamBuffer* buffer = upStreamBuffer.get();
            *buffer->pHead = value;
            ++buffer->pHead;
        }
        return result;
    }
    return Write(sizeof(value), reinterpret_cast<const uint8_t*>(&value));
}
}   // namespace f4m_141420370

// @f4 0x141420460
namespace f4m_141420460 {
// The call interface of a stored callable (std::function's implementation base, MSVC 2012 layout).  src: reasoned name
class FunctionImpl {
public:
    virtual void Copy(void* where) const;
    virtual void Move(void* where);
    virtual void Call();
    virtual const void* TargetType() const;
    virtual void DeleteThis(bool deallocate);
};

// A callable with small-object storage (std::function layout).  src: reasoned name
struct Function {
    char storage[0x18];
    FunctionImpl* impl;

    void Tidy()
    {
        if (impl)
            impl->DeleteThis(impl != (FunctionImpl*)storage);
    }
};

// Compares stack entries by unique ID; vtable set by hand.  src: RTTI (GameScript::UniqueIDCompareFunctor)
struct UniqueIDCompareFunctor {
    const void* vtable;
    uint16_t id;
};

// Writes to a stack through a callable; vtable set by hand.  src: RTTI (GameScript::WriteStackWrapper)
struct WriteStackWrapper {
    const void* vtable;
    bool pending;
    bool done;
    Function write;
};

struct Source;
struct Manager;

extern const char DAT_142da6e10[];  // UniqueIDCompareFunctor vftable
extern const char DAT_142da6e28[];  // WriteStackWrapper vftable

void FUN_14141a980(Function* function, Source* source);
void FUN_1403fb460(Manager* manager, UniqueIDCompareFunctor* compare, WriteStackWrapper* writer, void* extra);

// Runs the writer over the stack whose unique ID matches.
void FUN_141420460(Manager* manager, uint16_t id, Source* source)
{
    UniqueIDCompareFunctor compare;
    compare.vtable = DAT_142da6e10;
    compare.id = id;
    WriteStackWrapper writer;
    writer.vtable = DAT_142da6e28;
    writer.pending = true; writer.done = false;
    FUN_14141a980(&writer.write, source);
    writer.pending = true; writer.done = false;
    FUN_1403fb460(manager, &compare, &writer, 0);
    writer.write.Tidy();
}
}   // namespace f4m_141420460

// @f4 0x1414204e0
namespace f4m_1414204e0 {
// The call interface of a stored callable (std::function's implementation base, MSVC 2012 layout).  src: reasoned name
class FunctionImpl {
public:
    virtual void Copy(void* where) const;
    virtual void Move(void* where);
    virtual void Call();
    virtual const void* TargetType() const;
    virtual void DeleteThis(bool deallocate);
};

// A callable with small-object storage (std::function layout).  src: reasoned name
struct Function {
    char storage[0x18];
    FunctionImpl* impl;

    void Tidy()
    {
        if (impl)
            impl->DeleteThis(impl != (FunctionImpl*)storage);
    }
};

// Compares stack entries by unique ID; vtable set by hand.  src: RTTI (GameScript::UniqueIDCompareFunctor)
struct UniqueIDCompareFunctor {
    const void* vtable;
    uint16_t id;
};

// Writes to a stack through a callable; vtable set by hand.  src: RTTI (GameScript::WriteStackWrapper)
struct WriteStackWrapper {
    const void* vtable;
    bool pending;
    bool done;
    Function write;
};

struct Source;
struct Manager;

extern const char DAT_142da6e10[];  // UniqueIDCompareFunctor vftable
extern const char DAT_142da6e28[];  // WriteStackWrapper vftable

void FUN_14141aa10(Function* function, Source* source);
void FUN_1403fb460(Manager* manager, UniqueIDCompareFunctor* compare, WriteStackWrapper* writer, void* extra);

// Runs the writer over the stack whose unique ID matches.
void FUN_1414204e0(Manager* manager, uint16_t id, Source* source)
{
    UniqueIDCompareFunctor compare;
    compare.vtable = DAT_142da6e10;
    compare.id = id;
    WriteStackWrapper writer;
    writer.vtable = DAT_142da6e28;
    writer.pending = true; writer.done = false;
    FUN_14141aa10(&writer.write, source);
    writer.pending = true; writer.done = false;
    FUN_1403fb460(manager, &compare, &writer, 0);
    writer.write.Tidy();
}
}   // namespace f4m_1414204e0

// @f4 0x141420560
namespace f4m_141420560 {
// The call interface of a stored callable (std::function's implementation base, MSVC 2012 layout).  src: reasoned name
class FunctionImpl {
public:
    virtual void Copy(void* where) const;
    virtual void Move(void* where);
    virtual void Call();
    virtual const void* TargetType() const;
    virtual void DeleteThis(bool deallocate);
};

// A callable with small-object storage (std::function layout).  src: reasoned name
struct Function {
    char storage[0x18];
    FunctionImpl* impl;

    void Tidy()
    {
        if (impl)
            impl->DeleteThis(impl != (FunctionImpl*)storage);
    }
};

// Compares stack entries by unique ID; vtable set by hand.  src: RTTI (GameScript::UniqueIDCompareFunctor)
struct UniqueIDCompareFunctor {
    const void* vtable;
    uint16_t id;
};

// Writes to a stack through a callable; vtable set by hand.  src: RTTI (GameScript::WriteStackWrapper)
struct WriteStackWrapper {
    const void* vtable;
    bool pending;
    bool done;
    Function write;
};

struct Source;
struct Manager;

extern const char DAT_142da6e10[];  // UniqueIDCompareFunctor vftable
extern const char DAT_142da6e28[];  // WriteStackWrapper vftable

void FUN_14141aaa0(Function* function, Source* source);
void FUN_1403fb460(Manager* manager, UniqueIDCompareFunctor* compare, WriteStackWrapper* writer, void* extra);

// Runs the writer over the stack whose unique ID matches.
void FUN_141420560(Manager* manager, uint16_t id, Source* source)
{
    UniqueIDCompareFunctor compare;
    compare.vtable = DAT_142da6e10;
    compare.id = id;
    WriteStackWrapper writer;
    writer.vtable = DAT_142da6e28;
    writer.pending = true; writer.done = false;
    FUN_14141aaa0(&writer.write, source);
    writer.pending = true; writer.done = false;
    FUN_1403fb460(manager, &compare, &writer, 0);
    writer.write.Tidy();
}
}   // namespace f4m_141420560

// @f4 0x1414205e0
namespace f4m_1414205e0 {
// The call interface of a stored callable (std::function's implementation base, MSVC 2012 layout).  src: reasoned name
class FunctionImpl {
public:
    virtual void Copy(void* where) const;
    virtual void Move(void* where);
    virtual void Call();
    virtual const void* TargetType() const;
    virtual void DeleteThis(bool deallocate);
};

// A callable with small-object storage (std::function layout).  src: reasoned name
struct Function {
    char storage[0x18];
    FunctionImpl* impl;

    void Tidy()
    {
        if (impl)
            impl->DeleteThis(impl != (FunctionImpl*)storage);
    }
};

// Compares stack entries by unique ID; vtable set by hand.  src: RTTI (GameScript::UniqueIDCompareFunctor)
struct UniqueIDCompareFunctor {
    const void* vtable;
    uint16_t id;
};

// Writes to a stack through a callable; vtable set by hand.  src: RTTI (GameScript::WriteStackWrapper)
struct WriteStackWrapper {
    const void* vtable;
    bool pending;
    bool done;
    Function write;
};

struct Source;
struct Manager;

extern const char DAT_142da6e10[];  // UniqueIDCompareFunctor vftable
extern const char DAT_142da6e28[];  // WriteStackWrapper vftable

void FUN_14141ab30(Function* function, Source* source);
void FUN_1403fb460(Manager* manager, UniqueIDCompareFunctor* compare, WriteStackWrapper* writer, void* extra);

// Runs the writer over the stack whose unique ID matches.
void FUN_1414205e0(Manager* manager, uint16_t id, Source* source)
{
    UniqueIDCompareFunctor compare;
    compare.vtable = DAT_142da6e10;
    compare.id = id;
    WriteStackWrapper writer;
    writer.vtable = DAT_142da6e28;
    writer.pending = true; writer.done = false;
    FUN_14141ab30(&writer.write, source);
    writer.pending = true; writer.done = false;
    FUN_1403fb460(manager, &compare, &writer, 0);
    writer.write.Tidy();
}
}   // namespace f4m_1414205e0

// @f4 0x141420660
namespace f4m_141420660 {
// The call interface of a stored callable (std::function's implementation base, MSVC 2012 layout).  src: reasoned name
class FunctionImpl {
public:
    virtual void Copy(void* where) const;
    virtual void Move(void* where);
    virtual void Call();
    virtual const void* TargetType() const;
    virtual void DeleteThis(bool deallocate);
};

// A callable with small-object storage (std::function layout).  src: reasoned name
struct Function {
    char storage[0x18];
    FunctionImpl* impl;

    void Tidy()
    {
        if (impl)
            impl->DeleteThis(impl != (FunctionImpl*)storage);
    }
};

// Compares stack entries by unique ID; vtable set by hand.  src: RTTI (GameScript::UniqueIDCompareFunctor)
struct UniqueIDCompareFunctor {
    const void* vtable;
    uint16_t id;
};

// Writes to a stack through a callable; vtable set by hand.  src: RTTI (GameScript::WriteStackWrapper)
struct WriteStackWrapper {
    const void* vtable;
    bool pending;
    bool done;
    Function write;
};

struct Source;
struct Manager;

extern const char DAT_142da6e10[];  // UniqueIDCompareFunctor vftable
extern const char DAT_142da6e28[];  // WriteStackWrapper vftable

void FUN_14141abc0(Function* function, Source* source);
void FUN_1403fb460(Manager* manager, UniqueIDCompareFunctor* compare, WriteStackWrapper* writer, void* extra);

// Runs the writer over the stack whose unique ID matches.
void FUN_141420660(Manager* manager, uint16_t id, Source* source)
{
    UniqueIDCompareFunctor compare;
    compare.vtable = DAT_142da6e10;
    compare.id = id;
    WriteStackWrapper writer;
    writer.vtable = DAT_142da6e28;
    writer.pending = true; writer.done = false;
    FUN_14141abc0(&writer.write, source);
    writer.pending = true; writer.done = false;
    FUN_1403fb460(manager, &compare, &writer, 0);
    writer.write.Tidy();
}
}   // namespace f4m_141420660

// @f4 0x1414206e0
namespace f4m_1414206e0 {
// The call interface of a stored callable (std::function's implementation base, MSVC 2012 layout).  src: reasoned name
class FunctionImpl {
public:
    virtual void Copy(void* where) const;
    virtual void Move(void* where);
    virtual void Call();
    virtual const void* TargetType() const;
    virtual void DeleteThis(bool deallocate);
};

// A callable with small-object storage (std::function layout).  src: reasoned name
struct Function {
    char storage[0x18];
    FunctionImpl* impl;

    void Tidy()
    {
        if (impl)
            impl->DeleteThis(impl != (FunctionImpl*)storage);
    }
};

// Compares stack entries by unique ID; vtable set by hand.  src: RTTI (GameScript::UniqueIDCompareFunctor)
struct UniqueIDCompareFunctor {
    const void* vtable;
    uint16_t id;
};

// Writes to a stack through a callable; vtable set by hand.  src: RTTI (GameScript::WriteStackWrapper)
struct WriteStackWrapper {
    const void* vtable;
    bool pending;
    bool done;
    Function write;
};

struct Source;
struct Manager;

extern const char DAT_142da6e10[];  // UniqueIDCompareFunctor vftable
extern const char DAT_142da6e28[];  // WriteStackWrapper vftable

void FUN_14141ac50(Function* function, Source* source);
void FUN_1403fb460(Manager* manager, UniqueIDCompareFunctor* compare, WriteStackWrapper* writer, void* extra);

// Runs the writer over the stack whose unique ID matches.
void FUN_1414206e0(Manager* manager, uint16_t id, Source* source)
{
    UniqueIDCompareFunctor compare;
    compare.vtable = DAT_142da6e10;
    compare.id = id;
    WriteStackWrapper writer;
    writer.vtable = DAT_142da6e28;
    writer.pending = true; writer.done = false;
    FUN_14141ac50(&writer.write, source);
    writer.pending = true; writer.done = false;
    FUN_1403fb460(manager, &compare, &writer, 0);
    writer.write.Tidy();
}
}   // namespace f4m_1414206e0

// @f4 0x141420760
namespace f4m_141420760 {
// The call interface of a stored callable (std::function's implementation base, MSVC 2012 layout).  src: reasoned name
class FunctionImpl {
public:
    virtual void Copy(void* where) const;
    virtual void Move(void* where);
    virtual void Call();
    virtual const void* TargetType() const;
    virtual void DeleteThis(bool deallocate);
};

// A callable with small-object storage (std::function layout).  src: reasoned name
struct Function {
    char storage[0x18];
    FunctionImpl* impl;

    void Tidy()
    {
        if (impl)
            impl->DeleteThis(impl != (FunctionImpl*)storage);
    }
};

// Compares stack entries by unique ID; vtable set by hand.  src: RTTI (GameScript::UniqueIDCompareFunctor)
struct UniqueIDCompareFunctor {
    const void* vtable;
    uint16_t id;
};

// Writes to a stack through a callable; vtable set by hand.  src: RTTI (GameScript::WriteStackWrapper)
struct WriteStackWrapper {
    const void* vtable;
    bool pending;
    bool done;
    Function write;
};

struct Source;
struct Manager;

extern const char DAT_142da6e10[];  // UniqueIDCompareFunctor vftable
extern const char DAT_142da6e28[];  // WriteStackWrapper vftable

void FUN_14141c3c0(Function* function, Source* source);
void FUN_1403fb460(Manager* manager, UniqueIDCompareFunctor* compare, WriteStackWrapper* writer, void* extra);

// Runs the writer over the stack whose unique ID matches.
void FUN_141420760(Manager* manager, uint16_t id, Source* source)
{
    UniqueIDCompareFunctor compare;
    compare.vtable = DAT_142da6e10;
    compare.id = id;
    WriteStackWrapper writer;
    writer.vtable = DAT_142da6e28;
    writer.pending = true; writer.done = false;
    FUN_14141c3c0(&writer.write, source);
    writer.pending = true; writer.done = false;
    FUN_1403fb460(manager, &compare, &writer, 0);
    writer.write.Tidy();
}
}   // namespace f4m_141420760

// @f4 0x141420800
namespace f4m_141420800 {
struct Object_141420800
{
    void FUN_1403f71a0();
};

void FUN_140089b00(void* item, void* value);

// Visit callback: applies the captured value to the item, then updates the captured object if any.
struct ApplyVisitor_141420800
{
    void FUN_141420800(void* item);

    void* value;                    // 0x00
    Object_141420800** object;      // 0x08
};

void ApplyVisitor_141420800::FUN_141420800(void* item)
{
    FUN_140089b00(item, value);
    Object_141420800* target = *object;
    if (target)
        target->FUN_1403f71a0();
}
}   // namespace f4m_141420800

// @f4 0x141420880
namespace f4m_141420880 {
extern "C" void FUN_1400899e0(void* self, void* ptr, uint8_t flag);
extern "C" void FUN_1403f71a0(void* self);

struct FUN_141402f00_Struct {
    void* unk00;
    void** unk08;
};

extern "C" void FUN_141420880(FUN_141402f00_Struct* self, void* param)
{
    FUN_1400899e0(param, self->unk00, 1);
    void* target = *self->unk08;
    if (target != nullptr) {
        FUN_1403f71a0(target);
    }
}
}   // namespace f4m_141420880

// @f4 0x1414208c0
namespace f4m_1414208c0 {
struct ExtraDataList;
struct ChangeTarget;

struct ChangeDispatch
{
    void* lifecycleAndQueryMethods[13];
    void (*markChanged)(ChangeTarget*, uint32_t);
};

struct ChangeTarget
{
    ChangeDispatch* dispatch;
};

struct EntryUpdate
{
    uint8_t value;
    ChangeTarget** target;
};

void FUN_1400983b0(ExtraDataList* list, uint32_t type, uint8_t value);

void FUN_1414208c0(EntryUpdate* update, ExtraDataList* list)
{
    FUN_1400983b0(list, 0x20, update->value);
    ChangeTarget* target = *update->target;
    if (target)
        return target->dispatch->markChanged(target, 0x80000000u);
}
}   // namespace f4m_1414208c0

// @f4 0x141420900
namespace f4m_141420900 {
extern "C" void FUN_1400899e0(void* self, void* param, uint32_t flags);
extern "C" void FUN_1403f71a0(void* self);

struct FUN_14140d7f0_Struct {
    void* unk00;
    void** unk08;
};

extern "C" void FUN_141420900(FUN_14140d7f0_Struct* self, void* param)
{
    FUN_1400899e0(param, self->unk00, 0);
    void* ptr = *self->unk08;
    if (ptr != nullptr) {
        FUN_1403f71a0(ptr);
    }
}
}   // namespace f4m_141420900
