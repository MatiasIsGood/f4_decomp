// src/f4staging/f4blk_1429d0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1429d6020
namespace f4m_1429d6020 {
extern unsigned char DAT_1459dacf8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d6020()
{
	FUN_1414a5bf0(DAT_1459dacf8, 0);
}
}   // namespace f4m_1429d6020

// @f4 0x1429d6030
namespace f4m_1429d6030 {
extern uint8_t DAT_142b6e5d0;
void* FUN_142936bcc(void*);

void* FUN_1429d6030(void) {
    return FUN_142936bcc(&DAT_142b6e5d0);
}
}   // namespace f4m_1429d6030

// @f4 0x1429d6040
namespace f4m_1429d6040 {
extern unsigned char DAT_1459dad08[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b6e5e0();

void FUN_1429d6040()
{
    FUN_1402d1b70(DAT_1459dad08, "FemaleKeyword_DO", 4, "This keyword gets used by TESNPC's HasKeyword to say the npc should load female anims.");
    FUN_142936bcc(FUN_142b6e5e0);
}
}   // namespace f4m_1429d6040

// @f4 0x1429d6080
namespace f4m_1429d6080 {
class BSFixedString;

extern BSFixedString DAT_1459daf10;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6e5f0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d6080()
{
    FUN_141b41d40(&DAT_1459daf10, "Gender");
    FUN_142936bcc(FUN_142b6e5f0);
}
}   // namespace f4m_1429d6080

// @f4 0x1429d60b0
namespace f4m_1429d60b0 {
extern uint8_t DAT_142b6e600;
void* FUN_142936bcc(void*);

void* FUN_1429d60b0(void) {
    return FUN_142936bcc(&DAT_142b6e600);
}
}   // namespace f4m_1429d60b0

// @f4 0x1429d60c0
namespace f4m_1429d60c0 {
extern unsigned char DAT_1459dad04[];
void FUN_140151e10(void*, unsigned char, void (*)());
void FUN_1405c1610();

void FUN_1429d60c0()
{
    FUN_140151e10(DAT_1459dad04, 0x2d, FUN_1405c1610);
}
}   // namespace f4m_1429d60c0

// @f4 0x1429d60e0
namespace f4m_1429d60e0 {
extern unsigned char DAT_1459dae20[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b6e610();

void FUN_1429d60e0()
{
    FUN_1402d1b70(DAT_1459dae20, "NoWorkbenchRename_DO", 4, "Keyword to designate a robot that cannot be renamed at a workbench, e.g. Codsworth.");
    FUN_142936bcc(FUN_142b6e610);
}
}   // namespace f4m_1429d60e0

// @f4 0x1429d6120
namespace f4m_1429d6120 {
extern unsigned char DAT_1459dadb0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b6e620();

void FUN_1429d6120()
{
    FUN_1402d1b70(DAT_1459dadb0, "PlayerChildKeyword_DO", 4, "Actors with this keyword use the player features combined with their opposite spouse NPC.");
    FUN_142936bcc(FUN_142b6e620);
}
}   // namespace f4m_1429d6120

// @f4 0x1429d6160
namespace f4m_1429d6160 {
extern unsigned char DAT_1459dad78[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b6e630();

void FUN_1429d6160()
{
    FUN_1402d1b70(DAT_1459dad78, "PlayerSpouseFemale_DO", 0x2d, "The player female spouse NPC.");
    FUN_142936bcc(FUN_142b6e630);
}
}   // namespace f4m_1429d6160

// @f4 0x1429d61a0
namespace f4m_1429d61a0 {
extern unsigned char DAT_1459dad40[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b6e640();

void FUN_1429d61a0()
{
    FUN_1402d1b70(DAT_1459dad40, "PlayerSpouseMale_DO", 0x2d, "The player male spouse NPC.");
    FUN_142936bcc(FUN_142b6e640);
}
}   // namespace f4m_1429d61a0

// @f4 0x1429d61e0
namespace f4m_1429d61e0 {
class BSFixedString;

extern BSFixedString DAT_1459daf08;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6e650();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d61e0()
{
    FUN_141b41d40(&DAT_1459daf08, "PronounInt");
    FUN_142936bcc(FUN_142b6e650);
}
}   // namespace f4m_1429d61e0

// @f4 0x1429d6210
namespace f4m_1429d6210 {
class BSFixedString;

extern BSFixedString DAT_1459daee8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6e660();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d6210()
{
    FUN_141b41d40(&DAT_1459daee8, "PronounObj");
    FUN_142936bcc(FUN_142b6e660);
}
}   // namespace f4m_1429d6210

// @f4 0x1429d6240
namespace f4m_1429d6240 {
class BSFixedString;

extern BSFixedString DAT_1459daef8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6e670();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d6240()
{
    FUN_141b41d40(&DAT_1459daef8, "PronounPosObj");
    FUN_142936bcc(FUN_142b6e670);
}
}   // namespace f4m_1429d6240

// @f4 0x1429d6270
namespace f4m_1429d6270 {
class BSFixedString;

extern BSFixedString DAT_1459daef0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6e680();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d6270()
{
    FUN_141b41d40(&DAT_1459daef0, "PronounPos");
    FUN_142936bcc(FUN_142b6e680);
}
}   // namespace f4m_1429d6270

// @f4 0x1429d62a0
namespace f4m_1429d62a0 {
class BSFixedString;

extern BSFixedString DAT_1459daf00;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6e690();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d62a0()
{
    FUN_141b41d40(&DAT_1459daf00, "PronounRef");
    FUN_142936bcc(FUN_142b6e690);
}
}   // namespace f4m_1429d62a0

// @f4 0x1429d62d0
namespace f4m_1429d62d0 {
class BSFixedString;

extern BSFixedString DAT_1459daee0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6e6a0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d62d0()
{
    FUN_141b41d40(&DAT_1459daee0, "Pronoun");
    FUN_142936bcc(FUN_142b6e6a0);
}
}   // namespace f4m_1429d62d0

// @f4 0x1429d6300
namespace f4m_1429d6300 {
class BSFixedString;

extern BSFixedString DAT_1459daf18;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6e6b0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d6300()
{
    FUN_141b41d40(&DAT_1459daf18, "Race");
    FUN_142936bcc(FUN_142b6e6b0);
}
}   // namespace f4m_1429d6300

// @f4 0x1429d6330
namespace f4m_1429d6330 {
extern unsigned char DAT_1459dade8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b6e6c0();

void FUN_1429d6330()
{
    FUN_1402d1b70(DAT_1459dade8, "RemoveBeforeFastTravel_DO", 4, "Objects with this keyword will be removed from the player before fast travel");
    FUN_142936bcc(FUN_142b6e6c0);
}
}   // namespace f4m_1429d6330

// @f4 0x1429d6370
namespace f4m_1429d6370 {
extern unsigned char DAT_1459dae58[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b6e6d0();

void FUN_1429d6370()
{
    FUN_1402d1b70(DAT_1459dae58, "ScaleCustomCharController_DO", 4, "Actors with this keyword will scale their custom character controller shape.");
    FUN_142936bcc(FUN_142b6e6d0);
}
}   // namespace f4m_1429d6370

// @f4 0x1429d63b0
namespace f4m_1429d63b0 {
class BSFixedString;

extern BSFixedString DAT_1459daf20;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6e6e0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d63b0()
{
    FUN_141b41d40(&DAT_1459daf20, "ShortName");
    FUN_142936bcc(FUN_142b6e6e0);
}
}   // namespace f4m_1429d63b0

// @f4 0x1429d63e0
namespace f4m_1429d63e0 {
extern uint8_t DAT_1459dae90;
void* FUN_141b10910(void*);

void* FUN_1429d63e0(void) {
    return FUN_141b10910(&DAT_1459dae90);
}
}   // namespace f4m_1429d63e0

// @f4 0x1429d63f0
namespace f4m_1429d63f0 {
extern uint8_t DAT_142b6e6f0;
void* FUN_142936bcc(void*);

void* FUN_1429d63f0(void) {
    return FUN_142936bcc(&DAT_142b6e6f0);
}
}   // namespace f4m_1429d63f0

// @f4 0x1429d64c0
namespace f4m_1429d64c0 {
class BSFixedString;

extern BSFixedString DAT_1459daf28;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6e780();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d64c0()
{
    FUN_141b41d40(&DAT_1459daf28, "Neck");
    FUN_142936bcc(FUN_142b6e780);
}
}   // namespace f4m_1429d64c0

// @f4 0x1429d65d0
namespace f4m_1429d65d0 {
extern float DAT_143715364;
extern float DAT_1459dacf4;

float FUN_1429d65d0()
{
    DAT_1459dacf4 = 1.0f / DAT_143715364;
    return 1.0f / DAT_143715364;
}
}   // namespace f4m_1429d65d0

// @f4 0x1429d66d0
namespace f4m_1429d66d0 {
extern float DAT_1459dacec;
extern float DAT_1459dacf0;

void FUN_1429d66d0()
{
    DAT_1459dacf0 = DAT_1459dacec;
}
}   // namespace f4m_1429d66d0

// @f4 0x1429d66f0
namespace f4m_1429d66f0 {
extern float DAT_1459dacec;
extern float DAT_1459dad00;

void FUN_1429d66f0()
{
    DAT_1459dad00 = DAT_1459dacec;
}
}   // namespace f4m_1429d66f0

// @f4 0x1429d6710
namespace f4m_1429d6710 {
extern float DAT_1459dace0;
extern float DAT_1459dace4;

void FUN_1429d6710()
{
    DAT_1459dace4 = DAT_1459dace0;
}
}   // namespace f4m_1429d6710

// @f4 0x1429d6730
namespace f4m_1429d6730 {
extern float DAT_1459dace0;
extern float DAT_1459dace8;

void FUN_1429d6730()
{
    DAT_1459dace8 = DAT_1459dace0;
}
}   // namespace f4m_1429d6730

// @f4 0x1429d6a50
namespace f4m_1429d6a50 {
class TESNPC;
class IFormFactory;

void FUN_140151bd0(uint8_t formType, IFormFactory* factory) throw();
int FUN_142936bcc(void (*function)());
void FUN_142b6ea90();

// Creates forms of one type; registers itself for its form type on construction.  src: RTTI
class __declspec(novtable) IFormFactory
{
public:
    IFormFactory(uint8_t formType) { FUN_140151bd0(formType, this); }

