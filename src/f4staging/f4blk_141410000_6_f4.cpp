// src/f4staging/f4blk_141410000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <intrin.h>

// @f4 0x141416560
namespace f4m_141416560 {
namespace BSStorageDefs
{
	enum ErrorCode
	{
		kSuccess = 0,
		kNoSpace = 1,
	};

	struct StreamBuffer
	{
		unsigned __int64 uiCapacity;
		char* pBuffer;
		char* pCurrent;

		unsigned __int64 Remaining() const { return pBuffer - pCurrent + uiCapacity; }
		unsigned __int64 Size() const { return pCurrent - pBuffer; }
		bool Empty() const { return pCurrent == pBuffer; }
		template <class S> BSStorageDefs::ErrorCode Flush(S& arStorage) { return arStorage.Write(Size(), pBuffer); }
	};
}

class BSIntrusiveRefCounted
{
public:
	volatile long uiRefCount;
};

class BSStorage : public BSIntrusiveRefCounted
{
public:
	virtual ~BSStorage();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const char* apBytes);

	__forceinline BSStorageDefs::ErrorCode FlushStreamBuffer()
	{
		BSStorageDefs::ErrorCode error = BSStorageDefs::kSuccess;
		if (upStreamBuffer->pCurrent - upStreamBuffer->pBuffer)
		{
			UseStreamBuffer = false;
			error = Write(upStreamBuffer->Size(), upStreamBuffer->pBuffer);
			UseStreamBuffer = true;
			upStreamBuffer->pCurrent = upStreamBuffer->pBuffer;
		}
		return error;
	}

	__forceinline BSStorageDefs::ErrorCode PrepareStreamBufferInline(unsigned __int64 auiNumBytes)
	{
		BSStorageDefs::ErrorCode error = BSStorageDefs::kSuccess;
		if (upStreamBuffer->Remaining() < auiNumBytes)
		{
			error = FlushStreamBuffer();
			if (error == BSStorageDefs::kSuccess && upStreamBuffer->Remaining() < auiNumBytes)
				error = BSStorageDefs::kNoSpace;
		}
		return error;
	}

	template <class T>
	__forceinline BSStorageDefs::ErrorCode WriteInlined(T aValue)
	{
		BSStorageDefs::ErrorCode error;
		if (UseStreamBuffer && upStreamBuffer)
		{
			error = PrepareStreamBufferInline(sizeof(T));
			if (error == BSStorageDefs::kSuccess)
			{
				BSStorageDefs::StreamBuffer* buffer = upStreamBuffer;
				memcpy(buffer->pCurrent, &aValue, sizeof(T));
				buffer->pCurrent += sizeof(T);
			}
		}
		else
			error = Write(sizeof(T), reinterpret_cast<const char*>(&aValue));
		return error;
	}

	template <class T>
	__forceinline BSStorageDefs::ErrorCode WriteValue(T aValue)
	{
		BSStorageDefs::ErrorCode error;
		if (UseStreamBuffer && upStreamBuffer)
		{
			error = PrepareStreamBuffer(sizeof(T));
			if (error == BSStorageDefs::kSuccess)
			{
				BSStorageDefs::StreamBuffer* buffer = upStreamBuffer;
				memcpy(buffer->pCurrent, &aValue, sizeof(T));
				buffer->pCurrent += sizeof(T);
			}
		}
		else
			error = Write(sizeof(T), reinterpret_cast<const char*>(&aValue));
		return error;
	}

protected:
	BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiNumBytes);

public:
	BSStorageDefs::StreamBuffer* upStreamBuffer;
	bool UseStreamBuffer;
};


template <class T>
class BSTArrayIterator
{
public:
	BSTArrayIterator(T* apItem) { pItem[0] = apItem; }
	T& operator*() const { return *pItem[0]; }
	BSTArrayIterator& operator++() { ++pItem[0]; return *this; }
	bool operator!=(const BSTArrayIterator& arOther) const { return pItem[0] != arOther.pItem[0]; }

	T* pItem[1];
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	typedef BSTArrayIterator<T> iterator;
	iterator begin() { return iterator(!size ? 0 : static_cast<T*>(data)); }
	iterator end() { return iterator(!size ? 0 : static_cast<T*>(data) + size); }

};

namespace GameScript
{
	struct FadeItem
	{
		uint32_t uiFormID;
		bool bFadeIn;
	};

	bool WriteFormIDToSave(BSStorage& arkStorage, uint32_t auiFormID);
	bool SaveTESObjectREFRBindingData(BSStorage& arkStorage);
}

extern BSSpinLock DAT_145adedd8;
extern BSTArray<GameScript::FadeItem> DAT_145adede0;

// src: PC_PDB_2019 0x141416560
bool GameScript::SaveTESObjectREFRBindingData(BSStorage& arkStorage)
{
	BSAutoLock<BSSpinLock> locker(DAT_145adedd8);
	uint32_t uiCount = 0;
	for (FadeItem& item : DAT_145adede0)
	{
		if (item.uiFormID)
			++uiCount;
	}
	bool bResult = arkStorage.WriteInlined(uiCount) == BSStorageDefs::kSuccess;
	for (FadeItem& item : DAT_145adede0)
	{
		if (!bResult)
			break;
		if (item.uiFormID)
			bResult = WriteFormIDToSave(arkStorage, item.uiFormID) && arkStorage.WriteValue(item.bFadeIn) == BSStorageDefs::kSuccess;
	}
	return bResult;
}
}   // namespace f4m_141416560

