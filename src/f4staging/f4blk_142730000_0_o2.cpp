// src/f4staging/f4blk_142730000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142730110
namespace f4m_142730110 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    void* m20; // +0x20
    void* m28; // +0x28
    int m30; // +0x30
    uint8_t pad34[0x4];
    int m38; // +0x38
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    void* m20; // +0x20
    void* m28; // +0x28
    int m30; // +0x30
    uint8_t pad34[0x4];
    int m38; // +0x38
};

void FUN_141b41e40(void*, void*);
void FUN_141b41e60(void*);
void FUN_141b41fc0(void*, void*);

void FUN_142730110(Object* apArg1, Object2* apArg2)
{
    __int64 tmp;
    int value = apArg2->m0;
    apArg2->m0 = apArg1->m0;
    apArg1->m0 = value;
    FUN_141b41e40(&tmp, &apArg2->m8);
    FUN_141b41fc0(&apArg2->m8, &apArg1->m8);
    FUN_141b41fc0(&apArg1->m8, &tmp);
    FUN_141b41e60(&tmp);
    FUN_141b41e40(&tmp, &apArg2->m10);
    FUN_141b41fc0(&apArg2->m10, &apArg1->m10);
    FUN_141b41fc0(&apArg1->m10, &tmp);
    FUN_141b41e60(&tmp);
    FUN_141b41e40(&tmp, &apArg2->m18);
    FUN_141b41fc0(&apArg2->m18, &apArg1->m18);
    FUN_141b41fc0(&apArg1->m18, &tmp);
    FUN_141b41e60(&tmp);
    int value3 = apArg2->m38;
    apArg2->m38 = apArg1->m38;
    apArg1->m38 = value3;
    void* value5 = (&apArg2->m20)[0];
    (&apArg2->m20)[0] = (&apArg1->m20)[0];
    (&apArg1->m20)[0] = value5;
    void* value7 = apArg2->m28;
    apArg2->m28 = apArg1->m28;
    apArg1->m28 = value7;
    int value9 = apArg2->m30;
    apArg2->m30 = (&apArg1->m30)[0];
    int value10 = apArg1->m30;
    apArg1->m30 = value9;
}
}   // namespace f4m_142730110

// @f4 0x142730330
namespace f4m_142730330 {
// FUN_142730330: 198 bytes.
// Swap two engine records that own two pointer-sized handles plus several scalar fields.

extern "C" {
void* FUN_141b41e40(void* dst, void* src);
void* FUN_141b41fc0(void* lhs, void* rhs);
void FUN_141b41e60(void* holder);
}

struct SwapRecord {
    uint64_t handle0;
    uint64_t handle1;
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    uint32_t padding24;
    uint32_t field28;
};

template <class T>
static void swapValue(T& lhs, T& rhs)
{
    T saved = lhs;
    lhs = rhs;
    rhs = saved;
}

void FUN_142730330(SwapRecord* first, SwapRecord* second)
{
    uint64_t temporary;

    FUN_141b41e40(&temporary, &second->handle0);
    FUN_141b41fc0(&second->handle0, &first->handle0);
    FUN_141b41fc0(&first->handle0, &temporary);
    FUN_141b41e60(&temporary);

    FUN_141b41e40(&temporary, &second->handle1);
    FUN_141b41fc0(&second->handle1, &first->handle1);
    FUN_141b41fc0(&first->handle1, &temporary);
    FUN_141b41e60(&temporary);

    swapValue(second->field28, first->field28);
    swapValue(second->field10, first->field10);
    swapValue(second->field18, first->field18);
    swapValue(second->field20, first->field20);
}
}   // namespace f4m_142730330

// @f4 0x142730630
namespace f4m_142730630 {
struct Version_142730630
{
    char pad[0x30];
    uint8_t major;
    uint8_t minor;
};

bool FUN_142730630(Version_142730630* self, uint8_t major, uint8_t minor)
{
    if (self->major < major || (self->major == major && self->minor < minor)) return true;
    return false;
}
}   // namespace f4m_142730630

// @f4 0x142730650
namespace f4m_142730650 {
void FUN_142794710(void* apObject);

void FUN_142730650(char* apThis)
{
	void* pObject = *reinterpret_cast<void**>(apThis + 0x10);
	if (pObject)
		FUN_142794710(pObject);
}
}   // namespace f4m_142730650

// @f4 0x142730670
namespace f4m_142730670 {
struct Interface_142730670;

struct StreamBuffer_142730670
{
    uint8_t unk00[0x10];               
    uint8_t* current;                  
};

struct Storage_142730670
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual uint32_t unk28(size_t size, const void* data);

    uint64_t field08;                    
    StreamBuffer_142730670* buffer;    
    uint8_t flags;                     
};

