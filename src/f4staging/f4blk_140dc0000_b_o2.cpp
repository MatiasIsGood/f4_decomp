// src/f4staging/f4blk_140dc0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140dcb040
namespace f4m_140dcb040 {
char* FUN_141b97a10(char*, char*);
void FUN_141da6c30(char*, char*);
extern char DAT_146544208[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dcb040(char* arg0, char* arg1)
{
    char* result1 = FUN_141b97a10(arg1, DAT_146544208);
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        FUN_141da6c30(result1, value2);
    }
    return 0;
}
}   // namespace f4m_140dcb040

// @f4 0x140dcb0a0
namespace f4m_140dcb0a0 {
// A 32-bit filter word: the low half is kept, the high half is the group.
struct FilterInfo {
    FilterInfo();

    uint32_t low : 16;
    uint32_t group : 16;
};

class FilterTarget {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void SetOwner(void* owner);
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void SetFilterInfo(FilterInfo info);

    FilterInfo FUN_141d80640();
};

// Gives targets an owner and a filter group.
struct GroupAssigner {
    uint32_t FUN_140dcb0a0(FilterTarget* target);

    void* owner;
    uint32_t group;
};

// Sets the target's owner and replaces the group half of its filter word. Always returns 0.
uint32_t GroupAssigner::FUN_140dcb0a0(FilterTarget* target)
{
    target->SetOwner(owner);
    FilterInfo info = target->FUN_141d80640();
    info.group = group;
    target->SetFilterInfo(info);
    return 0;
}
}   // namespace f4m_140dcb0a0

// @f4 0x140dcb110
namespace f4m_140dcb110 {
char* FUN_141d80640(char*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dcb110(char* arg0, char* arg1)
{
    uint64_t out1;
    char* result1 = FUN_141d80640(arg1, &out1);
    uint32_t value2 = *reinterpret_cast<uint32_t*>(result1);
    uint32_t value3 = value2 & 0x1f00;
    if (value3 != 0x1400) {
        char* value4 = *reinterpret_cast<char**>(arg1);
        char* value5 = *reinterpret_cast<char**>(arg0);
        (*reinterpret_cast<void (***)(char*, char*, uint32_t)>(arg1))[46](arg1, value5, value3);
    }
    return 0;
}
}   // namespace f4m_140dcb110

// @f4 0x140dcb190
namespace f4m_140dcb190 {
// Collision filter produced by GetCollisionFilterInfo.
struct CollisionFilter
{
    unsigned int uiFilter;
};

// bhkNPCollisionObject: the vtable pointer at offset 0, the ref count at
// offset 8, and AddToWorld in vtable slot 0x170. // src: PDB 1.10.155
struct NPCollisionObject
{
    virtual void unused00() {}
    virtual void unused01() {}
    virtual void unused02() {}
    virtual void unused03() {}
    virtual void unused04() {}
    virtual void unused05() {}
    virtual void unused06() {}
    virtual void unused07() {}
    virtual void unused08() {}
    virtual void unused09() {}
    virtual void unused10() {}
    virtual void unused11() {}
    virtual void unused12() {}
    virtual void unused13() {}
    virtual void unused14() {}
    virtual void unused15() {}
    virtual void unused16() {}
    virtual void unused17() {}
    virtual void unused18() {}
    virtual void unused19() {}
    virtual void unused20() {}
    virtual void unused21() {}
    virtual void unused22() {}
    virtual void unused23() {}
    virtual void unused24() {}
    virtual void unused25() {}
    virtual void unused26() {}
    virtual void unused27() {}
    virtual void unused28() {}
    virtual void unused29() {}
    virtual void unused30() {}
    virtual void unused31() {}
    virtual void unused32() {}
    virtual void unused33() {}
    virtual void unused34() {}
    virtual void unused35() {}
    virtual void unused36() {}
    virtual void unused37() {}
    virtual void unused38() {}
    virtual void unused39() {}
    virtual void unused40() {}
    virtual void unused41() {}
    virtual void unused42() {}
    virtual void unused43() {}
    virtual void unused44() {}
    virtual void unused45() {}
    virtual void AddToWorld(NPCollisionObject* world) {}

