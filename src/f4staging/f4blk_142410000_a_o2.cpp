// src/f4staging/f4blk_142410000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14241a0c0
namespace f4m_14241a0c0 {
// Always false (a trivial override).
bool FUN_14241a0c0()
{
    return false;
}
}   // namespace f4m_14241a0c0

// @f4 0x14241a790
namespace f4m_14241a790 {
// Does nothing (an empty override or callback).
void FUN_14241a790()
{
}
}   // namespace f4m_14241a790

// @f4 0x14241a7a0
namespace f4m_14241a7a0 {
void FUN_14241a940(void*, void*, const char*, const char*);

void FUN_14241a7a0(void* apArg1, void* apArg2)
{
    FUN_14241a940(apArg1, apArg2, "DisplayStatusWindow", "StatusWindow");
}
}   // namespace f4m_14241a7a0

// @f4 0x14241a7c0
namespace f4m_14241a7c0 {
// Does nothing (an empty override or callback).
void FUN_14241a7c0()
{
}
}   // namespace f4m_14241a7c0

// @f4 0x14241a7d0
namespace f4m_14241a7d0 {
// Does nothing (an empty override or callback).
void FUN_14241a7d0()
{
}
}   // namespace f4m_14241a7d0

// @f4 0x14241a7e0
namespace f4m_14241a7e0 {
// Does nothing (an empty override or callback).
void FUN_14241a7e0()
{
}
}   // namespace f4m_14241a7e0

// @f4 0x14241a7f0
namespace f4m_14241a7f0 {
void FUN_14241a940(void* first, void* second, const char* method, const char* object);

// Calls FUN_14241a940 with the method "RemoveStatusWindow" of the object "StatusWindow".  src: STRING "StatusWindow", "RemoveStatusWindow"
void StatusWindowRemoveStatusWindow(void* first, void* second)
{
    FUN_14241a940(first, second, "RemoveStatusWindow", "StatusWindow");
}
}   // namespace f4m_14241a7f0

// @f4 0x14241a810
namespace f4m_14241a810 {
// Does nothing (an empty override or callback).
void FUN_14241a810()
{
}
}   // namespace f4m_14241a810

// @f4 0x14241a820
namespace f4m_14241a820 {
void FUN_14241a940(void* first, void* second, const char* method, const char* object);

// Calls FUN_14241a940 with the method "SetConversionStatus" of the object "StatusWindow".  src: STRING "StatusWindow", "SetConversionStatus"
void StatusWindowSetConversionStatus(void* first, void* second)
{
    FUN_14241a940(first, second, "SetConversionStatus", "StatusWindow");
}
}   // namespace f4m_14241a820

// @f4 0x14241a840
namespace f4m_14241a840 {
// Does nothing (an empty override or callback).
void FUN_14241a840()
{
}
}   // namespace f4m_14241a840

// @f4 0x14241a850
namespace f4m_14241a850 {
void FUN_14241a940(void* first, void* second, const char* method, const char* object);

// Calls FUN_14241a940 with the method "SetCurrentInputLanguage" of the object "LangBar".  src: STRING "LangBar", "SetCurrentInputLanguage"
void LangBarSetCurrentInputLanguage(void* first, void* second)
{
    FUN_14241a940(first, second, "SetCurrentInputLanguage", "LangBar");
}
}   // namespace f4m_14241a850

// @f4 0x14241a870
namespace f4m_14241a870 {
// Does nothing (an empty override or callback).
void FUN_14241a870()
{
}
}   // namespace f4m_14241a870

// @f4 0x14241a880
namespace f4m_14241a880 {
void FUN_14241a940(void* first, void* second, const char* method, const char* object);

// Calls FUN_14241a940 with the method "SetIMEName" of the object "LangBar".  src: STRING "LangBar", "SetIMEName"
void LangBarSetIMEName(void* first, void* second)
{
    FUN_14241a940(first, second, "SetIMEName", "LangBar");
}
}   // namespace f4m_14241a880

// @f4 0x14241a8a0
namespace f4m_14241a8a0 {
// Does nothing (an empty override or callback).
void FUN_14241a8a0()
{
}
}   // namespace f4m_14241a8a0

// @f4 0x14241a8b0
namespace f4m_14241a8b0 {
void FUN_14241a940(void* first, void* second, const char* method, const char* object);

// Calls FUN_14241a940 with the method "SetSupportedIMENames" of the object "LangBar".  src: STRING "LangBar", "SetSupportedIMENames"
void LangBarSetSupportedIMENames(void* first, void* second)
{
    FUN_14241a940(first, second, "SetSupportedIMENames", "LangBar");
}
}   // namespace f4m_14241a8b0

// @f4 0x14241a8d0
namespace f4m_14241a8d0 {
// Does nothing (an empty override or callback).
void FUN_14241a8d0()
{
}
}   // namespace f4m_14241a8d0

// @f4 0x14241a8e0
namespace f4m_14241a8e0 {
void FUN_14241a940(void* first, void* second, const char* method, const char* object);

// Calls FUN_14241a940 with the method "SetSupportedLanguages" of the object "LangBar".  src: STRING "LangBar", "SetSupportedLanguages"
void LangBarSetSupportedLanguages(void* first, void* second)
{
    FUN_14241a940(first, second, "SetSupportedLanguages", "LangBar");
}
}   // namespace f4m_14241a8e0

// @f4 0x14241a900
namespace f4m_14241a900 {
// Does nothing (an empty override or callback).
void FUN_14241a900()
{
}
}   // namespace f4m_14241a900

// @f4 0x14241a910
namespace f4m_14241a910 {
void FUN_14241a940(void* first, void* second, const char* method, const char* object);

// Calls FUN_14241a940 with the method "SetCurrentLanguage" of the object "StatusWindow".  src: STRING "StatusWindow", "SetCurrentLanguage"
void StatusWindowSetCurrentLanguage(void* first, void* second)
{
    FUN_14241a940(first, second, "SetCurrentLanguage", "StatusWindow");
}
}   // namespace f4m_14241a910

// @f4 0x14241a930
namespace f4m_14241a930 {
struct UnkObject {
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
    uint8_t unk58;
};

unsigned int FUN_14241a930(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_14241a930

// @f4 0x14241abb0
namespace f4m_14241abb0 {
// Does nothing (an empty override or callback).
void FUN_14241abb0()
{
}
}   // namespace f4m_14241abb0

// @f4 0x14241ac90
namespace f4m_14241ac90 {
uint64_t FUN_142123970(uint64_t, uint64_t);

extern unsigned char DAT_142c4bb83[];

bool FUN_14241ac90(uint64_t arg1, uint64_t arg2)
{
    FUN_142123970(arg2, reinterpret_cast<uintptr_t>(DAT_142c4bb83));
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>((value2 & 0xfffffffffffffffcULL));
    return (value3 & 0x7fffffffffffffffULL) != 0;
}
}   // namespace f4m_14241ac90

// @f4 0x14241ace0
namespace f4m_14241ace0 {
class DispatchInterface14241ace0_11 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_14241ace0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14241ace0_11*>(arg1)->Invoke(13);
    *reinterpret_cast<uint64_t*>(arg2) = callResult1;
    return arg2;
}
}   // namespace f4m_14241ace0

// @f4 0x14241ad00
namespace f4m_14241ad00 {
// FUN_14241ad00: unknown purpose; returns 0.
int FUN_14241ad00()
{
    return 0;
}
}   // namespace f4m_14241ad00
