// src/f4staging/f4blk_140510000_2_f5_mbsscraparray-bstarray-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new.h>

// @f4 0x1405123e0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1405123e0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern "C" float cosf(float);
extern "C" float sinf(float);

class TESForm {
public:
    virtual ~TESForm();
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    unsigned char formType;
    uint8_t unk1b;
    uint32_t unk1c;
};
class TESObjectREFR;
class TESObject;
class TESWorldSpace;
class TBO_InstanceData;
struct INSTANCE_FILTER;
class bhkPickData;
class NiAVObject;
class ExtraDataList;
class ContainerItemExtra;
struct CALCED_OBJECT;
class TESLeveledList;

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    static const BSUntypedPointerHandle hNull;
    unsigned int value;
};

template <class T, class U>
class BSPointerHandle : public U {
public:
    unsigned int QHandle() const { return this->value; }
};

class BSHandleRefObject {
public:
    struct Entry {
        virtual void unk00();
        virtual void Release();
        long refCount;
        uint32_t unk0c;
    } entry;
    void IncRef() {
        if (entry.refCount < 0) _InterlockedIncrement(&entry.refCount); else _InterlockedIncrement(&entry.refCount);
    }
    void DecRef() {
        if ((_InterlockedDecrement(&entry.refCount) & 0x3ff) == 0)
            entry.Release();
    }
};

class ExtraDataList {
public:
    long refCount;
    uint32_t unk04;
    ~ExtraDataList();
    void SetOverrideName(const char*);
    void SetCount(short);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetContainerReferenceHandle() const;
};

class ExtraDataPtr {
public:
    ExtraDataList* ptr;
    ExtraDataPtr() : ptr(0) {}
    ~ExtraDataPtr() {
        ExtraDataList* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->~ExtraDataList();
                MemoryManager::Instance().Deallocate(p, false);
            }
        }
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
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
    void* pParentCell;
    uint64_t unkc0;
    uint64_t unkc8;
    NiPoint3 position;
    uint32_t unkdc;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    ExtraDataList* spExtraList;
    short GetCalcLevel() const;
    unsigned short GetCalcLevel(bool) const;
    TESWorldSpace* GetWorldspace();
    void SetHealth(float);
    void IncRefCount() { IncRef(); }
    void DecRefCount() { DecRef(); }
};

class TESObject : public TESForm {
public:
    virtual ~TESObject();
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v0a();
    virtual void v0b(); virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v1a(); virtual void v1b(); virtual void v1c(); virtual void v1d(); virtual void v1e();
    virtual void v1f(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29(); virtual void v2a(); virtual void v2b(); virtual void v2c(); virtual void v2d();
    virtual bool IsBoundObject() const;
    virtual void vf2f();    virtual void vf30();    virtual void vf31();    virtual void vf32();    virtual void vf33();    virtual void vf34();    virtual void vf35();    virtual void vf36();    virtual void vf37();    virtual void vf38();    virtual void vf39();    virtual void vf3a();    virtual void vf3b();    virtual void vf3c();    virtual void vf3d();    virtual void vf3e();    virtual void vf3f();    virtual void vf40();    virtual void vf41();    virtual void vf42();    virtual void vf43();    virtual void vf44();    virtual void vf45();    virtual void vf46();    virtual void vf47();    virtual void vf48();    virtual void vf49();    virtual void vf4a();    virtual void vf4b();    virtual void vf4c();    virtual void vf4d();    virtual void vf4e();    virtual void vf4f();    virtual void vf50();    virtual void vf51();    virtual void vf52();    virtual void vf53();    virtual void vf54();    virtual void vf55();    virtual void vf56();    virtual void vf57();    virtual void vf58();    virtual void vf59();
    virtual bool IsStackable();
};

enum LeveledListAllBelowForce { LLABF_None = 0 };

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() {}
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned int i) { return QBuffer()[i]; }
    ~BSScrapArray() {
        if (this->data) {
            if (this->size) {
                T* p = static_cast<T*>(this->data);
                const unsigned int count = this->size;
                for (unsigned int n = 0; n != count; ++n, ++p)
                    p->~T();
            }
            this->Deallocate();
            this->size = 0;
        }
    }
};