    unsigned int m_uiRefCount;
};

// bhkNPCollisionObject::GetCollisionFilterInfo // src: PDB 1.10.155
void FUN_141d80640(NPCollisionObject* obj, CollisionFilter* filter);

// <lambda_bfcd35c467fbc8b3af041e9c5ec6b2e2>::operator() // src: PDB 1.10.155
__int64 FUN_140dcb190(NPCollisionObject* apOther, NPCollisionObject* apVisited)
{
    CollisionFilter filter;
    FUN_141d80640(apVisited, &filter);

    unsigned int bits = filter.uiFilter;
    if ((((unsigned char)(bits >> 14)) & 1u) == 0 &&
        ((unsigned char)apOther->m_uiRefCount == 0 || (bits & 0x1F00u) != 0x1400u))
    {
        apVisited->AddToWorld(*(NPCollisionObject**)apOther);
    }
    return 0;
}
}   // namespace f4m_140dcb190

// @f4 0x140dcb530
namespace f4m_140dcb530 {
struct SourceInfo_140dc9270;

struct SubObject_140dcb530 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0(void* arg);
};

struct Target_140dcb530 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168(void* arg);
    virtual void unk170(void* arg);
    virtual void unk178();
    virtual void unk180(uint32_t value);

    uint64_t padding08;                  
    SubObject_140dcb530* subObject;      
    uint16_t flags;                      
};

struct Object_140dcb530 {
    void* unk00;      
    uint32_t unk08;   
    uint8_t unk0c;    
    void* unk10;      
    void* unk18;      
};
SourceInfo_140dc9270* FUN_141d80640(void*,uint32_t*);
void FUN_141d7f930(Target_140dcb530* target, void* arg);

int FUN_140dcb530(Object_140dcb530* config, Target_140dcb530* target)
{
    target->unk168(config->unk00);
    target->flags |= 0x40;

    target->subObject->unk1a0(config->unk18);

    uint32_t value;
    FUN_141d80640((void*)target, &value);
    value = (value & 0xff80) | (config->unk08 << 16) | 0x20;
    target->unk180(value);

    target->unk170(config->unk00);

    if (config->unk0c != 0)
        FUN_141d7f930(target, config->unk10);

    return 0;
}
}   // namespace f4m_140dcb530

// @f4 0x140dcb5f0
namespace f4m_140dcb5f0 {
void FUN_140402d50(char*, char*, char*, uint32_t);
void FUN_1401c3240(char*, uint32_t, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140dcb5f0(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>((arg2 + 0x10));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
        char* value3 = *reinterpret_cast<char**>((arg2 + 0x30));
        char* value4 = *reinterpret_cast<char**>(value2);
        FUN_140402d50(value4, value3, value1, 0);
    }
    char* value6 = *reinterpret_cast<char**>((arg2 + 0x30));
    uint32_t value7 = *reinterpret_cast<uint32_t*>(arg1);
    char* value8 = *reinterpret_cast<char**>((arg0 + 0x10));
    FUN_1401c3240(value8, value7, value6);
    return true;
}
}   // namespace f4m_140dcb5f0

// @f4 0x140dcb650
namespace f4m_140dcb650 {
struct RefCounted
{
    virtual void unknown000(int);
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    long refCount;
};

struct Holder
{
    RefCounted* object;
};

int FUN_140dcb650(void* source, Holder* holder)
{
    RefCounted* object = holder->object;
    object->unknown028();
    object = holder->object;
    if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
        object->unknown000(1);
    return 1;
}
}   // namespace f4m_140dcb650

// @f4 0x140dcb690
namespace f4m_140dcb690 {
typedef uint64_t code_t(...);

static __forceinline void Help_1(int64_t *& saved)
{
    auto t1 = *(code_t **)(*saved + 0x28);
    (*(t1))(saved);
    long count0 = _InterlockedDecrement((long *)(saved + 1));
    if (!count0)
    {
      (**(code_t **)*saved)(saved, 1);
    }
}

uint64_t FUN_140dcb690(int64_t *a1)
{
  
  {
    
  
  
    {
    

      int64_t *saved;
      int64_t *first;
      uint64_t *second;
      first = (int64_t *)*a1;
      saved = (int64_t *)*a1;
      if (first != (int64_t *)0x0)
      {
        _InterlockedIncrement((long *)(first + 1));
      }
      {
          int64_t *& saved_in1 = saved;
          auto t1 = *(code_t **)(*saved_in1 + 0x28);
          (*(t1))(saved_in1);
          if (!(_InterlockedDecrement((long *)(saved_in1 + 1))))
          {
            (**(code_t **)*saved_in1)(saved_in1, 1);
          }
      }
    
      second = (uint64_t *)*a1;
      if (second != (uint64_t *)0x0)
      {
        int *secondCountAddr;
        secondCountAddr = (int *)(second + 1);
        if (_InterlockedDecrement((long *)secondCountAddr) == 0)
        {
          (**(code_t **)*second)(second, 1);
        }
      }
    }
  }
  return 1u;
}
}   // namespace f4m_140dcb690

