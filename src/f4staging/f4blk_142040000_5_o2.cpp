// src/f4staging/f4blk_142040000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1420450e0
namespace f4m_1420450e0 {
struct Arg1;
class Type1_0;
struct Arg2;

struct Arg1
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
};

struct Arg2
{
	unsigned char u0;
};



unsigned int FUN_1420450e0(void*, Arg1* apArg1, Arg2* apArg2)
{
	apArg1->p0->V12();
	apArg2->u0 = 1;
	return 1;
}
}   // namespace f4m_1420450e0

// @f4 0x142045110
namespace f4m_142045110 {
struct VirtualObject {
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
};

struct ObjectHandle {
    VirtualObject* object;
};

int FUN_142045110(ObjectHandle* handle, bool* result) {
    VirtualObject* object = handle->object;
    object->Slot12();
    *result = true;
    return 1;
}
}   // namespace f4m_142045110

// @f4 0x142045150
namespace f4m_142045150 {
struct ValueData
{
    uint8_t unknown000[0x64];
    uint8_t unknown064;
};

int FUN_142045150(ValueData** firstObject, ValueData** secondObject)
{
    int result = 0;
    uint8_t firstValue = (*firstObject)->unknown064;
    uint8_t secondValue = (*secondObject)->unknown064;
    if (firstValue > secondValue)
        return 1;
    if (secondValue > firstValue)
        result = -1;
    return result;
}
}   // namespace f4m_142045150

// @f4 0x142045180
namespace f4m_142045180 {
namespace Scaleform
{
    // src: PC_PDB_2019, menu array element type
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        class Movie;

        // src: modding community, Scaleform value layout
        class Value
        {
            class ObjectInterface;
            ObjectInterface* objectInterface;
            uint32_t type;
            union
            {
                bool boolean;
                int32_t integer;
                uint32_t unsignedInteger;
                double number;
                const char* string;
                void* object;
            } value;
            uintptr_t dataAux;
        };
    }
}

// src: RTTI, first base of IMenu
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();

private:
    uint32_t refCount;
};

// src: RTTI, second base of IMenu
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

private:
    bool inputEventHandlingEnabled;
};

// src: modding community, menu layout and depth priority
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    Scaleform::GFx::Value menuObj;
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;
    BSFixedString customRendererName;
    BSFixedString menuName;
    uint32_t menuFlags;
    uint32_t menuAdvanceCount;
    uint32_t inputContext;
    uint8_t depthPriority;
};

namespace
{
    typedef Scaleform::Ptr<IMenu> MenuPtr;

    // src: PC_PDB_2019 0x142045150
    inline int MenuStackCompare(const MenuPtr& lhs, const MenuPtr& rhs)
    {
        if (lhs->depthPriority > rhs->depthPriority)
            return 1;
        if (lhs->depthPriority < rhs->depthPriority)
            return -1;
        return 0;
    }

