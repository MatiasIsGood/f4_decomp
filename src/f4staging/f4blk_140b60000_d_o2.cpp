// src/f4staging/f4blk_140b60000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <functional>

// @f4 0x140b6d900
namespace f4m_140b6d900 {
struct MovieValue_140b6d900 {
    void* objectInterface; 
    uint32_t type;         
    union {
        bool boolean;
        const char* string;
    } data;                
};

struct MenuState_140b6d900 {
    void* movie;           
    uint32_t flags;        
    uint32_t unk0c;
    void* root;            
};

struct TextureEntry_140b6d900 {
    uint8_t unk00[0x18];
    uint32_t unk18;        
    uint32_t unk1c;
    uint32_t id;           
};

extern int DAT_145a67a34;

void FUN_1420a8060(void* movie, void* root, const char* name, MovieValue_140b6d900* value, bool isDisplayObject);
void FUN_1420b9c80(void* objectInterface, MovieValue_140b6d900* value, const char* data);
TextureEntry_140b6d900* FUN_140b6da70(const char* name);

void FUN_140b6d900(MenuState_140b6d900* menu)
{
    MovieValue_140b6d900 value;
    value.objectInterface = 0;
    value.type = 0;
    FUN_1420a8060(menu->movie, menu->root, "imageTextureName", &value, (menu->flags & 0x8F) == 0xA);

    if ((value.type & 0x8F) == 6)
    {
        const char* name;
        if ((uint8_t)(value.type >> 6) & 1)
            name = *(const char**)value.data.string;
        else
            name = value.data.string;

        TextureEntry_140b6d900* entry = FUN_140b6da70(name);
        if (entry != 0)
        {
            entry->unk18 = 0;
            entry->id = DAT_145a67a34;
            ++DAT_145a67a34;
        }
    }

    if ((uint8_t)(value.type >> 6) & 1)
        FUN_1420b9c80(value.objectInterface, &value, value.data.string);
}
}   // namespace f4m_140b6d900

// @f4 0x140b6d9b0
namespace f4m_140b6d9b0 {
struct Slot_140b6d9b0
{
    char pad00[0x18];
    int state;              // 0x18
    int pad1c;
    uint32_t priority;      // 0x20
    uint32_t pad24;
};

extern Slot_140b6d9b0* DAT_145a67a00;

Slot_140b6d9b0* FUN_140b79950(Slot_140b6d9b0* previous, Slot_140b6d9b0* candidate);
void FUN_140b79820(Slot_140b6d9b0* slot);

Slot_140b6d9b0* FUN_140b6d9b0()
{
    Slot_140b6d9b0* slots = DAT_145a67a00;
    Slot_140b6d9b0* found = 0;
    uint32_t best = 0;
    for (uint32_t i = 0; i < 0x7d; ++i)
    {
        found = FUN_140b79950(found, &slots[i]);
        if (found && found->state == 3)
            break;
        if (slots[best].state == 2 && slots[best].priority > slots[i].priority)
            best = i;
    }
    if (!found)
        found = &slots[best];
    if (found)
        FUN_140b79820(found);
    return found;
}
}   // namespace f4m_140b6d9b0

// @f4 0x140b6da70
namespace f4m_140b6da70 {
struct Entry {
    uint8_t data[0x28];
};

extern Entry* DAT_145a67a00;
const char* FUN_142114620(Entry* entry);
extern "C" __declspec(dllimport) int __stdcall _stricmp(const char* str1, const char* str2);

static inline bool IsEmpty(const char* s)
{
    return !s || !*s;
}

Entry* FUN_140b6da70(const char* str)
{
    Entry* result = nullptr;
    for (uint32_t i = 0; !result && i < 0x7d; ++i) {
        Entry* entry = &DAT_145a67a00[i];
        if ((!IsEmpty(FUN_142114620(entry)) && _stricmp(FUN_142114620(entry), str) == 0) ||
            (IsEmpty(FUN_142114620(entry)) && (!str || !*str)))
        {
            result = &DAT_145a67a00[i];
        }
    }
    return result;
}
}   // namespace f4m_140b6da70