uint32_t FUN_140466520(Storage_142730670* storage, size_t size);

template <typename T>
static inline bool writeValue_142730670(Storage_142730670* storage, T value)
{
    if (storage->flags != 0 && storage->buffer != 0)
    {
        if (FUN_140466520(storage, sizeof(T)) != 0)
            return false;
        StreamBuffer_142730670* buf = storage->buffer;
        *reinterpret_cast<T*>(buf->current) = value;
        buf->current += sizeof(T);
        return true;
    }
    if (storage->unk28(sizeof(T), &value) != 0)
        return false;
    return true;
}

static inline bool writeValue_142730670(Storage_142730670* storage, bool value)
{
    uint8_t local = value != 0;
    if (storage->flags != 0 && storage->buffer != 0)
    {
        if (FUN_140466520(storage, 1) == 0)
        {
            StreamBuffer_142730670* buf = storage->buffer;
            *buf->current = local;
            ++buf->current;
            return true;
        }
    }
    else
    {
        if (storage->unk28(1, &local) == 0)
            return true;
    }
    return false;
}

struct QueryObject_142730670;

bool FUN_142794870(QueryObject_142730670* query, Storage_142730670& storage, const Interface_142730670& interface);

struct MemberObject_142730670
{
    uint8_t unk00[0x80];               
    uint32_t value;                    
};

struct FunctionMessage_142730670
{
    uint8_t firstByte;                 
    uint8_t unk01[7];                  
    MemberObject_142730670* member;    
    QueryObject_142730670* query;      
};

bool FUN_142730670(const FunctionMessage_142730670* function, Storage_142730670& storage, const Interface_142730670& interface)
{
    bool ok = writeValue_142730670(&storage, function->firstByte)
           && writeValue_142730670(&storage, function->member->value);

    bool hasQuery = function->query != 0;
    bool result;
    if (ok)
        result = writeValue_142730670(&storage, hasQuery);
    else
        result = false;
    if (hasQuery && result)
        result = FUN_142794870(function->query, storage, interface);
    return result;
}
}   // namespace f4m_142730670

// @f4 0x1427307e0
namespace f4m_1427307e0 {
// The save storage: slot 4 reads size bytes, returning 0 on success.
class Storage_1427307e0
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual int Read(uint32_t size, void* buffer);                     // 0x20
};

// Resolves saved ids (slot 18).
class Resolver_1427307e0
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17();
    virtual bool Resolve(uint32_t id, void* out);                     // 0x90
};

class Value_1427307e0
{
public:
    virtual ~Value_1427307e0();
    volatile long refCount;                                            // 0x08
};

struct Context_1427307e0;

bool FUN_142794af0(Storage_1427307e0* storage, Resolver_1427307e0* resolver, Context_1427307e0* context, bool* ok, Value_1427307e0** value);

struct SavedEntry_1427307e0
{
    uint32_t kind;                     // 0x00
    char pad04[4];
    char target[8];                    // 0x08
    Value_1427307e0* value;            // 0x10

    bool FUN_1427307e0(Storage_1427307e0* storage, Resolver_1427307e0* resolver, Context_1427307e0* context, bool* ok);
};