    // src: PC_PDB_2019 0x142045180
    void BubbleSortMenus(BSTArray<MenuPtr, BSTArrayHeapAllocator>& arArray)
    {
        uint32_t count = arArray.size;
        if (count > 1)
        {
            for (uint32_t first = 0; first < count - 1; ++first)
            {
                for (uint32_t index = first; index < count - 1; ++index)
                {
                    if (MenuStackCompare(static_cast<MenuPtr*>(arArray.data)[index],
                                         static_cast<MenuPtr*>(arArray.data)[index + 1]) > 0)
                    {
                        // Q14: Exchange the pointer slots through their first members.
                        IMenu** current = reinterpret_cast<IMenu**>(&static_cast<MenuPtr*>(arArray.data)[index]);
                        IMenu** next = reinterpret_cast<IMenu**>(&static_cast<MenuPtr*>(arArray.data)[index + 1]);
                        IMenu* previous = *current;
                        *current = *next;
                        *next = previous;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142045180

// @f4 0x142045240
namespace f4m_142045240 {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);

uint64_t FUN_142045240(uint64_t *argument1,int64_t *argument2)



{

  if (argument2[10] == *(int64_t *)*argument1) {

    *(uint8_t *)argument1[1] = 1;

  }

  (*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x48)))((uint64_t)(argument2), (uint64_t)(*argument1), (uint64_t)(*(uint8_t *)argument1[1]));

  return 1;

}
}   // namespace f4m_142045240

// @f4 0x142045280
namespace f4m_142045280 {
extern "C" {
    typedef void (*VFn_142045280)();
}

struct TargetObject_142045280 {
    uint8_t unk00[0x10];
    VFn_142045280 callback;
};

int32_t FUN_142045280(void* param_rcx, void* param_rdx, TargetObject_142045280* self) {
    if (self->callback != nullptr) {
        self->callback();
    }

    return 1;
}
}   // namespace f4m_142045280

// @f4 0x1420452a0
namespace f4m_1420452a0 {
extern "C" {
    typedef void (*VFn_1420452a0)();
}

struct TargetObject {
    uint8_t unk00[0x10];
    VFn_1420452a0 func;
};

int32_t FUN_1420452a0(void* param_rcx, TargetObject* self) {
    if (self->func != nullptr) {
        self->func();
    }

    return 1;
}
}   // namespace f4m_1420452a0

// @f4 0x1420452d0
namespace f4m_1420452d0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual unsigned char vf7(int, void*);
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

extern Object2* DAT_1458de410;
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* FUN_141b41d40(void*, void*);
void* FUN_14204d910(void*);
void* FUN_14204d990(void*);
void* FUN_14210f450(void*, int);
unsigned char FUN_14210f680(void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

int FUN_1420452d0(void* apArg1, Object* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    unsigned char result3 = apArg2->vf7(2, DAT_1458d4170);
    if (result3 != 0)
    {
        FUN_14204d910(DAT_1458de410->m18);
        unsigned char result5 = FUN_14210f680(apArg2);
        FUN_14210f450(apArg2, result5);
        FUN_14204d990(DAT_1458de410->m18);
    }
    return 1;
}
}   // namespace f4m_1420452d0

// @f4 0x1420453b0
namespace f4m_1420453b0 {
struct Item_1420453b0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual bool Matches(int kind, void* key); // slot 7
};

// A search functor: sets *found when an item matches the key; returns true to keep searching.
struct Finder_1420453b0
{
    bool FUN_1420453b0(Item_1420453b0* item);

    bool* found; // 0x00
    void* key;   // 0x08
};

bool Finder_1420453b0::FUN_1420453b0(Item_1420453b0* item)
{
    if (item->Matches(3, key))
    {
        *found = true;
    }
    return *found == false;
}
}   // namespace f4m_1420453b0

// @f4 0x142045410
namespace f4m_142045410 {
class DispatchInterface142045410_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke(uint32_t, uint64_t) = 0;
};
uint64_t FUN_14210f680(uint64_t);

bool FUN_142045410(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t callResult311 = reinterpret_cast<DispatchInterface142045410_1f*>(arg2)->Invoke(4, value131);
    if (!(static_cast<uint8_t>(callResult311) == 0)) {
        const uint64_t callResult411 = FUN_14210f680(arg2);
        if (!(static_cast<uint8_t>(callResult411) == 0)) {
            const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg1);
            *reinterpret_cast<uint8_t*>(value501) = 1;
        }
    }
    const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value661 = *reinterpret_cast<const uint8_t*>(value561);
    return value661 == static_cast<uint8_t>(0);
}
}   // namespace f4m_142045410

// @f4 0x142045490
namespace f4m_142045490 {
struct Cls_142045490 {
    uint8_t* unk00;
    void* unk08;
};

extern "C" int FUN_142045490(Cls_142045490* self, void* obj)
{
    void** vtable = *reinterpret_cast<void***>(obj);
    void* r8 = self->unk08;
    typedef bool (*Fn38)(void*, int, void*);
    bool ok = reinterpret_cast<Fn38>(vtable[7])(obj, 3, r8);
    if (ok) {
        *self->unk00 = 1;
        void** vt2 = *reinterpret_cast<void***>(obj);
        typedef void (*Fn88)(void*, void*);
        reinterpret_cast<Fn88>(vt2[17])(obj, self->unk08);
    }
    return 1;
}
}   // namespace f4m_142045490

// @f4 0x142045510
namespace f4m_142045510 {
class VisitedNode
{
public:
    virtual ~VisitedNode();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual bool Matches(uint32_t type, void* context);
};

struct NodeLock
{
    uint8_t unk00[0x18];
    void* lock;
};

extern NodeLock* DAT_1458de410;

bool FUN_14210f680(VisitedNode* node);
void FUN_14210f450(VisitedNode* node, bool enable);
void FUN_14204d910(void* lock);
void FUN_14204d990(void* lock);

struct NodeStateVisitor
{
    bool* anyActive;
    bool* enable;
    void* context;