    virtual void* Create();
};

// Names a bound object's type for the editor.
struct FormTypeName
{
    const char* name;
};

extern FormTypeName DAT_143715470;

// The factory for one bound-object form class.  src: RTTI
template <class T, int FormType, int Category, int Flags>
class ConcreteBoundObjectFormFactory : public IFormFactory
{
public:
    ConcreteBoundObjectFormFactory() : IFormFactory(FormType), typeName(&DAT_143715470) {}

    virtual void* Create();

    void* reserved;              // 0x08
    FormTypeName* typeName;      // 0x10
};

extern ConcreteBoundObjectFormFactory<TESNPC, 0x2d, 13, 0> DAT_143715488;

// Dynamic initializer: builds the NPC form factory and registers its destruction at exit.
void FUN_1429d6a50()
{
    new (&DAT_143715488) ConcreteBoundObjectFormFactory<TESNPC, 0x2d, 13, 0>();
    FUN_142936bcc(FUN_142b6ea90);
}
}   // namespace f4m_1429d6a50

// @f4 0x1429d6a90
namespace f4m_1429d6a90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1437156b0[];
void FUN_1400240b0();
void FUN_142b6eac0();
int FUN_142936bcc(void (*callback)());

// src: string sGenderFemale; registers the game setting and its exit handler.
int RegisterSGenderFemale() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1437156b0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6eac0);
}
}   // namespace f4m_1429d6a90

// @f4 0x1429d6af0
namespace f4m_1429d6af0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_143715698[];
void FUN_1400240b0();
void FUN_142b6eb00();
int FUN_142936bcc(void (*callback)());

// src: string sGenderMale; registers the game setting and its exit handler.
int RegisterSGenderMale() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_143715698);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6eb00);
}
}   // namespace f4m_1429d6af0

