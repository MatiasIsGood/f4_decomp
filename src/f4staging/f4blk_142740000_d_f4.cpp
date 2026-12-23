// src/f4staging/f4blk_142740000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14274d110
namespace f4m_14274d110 {
namespace BSScript {
class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo();
    long refCount;
    BSFixedString sName;
    ObjectTypeInfo *pParentTypeInfo;
    char typeData[0x20];
    unsigned eLinkedValid : 2;
    unsigned bConst : 1;
    void release() {
        if (!_InterlockedDecrement(&refCount)) delete this;
    }
};

}
using namespace BSScript;
struct TypePtr {
    ObjectTypeInfo *ptr;
    TypePtr(ObjectTypeInfo *p) : ptr(0) {
        if (p) { ptr = p; _InterlockedIncrement(&p->refCount); }
    }
    TypePtr(const TypePtr &other) : ptr(other.ptr) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~TypePtr() { if (ptr) ptr->release(); }
    void assign(ObjectTypeInfo *next) {
        if (next != ptr) {
            ObjectTypeInfo *old = ptr;
            ptr = next;
            if (next) _InterlockedIncrement(&next->refCount);
            if (old) old->release();
        }
    }
    TypePtr &operator=(const TypePtr &other) {
        ObjectTypeInfo *next = other.ptr;
        if (next != ptr) {
            ObjectTypeInfo *old = ptr;
            if (next) _InterlockedIncrement(&next->refCount);
            ptr = next;
            if (old) old->release();
        }
        return *this;
    }
};
namespace BSScript {
class Object {
public:
    unsigned state;
    TypePtr pType;
    void IncRef();
    unsigned DecRef();
    ~Object();
    static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
}
struct ObjectPtr {
    Object *ptr;
    void assign(Object *next) {
        if (next != ptr) {
            Object *old = ptr;
            if (next) next->IncRef();
            ptr = next;
            if (old && !old->DecRef()) delete old;
        }
    }
};
extern ObjectPtr &FUN_1412d07d0(ObjectPtr *self, const ObjectPtr &rhs);
struct AttachedScript {
    uintptr_t bits;
    Object *get() const { return reinterpret_cast<Object *>(bits & ~uintptr_t(1)); }
};
struct lambda_930cba5d84e5ab0d55e2fed36d85771f {
    ObjectPtr &arAttachedObj;
    const BSFixedString &stypeName;
    const bool &abMatchExactType;
    ObjectPtr &pconstObj;
    TypePtr &pconstObjType;
    unsigned operator()(const AttachedScript &aObjToCheck) const;
};
// src: PC_PDB_2019 0x14274d110
unsigned lambda_930cba5d84e5ab0d55e2fed36d85771f::operator()(const AttachedScript &aObjToCheck) const {
    Object *object = aObjToCheck.get();
    TypePtr type(object->pType.ptr);
    bool isConst = type.ptr ? type.ptr->bConst : false;
    while (!arAttachedObj.ptr && type.ptr) {
        if (type.ptr->sName.pData == stypeName.pData)
            arAttachedObj.assign(object);
        else
            type.assign(type.ptr->pParentTypeInfo);
        if (abMatchExactType && type.ptr)
            type.assign(0);
    }
    if (arAttachedObj.ptr && isConst && !abMatchExactType) {
        FUN_1412d07d0(&pconstObj, arAttachedObj);
        pconstObjType = pconstObj.ptr->pType;
        arAttachedObj.assign(0);
    }
    return arAttachedObj.ptr == 0;
}
}   // namespace f4m_14274d110

// @f4 0x14274d910
namespace f4m_14274d910 {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& aRhs);
    const char* pData;
};

namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual int Seek(unsigned __int64, int) const = 0;
    virtual int Read(unsigned __int64, unsigned char*) const = 0;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 aSize, const unsigned char* apData) = 0;
    struct Buffer {
        char* start;
        char* end;
        char* cursor;
    };
    unsigned references;
    unsigned char streamFlags[4];
    Buffer* buffer;
    bool buffered;

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);

public:
    template <class T> __forceinline BSStorageDefs::ErrorCode WriteData(T aValue) {
        if (buffered && buffer) {
            BSStorageDefs::ErrorCode eerror = PrepareStreamBuffer(sizeof(T));
            if (eerror)
                return eerror;
            Buffer* pactive = buffer;
            *reinterpret_cast<T*>(pactive->cursor) = aValue;
            pactive->cursor += sizeof(T);
            return BSStorageDefs::kNone;
        }
        return Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
    }
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned auiContext) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

