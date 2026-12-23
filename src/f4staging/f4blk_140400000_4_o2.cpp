// src/f4staging/f4blk_140400000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140404320
namespace f4m_140404320 {
class NiAVObject;

namespace TESModelDB
{
    class TESQueuedHandles;
}

namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType;
    };
}

namespace BGSMod
{
    namespace Attachment
    {
        // src: PC_PDB_2019 (BGSMod::Attachment::Mod)
        class Mod
        {
        public:
            unsigned int Queue(TESModelDB::TESQueuedHandles& arQueue, BSModelDB::DBTraits::ArgsType& arArgs, bool abSkipModels) const throw();
        };
    }
}

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();
};

// Holds a read lock for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (TESForm: its type at 0x1a)
class TESForm
{
public:
    virtual void unresolved_vfunc_000();

    char cFormData[0x1a - 0x08];
    unsigned char cFormType;   // 0x1a
};

// src: PC_PDB_2019 (TESObjectWEAP: its flags at 0x2a8 (bit 19 = embedded weapon), the embedded weapon mod at 0x2e0)
class TESObjectWEAP : public TESForm
{
public:
    bool IsEmbeddedWeapon() const { return (uiWeaponFlags >> 19) & 1; }

    char cWeaponData[0x2a8 - sizeof(TESForm)];
    unsigned int uiWeaponFlags;                     // 0x2a8
    char cWeaponData2[0x2e0 - 0x2ac];
    const BGSMod::Attachment::Mod* pEmbeddedWeaponMod;   // 0x2e0
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes: the object first)
struct BGSInventoryItem
{
    TESForm* pObject;
    void* pStackData;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const_iterator& operator++() { ++pCurrent; return *this; }
        const T& operator*() const { return *pCurrent; }
        const T* operator->() const { return pCurrent; }

        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }
};

// src: PC_PDB_2019 (BGSInventoryList: the items at 0x58, the lock at 0x78)
class BGSInventoryList
{
public:
    char cListData[0x58];
    BSTArray<BGSInventoryItem> kData;      // 0x58
    char cListData2[0x78 - 0x70];
    mutable BSReadWriteLock kRWLock;       // 0x78
};

// src: PC_PDB_2019 (TESObjectREFR: Get3D in vtable slot 140, the inventory list at 0xf8)
class TESObjectREFR : public TESForm
{
public:
    virtual void unresolved_vfunc_001();
    virtual void unresolved_vfunc_002();
    virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004();
    virtual void unresolved_vfunc_005();
    virtual void unresolved_vfunc_006();
    virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008();
    virtual void unresolved_vfunc_009();
    virtual void unresolved_vfunc_010();
    virtual void unresolved_vfunc_011();
    virtual void unresolved_vfunc_012();
    virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014();
    virtual void unresolved_vfunc_015();
    virtual void unresolved_vfunc_016();
    virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018();
    virtual void unresolved_vfunc_019();
    virtual void unresolved_vfunc_020();
    virtual void unresolved_vfunc_021();
    virtual void unresolved_vfunc_022();
    virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024();
    virtual void unresolved_vfunc_025();
    virtual void unresolved_vfunc_026();
    virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028();
    virtual void unresolved_vfunc_029();
    virtual void unresolved_vfunc_030();
    virtual void unresolved_vfunc_031();
    virtual void unresolved_vfunc_032();
    virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034();
    virtual void unresolved_vfunc_035();
    virtual void unresolved_vfunc_036();
    virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038();
    virtual void unresolved_vfunc_039();
    virtual void unresolved_vfunc_040();
    virtual void unresolved_vfunc_041();
    virtual void unresolved_vfunc_042();
    virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044();
    virtual void unresolved_vfunc_045();
    virtual void unresolved_vfunc_046();
    virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048();
    virtual void unresolved_vfunc_049();
    virtual void unresolved_vfunc_050();
    virtual void unresolved_vfunc_051();
    virtual void unresolved_vfunc_052();
    virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054();
    virtual void unresolved_vfunc_055();
    virtual void unresolved_vfunc_056();
    virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058();
    virtual void unresolved_vfunc_059();
    virtual void unresolved_vfunc_060();
    virtual void unresolved_vfunc_061();
    virtual void unresolved_vfunc_062();
    virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064();
    virtual void unresolved_vfunc_065();
    virtual void unresolved_vfunc_066();
    virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068();
    virtual void unresolved_vfunc_069();
    virtual void unresolved_vfunc_070();
    virtual void unresolved_vfunc_071();
    virtual void unresolved_vfunc_072();
    virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074();
    virtual void unresolved_vfunc_075();
    virtual void unresolved_vfunc_076();
    virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078();
    virtual void unresolved_vfunc_079();
    virtual void unresolved_vfunc_080();
    virtual void unresolved_vfunc_081();
    virtual void unresolved_vfunc_082();
    virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084();
    virtual void unresolved_vfunc_085();
    virtual void unresolved_vfunc_086();
    virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088();
    virtual void unresolved_vfunc_089();
    virtual void unresolved_vfunc_090();
    virtual void unresolved_vfunc_091();
    virtual void unresolved_vfunc_092();
    virtual void unresolved_vfunc_093();
    virtual void unresolved_vfunc_094();
    virtual void unresolved_vfunc_095();
    virtual void unresolved_vfunc_096();
    virtual void unresolved_vfunc_097();
    virtual void unresolved_vfunc_098();
    virtual void unresolved_vfunc_099();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)

    bool MakeInventoryChanges() throw();
    void QueueEmbeddedWeapons(TESModelDB::TESQueuedHandles& arQueue, BSModelDB::DBTraits::ArgsType& arArgs);

    char cRefData[0xf8 - sizeof(TESForm)];
    BGSInventoryList* pInventoryList;    // 0xf8
};