// @f4 0x1429d6b50
namespace f4m_1429d6b50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_143715590[];
void FUN_1400240b0();
void FUN_142b6eb40();
int FUN_142936bcc(void (*callback)());

// src: string sPronounFemale; registers the game setting and its exit handler.
int RegisterSPronounFemale() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_143715590);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6eb40);
}
}   // namespace f4m_1429d6b50

// @f4 0x1429d6bb0
namespace f4m_1429d6bb0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_143715680[];
void FUN_1400240b0();
void FUN_142b6eb80();
int FUN_142936bcc(void (*callback)());

// src: string sPronounIntFemale; registers the game setting and its exit handler.
int RegisterSPronounIntFemale() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_143715680);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6eb80);
}
}   // namespace f4m_1429d6bb0

// @f4 0x1429d6c10
namespace f4m_1429d6c10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_143715668[];
void FUN_1400240b0();
void FUN_142b6ebc0();
int FUN_142936bcc(void (*callback)());

// src: string sPronounIntMale; registers the game setting and its exit handler.
int RegisterSPronounIntMale() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_143715668);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6ebc0);
}
}   // namespace f4m_1429d6c10

// @f4 0x1429d6c70
namespace f4m_1429d6c70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_143715578[];
void FUN_1400240b0();
void FUN_142b6ec00();
int FUN_142936bcc(void (*callback)());