// @f4 0x141416790
namespace f4m_141416790 {
// A save-game stream.  src: f4decomp_symbols.json (GameScript::ReadFormIDFromSave takes a const BSStorage&)
class BSStorage {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    // Reads auiSize bytes into apBuffer; 0 on success.
    virtual int32_t Read(uint32_t auiSize, void* apBuffer) const;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141416790Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One saved binding: the reference's form id and its fade status.
struct Unknown141416790Binding {
    uint32_t uiFormID;
    uint32_t uiFadeStatus;
};

// A BSTArray of saved bindings on the heap allocator.
class Unknown141416790Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

extern BSSpinLock DAT_145adedd8;
extern Unknown141416790Array DAT_145adede0;

namespace GameScript {

// src: f4decomp_symbols.json
bool ReadFormIDFromSave(const BSStorage& aStorage, uint32_t& auiFormID);

template <class T>
inline bool LoadValue(const BSStorage& akStorage, T& aValue)
{
    T value;
    if (akStorage.Read(sizeof(T), &value) == 0) {
        aValue = value;
        return true;
    }
    return false;
}

bool LoadTESObjectREFRBindingData(const BSStorage& akStorage);

// Reads the saved reference bindings and queues them.  src: PC_PDB_2019 0x141416790
bool LoadTESObjectREFRBindingData(const BSStorage& akStorage)
{
    uint32_t uiCount = 0;
    uint32_t uiReadCount;
    int32_t iError = akStorage.Read(sizeof(uiReadCount), &uiReadCount);
    if (iError == 0) {
        uiCount = uiReadCount;
    }
    bool bResult = iError == 0;
    Unknown141416790Binding kBinding;
    kBinding.uiFormID = 0;
    kBinding.uiFadeStatus = 0;
    bool kfadeStatus = false;
    BSAutoLock<BSSpinLock> kLock(DAT_145adedd8);
    for (uint32_t i = 0; i < uiCount && bResult; ++i) {
        bResult = ReadFormIDFromSave(akStorage, kBinding.uiFormID) && LoadValue(akStorage, kfadeStatus);
        kBinding.uiFadeStatus = kfadeStatus;
        Unknown141416790Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &DAT_145adede0;
        uint32_t index = DAT_145adede0.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), DAT_145adede0.capacity, sizeof(Unknown141416790Binding));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown141416790Binding* pSlot = static_cast<Unknown141416790Binding*>(DAT_145adede0.data) + index;
            if (pSlot) {
                *pSlot = kBinding;
            }
        }
    }
    return bResult;
}

}  // namespace GameScript
}   // namespace f4m_141416790

// @f4 0x141416f20
namespace f4m_141416f20 {
struct _141416f20_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141416f20_TypePtr {
    _141416f20_TypeInfo* ptr;
    _141416f20_TypePtr() : ptr(0) {}
    ~_141416f20_TypePtr() {
        _141416f20_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141416f20_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141416f20_Variable {
    _141416f20_VarType type;
    uint64_t value;
};

struct _141416f20_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141416f20_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141416f20_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _141416f20_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141416f20_VarType* FUN_1426fcb40(_141416f20_VarType* out, _141416f20_TypePtr* ptr, bool arr);
uint8_t* FUN_1426fcc40(_141416f20_VarType* vt);
const char* FUN_141b41fe0(void* p);
void FUN_141418cd0(void** objPtr, void* obj, _141416f20_Policy* pol, _141416f20_VM* vm);
_141416f20_VarType* FUN_1426fcb80(_141416f20_VarType* out, uint8_t* info, bool arr);
void FUN_1426f0960(_141416f20_Variable* v);
void FUN_1426ef120(_141416f20_Variable* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141416f20() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141416f20_ObjPtr {
    void* ptr;
    _141416f20_ObjPtr() : ptr(0) {}
    ~_141416f20_ObjPtr() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_141416f20(), p, false);
        }
    }
};

static inline void InitType_141416f20(_141416f20_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141416f20(_141416f20_Variable* v, const _141416f20_VarType& t) {
    _141416f20_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    FUN_1426f0960(&old);
}

// Binds a script object of VM type 0x0 and stores it in the output variable.
// src: reasoned name
_141416f20_Variable* BindScriptObject_141416f20(_141416f20_Variable* out, void* obj, _141416f20_VM* vm) {
    InitType_141416f20(&out->type);
    out->value = 0;
    if (obj) {
        _141416f20_VarType vt;
        {
            _141416f20_TypePtr tp;
            _141416f20_VarType tmp;
            _141416f20_VarType def;
            _141416f20_VarType* p;
            if (vm->ResolveType(0x0, &tp.ptr)) {
                p = FUN_1426fcb40(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = FUN_1426fcc40(&vt);
        _141416f20_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x0, obj);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_141418cd0(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141416f20_VarType tmp2;
            ResetVar_141416f20(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141416f20
