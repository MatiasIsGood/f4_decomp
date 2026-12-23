// src/f4staging/f4blk_141c30000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c30010
namespace f4m_141c30010 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10;
    uint8_t pad14[0x4];
    void* m18;
    int m20;
};

struct Object3
{
    Object5* m0;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void FUN_141b94d80(Object2*, Object**, float, void*);
void FUN_141c2c070(int, int, void*, int, float, float, void*&, unsigned int&);
void FUN_141c2fef0(Object4*, void*, unsigned int, int);

void FUN_141c30010(Object2* apArg1, float apArg2, float apArg3, Object3* apArg4)
{
    Object* tmp;
    unsigned int tmp2;
    void* tmp3;
    (&tmp)[0] = 0;
    FUN_141b94d80(apArg1, &tmp, apArg3, apArg4);
    Object4* value8 = (Object4*)tmp;
    if (value8 != 0)
    {
        _InterlockedIncrement((long*)&value8->m8);
    }
    if (apArg1->m10 != 0)
    {
        int value2 = apArg1->m10;
        void* value3 = apArg1->m18;
        int value4 = apArg1->m20;
        (&tmp3)[0] = 0;
        (&tmp2)[0] = 0;
        FUN_141c2c070(1, value4, value3, value2, apArg2, apArg3, tmp3, tmp2);
        FUN_141c2fef0(value8, tmp3, tmp2, apArg1->m20);
    }
    if ((void*)apArg4->m0 != (void*)value8)
    {
        Object5* value10 = apArg4->m0;
        if (value8 != 0)
        {
            void* value9 = apArg4->m0;
            _InterlockedIncrement((long*)&value8->m8);
            value10 = (Object5*)value9;
        }
        (&apArg4->m0)[0] = (Object5*)value8;
        if (value10 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value10->m8);
            if (count0 == 0)
            {
                value10->vf1();
            }
        }
    }
    if (value8 != 0)
    {
        if (_InterlockedDecrement((long*)&value8->m8) == 0)
        {
            value8->vf1();
        }
    }
    Object* value12 = tmp;
    if (value12 != 0)
    {
        if (_InterlockedDecrement((long*)&value12->m8) == 0)
        {
            value12->vf1();
        }
    }
}
}   // namespace f4m_141c30010

// @f4 0x141c30140
namespace f4m_141c30140 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c2fde0();

void FUN_141c30140(void)
{
    FUN_141c2fde0();
    return;
}
}   // namespace f4m_141c30140

// @f4 0x141c30150
namespace f4m_141c30150 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_141c30150(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_141c30150

// @f4 0x141c30190
namespace f4m_141c30190 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c30190()
{
}
}   // namespace f4m_141c30190

// @f4 0x141c301a0
namespace f4m_141c301a0 {
struct Type { const char* name; Type* parent; };
extern Type DAT_145c08f38, DAT_145c0bb20, DAT_145c0ba98, DAT_145c0bad8;
struct Object;
struct Root { virtual void v0(); virtual void v1(); virtual Type* GetType(); virtual void v3(); virtual Object* GetNode(); };
struct Controller:Root { void* fields[7]; Controller* next; void FUN_141c306f0(); void FUN_141c30300(); void FUN_141c30890(); };
struct Object:Root { void* p8; void* p10; Controller* controller; void* fields[33]; Object** children; unsigned short capacity,end,count,grow; };
inline bool IsKind(Root* object,Type* wanted) { Type* type=object->GetType(); while(type) { if(type==wanted)return true; type=type->parent; } return false; }
struct Context { void FUN_141c301a0(Object* object); };
void Context::FUN_141c301a0(Object* object) {
 if(object && IsKind(object,&DAT_145c08f38)) {
  Controller* controller=object->controller;
  while(controller) {
   Controller* next=controller->next;
   if(IsKind(controller,&DAT_145c0bb20))controller->FUN_141c306f0();
   else if(IsKind(controller,&DAT_145c0ba98))controller->FUN_141c30300();
   else if(IsKind(controller,&DAT_145c0bad8))controller->FUN_141c30890();
   controller=next;
  }
  if(object->GetNode())for(unsigned i=0;i<object->end;++i)FUN_141c301a0(object->children[i]);
 }
}
}   // namespace f4m_141c301a0

// @f4 0x141c30b60
namespace f4m_141c30b60 {
class Ctl424
{
  public:
    enum AnimType
    {
        APP_TIME,
        APP_INIT
    };
    enum CycleType
    {
        LOOP,
        REVERSE,
        CLAMP
    };

