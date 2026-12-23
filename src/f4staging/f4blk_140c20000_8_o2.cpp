// src/f4staging/f4blk_140c20000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140c28140
namespace f4m_140c28140 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_140c28140: notify the optional object, then report success.
int FUN_140c28140(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140c28140

// @f4 0x140c28170
namespace f4m_140c28170 {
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
int FUN_140c28170(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140c28170

// @f4 0x140c28250
namespace f4m_140c28250 {
class BGSKeyword;
class TBO_InstanceData;

enum MARKER_TYPE
{
    kMarkerType_None = 0
};

class IKeywordFormBase
{
public:
    virtual void Unused0();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
    virtual void Unused2();
};

class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    void* pUnk00;                  // 0x00
    void* pUnk08;                  // 0x08
    void* pUnk10;                  // 0x10
    unsigned short usUnk18;        // 0x18
    unsigned char cFormType;       // 0x1a
    unsigned char ucUnk1b;         // 0x1b
    unsigned int uiUnk1c;          // 0x1c
    void* pUnk20;                  // 0x20
    void* pUnk28;                  // 0x28
    void* pUnk30;                  // 0x30
    void* pUnk38;                  // 0x38
    void* pUnk40;                  // 0x40
    void* pUnk48;                  // 0x48
    IKeywordFormBase keywordForm;  // 0x50
};

class MapMarkerData
{
public:
    MARKER_TYPE GetMarkerType() const;
};

struct MapMarkerKeywordEntry
{
    const BGSKeyword* pKeyword;  // 0x00
    unsigned int formID;         // 0x08
    unsigned int uiUnk0C;        // 0x0c
};

struct TravelMarkerStateChangeEvent
{
    unsigned int uiUnk00;              // 0x00
    unsigned int uiUnk04;              // 0x04
    MapMarkerData* pMapMarkerData;     // 0x08
};

template <typename T>
class PipboyPrimitiveValue
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void OnValueChanged();
    void* pUnk08;   // 0x08
    void* pUnk10;   // 0x10
    T value;        // 0x18

    void SetValue(T avValue)
    {
        if (value != avValue)
        {
            value = avValue;
            OnValueChanged();
        }
    }
};

struct MapMarkerPipboyClosure
{
    bool* pTravelLocFound;                                  // 0x00
    bool* pMarkerFound;                                     // 0x08
    BGSKeyword** ppKeyword;                                 // 0x10
    PipboyPrimitiveValue<unsigned int>** ppMarkerType;      // 0x18
    TravelMarkerStateChangeEvent* pEvent;                   // 0x20
};

extern BGSKeyword* DAT_1459dd780;
extern BGSKeyword* DAT_1459dd860;
extern BGSKeyword* DAT_1459dd828;

// src: PC_PDB_2019 0x140c28250
int FUN_140c28250(MapMarkerPipboyClosure* self, MapMarkerKeywordEntry* arData)
{
    if (DAT_1459dd780 && arData->pKeyword == DAT_1459dd780)
    {
        *self->pTravelLocFound = true;

        TESForm* pForm = TESForm::GetFormByNumericID(arData->formID);
        if (pForm && pForm->cFormType == 0x40)
        {
            BGSKeyword* pTravelKeyword = DAT_1459dd860;
            BGSKeyword* pCityKeyword = DAT_1459dd828;
            IKeywordFormBase* pKeywords = &pForm->keywordForm;

            if (pKeywords->HasKeyword(pTravelKeyword, 0))
                *self->pMarkerFound = true;
            else if (pKeywords->HasKeyword(*self->ppKeyword, 0))
                (*self->ppMarkerType)->SetValue(0x42);
            else if (pKeywords->HasKeyword(pCityKeyword, 0))
                (*self->ppMarkerType)->SetValue(0x43);
            else
            {
                unsigned long long mt = (unsigned int)self->pEvent->pMapMarkerData->GetMarkerType();
                (*self->ppMarkerType)->SetValue((unsigned int)mt);
            }
        }

        return 0;
    }

    return 1;
}
}   // namespace f4m_140c28250

// @f4 0x140c283a0
namespace f4m_140c283a0 {
struct TESObjectREFR;

struct FormEvent
{
    void* source;
    uint32_t formID;
};

struct FormMatcher
{
    virtual void Unk00();
    virtual bool Matches(TESObjectREFR* ref, void* context);
};

struct TESForm
{
    const void* const* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    FormMatcher matcher;
};

extern void* DAT_1459dd780;
TESForm* FUN_140152c90(uint32_t formID);

struct MatchFunctor
{
    TESObjectREFR** ref;
    bool* found;

    int FUN_140c283a0(const FormEvent* event);
};

int MatchFunctor::FUN_140c283a0(const FormEvent* event)
{
    if (!DAT_1459dd780 || event->source != DAT_1459dd780)
        return 1;
    TESForm* form = FUN_140152c90(event->formID);
    if (form && form->formType == 0x40 && form->matcher.Matches(*ref, 0))
        *found = true;
    return 0;
}
}   // namespace f4m_140c283a0

// @f4 0x140c28e80
namespace f4m_140c28e80 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c28e80(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c28e80

// @f4 0x140c28f00
namespace f4m_140c28f00 {
extern char* DAT_1438ccfd0;
void FUN_140006a20(void* destination, void* source, uint32_t identifier);

// FUN_140c28f00: looks up a non-null handle and, when present, forwards it
// together with the context identifier to the object at the fixed global slot.
bool FUN_140c28f00(uint32_t* identifier, void** handleOut)
{
    void* handle = *handleOut;
    if (handle)
    {
        FUN_140006a20(DAT_1438ccfd0 + 0x200, handle, *identifier);
    }
    return false;
}
}   // namespace f4m_140c28f00

// @f4 0x140c28f80
namespace f4m_140c28f80 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c28f80(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c28f80