extern const void* DAT_14307fb00;

namespace BSScript {

class __declspec(novtable) ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

class StructTypeInfo {
public:
    virtual ~StructTypeInfo();
    volatile long refCount;
    BSFixedString name;
};

class StructTypeInfoPointer {
public:
    StructTypeInfo* ptr;
    // copy as BSTSmartPointer does it: start null, then reset
    __forceinline StructTypeInfoPointer(const StructTypeInfoPointer& arRhs) : ptr(0) { Reset(arRhs.ptr); }
    ~StructTypeInfoPointer() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
            delete ptr;
    }
    __forceinline void Reset(StructTypeInfo* apNew) {
        if (apNew)
            _InterlockedIncrement(&apNew->refCount);
        StructTypeInfo* pold = ptr;
        ptr = apNew;
        if (pold && _InterlockedDecrement(&pold->refCount) == 0)
            delete pold;
    }
};

class Struct {
public:
    char referenceAndLock[0x10];
    StructTypeInfoPointer type;
};

struct StructPointer {
    Struct* ptr;
};

namespace Internal {

class WritableStringTable {
public:
    bool WriteString(BSStorage& arOutput, const BSFixedString& aString) const;
};

// lambda vtable stand-in: the real vtable is named by a hashed lambda type
class __declspec(novtable) LambdaVtable : public ICachedErrorMessage {
public:
    __forceinline LambdaVtable() { *reinterpret_cast<const void**>(this) = &DAT_14307fb00; }
};

template <class T> class __declspec(novtable) CachedErrorMessageImpl : public LambdaVtable {
public:
    const T& fn;
    BSFixedString cache;
    explicit CachedErrorMessageImpl(const T& arFunctor) : fn(arFunctor) {}
};

class IVirtualMachine {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& arMessage, int aeSeverity);
    unsigned refCount;
};

class IStackCallbackSaveInterface {
public:
    virtual void v00();
};

class IVMSaveLoadInterface {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04();
    virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09();
    virtual void s10(); virtual void s11();
    virtual unsigned __int64 GetStructHandle(const Struct* apStruct);
    virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18();
    virtual WritableStringTable& GetWritableStringTable();
};

class VirtualMachine : public IVirtualMachine, public IStackCallbackSaveInterface, public IVMSaveLoadInterface {
public:
    template <class T> __forceinline void ReportError(const T& arFunctor) {
        CachedErrorMessageImpl<T> error(arFunctor);
        PostCachedErrorToLogger(error, 2);
    }
};

}  // namespace Internal
}  // namespace BSScript

// the error message lambda's captures
struct SaveStructErrorLambda {
    const unsigned __int64& uiscriptHandle;
};

// the lambda's captures, in order
struct SaveStructLambda {
    BSScript::Internal::VirtualMachine* pthis;
    bool& bsuccess;
    BSStorage& arStorage;
};

// src: PC_PDB_2019 0x14274d910
BSContainer::ForEachResult FUN_14274d910(SaveStructLambda* self, const BSScript::StructPointer& apStruct) {
    BSFixedString sstructTypeName;
    unsigned __int64 uiscriptHandle = 0;
    if (apStruct.ptr) {
        uiscriptHandle = self->pthis->GetStructHandle(apStruct.ptr);
        BSScript::StructTypeInfoPointer sptype(apStruct.ptr->type);
        if (sptype.ptr)
            sstructTypeName = sptype.ptr->name;
    }
    self->bsuccess = self->bsuccess && self->arStorage.WriteData(uiscriptHandle) == BSStorageDefs::kNone;
    self->bsuccess = self->bsuccess &&
                     self->pthis->GetWritableStringTable().WriteString(self->arStorage, sstructTypeName);
    if (!self->bsuccess) {
        MemoryContext context(18);
        SaveStructErrorLambda describe = {uiscriptHandle};
        self->pthis->ReportError(describe);
    }
    return self->bsuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace f4m_14274d910

// @f4 0x14274dd00
namespace f4m_14274dd00 {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* pData;
};

namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual int Seek(unsigned __int64, int) const = 0;
    virtual int Read(unsigned __int64, unsigned char*) const = 0;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 aSize, const unsigned char* apData) = 0;
    struct Buffer {
        char* start;
        char* end;
        char* cursor;
    };
    unsigned references;
    unsigned char streamFlags[4];
    Buffer* buffer;
    bool buffered;

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);

