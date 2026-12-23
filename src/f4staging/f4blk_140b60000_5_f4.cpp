// src/f4staging/f4blk_140b60000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include <functional>
#include "BSTArray.h"

// @f4 0x140b65210
namespace f4m_140b65210 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int32_t* a_state);

// Heap string: buffer, length, capacity.
struct BSStringT
{
    char* data;         // 00
    uint16_t size;      // 08
    uint16_t capacity;  // 0A

    void FUN_140044040(const char* a_text, uint32_t a_length);
};

// Scaleform GFx::Value as laid out in the game: object interface, type, payload, aux data.
namespace Scaleform { namespace GFx {
class Value
{
public:
    class ObjectInterface;

    enum
    {
        kManagedBit = 0x40,
        kTypeMask = 0x8F,
        kDisplayObject = 10
    };

    Value() : objectInterface(0), type(0) {}
    ~Value();
    bool IsManaged() const { return (type & kManagedBit) != 0; }
    bool IsDisplayObject() const { return (type & kTypeMask) == kDisplayObject; }

    ObjectInterface* objectInterface;  // 00
    uint32_t type;                     // 08
    union ValueUnion { void* data; double number; } value;  // 10
    uint64_t dataAux;                  // 18
};

class MovieRoot;
}}
void FUN_1412c1230(Scaleform::GFx::MovieRoot* a_movie, Scaleform::GFx::Value* a_value, const char* a_text);
namespace Scaleform { namespace GFx {

class Value::ObjectInterface
{
public:
    void* unk00;          // 00
    MovieRoot* movieRoot;  // 08

    bool FUN_1420d05e0(void* a_data, const char* a_name, const Value& a_value, bool a_isDisplayObject);
    void FUN_1420b9c80(Value* a_value, void* a_data);
};

class MovieRoot
{
public:
    void FUN_1412c1230(Value* a_value, const char* a_text);
};

inline Value::~Value()
{
    if (IsManaged()) {
        objectInterface->FUN_1420b9c80(this, value.data);
    }
}
} }

extern BSStringT DAT_145a67b70;
extern Scaleform::GFx::Value DAT_145a67a60;
void FUN_140b6bac0(void* a_arg);
extern char DAT_142c4bb83[];

void FUN_140b65210(const char* a_email)
{
    BSStringT text;
    text.data = 0;
    text.size = 0;
    text.capacity = 0;
    text.FUN_140044040(a_email, 0);

    char* old = DAT_145a67b70.data;
    DAT_145a67b70.data = text.data;
    DAT_145a67b70.size = text.size;
    DAT_145a67b70.capacity = text.capacity;
    if (old) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(old, false);
    }

    Scaleform::GFx::Value value;
    FUN_1412c1230(DAT_145a67a60.objectInterface->movieRoot, &value, DAT_145a67b70.data ? DAT_145a67b70.data : DAT_142c4bb83);
    DAT_145a67a60.objectInterface->FUN_1420d05e0(DAT_145a67a60.value.data, "DefaultEmail", value, DAT_145a67a60.IsDisplayObject());
    FUN_140b6bac0(0);
}
}   // namespace f4m_140b65210

// @f4 0x140b65330
namespace f4m_140b65330 {
// FUN_140b65330: calls ShowSpinner on the interface object held in DAT_145a67a60 with the given text, when that value
// is neither undefined nor null. Scaleform::GFx::Value after CommonLibF4 (GFx_Player.h: layout, types, the inline
// constructor, destructor and Invoke); the object interface's out-of-line Invoke and ObjectRelease are placeholders;
// private stand-ins until include/ has them.

namespace Scaleform
{
    namespace GFx
    {
        // src: CommonLibF4 GFx_Player.h
        class Value
        {
        public:
            enum ValueType
            {
                kUndefined,
                kNull,
                kBoolean,
                kInt,
                kUInt,
                kNumber,
                kString,
                kStringW,
                kObject,
                kArray,
                kDisplayObject,
                kClosure,

                kManagedBit = 1 << 6,
                kConvertBit = 1 << 7,
                kTypeMask = kConvertBit | 0x0F
            };

            class ObjectInterface
            {
            public:
                bool FUN_1420b1d20(void* data, Value* result, const char* name, const Value* args, size_t numArgs, bool isDisplayObject);   // Invoke
                void FUN_1420b9c80(Value* value, void* object);   // ObjectRelease
            };