// Queues the models of the embedded weapons an actor carries in its inventory.
// src: PC_PDB_2019 0x140404320
void TESObjectREFR::QueueEmbeddedWeapons(TESModelDB::TESQueuedHandles& arQueue, BSModelDB::DBTraits::ArgsType& arArgs)
{
    TESObjectREFR* pActor = cFormType == 0x41 ? this : 0;
    if (pActor && Get3D() && MakeInventoryChanges())
    {
        BGSInventoryList* pList = pInventoryList;
        BSAutoReadLock kLock(&pList->kRWLock);
        BSTArray<BGSInventoryItem>::const_iterator it = pList->kData.begin();
        const BSTArray<BGSInventoryItem>::const_iterator itEnd = pList->kData.end();
        for (; it != itEnd; ++it)
        {
            TESForm* pObject = it->pObject;
            if (pObject->cFormType == 0x2b)
            {
                const TESObjectWEAP* pWeapon = static_cast<const TESObjectWEAP*>(pObject);
                if (pWeapon->IsEmbeddedWeapon() && pWeapon->pEmbeddedWeaponMod)
                    pWeapon->pEmbeddedWeaponMod->Queue(arQueue, arArgs, false);
            }
        }
    }
}
}   // namespace f4m_140404320

// @f4 0x1404044f0
namespace f4m_1404044f0 {
struct TESObjectREFR;
struct Object2;
struct TESObjectWEAP;
struct Object4;
struct NiAVObject;

struct TESObjectREFR
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0xc5];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0x1b8];
    void* m1b8; // +0x1b8
};

struct TESObjectWEAP
{
    uint8_t pad0[0xf0];
    unsigned char mf0; // +0xf0
    uint8_t padf1[0x1ef];
    void* m2e0; // +0x2e0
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
    virtual void* vf7(int);
};

struct NiAVObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6();
    uint8_t pad8[0x100];
    int m108; // +0x108
};

unsigned char FUN_14003cd00(void*, void*, void*);
void* FUN_1402f3360(void*, void*, void*, int);
void* FUN_140415bd0(void*);
void* FUN_14055f660(void*, void*);
void* FUN_140602970(void*, void*, void*);
void* FUN_141b41fe0(void*);

