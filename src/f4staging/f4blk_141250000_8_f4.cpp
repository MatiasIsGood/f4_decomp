// src/f4staging/f4blk_141250000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <string.h>
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x1412585a0
#pragma push_macro("SF_INLINE")
namespace f4m_1412585a0 {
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
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    // src: PC_PDB_2019 (bound name; the game keeps it out of line)
    const Value& operator=(const Value& src);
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
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool IsString() const { return GetType() == VT_String; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsNumber() const { return GetType() == VT_Number; }
    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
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
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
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

class Movie;

// A call from a movie into game code.  src: PC_PDB_2019 (class name and layout)
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned int ArgCount;
        void* pUserData;
    };
};

}  // namespace GFx
}  // namespace Scaleform

// A menu.  src: PC_PDB_2019 (class name and layout)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
};

// The menu that shows a book or a note.  src: PC_PDB_2019 (class name)
class BookMenu : public IMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    void SetButtonVisibility(int aiPrev, int aiTake, int aiNext);
};

// Tells the movie which of its buttons to show.
// src: PC_PDB_2019 0x1412585a0
void BookMenu::SetButtonVisibility(int aiPrev, int aiTake, int aiNext)
{
    Scaleform::GFx::Value gfxParams[3] = { Scaleform::GFx::Value(aiPrev), Scaleform::GFx::Value(aiTake),
        Scaleform::GFx::Value(aiNext) };
    menuObj.Invoke("SetButtonVisibility", 0, gfxParams, 3);
}
}   // namespace f4m_1412585a0
#pragma pop_macro("SF_INLINE")