            Value(const char* text) : _objectInterface(0), _type(kString) { _value.string = text; }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                _type = kUndefined;
            }

            int GetType() const { return _type & kTypeMask; }
            bool IsUndefined() const { return GetType() == kUndefined; }
            bool IsNull() const { return GetType() == kNull; }
            bool IsDisplayObject() const { return GetType() == kDisplayObject; }
            bool IsManagedValue() const { return (_type & kManagedBit) != 0; }
            void ReleaseManagedValue() { _objectInterface->FUN_1420b9c80(this, _value.data); }

            bool Invoke(const char* name, Value* result, const Value* args, size_t numArgs)
            {
                return _objectInterface->FUN_1420b1d20(_value.data, result, name, args, numArgs, IsDisplayObject());
            }

            union ValueUnion
            {
                const char* string;
                void* data;
            };

            ObjectInterface* _objectInterface;
            int _type;
            ValueUnion _value;
        };
    }
}

extern Scaleform::GFx::Value DAT_145a67a60;   // the interface object

void FUN_140b65330(const char* text)
{
    if (!DAT_145a67a60.IsUndefined() && !DAT_145a67a60.IsNull())
    {
        Scaleform::GFx::Value argument(text);
        DAT_145a67a60.Invoke("ShowSpinner", 0, &argument, 1);
    }
}
}   // namespace f4m_140b65330

// @f4 0x140b653c0
#pragma push_macro("SF_INLINE")
namespace f4m_140b653c0 {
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




namespace BSPlatform {
    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound name)
        bool GetDefaultNewsOptIn() const;
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;
// An empty message.  src: reasoned (points at an empty string)
extern const char* DAT_14377fe90;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // The menu's movie root.  src: reasoned
    extern Scaleform::GFx::Value DAT_145a67a60;

    // src: PC_PDB_2019 (bound name)
    void DoStandardLogin(bool gotoQuickAccount);
}

// Tells the movie whether news is wanted by default, then shows the quick account page or the login screen.
// src: PC_PDB_2019 0x140b653c0
void ModManager::DoStandardLogin(bool gotoQuickAccount)
{
    DAT_145a67a60.SetMember("GetNewsByDefault", Scaleform::GFx::Value(DAT_145a679f0->GetDefaultNewsOptIn()));
    if (gotoQuickAccount) {
        DAT_145a67a60.Invoke("ShowNewAccountPage", 0, 0, 0);
    } else {
        Scaleform::GFx::Value message(DAT_14377fe90);
        DAT_145a67a60.Invoke("ShowLoginScreen", 0, &message, 1);
    }
}
}   // namespace f4m_140b653c0
#pragma pop_macro("SF_INLINE")

// @f4 0x140b65510
namespace f4m_140b65510 {
class DynamicMemoryManagementPol
{
};

template <class T, int N, class P>
class BSStringT : public P
{
public:
	BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
	BSStringT(const T* apString) : pString(0), sLen(0), sMaxLen(0) { Set(apString, 0); }
	~BSStringT()
	{
		if (pString)
			MemoryManager::Instance().Deallocate(pString, false);
	}
	BSStringT& operator=(BSStringT&& arOther)
	{
		T* pTmp = pString;
		pString = arOther.pString;
		arOther.pString = pTmp;
		unsigned short sTmp = sLen;
		sLen = arOther.sLen;
		arOther.sLen = sTmp;
		sTmp = sMaxLen;
		sMaxLen = arOther.sMaxLen;
		arOther.sMaxLen = sTmp;
		return *this;
	}
	// __declspec(noalias): Set receives the temporary string's address; the game never reloads the
	// temporary after the move into the static, so the address must not escape (noalias-on-address-taker).
	__declspec(noalias) bool Set(const T* apString, unsigned __int64 auiLength);   // 0x140044040

	T* pString;
	unsigned short sLen;
	unsigned short sMaxLen;
};

namespace BSPlatform
{
	enum BNetResult
	{
		BNET_RESULT_LOGIN_FAILED = 0x142
	};

