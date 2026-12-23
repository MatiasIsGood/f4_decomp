// src/f4staging/f4blk_140d30000_6_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <stdlib.h>
#include <string.h>

// @f4 0x140d36e50
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140d36e50 {
#define BSTARRAY_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void __stdcall CoUninitialize();

class VBase {
public:
    virtual ~VBase() {}
};

class MainInstance : public VBase {
public:
    uint8_t pad_08[0x20];
    bool bActive;
};

class TESInstance : public VBase {
public:
    uint8_t pad_08[0x90];
    void* pField98;
};

class VSlot2 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
};

class VSlot3 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
};

class SimpleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~SimpleArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class ArraySingleton {
public:
    void* pUnk00;
    SimpleArray items;
};

class INIPrefAccess : public SettingT<INIPrefSettingCollection> {
public:
    static __forceinline void WritePrefs() {
        InitCollection();
        INIPrefSettingCollection* pSrc = pCollection;
        InitCollection();
        const char* pName = pSrc->pSettingFile;
        INIPrefSettingCollection* pDst = pCollection;
        if (pName) {
            if (pName != pDst->pSettingFile)
                strcpy_s(pDst->pSettingFile, 0x104, pName);
        } else {
            pDst->pSettingFile[0] = 0;
        }
        if (pDst->Open(true)) {
            static_cast<INIPrefAccess*>(static_cast<void*>(pDst));
            // WriteSettings is protected on SettingCollection; call via helper
            WriteProtected(pDst);
            pDst->Close();
        }
    }
    struct CollectionAccess : public SettingCollection<Setting> {
        static __forceinline void CallWrite(SettingCollection<Setting>* p) {
            static_cast<CollectionAccess*>(p)->WriteSettings();
        }
    };
    static __forceinline void WriteProtected(SettingCollection<Setting>* p) {
        CollectionAccess::CallWrite(p);
    }
};

class GameSettingAccess : public SettingT<GameSettingCollection> {
public:
    static __forceinline void ClearSettings() {
        InitCollection();
        pCollection->Clear();
    }
};

static __forceinline void ReleaseNiRef(NiRefObject*& apPtr) {
    NiRefObject* p = apPtr;
    if (p) {
        apPtr = 0;
        p->DecRefCount();
    }
}

struct ScopedMemContext {
    uint32_t uiPrev;
    __forceinline ScopedMemContext(uint32_t auiCtx) { uiPrev = DAT_146a8c9c0; DAT_146a8c9c0 = auiCtx; }
    __forceinline ~ScopedMemContext() { DAT_146a8c9c0 = uiPrev; }
};

class Main {
public:
    static void Shutdown();
};

extern MainInstance* DAT_145aa4278;
extern void* DAT_145aa46f0;
extern void* DAT_145a5fe10;
extern void* DAT_145fff088;
extern void* DAT_1458cee90;
extern uint32_t DAT_1458cd0c8;
extern uint8_t DAT_1458cd0a8;
extern "C" void DAT_142b51850();
extern void* DAT_1458e0ae8;
extern uint8_t DAT_1437905d8;
extern void* DAT_145a59110;
extern VBase* DAT_1458e2a30;
extern VBase* DAT_1458ceb30;
extern void* DAT_1458d32f0;
extern void* DAT_145a6ad70;
extern ArraySingleton* DAT_145a6bd90;
extern VBase* DAT_1458cee98;
extern NiRefObject* DAT_145aa4360;
extern NiRefObject* DAT_145aa4368;
extern TESInstance* DAT_145aa4288;
extern VBase* DAT_1459db980;
extern VBase* DAT_1458d3300;
extern NiRefObject* DAT_14609a030;
extern VBase* DAT_1458d3308;
extern VBase* DAT_1458cd038;
extern VBase* DAT_145a5cd60;
extern ArraySingleton* DAT_145a6ab60;
extern void* DAT_1458d4980;
extern void* DAT_1458d4660;
extern void* DAT_1458d4bd0;
extern void* DAT_1458d0ac0;
extern void* DAT_145a6bda8;
extern VBase* DAT_145aa4720;
extern VBase* DAT_145aa4700;
extern void* DAT_145a6bdb0;
extern void* DAT_145aa4728;
extern VBase* DAT_145a6bd98;
extern void* DAT_1458d0af8;
extern void* DAT_1458d0880;
extern void* DAT_1459d9dc8;
extern void* DAT_1458d0890;
extern VBase* DAT_145aa4738;
extern void* DAT_1458d0a98;
extern void* DAT_1459da210;
extern void* DAT_1458d0780;
extern void* DAT_145be8060;
extern VBase* DAT_1458d0ad0;
extern void* DAT_1458d0ae0;
extern VBase* DAT_145aa4710;
extern void* DAT_1459d75c0;
extern VBase* DAT_1458d32f8;
extern VBase* DAT_1458d0778;
extern void* DAT_1459d75c8;
extern uint8_t DAT_1461e0900;
extern void* DAT_1459d96a0;
extern void* DAT_1458ceb20;
extern ArraySingleton* DAT_145a057e0;
extern void* DAT_145a01710;

