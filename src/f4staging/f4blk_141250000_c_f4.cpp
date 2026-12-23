// src/f4staging/f4blk_141250000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include <string.h>

// @f4 0x14125c670
namespace f4m_14125c670 {
class AIProcess;
class NiColorA;
class PlayerCharacter;
class TESObjectCELL;
class TESKey;
struct DoorTeleportData;
struct REFR_LOCK;
struct BSExtraData;

extern const char DAT_142c59088[];
extern const char DAT_142ce28b4[];
extern const char DAT_142d85fb8[];
extern const char DAT_142d85fd8[];
extern const char DAT_142d85ff0[];
extern const char DAT_142d86020[];
extern const char DAT_142d86030[];
extern const char DAT_142d86040[];
extern const char DAT_142d86068[];
extern const char DAT_142d86088[];
extern const char DAT_142d860a0[];
extern const char DAT_142d860b0[];
extern const char DAT_142d860c0[];
extern const char DAT_142d860d0[];
extern const char DAT_142d860e0[];
extern const char DAT_142d86100[];
extern const char DAT_142d86110[];
extern const char DAT_142d86120[];
extern const char DAT_142d8612c[];
extern const char DAT_142d86138[];
extern const char DAT_142d86150[];
extern const float DAT_1438057b8;
extern SettingT<INISettingCollection> iDebugTextTopBottomOffset;
extern BSSpinLock DAT_1458d06f0;
extern PlayerCharacter* DAT_145aa4388;
extern int DAT_145adb50c;
extern unsigned int DAT_146541f68;
extern bool DAT_146578a08;

extern SettingT<GameSettingCollection>* DAT_1436d2880[];

class DebugText {
public:
    static DebugText* Instance(bool create);
    static float GetDebugTextFontHeight();
    void DeleteAllDebugText();
    int Print(const char* text, float x, float y, int alignment, int id,
              float duration, int flags, const NiColorA* color);
};

struct BSReadWriteLock {
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

struct ReadExtraDataLock {
    BSReadWriteLock* lock;
    explicit ReadExtraDataLock(BSReadWriteLock& target) : lock(&target)
    {
        lock->LockForRead();
    }
    ~ReadExtraDataLock()
    {
        if (lock)
            lock->UnlockRead();
    }
};

struct BaseExtraList {
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};
struct ExtraDataList {
    short GetCount() const;

    unsigned int refCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};
template<class T> struct BSTSmartPointer {
    T* pPtr;
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
};
struct BSExtraData {
    virtual ~BSExtraData();
    BSExtraData* next;
    unsigned short flags;
};
struct ExtraTimeLeft : BSExtraData {
    float fTime;
};
struct PromotedRefOwners : BSTArrayHeapAllocator, BSTArrayBase {};
struct ExtraPromotedRef : BSExtraData {
    PromotedRefOwners owners;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    const BSTSmartPointer<ExtraDataList>& GetExtraList() const { return spExtraList; }

    unsigned char referenceInterfaces[0x88];
    TESObjectCELL* pParentCell;
    NiPoint3 angles;
    float anglePadding;
    NiPoint3 location;
    float locationPadding;
    TESForm* baseObject;
    unsigned char referenceDataPadding[8];
    void* loadedData;
    void* inventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short refScale;
    unsigned char modelState;
    bool predestroyed;
};

struct ActorState {
    struct Vtable {
        void (*movementStateMethods[36])();
        int (*DoGetSitSleepState)(const ActorState*);
    };
    const Vtable* vtable;
    unsigned int movementFlags;
    unsigned int actionFlags;
    int GetSitSleepState() const { return vtable->DoGetSitSleepState(this); }
};
class Actor : public TESObjectREFR {
public:
    static const Actor* FromReference(const TESObjectREFR* ref)
    {
        enum { ActorForm = 0x41 };
        // Q14: Select the form address before converting it to the actor type.
        const void* actor = ref->cFormType == ActorForm ? static_cast<const void*>(ref) : 0;
        return static_cast<const Actor*>(actor);
    }

