// src/f4staging/f4blk_141460000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <functional>

// @f4 0x14146e360
namespace f4m_14146e360 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryContextScope_14146e360 {
    explicit MemoryContextScope_14146e360(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
    ~MemoryContextScope_14146e360() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

struct Set_14146e360 {
    void FUN_141470900(void* const& a_object);   // ConditionalRemoveImpl<RemoveTimerItemWithObjectFunctor>
};

namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };

namespace GameScript {
class TimerEventHandler {
public:
    void CancelAllGameTimeTimers(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject);

    uint8_t unk00[0x70];
    BSSpinLock lock;           // +0x70
    uint8_t unk78[0x18];
    Set_14146e360 gameTimeTimers;   // +0x90
};
}

// src: PC_PDB_2019 0x14146e360
// Removes every game-time timer of the object, under the lock, with the memory context set to 0x12.
void GameScript::TimerEventHandler::CancelAllGameTimeTimers(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject)
{
    if (apObject.ptr) {
        MemoryContextScope_14146e360 context(0x12);
        BSAutoLock<BSSpinLock> guard(lock);
        void* object = apObject.ptr;
        gameTimeTimers.FUN_141470900(object);
    }
}
}   // namespace f4m_14146e360

// @f4 0x14146e420
namespace f4m_14146e420 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct StrRef_146e420 {
    void* vtbl;
    const char* lit;
    uint64_t bsStr;
};

struct VObj_146e420 {
    uint8_t unk00[8];
};

struct Obj_146e420 {
    uint8_t unk00[0x18];
    VObj_146e420* vobj;
    uint8_t unk20[0x70 - 0x20];
    BSSpinLock lock;
    uint8_t sub78[0x90 - 0x78];
    uint8_t sub90[8];
};

extern uint8_t DAT_142d8dce0;
extern "C" void __fastcall FUN_14270a120(StrRef_146e420* s);
extern "C" void __fastcall FUN_141b41ca0(uint64_t* bsStr);
extern "C" void __fastcall FUN_141b41e60(uint64_t* bsStr);
extern "C" void __fastcall FUN_14270a140(StrRef_146e420* s);
extern "C" void __fastcall FUN_141470e30(void* sub, Obj_146e420** pSelf);
extern "C" void __fastcall FUN_141471240(void* sub, Obj_146e420** pSelf);

typedef void (__fastcall *V1e8_146e420)(VObj_146e420*, StrRef_146e420*, uint32_t);

void __fastcall target_14146e420(Obj_146e420* self) {
    LockGuard guard(&self->lock);
    {
        VObj_146e420* v = self->vobj;
        StrRef_146e420 s;
        FUN_14270a120(&s);
        s.vtbl = &DAT_142d8dce0;
        s.lit = "Real-time timers:";
        FUN_141b41ca0(&s.bsStr);
        void** vtbl = *reinterpret_cast<void***>(v);
        reinterpret_cast<V1e8_146e420>(vtbl[0x1e8 / 8])(v, &s, 0);
        FUN_141b41e60(&s.bsStr);
        FUN_14270a140(&s);
    }
    Obj_146e420* tmp1 = self;
    FUN_141470e30(self->sub78, &tmp1);
    {
        VObj_146e420* v = self->vobj;
        StrRef_146e420 s;
        FUN_14270a120(&s);
        s.vtbl = &DAT_142d8dce0;
        s.lit = "Game-time timers:";
        FUN_141b41ca0(&s.bsStr);
        void** vtbl = *reinterpret_cast<void***>(v);
        reinterpret_cast<V1e8_146e420>(vtbl[0x1e8 / 8])(v, &s, 0);
        FUN_141b41e60(&s.bsStr);
        FUN_14270a140(&s);
    }
    Obj_146e420* tmp2 = self;
    FUN_141471240(self->sub90, &tmp2);
}
}   // namespace f4m_14146e420

// @f4 0x14146e560
namespace f4m_14146e560 {
namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

namespace BSScript {
    class Object {
    public:
        uint32_t uiFlags;
        uint32_t pad04;
        void* pType;
        const char* sCurrentState;
        void* pLockStructure;
        uint64_t hHandle;
        uint32_t uiRefCountAndHandleLock;
        uint32_t pad2C;
    };
}

class GameVM {
public:
    uint32_t GetCurrentVMTime() const;
};

extern GameVM* DAT_1458d3308;

template <class Sig>
class BSTThreadScrapFunction : public std::function<Sig> {
};

template <class T>
struct BSTSmartPointer {
    T* pPointer;
    T* operator->() const { return pPointer; }
    operator bool() const { return pPointer != 0; }
};

namespace GameScript {
    namespace Internal {
        struct ScriptTimer {
            uint32_t unk00;
            uint32_t uiExpireTime;
            uint32_t uiTimerID;
            uint32_t pad0C;
            const BSScript::Object* pObject;
        };
    }

    struct TimerQueue {
        BSTArrayHeapAllocator alloc;
        BSTArrayBase base;

        struct const_iterator {
            const BSTSmartPointer<Internal::ScriptTimer>* p;
            const_iterator(const BSTSmartPointer<Internal::ScriptTimer>* ptr) : p(ptr) {}
            bool operator!=(const const_iterator& o) const { return p != o.p; }
            const_iterator& operator++() { ++p; return *this; }
            const BSTSmartPointer<Internal::ScriptTimer>& operator*() const { return *p; }
        };