void FUN_141b09e50();
void FUN_141b670e0();
void FUN_1409fd130();
void FUN_142571f00();
void FUN_140d245f0(bool);
void FUN_140d245d0();
void FUN_141ca40a0(void*);
void FUN_1400e4c70(void*);
void FUN_141ca3080(void*);
void FUN_1401e82a0(bool);
void FUN_140d69a80();
void* FUN_1424a4830(void*);
void FUN_1424a51c0(void*);
void FUN_1424d6ab0(void*);
void FUN_1409dd310();
void FUN_1409c1680();
void FUN_1409c4430();
void FUN_1409bfa90();
void FUN_140e613f0();
void* FUN_140d52290();
void FUN_140d50f40(void*, void*);
void FUN_140d65e60();
void FUN_1401e1130();
void FUN_140840c00();
void FUN_1408411a0();
void FUN_140cbcc90();
void FUN_140834f30(void*);
void* FUN_14292d0e0();
void FUN_140f5fb20();
void FUN_1401e8120();
void FUN_14058a7e0();
void FUN_140d1d3f0();
void FUN_140fc9120(void*);
void FUN_140d48380(void*);
void FUN_140139540();
void FUN_1403eb360();
void FUN_14061f6b0();
void FUN_14057aaf0();
void FUN_1405687d0();
void FUN_1400c6a30();
void FUN_140f0e380(void*, bool);
void FUN_1401e51c0();
void FUN_142819450();
void FUN_140cc0b60();
void FUN_140832340();
void FUN_140c8c030();
void FUN_141aca190(void*);
void* FUN_141ac9a70();
void FUN_140d12390();
void FUN_141ba46d0(void*, void*);
void FUN_140d3d1b0();
void FUN_141371c50(void*);
void FUN_1405705a0();
void FUN_140100dd0(void*);
void FUN_142860790();
void FUN_14286e780();
void FUN_1406372c0();
void FUN_140d4c490();
void FUN_140d47e40(void*);
void FUN_1401807a0(void*);
void FUN_1402adad0(void*);
void FUN_140d1d820(void*);
void FUN_142530a40(void*);
void FUN_142531db0(void*);
void FUN_140d48510(void*);
void FUN_140db0f70();
void FUN_140756ae0(void*);
void FUN_1424a49e0(void*);
void FUN_140678780(void*);
void FUN_141084190(void*);
void FUN_14018b960();
void* FUN_141b673b0();
void FUN_140694f80(void*);
void FUN_14037a170();
void FUN_140072b60();
void FUN_14018fe50(void*);
void FUN_1403a61c0();
void FUN_1407391d0();
void FUN_141b25e60();
void FUN_141b27960(void*);
void FUN_140d47f60(void*);
void FUN_1407c27c0();
void FUN_140137680();
void FUN_141c817e0();
void FUN_14289c380();
void FUN_1428804e0();
void FUN_141cf6280();
void FUN_141ccda70();
void FUN_141ce6040();
void FUN_141b4ed30(void*);
void FUN_140d0ce50();
void FUN_140d114b0();
void FUN_14066c680();
void FUN_140d478b0(void*);
void FUN_140d463d0(void*);
void FUN_1406b54b0();
void FUN_140f8cc60(void*);
void FUN_140f90520();
void FUN_140803230();
void FUN_142486e40();
void FUN_141ac9b60();
void FUN_1401d6ba0();
void FUN_1407cbdd0();
void FUN_14061afb0();
void FUN_1400fe060();
void FUN_140d469a0(void*);
void FUN_140d24810();
void FUN_1401d4bf0();
void FUN_141dc92b0();
void FUN_140171450();
void FUN_1427d4df0(bool);
void FUN_141d0a370(void*);
void FUN_14285fae0(void*);
void FUN_141caee20();
void FUN_141c95e90();
void FUN_140d47280(void*);
void FUN_140d471b0(void*);
void FUN_1401b3bb0();
void FUN_14082f210();
void FUN_1414a6ab0();
void FUN_141b7d050();
void FUN_141d0b390(void*);
void FUN_141d0a380(void*);
void FUN_141d0b3b0(void*);
void FUN_140267f30();
void FUN_1406333f0();
void FUN_141b3fb20();
void FUN_141b41be0();
void FUN_141b1b000();
void FUN_141b50710();
void FUN_141b48000(bool);

