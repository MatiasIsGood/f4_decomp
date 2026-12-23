// src/f4staging/f4blk_1404b0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <stddef.h>
#include "BSSimpleList.h"

// @f4 0x1404b5310
namespace f4m_1404b5310 {
// src: checked FO4 form resolution reference. BGSMenuIcon/TESQuest bindings recovered from target RTTI; embedded list and component offsets independently reconstructed.
class TESForm{public:virtual ~TESForm();unsigned field8,fieldc,flags,field14;void* FUN_140153690(int);void FUN_140153d70(bool);bool IsDeleted()const{return (flags>>3)&1;}};class BGSMenuIcon:public TESForm{};class TESQuest:public TESForm{};TESForm* FUN_140152c90(unsigned);void FUN_1401549f0(unsigned&,void*);
struct Part{void* value;void FUN_14072aae0(TESForm*);};struct Element{void* field0;Part component;};struct Node{Element* value;Node* next;};
struct Object:TESForm{void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;BGSMenuIcon* icon;TESQuest* quest;Node list;void FUN_1404b5310();};
void Object::FUN_1404b5310(){if(IsDeleted())return;unsigned id=(unsigned)(size_t)icon;if(id){FUN_1401549f0(id,FUN_140153690(-1));icon=dynamic_cast<BGSMenuIcon*>(FUN_140152c90(id));}id=(unsigned)(size_t)quest;if(id){FUN_1401549f0(id,FUN_140153690(-1));quest=dynamic_cast<TESQuest*>(FUN_140152c90(id));}Node* n=&list;while(n){if(!n->next&&!n->value)break;Element* value=n->value;n=n->next;value->component.FUN_14072aae0(this);}FUN_140153d70(true);}
}   // namespace f4m_1404b5310

// @f4 0x1404b5410
namespace f4m_1404b5410 {
// Static empty string BSFixedStringCS::QEmptyString returns, its initialization guard,
// and the empty string literal both it and ClearData pass as the source.
extern unsigned char DAT_1458d0680[];
extern unsigned int DAT_1458d0688;
extern const char DAT_142c4bb83[]; // ""

// BGSMessage // src: PDB 1.10.155 (class layout; RTTI: BGSMessage, vtable slot 8)
class BGSMessage
{
public:
    unsigned char baseComponents[0x48]; // TESForm, TESFullName and TESDescription data
    void* pIcon;                        // BGSMenuIcon* // src: PDB 1.10.155
    void* pOwnerQuest;                  // TESQuest* // src: PDB 1.10.155
    void* buttonList[2];                // BSSimpleList<MESSAGEBOX_BUTTON *> // src: PDB 1.10.155
    unsigned char swfFile[8];           // BSFixedStringCS SWFFile // src: PDB 1.10.155
    unsigned char shortName[8];         // BGSLocalizedString ShortName // src: PDB 1.10.155

    void ClearData();
};

void FUN_1404b54b0(BGSMessage* message);                // BGSMessage::ClearButtonList // src: PDB 1.10.155
void FUN_141b42740(void* emptyString, const char* src); // BSFixedStringCS::BSFixedStringCS // src: PDB 1.10.155
void FUN_141b42850(void* self, const void* other);      // BSFixedStringCS::operator= // src: PDB 1.10.155
void FUN_1401b2e60(void* self, const char* src);        // BGSLocalizedString::SetString // src: PDB 1.10.155
void FUN_142936bcc(void (*callback)());                 // atexit // src: PDB 1.10.155
void FUN_142b543f0();                                   // dynamic atexit destructor of the static empty string // src: PDB 1.10.155

// Releases everything the message holds: the icon, the buttons, the SWF file name and the short name. // src: PDB 1.10.155
void BGSMessage::ClearData()
{
    pIcon = nullptr;
    FUN_1404b54b0(this);

    // Build the static empty string once; BSFixedStringCS::QEmptyString hands it out.
    if ((DAT_1458d0688 & 1) == 0)
    {
        DAT_1458d0688 |= 1;
        FUN_141b42740(DAT_1458d0680, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b543f0);
    }

    FUN_141b42850(swfFile, DAT_1458d0680);
    FUN_1401b2e60(shortName, DAT_142c4bb83);
}
}   // namespace f4m_1404b5410

// @f4 0x1404b5490
namespace f4m_1404b5490 {
// Sets a message form's data to its defaults: no icon, no owner quest, no flags, display time 2.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
class BGSMenuIcon;
class TESQuest;

// src: RTTI (BGSMessage)
class BGSMessage
{
public:
    void FUN_1404b5490();

    unsigned char unknown000[0x48];
    BGSMenuIcon* icon;
    TESQuest* ownerQuest;
    unsigned char unknown058[0x20];
    uint32_t flags;
    uint32_t displayTime;
};

void BGSMessage::FUN_1404b5490()
{
    icon = 0;
    flags = 0;
    ownerQuest = 0;
    displayTime = 2;
}
}   // namespace f4m_1404b5490

