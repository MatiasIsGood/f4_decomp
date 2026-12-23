// src/f4staging/f4blk_141270000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include "TESForm.h"
#include <cstdint>
#include <new>

// @f4 0x141277120
namespace f4m_141277120 {
// HelpMessageManager::FinishLoadGame  src: PDB 1.10.155
struct HelpMessageManager {
    char pad[0x30];                      // base classes and the active array header
    uint32_t activeMessageCount;         // ActiveArray.iSize  // src: PDB 1.10.155
    char pad2[0xc];
    BSSpinLock helpMessageArrayLock;     // src: PDB 1.10.155

    void FinishLoadGame(void* aUnused);  // src: PDB 1.10.155
};

// BSSpinLock::Lock  src: PDB 1.10.155
void FUN_1400244d0(BSSpinLock* apLock, unsigned int aLockCount);
// BSInputEventQueue::RestartTimeCount  src: PDB 1.10.155
void FUN_141b2d3a0(unsigned __int64 aQueue, HelpMessageManager* aManager);
extern unsigned __int64 DAT_145a5fa60;

// After a load: locks the help message array, restarts the display timer
// when an active message survives the load, then releases the lock.
void HelpMessageManager::FinishLoadGame(void* aUnused)
{
    BSSpinLock* pHelpMessageArrayLock = &helpMessageArrayLock;
    FUN_1400244d0(pHelpMessageArrayLock, 0);

    if (activeMessageCount != 0)
        FUN_141b2d3a0(DAT_145a5fa60, this);

    if (pHelpMessageArrayLock != nullptr)
    {
        unsigned int uiLockCount = pHelpMessageArrayLock->lockCount;
        unsigned int uiNewCount = uiLockCount - 1;
        if (uiNewCount == 0)
        {
            pHelpMessageArrayLock->owningThread = uiNewCount;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&pHelpMessageArrayLock->lockCount, uiNewCount, uiLockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&pHelpMessageArrayLock->lockCount);
        }
    }
}
}   // namespace f4m_141277120

// @f4 0x141277320
namespace f4m_141277320 {
struct HelpMessageData
{
    char pad00[0x2c];
    uint32_t field2c;
    char pad30[8];
    bool field38;
    char pad39[7];
};

class HelpMessageManager
{
public:
    void EndCurrentShowing();

    char pad00[0x20];
    BSTArrayHeapAllocator activeAllocator;      // 0x20
    BSTArrayBase activeArray;                   // 0x30 (size)
    uint32_t pad34;
    uint32_t uiCurrentMessageIndex;             // 0x38
    int iCurrentMessageGroup;                   // 0x3c
    BSSpinLock HelpMessageArrayLock;            // 0x40
    bool QueueRefreshDescriptions;              // 0x48

    HelpMessageData* At(uint32_t i) { return &static_cast<HelpMessageData*>(activeAllocator.data)[i]; }
};

// src: PC_PDB_2019 0x141277320
void HelpMessageManager::EndCurrentShowing()
{
    BSAutoLock<BSSpinLock> guard(HelpMessageArrayLock);
    if (uiCurrentMessageIndex < activeArray.size)
    {
        if (At(uiCurrentMessageIndex)->field2c == 0)
            At(uiCurrentMessageIndex)->field38 = false;
        uiCurrentMessageIndex = 0xffffffff;
    }
}
}   // namespace f4m_141277320

// @f4 0x141277470
namespace f4m_141277470 {
struct UnkObject_141277470 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

// Marks the flag at 0x38 and reports success.
int FUN_141277470(UnkObject_141277470* obj)
{
    obj->unk38 = 1;
    return 0;
}
}   // namespace f4m_141277470

// @f4 0x141277480
namespace f4m_141277480 {
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);

    void* pData;
};

class BGSMessage {
public:
    unsigned int GetConvertedDescription(BSFixedString& arText) const;
};

extern const float DAT_142c48d68;   // FLT_MAX

class HelpMessageManager {
public:
    class Data {
    public:
        Data(const BGSMessage* apMsg, const BSFixedString& arEvent, float afDuration, float afInterval, int aiMaxTimes, const BSFixedString& arContext, int aiGroup);

