// src/f4staging/f4blk_140ca0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140ca41c0
namespace f4m_140ca41c0 {
extern "C" bool FUN_14000ac90(const uint32_t* handle, void** out);
extern "C" void* FUN_14058f2f0(void* self, void* out, uint32_t flags);
extern "C" uint32_t FUN_14058cb60(void* self);

struct Cls_140ca41c0 {
    uint8_t unk00[0x14];
    uint32_t unk14;
    uint8_t unk18[0x24];
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
};

struct RefCounted_140ca41c0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_140ca41c0(Cls_140ca41c0* self)
{
    uint32_t handle = self->unk14;
    void* result = nullptr;
    FUN_14000ac90(&handle, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(ptr);
        void* obj = reinterpret_cast<void*(*)(void*)>(vtbl[0x5c])(ptr);
        if (obj != nullptr) {
            uint32_t tmp[4];
            void* v = FUN_14058f2f0(obj, tmp, 0);
            self->unk3c = *reinterpret_cast<uint32_t*>(v);
            self->unk40 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(v) + 4);
            self->unk44 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(v) + 8);
            self->unk48 = FUN_14058cb60(obj);
        }
        RefCounted_140ca41c0* rc = reinterpret_cast<RefCounted_140ca41c0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl2 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
        }
    }
}
}   // namespace f4m_140ca41c0

// @f4 0x140ca4270
namespace f4m_140ca4270 {
// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool FUN_14000ab60(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    FUN_14000ab60(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: reasoned name (saves the form ID of the reference behind a handle)
inline void SaveRef(BGSSaveGameBuffer* buffer, const ObjectRefHandle& handle)
{
    RefPointer ref = LookupRef(handle);
    buffer->SaveFormID(ref.m_pointer, 0);
    if (ref.m_pointer)
        ref.m_pointer->DecRefCount();
}

class MenuOpenCloseEvent;
class PositionPlayerEvent;
class BSInputEnableLayer;
class BSTSmartPointerIntrusiveRefCount;
class BSTSingletonSDMOpStaticBuffer;

// src: symbol map (BSTEventSink<T>)
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

// src: symbol map (BSTSingletonSDM<T, BSTSingletonSDMOpStaticBuffer>)
template <class T, class Op>
class BSTSingletonSDM
{
public:
    uint32_t pad00;
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* m_pointer;
};

// src: PC_PDB_2019 (MenuTopicManager)
class MenuTopicManager : public BSTEventSink<MenuOpenCloseEvent>, public BSTEventSink<PositionPlayerEvent>, public BSTSingletonSDM<MenuTopicManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    ObjectRefHandle hSpeaker;                           // 14
    ObjectRefHandle hLastSpeaker;                       // 18
    BSTSmartPointer<BSInputEnableLayer> pInputLayer;    // 20
    float fReLookTimer;                                 // 28
    float fNotInMenuTimer;                              // 2c
    float fRestartMenuOnFocus;                          // 30
    float fMenuStart;                                   // 34
    float fButtonShowTimer;                             // 38
    NiPoint3 CenterPoint;                               // 3c
    uint32_t uiNumRefsInScene;                          // 48
    bool bMenuOpen;                                     // 4c
    bool bShutMenu;                                     // 4d
    bool bCanSkip;                                      // 4e
    bool bShuttingDown;                                 // 4f
    bool bMenuSlow;                                     // 50
    bool bDoneFOV;                                      // 51
    bool bLeaveMenuOpen;                                // 52
    bool bShowhelpbutton;                               // 53
    bool bNeedEnterDialogueAction;                      // 54
    bool bAllowInput;                                   // 55
    bool b3rdPersonCameraReady;                         // 56
    bool bSpeechChallengeAlwaysSucceed;                 // 57
    bool bSpeechChallengeAlwaysFail;                    // 58
    bool overSceneActor;                                // 59
    bool bForceCameraRotationonStart;                   // 5a
};