// @f4 0x1404b54b0
namespace f4m_1404b54b0 {
extern "C" void FUN_1404b6770(void* self, void* a, void* b);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_14072aa20(void* self);
extern "C" void FUN_141b427e0(void* self);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_1404b54b0 {
    uint8_t unk00[0x58];
    void* unk58;
    void* unk60;
};

extern "C" void FUN_1404b54b0(Cls_1404b54b0* self)
{
    for (;;) {
        void* rbx = self->unk60;
        if (rbx == nullptr && self->unk58 == nullptr) {
            break;
        }
        void* rsi = self->unk58;
        if (rbx != nullptr) {
            void* rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8);
            self->unk60 = rax;
            void* rax2 = *reinterpret_cast<void**>(rbx);
            self->unk58 = rax2;
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) = nullptr;
            FUN_1404b6770(rbx, nullptr, nullptr);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
        } else {
            self->unk58 = nullptr;
        }
        if (rsi != nullptr) {
            FUN_14072aa20(reinterpret_cast<uint8_t*>(rsi) + 8);
            FUN_141b427e0(rsi);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rsi, false);
        }
    }
}
}   // namespace f4m_1404b54b0

// @f4 0x1404b55b0
namespace f4m_1404b55b0 {
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void FUN_141b0f450(MemoryManager*,int*);
struct List{void* item;List* next;List(void* value):item(value),next(0){}static void* operator new(size_t size) throw(){if(DAT_1438cce00!=2)FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);return DAT_1438cc980.Allocate(size,0,false);}};
struct Owner{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;List head;void FUN_1404b55b0(void*);};void Owner::FUN_1404b55b0(void* item){if(!item)return;List* node=&head;while(node->next)node=node->next;if(node->item)node->next=new List(item);else node->item=item;}
}   // namespace f4m_1404b55b0

// @f4 0x1404b5670
namespace f4m_1404b5670 {
extern char DAT_1438cc980[];            // the memory manager's storage
extern unsigned int DAT_1438cce00;      // its init fence

// src: PC_PDB_2019 0x1404b5670 (MemoryManager::Allocate, MemoryManager::UpdateInitState)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned) throw();

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

struct MESSAGEBOX_BUTTON;

typedef BSSimpleList<MESSAGEBOX_BUTTON*> ButtonNode;

static __forceinline ButtonNode* NewButtonNode(MESSAGEBOX_BUTTON* const& arItem)
{
    ButtonNode* pNode = static_cast<ButtonNode*>(MemoryManager::GetSingleton().Allocate(sizeof(ButtonNode), 0, false));
    if (pNode) {
        pNode->m_item = arItem;
        pNode->m_pkNext = 0;
        return pNode;
    }
    return 0;
}

static __forceinline void AddButtonHead(ButtonNode* apList, MESSAGEBOX_BUTTON* apItem)
{
    if (apList->m_item) {
        ButtonNode* pNode = NewButtonNode(apList->m_item);
        pNode->m_pkNext = apList->m_pkNext;
        apList->m_pkNext = pNode;
        apList->m_item = apItem;
    } else {
        apList->m_item = apItem;
    }
}

// src: PC_PDB_2019 (class layout: TESForm 0x20 bytes, TESFullName 0x10, TESDescription 0x18)
class BGSMessage
{
public:
    void InsertButtonAfter(MESSAGEBOX_BUTTON* apItem, MESSAGEBOX_BUTTON* apAfterItem);

    void* TESFormData[4];
    void* TESFullNameData[2];
    void* TESDescriptionData[3];
    void* pIcon;
    void* pOwnerQuest;
    ButtonNode ButtonList;
};

static __forceinline void AddButtonTail(ButtonNode* apList, MESSAGEBOX_BUTTON* apItem)
{
    ButtonNode* pLast = apList;
    while (pLast->m_pkNext) {
        pLast = pLast->m_pkNext;
    }
    if (pLast->m_item) {
        pLast->m_pkNext = NewButtonNode(apItem);
    } else {
        pLast->m_item = apItem;
    }
}

// src: PC_PDB_2019 0x1404b5670
void BGSMessage::InsertButtonAfter(MESSAGEBOX_BUTTON* apItem, MESSAGEBOX_BUTTON* apAfterItem)
{
    if (!apItem) {
        return;
    }
    if (!apAfterItem) {
        AddButtonHead(&ButtonList, apItem);
        return;
    }

    bool bInserted = false;
    for (ButtonNode* pNode = &ButtonList; pNode; pNode = pNode->m_pkNext) {
        ButtonNode* pNext = pNode->m_pkNext;
        if (!pNext && !pNode->m_item) {
            break;
        }
        if (bInserted) {
            return;
        }
        if (pNode->m_item == apAfterItem) {
            bInserted = true;
            if (pNext) {
                AddButtonHead(pNext, apItem);
            } else {
                AddButtonTail(pNode, apItem);
            }
        }
    }

    if (!bInserted) {
        AddButtonHead(&ButtonList, apItem);
    }
}
}   // namespace f4m_1404b5670

