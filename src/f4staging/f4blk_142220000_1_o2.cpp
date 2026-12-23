// src/f4staging/f4blk_142220000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142221690
namespace f4m_142221690 {
struct State_142221690 {
    uint8_t unk00[0x58];
    uint32_t status;
};

struct Sub_142221690 {
    uint8_t unk00[0x60];
    void* unk60;
};

struct Context_142221690 {
    uint8_t unk00[0x08];
    uint64_t count;
    uint8_t unk10[0x108];
    Sub_142221690** items;
};

bool FUN_142220bc0(Sub_142221690* item, State_142221690* state, int zero);
bool FUN_1422231e0(State_142221690* state);

bool FUN_142221690(void* unused, State_142221690* state, Context_142221690* context)
{
    state->status = 3;
    uint64_t count = context->count;
    for (uint64_t i = 0; i < count; i++)
    {
        Sub_142221690* item = context->items[i];
        if (!FUN_142220bc0(item, state, 0))
        {
            void* flag = context->items[i]->unk60;
            if (flag != 0)
                *(uint16_t*)((uint8_t*)flag + 0x88) |= 0x20;
            return false;
        }
        if (FUN_1422231e0(state))
            return false;
    }
    return true;
}
}   // namespace f4m_142221690

// @f4 0x142221730
namespace f4m_142221730 {
namespace Scaleform {

class MemoryHeap;

// src: PC_PDB_2019 (Scaleform::ArrayStaticBuff<T, SS, SID>)
template <class T, int SS, int SID> class ArrayStaticBuff
{
public:
    uint64_t GetSize() const { return Size; }
    T& operator[](uint64_t i) { return Data[i]; }

    MemoryHeap* pHeap;     // 000
    uint64_t Size;         // 008
    uint64_t Reserved;     // 010
    T Static[SS];          // 018
    T* Data;               // 118
};

namespace GFx {

// src: PC_PDB_2019 (Scaleform::GFx::DisplayObject, reduced: the flags word at +0x88)
class DisplayObject
{
public:
    enum { Mask_ExecutionAborted = 0x20 };
    void SetExecutionAborted() { Flags |= Mask_ExecutionAborted; }

    char Unk00[0x88];
    uint16_t Flags;   // 88
};

namespace AS3 {

// src: PC_PDB_2019 (Scaleform::GFx::AS3::SPtr<T>)
template <class T> class SPtr
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace Instances {
namespace fl_display { class DisplayObject; }

namespace fl_events {

// src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl_events::Event)
class Event
{
public:
    enum { Phase_Capture = 1 };
    bool IsPropagationStopped() const;

    char Unk00[0x58];
    unsigned int Phase;   // 58
};

// src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher)
class EventDispatcher
{
protected:
    bool ExecuteCapturePhase(Event* evtObj, ArrayStaticBuff<SPtr<fl_display::DisplayObject>, 32, 2>& evtFlowArray);
    bool DispatchSingleEvent(Event* evtObj, bool capture);
};

}  // namespace fl_events

namespace fl_display {

// src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl_display::DisplayObject, reduced)
class DisplayObject : public fl_events::EventDispatcher
{
public:
    char Unk00[0x60];
    GFx::DisplayObject* pDispObj;   // 60
};

}  // namespace fl_display

namespace fl_events {

// src: PC_PDB_2019 0x142221730
bool EventDispatcher::ExecuteCapturePhase(Event* evtObj, ArrayStaticBuff<SPtr<fl_display::DisplayObject>, 32, 2>& evtFlowArray)
{
    evtObj->Phase = Event::Phase_Capture;
    for (int64_t i = (int64_t)evtFlowArray.GetSize() - 1; i >= 0; --i)
    {
        if (!evtFlowArray[i]->DispatchSingleEvent(evtObj, true))
        {
            if (evtFlowArray[i]->pDispObj)
                evtFlowArray[i]->pDispObj->SetExecutionAborted();
            return false;
        }
        if (evtObj->IsPropagationStopped())
            return false;
    }
    return true;
}

}  // namespace fl_events
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142221730

// @f4 0x1422217d0
namespace f4m_1422217d0 {
// src: PC_PDB_2019 0x1422217d0

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC;

            // A dynamically typed AS3 value: a tag at the front, the payload
            // behind it.
            class Value
            {
            public:
                // True when the value holds a reference counted object that
                // the collector has to visit.
                bool IsCollectible() const
                {
                    return (int)(Flags & 0x1f) > 10 && ((unsigned char)(Flags >> 9) & 1) == 0;
                }

                unsigned int Flags;     // +0x00
                char         m_payload[0x1c];
            };

            void ForEachChild_GC_Internal(RefCountCollector<328>* prcc, const Value& value,
                void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**));

            class Object
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                    void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

            private:
                char m_padObject[0x40];     // +0x08
            };

