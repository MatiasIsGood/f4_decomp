// src/f4staging/f4blk_140b40000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "Setting.h"
#include <functional>

// @f4 0x140b4b730
namespace f4m_140b4b730 {
// The registry lock.  src: reasoned name
extern "C" BSSpinLock DAT_145a67880;

// One registered object; the identifier sits after its header.  src: reasoned name
struct RegisteredObject {
    char pad00[0x14];
    uint32_t id;      // +0x14
};

extern "C" void FUN_141b10930(BSSpinLock* lock);
extern "C" void FUN_141b10bf0(BSSpinLock* lock);
extern "C" void* FUN_140b54520(void* key);

// Stores the identifier on the object registered under the given key.
void FUN_140b4b730(uint32_t id, void* key)
{
    FUN_141b10930(&DAT_145a67880);
    RegisteredObject* object = (RegisteredObject*)FUN_140b54520(key);
    if (object != NULL)
        object->id = id;
    FUN_141b10bf0(&DAT_145a67880);
}
}   // namespace f4m_140b4b730

// @f4 0x140b4b780
namespace f4m_140b4b780 {
struct Entry
{
    uint8_t unknown000[8];
    void* value;
    uint8_t unknown010[4];
    uint32_t index;
};

extern uint32_t DAT_145a67860;
extern Entry** DAT_145a67850;
extern unsigned char DAT_145a67880[];

void FUN_141b10930(void* object);
void FUN_141b10bf0(void* object);

void FUN_140b4b780(uint32_t index, void* value)
{
    FUN_141b10930(&DAT_145a67880);
    uint32_t count = DAT_145a67860;
    uint32_t found = -1;
    uint32_t i = 0;
    if (count != 0)
    {
        Entry** entries = DAT_145a67850;
        Entry** it = entries;
        do
        {
            if (found != -1)
                break;
            Entry* entry = *it;
            if (entry->value == value)
                found = i;
            ++i;
            ++it;
        } while (i < count);
        if (found != -1)
        {
            Entry* result = entries[found];
            result->index = index;
        }
    }
    FUN_141b10bf0(&DAT_145a67880);
}
}   // namespace f4m_140b4b780

// @f4 0x140b4b800
namespace f4m_140b4b800 {
void FUN_141b10930(char*);
char* FUN_140b54520(char*);
void FUN_141b10bf0(char*);
extern char DAT_145a67880[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b4b800(uint32_t arg0, char* arg1, uint32_t arg2)
{
    FUN_141b10930(DAT_145a67880);
    char* result2 = FUN_140b54520(arg1);
    if (result2 != 0) {
        *reinterpret_cast<uint32_t*>((result2 + 0x14)) = arg0;
        *reinterpret_cast<uint32_t*>((result2 + 0x20)) = arg2;
    }
    FUN_141b10bf0(DAT_145a67880);
}
}   // namespace f4m_140b4b800

// @f4 0x140b4b860
namespace f4m_140b4b860 {
char* FUN_140b54520(char*);
void FUN_14256f4a0(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b4b860(uint32_t arg0, char* arg1, char* arg2)
{
    char* result1 = FUN_140b54520(arg1);
    if (result1 != 0) {
        *reinterpret_cast<uint32_t*>((result1 + 0x14)) = arg0;
        FUN_14256f4a0((result1 + 0x30), arg2);
    }
}
}   // namespace f4m_140b4b860

// @f4 0x140b4b8a0
namespace f4m_140b4b8a0 {
void FUN_141b10930(char*);
char* FUN_140b54520(char*);
void FUN_140b581b0(char*, char*);
void FUN_141b10bf0(char*);
extern char DAT_145a67880[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b4b8a0(uint32_t arg0, char* arg1, char* arg2)
{
    FUN_141b10930(DAT_145a67880);
    char* result2 = FUN_140b54520(arg1);
    if (result2 != 0) {
        FUN_140b581b0(arg2, (result2 + 0x20));
        *reinterpret_cast<uint32_t*>((result2 + 0x14)) = arg0;
    }
    FUN_141b10bf0(DAT_145a67880);
}
}   // namespace f4m_140b4b8a0

// @f4 0x140b4bc30
namespace f4m_140b4bc30 {
// The Creation Club keeps its pending asynchronous requests in a locked array; each request carries
// the id the platform answers with and the result code it reports back.  src: reasoned name
struct AsyncModRequest {
    void* vtable;
    uint64_t requestID;   // +0x08
    uint32_t pad10;
    int32_t result;       // +0x14
};

struct AsyncModRequestArray {
    AsyncModRequest** data;
    uint32_t capacity;
    uint32_t capacityPad;
    uint32_t size;
};

struct CreationList {
    void* data;
    uint32_t capacity;
    uint32_t capacityPad;
    uint32_t size;
};

struct ReadWriteLock {
    uint32_t threadID;
    volatile int32_t lockValue;
};

extern AsyncModRequestArray DAT_145a67850;
extern CreationList DAT_145a676a0;
extern ReadWriteLock DAT_145a67880;

void FUN_141b10930(ReadWriteLock* lock);   // BSReadWriteLock::LockRead
void FUN_141b10bf0(ReadWriteLock* lock);   // BSReadWriteLock::UnlockRead
void FUN_140b58330(const CreationList* from, CreationList* to);

// Called back when a creation-list request finishes: copies the received creations and stores the
// result code on the matching pending request.  src: reasoned name
void OnCreationListReceived(int32_t result, uint64_t requestID, const CreationList* creations)
{
    FUN_141b10930(&DAT_145a67880);
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < DAT_145a67850.size && index == 0xFFFFFFFF; ++i) {
        if (DAT_145a67850.data[i]->requestID == requestID)
            index = i;
    }
    if (index != 0xFFFFFFFF) {
        if (creations->size != 0)
            FUN_140b58330(creations, &DAT_145a676a0);
        DAT_145a67850.data[index]->result = result;
    }
    FUN_141b10bf0(&DAT_145a67880);
}
}   // namespace f4m_140b4bc30

// @f4 0x140b4bce0
namespace f4m_140b4bce0 {
struct Entry_140b4bce0 {
    char pad0[8];
    void* key;
    char pad10[4];
    uint32_t value;
    char pad18[8];
    char a[0x10];
    char b[0x10];
};

extern char DAT_145a67880;
extern Entry_140b4bce0** DAT_145a67850;
extern uint32_t DAT_145a67860;

void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
void FUN_140044040(void* dst, void* src, int flag);

void FUN_140b4bce0(uint32_t value, void* key, void* srcA, void* srcB) {
    FUN_141b10930(&DAT_145a67880);
    uint32_t n = DAT_145a67860;
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < n && found == 0xffffffff; ++i) {
        if (DAT_145a67850[i]->key == key)
            found = i;
    }
    if (found != 0xffffffff) {
        Entry_140b4bce0* e = DAT_145a67850[found];
        e->value = value;
        FUN_140044040(e->a, srcA, 0);
        FUN_140044040(e->b, srcB, 0);
    }
    FUN_141b10bf0(&DAT_145a67880);
}
}   // namespace f4m_140b4bce0

// @f4 0x140b4beb0
#pragma push_macro("SF_INLINE")
namespace f4m_140b4beb0 {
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
        virtual ~ObjectInterface();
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

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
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

// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateObject  // src: PC_PDB_2019 0x1420ff480 (the shared symbol map does not bind its
    // decorated name)
    void FUN_1420ff480(Value* value, const char* className, const Value* args, unsigned int argCount);
};

}  // namespace GFx
}  // namespace Scaleform





