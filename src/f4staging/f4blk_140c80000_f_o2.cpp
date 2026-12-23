// src/f4staging/f4blk_140c80000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <string.h>
#include <new>

// @f4 0x140c8f020
namespace f4m_140c8f020 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;      // top bit: elements are stored locally
    union
    {
        void* heap;
        char local[N];
    };

    void* GetData() { return (capacity & 0x80000000) ? (void*)local : heap; }
};

class TESForm
{
public:
    virtual void FormVfunc();
    char pad[0x18];
};

class BSIMusicType
{
public:
    virtual void MusicVfunc();
    char pad[0x18];
};

class BGSMusicType : public TESForm, public BSIMusicType
{
public:
};

struct BSMusicEvent
{
    BSMusicEvent(BSIMusicType* apType, uint32_t aeType, const char* acName) : pMusicType(apType), eType(aeType), cName(acName) {}
    static void ProcessEvent(const BSMusicEvent& arEvent);

    BSIMusicType* pMusicType;
    uint32_t eType;
    const char* cName;
};

extern const char DAT_142c4bb83[];

class BSTEventSink_TESLoadGameEvent
{
public:
    virtual void ProcessEvent();
};

struct SmallArray : public BSTSmallArrayHeapAllocator<16>
{
    BSTArrayBase base;          // 0x18 (0x28 in the owner)

    void push_back(BGSMusicType* const& item)
    {
        uint32_t index = base.AddUninitialized(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >(this),
                                               capacity & 0x7fffffff, 8);
        if (index != 0xffffffff)
        {
            BGSMusicType** slot = (BGSMusicType**)GetData() + index;
            if (slot)
                *slot = item;
        }
    }
};

namespace TESAudio
{
class ScriptedMusicState : public BSTEventSink_TESLoadGameEvent
{
public:
    void Add(BGSMusicType* apToAdd);

    uint64_t singletonBase;     // 0x08
    SmallArray CurrentTypesA;   // 0x10
};

// src: PC_PDB_2019 0x140c8f020
void ScriptedMusicState::Add(BGSMusicType* apToAdd)
{
    CurrentTypesA.push_back(apToAdd);
    BSMusicEvent::ProcessEvent(BSMusicEvent(apToAdd, 0, DAT_142c4bb83));
}
}
}   // namespace f4m_140c8f020

// @f4 0x140c8f0d0
namespace f4m_140c8f0d0 {
struct InlineArray_140c8f0d0 {
    uint32_t flags;          
    uint32_t unk04;          
    void* heap;              
    uint64_t unk10;          
    uint32_t count;          
    uint32_t unk1c;          
};

struct Container_140c8f0d0 {
    uint64_t unk00;          
    uint64_t unk08;          
    InlineArray_140c8f0d0 array;  
};

struct RefCounted_140c8f0d0 {
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    BSSpinLock lock;         
};

struct Holder_140c8f0d0 {
    RefCounted_140c8f0d0* ptr;  
    uint32_t count;             
    uint32_t unk0c;             
    void* vtable;               
};

extern "C" uint8_t DAT_142c4bb83;

void EraseOrderedInlineRangeOfItemSize8(uint8_t* data, uint32_t index, uint32_t count);
void FUN_142486d40(Holder_140c8f0d0* holder);

void FUN_140c8f0d0(Container_140c8f0d0* container, void* item)
{
    InlineArray_140c8f0d0* array = &container->array;
    uint32_t found = UINT32_MAX;
    uint32_t count = array->count;
    for (uint32_t i = 0; i < count && found == UINT32_MAX; ++i)
    {
        void** items;
        if (array->flags & 0x80000000)
            items = reinterpret_cast<void**>(&array->heap);
        else
            items = static_cast<void**>(array->heap);
        if (items[i] == item)
            found = i;
    }

    if (found != UINT32_MAX)
        EraseOrderedInlineRangeOfItemSize8(reinterpret_cast<uint8_t*>(array), found, 1);

    RefCounted_140c8f0d0* ref = 0;
    if (item != 0)
        ref = reinterpret_cast<RefCounted_140c8f0d0*>(static_cast<uint8_t*>(item) + 0x20);

    Holder_140c8f0d0 holder;
    holder.ptr = ref;
    holder.count = 1;
    holder.vtable = &DAT_142c4bb83;
    FUN_142486d40(&holder);
}
}   // namespace f4m_140c8f0d0