        const BGSMessage* pMessageForm;              // 0x00
        BSFixedString strEvent;                      // 0x08
        BSFixedString strMsg;                        // 0x10
        BSFixedString strContext;                    // 0x18
        float fDuration;                             // 0x20
        float fInterval;                             // 0x24
        float fTimeElapsed;                          // 0x28
        unsigned int uiShowingsLeft;                 // 0x2C
        unsigned int uiMessageConversionFailures;    // 0x30
        int iGroup;                                  // 0x34
        bool bActive;                                // 0x38
        bool bGenerateCompletionEvent;               // 0x39
    };
};

// src: PC_PDB_2019 0x141277480
// A help message entry: a non-positive duration means "until dismissed", a non-positive count means "always".
HelpMessageManager::Data::Data(const BGSMessage* apMsg, const BSFixedString& arEvent, float afDuration, float afInterval, int aiMaxTimes, const BSFixedString& arContext, int aiGroup)
    : pMessageForm(apMsg),
      strEvent(arEvent),
      strMsg(),
      strContext(arContext),
      fDuration(afDuration > 0.0f ? afDuration : DAT_142c48d68),
      fInterval(afInterval),
      fTimeElapsed(0.0f),
      uiShowingsLeft(aiMaxTimes > 0 ? aiMaxTimes : -1),
      uiMessageConversionFailures(0),
      iGroup(aiGroup),
      bActive(true),
      bGenerateCompletionEvent(true)
{
    if (pMessageForm)
        uiMessageConversionFailures = pMessageForm->GetConvertedDescription(strMsg);
}
}   // namespace f4m_141277480

// @f4 0x141277530
namespace f4m_141277530 {
uint32_t FUN_1404b59f0(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_141277530(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        uint32_t result2 = FUN_1404b59f0(value1, (arg0 + 0x10));
        *reinterpret_cast<uint32_t*>((arg0 + 0x30)) = result2;
    }
}
}   // namespace f4m_141277530

// @f4 0x141277600
namespace f4m_141277600 {
class TESForm;

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    uint32_t StartVariableSizedValue();
    void SaveString(const char* apString, uint32_t auiFlags);
    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveVariableSizedValue(uint32_t auiValue, uint32_t auiPosition);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BSFixedString
{
public:
    const char* QString() const;

    const char* m_data;
};

class BGSMessage;

// src: PC_PDB_2019
class HelpMessageManager
{
public:
    // src: PC_PDB_2019
    class Data
    {
    public:
        void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

        const BGSMessage* pMessageForm;         // 00
        BSFixedString strEvent;                 // 08
        BSFixedString strMsg;                   // 10
        BSFixedString strContext;               // 18
        float fDuration;                        // 20
        float fInterval;                        // 24
        float fTimeElapsed;                     // 28
        uint32_t uiShowingsLeft;                // 2c
        uint32_t uiMessageConversionFailures;   // 30
        int32_t iGroup;                         // 34
        bool bActive;                           // 38
        bool bGenerateCompletionEvent;          // 39
    };
};

// src: PC_PDB_2019 0x141277600
void HelpMessageManager::Data::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveString(strEvent.QString(), 0);
    apSaveGameBuffer->SaveString(strMsg.QString(), 0);
    apSaveGameBuffer->Write(fDuration);
    apSaveGameBuffer->Write(fInterval);
    apSaveGameBuffer->Write(uiShowingsLeft);
    apSaveGameBuffer->Write(fTimeElapsed);
    apSaveGameBuffer->SaveString(strContext.QString(), 0);
    apSaveGameBuffer->Write(iGroup);
    apSaveGameBuffer->SaveFormID((const TESForm*)pMessageForm, 0);
    apSaveGameBuffer->Write(bActive);
    apSaveGameBuffer->Write(bGenerateCompletionEvent);
}
}   // namespace f4m_141277600

// @f4 0x1412777a0
namespace f4m_1412777a0 {
class BGSMessage:public TESForm{};TESForm* FUN_140152c90(unsigned);struct Buffer{void FUN_140d06e20(void*,unsigned,unsigned);void FUN_140d06d40(void*);void FUN_140d06bc0(unsigned*);};
BGSMessage* ReadMessage(Buffer*b){unsigned id=0;b->FUN_140d06bc0(&id);return dynamic_cast<BGSMessage*>(FUN_140152c90(id));}
struct Object{BGSMessage* p0;void*p8;void*p10;void*p18;unsigned f20,f24,f28,f2c,f30,f34;unsigned char f38,f39;void FUN_1412777a0(Buffer*);};
void Object::FUN_1412777a0(Buffer*b){b->FUN_140d06d40(&p8);b->FUN_140d06d40(&p10);b->FUN_140d06e20(&f20,4,4);b->FUN_140d06e20(&f24,4,4);b->FUN_140d06e20(&f2c,4,4);b->FUN_140d06e20(&f28,4,4);b->FUN_140d06d40(&p18);b->FUN_140d06e20(&f34,4,4);p0=ReadMessage(b);b->FUN_140d06e20(&f38,1,1);b->FUN_140d06e20(&f39,1,1);}
}   // namespace f4m_1412777a0