void FUN_1404044f0(TESObjectREFR* apThis, TESObjectWEAP* apWeapon, NiAVObject* apRef3D)
{
    void* value22 = 0;
    void* value23 = apRef3D;
    void* value24 = apWeapon;
    if ((apThis->m1a == 0x41 ? apThis : 0) != 0)
    {
        auto t1 = apThis->me0->m1b8;
        void* result = FUN_140602970(t1, apWeapon, apRef3D);
        void* value18 = 0;
        void* value19 = apRef3D;
        void* value20 = apWeapon;
        void* value21 = result;
        if (((result != 0 && apWeapon != 0) && apWeapon->m2e0 != 0) && apRef3D != 0)
        {
            Object4* sub = (Object4*)&apWeapon->mf0;
            void* result2 = sub->vf7(0);
            void* result3 = FUN_14055f660(result, result2);
            void* value15 = 0;
            void* value16 = apRef3D;
            void* value17 = apWeapon;
            if ((((uint8_t)(((unsigned __int64)apRef3D->m108) >> 14) & 1)) != 0)
            {
                void* result4 = apRef3D->vf6();
                void* value13 = 0;
                void* value14 = apWeapon;
                if (0 != result4)
                {
                    void* value9 = 0;
                    void* value10 = apWeapon->m2e0;
                    if (0 != result3)
                    {
                        void* __restrict value6 = apWeapon->m2e0;
                        void* result5 = FUN_141b41fe0(result3);
                        void* result6 = FUN_140415bd0(result5);
                        value9 = result6;
                        value10 = value6;
                    }
                    unsigned char result7 = FUN_14003cd00(result4, value10, value9);
                    if (result7 == 0)
                    {
                        FUN_1402f3360(value10, result4, value9, 0);
                    }
                    value13 = value9;
                    value14 = value10;
                    value15 = value13;
                }
                value16 = result4;
                value17 = value14;
            }
            value18 = value15;
            value19 = value16;
            value20 = value17;
            value21 = result3;
        }
        value22 = value18;
        value23 = value19;
        value24 = value20;
    }
}
}   // namespace f4m_1404044f0

// @f4 0x140404600
namespace f4m_140404600 {
struct TESObjectREFR;
struct Object2;
struct TESObjectWEAP;
struct Object4;
struct NiAVObject;

struct TESObjectREFR
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
    uint8_t pad1b[0xc5];
    Object2* me0;
};

struct Object2
{
    uint8_t pad0[0x1b8];
    void* m1b8;
};

struct TESObjectWEAP
{
    uint8_t pad0[0xf0];
    unsigned char mf0;
    uint8_t padf1[0x1ef];
    void* m2e0;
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
    virtual void* vf7(int);
};

struct NiAVObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4();
};

struct StackObj20
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};

void* FUN_140415bd0(void*);
void* FUN_14041de40(void*, void*);
void* FUN_14055f660(void*, void*);
void* FUN_140602970(void*, void*, void*);
void* FUN_141b41fe0(void*);
extern "C" __declspec(dllimport) int __cdecl atoi(char const*);

void FUN_140404600(TESObjectREFR* apThis, TESObjectWEAP* apWeapon, NiAVObject* apRef3D)
{
    unsigned char ucattachmentIndex;
    StackObj20 tmp3;
    if ((apThis->m1a == 0x41 ? apThis : 0) != 0)
    {
        void* hoist0 = apThis->me0->m1b8;
        void* result = FUN_140602970(hoist0, apWeapon, apRef3D);
        if (result != 0 && apWeapon != 0 && apWeapon->m2e0 != 0 && apRef3D != 0)
        {
            Object4* sub = (Object4*)&apWeapon->mf0;
            void* result2 = sub->vf7(0);
            void* result3 = FUN_14055f660(result, result2);
            if (result3 != 0)
            {
                void* result4 = FUN_141b41fe0(result3);
                void* result5 = FUN_140415bd0(result4);
                if (result5 != 0)
                {
                    ucattachmentIndex = (unsigned char)atoi((char const*)result5);
                }
                else
                {
                    ucattachmentIndex = 0xff;
                }
            }
            else
            {
                ucattachmentIndex = 0xff;
            }
            tmp3.m0 = &ucattachmentIndex;
            tmp3.m8 = &apWeapon;
            tmp3.m10 = apThis;
            tmp3.m18 = &apRef3D;
            void* result7 = apRef3D->vf4();
            FUN_14041de40(result7, &tmp3);
        }
    }
}
}   // namespace f4m_140404600