	class BSBethesdaPlatform
	{
	public:
		BNetResult Logout();                                                                                          // 0x142572dd0
		unsigned __int64 LoginAsync(const char* astrUsername, const char* astrPassword,
			std::function<void(BNetResult, unsigned __int64)> afCallback);                                            // 0x1425729c0
	};
}

extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;   // BSBethesdaPlatform pInstanceS

namespace ModManager
{
	enum ASYNC_REQUEST_TYPE
	{
		ART_DEV_LOGIN = 1,
		ART_LOGIN = 4
	};

	struct AsyncModRequest;

	void StandardBnetCallbackFn(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestID);
	void ShowSpinnerText(const char* astrText);                                                                  // 0x140b65330
	AsyncModRequest* AddAsyncRequest(ASYNC_REQUEST_TYPE aeType, unsigned __int64 auiRequestID, const char* astrName);   // 0x140b6e9c0
	void ReturnToLoginAfterFailure(BSPlatform::BNetResult aeResult, ASYNC_REQUEST_TYPE aeType);                   // 0x140b65760
	bool ProcessAuthResult();                                                                                    // 0x140b6f2a0

	bool AttemptLogin(const char* astrUsername, const char* astrPassword, bool aIsDevLogin);
}

extern BSStringT<char, -1, DynamicMemoryManagementPol> DAT_145a67b50;   // username
extern BSStringT<char, -1, DynamicMemoryManagementPol> DAT_145a67b60;   // password
extern int DAT_145a67a1c;

// src: PC_PDB_2019 0x140b65510
bool ModManager::AttemptLogin(const char* astrUsername, const char* astrPassword, bool aIsDevLogin)
{
	bool bResult = false;
	if (astrUsername && *astrUsername && astrPassword && *astrPassword)
	{
		DAT_145a679f0->Logout();
		unsigned __int64 uiRequestID = DAT_145a679f0->LoginAsync(astrUsername, astrPassword, StandardBnetCallbackFn);
		DAT_145a67b50 = astrUsername;
		DAT_145a67b60 = astrPassword;
		if (uiRequestID != (unsigned __int64)-1)
		{
			ShowSpinnerText("$Logging you in...");
			AddAsyncRequest(aIsDevLogin ? ART_DEV_LOGIN : ART_LOGIN, uiRequestID, 0);
			bResult = true;
		}
		else if (DAT_145a67a1c)
		{
			ProcessAuthResult();
		}
		else
		{
			ReturnToLoginAfterFailure(BSPlatform::BNET_RESULT_LOGIN_FAILED, aIsDevLogin ? ART_DEV_LOGIN : ART_LOGIN);
		}
	}
	return bResult;
}
}   // namespace f4m_140b65510

// @f4 0x140b65760
#pragma push_macro("SF_INLINE")
namespace f4m_140b65760 {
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
    void LockForWrite();
    void UnlockWrite();
    uint32_t threadID;
    volatile int lockValue;
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* item) : current(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++()
    {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    T* current;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin()
    {
        T* item = static_cast<T*>(data);
        if (!size) {
            item = 0;
        }
        return iterator(item);
    }
    iterator end()
    {
        T* item;
        if (!size) {
            item = 0;
        } else {
            item = static_cast<T*>(data) + size;
        }
        return iterator(item);
    }
    void clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultNone = 0,
    };
    namespace Logger {
        // Which part of the game logs an error.  src: PC_PDB_2019 (enum name); values src: reasoned
        enum ClientModule {
            kModuleModManager = 1,
            kModuleCreationClub = 2,
        };
    }
    // The Bethesda.net service.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound names)
        void CancelRequest(uint64_t aID);
        BNetResult Logout();
        static void LogClientErrorToBNet(Logger::ClientModule module, __int64 code, __int64 result, const char* format, ...);
        // BSPlatform::BSBethesdaPlatform::GetBNetResultString  // src: PC_PDB_2019 0x142576d70 (the shared symbol map
        // does not bind its decorated name)
        static const char* FUN_142576d70(BNetResult result);
    };
}
// The Bethesda.net service object.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE : unsigned int {
        kRequestNone = 0,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name and layout)
    struct AsyncModRequest {
        virtual ~AsyncModRequest();
        uint64_t _ID;
    };

    // The menu's movie values, state and request lists.  src: reasoned
    extern Scaleform::GFx::Value DAT_145a67a40;
    extern Scaleform::GFx::Value DAT_145a67a60;
    extern int DAT_145a67a30;
    extern bool DAT_145a67a18;
    extern BSTArray<AsyncModRequest*> DAT_145a67bd0;
    extern BSTArray<AsyncModRequest*> DAT_145a67be8;

    // src: PC_PDB_2019 (bound name)
    void ReturnToLoginAfterFailure(BSPlatform::BNetResult aResult, ASYNC_REQUEST_TYPE aType);
}