namespace BSPlatform {
    namespace BizInt {
        // What a tracking event reports.  src: PC_PDB_2019 (enum name); values src: reasoned
        enum ClientTrackingEventType {
            kEventCreationClubOpened = 1,
        };
    }
    // The Bethesda.net service.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound name)
        void SubmitBizIntClientTrackingEvent(BizInt::ClientTrackingEventType type);
    };
}
// The Bethesda.net service object.  src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform* pinstanceS)
extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;

// How often the menu polls Steam.  src: PC_PDB_2019 (setting name)
extern SettingT<INISettingCollection> fSteamPollDuration;

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // The menu's movie values and state.  src: reasoned
    extern Scaleform::GFx::Value DAT_145a67600;
    extern Scaleform::GFx::Value DAT_145a67620;
    extern Scaleform::GFx::Value DAT_145a67660;
    extern Scaleform::GFx::Value DAT_145a67680;
    extern float DAT_145a675cc;
    extern int DAT_145a675d0;
    extern unsigned int DAT_145a675d4;

    // src: PC_PDB_2019 (bound names)
    void ShowSpinnerText(const char* text);
    void InitCreationClubMenu(Scaleform::GFx::Value& arManagerObj, Scaleform::GFx::Value& arLoginObj, Scaleform::GFx::Value& arPluginArray);
}

// Keeps the menu's movie values, makes its data object and shows the start-up spinner.  src: PC_PDB_2019 0x140b4beb0
void CreationClub::InitCreationClubMenu(Scaleform::GFx::Value& arManagerObj, Scaleform::GFx::Value& arLoginObj, Scaleform::GFx::Value& arPluginArray)
{
    DAT_145a679f0->SubmitBizIntClientTrackingEvent(BSPlatform::BizInt::kEventCreationClubOpened);
    DAT_145a67600 = arManagerObj;
    DAT_145a67620 = arLoginObj;
    DAT_145a67680 = arPluginArray;
    DAT_145a675cc = fSteamPollDuration.uValue.f;
    DAT_145a67600.pObjectInterface->pMovieRoot->FUN_1420ff480(&DAT_145a67660, 0, 0, 0);
    DAT_145a675d0 = 0;
    ShowSpinnerText("$Initializing...");
    DAT_145a675d4 |= 1;
}
}   // namespace f4m_140b4beb0
#pragma pop_macro("SF_INLINE")