// @f4 0x140404710
namespace f4m_140404710 {
class AnimationObjects;
class BGSDecalGroup;
class BSMultiBoundRoom;
class BSOcclusionShape;
class BSPortal;
class BSPortalGraph;
class BaseExtraList;
class TES;
class TESForm;
class TESObjectREFR;

class RefHandle {
public:
    unsigned int uiHandle;
    RefHandle() {}
    RefHandle(unsigned int h) : uiHandle(h) {}
    RefHandle(const RefHandle& h) : uiHandle(h.uiHandle) {}
};
extern const RefHandle DAT_1438cce04;

class BSReadWriteLock {
public:
    char pad00[8];
};

class ExtraDataList {
public:
    char pad00[8];
    char kBase[0x18];
    BSReadWriteLock kLock;
};

class PortalLinkedRefData {
public:
    unsigned int handles[2];
};

struct PortalNode {
    PortalNode* pNext;
    void* pad08;
    BSPortal* pData;
};

class BSMultiBoundRoomView {
public:
    char pad00[0x150];
    PortalNode* pPortalHead;
};

class TESObjectCELL {
public:
    char pad00[0x44];
    unsigned char cCellState;
};

class TESForm {
public:
    void* vtbl;
    char pad08[8];
    unsigned int uiFormFlags;
    char pad14[6];
    unsigned char cFormType;
    char pad1b[5];
};

class BSPortalView {
public:
    char pad00[0x130];
    void* pLink0;
    void* pLink1;
};

class TESBoundObject {
public:
    virtual void vf000();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual void vf044();
    virtual void vf045();
    virtual void vf046();
    virtual void vf047();
    virtual void vf048();
    virtual void vf049();
    virtual void vf050();
    virtual void vf051();
    virtual void vf052();
    virtual void vf053();
    virtual void vf054();
    virtual void vf055();
    virtual void vf056();
    virtual void vf057();
    virtual void vf058();
    virtual void vf059();
    virtual void vf060();
    virtual void vf061();
    virtual void vf062();
    virtual void vf063();
    virtual void vf064();
    virtual void vf065();
    virtual void vf066();
    virtual void vf067();
    virtual void vf068();
    virtual void vf069();
    virtual void vf070();
    virtual void vf071();
    virtual void vf072();
    virtual void vf073();
    virtual void vf074();
    virtual void vf075();
    virtual void vf076();
    virtual void vf077();
    virtual void vf078();
    virtual void vf079();
    virtual void vf080();
    virtual void vf081();
    virtual void vf082();
    virtual void vf083();
    virtual void vf084();
    virtual void vf085();
    virtual void vf086();
    virtual void vf087();
    virtual void vf088();
    virtual void vf089();
    virtual void vf090();
    virtual void vf091();
    virtual void vf092();
    virtual void vf093();
    virtual void vf094();
    virtual void vf095();
    virtual void vf096();
    virtual void vf097();
    virtual void vf098();
    virtual void Unk318(void* ap3D);
};
struct BaseVT {
    char pad[0x318];
    void (*pUnk318)(TESBoundObject*, void*);
};

extern void FUN_1400feca0(TES* self) throw();
extern RefHandle& FUN_14000a8a0(RefHandle& out, TESObjectREFR* apPtr) throw();
extern void FUN_140f8d1c0(AnimationObjects* self, RefHandle ahRef) throw();
extern bool FUN_14047c9a0(TESObjectREFR const* self) throw();
extern void FUN_141b109b0(BSReadWriteLock* self) throw();
extern bool FUN_1400804c0(BaseExtraList* self, unsigned char acType) throw();
extern void FUN_141b10c00(BSReadWriteLock* self) throw();
extern bool FUN_140153cc0(TESForm const* self) throw();
extern void FUN_140183860(BGSDecalGroup* self) throw();
extern void FUN_14008d460(ExtraDataList* self, BGSDecalGroup* apGroup) throw();
extern void FUN_1403e2520(TESObjectCELL* self, RefHandle ahRef) throw();
extern void FUN_140c8d6e0(TESObjectREFR& arSpaceRef) throw();
extern void FUN_140d122a0(TESObjectREFR& arRef) throw();
extern void FUN_1403e2220(TESObjectCELL* self, RefHandle ahRef) throw();
extern void FUN_140410af0(TESObjectREFR* self) throw();
extern void FUN_1403e1790(TESObjectCELL* self, RefHandle ahRef, TESObjectREFR& arRef, bool abCheckQueue) throw();
extern void FUN_1403e1d70(TESObjectCELL* self, RefHandle ahRef) throw();
extern void FUN_1403e2350(TESObjectCELL* self, RefHandle ahRef) throw();
extern BSPortalGraph* FUN_1403c2980(TESObjectCELL const* self) throw();
extern BSMultiBoundRoom* FUN_140090e70(ExtraDataList* self) throw();
extern void FUN_141cbc910(BSPortalGraph* self, BSMultiBoundRoom* apRoom) throw();
extern BSOcclusionShape* FUN_140090b10(ExtraDataList* self) throw();
extern TESObjectREFR* FUN_1400906e0(ExtraDataList const* self) throw();
extern void FUN_141caae90(BSMultiBoundRoom* self, BSOcclusionShape* apOccluder) throw();
extern void FUN_141cbc850(BSPortalGraph* self, BSOcclusionShape* apOccluder) throw();
extern BSPortal* FUN_140090c80(ExtraDataList* self) throw();
extern PortalLinkedRefData* FUN_140091d70(ExtraDataList* self) throw();
extern BSMultiBoundRoomView* FUN_140480930(RefHandle ahRef) throw();
extern BSPortal* FUN_14042e3f0(void* self, void*& kPos) throw();
extern void FUN_141cbc9e0(BSPortalGraph* self, BSPortal* apPortal) throw();

extern TES* DAT_145aa4288;
extern AnimationObjects* DAT_1459d75c0;
extern TESForm* DAT_1459d70a8;
extern TESForm* DAT_1459d6f00;
extern TESForm* DAT_1459d6ef8;
extern TESForm* DAT_1459d6f08;

struct WriteLockGuard {
    BSReadWriteLock* pLock;
    WriteLockGuard(BSReadWriteLock* p) : pLock(p) { FUN_141b109b0(pLock); }
    ~WriteLockGuard() { if (pLock) FUN_141b10c00(pLock); }
};

class TESObjectREFR : public TESForm {
public:
    char pad20[8];
    unsigned int uiHandleCount;
    char pad2c[0x8c];
    TESObjectCELL* pParentCell;
    char padB8[0x20];
    TESForm* pObjectReference;
    char padE8[0x18];
    ExtraDataList* spExtraList;