// src: string sPronounMale; registers the game setting and its exit handler.
int RegisterSPronounMale() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_143715578);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6ec00);
}
}   // namespace f4m_1429d6c70

// @f4 0x1429d6cd0
namespace f4m_1429d6cd0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1437155c0[];
void FUN_1400240b0();
void FUN_142b6ec40();
int FUN_142936bcc(void (*callback)());

// src: string sPronounObjFemale; registers the game setting and its exit handler.
int RegisterSPronounObjFemale() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1437155c0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6ec40);
}
}   // namespace f4m_1429d6cd0

// @f4 0x1429d6d30
namespace f4m_1429d6d30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1437155a8[];
void FUN_1400240b0();
void FUN_142b6ec80();
int FUN_142936bcc(void (*callback)());

// src: string sPronounObjMale; registers the game setting and its exit handler.
int RegisterSPronounObjMale() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1437155a8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6ec80);
}
}   // namespace f4m_1429d6d30

// @f4 0x1429d6d90
namespace f4m_1429d6d90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1437155f0[];
void FUN_1400240b0();
void FUN_142b6ecc0();
int FUN_142936bcc(void (*callback)());

// src: string sPronounPosFemale; registers the game setting and its exit handler.
int RegisterSPronounPosFemale() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1437155f0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6ecc0);
}
}   // namespace f4m_1429d6d90

// @f4 0x1429d6df0
namespace f4m_1429d6df0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1437155d8[];
void FUN_1400240b0();
void FUN_142b6ed00();
int FUN_142936bcc(void (*callback)());

// src: string sPronounPosMale; registers the game setting and its exit handler.
int RegisterSPronounPosMale() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1437155d8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6ed00);
}
}   // namespace f4m_1429d6df0

// @f4 0x1429d6e50
namespace f4m_1429d6e50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_143715620[];
void FUN_1400240b0();
void FUN_142b6ed40();
int FUN_142936bcc(void (*callback)());

// src: string sPronounPosObjFemale; registers the game setting and its exit handler.
int RegisterSPronounPosObjFemale() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_143715620);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6ed40);
}
}   // namespace f4m_1429d6e50

// @f4 0x1429d6eb0
namespace f4m_1429d6eb0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_143715608[];
void FUN_1400240b0();
void FUN_142b6ed80();
int FUN_142936bcc(void (*callback)());

// src: string sPronounPosObjMale; registers the game setting and its exit handler.
int RegisterSPronounPosObjMale() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_143715608);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6ed80);
}
}   // namespace f4m_1429d6eb0

// @f4 0x1429d6f10
namespace f4m_1429d6f10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_143715650[];
void FUN_1400240b0();
void FUN_142b6edc0();
int FUN_142936bcc(void (*callback)());

// src: string sPronounRefFemale; registers the game setting and its exit handler.
int RegisterSPronounRefFemale() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_143715650);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6edc0);
}
}   // namespace f4m_1429d6f10

// @f4 0x1429d6f70
namespace f4m_1429d6f70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_143715638[];
void FUN_1400240b0();
void FUN_142b6ee00();
int FUN_142936bcc(void (*callback)());

// src: string sPronounRefMale; registers the game setting and its exit handler.
int RegisterSPronounRefMale() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_143715638);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6ee00);
}
}   // namespace f4m_1429d6f70

// @f4 0x1429d6fd0
namespace f4m_1429d6fd0 {
extern float DAT_1459dacf4;
extern float DAT_1459daf40;
extern float DAT_1459daf44;
extern float DAT_1459daf48;

void FUN_1429d6fd0()
{
	DAT_1459daf40 = DAT_1459dacf4;
	DAT_1459daf44 = DAT_1459dacf4;
	DAT_1459daf48 = DAT_1459dacf4;
}
}   // namespace f4m_1429d6fd0
