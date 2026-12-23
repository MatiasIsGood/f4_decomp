// src/f4staging/f4blk_140b60000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <functional>

// @f4 0x140b67a20
namespace f4m_140b67a20 {
class BSString;

// Fixed-size text buffer that formats into itself.
struct PathString_140b67a20 {
	char buffer[0x104];
	char* data;
	uint16_t size;
	uint16_t capacity;

	PathString_140b67a20() : data(0), size(0), capacity(0) {}

	void FUN_140046b70(const char* format, ...) throw();

	const char* c_str() const { return data ? data : ""; }
};

struct DataSystem_140b67a20 {
	uint8_t unk000[0x44c];
	char dataPath[0x104]; // 44c
};

DataSystem_140b67a20* FUN_14292ca40() throw();
void FUN_141b56bd0(const char* path);
void FUN_14006e490(BSString* string, const char* format, ...);

extern const char* DAT_14377fe48;
extern BSString DAT_145a67b40;

void FUN_140b67a20()
{
	const char* prefix = DAT_14377fe48;
	PathString_140b67a20 path;
	path.FUN_140046b70("%s%s", FUN_14292ca40()->dataPath, prefix);
	FUN_141b56bd0(path.c_str());
	path.FUN_140046b70("%sdata", FUN_14292ca40()->dataPath);
	FUN_141b56bd0(path.c_str());
	prefix = DAT_14377fe48;
	FUN_14006e490(&DAT_145a67b40, "%s%s/", FUN_14292ca40()->dataPath, prefix);
}
}   // namespace f4m_140b67a20

// @f4 0x140b67af0
#pragma push_macro("SF_INLINE")
namespace f4m_140b67af0 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform




// The engine's reader-writer lock.  src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound names)
    void LockForRead();
    void UnlockRead();
    uint32_t threadID;
    volatile int lockValue;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

class DynamicMemoryManagementPol;
// The engine's string.  src: PC_PDB_2019 (class name)
template <class C, int N, class Policy>
class BSStringT {
public:
    BSStringT& operator=(const C* string)
    {
        Set(string, 0);
        return *this;
    }
    // src: PC_PDB_2019 (bound name)
    bool Set(const C* string, size_t length);
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};
}

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {};

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        BSPlatform::BNetResult result;
        const char* contentId;
    };

    // A request whose answer is two strings.  src: reasoned (the strings at +0x20 and +0x30)
    struct StringStringRequest : AsyncModRequest {
        BSString first;    // +20
        BSString second;   // +30
    };

    // The pending requests and their lock.  src: reasoned
    extern BSTArray<AsyncModRequest*> DAT_145a67bd0;
    extern BSReadWriteLock DAT_145a67c00;

    // src: PC_PDB_2019 (bound name)
    void StringStringBnetCallbackFn(BSPlatform::BNetResult aeResult, uint64_t aRequestID, const char* apString1, const char* apString2);
}

// Stores Bethesda.net's answer of two strings in the pending request it belongs to.  src: PC_PDB_2019 0x140b67af0
void ModManager::StringStringBnetCallbackFn(BSPlatform::BNetResult aeResult, uint64_t aRequestID, const char* apString1, const char* apString2)
{
    DAT_145a67c00.LockForRead();
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < DAT_145a67bd0.size; ++i) {
        if (index != (uint32_t)-1) {
            break;
        }
        if (DAT_145a67bd0[i]->handle == aRequestID) {
            index = i;
        }
    }
    if (index != (uint32_t)-1) {
        StringStringRequest* request = static_cast<StringStringRequest*>(DAT_145a67bd0[index]);
        request->result = aeResult;
        request->first = apString1;
        request->second = apString2;
    }
    DAT_145a67c00.UnlockRead();
}
}   // namespace f4m_140b67af0
#pragma pop_macro("SF_INLINE")

// @f4 0x140b67bc0
namespace f4m_140b67bc0 {
namespace Scaleform { namespace GFx {
struct Value {
    struct ObjectInterface {
        bool FUN_1420a8060(void* object, const char* member, Value* out, bool displayObject) throw();
        void FUN_1420b9c80(Value* value, void* object) throw();
        bool FUN_1420c2970(void* array, const Value* value) throw();
    };

    ObjectInterface* interface;
    uint32_t type;
    union {
        void* object;
        int32_t integer;
    } data;
    uint64_t valueStorage;
    Value() throw() : interface(0), type(0) {}
    ~Value() throw() {
        bool owned = (type >> 6) & 1;
        if (owned)
            interface->FUN_1420b9c80(this, data.object);
    }
};
}}
using Scaleform::GFx::Value;

struct Entry_140b67bc0 {
    char unknown00[0x48];
    const char* name;
    char unknown50[0x158 - 0x50];
};

void FUN_140b67cc0(Entry_140b67bc0* entry) throw();
bool FUN_14256d1b0(Entry_140b67bc0* entry) throw();

extern Value::ObjectInterface* DAT_145a67ac0;
extern uint32_t DAT_145a67ac8;
extern void* DAT_145a67ad0;
extern const char DAT_142c4bb83[];

struct EntryList_140b67bc0 {
    Entry_140b67bc0* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
    Entry_140b67bc0* begin() { return size == 0 ? 0 : data; }
};

void FUN_140b67bc0(EntryList_140b67bc0* list, Value* array)
{
    for (Entry_140b67bc0* it = list->begin(); it != (list->size == 0 ? 0 : list->data + list->size); ++it) {
        FUN_140b67cc0(it);
        Value member;
        if (FUN_14256d1b0(it)) {
            const char* name = it->name;
            if (!name)
                name = "";
            if (DAT_145a67ac0->FUN_1420a8060(DAT_145a67ad0, name, &member, (DAT_145a67ac8 & 0x8f) == 10))
                array->interface->FUN_1420c2970(array->data.object, &member);
        }
    }
}
}   // namespace f4m_140b67bc0
