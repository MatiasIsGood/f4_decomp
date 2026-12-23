// src/f4staging/f4blk_142750000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstring>

// @f4 0x14275e6b0
namespace f4m_14275e6b0 {
// src: PC_PDB_2019 (string constructor, assignment and destructor)
class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString& other);

private:
    const char* entry;
};

BSFixedString* FUN_141b41ca0(BSFixedString* string);
void FUN_141b41e60(BSFixedString* string);

// src: reasoned from the buffered and unbuffered storage write paths
namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const = 0;
    virtual uint64_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, int mode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(uint64_t size, unsigned char* data) const = 0;
    virtual BSStorageDefs::ErrorCode Write(uint64_t size, const unsigned char* data) = 0;

    template <class T>
    BSStorageDefs::ErrorCode Write(T value)
    {
        if (streaming && streamBuffer) {
            const BSStorageDefs::ErrorCode error = PrepareStreamBuffer(sizeof(T));
            if (error != BSStorageDefs::kSuccess)
                return error;
            StreamBuffer* buffer = streamBuffer;
            *reinterpret_cast<T*>(buffer->position) = value;
            buffer->position += sizeof(T);
            return BSStorageDefs::kSuccess;
        }
        return Write(sizeof(T), reinterpret_cast<const unsigned char*>(&value));
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t size);

private:
    struct StreamBuffer {
        unsigned char* begin;
        unsigned char* end;
        unsigned char* position;
    };

    uint64_t streamPosition;
    StreamBuffer* streamBuffer;
    bool streaming;
};

// src: PC_PDB_2019 (smart pointer layout)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };  // src: reasoned from the return value
}

// src: reasoned as the thread-local heap to use when formatting save errors
extern __declspec(thread) int DAT_146a8c9c0;
enum { kScriptHeap = 18 };

class ScopedScriptHeap {
public:
    ScopedScriptHeap() : previousHeap(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = kScriptHeap;
    }

    ~ScopedScriptHeap()
    {
        DAT_146a8c9c0 = previousHeap;
    }

private:
    int previousHeap;
};

namespace BSScript {

class ObjectTypeInfo;
class StructTypeInfo;
class Variable;

// src: PC_PDB_2019 (type names and accessors)
class TypeInfo {
public:
    enum RawType { kNone = 0, kObject = 1, kStruct = 7 };