class ContainerItemExtra {
public:
    ~ContainerItemExtra();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct InstanceDataBlock {
    unsigned int unk00;
    unsigned short unk04;
    unsigned char unk06;
    unsigned char pad07;
    BSScrapArray<unsigned int> arr;
    InstanceDataBlock() : unk00(0), unk04(0), unk06(0) {}
};

struct CALCED_OBJECT {
    void* object;
    const char* overrideName;
    int count;
    uint32_t unk14;
    ContainerItemExtra extra;
    InstanceDataBlock instanceData;
};

class TESLeveledList {
public:
    void CalculateCurrentFormList(unsigned short, unsigned short, BSScrapArray<CALCED_OBJECT>&, LeveledListAllBelowForce, bool, INSTANCE_FILTER*, const char*);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class TESBoundObject : public TESObject {
public:
    float GetBoundSize() const;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    TESLeveledList leveledList;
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
};

class TESHealthForm : public TESForm {
public:
    static unsigned int GetFormHealth(const TESForm*, const TBO_InstanceData*);
};

class TES {
public:
    bool IsCoordInLoadedArea(const NiPoint3&);
    NiAVObject* Pick(bhkPickData&);
};

class CFilter {
public:
    CFilter(unsigned int v) { value = v; }
    unsigned int value;
};

class bhkPickData {
public:
    struct Picked {
        virtual void unk00();
        virtual void unk08();
        virtual void unk10();
        virtual void DeleteThis();
        long countAndFlags;
    };
    bhkPickData(CFilter, const NiPoint3&, const NiPoint3&);
    bool HasHit() const;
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
    Picked* pickedRef;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    ~bhkPickData() { ReleasePicked(); }
    void ReleasePicked() {
        Picked* ref = pickedRef;
        if (!ref)
            return;
        if (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(&ref->countAndFlags) + 2) == 0)
            return;
        long expected;
        long updated;
        do {
            expected = ref->countAndFlags;
            updated = (expected & 0xffff0000) | ((expected - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&ref->countAndFlags, updated, expected) != expected);
        if ((uint16_t)updated == 0)
            ref->DeleteThis();
    }
};

class NiAVObject {
public:
    virtual ~NiAVObject();
};

struct NEW_REFR_DATA {
    virtual void Unk00();
    NiPoint3 position;
    NiPoint3 rotation;
    void* objectForm;
    void* pParentCell;
    void* worldSpace;
    void* unk38;
    void* unk40a;
    void* unk40b;
    ExtraDataPtr spExtra;
    void* unk58;
    void* unk60;
    uint16_t unk68;
    unsigned char forcePersist;
    unsigned char unk6b;
    unsigned char unk6c;
    unsigned char unk6d;

    NEW_REFR_DATA(const NiPoint3& pos, const NiPoint3& rot, void* form, TESWorldSpace* ws, void* cell, void* extra, bool persist)
        : position(pos), rotation(rot), objectForm(form), pParentCell(cell), worldSpace(ws),
          unk38(0), unk40a(0), unk40b(0), unk58(extra), unk60(0), unk68(0),
          forcePersist(persist), unk6b(1), unk6c(1), unk6d(0) {}
};

class TESDataHandler {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > CreateReferenceAtLocation(NEW_REFR_DATA&);
};


template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];


template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& h, NiPointer<T>& out);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& h, NiPointer<T>& out);
};

// Pointer handle table look-ups (0x14000ab60 clears a stale handle; 0x14000ac90 takes a const handle).
template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& h, NiPointer<T>& out) {
    const unsigned int iBits = h.value;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        out = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!rEntry.IsValid(iAge)
            || ((unsigned int)out->entry.refCount >> 11) != iIndex) {
            h.value = 0;
            out = 0;
        }
    } else {
        out = 0;
    }
    return static_cast<T*>(out) != 0;
}
template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& h, NiPointer<T>& out) {
    const uint32_t iBits = h.value;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        out = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!rEntry.IsValid(iAge)
            || ((unsigned int)out->entry.refCount >> 11) != iIndex) {
            out = 0;
        }
    } else {
        out = 0;
    }
    return !!static_cast<T*>(out);
}


extern const float DAT_1459da0e8;
extern TES* DAT_145aa4288;
extern TESDataHandler* DAT_1458cf080;
extern int DAT_1438cce04;
extern BSTArrayHeapAllocator DAT_1459da0c0;
extern unsigned int DAT_1459da0c8;
extern BSTArrayBase DAT_1459da0d0;

namespace BSRandom {
    float Float0To1();
}



// Appends a newly placed reference handle to the scratch handle array.
class ScriptUtilHelper {
public:
    static void StoreHandle(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& handle) {
        unsigned int index = DAT_1459da0d0.AddUninitialized(
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&DAT_1459da0c0),
            DAT_1459da0c8, sizeof(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >));
        if (index != 0xffffffffu) {
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* slot =
                static_cast<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >*>(DAT_1459da0c0.data) + index;
            new (slot) BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(handle);
        }
    }
};