// @f4 0x140b6db30
namespace f4m_140b6db30 {
class BSReadWriteLock { public: void LockForWrite(); void UnlockWrite(); };
struct ImageReceiver;
struct ImageDownloadRequest { char unk00[0x3c]; int state; };
extern BSTArrayHeapAllocator DAT_145a67bb8;
extern unsigned int DAT_145a67bc8;
extern BSReadWriteLock DAT_145a67bb0;
void LoadDownloadedPngTexture(ImageDownloadRequest*, ImageReceiver*);
namespace ModManager
{
class DownloadedTextureData { public: char unk00[0x18]; int unk18; int unk1c; };
DownloadedTextureData* GetFreeDownloadedTexture();
// src: PC_PDB_2019 0x140b6db30
void FUN_140b6db30()
{
    DAT_145a67bb0.LockForWrite();
    ImageDownloadRequest** data = (ImageDownloadRequest**)DAT_145a67bb8.data;
    ImageDownloadRequest** it = data;
    unsigned int n = DAT_145a67bc8;
    if (n == 0)
        it = 0;
    ImageDownloadRequest** end = 0;
    if (n)
        end = data + n;
    for (; it != end; ++it)
    {
        ImageDownloadRequest* req = *it;
        DownloadedTextureData* tex = GetFreeDownloadedTexture();
        if (tex)
        {
            LoadDownloadedPngTexture(req, (ImageReceiver*)tex);
            ++tex->unk1c;
            tex->unk18 = 1;
            req->state = 2;
        }
        else
            req->state = 3;
    }
    if (DAT_145a67bb8.data)
    {
        DAT_145a67bb8.Deallocate();
        DAT_145a67bc8 = 0;
    }
    DAT_145a67bb0.UnlockWrite();
}
}
}   // namespace f4m_140b6db30

// @f4 0x140b6dc10
namespace f4m_140b6dc10 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct CellSlot {
    uint8_t unk00[0x28];
};

void FUN_140b79820(CellSlot* slot);
void FUN_142114350(CellSlot* slot);

extern CellSlot* DAT_145a67a00;
extern int32_t DAT_145a67a20;
struct GridFlags {
    bool IsLoaded() const { return ((bits >> 4) & 1) != 0; }

    uint32_t bits;
};

extern GridFlags DAT_145a67a2c;
extern uint32_t DAT_145a67a34;

// Releases one reference to the cell grid; the last one destroys it.
void FUN_140b6dc10() {
    if (!DAT_145a67a2c.IsLoaded()) {
        return;
    }
    if (DAT_145a67a20 == 0) {
    DAT_145a67a34 = 0;
    for (int32_t i = 0; i < 125; ++i) {
        FUN_140b79820(&DAT_145a67a00[i]);
    }
    CellSlot* slots = DAT_145a67a00;
    if (slots) {
        int64_t* cookie = reinterpret_cast<int64_t*>(slots) - 1;
        int32_t count = static_cast<int32_t>(*cookie);
        CellSlot* slot = slots + count;
        while (--count >= 0) {
            --slot;
            FUN_142114350(slot);
        }
        GetMemoryManager().Deallocate(cookie, false);
    }
    DAT_145a67a2c.bits &= ~0x10u;
    DAT_145a67a00 = 0;
    } else {
        --DAT_145a67a20;
    }
}
}   // namespace f4m_140b6dc10

// @f4 0x140b6dd10
#pragma push_macro("SF_INLINE")
namespace f4m_140b6dd10 {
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




// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // The menu's movie root, its queued actions, and three states of the menu.  src: reasoned
    extern Scaleform::GFx::Value DAT_145a67a40;
    extern uint32_t DAT_145a67a2c;
    extern bool DAT_145a67a14;
    extern bool DAT_145a67a18;
    extern bool DAT_145aa425d;

    // src: PC_PDB_2019 (bound names)
    void ShowSpinnerText(const char* text);
    void CloseModManager();
    bool AttemptToCloseManager(Scaleform::GFx::Value& arMenuObj);
}

// Closes the menu, unless it is still waiting for data: then the close is queued for later.
// src: PC_PDB_2019 0x140b6dd10
bool ModManager::AttemptToCloseManager(Scaleform::GFx::Value& arMenuObj)
{
    if ((DAT_145aa425d || !DAT_145a67a14) && !DAT_145a67a18) {
        DAT_145a67a40.Invoke("BackToLogin", 0, 0, 0);
        arMenuObj.Invoke("onCancelPress", 0, 0, 0);
        CloseModManager();
        return true;
    }
    ShowSpinnerText("$Waiting for data...");
    DAT_145a67a2c |= 4;
    return false;
}
}   // namespace f4m_140b6dd10
#pragma pop_macro("SF_INLINE")