    void SetField(unsigned short uVal, unsigned short uMask, unsigned short uPos)
    {
        m_uiObjectFlags = (m_uiObjectFlags & ~uMask) | (uVal << uPos);
    }
    unsigned short GetField(unsigned short uMask, unsigned short uPos) const
    {
        return (m_uiObjectFlags & uMask) >> uPos;
    }
    void SetBit(bool bVal, unsigned short uMask)
    {
        if (bVal)
            m_uiObjectFlags |= uMask;
        else
            m_uiObjectFlags &= ~uMask;
    }
    bool GetBit(unsigned short uMask) const
    {
        return (m_uiObjectFlags & uMask) != 0;
    }

    AnimType GetAnimType() const
    {
        return (AnimType)GetField(1, 0);
    }
    void SetAnimType(AnimType eType)
    {
        SetField((unsigned short)eType, 1, 0);
        SetActive(eType == APP_TIME);
    }
    CycleType GetCycleType() const
    {
        return (CycleType)GetField(6, 1);
    }
    void SetCycleType(CycleType eType)
    {
        SetField((unsigned short)eType, 6, 1);
    }
    bool GetActive() const
    {
        return GetBit(8);
    }
    void SetActive(bool b)
    {
        SetBit(b, 8);
    }
    bool GetPlayBackwards() const
    {
        return GetBit(0x10);
    }
    void SetPlayBackwards(bool b)
    {
        SetBit(b, 0x10);
    }

    void* field00;void* field08;
    unsigned short m_uiObjectFlags;
    unsigned short field12;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
};

// Copies animation type, cycle type, playback direction, frequency, key times and active flag from pkSrc to pkDest.
// @fnv 0x00a424e0
void __cdecl FUN_141c30b60(Ctl424* pkSrc, Ctl424* pkDest)
{
    pkDest->SetAnimType(pkSrc->GetAnimType());
    pkDest->SetCycleType(pkSrc->GetCycleType());
    pkDest->SetPlayBackwards(pkSrc->GetPlayBackwards());
    pkDest->m_fFrequency = pkSrc->m_fFrequency;
    pkDest->m_fLoKeyTime = pkSrc->m_fLoKeyTime;
    pkDest->m_fHiKeyTime = pkSrc->m_fHiKeyTime;
    pkDest->SetActive(pkSrc->GetActive());
}
}   // namespace f4m_141c30b60

// @f4 0x141c30c00
namespace f4m_141c30c00 {
struct RefObject
{
    void* m_vtable;
    long m_refCount;
};

RefObject** FUN_141c30c00(RefObject** slot, RefObject* object)
{
    *slot = object;
    if (object)
        _InterlockedIncrement(&object->m_refCount);
    return slot;
}
}   // namespace f4m_141c30c00

// @f4 0x141c30c20
namespace f4m_141c30c20 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_141c30c20(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace f4m_141c30c20

// @f4 0x141c30c40
namespace f4m_141c30c40 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141c30c40(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141c30c40

// @f4 0x141c30f30
namespace f4m_141c30f30 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    Object3* m20; // +0x20
    int m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c85658[];
extern unsigned char DAT_1438cc980[];
Object2* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*, int, int);
void* FUN_141b94ee0(Object2*);
void* FUN_141c1d640(void*, void*, int, int);

void FUN_141c30f30(Object* apArg1, void* apArg2, int apArg3, int apArg4)
{
    if (apArg3 != 0)
    {
        if (apArg1->m20 == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00, apArg3, apArg4);
            }
            Object2* result2 = (Object2*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x28, 0, 0));
            Object2* value5;
            if (result2 != 0)
            {
                FUN_141b94ee0(result2);
                result2->m10 = 0;
                result2->m0 = DAT_142c85658;
                result2->m18 = 0;
                result2->m20 = 0;
                result2->m24 = 0;
                value5 = result2;
            }
            else
            {
                value5 = 0;
            }
            if ((void*)apArg1->m20 != (void*)value5)
            {
                Object3* value7 = apArg1->m20;
                if (value5 != 0)
                {
                    void* value6 = apArg1->m20;
                    _InterlockedIncrement((long*)&value5->m8);
                    value7 = (Object3*)value6;
                }
                apArg1->m20 = (Object3*)value5;
                if (value7 != 0)
                {
                    long count0 = _InterlockedDecrement((long*)&value7->m8);
                    if (count0 == 0)
                    {
                        value7->vf1();
                    }
                }
            }
        }
        FUN_141c1d640(apArg1->m20, apArg2, apArg3, apArg4);
        apArg1->m28 = 0;
        return;
    }
    if (apArg1->m20 != 0)
    {
        FUN_141c1d640(apArg1->m20, 0, 0, 0);
    }
}
}   // namespace f4m_141c30f30