// Logs the failed request, sends the menu back to its login screen with the error text, drops every request and
// logs out.  src: PC_PDB_2019 0x140b65760
void ModManager::ReturnToLoginAfterFailure(BSPlatform::BNetResult aResult, ASYNC_REQUEST_TYPE aType)
{
    const char* errorText = BSPlatform::BSBethesdaPlatform::FUN_142576d70(aResult);
    BSPlatform::BSBethesdaPlatform::LogClientErrorToBNet(BSPlatform::Logger::kModuleModManager, aType, aResult,
        "ModsMenu.AsyncRequestHandler: Did not handle: %s [ART: %u]", errorText, aType);
    DAT_145a67a40.Invoke("BackToLogin", 0, 0, 0);
    Scaleform::GFx::Value text(errorText);
    DAT_145a67a60.Invoke("ShowLoginScreen_AfterFailure", 0, &text, 1);
    DAT_145a67a30 = 0;
    DAT_145a67a18 = false;
    for (BSTArray<AsyncModRequest*>::iterator it = DAT_145a67bd0.begin(), end = DAT_145a67bd0.end(); it != end; ++it) {
        DAT_145a679f0->CancelRequest((*it)->_ID);
    }
    for (BSTArray<AsyncModRequest*>::iterator it = DAT_145a67bd0.begin(), end = DAT_145a67bd0.end(); it != end; ++it) {
        delete *it;
    }
    DAT_145a67bd0.clear();
    for (BSTArray<AsyncModRequest*>::iterator it = DAT_145a67be8.begin(), end = DAT_145a67be8.end(); it != end; ++it) {
        delete *it;
    }
    DAT_145a67be8.clear();
    DAT_145a679f0->Logout();
}
}   // namespace f4m_140b65760
#pragma pop_macro("SF_INLINE")

// @f4 0x140b65b70
namespace f4m_140b65b70 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* buffer, uint32_t* initFence);

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980;
    }
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* block, bool aligned);
};

class DynamicMemoryManagementPol
{
public:
    static void Deallocate(void* block) { MemoryManager::Instance().Deallocate(block, false); }
};

// A heap string with a 16-bit length and capacity.
template <class T, int N = -1, class Policy = DynamicMemoryManagementPol>
class BSStringT : public Policy
{
public:
    ~BSStringT()
    {
        if (pString) {
            Policy::Deallocate(pString);
            pString = 0;
        }
    }
    const T* c_str() const { return pString ? pString : ""; }