// @f4 0x140c8f170
namespace f4m_140c8f170 {
// addr: 0x140c8f170
// src: reasoned name, PC_PDB_2019 0x140c8f170, scripted music state save

class TESForm;
class BGSMusicType;

class BGSSaveGameBuffer_140c8f170;

// BGSSaveGameBuffer::SaveVariableSizedValue
extern "C" void FUN_140d09c70(BGSSaveGameBuffer_140c8f170* apBuffer, unsigned int auiValue);
// BGSSaveGameBuffer::SaveFormID
extern "C" void FUN_140d09aa0(BGSSaveGameBuffer_140c8f170* apBuffer, const TESForm* apForm, unsigned int auiFlags);

template <class T, unsigned int N>
struct BSTSmallArray_140c8f170
{
    unsigned int uiCapacity;    // +0x00, high bit set when using local storage
    union
    {
        T* pHeap;
        T aLocal[N];
    };                          // +0x08
    unsigned int uiSize;        // +0x18

    T* GetData() { return (uiCapacity & 0x80000000) ? aLocal : pHeap; }
    T& operator[](unsigned int i) { return GetData()[i]; }
};

template <class ARRAY>
__forceinline void SaveFormArray(BGSSaveGameBuffer_140c8f170* apBuffer, ARRAY* apArray, unsigned int uiCount)
{
    FUN_140d09c70(apBuffer, uiCount);
    for (unsigned int i = 0; i < uiCount; ++i)
        FUN_140d09aa0(apBuffer, (const TESForm*)(*apArray)[i], 0);
}

struct ScriptedMusicState_140c8f170
{
    char pad00[0x10];
    BSTSmallArray_140c8f170<BGSMusicType*, 2> Curr;   // +0x10

    void FUN_140c8f170(BGSSaveGameBuffer_140c8f170* apSaveGameBuffer);
};

// Writes the count of current music types, then each form id.
void ScriptedMusicState_140c8f170::FUN_140c8f170(BGSSaveGameBuffer_140c8f170* apSaveGameBuffer)
{
    SaveFormArray(apSaveGameBuffer, &Curr, &Curr ? Curr.uiSize : 0);
}
}   // namespace f4m_140c8f170

// @f4 0x140c8f200
namespace f4m_140c8f200 {
// src: PC_PDB_2019 0x140c8f200

class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    bool LoadFormID(uint32_t& arFormID);
};

class TESForm
{
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class BGSMusicType : public TESForm
{
public:
    uint8_t pad08[0x20];
    uint8_t ucFlags; // +0x28
};

class BGSMusicTypePtrArraySmall16
{
public:
    uint32_t uiAlloc;    // +0x00 (bit 31 = local storage)
    uint32_t pad04;
    union
    {
        BGSMusicType** pHeap;
        BGSMusicType* pLocal[2];
    };                   // +0x08
    BSTArrayBase base;   // +0x18

    bool SetSize(uint32_t auiSize);

    BGSMusicType** Data()
    {
        return (uiAlloc & 0x80000000) ? pLocal : pHeap;
    }

    void Remove(uint32_t auiIndex)
    {
        if (base.size == 1)
        {
            if (Data())
            {
                base.size = 0;
            }
        }
        else
        {
            uint32_t uiMoveCount = base.size - auiIndex - 1;
            base.MoveItems(Data(), auiIndex, auiIndex + 1, uiMoveCount, sizeof(BGSMusicType*));
            --base.size;
        }
    }
};

namespace TESAudio
{
    class ScriptedMusicState
    {
    public:
        uint8_t pad00[0x10];
        BGSMusicTypePtrArraySmall16 CurrentTypesA; // +0x10

        // src: PC_PDB_2019 0x140c8f200
        void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    };
}

// src: PC_PDB_2019 0x140c8f200
void TESAudio::ScriptedMusicState::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    CurrentTypesA.SetSize(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i)
    {
        BGSMusicType*& pSlot = CurrentTypesA.Data()[i];
        uint32_t uiFormID = 0;
        apLoadGameBuffer->LoadFormID(uiFormID);
        pSlot = dynamic_cast<BGSMusicType*>(TESForm::GetFormByNumericID(uiFormID));
        if (!pSlot || (pSlot->ucFlags & 1))
        {
            CurrentTypesA.Remove(i);
            --uiCount;
            --i;
        }
    }
}
}   // namespace f4m_140c8f200