            namespace Instances
            {
                namespace fl_events
                {
                    class AppLifecycleEvent : public Object
                    {
                    public:
                        virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                            void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

                    private:
                        const RefCountBaseGC<328>* m_pChild48;      // +0x48
                        const RefCountBaseGC<328>* m_pChild50;      // +0x50
                        char                       m_pad58[0x08];   // +0x58
                        Value                      Status;          // +0x60
                    };
                }
            }
        }
    }
}

// Hands the object references this event owns to the collector, after the
// references of the base class.
void Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    void (*pfnForEach)(Scaleform::GFx::AS3::RefCountCollector<328>*,
        const Scaleform::GFx::AS3::RefCountBaseGC<328>**)) const
{
    Object::ForEachChild_GC(prcc, pfnForEach);

    if (m_pChild48)
        pfnForEach(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild48);

    if (m_pChild50)
        pfnForEach(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild50);

    if (Status.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, Status, pfnForEach);
}
}   // namespace f4m_1422217d0

// @f4 0x142221840
namespace f4m_142221840 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_14209d590(void);

void FUN_142221840(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  FUN_14209d590();
  if (*(int64_t *)(argument1 + 0x48) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x48));
  }
  if (*(int64_t *)(argument1 + 0x50) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x50));
  }
  return;
}
}   // namespace f4m_142221840

// @f4 0x142221890
namespace f4m_142221890 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_14209d430(void);

void FUN_142221890(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  FUN_14209d430();
  if (*(int64_t *)(argument1 + 0x50) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x50));
  }
  if (*(int64_t *)(argument1 + 0x58) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x58));
  }
  return;
}
}   // namespace f4m_142221890

// @f4 0x1422218e0
namespace f4m_1422218e0 {
struct Context_1422218e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
    void* unk48;
};

void FUN_14209d590(Context_1422218e0* context);
void FUN_1422219b0(void* list, void* a, void* b, void* c, Context_1422218e0* context, bool flag);

void FUN_1422218e0(Context_1422218e0* context, void* a, void* b)
{
    FUN_14209d590(context);

    if (context->unk48 != 0)
    {
        FUN_1422219b0(context->unk48, a, b, context->unk40, context, true);
        FUN_1422219b0((char*)context->unk48 + 8, a, b, context->unk40, context, false);
    }
}
}   // namespace f4m_1422218e0

// @f4 0x142221950
namespace f4m_142221950 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <unsigned int N>
class RefCountBaseGC;

template <unsigned int N>
class RefCountCollector;

typedef void (*ForEachChildGCCallback)(RefCountCollector<328>*, const RefCountBaseGC<328>**);

class Object
{
public:
    virtual ~Object();
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, ForEachChildGCCallback op) const;
};

namespace Instances {
namespace fl_events {

class FocusEvent : public Object
{
public:
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, ForEachChildGCCallback op) const;
};

}
}
}
}
}

// src: PC_PDB_2019 0x142221950
void Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328>* prcc, void (*op)(Scaleform::GFx::AS3::RefCountCollector<328>*, Scaleform::GFx::AS3::RefCountBaseGC<328> const**)) const
{
    Scaleform::GFx::AS3::Object::ForEachChild_GC(prcc, op);

    if (*(void**)((uint8_t*)this + 0x48) != 0) {
        op(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)((uint8_t*)this + 0x48));
    }

    if (*(void**)((uint8_t*)this + 0x50) != 0) {
        op(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)((uint8_t*)this + 0x50));
    }

    if (*(void**)((uint8_t*)this + 0x68) != 0) {
        op(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)((uint8_t*)this + 0x68));
    }
}
}   // namespace f4m_142221950