// @f4 0x140dcb760
namespace f4m_140dcb760 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object2* m0;
    Object3* m8;
    Object4* m10;
    Object6* m18;
    void* m20;
    void* m28;
    void* m30;
};

struct Object2
{
    int m0;
};

struct Object3
{
    int m0;
};

struct Object4
{
    int m0;
};

struct Object5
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
    virtual void vf48(int, int);
    uint8_t pad8[0x8];
    Object7* m10;
    unsigned short m18;
};

struct Object6
{
    unsigned char m0;
};

struct Object7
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
    virtual void vf52(void*);
    uint8_t pad8[0x8];
    unsigned char m10;
};

struct Object8
{
    int m0;
};

void* FUN_1416e46e0(void*, int, void*);
void* FUN_141b41fe0(void*);
void FUN_141d7ebe0(void*, int);
Object8* FUN_141d7f7c0(void*, void*);
void FUN_141d7f930(void*, void*);
void FUN_141d80640(void*, void*);
bool FUN_141d80cd0(void*);

int FUN_140dcb760(Object* apArg1, Object5* apArg2)
{
    int filter;
    int bodyId;
    FUN_141d7ebe0(apArg2, apArg1->m0->m0);
    FUN_141d80640(apArg2, &filter);
    Object3* value3 = apArg1->m8;
    int value4 = value3->m0;
    value4 ^= filter;
    value4 &= 0x7f;
    filter ^= value4;
    (&filter)[0] = filter;
    Object4* value7 = apArg1->m10;
    int value8 = value7->m0;
    if (value8 != 0)
    {
        value8 <<= 0x10;
        filter = (uint16_t)filter | value8;
        (&filter)[0] = filter;
    }
    apArg2->vf48(filter, value4);
    if (apArg1->m18->m0 != 0)
    {
        if (!FUN_141d80cd0(apArg2))
        {
            apArg2->m18 |= 0x40;
            apArg2->m10->vf52(apArg1->m20);
            FUN_141d7f930(apArg2, apArg1->m28);
        }
    }
    void* result7 = FUN_141b41fe0(&apArg2->m10->m10);
    Object8* result8 = (Object8*)(FUN_141d7f7c0(apArg2, &bodyId));
    FUN_1416e46e0(apArg1->m30, result8->m0, result7);
    return 0;
}
}   // namespace f4m_140dcb760

// @f4 0x140dcb850
namespace f4m_140dcb850 {
extern "C" {
extern const char* DAT_145ac6b20;
extern uint32_t DAT_145ac6b28;
extern char DAT_142c6be74;
extern char DAT_142bdd7c0;
}

struct Object2_140dcb850 {
    uint64_t unk00;                   
    uint64_t unk08;                   
    const char* name;                 
};

struct Object_140dcb850 {
    uint8_t unk000[0x128];            
    Object2_140dcb850** entries;        
    uint16_t unk130;                  
    uint16_t count;                   
};

extern "C" void FUN_141b41d40(void* object, const char* text);
extern "C" void FUN_142936bcc(void* registry);

extern "C" bool FUN_140dcb850(Object_140dcb850* object)
{
    bool found = false;
    if (object) {
        uint32_t flags = DAT_145ac6b28;
        uint32_t index = 0;
        uint32_t mask = index + 1;
        while (!found) {
            if (index >= object->count)
                break;
            Object2_140dcb850* entry = object->entries[index];
            if (entry) {
                if ((flags & mask) == 0) {
                    flags |= mask;
                    DAT_145ac6b28 = flags;
                    FUN_141b41d40(&DAT_145ac6b20, (const char*)&DAT_142c6be74);
                    FUN_142936bcc(&DAT_142bdd7c0);
                    flags = DAT_145ac6b28;
                }
                if (entry->name == DAT_145ac6b20)
                    found = true;
            }
            ++index;
        }
    }
    return found;
}
}   // namespace f4m_140dcb850