    T* pString;
    uint16_t length;
    uint16_t capacity;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray()
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
    }
    ~BSTArray()
    {
        T* items = static_cast<T*>(data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
    T* begin()
    {
        T* items = static_cast<T*>(data);
        return size == 0 ? 0 : items;
    }
    T* end()
    {
        T* items = static_cast<T*>(data);
        return size == 0 ? 0 : items + size;
    }
};

namespace Scaleform
{
namespace GFx
{
class Movie;
class Value;

class ObjectInterface
{
public:
    virtual ~ObjectInterface();

    Movie* pMovieRoot;
};

bool FUN_1420a8060(ObjectInterface* self, void* data, const char* name, Value* value, bool isDisplayObject);
void FUN_1420b9c80(ObjectInterface* self, Value* value, void* data);
bool FUN_1420c2970(ObjectInterface* self, void* data, const Value& value);
bool FUN_1420d05e0(ObjectInterface* self, void* data, const char* name, const Value& value, bool isDisplayObject);
void FUN_1420ff050(Movie* movie, Value* value);
void FUN_1420ff480(Movie* movie, Value* value, const char* className, const Value* args, uint32_t argCount);

class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0f
    };

    union ValueUnion
    {
        double NValue;
        bool BValue;
        uint32_t UValue;
        const char* pString;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool value) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = value; }
    Value(uint32_t value) : pObjectInterface(0), Type(VT_UInt) { mValue.UValue = value; }
    Value(const char* value) : pObjectInterface(0), Type(VT_String) { mValue.pString = value; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    Movie* GetMovie() const { return pObjectInterface->pMovieRoot; }
    void ReleaseManagedValue()
    {
        FUN_1420b9c80(pObjectInterface, this, mValue.pData);
        pObjectInterface = 0;
    }
    bool GetMember(const char* name, Value* value) const
    {
        return FUN_1420a8060(pObjectInterface, mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return FUN_1420d05e0(pObjectInterface, mValue.pData, name, value, IsDisplayObject());
    }
    bool PushBack(const Value& value) { return FUN_1420c2970(pObjectInterface, mValue.pData, value); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}
}

namespace UIUtils
{
void FUN_1412c1230(Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* value, const char* text);
}
using UIUtils::FUN_1412c1230;

namespace BSPlatform
{
enum BNetResult
{
    kBNetResult_OK = 0
};

class BSBethesdaPlatform;
}

typedef BSTArray<BSStringT<char>, BSTArrayHeapAllocator> StringArray;
typedef std::function<void(BSPlatform::BNetResult, unsigned __int64, const StringArray&)> StringListCallback;

BSPlatform::BNetResult FUN_142574e70(BSPlatform::BSBethesdaPlatform* platform, StringArray& categories, bool cached);
unsigned __int64 FUN_142574ff0(BSPlatform::BSBethesdaPlatform* platform, StringListCallback callback);
extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;

void FUN_140b65330(const char* text);
void FUN_140b6c2c0(uint32_t category);
void FUN_140b6c6c0();
void FUN_140b6f080(BSPlatform::BNetResult result, unsigned __int64 requestId, const StringArray& blacklist);

// The mod menu's state flags, its ready state, its root object and the array of category entries.
extern uint32_t DAT_145a67a2c;
extern uint32_t DAT_145a67a30;
extern Scaleform::GFx::Value DAT_145a67a40;
extern Scaleform::GFx::Value DAT_145a67aa0;

namespace ModManager
{
// A request to the platform that is still waiting for its answer.
struct AsyncModRequest
{
    AsyncModRequest(unsigned __int64 requestId, uint32_t type, uint32_t category)
        : requestId(requestId), type(type), category(category), userData(0)
    {
    }
    virtual ~AsyncModRequest();

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }

    unsigned __int64 requestId;
    uint32_t type;
    uint32_t category;
    void* userData;
};

void FUN_140b6e8c0(AsyncModRequest* request);
void PopulateModData();
}

// src: PC_PDB_2019 0x140b65b70
void ModManager::PopulateModData()
{
    using Scaleform::GFx::Value;

    DAT_145a67a2c &= ~2;
    Value newObject;
    Value newArray;
    Value newString;
    Value minimalMode;
    DAT_145a67a40.GetMember("dataArray", &DAT_145a67aa0);
    DAT_145a67a40.GetMember("minimalMode", &minimalMode);
    if (minimalMode.GetBool())
        FUN_140b65330("$Loading mods...");
    else
        FUN_140b65330("$LoadingModsIntro");

    for (uint32_t i = 0; i < 19; ++i) {
        FUN_1420ff480(DAT_145a67a40.GetMovie(), &newObject, 0, 0, 0);
        newObject.SetMember("loaded", Value(false));
        switch (i) {
        case 1:
            newObject.SetMember("loaded", Value(true));
            break;
        case 2:
            newObject.SetMember("text", Value("$Need Updates"));
            break;
        case 3:
            newObject.SetMember("text", Value("$My Library"));
            newObject.SetMember("modLimitExist", Value(false));
            break;
        case 4:
            newObject.SetMember("text", Value("$My Favorites"));
            break;
        case 5:
            newObject.SetMember("text", Value("$My Creations"));
            break;
        case 0:
            newObject.SetMember("text", Value("$Featured"));
            break;
        case 6:
            newObject.SetMember("text", Value("$MostPopularToday"));
            newObject.SetMember("subFilterIndex", Value(6u));
            newObject.SetMember("prevSubFilter", Value(9u));
            break;
        case 7:
            newObject.SetMember("text", Value("$MostPopularThisWeek"));
            newObject.SetMember("subFilterIndex", Value(7u));
            break;
        case 8:
            newObject.SetMember("text", Value("$MostPopularThisMonth"));
            newObject.SetMember("subFilterIndex", Value(8u));
            break;
        case 9:
            newObject.SetMember("text", Value("$MostPopularAllTime"));
            newObject.SetMember("subFilterIndex", Value(9u));
            newObject.SetMember("nextSubFilter", Value(6u));
            break;
        case 10:
            newObject.SetMember("text", Value("$HighestRatedToday"));
            newObject.SetMember("subFilterIndex", Value(10u));
            newObject.SetMember("prevSubFilter", Value(13u));
            break;
        case 11:
            newObject.SetMember("text", Value("$HighestRatedThisWeek"));
            newObject.SetMember("subFilterIndex", Value(11u));
            break;
        case 12:
            newObject.SetMember("text", Value("$HighestRatedThisMonth"));
            newObject.SetMember("subFilterIndex", Value(12u));
            break;
        case 13:
            newObject.SetMember("text", Value("$HighestRatedAllTime"));
            newObject.SetMember("subFilterIndex", Value(13u));
            newObject.SetMember("nextSubFilter", Value(10u));
            break;
        case 14:
            newObject.SetMember("text", Value("$MostFavoritedToday"));
            newObject.SetMember("subFilterIndex", Value(14u));
            newObject.SetMember("prevSubFilter", Value(17u));
            break;
        case 15:
            newObject.SetMember("text", Value("$MostFavoritedThisWeek"));
            newObject.SetMember("subFilterIndex", Value(15u));
            break;
        case 16:
            newObject.SetMember("text", Value("$MostFavoritedThisMonth"));
            newObject.SetMember("subFilterIndex", Value(16u));
            break;
        case 17:
            newObject.SetMember("text", Value("$MostFavoritedAllTime"));
            newObject.SetMember("subFilterIndex", Value(17u));
            newObject.SetMember("nextSubFilter", Value(14u));
            break;
        case 18:
            newObject.SetMember("text", Value("$Latest"));
            break;
        }
        switch (i) {
        case 9:
        case 13:
        case 17:
            newObject.SetMember("filterString", Value("$TimeFilterAll"));
            newObject.SetMember("isSelectedFilter", Value(false));
            break;
        case 8:
        case 12:
        case 16:
            newObject.SetMember("filterString", Value("$TimeFilterMonth"));
            newObject.SetMember("isSelectedFilter", Value(false));
            break;
        case 7:
        case 11:
        case 15:
            newObject.SetMember("filterString", Value("$TimeFilterWeek"));
            newObject.SetMember("isSelectedFilter", Value(false));
            break;
        case 6:
        case 10:
        case 14:
            newObject.SetMember("filterString", Value("$TimeFilterToday"));
            newObject.SetMember("isSelectedFilter", Value(true));
            break;
        }
        FUN_1420ff050(DAT_145a67a40.GetMovie(), &newArray);
        newObject.SetMember("entries", newArray);
        DAT_145a67aa0.PushBack(newObject);
    }

    StringArray modCategories;
    if (FUN_142574e70(DAT_145a679f0, modCategories, true) == BSPlatform::kBNetResult_OK) {
        for (BSStringT<char>& category : modCategories) {
            FUN_1420ff480(DAT_145a67a40.GetMovie(), &newObject, 0, 0, 0);
            FUN_1412c1230(*DAT_145a67a40.GetMovie(), &newString, category.c_str());
            newObject.SetMember("text", newString);
            FUN_1420ff050(DAT_145a67a40.GetMovie(), &newArray);
            newObject.SetMember("entries", newArray);
            newObject.SetMember("loaded", Value(false));
            DAT_145a67aa0.PushBack(newObject);
        }
    }

    unsigned __int64 requestId = FUN_142574ff0(DAT_145a679f0, StringListCallback(&FUN_140b6f080));
    if (requestId != static_cast<unsigned __int64>(-1))
        FUN_140b6e8c0(new AsyncModRequest(requestId, 0x17, 0x145));
    FUN_140b6c6c0();
    for (uint32_t i = 0; !minimalMode.GetBool() && i < 19; ++i)
        FUN_140b6c2c0(i);
    DAT_145a67a30 = 1;
}
}   // namespace f4m_140b65b70