namespace ScriptUtil {
__forceinline NiPointer<TESObjectREFR> GetRefPtr(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& h) { NiPointer<TESObjectREFR> sp; BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(h, sp); return sp; }
}
namespace ScriptUtil {

// src: PC_PDB_2019 0x1405123e0
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > PlaceAtMeFunctionBase(
    TESObjectREFR* apPlaceAtRef, TESObject* apObject, unsigned int aiCount,
    NiPoint3 const& arCenter, NiPoint3 const& arRotation, float afHealthPerc,
    bool abForcePersist, bool abForceZ)
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hplacedref;
    hplacedref.value = 0;
    if (DAT_1459da0c0.data != 0) {
        int __kp0 = 0; int __kp1 = 0;
        (void)__kp0;
        int __kp147 = 0; (void)__kp1;
        int __kp2 = 0; (void)__kp2;
        int __kp3 = 0; (void)__kp3;
        int __kp4 = 0; (void)__kp4;
        int __kp5 = 0; (void)__kp5;
        int __kp6 = 0; (void)__kp6;
        int __kp7 = 0; (void)__kp7;
        int __kp8 = 0; (void)__kp8;
        int __kp9 = 0; (void)__kp9;
        int __kp10 = 0; (void)__kp10;
        int __kp11 = 0; (void)__kp11;
        int __kp12 = 0; (void)__kp12;
        int __kp13 = 0; (void)__kp13;
        int __kp14 = 0; (void)__kp14;
        int __kp15 = 0; (void)__kp15;
        int __kp16 = 0; (void)__kp16;
        int __kp17 = 0; (void)__kp17;
        int __kp18 = 0; (void)__kp18;
        int __kp19 = 0; (void)__kp19;
        int __kp20 = 0; (void)__kp20;
        int __kp21 = 0; (void)__kp21;
        int __kp22 = 0; (void)__kp22;
        int __kp23 = 0; (void)__kp23;
        int __kp24 = 0; (void)__kp24;
        int __kp25 = 0; (void)__kp25;
        int __kp26 = 0; (void)__kp26;
        int __kp27 = 0; (void)__kp27;
        int __kp28 = 0; (void)__kp28;
        int __kp29 = 0; (void)__kp29;
        int __kp30 = 0; (void)__kp30;
        int __kp31 = 0; (void)__kp31;
        int __kp32 = 0; (void)__kp32;
        int __kp33 = 0; (void)__kp33;
        int __kp34 = 0; (void)__kp34;
        int __kp35 = 0; (void)__kp35;
        int __kp36 = 0; (void)__kp36;
        int __kp37 = 0; (void)__kp37;
        int __kp38 = 0; (void)__kp38;
        int __kp39 = 0; (void)__kp39;
        int __kp40 = 0; (void)__kp40;
        int __kp41 = 0; (void)__kp41;
        int __kp42 = 0; (void)__kp42;
        int __kp43 = 0; (void)__kp43;
        int __kp44 = 0; (void)__kp44;
        int __kp45 = 0; (void)__kp45;
        int __kp46 = 0; (void)__kp46;
        int __kp47 = 0; (void)__kp47;
        int __kp48 = 0; (void)__kp48;
        int __kp49 = 0; (void)__kp49;
        int __kp50 = 0; (void)__kp50;
        int __kp51 = 0; (void)__kp51;
        int __kp52 = 0; (void)__kp52;
        int __kp53 = 0; (void)__kp53;
        int __kp54 = 0; (void)__kp54;
        int __kp55 = 0; (void)__kp55;
        int __kp56 = 0; (void)__kp56;
        int __kp57 = 0; (void)__kp57;
        int __kp58 = 0; (void)__kp58;
        int __kp59 = 0; (void)__kp59;
        int __kp60 = 0; (void)__kp60;
        int __kp61 = 0; (void)__kp61;
        int __kp62 = 0; (void)__kp62;
        int __kp63 = 0; (void)__kp63;
        int __kp64 = 0; (void)__kp64;
        int __kp65 = 0; (void)__kp65;
        int __kp66 = 0; (void)__kp66;
        int __kp67 = 0; (void)__kp67;
        int __kp68 = 0; (void)__kp68;
        int __kp69 = 0; (void)__kp69;
        int __kp70 = 0; (void)__kp70;
        int __kp71 = 0; (void)__kp71;
        int __kp72 = 0; (void)__kp72;
        int __kp73 = 0; (void)__kp73;
        int __kp74 = 0; (void)__kp74;
        int __kp75 = 0; (void)__kp75;
        int __kp76 = 0; (void)__kp76;
        int __kp77 = 0; (void)__kp77;
        int __kp78 = 0; (void)__kp78;
        int32_t __kp79 = 0; (void)__kp79;
        int __kp80 = 0; (void)__kp80;
        int __kp81 = 0; (void)__kp81;
        int __kp82 = 0; (void)__kp82;
        int __kp83 = 0; (void)__kp83;
        int __kp84 = 0; (void)__kp84;
        int __kp85 = 0; (void)__kp85;
        int __kp86 = 0; (void)__kp86;
        int __kp87 = 0; (void)__kp87;
        int __kp88 = 0; (void)__kp88;
        int __kp89 = 0; (void)__kp89;
        int __kp90 = 0; (void)__kp90;
        int __kp91 = 0; (void)__kp91;
        int __kp92 = 0; (void)__kp92;
        int __kp93 = 0; (void)__kp93;
        int __kp94 = 0; (void)__kp94;
        int __kp95 = 0; (void)__kp95;
        int __kp96 = 0; (void)__kp96;
        int __kp97 = 0; (void)__kp97;
        int __kp98 = 0; (void)__kp98;
        int __kp99 = 0; (void)__kp99;
        int __kp100 = 0; (void)__kp100;
        int __kp101 = 0; (void)__kp101;
        int __kp102 = 0; (void)__kp102;
        int __kp103 = 0; (void)__kp103;
        int __kp104 = 0; (void)__kp104;
        int __kp105 = 0; (void)__kp105;
        int __kp106 = 0; (void)__kp106;
        int __kp107 = 0; (void)__kp107;
        int __kp108 = 0; (void)__kp108;
        int __kp109 = 0; (void)__kp109;
        int __kp110 = 0; (void)__kp110;
        int __kp111 = 0; (void)__kp111;
        int __kp112 = 0; (void)__kp112;
        int __kp113 = 0; (void)__kp113;
        int __kp114 = 0; (void)__kp114;
        int __kp115 = 0; (void)__kp115;
        int __kp116 = 0; (void)__kp116;
        int __kp117 = 0; (void)__kp117;
        int __kp118 = 0; (void)__kp118;
        int __kp119 = 0; (void)__kp119;
        int __kp120 = 0; (void)__kp120;
        int __kp121 = 0; (void)__kp121;
        int __kp122 = 0; (void)__kp122;
        int __kp123 = 0; (void)__kp123;
        int __kp124 = 0; (void)__kp124;
        int __kp125 = 0; (void)__kp125;
        int __kp126 = 0; (void)__kp126;
        int __kp127 = 0; (void)__kp127;
        int __kp128 = 0; (void)__kp128;
        int __kp129 = 0; (void)__kp129;
        int __kp130 = 0; (void)__kp130;
        int __kp131 = 0; (void)__kp131;
        int __kp132 = 0; (void)__kp132;
        int __kp133 = 0; (void)__kp133;
        int __kp134 = 0; (void)__kp134;
        int __kp135 = 0; (void)__kp135;
        int __kp136 = 0; (void)__kp136;
        int __kp137 = 0; (void)__kp137;
        int __kp138 = 0; (void)__kp138;
        int __kp139 = 0; (void)__kp139;
        int __kp140 = 0; (void)__kp140;
        int __kp141 = 0; (void)__kp141;
        int __kp142 = 0; (void)__kp142;
        int __kp143 = 0; (void)__kp143;
        int __kp144 = 0; (void)__kp144;
        int __kp145 = 0; (void)__kp145;
        int __kp146 = 0; (void)__kp146;
         (void)__kp147;
        int __kp148 = 0; (void)__kp148;
        int __kp149 = 0; (void)__kp149;
        int __kp150 = 0; (void)__kp150;
        int __kp151 = 0; (void)__kp151;
        int __kp152 = 0; (void)__kp152;
        int __kp153 = 0; (void)__kp153;
        int __kp154 = 0; (void)__kp154;
        int __kp155 = 0; (void)__kp155;
        int __kp156 = 0; (void)__kp156;
        int __kp157 = 0; (void)__kp157;
        int __kp159 = 0; (void)__kp159;
        int __kp158 = 0; (void)__kp158;
        int __kp160 = 0; (void)__kp160;
        int __kp161 = 0; (void)__kp161;
        int __kp162 = 0; (void)__kp162;
        int __kp163 = 0; (void)__kp163;
        int __kp164 = 0; (void)__kp164;
        int __kp165 = 0; (void)__kp165;
        int __kp166 = 0; (void)__kp166;
        int __kp167 = 0; (void)__kp167;
        int __kp168 = 0; (void)__kp168;
        int __kp169 = 0; (void)__kp169;
        int __kp170 = 0; (void)__kp170;
        int __kp171 = 0; (void)__kp171;
        int __kp172 = 0; (void)__kp172;
        int __kp173 = 0; (void)__kp173;
        int __kp174 = 0; (void)__kp174;
        int __kp175 = 0; (void)__kp175;
        int __kp176 = 0; (void)__kp176;
        int __kp177 = 0; (void)__kp177;
        int __kp178 = 0; (void)__kp178;
        int __kp179 = 0; (void)__kp179;
        int __kp180 = 0; (void)__kp180;
        int __kp181 = 0; (void)__kp181;
        int __kp182 = 0; (void)__kp182;
        int __kp183 = 0; (void)__kp183;
        int __kp184 = 0; (void)__kp184;
        int __kp185 = 0; (void)__kp185;
        int __kp186 = 0; (void)__kp186;
        int __kp187 = 0; (void)__kp187;
        int __kp188 = 0; (void)__kp188;
        int __kp189 = 0; (void)__kp189;
        int __kp190 = 0; (void)__kp190;
        int __kp191 = 0; (void)__kp191;
        int __kp192 = 0; (void)__kp192;
        int __kp193 = 0; (void)__kp193;
        int __kp194 = 0; (void)__kp194;
        int __kp195 = 0; (void)__kp195;
        int __kp196 = 0; (void)__kp196;
        int __kp197 = 0; (void)__kp197;
        int __kp198 = 0; (void)__kp198;
        int __kp199 = 0; (void)__kp199;
        int __kp200 = 0; (void)__kp200;
        int __kp201 = 0; (void)__kp201;
        int __kp202 = 0; (void)__kp202;
        int __kp203 = 0; (void)__kp203;
        int __kp204 = 0; (void)__kp204;
        int __kp205 = 0; (void)__kp205;
        int __kp206 = 0; (void)__kp206;
        int __kp207 = 0; (void)__kp207;
        int __kp208 = 0; (void)__kp208;
        int __kp209 = 0; (void)__kp209;
        int __kp210 = 0; (void)__kp210;
        int __kp211 = 0; (void)__kp211;
        int __kp212 = 0; (void)__kp212;
        int __kp213 = 0; (void)__kp213;
        int32_t __kp214 = 0; (void)__kp214;
        int __kp215 = 0; (void)__kp215;
        int __kp216 = 0; (void)__kp216;
        int __kp217 = 0; (void)__kp217;
        int __kp218 = 0; (void)__kp218;
        int __kp219 = 0; (void)__kp219;
        int __kp220 = 0; (void)__kp220;
        int __kp221 = 0; (void)__kp221;
        int __kp222 = 0; (void)__kp222;
        int __kp223 = 0; (void)__kp223;
        int __kp224 = 0; (void)__kp224;
        int __kp225 = 0; (void)__kp225;
        int __kp226 = 0; (void)__kp226;
        int __kp227 = 0; (void)__kp227;
        int __kp228 = 0; (void)__kp228;
        int __kp229 = 0; (void)__kp229;
        int __kp230 = 0; (void)__kp230;
        int __kp231 = 0; (void)__kp231;
        int __kp232 = 0; (void)__kp232;
        int __kp233 = 0; (void)__kp233;
        int __kp234 = 0; (void)__kp234;
        int __kp235 = 0; (void)__kp235;
        int __kp236 = 0; (void)__kp236;
        int __kp237 = 0; (void)__kp237;
        int __kp238 = 0; (void)__kp238;
        int __kp239 = 0; (void)__kp239;
        int __kp240 = 0; (void)__kp240;
        int __kp241 = 0; (void)__kp241;
        int __kp242 = 0; (void)__kp242;
        int __kp243 = 0; (void)__kp243;
        int __kp244 = 0; (void)__kp244;
        int __kp245 = 0; (void)__kp245;
        int __kp246 = 0; (void)__kp246;
        int __kp247 = 0; (void)__kp247;
        int __kp248 = 0; (void)__kp248;
        int __kp249 = 0; (void)__kp249;
        int __kp250 = 0; (void)__kp250;
        int __kp251 = 0; (void)__kp251;
        int __kp252 = 0; (void)__kp252;
        int __kp253 = 0; (void)__kp253;
        int __kp254 = 0; (void)__kp254;
        int __kp255 = 0; (void)__kp255;
        DAT_1459da0c0.Deallocate();
        DAT_1459da0d0.size = 0;
    }
    if (apPlaceAtRef && apObject) {
            NiPointer<TESObjectREFR> spplacedref;
            NiPointer<TESObjectREFR> spplaceatref(GetRefPtr(apPlaceAtRef->spExtraList->GetContainerReferenceHandle()));
            if (!spplaceatref) {
                spplaceatref = apPlaceAtRef;
            }

            NiPoint3 kCenter = arCenter;
            NiPoint3 kRot = arRotation;
            NiPoint3 pointArray[9];
            pointArray[0] = kCenter;
            float angle = BSRandom::Float0To1() * DAT_1459da0e8;
            NiPoint3* p = &pointArray[1];
            for (int i = 0; i < 8; ++i) {
                NiPoint3* cur = p++;
                NiPoint3 dir;
                dir.x = cosf(angle);
                dir.y = sinf(angle);
                dir.z = 0.0f;
                dir *= 100.0f;
                angle += DAT_1459da0e8;
                *cur = kCenter + dir;
            }

            if (apObject->formType == 0x2e || apObject->formType == 0x38) {
                unsigned short calcLevel = apPlaceAtRef->GetCalcLevel();
                BSScrapArray<CALCED_OBJECT> calcobjA;
                calcobjA.InitialReserve(
                    BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&calcobjA), 0x10, 0x58);
                static_cast<TESBoundObject*>(apObject)->leveledList.CalculateCurrentFormList(
                    calcLevel, (unsigned short)aiCount, calcobjA, LLABF_None, true, 0, 0);
                for (unsigned int index = 0; index < calcobjA.size; ++index) {
                    if (calcobjA[index].object && calcobjA[index].count > 0) {
                        do {
                            NEW_REFR_DATA refData(kCenter, kRot, calcobjA[index].object,
                                spplaceatref->GetWorldspace(), spplaceatref->pParentCell,
                                &calcobjA[index].instanceData, (abForcePersist));

                            hplacedref = DAT_1458cf080->CreateReferenceAtLocation(refData);
                            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hplacedref, spplacedref);
                            ScriptUtilHelper::StoreHandle(hplacedref);

                            if (calcobjA[index].overrideName && spplacedref)
                                spplacedref->spExtraList->SetOverrideName(calcobjA[index].overrideName);
                            if (static_cast<TESObject*>(calcobjA[index].object)->IsStackable() && spplacedref) {
                                spplacedref->spExtraList->SetCount((short)calcobjA[index].count);
                                calcobjA[index].count = 0;
                            } else {
                                --calcobjA[index].count;
                            }
                        } while (calcobjA[index].count > 0);
                    }
                }
            } else {
                if (apObject->IsBoundObject()) {
                    unsigned int health = TESHealthForm::GetFormHealth(apObject, 0);
                    bool skipRaycast = false;
                    if (!DAT_145aa4288->IsCoordInLoadedArea(spplaceatref->position))
                        skipRaycast = true;
                    int pointIndex = 0;
                    for (unsigned int iter = 0; iter < aiCount; ++iter) {
                        NiPoint3 placePos;
                        if (pointIndex != 0 && !skipRaycast && DAT_145aa4288->IsCoordInLoadedArea(pointArray[pointIndex])) {
                            NiPoint3 from = arCenter;
                            if (abForceZ) from.z += 64.0f;
                            float fx = from.x, fy = from.y, fz = from.z;
                            float tx = pointArray[pointIndex].x, ty = pointArray[pointIndex].y, tz = pointArray[pointIndex].z;
                            NiPoint3 to(tx, ty, tz);
                            if (abForceZ) { tz += 64.0f; to.z = tz; }
                            CFilter filter(0x3002a);
                            bhkPickData pd(filter, from, to);
                            DAT_145aa4288->Pick(pd);
                            placePos = NiPoint3(tx, ty, tz);
                            if (pd.HasHit()) {
                                NiPoint3 delta(tx - fx, ty - fy, tz - fz);
                                if ((__int64)apObject < 0) delta.Unitize(); else delta.Unitize();
                                float boundSize = static_cast<TESBoundObject*>(apObject)->GetBoundSize();
                                placePos.x -= delta.x * boundSize;
                                placePos.y -= delta.y * boundSize;
                            }
                            placePos.z = (abForceZ) ? spplaceatref->position.z : arCenter.z;
                        } else {
                            placePos = arCenter;
                        }

                        InstanceDataBlock refDataList;
                        refDataList.unk00 = apPlaceAtRef->GetCalcLevel(false);

                        NEW_REFR_DATA refData(placePos, kRot, apObject,
                            spplaceatref->GetWorldspace(), spplaceatref->pParentCell,
                            &refDataList, abForcePersist);

                        hplacedref = DAT_1458cf080->CreateReferenceAtLocation(refData);
                        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hplacedref, spplacedref);
                        ScriptUtilHelper::StoreHandle(hplacedref);
                        if (!spplacedref) {
                            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hNull;
                            hNull.value = BSUntypedPointerHandle<21, 5>::hNull.value;
                            return hNull;
                        }
                        if (health != 0)
                            spplacedref->SetHealth((float)health * afHealthPerc);
                        ++pointIndex;
                        if (pointIndex == 9) {
                            int __kp0 = 0; int __kp69 = 0;
                            int __kp70 = 0;
                            (void)__kp0;
                            int __kp1 = 0; (void)__kp1;
                            int __kp2 = 0; (void)__kp2;
                            int __kp3 = 0; (void)__kp3;
                            int __kp4 = 0; (void)__kp4;
                            int __kp5 = 0; (void)__kp5;
                            int __kp6 = 0; (void)__kp6;
                            int __kp7 = 0; (void)__kp7;
                            int __kp8 = 0; (void)__kp8;
                            int32_t __kp9 = 0; (void)__kp9;
                            int __kp10 = 0; (void)__kp10;
                            int __kp11 = 0; (void)__kp11;
                            int __kp12 = 0; (void)__kp12;
                            int __kp13 = 0; (void)__kp13;
                            int __kp14 = 0; (void)__kp14;
                            int __kp15 = 0; (void)__kp15;
                            int __kp16 = 0; (void)__kp16;
                            int __kp17 = 0; (void)__kp17;
                            int __kp18 = 0; (void)__kp18;
                            int __kp19 = 0; (void)__kp19;
                            int __kp20 = 0; (void)__kp20;
                            int __kp21 = 0; (void)__kp21;
                            int __kp22 = 0; (void)__kp22;
                            int __kp23 = 0; (void)__kp23;
                            int __kp24 = 0; (void)__kp24;
                            int __kp25 = 0; (void)__kp25;
                            int __kp26 = 0; (void)__kp26;
                            int __kp27 = 0; (void)__kp27;
                            int __kp28 = 0; (void)__kp28;
                            int __kp29 = 0; (void)__kp29;
                            int __kp30 = 0; (void)__kp30;
                            int __kp31 = 0; (void)__kp31;
                            int __kp32 = 0; (void)__kp32;
                            int __kp33 = 0; (void)__kp33;
                            int __kp34 = 0; (void)__kp34;
                            int __kp35 = 0; (void)__kp35;
                            int __kp36 = 0; (void)__kp36;
                            int __kp37 = 0; (void)__kp37;
                            int __kp38 = 0; (void)__kp38;
                            int __kp39 = 0; (void)__kp39;
                            int __kp40 = 0; (void)__kp40;
                            int __kp41 = 0; (void)__kp41;
                            int __kp42 = 0; (void)__kp42;
                            int __kp43 = 0; (void)__kp43;
                            int __kp44 = 0; (void)__kp44;
                            int __kp45 = 0; (void)__kp45;
                            int __kp46 = 0; (void)__kp46;
                            int __kp47 = 0; (void)__kp47;
                            int __kp48 = 0; (void)__kp48;
                            int __kp49 = 0; (void)__kp49;
                            int __kp50 = 0; (void)__kp50;
                            int __kp51 = 0; (void)__kp51;
                            int __kp52 = 0; (void)__kp52;
                            int __kp53 = 0; (void)__kp53;
                            int __kp54 = 0; (void)__kp54;
                            int __kp55 = 0; (void)__kp55;
                            int __kp56 = 0; (void)__kp56;
                            int __kp57 = 0; (void)__kp57;
                            int __kp58 = 0; (void)__kp58;
                            int __kp59 = 0; (void)__kp59;
                            int __kp60 = 0; (void)__kp60;
                            int __kp61 = 0; (void)__kp61;
                            int __kp62 = 0; (void)__kp62;
                            int __kp63 = 0; (void)__kp63;
                            int __kp64 = 0; (void)__kp64;
                            int __kp65 = 0; (void)__kp65;
                            int __kp66 = 0; (void)__kp66;
                            int __kp67 = 0; (void)__kp67;
                            int __kp68 = 0; (void)__kp68;
                             (void)__kp69;
                             (void)__kp70;
                            int __kp71 = 0; (void)__kp71;
                            int __kp72 = 0; (void)__kp72;
                            int __kp73 = 0; (void)__kp73;
                            int __kp74 = 0; (void)__kp74;
                            int __kp75 = 0; (void)__kp75;
                            int __kp76 = 0; (void)__kp76;
                            int __kp77 = 0; (void)__kp77;
                            int __kp78 = 0; (void)__kp78;
                            int __kp79 = 0; (void)__kp79;
                            int __kp80 = 0; (void)__kp80;
                            int __kp81 = 0; (void)__kp81;
                            int __kp82 = 0; (void)__kp82;
                            int __kp83 = 0; (void)__kp83;
                            int __kp84 = 0; (void)__kp84;
                            int __kp85 = 0; (void)__kp85;
                            int __kp86 = 0; (void)__kp86;
                            int __kp87 = 0; (void)__kp87;
                            int __kp88 = 0; (void)__kp88;
                            int __kp89 = 0; (void)__kp89;
                            int __kp90 = 0; (void)__kp90;
                            int __kp91 = 0; (void)__kp91;
                            int __kp92 = 0; (void)__kp92;
                            int __kp93 = 0; (void)__kp93;
                            int __kp94 = 0; (void)__kp94;
                            int __kp95 = 0; (void)__kp95;
                            int __kp96 = 0; (void)__kp96;
                            int __kp97 = 0; (void)__kp97;
                            int __kp98 = 0; (void)__kp98;
                            int __kp99 = 0; (void)__kp99;
                            int __kp100 = 0; (void)__kp100;
                            int __kp101 = 0; (void)__kp101;
                            int __kp102 = 0; (void)__kp102;
                            int __kp103 = 0; (void)__kp103;
                            int __kp104 = 0; (void)__kp104;
                            int __kp105 = 0; (void)__kp105;
                            int __kp106 = 0; (void)__kp106;
                            int __kp107 = 0; (void)__kp107;
                            int __kp108 = 0; (void)__kp108;
                            int __kp109 = 0; (void)__kp109;
                            int __kp110 = 0; (void)__kp110;
                            int __kp111 = 0; (void)__kp111;
                            int __kp112 = 0; (void)__kp112;
                            int __kp113 = 0; (void)__kp113;
                            int __kp114 = 0; (void)__kp114;
                            int __kp115 = 0; (void)__kp115;
                            int __kp116 = 0; (void)__kp116;
                            int __kp117 = 0; (void)__kp117;
                            int __kp118 = 0; (void)__kp118;
                            int __kp119 = 0; (void)__kp119;
                            int __kp120 = 0; (void)__kp120;
                            int __kp121 = 0; (void)__kp121;
                            int __kp122 = 0; (void)__kp122;
                            int __kp123 = 0; (void)__kp123;
                            int __kp124 = 0; (void)__kp124;
                            int __kp125 = 0; (void)__kp125;
                            int __kp126 = 0; (void)__kp126;
                            int __kp127 = 0; (void)__kp127;
                            int __kp128 = 0; (void)__kp128;
                            int __kp129 = 0; (void)__kp129;
                            int __kp130 = 0; (void)__kp130;
                            int __kp131 = 0; (void)__kp131;
                            int __kp132 = 0; (void)__kp132;
                            int __kp133 = 0; (void)__kp133;
                            int __kp134 = 0; (void)__kp134;
                            int __kp135 = 0; (void)__kp135;
                            int __kp136 = 0; (void)__kp136;
                            int __kp137 = 0; (void)__kp137;
                            int __kp138 = 0; (void)__kp138;
                            int __kp139 = 0; (void)__kp139;
                            int __kp140 = 0; (void)__kp140;
                            int __kp141 = 0; (void)__kp141;
                            int __kp142 = 0; (void)__kp142;
                            int __kp143 = 0; (void)__kp143;
                            int __kp144 = 0; (void)__kp144;
                            int __kp145 = 0; (void)__kp145;
                            int __kp146 = 0; (void)__kp146;
                            int __kp147 = 0; (void)__kp147;
                            int __kp148 = 0; (void)__kp148;
                            int __kp149 = 0; (void)__kp149;
                            int __kp150 = 0; (void)__kp150;
                            int __kp151 = 0; (void)__kp151;
                            int __kp152 = 0; (void)__kp152;
                            int __kp153 = 0; (void)__kp153;
                            int __kp154 = 0; (void)__kp154;
                            int __kp155 = 0; (void)__kp155;
                            int __kp156 = 0; (void)__kp156;
                            int __kp157 = 0; (void)__kp157;
                            int __kp158 = 0; (void)__kp158;
                            int __kp159 = 0; (void)__kp159;
                            pointIndex = 0;
                        }
                    }
                }
            }
    }
    return hplacedref;
}

}
}   // namespace f4m_1405123e0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