// @f4 0x1422219b0
namespace f4m_1422219b0 {
namespace Scaleform { namespace GFx {
class ASString { public: void *pNode; };
namespace AS3 {
template<int> class RefCountCollector;
template<int> class RefCountBaseGC;
typedef RefCountCollector<328> Collector;
typedef void (*ChildOp)(Collector *, const RefCountBaseGC<328> **);
class VM {
public:
    void *pVTable;
    bool Initialized, InDestructor;
};
class Value {
public:
    unsigned long Flags;
    void *Bonus;
    unsigned __int64 value[2];
    bool IsValidWeakRef() const;
};
void ForEachChild_GC_Internal(Collector *, const Value &, ChildOp);
inline void ForEachChild_GC(Collector *prcc, const Value &value, ChildOp op) {
    enum { KindMask = 31 };
    unsigned long flags = value.Flags;
    if (static_cast<int>(flags & KindMask) > 10 && !(static_cast<unsigned char>(flags >> 9) & 1))
        ForEachChild_GC_Internal(prcc, value, op);
}
namespace Instances { namespace fl_events {
class EventDispatcher {
public:
    struct Listener { unsigned Priority; Value mFunction; };
    struct ListenerArray {
        Listener *Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };
    class ListenersHash {
    public:
        struct Entry { __int64 NextInChain; ASString Key; ListenerArray *Value; };
        struct Table { unsigned __int64 EntryCount, SizeMask; Entry Entries[1]; };
        Table *pTable;
        struct ConstIterator {
            const ListenersHash *pHash;
            __int64 Index;
            ConstIterator(const ListenersHash *hash, __int64 index) : pHash(hash), Index(index) {}
            bool IsEnd() const { return !pHash || !pHash->pTable || Index > (__int64)pHash->pTable->SizeMask; }
            const Entry &operator*() const { return pHash->pTable->Entries[Index]; }
            void operator++() {
                const Table *table = pHash->pTable;
                if (Index <= (__int64)table->SizeMask) { ++Index; while ((unsigned __int64)Index <= table->SizeMask && table->Entries[Index].NextInChain == -2) ++Index; }
            }
        };
        struct Iterator : ConstIterator { Iterator(const ConstIterator &it) : ConstIterator(it) {} };
        ConstIterator Begin() const {
            if (!pTable) return ConstIterator(0,0);
            unsigned __int64 i=0;
            while (i <= pTable->SizeMask && pTable->Entries[i].NextInChain == -2) ++i;
            return ConstIterator(this,i);
        }
        void ForEachChild_GC(Collector *, ChildOp, const VM &, const EventDispatcher &, bool) const;
    };
protected:
    void OnRemoveEventListener(const ASString &, bool, unsigned __int64);
};
extern void FUN_142224b70(EventDispatcher::ListenerArray *, unsigned __int64);

// src: PC_PDB_2019 0x1422219b0
void EventDispatcher::ListenersHash::ForEachChild_GC(Collector *prcc, ChildOp op, const VM &vm, const EventDispatcher &ed, bool useCapture) const {
    for (Iterator it = Begin(); !it.IsEnd(); ++it) {
        ListenerArray *listeners = (*it).Value;
        if (!listeners) continue;
        if (vm.InDestructor) {
            for (unsigned __int64 i = 0, size = listeners->Size; i < size; ++i) {
                const Value &v = listeners->Data[i].mFunction;
                if (v.IsValidWeakRef()) AS3::ForEachChild_GC(prcc,v,op);
            }
        } else {
            for (unsigned __int64 i = 0, size = listeners->Size; i < size;) {
                const Value &v = listeners->Data[i].mFunction;
                if (v.IsValidWeakRef()) {
                    AS3::ForEachChild_GC(prcc,v,op);
                    ++i;
                } else {
                    FUN_142224b70(listeners,i);
                    const_cast<EventDispatcher &>(ed).OnRemoveEventListener((*it).Key,useCapture,--size);
                }
            }
        }
    }
}
} } } } }
}   // namespace f4m_1422219b0

