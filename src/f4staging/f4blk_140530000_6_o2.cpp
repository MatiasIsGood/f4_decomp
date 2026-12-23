// src/f4staging/f4blk_140530000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>

// @f4 0x140536060
namespace f4m_140536060 {
class BSFixedString
{
public:
    ~BSFixedString();

    uint32_t QLength() const;
    const char* QString() const;

    const char* pData;
};

struct BSTObjectArenaScrapAlloc
{
    void Deallocate(void* apMem) const;

    void* pScrapHeap;
};

template <class T, class Allocator, uint32_t PAGE_SIZE>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char cElements[sizeof(T) * PAGE_SIZE];
        Page* pNext;
    };

    uint32_t GetSize() const { return uiSize; }

    void FUN_14053e500(struct AppendStringFunctor& arFunctor);

    static T* GetPageEnd(Page* apPage) { return reinterpret_cast<T*>(apPage) + PAGE_SIZE; }
    static Page*& GetNextPage(Page* apPage) { return *reinterpret_cast<Page**>(GetPageEnd(apPage)); }

    void RemoveHeadPage()
    {
        Page* pNextPage = GetNextPage(pHead);
        if (pHead == pTailPage) {
            pBack = 0;
            pFront = 0;
            ppTail = &pHead;
            pTailPage = 0;
        } else {
            pFront = reinterpret_cast<T*>(pNextPage);
        }
        this->Deallocate(pHead);
        pHead = pNextPage;
    }

    void PopFront()
    {
        pFront->~T();
        if (++pFront >= GetPageEnd(pHead)) {
            RemoveHeadPage();
        }
        --uiSize;
    }

    __forceinline void Clear()
    {
        while (uiSize) {
            PopFront();
        }
        while (pHead) {
            RemoveHeadPage();
        }
        pTailPage = 0;
        pBack = 0;
        pFront = 0;
        ppTail = &pHead;
        while (pFreePages) {
            Page* pNextPage = GetNextPage(pFreePages);
            this->Deallocate(pFreePages);
            pFreePages = pNextPage;
        }
    }

    Page* pHead;       // 08
    Page** ppTail;     // 10
    Page* pTailPage;   // 18
    Page* pFreePages;  // 20
    T* pBack;          // 28
    T* pFront;         // 30
    uint32_t uiSize;   // 38
};

typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> StringArena;

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

class BSInputEnableManager
{
public:
    static void UserEventFlagsToStrings(uint32_t auiFlags, bool abEnabled, StringArena& arStrings);
    static void OtherEventFlagsToStrings(uint32_t auiFlags, bool abEnabled, StringArena& arStrings);
};

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

extern ConsoleLog* DAT_1458e0ae0;

struct InputEnableLayerInfo
{
    uint32_t uiLayerID;        // 00
    BSFixedString strName;     // 08
    uint32_t uiUserEventFlags; // 10
    uint32_t uiOtherEventFlags;// 14
};

// Appends each string to the line, with the separator between them.
struct AppendStringFunctor
{
    bool operator()(const BSFixedString& arString) const;

    bool& bFirst;
    char (&cBuffer)[256];
    const char*& pSeparator;
};

struct LayerPrinter
{
    StringArena& kStrings;
};

int FUN_140536060(LayerPrinter* apPrinter, const InputEnableLayerInfo& arLayer)
{
    if (arLayer.strName.QLength() == 0) {
        DAT_1458e0ae0->PrintLine("\tLayer %u: ", arLayer.uiLayerID);
    } else {
        DAT_1458e0ae0->PrintLine("\tLayer %u - %s: ", arLayer.uiLayerID, arLayer.strName.QString());
    }
    apPrinter->kStrings.Clear();
    BSInputEnableManager::UserEventFlagsToStrings(arLayer.uiUserEventFlags, false, apPrinter->kStrings);
    BSInputEnableManager::OtherEventFlagsToStrings(arLayer.uiOtherEventFlags, false, apPrinter->kStrings);

    StringArena& kStrings = apPrinter->kStrings;
    const char* pSeparator = ", ";
    char cBuffer[256] = {0};
    FormatTextBuffer(cBuffer, sizeof(cBuffer), "\t\t");
    if (kStrings.GetSize() > 0) {
        bool bFirst = true;
        AppendStringFunctor kAppend = {bFirst, cBuffer, pSeparator};
        kStrings.FUN_14053e500(kAppend);
    } else {
        strcat_s(cBuffer, "NONE");
    }
    DAT_1458e0ae0->PrintLine(cBuffer);
    return 1;
}
}   // namespace f4m_140536060

// @f4 0x1405362b0
namespace f4m_1405362b0 {
// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton

// src: modding community (TESForm: virtual GetFormEditorID at slot 0x3a, formID at +0x14)
class TESForm {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual const char* GetFormEditorID() const;  // slot 0x3a

