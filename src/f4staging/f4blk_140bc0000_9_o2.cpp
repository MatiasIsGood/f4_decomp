// src/f4staging/f4blk_140bc0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x140bc93e0
namespace f4m_140bc93e0 {
// src: PC_PDB_2019 0x140bc93e0 (function name, parameters and the local)
// src: PDB 1.10.155 (class, struct, enumeration, member and layout of the stand-in types; untouched ranges are gaps named by their offset)

namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (enumeration)
        enum EdgeAAMode
        {
        };

        // src: PDB 1.10.155 (class template, the matrix data; the floats are 16-byte aligned)
        template <class T>
        class Matrix3x4Data
        {
        public:
            T M[3][4];
        };

        // src: PDB 1.10.155 (the float specialization: the rows are 16-byte aligned)
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (class template, base, the default constructor, Clear and SetIdentity). Written after the
        // Scaleform GFx 4.3 source, in our own words.
        template <class T>
        class Matrix3x4 : public Matrix3x4Data<T>
        {
        public:
            using Matrix3x4Data<T>::M;

            Matrix3x4() { SetIdentity(); }

            void Clear()
            {
                for (int aiRow = 0; aiRow < 3; ++aiRow)
                {
                    for (int aiColumn = 0; aiColumn < 4; ++aiColumn)
                        M[aiRow][aiColumn] = 0;
                }
            }

            void SetIdentity()
            {
                Clear();

                M[0][0] = 1;
                M[1][1] = 1;
                M[2][2] = 1;
            }
        };

        // src: PDB 1.10.155 (class template, the matrix data; the floats are 16-byte aligned)
        template <class T>
        class Matrix4x4Data
        {
        public:
            T M[4][4];
        };

        // src: PDB 1.10.155 (the float specialization: the rows are 16-byte aligned)
        template <>
        class Matrix4x4Data<float>
        {
        public:
            __declspec(align(16)) float M[4][4];
        };

        // src: PDB 1.10.155 (class template, base, the default constructor, Clear and SetIdentity). Written after the
        // Scaleform GFx 4.3 source, in our own words.
        template <class T>
        class Matrix4x4 : public Matrix4x4Data<T>
        {
        public:
            using Matrix4x4Data<T>::M;

            Matrix4x4() { SetIdentity(); }

            void Clear()
            {
                for (int aiRow = 0; aiRow < 4; ++aiRow)
                {
                    for (int aiColumn = 0; aiColumn < 4; ++aiColumn)
                        M[aiRow][aiColumn] = 0;
                }
            }

            void SetIdentity()
            {
                Clear();

                M[0][0] = 1;
                M[1][1] = 1;
                M[2][2] = 1;
                M[3][3] = 1;
            }
        };    }

    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value, its nested DisplayInfo and ObjectInterface, and the layout)
        class Value
        {
        public:
            // src: PDB 1.10.155 (class: the display properties, the default constructor and SetVisible; the library forces
            // SetVisible and its flag setter inline). Written after the Scaleform GFx 4.3 source, in our own words.
            class DisplayInfo
            {
            public:
                enum Flags
                {
                    V_visible = 0x40
                };

                DisplayInfo() : VarsSet(0) {}

                __forceinline void SetVisible(bool abVisible)
                {
                    SetFlags(V_visible);
                    Visible = abVisible;
                }

            private:
                double X;
                double Y;
                double Rotation;
                double XScale;
                double YScale;
                double Alpha;
                double Z;
                double XRotation;
                double YRotation;
                double ZScale;
                double FOV;
                Render::Matrix3x4<float> ViewMatrix3D;
                Render::Matrix4x4<float> ProjectionMatrix3D;
                Render::EdgeAAMode EdgeAAMode;
                unsigned short VarsSet;
                bool Visible;

                __forceinline void SetFlags(unsigned int auiFlags) { VarsSet |= auiFlags; }
            };

        protected:
            // src: PDB 1.10.155 (class: the two display-info calls)
            class ObjectInterface
            {
            public:
                // src: PC_PDB_2019 0x1420a5240
                bool GetDisplayInfo(void* apData, DisplayInfo* apInfo) const;
                // src: PC_PDB_2019 0x1420ceef0
                bool SetDisplayInfo(void* apData, const DisplayInfo& arInfo);
            };

        public:
            // src: PDB 1.10.155 (the wrappers, forced inline by the library)
            __forceinline bool GetDisplayInfo(DisplayInfo* apInfo) const
            {
                return pObjectInterface->GetDisplayInfo(mValue.pData, apInfo);
            }

            __forceinline bool SetDisplayInfo(const DisplayInfo& arInfo)
            {
                return pObjectInterface->SetDisplayInfo(mValue.pData, arInfo);
            }

        protected:
            ObjectInterface* pObjectInterface;

            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

            enum ValueType
            {
                VT_Undefined = 0x00
            };

            ValueType Type;
            unsigned char unknown00c[0x4];
            ValueUnion mValue;
            unsigned __int64 DataAux;
        };
    }
}