// @f4 0x142221c00
namespace f4m_142221c00 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk00, unk08, unk10, unk18;
public:
    uint32_t RefCount;   // 20
};
template <int Stat> class RefCountCollector;
typedef void (*GcOp)(RefCountCollector<328>* prcc, const RefCountBaseGC<328>** pchild);
class Object : public RefCountBaseGC<328> {
public:
    virtual ~Object();
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const;
};
template <class T> class Pickable { public: Pickable(T* p) : pV(p) {} T* GetPtr() const { return pV; } T* pV; };
template <class T>
class SPtr {
public:
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() { Release(); }
    SPtr& operator=(const Pickable<T>& v) {
        if (v.GetPtr() != pObject) {
            Release();
            pObject = v.GetPtr();
        }
        return *this;
    }
    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* pObject;
private:
    void Release() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
};
template <class T>
inline void ForEachChild_GC(RefCountCollector<328>* prcc, const SPtr<T>& v, GcOp op) {
    if (v.GetPtr())
        (*op)(prcc, const_cast<const RefCountBaseGC<328>**>(reinterpret_cast<RefCountBaseGC<328>* const*>(&v.pObject)));
}
class InteractiveObjectAS : public Object {};
namespace Instances { namespace fl_events {
class MouseEvent : public Object {
protected:
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const;
public:
    uint8_t m_eventData[0x48 - sizeof(Object)];
    SPtr<InteractiveObjectAS> RelatedObj;   // 48
    SPtr<InteractiveObjectAS> Target;       // 50
    uint64_t unk58;
    uint64_t unk60;
    SPtr<InteractiveObjectAS> CurrentTarget;   // 68
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142221c00
void Instances::fl_events::MouseEvent::ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const {
    Object::ForEachChild_GC(prcc, op);
    AS3::ForEachChild_GC(prcc, RelatedObj, op);
    AS3::ForEachChild_GC(prcc, Target, op);
    AS3::ForEachChild_GC(prcc, CurrentTarget, op);
}
}   // namespace f4m_142221c00

// @f4 0x142221c60
namespace f4m_142221c60 {
// src: PC_PDB_2019 0x142221c60

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC;

            // A dynamically typed AS3 value: a tag at the front, the payload
            // behind it.
            class Value
            {
            public:
                // True when the value holds a reference counted object that
                // the collector has to visit.
                bool IsCollectible() const
                {
                    return (int)(Flags & 0x1f) > 10 && ((unsigned char)(Flags >> 9) & 1) == 0;
                }

                unsigned int Flags;     // +0x00
                char         m_payload[0x1c];
            };

            void ForEachChild_GC_Internal(RefCountCollector<328>* prcc, const Value& value,
                void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**));

            class Object
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                    void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

            private:
                char m_padObject[0x40];     // +0x08
            };

            namespace Instances
            {
                namespace fl_events
                {
                    class StageOrientationEvent : public Object
                    {
                    public:
                        virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                            void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

                    private:
                        const RefCountBaseGC<328>* m_pChild48;          // +0x48
                        const RefCountBaseGC<328>* m_pChild50;          // +0x50
                        char                       m_pad58[0x08];       // +0x58
                        Value                      BeforeOrientation;   // +0x60
                        Value                      AfterOrientation;    // +0x80
                    };
                }
            }
        }
    }
}

// Hands the object references this event owns to the collector, after the
// references of the base class.
void Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    void (*pfnForEach)(Scaleform::GFx::AS3::RefCountCollector<328>*,
        const Scaleform::GFx::AS3::RefCountBaseGC<328>**)) const
{
    Object::ForEachChild_GC(prcc, pfnForEach);

    if (m_pChild48)
        pfnForEach(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild48);

    if (m_pChild50)
        pfnForEach(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild50);

    if (BeforeOrientation.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, BeforeOrientation, pfnForEach);

    if (AfterOrientation.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, AfterOrientation, pfnForEach);
}
}   // namespace f4m_142221c60

// @f4 0x142221d00
namespace f4m_142221d00 {
// src: PC_PDB_2019 0x142221d00

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC;

            class Object
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                    void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