    void* sourceFiles;   // 08
    uint32_t formFlags;  // 10
    uint32_t formID;     // 14
};

// src: reasoned name. A form visitor that lists each form it is given on the console.
class PrintFormVisitor {
public:
    uint32_t FUN_1405362b0(TESForm* form);
};

// Prints "-<editor id> (<form id>)" and asks for the next form.
uint32_t PrintFormVisitor::FUN_1405362b0(TESForm* form)
{
    uint32_t formID = form->formID;
    ConsoleLog* console = DAT_1458e0ae0;
    console->FUN_141262e90("-%s (%08X)", form->GetFormEditorID(), formID);
    return 1;
}
}   // namespace f4m_1405362b0

// @f4 0x140536300
namespace f4m_140536300 {
// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton

// src: modding community (TESForm: virtual GetFormEditorID at slot 0x3a, formID at +0x14)
class TESForm {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual const char* GetFormEditorID() const;  // slot 0x3a

    void* sourceFiles;   // 08
    uint32_t formFlags;  // 10
    uint32_t formID;     // 14
};

// src: reasoned name. Lists one form on the console, as the visitor at 0x1405362b0 does.
uint32_t FUN_140536300(TESForm* form)
{
    uint32_t formID = form->formID;
    ConsoleLog* console = DAT_1458e0ae0;
    console->FUN_141262e90("-%s (%08X)", form->GetFormEditorID(), formID);
    return 1;
}
}   // namespace f4m_140536300

// @f4 0x140536360
namespace f4m_140536360 {
class Arg1;

class Arg1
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
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual void V162();
	virtual void V163();
	virtual void V164();
	virtual void V165();
	virtual void V166();
	virtual void V167();
	virtual void V168();
	virtual void V169();
	virtual void V170();
	virtual void V171();
	virtual void V172();
	virtual void V173();
	virtual void V174();
	virtual void V175();
	virtual void V176();
	virtual void V177(unsigned int);
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x9d];
	unsigned __int64 ub8;
};

extern unsigned __int64 DAT_145aa4288;
extern unsigned __int64 DAT_1458cee90;
unsigned char FUN_1400f73a0(unsigned __int64, unsigned __int64, unsigned int);
void FUN_1400e3d80(unsigned __int64, Arg1*, unsigned int, unsigned int);

unsigned int FUN_140536360(void*, Arg1* apArg1)
{
	if (apArg1)
	{
	apArg1->V177(0);
	if ((apArg1->u1a == 0x41 ? apArg1 : 0))
	{
	unsigned char r1 = FUN_1400f73a0(DAT_145aa4288, apArg1->ub8, 0);
	if ((unsigned char)r1)
	{
	FUN_1400e3d80(DAT_1458cee90, apArg1, 2, 0);
	}
	}
	}
	return 1;
}
}   // namespace f4m_140536360

// @f4 0x1405363d0
namespace f4m_1405363d0 {
class Object;

class Object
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
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual void V162();
	virtual void V163();
	virtual void V164();
	virtual void V165();
	virtual void V166();
	virtual void V167();
	virtual void V168();
	virtual void V169();
	virtual void V170();
	virtual void V171();
	virtual void V172();
	virtual void V173();
	virtual void V174();
	virtual void V175();
	virtual void V176();
	virtual void V177(unsigned int);
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x9d];
	unsigned __int64 ub8;
};

extern unsigned __int64 DAT_145aa4288;
extern unsigned __int64 DAT_1458cee90;
unsigned char FUN_1400f73a0(unsigned __int64, unsigned __int64, unsigned int);
void FUN_1400e3d80(unsigned __int64, Object*, unsigned int, unsigned int);

unsigned int FUN_1405363d0(Object* apThis)
{
	if (apThis)
	{
	apThis->V177(0);
	if ((apThis->u1a == 0x41 ? apThis : 0))
	{
	unsigned char r1 = FUN_1400f73a0(DAT_145aa4288, apThis->ub8, 0);
	if ((unsigned char)r1)
	{
	FUN_1400e3d80(DAT_1458cee90, apThis, 2, 0);
	}
	}
	}
	return 1;
}
}   // namespace f4m_1405363d0

// @f4 0x140536450
namespace f4m_140536450 {
// Reasoned: parses a float.
float FUN_140536450(const char* text)
{
    return (float)atof(text);
}
}   // namespace f4m_140536450

