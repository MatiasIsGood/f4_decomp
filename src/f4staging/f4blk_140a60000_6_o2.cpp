// src/f4staging/f4blk_140a60000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <new>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x140a66a70
namespace f4m_140a66a70 {
// src: reasoned name. What is matched: a required flag at +0xc.
struct MatchedValue {
    char unk00[0xc];
    bool required;  // 0C
};

bool FUN_140ae5790(const void* key, const MatchedValue* value);  // compares the key with the value

// src: reasoned name. An object with a key at +0x230 and a has-key flag at +0x240.
struct KeyedMatcher {
    char unk000[0x230];
    char key[0x10];   // 230
    bool hasKey;      // 240
};

// src: reasoned name. True when the value is not required, or the matcher has a key equal to it.
bool FUN_140a66a70(KeyedMatcher* matcher, const MatchedValue* value)
{
    return !value->required || (matcher->hasKey && FUN_140ae5790(matcher->key, value));
}
}   // namespace f4m_140a66a70

// @f4 0x140a66ab0
namespace f4m_140a66ab0 {
struct XPChangeData {
    XPChangeData(unsigned level, float previousExperience, float experienceDelta, bool syncWithNotification);

    unsigned level;
    float previousExperience;
    float experienceDelta;
    bool syncWithNotification;
};

struct ExperienceModelData {
    explicit ExperienceModelData(const XPChangeData& change);

    XPChangeData change;
    float currentExperience;
    float levelExperience;
    float nextLevelExperience;
    float levelExperienceDelta;
    float previousProgress;
    float currentProgress;
};

struct BSTObjectArenaHeapAlloc {};

template <class T, class Allocator, unsigned PageSize> class BSTObjectArena : public Allocator {
    struct Page {
        T items[PageSize];
        Page* next;
    };

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* write;
    T* read;
    uint32_t count;

public:
    T& Front() { return *read; }
    uint32_t size() const { return count; }

    void PopFront()
    {
        ++read;
        if (read >= head->items + PageSize) {
            Page* next = head->next;
            if (head == tail) {
                tailLink = &head;
                write = nullptr;
                read = nullptr;
                tail = nullptr;
            } else {
                read = next->items;
            }
            head->next = freePages;
            Page* page = head;
            head = next;
            freePages = page;
        }
        --count;
    }
};

extern SettingT<INISettingCollection> uXPNormalDelay;
extern SettingT<INISettingCollection> uXPLevelUpDelay;

struct NotificationTimer {
    explicit NotificationTimer(unsigned delay)
        : remaining(static_cast<float>(delay) * 0.001f), duration(remaining)
    {
    }

    float remaining;
    float duration;
};

template <class T> struct BSTOptional {
    T value;
    bool hasValue;

    template <class A> void Emplace(A argument)
    {
        hasValue = true;
        new (&value) T(argument);
    }
};

struct ExperienceMeterDisplayData {
    unsigned level;
    float progress;
    bool isLevelUp;
    bool isVisible;
};

class ExperienceMeterDisplayEvent;

template <class Event> class BSTValueEventSource {
public:
    virtual ~BSTValueEventSource();
    BSTOptional<ExperienceMeterDisplayData> current;
};

class HUDNotificationsModel {
    void OnExperienceRollupComplete();
    bool CanDisplayXPChange(const ExperienceModelData& experience) const;
    void OnNextExperienceDisplayed(bool merged);

    unsigned char notificationState[0x1d0];
    BSTObjectArena<ExperienceModelData, BSTObjectArenaHeapAlloc, 32> experienceQueue;
    BSSpinLock experienceQueueLock;
    BSTValueEventSource<ExperienceMeterDisplayEvent> experienceMeterDisplay;
    BSSpinLock experienceDisplayLock;
    BSTOptional<XPChangeData> syncedExperience;
    BSTOptional<NotificationTimer> experienceDisplayTimer;
};

// src: PC_PDB_2019 0x140a66ab0
void HUDNotificationsModel::OnExperienceRollupComplete()
{
    const ExperienceModelData completed = experienceQueue.Front();
    experienceQueue.PopFront();
    const XPChangeData& change = completed.change;
    if (!experienceQueue.size()) {
        const unsigned delay = !(experienceMeterDisplay.current.value.progress < 1.0f)
                                   ? uXPLevelUpDelay.uValue.u
                                   : uXPNormalDelay.uValue.u;
        experienceDisplayTimer.Emplace(delay);
    } else {
        ExperienceModelData& next = experienceQueue.Front();
        if (experienceMeterDisplay.current.value.progress < 1.0f &&
            change.level == next.change.level) {
            if (!change.syncWithNotification && CanDisplayXPChange(next)) {
                next.change.previousExperience = change.previousExperience;
                next.previousProgress = completed.previousProgress;
                next.change.experienceDelta += change.experienceDelta;
                OnNextExperienceDisplayed(true);
                return;
            }
            experienceDisplayTimer.Emplace(uXPNormalDelay.uValue.u);
        } else {
            experienceDisplayTimer.Emplace(uXPLevelUpDelay.uValue.u);
        }
    }
}
}   // namespace f4m_140a66ab0