        const_iterator begin() const {
            return const_iterator(base.size == 0 ? 0 : static_cast<const BSTSmartPointer<Internal::ScriptTimer>*>(alloc.data));
        }
        const_iterator end() const {
            return const_iterator(base.size == 0 ? 0 : static_cast<const BSTSmartPointer<Internal::ScriptTimer>*>(alloc.data) + base.size);
        }

        template <class F>
        void ForEach(F aFunctor) const {
            for (const BSTSmartPointer<Internal::ScriptTimer>& spTimer : *this) {
                if (aFunctor(spTimer) != BSContainer::kContinue)
                    break;
            }
        }
    };

    class TimerEventHandler {
    public:
        virtual ~TimerEventHandler();

        void ForEachTimer(
            const BSScript::Object& aObject,
            const BSTThreadScrapFunction<BSContainer::ForEachResult(unsigned int, float)>& aFunctor) const;

        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        mutable BSSpinLock TimerLock;
        TimerQueue Timers;
    };
}

// src: PC_PDB_2019 0x14146e560
void GameScript::TimerEventHandler::ForEachTimer(
    const BSScript::Object& aObject,
    const BSTThreadScrapFunction<BSContainer::ForEachResult(unsigned int, float)>& aFunctor) const
{
    BSAutoLock<BSSpinLock> lock(TimerLock);

    Timers.ForEach([&](const BSTSmartPointer<Internal::ScriptTimer>& spTimer) -> BSContainer::ForEachResult {
        if (spTimer && spTimer->pObject == &aObject)
        {
            float seconds = static_cast<float>(spTimer->uiExpireTime - DAT_1458d3308->GetCurrentVMTime()) * 0.001f;
            return aFunctor(spTimer->uiTimerID, seconds);
        }
        return BSContainer::kContinue;
    });
}
}   // namespace f4m_14146e560

// @f4 0x14146e680
namespace f4m_14146e680 {
namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

namespace BSScript {
    class Object {
    public:
        uint32_t uiFlags;
        uint32_t pad04;
        void* pType;
        const char* sCurrentState;
        void* pLockStructure;
        uint64_t hHandle;
        uint32_t uiRefCountAndHandleLock;
        uint32_t pad2C;
    };
}

class GameVM {
public:
    uint32_t GetCurrentVMTime() const;
    uint32_t GetCurrentVMGameTime() const;
};

extern GameVM* DAT_1458d3308;

template <class Sig>
class BSTThreadScrapFunction : public std::function<Sig> {
};

template <class T>
struct BSTSmartPointer {
    T* pPointer;
    T* operator->() const { return pPointer; }
    operator bool() const { return pPointer != 0; }
};

namespace GameScript {
    namespace Internal {
        struct ScriptTimer {
            uint32_t unk00;
            uint32_t uiExpireTime;
            uint32_t uiTimerID;
            uint32_t pad0C;
            const BSScript::Object* pObject;
        };
    }

    struct TimerQueue {
        BSTArrayHeapAllocator alloc;
        BSTArrayBase base;

        struct const_iterator {
            const BSTSmartPointer<Internal::ScriptTimer>* p;
            const_iterator(const BSTSmartPointer<Internal::ScriptTimer>* ptr) : p(ptr) {}
            bool operator!=(const const_iterator& o) const { return p != o.p; }
            const_iterator& operator++() { ++p; return *this; }
            const BSTSmartPointer<Internal::ScriptTimer>& operator*() const { return *p; }
        };

        const_iterator begin() const {
            return const_iterator(base.size == 0 ? 0 : static_cast<const BSTSmartPointer<Internal::ScriptTimer>*>(alloc.data));
        }
        const_iterator end() const {
            return const_iterator(base.size == 0 ? 0 : static_cast<const BSTSmartPointer<Internal::ScriptTimer>*>(alloc.data) + base.size);
        }

        template <class F>
        void ForEach(F aFunctor) const {
            for (const BSTSmartPointer<Internal::ScriptTimer>& spTimer : *this) {
                if (aFunctor(spTimer) != BSContainer::kContinue)
                    break;
            }
        }
    };

    class TimerEventHandler {
    public:
        virtual ~TimerEventHandler();

        void ForEachTimer(
            const BSScript::Object& aObject,
            const BSTThreadScrapFunction<BSContainer::ForEachResult(unsigned int, float)>& aFunctor) const;
        void ForEachGameTimeTimer(
            const BSScript::Object& aObject,
            const BSTThreadScrapFunction<BSContainer::ForEachResult(unsigned int, float)>& aFunctor) const;

        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        mutable BSSpinLock TimerLock;
        TimerQueue Timers;
        TimerQueue GameTimeTimers;
    };
}

// src: PC_PDB_2019 0x14146e680
void GameScript::TimerEventHandler::ForEachGameTimeTimer(
    const BSScript::Object& aObject,
    const BSTThreadScrapFunction<BSContainer::ForEachResult(unsigned int, float)>& aFunctor) const
{
    BSAutoLock<BSSpinLock> lock(TimerLock);

    GameTimeTimers.ForEach([&](const BSTSmartPointer<Internal::ScriptTimer>& spTimer) -> BSContainer::ForEachResult {
        if (spTimer && spTimer->pObject == &aObject)
        {
            float hours = static_cast<float>(spTimer->uiExpireTime - DAT_1458d3308->GetCurrentVMGameTime()) * 0.001f * 24.0f;
            return aFunctor(spTimer->uiTimerID, hours);
        }
        return BSContainer::kContinue;
    });
}
}   // namespace f4m_14146e680