    RawType GetRawType() const;
    ObjectTypeInfo* GetObjectTypeInfo() const;
    StructTypeInfo* GetStructTypeInfo() const;

private:
    uintptr_t type;
};

// src: reasoned from the shared name offset of object and struct types
struct NamedTypeInfo {
    uint32_t refCount;
    BSFixedString name;
};

class ObjectTypeInfo : public NamedTypeInfo {
public:
    virtual ~ObjectTypeInfo();
};

class StructTypeInfo : public NamedTypeInfo {
public:
    virtual ~StructTypeInfo();
};

// src: reasoned from the element type and size reads
struct ArrayStorage : BSTArrayHeapAllocator, BSTArrayBase {};

class Array {
public:
    uint32_t refCount;
    TypeInfo elementType;
    BSSpinLock lock;
    ArrayStorage elements;
};

// src: PC_PDB_2019 (cached error interface and severity type)
struct CachedErrorMessageVtable;

class ICachedErrorMessage {
public:
    const CachedErrorMessageVtable* vtable;
};

ICachedErrorMessage* FUN_14270a120(ICachedErrorMessage* message);
void FUN_14270a140(ICachedErrorMessage* message);

class ErrorLogger {
public:
    enum Severity { kError = 2 };
};

// src: RTTI (virtual machine interface)
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void ReservedVmSlot01() = 0;
    virtual void ReservedVmSlot02() = 0;
    virtual void ReservedVmSlot03() = 0;
    virtual void ReservedVmSlot04() = 0;
    virtual void ReservedVmSlot05() = 0;
    virtual void ReservedVmSlot06() = 0;
    virtual void ReservedVmSlot07() = 0;
    virtual void ReservedVmSlot08() = 0;
    virtual void ReservedVmSlot09() = 0;
    virtual void ReservedVmSlot10() = 0;
    virtual void ReservedVmSlot11() = 0;
    virtual void ReservedVmSlot12() = 0;
    virtual void ReservedVmSlot13() = 0;
    virtual void ReservedVmSlot14() = 0;
    virtual void ReservedVmSlot15() = 0;
    virtual void ReservedVmSlot16() = 0;
    virtual void ReservedVmSlot17() = 0;
    virtual void ReservedVmSlot18() = 0;
    virtual void ReservedVmSlot19() = 0;
    virtual void ReservedVmSlot20() = 0;
    virtual void ReservedVmSlot21() = 0;
    virtual void ReservedVmSlot22() = 0;
    virtual void ReservedVmSlot23() = 0;
    virtual void ReservedVmSlot24() = 0;
    virtual void ReservedVmSlot25() = 0;
    virtual void ReservedVmSlot26() = 0;
    virtual void ReservedVmSlot27() = 0;
    virtual void ReservedVmSlot28() = 0;
    virtual void ReservedVmSlot29() = 0;
    virtual void ReservedVmSlot30() = 0;
    virtual void ReservedVmSlot31() = 0;
    virtual void ReservedVmSlot32() = 0;
    virtual void ReservedVmSlot33() = 0;
    virtual void ReservedVmSlot34() = 0;
    virtual void ReservedVmSlot35() = 0;
    virtual void ReservedVmSlot36() = 0;
    virtual void ReservedVmSlot37() = 0;
    virtual void ReservedVmSlot38() = 0;
    virtual void ReservedVmSlot39() = 0;
    virtual void ReservedVmSlot40() = 0;
    virtual void ReservedVmSlot41() = 0;
    virtual void ReservedVmSlot42() = 0;
    virtual void ReservedVmSlot43() = 0;
    virtual void ReservedVmSlot44() = 0;
    virtual void ReservedVmSlot45() = 0;
    virtual void ReservedVmSlot46() = 0;
    virtual void ReservedVmSlot47() = 0;
    virtual void ReservedVmSlot48() = 0;
    virtual void ReservedVmSlot49() = 0;
    virtual void ReservedVmSlot50() = 0;
    virtual void ReservedVmSlot51() = 0;
    virtual void ReservedVmSlot52() = 0;
    virtual void ReservedVmSlot53() = 0;
    virtual void ReservedVmSlot54() = 0;
    virtual void ReservedVmSlot55() = 0;
    virtual void ReservedVmSlot56() = 0;
    virtual void ReservedVmSlot57() = 0;
    virtual void ReservedVmSlot58() = 0;
    virtual void ReservedVmSlot59() = 0;
    virtual void ReservedVmSlot60() = 0;
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message,
                                         ErrorLogger::Severity severity) const = 0;
};

namespace Internal {

// src: PC_PDB_2019 (string table writer)
class WritableStringTable {
public:
    bool WriteString(BSStorage& storage, const BSFixedString& text) const;
};

// src: reasoned from save handle lookup and string table access
class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
    virtual void ReservedSaveSlot01() = 0;
    virtual void ReservedSaveSlot02() = 0;
    virtual void ReservedSaveSlot03() = 0;
    virtual void ReservedSaveSlot04() = 0;
    virtual void ReservedSaveSlot05() = 0;
    virtual void ReservedSaveSlot06() = 0;
    virtual void ReservedSaveSlot07() = 0;
    virtual void ReservedSaveSlot08() = 0;
    virtual void ReservedSaveSlot09() = 0;
    virtual void ReservedSaveSlot10() = 0;
    virtual void ReservedSaveSlot11() = 0;
    virtual void ReservedSaveSlot12() = 0;
    virtual void ReservedSaveSlot13() = 0;
    virtual void ReservedSaveSlot14() = 0;
    virtual uint64_t GetArrayHandle(const Array* array) const = 0;
    virtual void ReservedSaveSlot16() = 0;
    virtual void ReservedSaveSlot17() = 0;
    virtual void ReservedSaveSlot18() = 0;
    virtual const WritableStringTable& GetWritableStringTable() const = 0;
};

// src: reasoned from the cached message's script handle capture
struct ArrayWriteErrorFormatter {
    const uint64_t& handle;
};

// src: RTTI (cached error specialization)
extern const CachedErrorMessageVtable DAT_14307f848;
struct CachedArrayWriteError : ICachedErrorMessage {
    void Initialize(const ArrayWriteErrorFormatter& errorFormatter)
    {
        FUN_14270a120(this);
        vtable = &DAT_14307f848;
        formatter = &errorFormatter;
        FUN_141b41ca0(&text);
    }

    void Release()
    {
        FUN_141b41e60(&text);
        FUN_14270a140(this);
    }

    const ArrayWriteErrorFormatter* formatter;
    BSFixedString text;
};

// src: PC_PDB_2019 0x14275e6b0
class WriteArrayTableFunctor {
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<Array>& apArray);

private:
    BSStorage* storage;
    const IVMSaveLoadInterface* saveLoad;
    const IVirtualMachine* vm;
    bool success;
};