// @f4 0x1412778c0
namespace f4m_1412778c0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1412778c0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1412778c0

// @f4 0x1412778f0
namespace f4m_1412778f0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1412778f0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1412778f0

// @f4 0x141277930
namespace f4m_141277930 {
uint32_t FUN_1404b59f0(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_141277930(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        uint32_t result2 = FUN_1404b59f0(value1, (arg1 + 0x10));
        *reinterpret_cast<uint32_t*>((arg1 + 0x30)) = result2;
    }
    return 1;
}
}   // namespace f4m_141277930

// @f4 0x141277a10
namespace f4m_141277a10 {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x38];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[8];
    uint32_t count;
};

struct SearchValue
{
    uint64_t value;
};

int FUN_141277a10(Container* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count && result == -1; ++startIndex)
    {
        if (object->entries[startIndex].value == target->value)
            result = startIndex;
    }
    return result;
}
}   // namespace f4m_141277a10

// @f4 0x141277a60
namespace f4m_141277a60 {
uint32_t FUN_141277a60(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 16);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint8_t* p = *reinterpret_cast<const uint8_t* const*>(arr + 0) + i * 64ULL;
        if (*reinterpret_cast<const uint64_t*>(p + 8) == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_141277a60

// @f4 0x141277ab0
namespace f4m_141277ab0 {
struct Element_141277ab0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct Array_141277ab0
{
    Element_141277ab0* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;
};

uint32_t FUN_141277ab0(Array_141277ab0* array, uint64_t* key)
{
    uint32_t found = UINT32_MAX;
    uint32_t count = array->size;
    for (uint32_t index = 0; index < count && found == UINT32_MAX; ++index)
    {
        if (array->data[index].unk00 == *key)
            found = index;
    }
    return found;
}
}   // namespace f4m_141277ab0

// @f4 0x141277b00
namespace f4m_141277b00 {
struct BSFixedString {
    __int64* pData;
};

// HelpMessageManager::Data is 64 bytes with a BSFixedString member at offset 8
// src: PDB 1.10.155
struct HelpMessageData {
    char pad0[8];
    BSFixedString message;  // +0x08
    char padMessage[52];    // total = 0x40
};

// BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>  src: PDB 1.10.155
class HelpMessageDataArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Find<HelpMessageManager::Data, BSTArrayHeapAllocator, BSFixedString>  src: PDB 1.10.155
int FUN_141277b00(const HelpMessageDataArray* array, const BSFixedString* value)
{
    unsigned int iSize = array->size;
    int result = -1;
    unsigned int i = 0;
    if (iSize != 0)
    {
        unsigned __int64 byteOffset = 0;
        do
        {
            if (result != -1)
                break;
            if (((HelpMessageData*)((char*)array->data + byteOffset))->message.pData == value->pData)
                result = i;
            ++i;
            byteOffset += 64;
        }
        while (i < iSize);
    }
    return result;
}
}   // namespace f4m_141277b00

// @f4 0x141277b50
namespace f4m_141277b50 {
struct SpinLockGuard {
    explicit SpinLockGuard(BSSpinLock* spinLock) : target(spinLock) { target->Lock(); }
    ~SpinLockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};


uint32_t FUN_141277b50(int64_t argument1,int64_t *argument2)
{
  uint32_t *value1;
  uint32_t value2;
  int64_t value3;
  uint32_t value4;
  uint32_t value5;

  value1 = (uint32_t *)(argument1 + 0x40);
  SpinLockGuard guard((BSSpinLock *)(value1));
  value2 = *(uint32_t *)(argument1 + 0x30);
  value4 = 0xffffffff;
  value5 = 0;
  if (value2 != 0) {
    value3 = 0;
    do {
      if (value4 != 0xffffffff) break;
      if (*(int64_t *)(value3 + *(int64_t *)(argument1 + 0x20)) == *argument2) {
        value4 = value5;
      }
      value5 = value5 + 1;
      value3 = value3 + 0x40;
    } while (value5 < value2);
  }
  if (value4 < value2) {
    *(uint8_t *)((uint64_t)value4 * 0x40 + 0x39 + *(int64_t *)(argument1 + 0x20)) = 0;
  }

  return value4;
}
}   // namespace f4m_141277b50

// @f4 0x141277c10
namespace f4m_141277c10 {
namespace BSStringPool {
struct Entry;
}

class BSFixedString {
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return this->size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

class BSInputEventReceiver {
public:
    virtual ~BSInputEventReceiver();

    uint32_t uiData08;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class ControlsRemappedEvent;

class HelpMessageManager : public BSInputEventReceiver, public BSTEventSink<ControlsRemappedEvent> {
public:
    class Data {
    public:

        uint64_t uiData00;
        BSFixedString kMessage;  // +0x08
        uint8_t auiData10[0x29];
        bool bSendCompletionEvent;  // +0x39
        uint8_t auiData3A[6];
    };

    template <class T>
    uint32_t FindDataAndPreventCompletionEvent(const T& aTargetValue);

    uint64_t uiSingleton18;  // +0x18: BSTSingletonSDM base
    BSTArray<Data, BSTArrayHeapAllocator> ActiveArray;  // +0x20
    uint32_t uiCurrentMessageIndex;  // +0x38
    int32_t iCurrentMessageGroup;  // +0x3C
    BSSpinLock HelpMessageArrayLock;  // +0x40
    bool QueueRefreshDescriptions;  // +0x48
};

// src: PC_PDB_2019 0x141277c10
template <>
uint32_t HelpMessageManager::FindDataAndPreventCompletionEvent<BSFixedString>(const BSFixedString& aTargetValue)
{
    BSAutoLock<BSSpinLock> kAutoLock(HelpMessageArrayLock);
    uint32_t uiFound = (uint32_t)-1;
    BSTArray<Data, BSTArrayHeapAllocator>& rActiveArray = ActiveArray;
    for (uint32_t uiIndex = 0; uiIndex < rActiveArray.GetSize() && uiFound == (uint32_t)-1; ++uiIndex) {
        if (ActiveArray[uiIndex].kMessage == aTargetValue)
            uiFound = uiIndex;
    }
    if (uiFound < rActiveArray.GetSize())
        ActiveArray[uiFound].bSendCompletionEvent = false;
    return uiFound;
}
}   // namespace f4m_141277c10

// @f4 0x141277cd0
namespace f4m_141277cd0 {
struct Element
{
    void* unknown000;
    uint8_t unknown008[0x8];
    uint8_t unknown010[0x20];
    uint32_t unknown030;
    uint8_t unknown034[0xC];
};

struct Container
{
    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

extern "C" uint32_t FUN_1404b59f0(void* object, uint8_t* buffer);

uint32_t FUN_141277cd0(Container* container)
{
    Element* begin = container->count == 0 ? 0 : container->data;
    Element* end = container->count == 0 ? 0 : container->data + container->count;
    for (Element* element = begin; element != end; ++element)
    {
        if (element->unknown000)
            element->unknown030 = FUN_1404b59f0(element->unknown000, element->unknown010);
    }
    return 1;
}
}   // namespace f4m_141277cd0

// @f4 0x141277d30
namespace f4m_141277d30 {
// src: RTTI
class BGSMessage : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a BGSMessage; returns whether the read worked.
bool FUN_141277d30(Reader* reader, BGSMessage** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<BGSMessage*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_141277d30

// @f4 0x141277db0
namespace f4m_141277db0 {
void FUN_141b41d70(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_141277db0(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>(arg0) = value1;
    FUN_141b41d70((arg0 + 0x8), (arg1 + 0x8));
    FUN_141b41d70((arg0 + 0x10), (arg1 + 0x10));
    FUN_141b41d70((arg0 + 0x18), (arg1 + 0x18));
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arg1 + 0x20));
    *reinterpret_cast<uint32_t*>((arg0 + 0x20)) = value5;
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg1 + 0x24));
    *reinterpret_cast<uint32_t*>((arg0 + 0x24)) = value6;
    uint32_t value7 = *reinterpret_cast<uint32_t*>((arg1 + 0x28));
    *reinterpret_cast<uint32_t*>((arg0 + 0x28)) = value7;
    uint32_t value8 = *reinterpret_cast<uint32_t*>((arg1 + 0x2C));
    *reinterpret_cast<uint32_t*>((arg0 + 0x2C)) = value8;
    uint32_t value9 = *reinterpret_cast<uint32_t*>((arg1 + 0x30));
    *reinterpret_cast<uint32_t*>((arg0 + 0x30)) = value9;
    uint32_t value10 = *reinterpret_cast<uint32_t*>((arg1 + 0x34));
    *reinterpret_cast<uint32_t*>((arg0 + 0x34)) = value10;
    uint8_t value11 = *reinterpret_cast<uint8_t*>((arg1 + 0x38));
    *reinterpret_cast<uint8_t*>((arg0 + 0x38)) = value11;
    uint8_t value12 = *reinterpret_cast<uint8_t*>((arg1 + 0x39));
    *reinterpret_cast<uint8_t*>((arg0 + 0x39)) = value12;
    return arg0;
}
}   // namespace f4m_141277db0

// @f4 0x141277e30
namespace f4m_141277e30 {
struct BoundsRecord_141277e30 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    float minValue;              
    float maxValue;              
    float unk28;                 
    int32_t unk2c;               
    int32_t unk30;               
    int32_t unk34;               
    uint8_t flagA;               
    uint8_t flagB;               
};

void FUN_141b41ca0(void* object);

BoundsRecord_141277e30* FUN_141277e30(BoundsRecord_141277e30* record)
{
    record->unk00 = 0;
    FUN_141b41ca0(&record->unk08);
    FUN_141b41ca0(&record->unk10);
    FUN_141b41ca0(&record->unk18);
    record->minValue = 3.402823466e+38f;
    record->maxValue = 3.402823466e+38f;
    record->unk28 = 0.0f;
    record->unk2c = -1;
    record->unk34 = 0;
    record->flagA = 1;
    record->flagB = 1;
    return record;
}
}   // namespace f4m_141277e30

// @f4 0x141277f40
namespace f4m_141277f40 {
extern void FUN_141277960(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize40_141277f40(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x40);
    if (index != UINT32_MAX) {
        FUN_141277960(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_141277f40

// @f4 0x141277fb0
namespace f4m_141277fb0 {
struct HelpMessageManager_Data;  // HelpMessageManager::Data

// BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>
struct HelpMessageManager_DataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HelpMessageManager_DataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(HelpMessageManager::Data) */);
}
}   // namespace f4m_141277fb0

// @f4 0x141277ff0
namespace f4m_141277ff0 {
struct BSFixedString_FUN_141b41ca0
{
	const char* data;
};

void FUN_141b41ca0(BSFixedString_FUN_141b41ca0* self) throw();

struct Element_141277ff0
{
	Element_141277ff0() throw()
		: unk00(0)
	{
		FUN_141b41ca0(&name1);
		FUN_141b41ca0(&name2);
		FUN_141b41ca0(&name3);
		unk20 = 3.402823466e+38f;
		unk24 = 3.402823466e+38f;
		unk28 = 0.0f;
		unk2c = -1;
		unk34 = 0;
		flagA = true;
		flagB = true;
	}

	void* unk00;                            // 0x00
	BSFixedString_FUN_141b41ca0 name1;      // 0x08
	BSFixedString_FUN_141b41ca0 name2;      // 0x10
	BSFixedString_FUN_141b41ca0 name3;      // 0x18
	float unk20;                            // 0x20
	float unk24;                            // 0x24
	float unk28;                            // 0x28
	int32_t unk2c;                          // 0x2c
	uint32_t unk30;                         // 0x30
	uint32_t unk34;                         // 0x34
	bool flagA;                             // 0x38
	bool flagB;                             // 0x39
	char pad3a[6];
};

struct ElementArray_141277ff0
{
	void FUN_141277ff0(uint32_t first, uint32_t count) throw();

	Element_141277ff0* data;
};

void ElementArray_141277ff0::FUN_141277ff0(uint32_t first, uint32_t count) throw()
{
	Element_141277ff0* e = data + first;
	for (uint32_t i = 0; i < count; ++i, ++e)
		new (e) Element_141277ff0();
}
}   // namespace f4m_141277ff0