    void* Get3D() { return (*(void* (***)(TESObjectREFR*))this)[0x460 / 8](this); }
    bool IsWaterRef() { return (*(bool (***)(TESObjectREFR*))this)[0x188 / 8](this); }
    BGSDecalGroup* GetDecalGroup() { return (*(BGSDecalGroup* (***)(TESObjectREFR*))this)[0x618 / 8](this); }
    __forceinline RefHandle GetHandle()
    {
        if (!(uiHandleCount & 0x3ff))
            return DAT_1438cce04;
        RefHandle h;
        FUN_14000a8a0(h, this);
        return h;
    }
    void Release3DRelatedData();
};

class TESFormB : public TESForm {
public:
    char pad20[0x110];
    TESForm* pLinked;
    TESForm* GetLinked() const { return pLinked; }
};

class TESObjectREFR;
static inline TESForm* ResolveDecalForm(TESObjectREFR* r);

static inline BSPortal*& GetNext(PortalNode*& pos)
{
    BSPortal*& r = pos->pData;
    pos = pos->pNext;
    return r;
}

static inline PortalNode* FindPortalNode(PortalNode* pHead, BSPortal* pPortal)
{
    PortalNode* pos = pHead;
    while (pos) {
        PortalNode* cur = pos;
        if (pPortal == GetNext(pos))
            return cur;
    }
    return 0;
}

static inline TESForm* ResolveDecalForm(TESObjectREFR* r)
{
    TESForm* a = (r->pObjectReference && r->pObjectReference->cFormType == 9) ? r->pObjectReference : 0;
    if (a)
        return a;
    TESFormB* b = (r->pObjectReference && r->pObjectReference->cFormType == 0x33) ? (TESFormB*)r->pObjectReference : 0;
    return b ? b->GetLinked() : 0;
}

// src: PC_PDB_2019 0x140404710
void TESObjectREFR::Release3DRelatedData()
{
    if (!Get3D())
        return;
    bool bWater = IsWaterRef();
    if (bWater)
        FUN_1400feca0(DAT_145aa4288);
    RefHandle hRef = GetHandle();
    if (DAT_1459d75c0)
        FUN_140f8d1c0(DAT_1459d75c0, hRef);
    if (FUN_14047c9a0(this)) {
        ExtraDataList* pExtra = spExtraList;
        WriteLockGuard kGuard(&pExtra->kLock);
        FUN_1400804c0((BaseExtraList*)pExtra->kBase, 0xd4);
    }
    if (ResolveDecalForm(this) && !FUN_140153cc0(this)) {
        BGSDecalGroup* pGroup = GetDecalGroup();
        if (pGroup) {
            FUN_140183860(pGroup);
            FUN_14008d460(spExtraList, 0);
        }
        if (pParentCell && pParentCell->cCellState != 1)
            FUN_1403e2520(pParentCell, hRef);
    }
    if (pObjectReference && pObjectReference->cFormType == 0x13 && pParentCell) {
        FUN_140c8d6e0(*this);
        FUN_140d122a0(*this);
    }
    if (!pParentCell)
        return;
    if (DAT_1459d70a8 == pObjectReference)
        FUN_1403e2220(pParentCell, hRef);
    if (bWater)
        FUN_140410af0(this);
    if (pParentCell->cCellState != 1) {
        FUN_1403e1790(pParentCell, hRef, *this, true);
        FUN_1403e1d70(pParentCell, hRef);
        if (bWater)
            FUN_1403e2350(pParentCell, hRef);
    }
    if (pObjectReference)
        {
        TESBoundObject* pBase = (TESBoundObject*)pObjectReference;
        BaseVT* pVt = *(BaseVT**)pBase;
        pVt->pUnk318(pBase, Get3D());
    }
    BSPortalGraph* pGraph = FUN_1403c2980(pParentCell);
    if (!pGraph || !pObjectReference)
        return;
    if (pObjectReference == DAT_1459d6f00) {
        if (!(unsigned char)((uiFormFlags >> 14) & 1)) {
            BSMultiBoundRoom* pRoom = FUN_140090e70(spExtraList);
            if (pRoom)
                FUN_141cbc910(pGraph, pRoom);
        }
    } else if (pObjectReference == DAT_1459d6ef8) {
        BSOcclusionShape* pShape = FUN_140090b10(spExtraList);
        if (pShape) {
            if (FUN_1400906e0(spExtraList)) {
                TESObjectREFR* pBound = FUN_1400906e0(spExtraList);
                BSMultiBoundRoom* pRoom = FUN_140090e70(pBound->spExtraList);
                if (pRoom)
                    FUN_141caae90(pRoom, pShape);
                else
                    FUN_141cbc850(pGraph, pShape);
            } else {
                FUN_141cbc850(pGraph, pShape);
            }
        }
    } else if (pObjectReference == DAT_1459d6f08) {
        BSPortal* pPortal = FUN_140090c80(spExtraList);
        if (pPortal) {
            for (int i = 0; i < 2; i++) {
                PortalLinkedRefData* pData = FUN_140091d70(spExtraList);
                if (pData && pData->handles[i]) {
                    if (FUN_140480930(RefHandle(pData->handles[i]))) {
                        BSMultiBoundRoomView* pRoom = FUN_140480930(RefHandle(pData->handles[i]));
                        void* pPos = FindPortalNode(pRoom->pPortalHead, pPortal);
                        if (pPos)
                            FUN_14042e3f0(&pRoom->pPortalHead, pPos);
                        if (i == 0)
                            ((BSPortalView*)pPortal)->pLink0 = 0;
                        else
                            ((BSPortalView*)pPortal)->pLink1 = 0;
                    }
                } else {
                    FUN_141cbc9e0(pGraph, pPortal);
                }
            }
        }
    }
}
}   // namespace f4m_140404710