// src: PC_PDB_2019 0x140ca4270
void MenuTopicManager::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    SaveRef(apSaveGameBuffer, hLastSpeaker);
    SaveRef(apSaveGameBuffer, hSpeaker);
    apSaveGameBuffer->Write(fReLookTimer);
    apSaveGameBuffer->Write(fNotInMenuTimer);
    apSaveGameBuffer->Write(CenterPoint);
    apSaveGameBuffer->Write(uiNumRefsInScene);
    apSaveGameBuffer->Write(bMenuOpen);
    apSaveGameBuffer->Write(bShutMenu);
    apSaveGameBuffer->Write(bCanSkip);
    apSaveGameBuffer->Write(bShuttingDown);
    apSaveGameBuffer->Write(bMenuSlow);
    apSaveGameBuffer->Write(bLeaveMenuOpen);
    apSaveGameBuffer->Write(b3rdPersonCameraReady);
}
}   // namespace f4m_140ca4270

// @f4 0x140ca4510
namespace f4m_140ca4510 {
struct Buffer{void FUN_140d06e20(void*,unsigned,unsigned);void FUN_140009f10(void*);};struct Point{float x,y,z;};struct Object{unsigned f0;unsigned f4;unsigned f8;unsigned fc;unsigned f10;unsigned f14;unsigned f18;unsigned f1c;unsigned f20;unsigned f24;unsigned f28;unsigned f2c;unsigned f30;unsigned f34;unsigned f38;Point p3c;unsigned f48;unsigned char f4c;unsigned char f4d;unsigned char f4e;unsigned char f4f;unsigned char f50;unsigned char f51;unsigned char f52;unsigned char f53;unsigned char f54;unsigned char f55;unsigned char f56;void FUN_140ca4510(Buffer*);};
void Object::FUN_140ca4510(Buffer*b){b->FUN_140009f10(&f18);b->FUN_140009f10(&f14);b->FUN_140d06e20(&f28,4,4);b->FUN_140d06e20(&f2c,4,4);b->FUN_140d06e20(&p3c,12,4);b->FUN_140d06e20(&f48,4,4);b->FUN_140d06e20(&f4c,1,1);b->FUN_140d06e20(&f4d,1,1);b->FUN_140d06e20(&f4e,1,1);b->FUN_140d06e20(&f4f,1,1);b->FUN_140d06e20(&f50,1,1);b->FUN_140d06e20(&f52,1,1);b->FUN_140d06e20(&f56,1,1);}
}   // namespace f4m_140ca4510

// @f4 0x140ca4630
#pragma push_macro("BSInputEnableLayer_140ca4630")
#pragma push_macro("BSTSmartPointerIntrusiveRefCount_140ca4630")
#pragma push_macro("BSTSmartPointer_140ca4630")
#pragma push_macro("MemoryManager_140ca4630")
#pragma push_macro("MenuTopicManager_140ca4630")
#pragma push_macro("ObjectRefHandle_140ca4630")
namespace f4m_140ca4630 {
// addr: 0x140ca4630
// src: Fallout dialogue menu topic manager revert (PC_PDB_2019 0x140ca4630)

#define MemoryManager_140ca4630 MemoryManager
#define BSInputEnableLayer_140ca4630 BSInputEnableLayer
#define BSTSmartPointerIntrusiveRefCount_140ca4630 BSTSmartPointerIntrusiveRefCount
#define BSTSmartPointer_140ca4630 BSTSmartPointer
#define ObjectRefHandle_140ca4630 ObjectRefHandle
#define MenuTopicManager_140ca4630 MenuTopicManager

// MenuTopicManager_140ca4630::Revert: on a game load, forgets the current and last speakers, releases the menu's input
// layer and resets the dialogue menu state.

extern unsigned int DAT_1438cce00;
class MemoryManager_140ca4630;
extern MemoryManager_140ca4630 DAT_1438cc980;

class MemoryManager_140ca4630
{
public:
    static MemoryManager_140ca4630& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        return DAT_1438cc980;
    }
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

extern MemoryManager_140ca4630 DAT_1438cc980;   // the engine heap
extern unsigned int DAT_1438cce00;    // its initialisation state (2 = ready)


class BSInputEnableLayer_140ca4630
{
public:
    unsigned int DecRef();