// src: PDB 1.10.155 (class: the base; the size, 0xE0)
class GameMenuBase
{
public:
    unsigned char unknown000[0xe0];
};

// src: PC_PDB_2019 0x140bc93e0; src: PDB 1.10.155 (class, base, the nested enumeration and member; the size, 0x268)
class TerminalMenu : public GameMenuBase
{
public:
    enum Element
    {
        TME_HEADER_TEXT = 0,
        TME_WELCOME_TEXT = 1,
        TME_DISPLAY_TEXT = 2,
        TME_RESPONSE_TEXT = 3,
        TME_MENUITEM_LIST = 4,
        TME_DISPLAY_IMAGE = 5,
        TME_NUM_ELEMENTS = 6
    };

    void SetElementVisibility(Element aeElement, bool abVisible);

private:
    Scaleform::GFx::Value gfxMenuElements[6]; // E0
    unsigned char unknown1a0[0xc8];
};

void TerminalMenu::SetElementVisibility(Element aeElement, bool abVisible)
{
    Scaleform::GFx::Value::DisplayInfo disp;
    gfxMenuElements[aeElement].GetDisplayInfo(&disp);
    disp.SetVisible(abVisible);
    gfxMenuElements[aeElement].SetDisplayInfo(disp);
}
}   // namespace f4m_140bc93e0

// @f4 0x140bc95b0
namespace f4m_140bc95b0 {
struct BGSNote;
struct ExtraDataList;
struct ExtraTextDisplayData;

struct BSString
{
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

struct BGSTerminal
{
    char unk00[0x1d8];
    BSString WelcomeText;
};

struct DataHolder
{
    char unk00[0xa40];
    BGSNote* pCurrHolotape;
};

struct GlobalObject
{
    char unk00[0xe0];
    BGSTerminal* pObjectReference;
    char unke8[0x18];
    ExtraDataList* pExtraList;
};

struct GFxValue
{
    void* pObjectInterface;
    uint32_t Type;
    uint32_t unk0c;
    const char* pString;