// @f4 0x141258680
namespace f4m_141258680 {
class DynamicMemoryManagementPol;
template <class T, int N, class Pol> class BSStringT {
public:
    T *pString;
};
class ExtraTextDisplayData;
class TESObjectBOOK;
class PipboyManager;
class UIMessageQueue;
class BSFixedString;
template <class T> struct NiPointer;
bool FUN_14000ac90(const unsigned *, NiPointer<TESObjectREFR> &);


template <class T> struct NiPointer {
    T *p;
    NiPointer() : p(0) {}
    NiPointer(T *o) : p(o) { if (p) p->IncRefCount(); }
    NiPointer(const unsigned *ahHandle) : p(0) { FUN_14000ac90(ahHandle, *this); }
    ~NiPointer() { if (p) p->DecRefCount(); }
    void Reset() {
        T *old = p;
        if (old) { p = 0; old->DecRefCount(); }
    }
    NiPointer &operator=(const NiPointer &o) {
        T *old = p;
        if (old != o.p) {
            if (o.p) o.p->IncRefCount();
            p = o.p;
            if (old) old->DecRefCount();
        }
        return *this;
    }
};

struct NiPoint4 { float x, y, z, w; };
struct NiMatrix3 {
    NiPoint4 row[3];
    NiMatrix3 &operator=(const NiMatrix3 &o) {
        for (int i = 0; i < 3; i++) {
            float w = o.row[i].w, z = o.row[i].z, y = o.row[i].y, x = o.row[i].x;
            row[i].x = x; row[i].y = y; row[i].z = z; row[i].w = w;
        }
        return *this;
    }
};

extern bool FUN_140044040(void *self, char const *apString, unsigned __int64 auiMaxLen);
extern ExtraTextDisplayData *FUN_1400892e0(ExtraDataList const *self);
extern unsigned *FUN_140411410(TESObjectREFR *self, unsigned *out);
extern bool FUN_140c1ffd0(PipboyManager const *self);
extern void FUN_140c1f810(PipboyManager *self, int aeReason);
extern BSFixedString const &FUN_14204a890();
extern void FUN_14204cb90(UIMessageQueue *self, BSFixedString const &arMenu, int aeType);
extern void FUN_140097c20(ExtraDataList const *self, unsigned short &ausOutUniqueID, unsigned int &auiOutBaseID);
extern unsigned *FUN_14008b620(ExtraDataList const *self, unsigned *out);
extern void FUN_140434d40(NiPointer<TESObjectREFR> const &ahRef, unsigned short ausUniqueID, unsigned int auiBaseID);
extern bool FUN_140336eb0(TESObjectBOOK *self, TESObjectREFR *apActionRef);

extern __declspec(thread) unsigned DAT_146a8c9c0;
extern char DAT_145adb1c8[];
extern char DAT_142c4bb83[];
extern ExtraTextDisplayData *DAT_145adb188;
extern const ExtraDataList *DAT_145adb190;
extern TESObjectBOOK *DAT_145adb198;
extern bool DAT_145adb1a0;
extern NiPointer<TESObjectREFR> DAT_145adb1d8;
extern NiPoint3 DAT_145adb1e0;
extern NiMatrix3 DAT_145adb1f0;
extern float DAT_143805574;
extern PipboyManager *DAT_1459d9dd0;
extern UIMessageQueue *DAT_1458d0ac8;
extern float DAT_142d42080;
extern float DAT_142d8579c;
extern float DAT_142c4b1c0;
extern TESObjectREFR *DAT_145aa4388;

struct MemoryContext {
    unsigned previous;
    MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x42; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class BookMenu {
public:
    static void OpenBookMenu(const BSStringT<char, -1, DynamicMemoryManagementPol> &astrBookText,
                             const ExtraDataList *apExtraDataList, TESObjectREFR *apBookREFR,
                             TESObjectBOOK *apBookObject, NiPoint3 aLocation,
                             const NiMatrix3 &aRotation, float afScale, bool abInWorld);
};

// src: PC_PDB_2019 0x141258680
void BookMenu::OpenBookMenu(const BSStringT<char, -1, DynamicMemoryManagementPol> &astrBookText,
                            const ExtraDataList *apExtraDataList, TESObjectREFR *apBookREFR,
                            TESObjectBOOK *apBookObject, NiPoint3 aLocation,
                            const NiMatrix3 &aRotation, float afScale, bool abInWorld) {
    MemoryContext context;
    FUN_140044040(DAT_145adb1c8, astrBookText.pString ? astrBookText.pString : DAT_142c4bb83, 0);
    DAT_145adb188 = apExtraDataList ? FUN_1400892e0(apExtraDataList) : 0;
    DAT_145adb190 = apExtraDataList;
    DAT_145adb198 = apBookObject;
    if (apBookREFR) {
        unsigned handle;
        NiPointer<TESObjectREFR> sp(FUN_140411410(apBookREFR, &handle));
        DAT_145adb1d8 = sp;
    } else {
        DAT_145adb1d8.Reset();
    }
    DAT_145adb1f0 = aRotation;
    DAT_145adb1a0 = !abInWorld;
    DAT_143805574 = afScale;
    if (FUN_140c1ffd0(DAT_1459d9dd0)) {
        DAT_145adb1e0 = aLocation;
        FUN_140c1f810(DAT_1459d9dd0, 1);
    } else {
        UIMessageQueue *queue = DAT_1458d0ac8;
        DAT_145adb1e0.x = DAT_142d42080;
        DAT_145adb1e0.y = DAT_142d8579c;
        DAT_145adb1e0.z = DAT_142c4b1c0;
        FUN_14204cb90(queue, FUN_14204a890(), 1);
    }
    unsigned short usUniqueID = 0;
    unsigned uiBaseID = 0;
    if (apExtraDataList) {
        FUN_140097c20(apExtraDataList, usUniqueID, uiBaseID);
        if (!apBookREFR) {
            unsigned handle;
            NiPointer<TESObjectREFR> sporiginalRef(FUN_14008b620(apExtraDataList, &handle));
            apBookREFR = sporiginalRef.p;
        }
    }
    if (apBookREFR || usUniqueID) {
        NiPointer<TESObjectREFR> ref(apBookREFR);
        FUN_140434d40(ref, usUniqueID, uiBaseID);
    }
    FUN_140336eb0(DAT_145adb198, DAT_145aa4388);
}
}   // namespace f4m_141258680

// @f4 0x141258a60
#pragma push_macro("SF_INLINE")
namespace f4m_141258a60 {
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
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    // src: PC_PDB_2019 (bound name; the game keeps it out of line)
    const Value& operator=(const Value& src);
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
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool IsString() const { return GetType() == VT_String; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsNumber() const { return GetType() == VT_Number; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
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
    SF_INLINE void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }
    SF_INLINE void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    SF_INLINE void SetString(const char* v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = v;
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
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

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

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
    // src: PC_PDB_2019 (bound names)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: PC_PDB_2019 (cbuffer, uiinitFence)
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// The empty string.  src: reasoned
extern const char DAT_142c4bb83[];

class DynamicMemoryManagementPol;

// The engine's string.  src: PC_PDB_2019 (class name and layout); member functions src: reasoned (the inlined code)
template <class C, int N, class Policy>
class BSStringT {
public:
    const C* c_str() const { return pString ? pString : DAT_142c4bb83; }
    __forceinline unsigned int GetLength() const { return sLen == 0xffff ? static_cast<unsigned int>(strlen(pString)) : sLen; }

    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// The text of a book with its tags (aliases, values) still in it.  src: PC_PDB_2019 (class name)
class ExtraTextDisplayData {
public:
    // src: PC_PDB_2019 (bound name)
    void ReplaceTagsInString(BSStringT<char, -1, DynamicMemoryManagementPol>& text) const;
};

// The text of the open book and its display data.  src: reasoned
extern ExtraTextDisplayData* DAT_145adb188;
extern BSStringT<char, -1, DynamicMemoryManagementPol> DAT_145adb1c8;

// The movie's function that shows the text ("SetBookText").  src: reasoned
extern const char DAT_142d85770[];

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
    void* uiMovie;                   // +40
};

// The menu that shows a book or a note.  src: PC_PDB_2019 (class name and layout)
class BookMenu : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    void SetBookText();
    void PrepareBookText(char* text, unsigned __int64 length);

public:
    uint8_t pad48[0xe3];
    bool bNote;                    // +12B
    bool bBookInitialized;               // +12C
};

// Fills in the tags of the book's text, copies it, splits it into pages and sends it to the movie.
// src: PC_PDB_2019 0x141258a60
void BookMenu::SetBookText()
{
    MemoryContextScope context(0x44);
    size_t length;
    char* text;
    if (DAT_145adb188) {
        DAT_145adb188->ReplaceTagsInString(DAT_145adb1c8);
        length = DAT_145adb1c8.GetLength();
        text = static_cast<char*>(MemoryManager::GetSingleton().Allocate(length + 1, 0, false));
        strcpy_s(text, length + 1, DAT_145adb1c8.c_str());
    } else {
        length = DAT_145adb1c8.GetLength();
        text = static_cast<char*>(MemoryManager::GetSingleton().Allocate(length + 1, 0, false));
        strcpy_s(text, length + 1, DAT_145adb1c8.c_str());
    }
    text[length] = 0;
    PrepareBookText(text, length);
    if (uiMovie) {
        Scaleform::GFx::Value params[2] = { Scaleform::GFx::Value(text), Scaleform::GFx::Value(bNote) };
        menuObj.Invoke(DAT_142d85770, 0, params, 2);
        bBookInitialized = true;
    }
    MemoryManager::GetSingleton().Deallocate(text, false);
}
}   // namespace f4m_141258a60
#pragma pop_macro("SF_INLINE")

// @f4 0x141258d00
#pragma push_macro("SF_INLINE")
namespace f4m_141258d00 {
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
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    // src: PC_PDB_2019 (bound name; the game keeps it out of line)
    const Value& operator=(const Value& src);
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
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool IsString() const { return GetType() == VT_String; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsNumber() const { return GetType() == VT_Number; }
    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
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
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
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

class Movie;

// A call from a movie into game code.  src: PC_PDB_2019 (class name and layout)
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned int ArgCount;
        void* pUserData;
    };
};

}  // namespace GFx
}  // namespace Scaleform