    void operator delete(void* apMemory) { MemoryManager_140ca4630::GetSingleton().Deallocate(apMemory, false); }
};

struct BSTSmartPointerIntrusiveRefCount_140ca4630
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount_140ca4630>
class BSTSmartPointer_140ca4630
{
public:
    void reset()
    {
        T* pOld = _ptr;
        if (pOld)
        {
            _ptr = 0;
            RefManager::Release(pOld);
        }
    }

    T* _ptr;
};

struct ObjectRefHandle_140ca4630
{
    uint32_t uiHandle;
    ObjectRefHandle_140ca4630& operator=(const ObjectRefHandle_140ca4630& o) { uiHandle = o.uiHandle; return *this; }
};

extern const ObjectRefHandle_140ca4630 DAT_1438cce04;   // the null handle

class BGSLoadGameBuffer;

class MenuTopicManager_140ca4630
{
public:
    void FUN_140ca4630(BGSLoadGameBuffer* apBuffer);
    void ClearState()
    {
        bFlag56 = false; bFlag57 = false;
        bFlag58 = false;
        fTimeRemaining = 3.402823466e+38F;
        fElapsed = 0;
        bFlag4d = false;
        uiTopicCount = 0;
        bFlag55 = false;
        bFlag53 = false;
    }

    uint8_t unk00[0x14];
    ObjectRefHandle_140ca4630 hLastSpeaker;
    ObjectRefHandle_140ca4630 hCurrentSpeaker;
    uint8_t unk1c[0x20 - 0x1c];
    BSTSmartPointer_140ca4630<BSInputEnableLayer_140ca4630> spInputLayer;
    uint8_t unk28[0x2c - 0x28];
    uint32_t uiTopicCount;
    float fTimeRemaining;
    float fElapsed;
    uint8_t unk38[0x4d - 0x38];
    bool bFlag4d;
    uint8_t unk4e[0x53 - 0x4e];
    bool bFlag53;
    bool bFlag54;
    bool bFlag55;
    bool bFlag56; bool bFlag57;
    bool bFlag58;
};

void MenuTopicManager_140ca4630::FUN_140ca4630(BGSLoadGameBuffer*)
{
    hCurrentSpeaker = DAT_1438cce04;
    hLastSpeaker = DAT_1438cce04;
    bFlag54 = false;
    spInputLayer.reset();
    ClearState();
}
}   // namespace f4m_140ca4630
#pragma pop_macro("BSInputEnableLayer_140ca4630")
#pragma pop_macro("BSTSmartPointerIntrusiveRefCount_140ca4630")
#pragma pop_macro("BSTSmartPointer_140ca4630")
#pragma pop_macro("MemoryManager_140ca4630")
#pragma pop_macro("MenuTopicManager_140ca4630")
#pragma pop_macro("ObjectRefHandle_140ca4630")

// @f4 0x140ca47a0
namespace f4m_140ca47a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