            private:
                char m_padObject[0x40];     // +0x08
            };

            namespace Instances
            {
                namespace fl_events
                {
                    class TouchEvent : public Object
                    {
                    public:
                        virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                            void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

                    private:
                        const RefCountBaseGC<328>* m_pChild48;   // +0x48
                        const RefCountBaseGC<328>* m_pChild50;   // +0x50
                        char                       m_pad58[0x10]; // +0x58
                        const RefCountBaseGC<328>* m_pChild68;   // +0x68
                    };
                }
            }
        }
    }
}

// Hands the object references this event owns to the collector, after the
// references of the base class.
void Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    void (*pfnForEach)(Scaleform::GFx::AS3::RefCountCollector<328>*,
        const Scaleform::GFx::AS3::RefCountBaseGC<328>**)) const
{
    Object::ForEachChild_GC(prcc, pfnForEach);

    if (m_pChild48)
        pfnForEach(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild48);

    if (m_pChild50)
        pfnForEach(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild50);

    if (m_pChild68)
        pfnForEach(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild68);
}
}   // namespace f4m_142221d00

// @f4 0x142221d60
namespace f4m_142221d60 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    uint8_t unknown000[0x18];
    uint32_t refCount;
    void ReleaseNode();
};

}}

struct Object
{
    int64_t NextInChain;
    Scaleform::GFx::ASStringNode* Value;
    uint8_t unknown010[0x8];
};

void FUN_142221d60(Object* object)
{
    Scaleform::GFx::ASStringNode* node = object->Value;
    if (--node->refCount == 0)
        node->ReleaseNode();
    object->NextInChain = -2;
}
}   // namespace f4m_142221d60

// @f4 0x142221d90
namespace f4m_142221d90 {
struct StringNode {
    void* unk00;
    void* unk08;
    void* unk10;
    unsigned long unk18;
    unsigned long m_hash; // hash value of the string
};

struct Ptr {
    StringNode* pObject;
};

struct HashHeader {
    void* unk00;
    unsigned long long m_mask;
    void* unk10;
};

struct HashNode {
    void* unk00;
    unsigned long m_value;
    unsigned long unk0c;
    void* unk10;
};

struct HashData {
    HashHeader m_header;
    HashNode m_nodes[1];
};

struct HashOwner {
    HashData* mHash;
};

long long FUN_142215a90(HashOwner* self, const Ptr* key, unsigned long long hashValue);

// src: PC_PDB_2019 0x142221d90
const unsigned long* FUN_142221d90(const HashOwner* self, const Ptr* key)
{
    HashData* hash = self->mHash;
    if (hash) {
        unsigned long long hashValue = key->pObject->m_hash & hash->m_header.m_mask;
        long long index = FUN_142215a90((HashOwner*)self, key, hashValue);
        if (index >= 0) {
            HashNode* node = hash->m_nodes + index;
            if (node)
                return &node->m_value;
        }
    }
    return 0;
}
}   // namespace f4m_142221d90

// @f4 0x142221e20
namespace f4m_142221e20 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x370];
    void* m370; // +0x370
};


void* FUN_142221e20(Object* apArg1)
{
    return apArg1->m28->m80->m370;
}
}   // namespace f4m_142221e20

// @f4 0x142221e40
namespace f4m_142221e40 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x308];
    void* m308; // +0x308
};


void* FUN_142221e40(Object* apArg1)
{
    return apArg1->m28->m80->m308;
}
}   // namespace f4m_142221e40

// @f4 0x142221e60
namespace f4m_142221e60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x338];
    void* m338; // +0x338
};


void* FUN_142221e60(Object* apArg1)
{
    return apArg1->m28->m80->m338;
}
}   // namespace f4m_142221e60

// @f4 0x142221e80
namespace f4m_142221e80 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_142221e80();
};

int BGSActionData::FUN_142221e80() {
    return 0;
}
}   // namespace f4m_142221e80