// One and two pages.  src: reasoned
extern const double DAT_142c5ac18;
extern const double DAT_142d20218;

// The game's helpers for menus.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void PlayMenuSound(const char* sound);
}

// What owns an animation graph.  src: PC_PDB_2019 (class name and virtual order)
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    // src: PC_PDB_2019 (vtable entry name)
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& event);
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    // src: modding community (CommonLibF4 name; the slot is reasoned)
    virtual bool GetGraphVariableImplBool(const BSFixedString& variable, bool& value) const;
};
// An owner of one animation graph.  src: PC_PDB_2019 (class name); layout src: reasoned
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
public:
    void* spAnimationGraphManager;
};

// The graph variable that is set while the page turns (strPageFlipping), and the events that turn it (strNext,
// strPrevious).  src: PC_PDB_2019 (names)
extern BSFixedString DAT_145adb240;
extern BSFixedString DAT_145adb230;
extern BSFixedString DAT_145adb238;

// A menu.  src: PC_PDB_2019 (class name and layout)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
    uint8_t pad40[0xa0];
};

// The menu that shows a book or a note.  src: PC_PDB_2019 (class name and layout)
class BookMenu : public IMenu, public SimpleAnimationGraphManagerHolder {
protected:
    // src: PC_PDB_2019 (bound name)
    void AnimatePageFlip(bool abNextPage);