// @f4 0x140c8f330
namespace f4m_140c8f330 {
// src: PC_PDB_2019 0x140c8f330 (TESAudio::ScriptedMusicState::Revert, Game/Audio/TESAudio.cpp)

class BSIMusicType;

class BGSMusicType
{
public:
    unsigned char unk00[0x20];
    BSIMusicType* AsMusicType() { return reinterpret_cast<BSIMusicType*>(unk00 + 0x20); }
};

extern const char DAT_142c4bb83[];

struct BSMusicEvent
{
    enum MUSIC_MESSAGE_TYPE
    {
        MUSIC_TYPE_ADD = 0,
        MUSIC_TYPE_START = 1,
        MUSIC_TYPE_REMOVE = 2
    };

    BSMusicEvent(BSIMusicType* pType, MUSIC_MESSAGE_TYPE eType) : pMusicType(pType), eMsgType(eType), pName(DAT_142c4bb83) {}

    static void ProcessEvent(const BSMusicEvent& kEvent);

    BSIMusicType* pMusicType;
    MUSIC_MESSAGE_TYPE eMsgType;
    const char* pName;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

template <class T, unsigned N>
class BSTSmallArray
{
public:
    T* GetBuffer() { return kCore.bLocal ? Local : pHeap; }
    T* begin() { return kBase.size == 0 ? 0 : GetBuffer(); }
    T* end() { return kBase.size == 0 ? 0 : GetBuffer() + kBase.size; }
    void clear()
    {
        if (GetBuffer())
        {
            kCore.Deallocate();
            kBase.size = 0;
        }
    }

    BSTSmallArrayHeapAllocatorCore kCore;
    union
    {
        T* pHeap;
        T Local[N];
    };
    BSTArrayBase kBase;
};

namespace TESAudio
{
    class ScriptedMusicState
    {
    public:
        void Revert();

        void* pSinkVtable;
        unsigned char unk08[0x8];
        BSTSmallArray<BGSMusicType*, 2> CurrentTypesA;
    };

    void ScriptedMusicState::Revert()
    {
        for (BGSMusicType** ppType = CurrentTypesA.begin(), **ppEnd = CurrentTypesA.end(); ppType != ppEnd; ++ppType)
        {
            if (*ppType)
                BSMusicEvent::ProcessEvent(BSMusicEvent((*ppType)->AsMusicType(), BSMusicEvent::MUSIC_TYPE_REMOVE));
        }
        CurrentTypesA.clear();
    }
}
}   // namespace f4m_140c8f330

// @f4 0x140c8f400
namespace f4m_140c8f400 {
struct ValueHolder
{
    uint8_t unknown000[8];
    float value;
};

uint16_t FUN_141aedee0(float value);

extern uint16_t DAT_145a6b0a0;

void FUN_140c8f400(ValueHolder* object)
{
    DAT_145a6b0a0 = FUN_141aedee0(object->value);
}
}   // namespace f4m_140c8f400

// @f4 0x140c8f420
namespace f4m_140c8f420 {
// Converts a duration in seconds to whole milliseconds, saturating at 0xffff.
unsigned short FUN_141aedee0(float seconds);

extern unsigned short DAT_145a6b0a4;

// Stores the settings object's third float, a duration in seconds, as the
// global timeout in milliseconds.
void FUN_140c8f420(const float* settings)
{
    DAT_145a6b0a4 = FUN_141aedee0(settings[2]);
}
}   // namespace f4m_140c8f420

// @f4 0x140c8f440
namespace f4m_140c8f440 {
class BSISoundCategory
{
public:
    virtual ~BSISoundCategory();
};

class CategoryBase
{
public:
    virtual ~CategoryBase();
    char pad8[0x28];
};

class BGSSoundCategory : public CategoryBase, public BSISoundCategory
{
};

class BSSoundCategoryHandle
{
public:
    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void FadeTo(bool abImmediate, uint16_t ausVolume, uint16_t ausTime);
    void* pCategory;
};

BGSSoundCategory* FUN_14082fcf0();

extern uint16_t DAT_145a6b0a0;
extern uint16_t DAT_145a6b0a4;

struct AcousticSpace
{
    char pad0[0x80];
    uint16_t usWeatherAttenuation;
};

namespace {
void ApplyWeatherAtten(AcousticSpace* apSpace)
{
    BGSSoundCategory* pCategory = FUN_14082fcf0();
    if (pCategory)
    {
        BSSoundCategoryHandle kHandle(pCategory);
        uint16_t usAtten = apSpace ? apSpace->usWeatherAttenuation : 0;
        kHandle.FadeTo(false, usAtten, !usAtten ? DAT_145a6b0a4 : DAT_145a6b0a0);
    }
}
}

void (*g_keep_140c8f440)(AcousticSpace*) = ApplyWeatherAtten;
}   // namespace f4m_140c8f440

// @f4 0x140c8f4b0
namespace f4m_140c8f4b0 {
float FUN_141b12e50(float low, float high);
uint32_t FUN_141b12cf0();

struct Offset2D
{
    float x;
    float y;