// @f4 0x140a66c90
namespace f4m_140a66c90 {
struct TimedObject {
    uint8_t unk000[0x250];
    float timer250;      
    float timer254;      
    uint8_t flag258;     
    uint8_t unk259[0x270 - 0x259];
    uint64_t counter270; 
    uint8_t flag278;     
};

extern uint8_t DAT_14376bf70;
extern uint32_t DAT_14376bf88;
extern uint64_t DAT_145b5b6d8;
extern float DAT_142c4b194;

void FUN_140a66c90(TimedObject* object, bool force)
{
    if (force) {
        if (DAT_14376bf70 != 0) {
            if (object->flag278 != 0) {
                uint64_t counter = object->counter270;
                if (DAT_145b5b6d8 < counter)
                    return;
            }
        } else {
            return;
        }
    }
    if (object->flag258 == 0 || object->timer250 <= 0.0f) {
        uint32_t ticks = DAT_14376bf88;
        object->flag258 = 1;
        float seconds = (float)(int64_t)ticks * DAT_142c4b194;
        object->timer250 = seconds;
        object->timer254 = seconds;
    }
}
}   // namespace f4m_140a66c90

// @f4 0x140a66d00
namespace f4m_140a66d00 {
extern float DAT_142c4b194;

struct Target_140a66d00
{
    uint8_t unk00[0x230];
    float a;             
    float b;             
    float c;             
    float d;             
    uint8_t initialized; 
    uint8_t unk241[0x25c - 0x241];
    float e;             
    float f;             
    uint8_t flag;        
};

void FUN_140a66d00(Target_140a66d00* self, const float* values, unsigned int milliseconds)
{
    self->a = values[0];
    self->b = values[1];
    self->c = values[2];
    self->d = values[3];

    if (!self->initialized)
        self->initialized = 1;

    self->flag = 1;
    float seconds = (float)(int64_t)milliseconds * DAT_142c4b194;
    self->e = seconds;
    self->f = seconds;
}
}   // namespace f4m_140a66d00

// @f4 0x140a66ec0
namespace f4m_140a66ec0 {
extern "C" void FUN_1400244d0(BSSpinLock* self, uint32_t a);
extern "C" bool FUN_140a66e30(void* self);
extern "C" bool FUN_140ae5790(void* self, void* a);

struct Lock_140a66ec0 {
    uint32_t owningThread;
    volatile long lockCount;
};

struct Cls_140a66ec0 {
    uint8_t unk00[0x1f8];
    void* unk_1f8;
    uint32_t unk200;
    uint8_t unk204[4];
    Lock_140a66ec0 lock208;
};

extern "C" bool FUN_140a66ec0(Cls_140a66ec0* self, void* arg)
{
    Lock_140a66ec0* lock = &self->lock208;
    FUN_1400244d0(reinterpret_cast<BSSpinLock*>(lock), 0);
    bool result;
    if (!FUN_140a66e30(self) && self->unk200 != 0 && FUN_140ae5790(self->unk_1f8, arg)) {
        result = true;
    } else {
        result = false;
    }
    if (lock != nullptr) {
        long old = lock->lockCount;
        long val = old - 1;
        if (val == 0) {
            lock->owningThread = static_cast<uint32_t>(val);
            _mm_mfence();
            _InterlockedCompareExchange(&lock->lockCount, val, old);
        } else {
            _InterlockedDecrement(&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140a66ec0

// @f4 0x140a66f60
namespace f4m_140a66f60 {
// src: reasoned name. The handle checked for validity.
class CheckedHandle {
public:
    bool FUN_140ae5790();
};

// src: reasoned name. An owner with a handle at +0x1f8 and a 32-bit count at +0x200.
class HandleOwner {
public:
    bool FUN_140a66f60() const;

    char unk000[0x1f8];
    CheckedHandle* handle;  // 1f8
    uint32_t count;         // 200
};

// Whether there is something and the handle is valid.
bool HandleOwner::FUN_140a66f60() const
{
    return count && handle->FUN_140ae5790();
}
}   // namespace f4m_140a66f60