    uint8_t padF0[0x3b];
    bool bNote;   // +12B
};

// Turns the page forward or back, when no page is turning: the movie turns it first, then the model.
// src: PC_PDB_2019 0x141258d00
void BookMenu::AnimatePageFlip(bool abNextPage)
{
    bool banimating = false;
    GetGraphVariableImplBool(DAT_145adb240, banimating);
    if (!banimating) {
        Scaleform::GFx::Value bshouldAnimate;
        Scaleform::GFx::Value pageTurn[1];
        double fpages = bNote ? DAT_142c5ac18 : DAT_142d20218;
        if (!abNextPage) {
            fpages = -fpages;
        }
        pageTurn[0].SetNumber(fpages);
        menuObj.Invoke("TurnPage", &bshouldAnimate, pageTurn, 1);
        if (bshouldAnimate.GetBool()) {
            NotifyAnimationGraphImpl(abNextPage ? DAT_145adb230 : DAT_145adb238);
            if (bNote) {
                UIUtils::PlayMenuSound("ITMNotePageTurn");
            }
        }
    }
}
}   // namespace f4m_141258d00
#pragma pop_macro("SF_INLINE")

// @f4 0x141258e90
namespace f4m_141258e90 {
namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);
    unsigned int QLength() const;

    BSStringPool::Entry* pData;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void UnknownVirtual08();   // name is a guess

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement(&uiRefCount);
        if (lCount == 0)
            UnknownVirtual08();
        return lCount;
    }

    long uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

class NiObject : public NiRefObject
{
};

class NiTexture : public NiObject
{
public:
    BSFixedString m_kName;
};

namespace BSResource
{
    enum ErrorCode : int;   // values unknown; 0 is success
}

namespace BSTextureDB
{
    BSResource::ErrorCode Demand(const char* apFilename, NiPointer<NiTexture>& aspTexture, bool, bool, unsigned int, bool, bool, bool);
}

class BSScaleformExternalTexture
{
public:
    bool LoadPNG(const BSFixedString& arPath);
    bool SetTexture(NiTexture* apTexture);

    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add();
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

namespace Scaleform
{
    template <class T> class Ptr { T* pTarget; };   // field name is a guess

    namespace GFx
    {
        class Movie;

