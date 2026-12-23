#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* name);
    ~BSFixedString();
    const char* QString() const;
    BSStringPool::Entry* pData;
};

bool operator!=(const BSFixedString& lhs, const char* rhs);

enum SEX
{
    kSexNone = -1,
    kSexMale = 0,
    kSexFemale = 1
};

struct BGSBehaviorGraphModel
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual const char* GetName() const;
};

struct TESRace
{
    uint8_t pad_0000[0x1d8];         // +0x0
    uint32_t flags;                 // +0x1d8
    uint8_t pad_01dc[0x2e8 - 0x1dc]; // +0x1dc
    BGSBehaviorGraphModel m0;       // +0x2e8
    uint8_t pad_02f0[0x318 - 0x2f0]; // +0x2f0
    BGSBehaviorGraphModel m1;       // +0x318
};

struct SubgraphIdentifier
{
    uint64_t ulIdentifier;
};

struct BGSBehaviorRootData
{
};

struct BSScrapRootArray : BSScrapArrayAllocator, BSTArrayBase
{
};

struct LocalAllocatorFunctor
{
    uint64_t vtable;
    void* array;
};

extern unsigned char DAT_142c49db8[];
extern uint8_t DAT_142c496c8;

void FUN_141b10f40(void*, void*, uint32_t, uint32_t, uint32_t) throw();
void FUN_1414a5bd0(void*);
int FUN_141b10d80(void*, void*, int, int);
void FUN_140431bf0(BGSBehaviorRootData*, const BSFixedString&, const BSFixedString&, const SubgraphIdentifier&, bool) throw();
bool FUN_1414afe30(const char*, SubgraphIdentifier&);
bool FUN_1405b3000(const TESRace&, SEX, BSFixedString&, bool);

bool FUN_14019c110(const TESRace& arRace, SEX aeSex, BSScrapRootArray& arRootA)
{
    bool result = false;
    bool useFemale = ((arRace.flags >> 9) & 1) == 0;

    int count = (useFemale && aeSex == kSexNone) ? 2 : 1;
    uint32_t required = arRootA.size + count;
    uint32_t capacity = arRootA.capacity;
    if (required > capacity)
    {
        LocalAllocatorFunctor functor;
        functor.vtable = (uint64_t)DAT_142c49db8;
        functor.array = &arRootA;
        FUN_141b10f40(&arRootA.size, &functor, capacity, required, 0x20);
    }

    BSFixedString raceRootBehavior;
    SubgraphIdentifier identifier;
    FUN_1414a5bd0(&identifier);

    if ((aeSex == kSexMale || aeSex == kSexNone) &&
        FUN_1405b3000(arRace, kSexMale, raceRootBehavior, false) &&
        FUN_1414afe30(BSFixedString(arRace.m0.GetName()).QString(), identifier))
    {
        LocalAllocatorFunctor functor;
        functor.vtable = (uint64_t)DAT_142c49db8;
        functor.array = &arRootA;
        int index = FUN_141b10d80(&arRootA.size, &functor, (int)arRootA.capacity, 0x20);
        functor.vtable = (uint64_t)&DAT_142c496c8;
        if (index != -1)
        {
            BGSBehaviorRootData* entry = (BGSBehaviorRootData*)((uint8_t*)arRootA.data + (uint64_t)(uint32_t)index * 0x20);
            if (entry != 0)
            {
                FUN_140431bf0(entry, raceRootBehavior, raceRootBehavior, identifier, false);
            }
        }
        result = true;
    }

    if (useFemale && (aeSex == kSexNone || aeSex == kSexFemale) &&
        FUN_1405b3000(arRace, kSexFemale, raceRootBehavior, false))
    {
        BSFixedString femaleBehaviorProject(arRace.m1.GetName());
        if (aeSex == kSexFemale || femaleBehaviorProject != arRace.m0.GetName())
        {
            if (FUN_1414afe30(femaleBehaviorProject.QString(), identifier))
            {
                LocalAllocatorFunctor functor;
                functor.vtable = (uint64_t)DAT_142c49db8;
                functor.array = &arRootA;
                int index = FUN_141b10d80(&arRootA.size, &functor, (int)arRootA.capacity, 0x20);
                functor.vtable = (uint64_t)&DAT_142c496c8;
                if (index != -1)
                {
                    BGSBehaviorRootData* entry = (BGSBehaviorRootData*)((uint8_t*)arRootA.data + (uint64_t)(uint32_t)index * 0x20);
                    if (entry != 0)
                    {
                        FUN_140431bf0(entry, raceRootBehavior, raceRootBehavior, identifier, false);
                    }
                }
            }
        }
        result = true;
    }

    return result;
}