public:
    template <class T> BSStorageDefs::ErrorCode Write(T aValue);
    template <class T> __forceinline BSStorageDefs::ErrorCode WriteData(T aValue) {
        if (buffered && buffer) {
            BSStorageDefs::ErrorCode eerror = PrepareStreamBuffer(sizeof(T));
            if (eerror)
                return eerror;
            Buffer* pactive = buffer;
            *reinterpret_cast<T*>(pactive->cursor) = aValue;
            pactive->cursor += sizeof(T);
            return BSStorageDefs::kNone;
        }
        return Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
    }
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned auiContext) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

extern const void* DAT_14307fb78;

namespace BSScript {

class __declspec(novtable) ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

class IVirtualMachine;
class IVMSaveLoadInterface;

class Struct {
public:
    bool SaveStruct(BSStorage& arStorage, const IVMSaveLoadInterface& aSaveLoadInterface, const IVirtualMachine& aVM) const;
    static bool SaveEmptyStruct(BSStorage& arStorage, const IVMSaveLoadInterface& aSaveLoadInterface);
};

struct StructPointer {
    Struct* ptr;
};

class IVirtualMachine {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& arMessage, int aeSeverity);
    unsigned refCount;
};

class IStackCallbackSaveInterface {
public:
    virtual void v00();
};

class IVMSaveLoadInterface {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04();
    virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09();
    virtual void s10(); virtual void s11();
    virtual unsigned __int64 GetStructHandle(const Struct* apStruct);
};

namespace Internal {

// lambda vtable stand-in (Q14): the real vtable is named by a hashed lambda type
class __declspec(novtable) LambdaVtable : public ICachedErrorMessage {
public:
    __forceinline LambdaVtable() { *reinterpret_cast<const void**>(this) = &DAT_14307fb78; }
};

template <class T> class __declspec(novtable) CachedErrorMessageImpl : public LambdaVtable {
public:
    const T& fn;
    BSFixedString cache;
    explicit CachedErrorMessageImpl(const T& arFunctor) : fn(arFunctor) {}
};

template <> class CachedErrorMessageImpl<const char*> : public ICachedErrorMessage {
public:
    const char* message;
    BSFixedString cache;
    explicit CachedErrorMessageImpl(const char* apMessage) : message(apMessage) {}
};

class VirtualMachine : public IVirtualMachine, public IStackCallbackSaveInterface, public IVMSaveLoadInterface {
public:
    template <class T> __forceinline void ReportError(const T& arFunctor) {
        CachedErrorMessageImpl<T> error(arFunctor);
        PostCachedErrorToLogger(error, 2);
    }
    __forceinline void ReportMessage(const char* apMessage, int aeSeverity) {
        CachedErrorMessageImpl<const char*> error(apMessage);
        PostCachedErrorToLogger(error, aeSeverity);
    }
};

}  // namespace Internal
}  // namespace BSScript

template <> BSStorageDefs::ErrorCode BSStorage::Write<unsigned __int64>(unsigned __int64 aValue);

// the error message lambda's captures
struct SaveStructErrorLambda {
    const unsigned __int64& uiscriptHandle;
};

// the lambda's captures, in order
struct SaveStructLambda {
    BSScript::Internal::VirtualMachine* pthis;
    bool& bsuccess;
    BSStorage& arStorage;
};

// src: PC_PDB_2019 0x14274dd00
BSContainer::ForEachResult FUN_14274dd00(SaveStructLambda* self, const BSScript::StructPointer& apStruct) {
    if (apStruct.ptr) {
        unsigned __int64 uiscriptHandle = self->pthis->GetStructHandle(apStruct.ptr);
        self->bsuccess = self->bsuccess && self->arStorage.Write(uiscriptHandle) == BSStorageDefs::kNone;
        self->bsuccess = self->bsuccess &&
                         apStruct.ptr->SaveStruct(self->arStorage, *self->pthis, *self->pthis);
        if (!self->bsuccess) {
            MemoryContext context(18);
            SaveStructErrorLambda describe = {uiscriptHandle};
            self->pthis->ReportError(describe);
        }
    } else {
        self->bsuccess = self->bsuccess && self->arStorage.WriteData(0u) == BSStorageDefs::kNone;
        self->bsuccess = self->bsuccess &&
                         BSScript::Struct::SaveEmptyStruct(self->arStorage, *self->pthis);
        if (!self->bsuccess)
            self->pthis->ReportMessage("Failed to write Null struct to save game", 2);
        else
            self->pthis->ReportMessage("Null struct written to save game", 1);
    }
    return self->bsuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace f4m_14274dd00