// src: PC_PDB_2019 0x14275e6b0
BSContainer::ForEachResult WriteArrayTableFunctor::operator()(const BSTSmartPointer<Array>& apArray)
{
    TypeInfo::RawType elementType = TypeInfo::kNone;
    BSFixedString selementArrayTypeName;
    FUN_141b41ca0(&selementArrayTypeName);
    uint64_t uiscriptHandle = 0;
    uint32_t size = 0;

    if (apArray.get()) {
        uiscriptHandle = saveLoad->GetArrayHandle(apArray.get());
        const TypeInfo& type = apArray->elementType;
        elementType = type.GetRawType();
        if (elementType == TypeInfo::kObject) {
            const ObjectTypeInfo* objectType = type.GetObjectTypeInfo();
            if (objectType)
                selementArrayTypeName = objectType->name;
        } else if (elementType == TypeInfo::kStruct) {
            const StructTypeInfo* structType = type.GetStructTypeInfo();
            if (structType)
                selementArrayTypeName = structType->name;
        }

        size = apArray->elements.size;
    }

    success = success && storage->Write(uiscriptHandle) == BSStorageDefs::kSuccess;
    success = success && storage->Write(static_cast<uint8_t>(elementType)) == BSStorageDefs::kSuccess;
    if (elementType == TypeInfo::kObject || elementType == TypeInfo::kStruct)
        success = success && saveLoad->GetWritableStringTable().WriteString(*storage, selementArrayTypeName);

    success = success && storage->Write(size) == BSStorageDefs::kSuccess;
    if (!success) {
        const ScopedScriptHeap heapScope;
        const ArrayWriteErrorFormatter formatter = { uiscriptHandle };
        {
            const IVirtualMachine& errorVm = *vm;
            CachedArrayWriteError message;
            message.Initialize(formatter);
            errorVm.PostCachedErrorToLogger(message, ErrorLogger::kError);
            message.Release();
        }
    }
    const BSContainer::ForEachResult result = success ? BSContainer::kContinue : BSContainer::kStop;
    FUN_141b41e60(&selementArrayTypeName);
    return result;
}

}  // namespace Internal
}  // namespace BSScript
}   // namespace f4m_14275e6b0

// @f4 0x14275e940
namespace f4m_14275e940 {
// The thread's current memory context.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for the lifetime of the object.
struct MemoryContextScope {
    MemoryContextScope(uint32_t context) : previousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previousContext; }

    uint32_t previousContext;
};

int FormatTextBuffer(char* buffer, uint64_t bufferSize, const char* format, ...);

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* data;
};

namespace BSStorageDefs {
enum ErrorCode {
    kSuccess = 0
};
}

class BSStorage {
public:
    struct StreamBuffer {
        char* buffer;
        uint64_t size;
        char* current;
    };

    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(uint64_t offset, int origin) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t numBytes, char* bytes) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t numBytes, const char* bytes);

    template <class T>
    BSStorageDefs::ErrorCode Write(T value) {
        if (useStreamBuffer && streamBuffer) {
            BSStorageDefs::ErrorCode result = PrepareStreamBuffer(sizeof(T));
            if (result != BSStorageDefs::kSuccess) {
                return result;
            }
            StreamBuffer* buffer = streamBuffer;
            *reinterpret_cast<T*>(buffer->current) = value;
            buffer->current += sizeof(T);
            return BSStorageDefs::kSuccess;
        }
        return Write(sizeof(T), reinterpret_cast<const char*>(&value));
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t size);

    uint64_t unknown08;
    StreamBuffer* streamBuffer;
    bool useStreamBuffer;
};

template <>
BSStorageDefs::ErrorCode BSStorage::Write<uint64_t>(uint64_t value);

template <class T>
class BSTSmartPointer {
public:
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace BSScript {

namespace ErrorLogger {
enum Severity {
    kInfo = 0,
    kWarning = 1,
    kError = 2,
    kFatal = 3
};
}

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& message) const = 0;
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T message) : errorMessage(message) {}
    virtual void GetErrorMsg(BSFixedString& message) const;

private:
    T errorMessage;
    BSFixedString cachedMessage;
};
}

class Array;
class IVirtualMachine;

class IVMSaveLoadInterface {
public:
    virtual void VirtualFunction000();
    virtual void VirtualFunction001();
    virtual void VirtualFunction002();
    virtual void VirtualFunction003();
    virtual void VirtualFunction004();
    virtual void VirtualFunction005();
    virtual void VirtualFunction006();
    virtual void VirtualFunction007();
    virtual void VirtualFunction008();
    virtual void VirtualFunction009();
    virtual void VirtualFunction010();
    virtual void VirtualFunction011();
    virtual void VirtualFunction012();
    virtual void VirtualFunction013();
    virtual void VirtualFunction014();
    virtual uint64_t GetSaveHandle(const Array* array) const;
};