    bool IsStringManaged() const;
};

inline bool GFxValue::IsStringManaged() const
{
    return ((Type >> 6) & 1) != 0;
}

struct AutoScrapBuffer
{
    char* pPtr;
};

struct TerminalMenu
{
    char unk00[0x20];
    void* pObjectInterface;
    uint32_t Type;
    uint32_t unk2c;
    void* pStringManaged;
    void SetWelcomeText();
};

extern "C" {
extern BGSTerminal* DAT_145a68d48;
struct GlobalRef
{
    GlobalObject* m_pObject;
};
extern GlobalRef DAT_145a68e40;
extern DataHolder* DAT_145aa4388;
extern const char DAT_142c4bb83[];
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void FUN_141b0ecc0(AutoScrapBuffer*, uint64_t, uint64_t);
void FUN_141b0ed40(AutoScrapBuffer*);
void FUN_141b0f450(void*, unsigned int*);
void FUN_141b0f2e0(void*, void*, bool);
BGSTerminal* FUN_14056eb10(BGSNote*);
const char* FUN_1401b2e10(const BSString*);
bool FUN_140044040(BSString*, const char*, uint64_t);
ExtraTextDisplayData* FUN_1400892e0(ExtraDataList*);
void FUN_1400c0c70(ExtraTextDisplayData*, BSString*);
void FUN_140bc93e0(TerminalMenu*, uint32_t, bool);
void FUN_1420d05e0(void*, void*, const char*, const GFxValue&, bool);
void FUN_1420b9c80(void*, GFxValue*, const char*);
}

void TerminalMenu::SetWelcomeText() // src: PC_PDB_2019 0x140bc95b0
{
    BGSTerminal* terminal;
    if (DAT_145a68e40.m_pObject != nullptr)
        terminal = DAT_145a68e40.m_pObject->pObjectReference;
    else
    {
        terminal = DAT_145a68d48;
        if (terminal == nullptr)
        {
            BGSNote* note = DAT_145aa4388->pCurrHolotape;
            if (note == nullptr)
                return;
            terminal = FUN_14056eb10(note);
            if (terminal == nullptr)
                return;
        }
    }
    if (terminal == nullptr)
        return;

    const char* localized = FUN_1401b2e10(&terminal->WelcomeText);

    int64_t v = 0;
    BSString welcomeText;
    welcomeText.pString = nullptr;
    welcomeText.sLen = 0;
    welcomeText.sMaxLen = 0;
    FUN_140044040(&welcomeText, localized, 0);

    char* textPtr = welcomeText.pString;
    if (welcomeText.sLen == 0xffff)
    {
        v = -1;
        do
        {
            ++v;
        } while (textPtr[v] != 0);
    }
    else
        v = welcomeText.sLen;

    AutoScrapBuffer buffer;
    FUN_141b0ecc0(&buffer, (uint64_t)(uint32_t)v + 1, 8);

    const char* fallbackString = DAT_142c4bb83;
    const char* string = fallbackString;
    if (welcomeText.pString != nullptr)
        string = welcomeText.pString;
    char* output = buffer.pPtr;
    for (; string != nullptr; ++string)
    {
        char ch = *string;
        if (*string == 0)
            break;
        if (ch != 13)
            *output++ = ch;
    }
    *output = 0;

    FUN_140044040(&welcomeText, buffer.pPtr, 0);
    FUN_141b0ed40(&buffer);

    if (DAT_145a68e40.m_pObject != nullptr)
    {
        ExtraDataList* extraList = DAT_145a68e40.m_pObject->pExtraList;
        ExtraTextDisplayData* textData = FUN_1400892e0(extraList);
        if (textData != nullptr)
            FUN_1400c0c70(textData, &welcomeText);
    }

    const char* displayString = fallbackString;
    if (welcomeText.pString != nullptr)
        displayString = welcomeText.pString;

    GFxValue value;
    value.pObjectInterface = nullptr;
    value.Type = 6;
    value.pString = displayString;
    bool displayAsText = (Type & 0x8f) == 10;

    FUN_1420d05e0(pObjectInterface, pStringManaged, "welcomeText", value, displayAsText);

    if (value.IsStringManaged())
        FUN_1420b9c80(value.pObjectInterface, &value, value.pString);

    FUN_140bc93e0(this, 1, true);

    char* oldString = welcomeText.pString;
    if (oldString != nullptr)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldString, false);
    }
}
}   // namespace f4m_140bc95b0