// @f4 0x140536490
namespace f4m_140536490 {
class Element;

// src: reasoned name. The context the inner walk receives: the outer visitor's two values, the element and a
// counter it may update.
struct ElementWalkContext {
    void* first;       // 00
    Element* element;  // 08
    void* second;      // 10
    uint32_t* count;   // 18
};

void FUN_1405404a0(Element* element, ElementWalkContext& context);  // walks the element with the context

// src: reasoned name. A visitor carrying two values that it hands, with each element, to the inner walk.
class ElementWalkVisitor {
public:
    uint32_t FUN_140536490(Element* element);

    void* first;   // 00
    void* second;  // 08
};

// Walks one element with a fresh counter; always asks for the next element.
uint32_t ElementWalkVisitor::FUN_140536490(Element* element)
{
    uint32_t count = 0;
    ElementWalkContext context = {first, element, second, &count};
    FUN_1405404a0(element, context);
    return 1;
}
}   // namespace f4m_140536490

// @f4 0x140536680
namespace f4m_140536680 {
struct BaseForm_140536680
{
    char pad00[0x1a];
    uint8_t formType;
};

class Ref_140536680
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void* Vfunc140();
    char pad[0xe0 - 8];
    BaseForm_140536680* baseForm;
};

extern void* DAT_145aa4388;
float FUN_14040f6f0(Ref_140536680* ref, void* target, int a, int b, bool flag);
bool FUN_14040ee40(Ref_140536680* ref);
void FUN_1404e4420(Ref_140536680* ref, int arg);

struct Context_140536680
{
    void** target;   // 0x00
    float* radius;   // 0x08
    int FUN_140536680(Ref_140536680* ref);
};

int Context_140536680::FUN_140536680(Ref_140536680* ref)
{
    float r = *radius;
    float d = FUN_14040f6f0(ref, *target, 0, 0, true);
    if (d > r * r)
    {
        float r2 = *radius;
        float d2 = FUN_14040f6f0(ref, DAT_145aa4388, 0, 0, true);
        if (d2 > r2 * r2)
        {
            if (ref->Vfunc140() && ref->baseForm->formType != 0x22 && !FUN_14040ee40(ref))
                FUN_1404e4420(ref, 0);
        }
    }
    return 1;
}
}   // namespace f4m_140536680

// @f4 0x140536740
namespace f4m_140536740 {
class ConsoleManager {
public:
    void FUN_141262e90(const char* format, ...);
};

struct AmbientOcclusionSettings {
    float radius;
    float bias;
    float detailAO;
    float coarseAO;
    float powerExponent;
    int backgroundAOEnabled;
    float backgroundViewDepth;
};

struct AmbientOcclusionDepthSettings {
    int depthClamp;
    int depthThresholdEnabled;
    float depthMax;
    float depthSharpness;
};

struct AmbientOcclusionBlurSettings {
    int blurEnabled;
    int blurRadius;
    float blurSharpness;
    int blurProfileEnabled;
    float blurProfileScale;
    float foregroundBlurViewDepth;
    float backgroundBlurViewDepth;
};

extern AmbientOcclusionSettings DAT_14384f660;
extern AmbientOcclusionDepthSettings DAT_14384f680;
extern AmbientOcclusionBlurSettings DAT_14384f690;
extern ConsoleManager* DAT_1458e0ae0;

void printNVHBAOSettingsToLog()
{
    DAT_1458e0ae0->FUN_141262e90(" radius = %f ", DAT_14384f660.radius);
    DAT_1458e0ae0->FUN_141262e90(" bias = %f ", DAT_14384f660.bias);
    DAT_1458e0ae0->FUN_141262e90(" powerexponent = %f ", DAT_14384f660.powerExponent);
    DAT_1458e0ae0->FUN_141262e90(" DetailAO = %f ", DAT_14384f660.detailAO);
    DAT_1458e0ae0->FUN_141262e90(" CoarseAO = %f ", DAT_14384f660.coarseAO);
    DAT_1458e0ae0->FUN_141262e90(" ---------------- ");
    DAT_1458e0ae0->FUN_141262e90(" blurenable = %d ", DAT_14384f690.blurEnabled != 0);
    DAT_1458e0ae0->FUN_141262e90(" blurradius = %d ", DAT_14384f690.blurRadius);
    DAT_1458e0ae0->FUN_141262e90(" blursharpness = %f ", DAT_14384f690.blurSharpness);
    DAT_1458e0ae0->FUN_141262e90(" blurp = %d ", DAT_14384f690.blurProfileEnabled != 0);
    DAT_1458e0ae0->FUN_141262e90(" blurpscale = %f ", DAT_14384f690.blurProfileScale);
    DAT_1458e0ae0->FUN_141262e90(" blurpfvd = %f ", DAT_14384f690.foregroundBlurViewDepth);
    DAT_1458e0ae0->FUN_141262e90(" blurpbvd = %f ", DAT_14384f690.backgroundBlurViewDepth);
    DAT_1458e0ae0->FUN_141262e90(" ---------------- ");
    DAT_1458e0ae0->FUN_141262e90(" depthclamp = %d ", DAT_14384f680.depthClamp);
    DAT_1458e0ae0->FUN_141262e90(" depththresh = %d ", DAT_14384f680.depthThresholdEnabled != 0);
    DAT_1458e0ae0->FUN_141262e90(" depthmax = %f ", DAT_14384f680.depthMax);
    DAT_1458e0ae0->FUN_141262e90(" depthsharp = %f ", DAT_14384f680.depthSharpness);
    DAT_1458e0ae0->FUN_141262e90(" ---------------- ");
    DAT_1458e0ae0->FUN_141262e90(" backao = %d ", DAT_14384f660.backgroundAOEnabled != 0);
    DAT_1458e0ae0->FUN_141262e90(" backviewdepth = %f ", DAT_14384f660.backgroundViewDepth);
}
}   // namespace f4m_140536740