// Loads the entry: a kind byte (0-2), the target id, and an optional value.
bool SavedEntry_1427307e0::FUN_1427307e0(Storage_1427307e0* storage, Resolver_1427307e0* resolver, Context_1427307e0* context, bool* ok)
{
    uint8_t kind = 0;
    bool valid;
    uint8_t rawKind;
    if (storage->Read(1, &rawKind) == 0 && (kind = rawKind) < 3)
        valid = true;
    else
        valid = false;
    this->kind = kind;

    uint32_t id = 0;
    bool success;
    if (valid)
    {
        uint32_t rawID;
        if (storage->Read(4, &rawID) == 0)
        {
            id = rawID;
            success = true;
        }
        else
            success = false;
    }
    else
        success = false;
    *ok = resolver->Resolve(id, target) && *ok;

    if (success)
    {
        bool hasValue;
        if (storage->Read(1, &hasValue) == 0)
        {
            success = true;
            if (hasValue)
            {
                if (FUN_142794af0(storage, resolver, context, ok, &value) && value)
                    return success;
                return false;
            }
        }
        else
            success = false;
    }
    else
        success = false;
    Value_1427307e0* old = value;
    if (old)
    {
        value = 0;
        if (_InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return success;
}
}   // namespace f4m_1427307e0

// @f4 0x142730940
namespace f4m_142730940 {
// The memory a stream writes into directly.
struct StreamBuffer {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;
};

// An output stream: writes go straight into its buffer when it has one, else through the stream's own routine.
// Results are error codes, 0 for success.
class Stream {
public:
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4();
    virtual int32_t WriteBytes(uint32_t size, const void* bytes);

    int32_t FUN_140466520(uint32_t size);

    // Writes one value.
    template <class Type>
    int32_t Write(Type value)
    {
        int32_t error;
        if (buffered && buffer) {
            error = FUN_140466520(sizeof(Type));
            if (error == 0) {
                StreamBuffer* target = buffer;
                *reinterpret_cast<Type*>(target->cursor) = value;
                target->cursor += sizeof(Type);
            }
        } else {
            error = WriteBytes(sizeof(Type), &value);
        }
        return error;
    }

    void* unk08;
    StreamBuffer* buffer;
    bool buffered;
};

struct Header {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint32_t id;
};

struct Child {
    bool FUN_142794870(Stream* stream, void* context);
};

struct Node {
    bool FUN_142730940(Stream* stream, void* context);

    Header* header;
    Child* child;
};

// Saves the node: its header's id, a byte saying whether it has a child, and then the child itself. Returns false
// as soon as a write fails.
bool Node::FUN_142730940(Stream* stream, void* context)
{
    int32_t error = stream->Write<uint32_t>(header->id);
    uint8_t hasChild = child != 0;
    if (error == 0) {
        error = stream->Write<bool>(hasChild != 0);
        if (error == 0) {
            if (hasChild) {
                return child->FUN_142794870(stream, context);
            }
            return true;
        }
    }
    return false;
}
}   // namespace f4m_142730940

// @f4 0x142730a50
namespace f4m_142730a50 {
struct BSTSmartPointerIntrusiveRefCount;

// An intrusive smart pointer: the pointee keeps its count at +0x08 and deletes itself at zero.
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    void Reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            if (!_InterlockedDecrement(&pOld->iRefCount))
                delete pOld;
        }
    }

    T* pPtr;
};

// A save-game stream.
class BSStorage
{
public:
    enum ErrorCode
    {
        kSuccess = 0
    };

    virtual ~BSStorage();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual ErrorCode Read(unsigned __int64 auiSize, void* apBuffer) const;  // slot 4
};

namespace BSScript
{
class Stack
{
public:
    virtual ~Stack();

    long iRefCount;  // 0x08
};

class IVirtualMachine;

// Resolves saved ids back to live objects while a save loads.
class IVMSaveLoadInterface
{
public:
    virtual ~IVMSaveLoadInterface();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual bool GetStackByID(unsigned int auiStackID, BSTSmartPointer<Stack>& arspStack) const;  // slot 18
};

namespace Internal
{
class IFuncCallQuery
{
public:
    virtual ~IFuncCallQuery();

    static bool ReadQuery(const BSStorage& akStorage, const IVMSaveLoadInterface& akSaveLoadInterface, IVirtualMachine& arkVM,
                          bool& arbDataValid, BSTSmartPointer<IFuncCallQuery>& arspQuery);

    long iRefCount;  // 0x08
};

// A stack waiting on a function call, with the query that will resume it.
class SuspendedStack
{
public:
    bool ReadStack(const BSStorage& akStorage, const IVMSaveLoadInterface& akSaveLoadInterface, IVirtualMachine& arkVM, bool& arbDataValid);

    BSTSmartPointer<Stack> pStack;                    // 0x00
    BSTSmartPointer<IFuncCallQuery> pFuncCallQuery;   // 0x08
};

// src: PC_PDB_2019 0x142730a50
bool SuspendedStack::ReadStack(const BSStorage& akStorage, const IVMSaveLoadInterface& akSaveLoadInterface, IVirtualMachine& arkVM, bool& arbDataValid)
{
    unsigned int uiStackID;
    const BSStorage::ErrorCode eError = akStorage.Read(sizeof(uiStackID), &uiStackID);
    const unsigned int uiID = eError == BSStorage::kSuccess ? uiStackID : 0;
    bool bResult = eError == BSStorage::kSuccess;
    arbDataValid = akSaveLoadInterface.GetStackByID(uiID, pStack) && pStack.pPtr && arbDataValid;
    if (bResult)
    {
        bool bHasQuery;
        if (akStorage.Read(sizeof(bHasQuery), &bHasQuery) == BSStorage::kSuccess)
        {
            bResult = true;
            if (bHasQuery)
                return IFuncCallQuery::ReadQuery(akStorage, akSaveLoadInterface, arkVM, arbDataValid, pFuncCallQuery);
        }
        else
        {
            bResult = false;
        }
    }
    else
    {
        bResult = false;
    }
    pFuncCallQuery.Reset();
    return bResult;
}
}
}
}   // namespace f4m_142730a50