    int FUN_142045510(VisitedNode* node);
};

int NodeStateVisitor::FUN_142045510(VisitedNode* node)
{
    if (node->Matches(4, context))
    {
        bool active = FUN_14210f680(node);
        if (active)
            *anyActive = true;
        FUN_14204d910(DAT_1458de410->lock);
        FUN_14210f450(node, *enable && active);
        FUN_14204d990(DAT_1458de410->lock);
    }
    return 1;
}
}   // namespace f4m_142045510

// @f4 0x1420455b0
namespace f4m_1420455b0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void* vf5();
    virtual void vf6();
    virtual unsigned char vf7(int, void*);
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* FUN_141b41d40(void*, void*);
unsigned char FUN_14210f680(void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

int FUN_1420455b0(void* apArg1, Object* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    unsigned char result3 = apArg2->vf7(1, DAT_1458d4170);
    if (result3 != 0)
    {
        unsigned char result4 = FUN_14210f680(apArg2);
        if (result4 != 0)
        {
            apArg2->vf5();
        }
    }
    return 1;
}
}   // namespace f4m_1420455b0

// @f4 0x142045650
namespace f4m_142045650 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual unsigned char vf7(int, void*);
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

extern Object2* DAT_1458de410;
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* FUN_141b41d40(void*, void*);
void* FUN_14204d910(void*);
void* FUN_14204d990(void*);
void* FUN_14210f450(void*, int);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

int FUN_142045650(void* apArg1, Object* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    unsigned char result3 = apArg2->vf7(5, DAT_1458d4170);
    if (result3 != 0)
    {
        FUN_14204d910(DAT_1458de410->m18);
        FUN_14210f450(apArg2, 0);
        FUN_14204d990(DAT_1458de410->m18);
    }
    return 1;
}
}   // namespace f4m_142045650

// @f4 0x142045700
namespace f4m_142045700 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6();
    virtual unsigned char vf7(int, void*);
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* FUN_141b41d40(void*, void*);
unsigned char FUN_14210f680(void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

int FUN_142045700(void* apArg1, Object* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    unsigned char result3 = apArg2->vf7(6, DAT_1458d4170);
    if (result3 != 0)
    {
        unsigned char result4 = FUN_14210f680(apArg2);
        if (result4 != 0)
        {
            apArg2->vf6();
        }
    }
    return 1;
}
}   // namespace f4m_142045700

// @f4 0x142045780
namespace f4m_142045780 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6();
    virtual unsigned char vf7(int, void*);
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* FUN_141b41d40(void*, void*);
unsigned char FUN_14210f680(void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

int FUN_142045780(Object* apArg1)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    unsigned char result3 = apArg1->vf7(6, DAT_1458d4170);
    if (result3 != 0)
    {
        unsigned char result4 = FUN_14210f680(apArg1);
        if (result4 != 0)
        {
            apArg1->vf6();
        }
    }
    return 1;
}
}   // namespace f4m_142045780

// @f4 0x142045830
namespace f4m_142045830 {
// src: reasoned name. A UI.cpp functor: sets the captured flag when the item's key is in the captured list and asks the
// visit to go on only while nothing was found.

struct UIEntry
{
    char header[0x50];
    void* key;  // 50
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    int Find(const T& item) const
    {
        int index = -1;
        for (uint32_t i = 0; i < size; ++i) {
            if (index != -1) {
                break;
            }
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }
};

enum ForEachResult
{
    kStop,
    kContinue
};

struct FindEntryKeyFunctor
{
    bool* found;
    BSTArray<void*>* keys;

