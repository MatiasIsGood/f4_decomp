// src/f4staging/f4blk_1400e0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1400e1150
namespace f4m_1400e1150 {
struct FadeNode;

struct ClonedObject
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual FadeNode* AsFadeNode();

    uint64_t GetFlags() const
    {
        return *reinterpret_cast<const uint64_t*>(
            reinterpret_cast<const uint8_t*>(this) + 0x108);
    }
};

struct Node
{
    virtual void Slot0();
    virtual void DeleteThis();

    long refCount;
};

struct HandleObject
{
    virtual void Slot0();
    virtual void DeleteThis();

    volatile long refCount;
};

struct Reference
{
    TESForm* GetBaseObject() const
    {
        return reinterpret_cast<TESForm* const*>(
            reinterpret_cast<const uint8_t*>(this) + 0xe0)[0];
    }

    HandleObject* GetHandleObject()
    {
        return reinterpret_cast<HandleObject*>(
            reinterpret_cast<uint8_t*>(this) + 0x20);
    }
};

struct Handle
{
    uint32_t value;

    Handle(const Handle& other) : value((&other.value)[0]) {}
};

struct ReferencePointer
{
    Reference* pObject;

    ReferencePointer() : pObject(0) {}
};

struct NodePointer
{
    Node* pObject;

    NodePointer() : pObject(0) {}
};

struct QueuedReference
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot15();
    virtual void Slot14();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot21();
    virtual void Slot20();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void SetCloned3D(ClonedObject* object);
    virtual void FUN_1400e1150();
};

__declspec(noalias) bool FUN_14000ac90(const uint32_t*, ReferencePointer&);
void FUN_140160680(char*, TESForm*);
bool FUN_141c8e250(const char*, NodePointer&);
ClonedObject* FUN_141b94b00(Node*);
void FUN_1427d1d40(FadeNode*, int);

void QueuedReference::FUN_1400e1150()
{
    const Handle& hRef = *reinterpret_cast<const Handle*>(
        reinterpret_cast<const uint8_t*>(this) + 0x308);
    Handle handle(hRef);
    ReferencePointer spref;
    FUN_14000ac90(&handle.value, spref);

    Reference* ref = spref.pObject;
    if ((&ref)[0] != 0)
    {
        NodePointer spnode;
        {
          char pdistantFile[260];
          FUN_140160680(pdistantFile, ref->GetBaseObject());

          if (FUN_141c8e250(pdistantFile, spnode) && (&spnode.pObject)[0] != 0)
          {
              ClonedObject* clone = FUN_141b94b00((&spnode.pObject)[0]);
              if (static_cast<uint8_t>(clone->GetFlags() >> 14) & 1)
              {
                  FadeNode* fade = clone->AsFadeNode();
                  if (fade != 0)
                      FUN_1427d1d40(fade, 6);
              }
              SetCloned3D(clone);
          }
        }

        Node* node = (&spnode.pObject)[0];
        if (node != 0)
        {
            long count = _InterlockedDecrement(&node->refCount);
            if (!count)
                node->DeleteThis();
            ref = spref.pObject;
        }

        HandleObject* object = ref->GetHandleObject();
        long count = _InterlockedDecrement(&object->refCount);
        if ((count & 0x3ff) == 0)
            object->DeleteThis();
    }
}
}   // namespace f4m_1400e1150

// @f4 0x1400e14e0
namespace f4m_1400e14e0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
};


void FUN_1400e14e0(Object* apArg1)
{
    apArg1->vf27();
}
}   // namespace f4m_1400e14e0

// @f4 0x1400e14f0
namespace f4m_1400e14f0 {
// Does nothing (an empty override or callback).
void FUN_1400e14f0()
{
}
}   // namespace f4m_1400e14f0

// @f4 0x1400e1f90
namespace f4m_1400e1f90 {
struct QueuedReference;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct QueuedReference
{
    uint8_t pad0[0x308];
    int m308;
    uint8_t pad30c[0x4];
    Object3* m310;
    Object2* m318;
};

struct Object2
{
    uint8_t pad0[0x34];
    int m34;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void* vf136(int, unsigned char);
};

struct Object5
{
    uint8_t pad0[0xb8];
    void* mb8;
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

extern void* DAT_1458cee90;
void* FUN_14000ac90(void*, void*);
void* FUN_1400e4d60(void*, void*);
void* FUN_1403c2170(void*);
void* FUN_1403c2210(void*);
void* FUN_1403c2310(void*, void*);
unsigned char FUN_1403f4c90(void*);
unsigned char FUN_1403f6d20(void*);
void* FUN_140405a70(void*, void*);

void FUN_1400e1f90(QueuedReference* apThis)
{
    void* tmp;
    int tmp2;
    int tmp3;
    if (apThis->m318 != 0)
    {
        apThis->m318->m34 = 6;
    }
    tmp2 = apThis->m308;
    tmp = 0;
    FUN_14000ac90(&tmp2, &tmp);
    Object6* value16 = (Object6*)tmp;
    if (tmp != 0)
    {
        Object5* value10 = (Object5*)tmp;
        if (apThis->m310 != 0)
        {
            void* value4 = tmp;
            FUN_140405a70(tmp, apThis->m310);
            Object4* value8 = (Object4*)value4;
            if (apThis->m310 != 0)
            {
                Object3* value6 = apThis->m310;
                apThis->m310 = 0;
                if (_InterlockedDecrement((long*)&value6->m8) == 0)
                {
                    value6->vf1();
                }
                value8 = (Object4*)tmp;
            }
            value8->vf136(0, 1);
            value10 = (Object5*)value8;
        }
        if (value10->mb8 != 0)
        {
            FUN_1403c2170(value10->mb8);
            unsigned char result6 = FUN_1403f6d20(value10);
            if (result6 != 0)
            {
                FUN_1403c2210(value10->mb8);
            }
            unsigned char result8 = FUN_1403f4c90(value10);
            if (result8 != 0)
            {
                FUN_1403c2310(value10->mb8, value10);
            }
        }
        value16 = (Object6*)value10;
    }
    tmp3 = apThis->m308;
    FUN_1400e4d60(DAT_1458cee90, &tmp3);
    if (value16 != 0)
    {
        Object7* sub = (Object7*)&value16->m20;
        int value21 = -1;
        value21 = _InterlockedExchangeAdd((long*)&sub->m8, value21) - 1;
        if ((value21 & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
}
}   // namespace f4m_1400e1f90