// @f4 0x140bc97c0
namespace f4m_140bc97c0 {
class ExtraDataList;
class ExtraTextDisplayData;
class TESObjectREFR {
    char referenceData[0x100];
public:
    ExtraDataList* spExtraList;
    ExtraDataList* GetExtraList() const { return spExtraList; }
};
class TESCondition {
    void* pHead;
public:
    bool IsTrue(TESObjectREFR*, TESObjectREFR*) const;
};
struct BGSLocalizedString : BSFixedString {};
extern const char* FUN_1401b2e10(const BGSLocalizedString*);
struct BGSTerminal {
    struct BodyTextItem {
        BGSLocalizedString text;
        TESCondition conditions;
    };
    char noteData[0x1a0];
    struct BodyTextArray : BSTArrayHeapAllocator, BSTArrayBase {
        bool empty() const { return size == 0; }
        BodyTextItem* begin() const { return empty() ? 0 : static_cast<BodyTextItem*>(data); }
        BodyTextItem* end() const { return empty() ? 0 : static_cast<BodyTextItem*>(data) + size; }
    } BodyTextItemA;
};
extern BGSTerminal* DAT_145a68c38;
struct TerminalReference {
    TESObjectREFR* ptr;
    TESObjectREFR* get() const { return ptr; }
    TESObjectREFR* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
};
extern TerminalReference DAT_145a68e40;
extern TESObjectREFR* DAT_145aa4388;
extern const char DAT_142c4bb83[];
extern const char DAT_142d270d0[]; // disableInput
extern ExtraTextDisplayData* FUN_1400892e0(const ExtraDataList*);
class DynamicMemoryManagementPol;
template<class Char, int Limit, class Policy>
class BSStringT {
public:
    Char* pString;
    unsigned short sLen, sMaxLen;
    bool Set(const Char*, size_t);
    const Char* c_str() const { return pString ? pString : DAT_142c4bb83; }
    unsigned int length() const { return sLen == 0xffff ? static_cast<unsigned int>(strlen(pString)) : sLen; }
};
typedef BSStringT<char,-1,DynamicMemoryManagementPol> DisplayString;
class ExtraTextDisplayData {
public:
    void ReplaceTagsInString(DisplayString&) const;
};
namespace Scaleform { namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        bool SetMember(void*, const char*, const Value&, bool);
        void ObjectRelease(Value*, void*);
    };
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    union { bool boolean; void* object; } mValue;
    size_t DataAux;
    bool IsManagedValue() const { return (Type & 0x40) != 0; }
};
}}
class TerminalMenu {
public:
    enum Element { BodyText = 2 };
    char gameMenuBase[0xe0];
    Scaleform::GFx::Value gfxMenuElements[6];
    void SetBodyText() throw();
    void SetElementVisibility(Element, bool);
    void SetDisplayText(const char*);
};

// src: PC_PDB_2019 0x140bc97c0
void TerminalMenu::SetBodyText() throw()
{
    if (!DAT_145a68c38)
        return;
    const char* text;
    BGSTerminal::BodyTextArray& items = DAT_145a68c38->BodyTextItemA;
    for (BGSTerminal::BodyTextItem *item = items.begin(), *end = items.end(); item != end; ++item) {
        if (item->conditions.IsTrue(DAT_145a68e40.get(), DAT_145aa4388)) {
            text = FUN_1401b2e10(&item->text);
            if (text) {
                if (*text)
                    goto display;
                break;
            }
        }
    }
    SetElementVisibility(BodyText, false);
    return;

display:
    DisplayString strdisplayText;
    strdisplayText.pString = 0;
    strdisplayText.sLen = strdisplayText.sMaxLen = 0;
    strdisplayText.Set(text, 0);
    {
        MemoryManager::AutoScrapBuffer buffer(size_t(strdisplayText.length()) + 1, 8);
        const char* in = strdisplayText.c_str();
        char* out = static_cast<char*>(buffer.pPtr);
        while (in && *in) {
            if (*in != '\r')
                *out++ = *in;
            ++in;
        }
        *out = 0;
        strdisplayText.Set(static_cast<char*>(buffer.pPtr), 0);
    }
    if (DAT_145a68e40) {
        ExtraTextDisplayData* data = FUN_1400892e0(DAT_145a68e40->GetExtraList());
        if (data)
            data->ReplaceTagsInString(strdisplayText);
    }
    Scaleform::GFx::Value& element = gfxMenuElements[4];
    Scaleform::GFx::Value value;
    value.pObjectInterface = 0;
    value.Type = 2;
    value.mValue.boolean = true;
    element.pObjectInterface->SetMember(element.mValue.object, DAT_142d270d0, value, (element.Type & 0x8f) == 10);
    if (value.IsManagedValue())
        value.pObjectInterface->ObjectRelease(&value, value.mValue.object);
    SetDisplayText(strdisplayText.c_str());
    char* allocation = strdisplayText.pString;
    if (allocation)
        MemoryManager::Instance().Deallocate(allocation, false);
}
}   // namespace f4m_140bc97c0