// @f4 0x140536a10
namespace f4m_140536a10 {
struct BehaviorGraph;
struct BehaviorProvider;

struct BehaviorProviderOperations
{
    void (*formOperations[59])();
    BehaviorGraph* (*getGraph)(BehaviorProvider* provider);
};

struct BehaviorProvider
{
    const BehaviorProviderOperations* operations;
};

struct BehaviorSelection
{
    const uint32_t* state;
    const uint32_t* child;
};

bool FUN_141b9d650(BehaviorGraph* graph, uint32_t state, uint32_t child);
void FUN_141b9d510(BehaviorGraph* graph, uint32_t state, uint32_t child, bool propagate);
void FUN_141b9d370(BehaviorGraph* graph, uint32_t state, uint32_t child, bool propagate);

uint32_t FUN_140536a10(const BehaviorSelection* selection, BehaviorProvider* provider)
{
    BehaviorGraph* graph = provider->operations->getGraph(provider);
    if (graph)
    {
        if (FUN_141b9d650(graph, *selection->state, *selection->child))
        {
            FUN_141b9d510(graph, *selection->state, *selection->child, false);
        }
        else
        {
            FUN_141b9d370(graph, *selection->state, *selection->child, false);
        }
    }
    return 0;
}
}   // namespace f4m_140536a10

// @f4 0x140536a90
namespace f4m_140536a90 {
extern unsigned __int64 DAT_1458e0ae0;
extern char DAT_142ca1de0[];
unsigned __int64 FUN_141b41fe0(unsigned __int64);
void FUN_141262e90(unsigned __int64, void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned int FUN_140536a90(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 r0 = FUN_141b41fe0(auiArg2);
	FUN_141262e90(DAT_1458e0ae0, DAT_142ca1de0, auiArg1 >> 0x20, (unsigned int)auiArg1, r0);
	return 1;
}
}   // namespace f4m_140536a90

// @f4 0x140536ae0
namespace f4m_140536ae0 {
extern unsigned __int64 DAT_1458e0ae0;
extern char DAT_142ca1de0[];
unsigned __int64 FUN_141b41fe0(unsigned __int64);
void FUN_141262e90(unsigned __int64, void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned int FUN_140536ae0(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = FUN_141b41fe0(auiArg1);
	FUN_141262e90(DAT_1458e0ae0, DAT_142ca1de0, auiArg0 >> 0x20, (unsigned int)auiArg0, r0);
	return 1;
}
}   // namespace f4m_140536ae0

// @f4 0x140536b50
namespace f4m_140536b50 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140536b50(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140536b50

// @f4 0x140536bd0
namespace f4m_140536bd0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140536bd0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140536bd0

// @f4 0x140536c50
namespace f4m_140536c50 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d08a0;
void FUN_1400f2d90(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140536c50(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_1400f2d90(&DAT_1458d08a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140536c50

// @f4 0x140536cd0
namespace f4m_140536cd0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140536cd0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140536cd0

// @f4 0x140536d50
namespace f4m_140536d50 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d08a8;
void FUN_1400f2bb0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140536d50(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_1400f2bb0(&DAT_1458d08a8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140536d50

// @f4 0x140536dd0
namespace f4m_140536dd0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d0800;
void FUN_14010d0b0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140536dd0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14010d0b0(&DAT_1458d0800->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140536dd0

// @f4 0x140536e50
namespace f4m_140536e50 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cf070;
void FUN_14010ced0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140536e50(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14010ced0(&DAT_1458cf070->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140536e50

// @f4 0x140536ee0
namespace f4m_140536ee0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140536ee0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140536ee0

// @f4 0x140536f00
namespace f4m_140536f00 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140536f00(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140536f00

// @f4 0x140536f50
namespace f4m_140536f50 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140536f50(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140536f50

// @f4 0x140536fa0
namespace f4m_140536fa0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140536fa0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140536fa0