// src: PC_PDB_2019 0x140d36e50
void Main::Shutdown() {
    ScopedMemContext kMainCtx(0x56);
    DAT_145aa4278->bActive = false;
    if (DAT_145aa46f0)
        FUN_141b09e50();
    if (DAT_145a5fe10) {
        FUN_141b670e0();
        FUN_1409fd130();
    }
    FUN_142571f00();
    FUN_140d245f0(false);
    FUN_140d245d0();
    if (DAT_145fff088)
        FUN_141ca40a0(DAT_145fff088);
    if (DAT_1458cee90)
        FUN_1400e4c70(DAT_1458cee90);
    if (DAT_145fff088)
        FUN_141ca3080(DAT_145fff088);
    FUN_1401e82a0(true);
    FUN_140d69a80();
    if ((DAT_1458cd0c8 & 1) == 0) {
        DAT_1458cd0c8 |= 1;
        FUN_1424a4830(&DAT_1458cd0a8);
        atexit(DAT_142b51850);
    }
    FUN_1424a51c0(&DAT_1458cd0a8);
    {
        ScopedMemContext kCtx47(0x47);
        if (DAT_1458e0ae8) {
            FUN_1424d6ab0(DAT_1458e0ae8);
            DAT_1458e0ae8 = 0;
        }
    }
    DAT_1437905d8 = 0;
    FUN_1409dd310();
    FUN_1409c1680();
    FUN_1409c4430();
    FUN_1409bfa90();
    FUN_140e613f0();
    {
        unsigned int uiStage = 3;
        void* pStageSrc = FUN_140d52290();
        FUN_140d50f40(pStageSrc, &uiStage);
    }
    FUN_140d65e60();
    FUN_1401e1130();
    FUN_140840c00();
    FUN_1408411a0();
    FUN_140cbcc90();
    if (DAT_145a59110) {
        FUN_140834f30(DAT_145a59110);
        DAT_145a59110 = 0;
    }
    static_cast<VSlot3*>(FUN_14292d0e0())->Slot3();
    FUN_140f5fb20();
    if (DAT_1458e2a30) {
        DAT_1458e2a30->~VBase();
        DAT_1458e2a30 = 0;
    }
    FUN_1401e8120();
    if (DAT_1458ceb30) {
        DAT_1458ceb30->~VBase();
        DAT_1458ceb30 = 0;
    }
    FUN_14058a7e0();
    FUN_140d1d3f0();
    if (DAT_1458d32f0) {
        FUN_140fc9120(DAT_1458d32f0);
        DAT_1458d32f0 = 0;
    }
    if (DAT_145a6ad70) {
        FUN_140d48380(DAT_145a6ad70);
        DAT_145a6ad70 = 0;
    }
    if (DAT_145a6bd90) {
        DAT_145a6bd90->~ArraySingleton();
        DAT_145a6bd90 = 0;
    }
    FUN_140139540();
    FUN_1403eb360();
    FUN_14061f6b0();
    FUN_14057aaf0();
    FUN_1405687d0();
    FUN_1400c6a30();
    FUN_140f0e380(DAT_1458cee98, true);
    ReleaseNiRef(DAT_145aa4360);
    ReleaseNiRef(DAT_145aa4368);
    if (DAT_145aa4288->pField98) {
        delete DAT_1459db980;
        DAT_1459db980 = 0;
    }
    if (DAT_1458d3300) {
        DAT_1458d3300->~VBase();
        DAT_1458d3300 = 0;
    }
    FUN_1401e51c0();
    FUN_142819450();
    FUN_140cc0b60();
    FUN_140832340();
    FUN_140c8c030();
    FUN_141aca190(FUN_141ac9a70());
    FUN_140d12390();
    FUN_141ba46d0(DAT_14609a030, 0);
    ReleaseNiRef(DAT_14609a030);
    FUN_140d3d1b0();
    FUN_141371c50(DAT_1458d3308);
    FUN_1405705a0();
    FUN_140100dd0(DAT_1458cd038 ? static_cast<char*>(static_cast<void*>(DAT_1458cd038)) + 0x40 : 0);
    FUN_140100dd0(DAT_145a5cd60 ? static_cast<char*>(static_cast<void*>(DAT_145a5cd60)) + 0x08 : 0);
    FUN_142860790();
    FUN_14286e780();
    FUN_1406372c0();
    delete DAT_145aa4288;
    DAT_145aa4288 = 0;
    FUN_140d4c490();
    if (DAT_145a6ab60) {
        DAT_145a6ab60->~ArraySingleton();
        DAT_145a6ab60 = 0;
    }
    if (DAT_1458d4980) {
        FUN_140d47e40(DAT_1458d4980);
        DAT_1458d4980 = 0;
    }
    if (DAT_1458d4660) {
        FUN_1401807a0(DAT_1458d4660);
        DAT_1458d4660 = 0;
    }
    if (DAT_1458d4bd0) {
        FUN_1402adad0(DAT_1458d4bd0);
        DAT_1458d4bd0 = 0;
    }
    if (DAT_1458d0ac0) {
        FUN_140d1d820(DAT_1458d0ac0);
        DAT_1458d0ac0 = 0;
    }
    {
        ScopedMemContext kCtx12(0x12);
        if (DAT_1458d3308) {
            DAT_1458d3308->~VBase();
            DAT_1458d3308 = 0;
        }
        DAT_146a8c9c0 = 0x47;
        if (DAT_145a6bda8) {
            FUN_142530a40(DAT_145a6bda8);
            DAT_145a6bda8 = 0;
        }
        if (DAT_145aa4720) {
            DAT_145aa4720->~VBase();
            DAT_145aa4720 = 0;
        }
        if (DAT_145aa4700) {
            DAT_145aa4700->~VBase();
            DAT_145aa4700 = 0;
        }
        if (DAT_145a6bdb0) {
            FUN_142531db0(DAT_145a6bdb0);
            DAT_145a6bdb0 = 0;
        }
        DAT_146a8c9c0 = 0x4c;
        if (DAT_145aa4728) {
            FUN_140d48510(DAT_145aa4728);
            DAT_145aa4728 = 0;
        }
        if (DAT_145a5cd60) {
            DAT_145a5cd60->~VBase();
            DAT_145a5cd60 = 0;
        }
        if (DAT_145a6bd98) {
            DAT_145a6bd98->~VBase();
            DAT_145a6bd98 = 0;
        }
        FUN_140db0f70();
        DAT_146a8c9c0 = 0x4b;
        if (DAT_1458d0af8) {
            FUN_140756ae0(DAT_1458d0af8);
            DAT_1458d0af8 = 0;
        }
        DAT_146a8c9c0 = 0x4a;
        if ((DAT_1458cd0c8 & 1) == 0) {
            DAT_1458cd0c8 |= 1;
            FUN_1424a4830(&DAT_1458cd0a8);
            atexit(DAT_142b51850);
        }
        FUN_1424a49e0(&DAT_1458cd0a8);
        if (DAT_1458cd038) {
            DAT_1458cd038->~VBase();
            DAT_1458cd038 = 0;
        }
    }
    if (DAT_1458d0880) {
        FUN_140678780(DAT_1458d0880);
        DAT_1458d0880 = 0;
    }
    if (DAT_1459d9dc8) {
        FUN_141084190(DAT_1459d9dc8);
        DAT_1459d9dc8 = 0;
    }
    FUN_14018b960();
    static_cast<VSlot2*>(FUN_141b673b0())->Slot2();
    if (DAT_1458d0890) {
        FUN_140694f80(DAT_1458d0890);
        DAT_1458d0890 = 0;
    }
    if (DAT_145aa4738) {
        DAT_145aa4738->~VBase();
        DAT_145aa4738 = 0;
    }
    FUN_14037a170();
    FUN_140072b60();
    if (DAT_1458d0a98) {
        FUN_14018fe50(DAT_1458d0a98);
        DAT_1458d0a98 = 0;
    }
    FUN_1403a61c0();
    FUN_1407391d0();
    delete DAT_145aa4278;
    DAT_145aa4278 = 0;
    FUN_141b25e60();
    if (DAT_1459da210) {
        FUN_141b27960(DAT_1459da210);
        DAT_1459da210 = 0;
    }
    if (DAT_1458d0780) {
        FUN_140d47f60(DAT_1458d0780);
        DAT_1458d0780 = 0;
    }
    INIPrefAccess::WritePrefs();
    FUN_1407c27c0();
    FUN_140137680();
    FUN_141c817e0();
    FUN_14289c380();
    FUN_1428804e0();
    FUN_141cf6280();
    FUN_141ccda70();
    FUN_141ce6040();
    void* pFileFinder = DAT_145be8060;
    if (pFileFinder) {
        FUN_141b4ed30(pFileFinder);
        MemoryManager::Instance().Deallocate(pFileFinder, false);
    }
    if (DAT_1458d0ad0) {
        DAT_1458d0ad0->~VBase();
        DAT_1458d0ad0 = 0;
    }
    FUN_140d0ce50();
    FUN_140d114b0();
    FUN_14066c680();
    {
        ScopedMemContext kCtx42(0x42);
        void* pSubtitles = DAT_1458d0ae0;
        if (pSubtitles) {
            FUN_140d478b0(static_cast<char*>(pSubtitles) + 0x28);
            FUN_140d463d0(static_cast<char*>(pSubtitles) + 0x08);
            DAT_1458d0ae0 = 0;
        }
    }
    FUN_1406b54b0();
    if (DAT_145aa4710) {
        DAT_145aa4710->~VBase();
        DAT_145aa4710 = 0;
    }
    if (DAT_1459d75c0) {
        FUN_140f8cc60(DAT_1459d75c0);
        DAT_1459d75c0 = 0;
    }
    if (DAT_1458cee98) {
        DAT_1458cee98->~VBase();
        DAT_1458cee98 = 0;
    }
    FUN_140f90520();
    FUN_140803230();
    FUN_142486e40();
    FUN_141ac9b60();
    FUN_1401d6ba0();
    FUN_1407cbdd0();
    if (DAT_1458d32f8) {
        DAT_1458d32f8->~VBase();
        DAT_1458d32f8 = 0;
    }
    if (DAT_1458d0778) {
        DAT_1458d0778->~VBase();
        DAT_1458d0778 = 0;
    }
    FUN_14061afb0();
    FUN_1400fe060();
    if (DAT_1459d75c8) {
        FUN_140d469a0(static_cast<char*>(DAT_1459d75c8) + 0x08);
        DAT_1459d75c8 = 0;
    }
    FUN_140d24810();
    FUN_1401d4bf0();
    FUN_141dc92b0();
    FUN_140171450();
    FUN_1427d4df0(true);
    FUN_141d0a370(&DAT_1461e0900);
    if (DAT_1459d96a0) {
        FUN_14285fae0(DAT_1459d96a0);
        DAT_1459d96a0 = 0;
    }
    FUN_141caee20();
    FUN_141c95e90();
    void* pRange = DAT_1458ceb20;
    if (pRange) {
        FUN_140d47280(static_cast<char*>(pRange) + 0x48);
        FUN_140d471b0(static_cast<char*>(pRange) + 0x18);
        DAT_1458ceb20 = 0;
    }
    if (DAT_145a057e0) {
        DAT_145a057e0->~ArraySingleton();
        DAT_145a057e0 = 0;
    }
    FUN_1401b3bb0();
    DAT_145a01710 = 0;
    FUN_14082f210();
    FUN_1414a6ab0();
    FUN_141b7d050();
    FUN_141d0b390(&DAT_1461e0900);
    FUN_141d0a380(&DAT_1461e0900);
    FUN_141d0b3b0(&DAT_1461e0900);
    FUN_140267f30();
    FUN_1406333f0();
    FUN_141b3fb20();
    GameSettingAccess::ClearSettings();
    FUN_141b41be0();
    FUN_141b1b000();
    CoUninitialize();
    FUN_141b50710();
    FUN_141b48000(false);
}
}   // namespace f4m_140d36e50
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