class IVirtualMachine {
public:
    virtual void VirtualFunction000();
    virtual void VirtualFunction001();
    virtual void VirtualFunction002();
    virtual void VirtualFunction003();
    virtual void VirtualFunction004();
    virtual void VirtualFunction005();
    virtual void VirtualFunction006();
    virtual void VirtualFunction007();
    virtual void VirtualFunction008();
    virtual void VirtualFunction009();
    virtual void VirtualFunction010();
    virtual void VirtualFunction011();
    virtual void VirtualFunction012();
    virtual void VirtualFunction013();
    virtual void VirtualFunction014();
    virtual void VirtualFunction015();
    virtual void VirtualFunction016();
    virtual void VirtualFunction017();
    virtual void VirtualFunction018();
    virtual void VirtualFunction019();
    virtual void VirtualFunction020();
    virtual void VirtualFunction021();
    virtual void VirtualFunction022();
    virtual void VirtualFunction023();
    virtual void VirtualFunction024();
    virtual void VirtualFunction025();
    virtual void VirtualFunction026();
    virtual void VirtualFunction027();
    virtual void VirtualFunction028();
    virtual void VirtualFunction029();
    virtual void VirtualFunction030();
    virtual void VirtualFunction031();
    virtual void VirtualFunction032();
    virtual void VirtualFunction033();
    virtual void VirtualFunction034();
    virtual void VirtualFunction035();
    virtual void VirtualFunction036();
    virtual void VirtualFunction037();
    virtual void VirtualFunction038();
    virtual void VirtualFunction039();
    virtual void VirtualFunction040();
    virtual void VirtualFunction041();
    virtual void VirtualFunction042();
    virtual void VirtualFunction043();
    virtual void VirtualFunction044();
    virtual void VirtualFunction045();
    virtual void VirtualFunction046();
    virtual void VirtualFunction047();
    virtual void VirtualFunction048();
    virtual void VirtualFunction049();
    virtual void VirtualFunction050();
    virtual void VirtualFunction051();
    virtual void VirtualFunction052();
    virtual void VirtualFunction053();
    virtual void VirtualFunction054();
    virtual void VirtualFunction055();
    virtual void VirtualFunction056();
    virtual void VirtualFunction057();
    virtual void VirtualFunction058();
    virtual void VirtualFunction059();
    virtual void VirtualFunction060();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message, ErrorLogger::Severity severity) const;
};

class Array {
public:
    bool SaveArray(BSStorage& storage, const IVMSaveLoadInterface& saveLoad, const IVirtualMachine& vm) const;
    static bool SaveEmptyArray(BSStorage& storage, const IVMSaveLoadInterface& saveLoad);
};

}  // namespace BSScript

// Writes each array of the virtual machine to the save game.
struct ArraySaveFunctor {
    BSContainer::ForEachResult FUN_14275e940(const BSTSmartPointer<BSScript::Array>& array);

    BSStorage* storage;
    const BSScript::IVMSaveLoadInterface* saveLoad;
    BSScript::IVirtualMachine* vm;
    bool success;
};