        class Value
        {
            uint64_t uiUnknown00;   // meaning unknown
            uint64_t uiUnknown08;   // meaning unknown
            uint64_t uiUnknown10;   // meaning unknown
            uint64_t uiUnknown18;   // meaning unknown
        };
    }
}

class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();

    uint32_t uiUnknown08;   // meaning unknown
};

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

    bool uiUnknown08;   // meaning unknown
};

namespace UserEvents { enum INPUT_CONTEXT_ID : int; }

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
protected:
    Scaleform::GFx::Value MenuObj;
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;
    BSFixedString CustomRendererName;
    BSFixedString MenuName;
    unsigned int uiMenuFlags;
    unsigned int AdvanceWithoutRenderCount;   // BSTAtomicValue<unsigned int> in the original
    bool bPassesTopMenuTest;
    bool bMenuCanBeVisible;
    bool bHasQuadsForCumstomRenderer;
    bool bHasDoneFirstAdvanceMovie;
    unsigned char ucDepthPriority;
    UserEvents::INPUT_CONTEXT_ID eInputContext;
};

class GameMenuBase : public IMenu
{
protected:
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
};

class BSAnimationGraphManager;
class SimpleAnimationGraphManagerLoadingTask;

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
protected:
    BSAnimationGraphManager* spAnimationGraphManager;           // a BSTSmartPointer in the original
    SimpleAnimationGraphManagerLoadingTask* spLoadingTask;      // a NiPointer in the original
};

class BSAnimationGraphEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class NiNode;
class BSGeometry;

class BookMenu : public GameMenuBase, public SimpleAnimationGraphManagerHolder, public BSTEventSink<BSAnimationGraphEvent>
{
protected:
    void GetIMGTagFilename(char* astrBookText, unsigned int auiStrLength, unsigned int auiTagOffset, char* astrFilename);
    void PrepareBookText(char* astrBookText, unsigned __int64 auiStrLength);

    BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator> BookTextures;
    NiNode* spBookModel;               // a NiPointer in the original
    BSGeometry* spTextSpecifierGeom;   // a NiPointer in the original
    unsigned short uiStartAnimating;
    bool bCloseMenu;
    bool bNote;
    bool bBookInitialized;
    unsigned int uiOffsetX;
    unsigned int uiOffsetY;
};

// src: PC_PDB_2019 0x141258e90
void BookMenu::PrepareBookText(char* astrBookText, unsigned __int64 auiStrLength)
{
    bool bInTag = false;
    for (unsigned int i = 0; i < auiStrLength; ++i)
    {
        if (astrBookText[i] == '<')
        {
            if (!bInTag)
                bInTag = true;

            char tagName[4] = { 0 };
            strncpy_s(tagName, 4, astrBookText + i + 1, 3);
            if (strcmp(tagName, "img") == 0)
            {
                char strTexturePath[260] = { 0 };
                NiPointer<NiTexture> sptexture;
                GetIMGTagFilename(astrBookText, (unsigned int)auiStrLength, i, strTexturePath);
                if (strTexturePath[0])
                {
                    unsigned int uiIndex = BookTextures.Add();
                    BSFixedString pathFixedString(strTexturePath);
                    if (pathFixedString.QLength() > 3 && _stricmp("PNG", &strTexturePath[pathFixedString.QLength() - 3]) == 0)
                    {
                        BookTextures[uiIndex].LoadPNG(pathFixedString);
                    }
                    else if (BSTextureDB::Demand(strTexturePath, sptexture, true, false, 0, false, false, true) == 0 && sptexture)
                    {
                        sptexture->m_kName = pathFixedString;
                        BookTextures[uiIndex].SetTexture(NiPointer<NiTexture>(sptexture));
                    }
                }
            }
        }

        if (bInTag)
        {
            if (astrBookText[i] == '>')
                bInTag = false;
            else if (astrBookText[i] == '"')
                astrBookText[i] = '\'';
        }

        if (astrBookText[i] == '\r')
            astrBookText[i] = ' ';
    }
}
}   // namespace f4m_141258e90