    ForEachResult operator()(UIEntry* const& entry) const;
};

ForEachResult FindEntryKeyFunctor::operator()(UIEntry* const& entry) const
{
    void* const& key = entry->key;
    *found = keys->Find(key) != -1;
    return *found ? kStop : kContinue;
}
}   // namespace f4m_142045830

// @f4 0x1420458b0
namespace f4m_1420458b0 {
void FUN_1420458d0(void* apThis);

void* FUN_1420458b0(void* apThis)
{
	FUN_1420458d0(apThis);
	return apThis;
}
}   // namespace f4m_1420458b0

// @f4 0x1420459d0
namespace f4m_1420459d0 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1420459d0(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        FUN_14210ebf0(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1420459d0

// @f4 0x142045b40
namespace f4m_142045b40 {
void FUN_14210ebf0(void *value);

void FUN_142045b40(void *object, uint32_t index, uint32_t count,
                   void **source) {
  void **destination =
      *reinterpret_cast<void ***>(static_cast<char *>(object) + 8) + index;
  if (count == 0) {
    return;
  }
  uint64_t remaining = count;
  do {
    if (destination) {
      void *value = *source;
      if (value) {
        FUN_14210ebf0(value);
      }
      *destination = *source;
    }
    ++destination;
    --remaining;
  } while (remaining);
}
}   // namespace f4m_142045b40

// @f4 0x142045c00
namespace f4m_142045c00 {
extern char DAT_1465774b0;      // lock
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);

void FUN_14210ebf0(void* object) throw();
void FUN_14210ec90(void* object) throw();

struct Listener_142045c00;
int FUN_1420452d0(void* context, Listener_142045c00* listener);

struct Listener_142045c00
{
    char unknown[1];
};

class Dispatcher_142045c00
{
public:
    void FUN_142045c00(void* context);

    char pad00[0x190];
    Listener_142045c00** listeners;     // 0x190
    char pad198[0x8];
    uint32_t count;                     // 0x1A0

    Listener_142045c00** begin() { return count == 0 ? 0 : listeners; }
    Listener_142045c00** end() { return count == 0 ? 0 : listeners + count; }
};

void Dispatcher_142045c00::FUN_142045c00(void* context)
{
    FUN_141b10930(&DAT_1465774b0);
    Listener_142045c00** it = begin();
    Listener_142045c00** last = end();
    for (; it != last; ++it)
    {
        if (*it)
            FUN_14210ebf0(*it);
        Listener_142045c00* listener = *it;
        int result = FUN_1420452d0(context, listener);
        if (result != 1)
        {
            if (listener)
                FUN_14210ec90(listener);
            break;
        }
        if (listener)
            FUN_14210ec90(listener);
    }
    FUN_141b10bf0(&DAT_1465774b0);
}
}   // namespace f4m_142045c00

// @f4 0x142045e70
namespace f4m_142045e70 {
// src: reasoned name (UI::EnumerateMenuStack<lambda> from the PC PDB; the lambda type cannot be spelled, so the placeholder is kept)

struct BSReadWriteLock {
    void LockForRead();
    void UnlockRead();
};
extern "C" {
    extern unsigned char DAT_1465774a0[];
}

struct BSScaleformRenderer {
    void BeginScene();
    void EndScene();
};
struct BSScaleformManager {
    char pad[0x18];
    BSScaleformRenderer* renderer;
};
extern "C" {
    extern unsigned char DAT_1458de400[];
}

namespace Scaleform {
struct RefCountVImpl {
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
};
}

struct IMenu : Scaleform::RefCountVImpl {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual bool Dispatch(unsigned int, void*);
    void DisplayMenu(bool);
    bool IsMenuDisplayEnabled() const;
};

struct MenuEntry {
    IMenu* menu;
};
struct MenuArray {
    MenuEntry* data;
    char pad[8];
    unsigned int size;
    MenuEntry* begin() const { return size == 0 ? 0 : data; }
    MenuEntry* end() const { return size == 0 ? 0 : data + size; }
};
struct UIObject {
    char pad0[0x190];
    MenuArray menuStack;
};
struct Cursor {
    MenuEntry* p;
};
struct RenderLambda {
    unsigned char* first;
    unsigned char* second;
    void* callback;
};

extern "C" void FUN_142045e70(UIObject* self, RenderLambda const& apfRenderFunc)
{
    ((BSReadWriteLock *) & DAT_1465774a0[0x10])->LockForRead();
    for (MenuEntry& entry : self->menuStack)
    {
        if ((entry.menu))
        {
            entry.menu->AddRef();
        }
        IMenu * menu = entry.menu;
        if (menu->Dispatch(4, apfRenderFunc.callback))
        {
            uint8_t displayEnabled;
            displayEnabled =(menu->IsMenuDisplayEnabled());
            if (!((displayEnabled) == 0))
            {
                * apfRenderFunc.first = 1;
            }
            (*(BSScaleformManager * *) & DAT_1458de400[0x10])->renderer->BeginScene();
            menu->DisplayMenu(* apfRenderFunc.second && displayEnabled);
            (*(BSScaleformManager * *) & DAT_1458de400[0x10])->renderer->EndScene();
        }
        menu->Release();
    }
    ((BSReadWriteLock *) & *((((DAT_1465774a0))) +((0x10))))->UnlockRead();
}
}   // namespace f4m_142045e70