BSContainer::ForEachResult ArraySaveFunctor::FUN_14275e940(const BSTSmartPointer<BSScript::Array>& array)
{
    if (array.get()) {
        uint64_t handle = saveLoad->GetSaveHandle(array.get());
        success = success && storage->Write(handle) == BSStorageDefs::kSuccess;
        success = success && array->SaveArray(*storage, *saveLoad, *vm);
        if (!success) {
            MemoryContextScope context(0x12);
            char message[1024];
            FormatTextBuffer(message, sizeof(message), "Failed to write array 0x%016I64X to save game", handle);
            BSScript::IVirtualMachine* virtualMachine = vm;
            virtualMachine->PostCachedErrorToLogger(BSScript::Internal::CachedErrorMessageImpl<char*>(message), BSScript::ErrorLogger::kError);
        }
    } else {
        success = success && storage->Write(0u) == BSStorageDefs::kSuccess;
        success = success && BSScript::Array::SaveEmptyArray(*storage, *saveLoad);
        if (!success) {
            BSScript::IVirtualMachine* virtualMachine = vm;
            virtualMachine->PostCachedErrorToLogger(BSScript::Internal::CachedErrorMessageImpl<const char*>("Failed to write Null array to save game"), BSScript::ErrorLogger::kError);
        } else {
            BSScript::IVirtualMachine* virtualMachine = vm;
            virtualMachine->PostCachedErrorToLogger(BSScript::Internal::CachedErrorMessageImpl<const char*>("Null array written to save game"), BSScript::ErrorLogger::kWarning);
        }
    }
    return success ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace f4m_14275e940

// @f4 0x14275ee90
namespace f4m_14275ee90 {
// src: PC_PDB_2019 0x14275ee90
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);
    const char* QString() const;
    const char* text;
};
namespace BSScript {
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};
namespace Internal {
template<class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    T text;
    BSFixedString cache;
    CachedErrorMessageImpl(T text) : text(text) {}
};
}}
struct ObjectType {
    virtual ~ObjectType();
    volatile long references;
    BSFixedString name;
};
struct ScriptObject { unsigned flags; ObjectType* type; };
struct AttachedScript {
    uintptr_t tagged;
    ScriptObject* Object() const { return reinterpret_cast<ScriptObject*>(tagged & ~uintptr_t(1)); }
};
struct Storage;
struct StorageOps { void* operations[5]; int (*Write)(Storage*,size_t,const void*); };
struct StreamBuffer { void* start; void* end; char* cursor; };
int FUN_140466520(Storage*,size_t);
struct Storage {
    StorageOps* ops;
    uintptr_t streamState;
    StreamBuffer* buffer;
    bool buffered;
    template<class T> int Write(T value) {
        if (buffered && buffer) {
            int error = FUN_140466520(this,sizeof(T)); if (error) return error;
            StreamBuffer* output = buffer;
            memcpy(output->cursor,&value,sizeof(T));
            output->cursor += sizeof(T);
            return 0;
        }
        return ops->Write(this,sizeof(T),&value);
    }
};
struct Writer; struct WriterOps { void* operations[2]; bool (*WriteHandle)(Writer*,Storage*,uint64_t); };
struct Writer {WriterOps* ops;};
struct Policy; struct PolicyOps {void* operations[15]; void (*GetName)(Policy*,uint64_t,BSFixedString*);};
struct Policy {PolicyOps* ops;};
struct SaveContext;
struct ContextOps {void* methods[8]; uint64_t (*GetID)(SaveContext*,ScriptObject*); void* storageMethods[10]; void* (*GetStringTable)(SaveContext*);};
struct SaveContext {ContextOps* ops;};
struct Logger; struct LoggerOps {void* methods[61]; void (*Report)(Logger*,BSScript::ICachedErrorMessage*,unsigned);};
struct Logger {LoggerOps* ops;};
bool FUN_14270e9e0(void*,Storage&,const BSFixedString&);
int FormatTextBuffer(char*,size_t,const char*,...);
extern __declspec(thread) int DAT_146a8c9c0;
struct AllocationContextScope {
    int previous;
    void Enter(int context) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = context; }
    void Leave() { DAT_146a8c9c0 = previous; }
};
struct WriteObjectTableEntryFunctor {
    Storage* stream;
    Writer* writer;
    Policy* policy;
    SaveContext* context;
    Logger* logger;
    uint64_t handle;
    bool success;
    int FUN_14275ee90(const AttachedScript& attached);
};
int WriteObjectTableEntryFunctor::FUN_14275ee90(const AttachedScript& attached) {
    BSFixedString typeName;
    bool flagged = false;
    uint64_t id = 0;
    if (attached.Object()) {
        id = context->ops->GetID(context, attached.Object());
        flagged = (attached.tagged & 1) != 0;
        ObjectType* type = attached.Object()->type;
        if (type) {
            _InterlockedIncrement(&type->references);
            typeName = type->name;
            if (!_InterlockedDecrement(&type->references)) delete type;
        }
    }
    success = success && !stream->Write(id);
    success = success && FUN_14270e9e0(context->ops->GetStringTable(context),*stream,typeName);
    success = success && writer->ops->WriteHandle(writer,stream,handle);
    success = success && !stream->Write(flagged);
    if (!success) {
        AllocationContextScope scope;
        scope.Enter(18);
        {
            BSFixedString objectName;
            policy->ops->GetName(policy,handle,&objectName);
            char text[1024];
            FormatTextBuffer(text,sizeof(text),"Failed to write object table entry for script %s attached to %s to save game",typeName.QString(),objectName.QString());
            Logger* log = logger;
            BSScript::Internal::CachedErrorMessageImpl<char*> message(text);
            log->ops->Report(log,&message,2);
        }
        scope.Leave();
    }
    return success ? 1 : 0;
}
}   // namespace f4m_14275ee90