// @f4 0x142221e90
namespace f4m_142221e90 {
struct NetStatusEventDispatcher_142221f10;
struct Object_142221f10;

extern char DAT_142ed38b0[];

struct Object2_142221e90 {
    const char* data;
    uint64_t length;
};

struct Object_142221e90 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

struct Inner_142221e90 {
    uint64_t unk00;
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
    uint64_t unk70;
    uint64_t unk78;
    void* unk80;
};

struct Target_142221e90 {
    uint64_t unk00;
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    void* unk1a0;
};
void FUN_1420a2ef0(NetStatusEventDispatcher_142221f10*,Object_142221f10*,void*);

void FUN_142221e90(Object_142221e90* object)
{
    Object2_142221e90 name;
    name.data = DAT_142ed38b0;
    name.length = 0x19;

    Inner_142221e90* inner = (Inner_142221e90*)object->unk28;
    Target_142221e90* target = (Target_142221e90*)inner->unk80;
    FUN_1420a2ef0((NetStatusEventDispatcher_142221f10*)target, (Object_142221f10*)&name, target->unk1a0);
}
}   // namespace f4m_142221e90

// @f4 0x142221ed0
namespace f4m_142221ed0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x320];
    void* m320; // +0x320
};


void* FUN_142221ed0(Object* apArg1)
{
    return apArg1->m28->m80->m320;
}
}   // namespace f4m_142221ed0

// @f4 0x142221ef0
namespace f4m_142221ef0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x310];
    void* m310; // +0x310
};


void* FUN_142221ef0(Object* apArg1)
{
    return apArg1->m28->m80->m310;
}
}   // namespace f4m_142221ef0

// @f4 0x142221f10
namespace f4m_142221f10 {
struct Object_142221f10 {
    const char* data;
    uint64_t length;
};

struct NetStatusEventTarget_142221f10 {
    uint64_t unk00;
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
    uint64_t unk70;
    uint64_t unk78;
    void* unk80;
};

struct NetStatusEventOwner_142221f10 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    NetStatusEventTarget_142221f10* target;
};

struct NetStatusEventDispatcher_142221f10 {
    uint64_t unk00;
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    void* unk1a0;
};

void FUN_1420a2ef0(NetStatusEventDispatcher_142221f10* dispatcher, Object_142221f10* type, void* target);

void FUN_142221f10(NetStatusEventOwner_142221f10* owner)
{
    Object_142221f10 type;
    type.data = "flash.events.NetStatusEvent";
    type.length = 0x1b;

    NetStatusEventTarget_142221f10* target = owner->target;
    NetStatusEventDispatcher_142221f10* dispatcher = (NetStatusEventDispatcher_142221f10*)target->unk80;
    FUN_1420a2ef0(dispatcher, &type, dispatcher->unk1a0);
}
}   // namespace f4m_142221f10

// @f4 0x142221f50
namespace f4m_142221f50 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_142221f50();
};

int BGSActionData::FUN_142221f50() {
    return 0;
}
}   // namespace f4m_142221f50

// @f4 0x142221f60
namespace f4m_142221f60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x360];
    void* m360; // +0x360
};


void* FUN_142221f60(Object* apArg1)
{
    return apArg1->m28->m80->m360;
}
}   // namespace f4m_142221f60

// @f4 0x142221f80
namespace f4m_142221f80 {
struct FUN_142221f80_struct368
{
    uint8_t unknown000[0x368];
    uint64_t field368;
};

struct FUN_142221f80_struct80
{
    uint8_t unknown000[0x80];
    FUN_142221f80_struct368* field80;
};

struct FUN_142221f80_struct28
{
    uint8_t unknown000[0x28];
    FUN_142221f80_struct80* field28;
};

uint64_t FUN_142221f80(FUN_142221f80_struct28* object)
{
    return object->field28->field80->field368;
}
}   // namespace f4m_142221f80

// @f4 0x142221fa0
namespace f4m_142221fa0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x348];
    void* m348; // +0x348
};


void* FUN_142221fa0(Object* apArg1)
{
    return apArg1->m28->m80->m348;
}
}   // namespace f4m_142221fa0

// @f4 0x142221fc0
namespace f4m_142221fc0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x348];
    void* m348; // +0x348
};


void* FUN_142221fc0(Object* apArg1)
{
    return apArg1->m28->m80->m348;
}
}   // namespace f4m_142221fc0

// @f4 0x142221fe0
namespace f4m_142221fe0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x358];
    void* m358; // +0x358
};


void* FUN_142221fe0(Object* apArg1)
{
    return apArg1->m28->m80->m358;
}
}   // namespace f4m_142221fe0