// @f4 0x1404b58f0
namespace f4m_1404b58f0 {
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
__declspec(noalias) void FUN_1404b6640(__int64, void* __restrict, int, int);
void FUN_14072aa20(__int64);
void FUN_141b0f2e0(__int64, __int64, int);
void FUN_141b0f450(__int64, __int64);
void FUN_141b427e0(__int64);

void FUN_1404b58f0(__int64 a0, __int64 a1)
{
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;
    unsigned int v1005;
    unsigned int v1006;
    __int64 v1020;
    __int64 v1034;
    __int64 v1048;
    __int64 v1049;
    __int64 v1063;
    unsigned int v1064;
    __int64 v1065;
    v1002 = (__int64)((__int64)(a1));
    v1003 = (__int64)((__int64)&a1);
    v1004 = (__int64)((__int64)(a0) + (__int64)88);
    v1005 = (unsigned int)((unsigned int)0);
    v1006 = (unsigned int)((unsigned int)0);
    FUN_1404b6640((__int64)(v1004), (void*)((__int64)(v1003)), (int)((int)(v1006)), (int)((int)(v1005)));
    if (v1002 != (__int64)0) {
        v1020 = (__int64)(v1002 + (__int64)8);
        FUN_14072aa20((__int64)(v1020));
        v1034 = (__int64)(v1002);
        FUN_141b427e0((__int64)(v1034));
        if ((int)(*(int*)DAT_1438cce00) != (int)2) {
            v1048 = (__int64)((__int64)DAT_1438cce00);
            v1049 = (__int64)((__int64)DAT_1438cc980);
            FUN_141b0f450((__int64)(v1049), (__int64)(v1048));
        }
        v1063 = (__int64)((__int64)DAT_1438cc980);
        v1064 = (unsigned int)((unsigned int)0);
        v1065 = (__int64)(v1002);
        FUN_141b0f2e0((__int64)(v1063), (__int64)(v1065), (int)((int)(v1064)));
        return;
    }
    return;
}
}   // namespace f4m_1404b58f0

// @f4 0x1404b5cf0
namespace f4m_1404b5cf0 {
extern "C" __declspec(dllimport) int isdigit(int c);

// src: PC_PDB_2019 0x1404b5cf0
bool FUN_1404b5cf0(const char* apText)
{
    uint32_t count = 0;
    const char* text = apText;
    bool valid = true;
    uint32_t state = 0;
    int8_t ch;

loopTop:
    if (text == 0)
        goto endCheck;
    ch = (int8_t)*text;
    if (ch == 0)
        goto endCheck;

    if (state == 0)
    {
        if (ch == '%')
            state = 1;
        goto increment;
    }
    if (state == 1)
    {
        if (ch == '%')
        {
            state = 0;
            goto increment;
        }
        switch (ch)
        {
        case ' ':
        case '#':
        case '+':
        case '-':
        case '0':
            goto increment;
        }
        state = 2;
    }
    if (state == 2)
    {
        if (isdigit(ch) != 0)
            goto increment;
        if (ch == '.')
        {
            state = 3;
            goto increment;
        }
        if (ch == '*')
        {
            valid = false;
            goto increment;
        }
        state = 5;
    }
    if (!valid)
        goto increment;
    if ((uint32_t)(state - 3) <= 1)
    {
        if (isdigit(ch) != 0)
        {
            state = 4;
            goto increment;
        }
        if (ch == '*')
        {
            valid = false;
            goto increment;
        }
        if (state == 3)
        {
            valid = false;
            goto increment;
        }
    }
    else
    {
        if (state != 5)
            goto increment;
    }
    valid = (ch == 'f');
    state = 0;
    ++count;

increment:
    ++text;
    if (valid)
        goto loopTop;
    return false;

endCheck:
    if (!valid)
        goto falseReturn;
    if (state != 0)
        goto falseReturn;
    if (count > 10)
        goto falseReturn;
    goto trueReturn;
falseReturn:
    return false;
trueReturn:
    return true;
}
}   // namespace f4m_1404b5cf0

// @f4 0x1404b5e30
namespace f4m_1404b5e30 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1404b5e30(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1404b5e30

// @f4 0x1404b5e60
namespace f4m_1404b5e60 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1404b5e60(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1404b5e60

// @f4 0x1404b5ee0
namespace f4m_1404b5ee0 {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class BGSMenuIcon : public TESForm
{
public:
    virtual ~BGSMenuIcon();
};

TESForm* FUN_140152c90(unsigned int aFormID);

bool FUN_1404b5ee0(BGSMenuIcon** apSlot, unsigned int& aFormID, TESForm* apOwner)
{
    aFormID = *reinterpret_cast<unsigned int*>(apSlot);
    if (aFormID && apOwner) {
        TESForm::AddCompileIndex(aFormID, apOwner->GetFile(-1));
        TESForm* pForm = FUN_140152c90(aFormID);
        *apSlot = dynamic_cast<BGSMenuIcon*>(pForm);
        return *apSlot ? true : false;
    }
    return true;
}
}   // namespace f4m_1404b5ee0

// @f4 0x1404b5f90
namespace f4m_1404b5f90 {
class TESForm;
class BGSMessage;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSMessage, 108>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(108, this);
}
}   // namespace f4m_1404b5f90