    void FUN_140c8f4b0(float low, float high);
};

// Adds an independent random offset to each axis, flipping its sign about half of the time.
void Offset2D::FUN_140c8f4b0(float low, float high)
{
    float deltaX = FUN_141b12e50(low, high);
    if (FUN_141b12cf0() < 0x7fffffff)
    {
        deltaX *= -1.0f;
    }
    x += deltaX;
    float deltaY = FUN_141b12e50(low, low);
    if (FUN_141b12cf0() < 0x7fffffff)
    {
        deltaY *= -1.0f;
    }
    y += deltaY;
}
}   // namespace f4m_140c8f4b0

// @f4 0x140c8f540
namespace f4m_140c8f540 {
extern "C" void FUN_141aee0e0(void* self);
extern "C" void FUN_141aee0f0(void* self, uint8_t a, uint16_t b);
extern "C" void FUN_141aee160(void* self, uint8_t a, uint16_t b);

extern "C" void FUN_140c8f540(uint8_t flag, void* arg, uint8_t a, uint16_t b)
{
    if (arg == nullptr) {
        return;
    }
    uint8_t local[8];
    FUN_141aee0e0(local);
    if (flag != 0) {
        FUN_141aee0f0(local, a, b);
    } else {
        FUN_141aee160(local, a, b);
    }
}
}   // namespace f4m_140c8f540

// @f4 0x140c8f7b0
namespace f4m_140c8f7b0 {
struct ValueHolder
{
    uint8_t unknown000[8];
    float value;
};

uint16_t FUN_141aedee0(float value);

extern uint16_t DAT_145a6b074;

void FUN_140c8f7b0(ValueHolder* object)
{
    DAT_145a6b074 = FUN_141aedee0(object->value);
}
}   // namespace f4m_140c8f7b0

// @f4 0x140c8f7d0
namespace f4m_140c8f7d0 {
struct ValueHolder
{
    uint8_t unknown000[8];
    float value;
};

uint16_t FUN_141aedee0(float value);

extern uint16_t DAT_145a6b078;

void FUN_140c8f7d0(ValueHolder* object)
{
    DAT_145a6b078 = FUN_141aedee0(object->value);
}
}   // namespace f4m_140c8f7d0

// @f4 0x140c8fd80
namespace f4m_140c8fd80 {
struct _140c8fd80_Form {
    uint8_t pad00[0x10];
    uint32_t flags10;
    uint8_t pad14[0x4c];
    uint32_t flags60;
};

struct _140c8fd80_Entry {
    _140c8fd80_Form* key;
    _140c8fd80_Entry* next;
    __forceinline _140c8fd80_Entry(_140c8fd80_Form* k, _140c8fd80_Entry* n) : key(k), next(n) {}
};

extern "C" {
void FUN_141b10830(uint32_t* pOutHash, uint64_t ullKey, uint32_t uiSeed);
void FUN_140c9d900(void* pBase);
extern uint32_t DAT_143787f48;
extern uint32_t DAT_143787f4c;
extern uint32_t DAT_143787f50;
extern uint32_t DAT_143787f54;
extern _140c8fd80_Entry* DAT_143787f58;
extern _140c8fd80_Entry* DAT_143787f68;
}

static __forceinline uint32_t Hash_140c8fd80(_140c8fd80_Form* k) {
    uint32_t uiHash;
    FUN_141b10830(&uiHash, (uint64_t)k, 0);
    return uiHash;
}

static __forceinline _140c8fd80_Entry* GetFreeEntry_140c8fd80(_140c8fd80_Entry* pEntries) {
    _140c8fd80_Entry* pSpare = 0;
    if (DAT_143787f50) {
        uint32_t uiMask = DAT_143787f4c - 1;
        do {
            DAT_143787f54 = (DAT_143787f54 - 1) & uiMask;
            _140c8fd80_Entry* pCand = &pEntries[DAT_143787f54];
            if (!pCand->next) {
                pSpare = pCand;
            }
        } while (!pSpare);
        --DAT_143787f50;
    }
    return pSpare;
}

static __forceinline int SetAtIfNotPresent_140c8fd80(_140c8fd80_Entry* pEntries, uint32_t uiHash, _140c8fd80_Form* k) {
    int result = 0;
    if (pEntries) {
        _140c8fd80_Entry* pSlot = &pEntries[(DAT_143787f4c - 1) & uiHash];
        if (!pSlot->next) {
            new (pSlot) _140c8fd80_Entry(k, DAT_143787f58);
            --DAT_143787f50;
            result = 1;
        } else {
            _140c8fd80_Entry* pCur = pSlot;
            bool bFound = false;
            do {
                if (pCur->key == k) {
                    bFound = true;
                    break;
                }
                pCur = pCur->next;
            } while (pCur != DAT_143787f58);
            if (bFound) {
                result = -1;
            } else {
                _140c8fd80_Entry* pSpare = GetFreeEntry_140c8fd80(pEntries);
                if (pSpare) {
                    uint32_t uiHomeHash = Hash_140c8fd80(pSlot->key);
                    _140c8fd80_Entry* pHome = &pEntries[(DAT_143787f4c - 1) & uiHomeHash];
                    if (pSlot == pHome) {
                        new (pSpare) _140c8fd80_Entry(k, pSlot->next);
                        pSlot->next = pSpare;
                    } else {
                        _140c8fd80_Entry* pPrev = pHome;
                        while (pPrev->next != pSlot) {
                            pPrev = pPrev->next;
                        }
                        memcpy_s(pSpare, sizeof(_140c8fd80_Entry), pSlot, sizeof(_140c8fd80_Entry));
                        pPrev->next = pSpare;
                        new (pSlot) _140c8fd80_Entry(k, DAT_143787f58);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}

// Filters a form by flags and inserts matching entries into the global scatter set.
// src: PC_PDB_2019 0x140c8fd80
uint32_t CollectForm_140c8fd80(void* pSelf, _140c8fd80_Form* pForm) {
    (void)pSelf;
    if (!((uint8_t)(pForm->flags10 >> 5) & 1) && ((uint8_t)(pForm->flags60 >> 6) & 1)) {
        uint32_t uiHash = Hash_140c8fd80(pForm);
        while (!SetAtIfNotPresent_140c8fd80(DAT_143787f68, uiHash, pForm)) {
            FUN_140c9d900(&DAT_143787f48);
        }
    }
    return 1;
}
}   // namespace f4m_140c8fd80

// @f4 0x140c8ff40
namespace f4m_140c8ff40 {
class BSFixedString;

void FUN_141b41d70(void* string, const BSFixedString& other); // copy constructor
void FUN_141b41e60(void* string);                             // destructor

struct Manager_140c8ff40;
extern Manager_140c8ff40* DAT_1458d0898;

bool FUN_142042160(Manager_140c8ff40* manager);

struct Event_140c8ff40
{
    void* name; // 0x00, a BSFixedString
    bool  flag; // 0x08
};

struct Source_140c8ff40;
extern Source_140c8ff40 DAT_143787ea8;

void FUN_140c8f5b0(Source_140c8ff40* source, Event_140c8ff40* event, void* unk);

struct Sink_140c8ff40
{
    uint32_t FUN_140c8ff40(const BSFixedString& name);
};

// Sends a named event with its flag set while the manager allows it; always asks to continue.
uint32_t Sink_140c8ff40::FUN_140c8ff40(const BSFixedString& name)
{
    if (FUN_142042160(DAT_1458d0898))
    {
        Event_140c8ff40 event;
        FUN_141b41d70(&event.name, name);
        event.flag = true;
        FUN_140c8f5b0(&DAT_143787ea8, &event, NULL);
        FUN_141b41e60(&event.name);
    }
    return 1;
}
}   // namespace f4m_140c8ff40

// @f4 0x140c8ffa0
namespace f4m_140c8ffa0 {
uint8_t FUN_142042160(char*, char*);
void FUN_141b41d70(void*, char*);
void FUN_140c8f5b0(char*, void*, uint32_t);
void FUN_141b41e60(void*);
extern char DAT_143787ea8[];
extern char* DAT_1458d0898;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c8ffa0(char* arg0)
{
    struct Local20 {
        uint64_t f0;
        uint8_t f8;
    };
    Local20 out1;
    char* value1 = DAT_1458d0898;
    uint8_t result2 = FUN_142042160(value1, arg0);
    if (result2 != 0) {
        FUN_141b41d70(&out1, arg0);
        out1.f8 = 0x1;
        FUN_140c8f5b0(DAT_143787ea8, &out1, 0);
        FUN_141b41e60(&out1);
    }
    return 1;
}
}   // namespace f4m_140c8ffa0