uint32_t FUN_141b22460(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140ca47a0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x20));
    if (value1 != 0) {
        *reinterpret_cast<char**>((arg0 + 0x20)) = 0;
        uint32_t result2 = FUN_141b22460(value1);
        if (result2 == 0) {
            int value3 = DAT_1438cce00;
            if (value3 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_140ca47a0

// @f4 0x140ca4810
namespace f4m_140ca4810 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_140ca4810: notify the optional object, then report success.
int FUN_140ca4810(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140ca4810

// @f4 0x140ca4840
namespace f4m_140ca4840 {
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
int FUN_140ca4840(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140ca4840

// @f4 0x140ca4880
namespace f4m_140ca4880 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140ca4880(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140ca4880

// @f4 0x140ca48b0
namespace f4m_140ca48b0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140ca48b0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140ca48b0

// @f4 0x140ca48e0
namespace f4m_140ca48e0 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);
    const char* pData;
};

int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);

class TESForm
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual const char* GetFullName() const;

    char pad8[0x14 - 8];
    uint32_t uiFormID;
};

struct SpeakerMessageFunctor
{
    TESForm** ppSpeaker;

    void operator()(BSFixedString& arsStringOut) const;
};

// src: PC_PDB_2019 0x140ca48e0
void SpeakerMessageFunctor::operator()(BSFixedString& arsStringOut) const
{
    TESForm* pSpeaker = *ppSpeaker;
    uint32_t uiFormID = pSpeaker->uiFormID;
    char acBuffer[0x100];
    FormatTextBuffer(acBuffer, sizeof(acBuffer), "%s (%08X) now dialogue speaker", pSpeaker->GetFullName(), uiFormID);
    arsStringOut = acBuffer;
}
}   // namespace f4m_140ca48e0

// @f4 0x140ca4960
namespace f4m_140ca4960 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ca4960(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ca4960

// @f4 0x140ca49e0
namespace f4m_140ca49e0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ca49e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ca49e0

// @f4 0x140ca4a60
namespace f4m_140ca4a60 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ca4a60(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ca4a60

// @f4 0x140ca4ae0
namespace f4m_140ca4ae0 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ca4ae0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ca4ae0

// @f4 0x140ca4b60
namespace f4m_140ca4b60 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ca4b60(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ca4b60

// @f4 0x140ca4bf0
namespace f4m_140ca4bf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ca4bf0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ca4bf0

// @f4 0x140ca4c40
namespace f4m_140ca4c40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ca4c40(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ca4c40

// @f4 0x140ca4cc0
namespace f4m_140ca4cc0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140ca4cc0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ca4cc0

// @f4 0x140ca4ce0
namespace f4m_140ca4ce0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140ca4ce0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140ca4ce0

// @f4 0x140ca4d30
namespace f4m_140ca4d30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ca4d30(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ca4d30

// @f4 0x140ca4d80
namespace f4m_140ca4d80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ca4d80(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ca4d80

// @f4 0x140ca4de0
namespace f4m_140ca4de0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140ca4de0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140ca4de0

// @f4 0x140ca4e00
namespace f4m_140ca4e00 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_140ca4e00(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_140ca4e00

// @f4 0x140ca4e30
namespace f4m_140ca4e30 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140ca4e30(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140ca4e30

// @f4 0x140ca4e50
namespace f4m_140ca4e50 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* apManager, void* apArg);

bool FUN_140ca4e50(void* apArg)
{
	FUN_140109b50(DAT_1458cf070, apArg);
	return true;
}
}   // namespace f4m_140ca4e50

// @f4 0x140ca4ea0
namespace f4m_140ca4ea0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140ca4ea0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140ca4ea0

// @f4 0x140ca4ee0
namespace f4m_140ca4ee0 {
void FUN_1400115b0(void* apArg1);

int FUN_140ca4ee0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140ca4ee0

// @f4 0x140ca4f20
namespace f4m_140ca4f20 {
struct Form_140ca4f20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140ca4f20
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140ca4f20** form);

struct Functor_140ca4f20
{
    const uint8_t* formType;
    Collector_140ca4f20** collector;

    uint32_t operator()(Form_140ca4f20** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140ca4f20(Functor_140ca4f20* self, Form_140ca4f20** form)
{
    return (*self)(form);
}
}   // namespace f4m_140ca4f20

// @f4 0x140ca4f50
namespace f4m_140ca4f50 {
extern const void* const DAT_142d34880[];
struct DebugNameFunctor_140ca4f50 { const void* const* vtable; void* name; };
void FUN_141b22180(void* a, void* b, DebugNameFunctor_140ca4f50* functor);
void ForEachWithDebugName_140ca4f50(void* a, void* b, void* name) { DebugNameFunctor_140ca4f50 f; f.vtable = DAT_142d34880; f.name = name; FUN_141b22180(a, b, &f); }
}   // namespace f4m_140ca4f50