    unsigned char magicTarget[0x18];
    ActorState movementState;
    unsigned char eventInterfaces[0x1c8];
    AIProcess* pCurrentProcess;
};

class TESFullName : public BaseFormComponent {
public:
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;
    void* fullName;
};
class TESObjectCELL : public TESForm, public TESFullName {};
class TESKey : public TESForm {
public:
    unsigned char boundObjectData[0x48];
    TESFullName name;
};

struct REFR_LOCK {
    unsigned char cBaseLevel;
    TESKey* pKey;
    unsigned char cFlags;
    unsigned int uiNumTries;
};
struct RefHandle {
    unsigned int value;
};
struct DoorTeleportData {
    TESObjectCELL* pTransitionCell;
    RefHandle hLinkedDoor;
};
template<class T> class NiPointer {
public:
    T* m_pObject;
};
extern "C" bool FUN_14000ac90(const RefHandle*, NiPointer<TESObjectREFR>&);

struct ResolvedReference {
    TESObjectREFR* object;
    ResolvedReference(const RefHandle* handle, NiPointer<TESObjectREFR>& resolved)
    {
        resolved.m_pObject = 0;
        FUN_14000ac90(handle, resolved);
        object = resolved.m_pObject;
    }
    ~ResolvedReference()
    {
        if (object)
            object->BSHandleRefObject::DecRefCount();
    }
};

class BSString {
public:
    BSString() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSString()
    {
        char* buffer = pString;
        if (buffer)
            MemoryManager::Instance().Deallocate(buffer, false);
    }
    const char* c_str() const { return pString ? pString : ""; }
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};
struct PromotionDisplay {
    bool& first;
    BSString& text;
};

extern "C" {
    bool FUN_140044040(BSString*, const char*, unsigned int);
    BSExtraData* FUN_140045ee0(TESObjectREFR*, unsigned char);
    BSString& FUN_14006e150(BSString*, const char*);
    int FUN_14006e490(BSString*, const char*, ...);
    BSExtraData* FUN_140080680(const BaseExtraList*, unsigned char);
    BSExtraData* FUN_14008b830(const ExtraDataList*);
    int FUN_1400b7d40(const REFR_LOCK*, const TESObjectREFR*);
    TESObjectCELL* FUN_1400dffb0(const DoorTeleportData*);
    bool FUN_1403f4da0(const TESObjectREFR*);
    bool FUN_1403f4df0(const TESObjectREFR*);
    int FUN_1403f9150(const TESObjectREFR*);
    const char* FUN_14040bc60(const TESObjectREFR*);
    bool FUN_14047c9a0(const TESObjectREFR*);
    TESForm* FUN_14047ed20(const TESObjectREFR*);
    int FUN_14047fac0(const TESObjectREFR*);
    DoorTeleportData* FUN_14047fc20(const TESObjectREFR*);
    REFR_LOCK* FUN_14047fee0(const TESObjectREFR*);
    const RefHandle* FUN_140e75370(const AIProcess*, RefHandle*);
    unsigned int FUN_140e75750(const AIProcess*);
    bool FUN_140eb7620(const PlayerCharacter*, const TESForm*, int);
    bool FUN_141260650(const PromotedRefOwners*, const PromotionDisplay&);
}

class Console {
public:
    void DisplayRef(NiPointer<TESObjectREFR>& aspREFR);
};

// src: PC_PDB_2019 0x14125c670
void Console::DisplayRef(NiPointer<TESObjectREFR>& aspREFR)
{
    enum { FactionForm = 0x0e, TimeLeft = 0x27, PromotedRef = 0x8c };
    enum { UseDefault = 1, Activate = 2, Open = 4, OpenByDefault = 8 };

    const int lineHeight = static_cast<int>(DebugText::GetDebugTextFontHeight());
    const int top = iDebugTextTopBottomOffset.uValue.i;
    int y = top + 30;
    const float x = static_cast<float>(static_cast<int64_t>(DAT_146541f68)) * 0.5f;
    DebugText::Instance(true)->DeleteAllDebugText();

    if (aspREFR.m_pObject) {
        BSString text;
        DebugText::Instance(true)->Print("", x, static_cast<float>(top), 2, -1, -1.0f, 0, 0);

        if (DAT_146578a08) {
            NiPointer<TESObjectREFR> occupiedReference;
            NiPointer<TESObjectREFR> seatedReference;
            NiPointer<TESObjectREFR> linkedDoorReference;
            const Actor* actor = Actor::FromReference(aspREFR.m_pObject);
            if (actor && actor->pCurrentProcess) {
                RefHandle handle;
                ResolvedReference furniture(FUN_140e75370(actor->pCurrentProcess, &handle), occupiedReference);
                if (furniture.object) {
                    const unsigned int formID = furniture.object->iFormID;
                    FUN_14006e490(&text, DAT_142d85fb8, furniture.object->GetFormEditorID(), formID);
                }
                DebugText::Instance(true)->Print(text.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
            }

            if (FUN_14047ed20(aspREFR.m_pObject)) {
                TESForm* owner = FUN_14047ed20(aspREFR.m_pObject);
                const unsigned int formID = owner->iFormID;
                FUN_14006e490(&text, DAT_142d85fd8, owner->GetFormEditorID(), formID);
                DebugText::Instance(true)->Print(text.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
                if (owner->cFormType == FactionForm) {
                    PlayerCharacter* player = DAT_145aa4388;
                    const int value = FUN_14047fac0(aspREFR.m_pObject);
                    if (FUN_140eb7620(player, owner, value)) {
                        const unsigned int factionID = owner->iFormID;
                        FUN_14006e490(&text, DAT_142d85ff0, owner->GetFormEditorID(), factionID);
                        DebugText::Instance(true)->Print(text.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                        y += lineHeight;
                    }
                }
            }

            if (aspREFR.m_pObject->GetExtraList()->GetCount() != 1) {
                FUN_14006e490(&text, DAT_142d86020, aspREFR.m_pObject->GetExtraList()->GetCount());
                DebugText::Instance(true)->Print(text.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
            }

            const ExtraTimeLeft* timer;
            {
                ExtraDataList* extras = aspREFR.m_pObject->spExtraList.get();
                ReadExtraDataLock readLock(extras->ExtraRWLock);
                timer = static_cast<const ExtraTimeLeft*>(FUN_140080680(&extras->ExtraData, TimeLeft));
            }
            if (timer) {
                FUN_14006e490(&text, DAT_142d86030, timer->fTime);
                DebugText::Instance(true)->Print(text.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
            }

            const Actor* seated = static_cast<const Actor*>(aspREFR.m_pObject);
            if (Actor::FromReference(aspREFR.m_pObject) && seated->movementState.GetSitSleepState()) {
                RefHandle current;
                if (FUN_140e75370(seated->pCurrentProcess, &current)->value == 0) {
                    FUN_14006e490(&text, DAT_142d86040, FUN_140e75750(seated->pCurrentProcess));
                } else {
                    RefHandle handle;
                    ResolvedReference furniture(FUN_140e75370(seated->pCurrentProcess, &handle), seatedReference);
                    if (furniture.object) {
                        const unsigned int formID = furniture.object->iFormID;
                        const unsigned int index = FUN_140e75750(seated->pCurrentProcess);
                        FUN_14006e490(&text, DAT_142d86068, furniture.object->GetFormEditorID(), formID, index);
                        DebugText::Instance(true)->Print(text.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                        y += lineHeight;
                    }
                }
            }

            if (FUN_14047c9a0(aspREFR.m_pObject)) {
                FUN_14006e490(&text, DAT_142d86088, static_cast<int>(DAT_1438057b8 * aspREFR.m_pObject->angles.z));
                DebugText::Instance(true)->Print(text.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
            }

            if (FUN_14047fee0(aspREFR.m_pObject)) {
                REFR_LOCK* lock = FUN_14047fee0(aspREFR.m_pObject);
                const bool locked = (lock->cFlags & 1) != 0;
                const Setting& level = *DAT_1436d2880[FUN_1400b7d40(lock, aspREFR.m_pObject)];
                const char* status = locked ? DAT_142ce28b4 : DAT_142d860a0;
                FUN_14006e490(&text, DAT_142d860b0, level.uValue.str, status);
                DebugText::Instance(true)->Print(text.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
                if (lock->pKey) {
                    FUN_14006e490(&text, DAT_142d860c0, lock->pKey->name.GetFullName());
                    DebugText::Instance(true)->Print(text.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                    y += lineHeight;
                }
            }

            if (FUN_14047fc20(aspREFR.m_pObject)) {
                DoorTeleportData* teleport = FUN_14047fc20(aspREFR.m_pObject);
                TESObjectCELL* cell = FUN_1400dffb0(teleport);
                RefHandle handle = teleport->hLinkedDoor;
                ResolvedReference door(&handle, linkedDoorReference);
                const char* cellName = "Unknown";
                const char* doorName = cellName;
                if (cell && cell->GetFullName())
                    cellName = cell->GetFullName();
                else if (door.object && FUN_14008b830(door.object->spExtraList.get()))
                    cellName = DAT_142d860d0;
                if (door.object && FUN_14040bc60(door.object))
                    doorName = FUN_14040bc60(door.object);
                FUN_14006e490(&text, DAT_142d860e0, cellName, doorName);
                DebugText::Instance(true)->Print(text.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
            }

            const int action = FUN_1403f9150(aspREFR.m_pObject);
            if (action) {
                char message[256];
                strcpy_s(message, sizeof(message), DAT_142d86100);
                if (action & UseDefault)
                    strcat_s(message, sizeof(message), DAT_142d86110);
                if (action & Activate)
                    strcat_s(message, sizeof(message), DAT_142d86120);
                if (action & Open)
                    strcat_s(message, sizeof(message), DAT_142d8612c);
                if (action & OpenByDefault)
                    strcat_s(message, sizeof(message), DAT_142d86138);
                FUN_14006e490(&text, message);
                DebugText::Instance(true)->Print(text.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
            }

            if (FUN_1403f4da0(aspREFR.m_pObject) && !FUN_1403f4df0(aspREFR.m_pObject)) {
                FUN_140044040(&text, DAT_142d86150, 0);
                ExtraPromotedRef* promoted = static_cast<ExtraPromotedRef*>(FUN_140045ee0(aspREFR.m_pObject, PromotedRef));
                if (promoted && promoted->owners.size > 0) {
                    bool first = true;
                    PromotionDisplay display = {first, text};
                    DAT_1458d06f0.Lock();
                    FUN_141260650(&promoted->owners, display);
                    DAT_1458d06f0.Unlock();
                } else {
                    FUN_14006e150(&text, DAT_142c59088);
                }
                DebugText::Instance(true)->Print(text.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
            }
        }
    } else {
        DebugText::Instance(true)->Print("", x, static_cast<float>(iDebugTextTopBottomOffset.uValue.i), 2, -1, -1.0f, 0, 0);
    }

    const int lastY = y;
    for (; y < DAT_145adb50c; y += lineHeight)
        DebugText::Instance(true)->Print("", x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
    DAT_145adb50c = lastY;
}
}   // namespace f4m_14125c670
