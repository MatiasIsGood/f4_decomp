// src/f4staging/f4blk_1406b0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1406b6060
namespace f4m_1406b6060 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation>, BGSAIWorldLocationFactory>
extern const void* const DAT_142cf0680;
// vtable of AutoRegisterCreator<BGSAIWorldLocationInteriorCell, BGSAIWorldLocationFactory>
extern const void* const DAT_142cf06a0;

class BSFixedString;

void* FUN_140005480();
void FUN_1406bffb0(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSAIWorldLocationInteriorCell, BGSAIWorldLocationFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IAIWorldLocation
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSAIWorldLocationInteriorCell(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0680;
    const void* self = creator;
    FUN_1406bffb0(static_cast<char*>(FUN_140005480()) + 8, key, &self);
    *creator = &DAT_142cf06a0;
    return creator;
}
}   // namespace f4m_1406b6060

// @f4 0x1406b60b0
namespace f4m_1406b60b0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>
extern const void* const DAT_142cf0618;
// vtable of AutoRegisterCreator<BGSAIWorldLocationPointRadius, BGSAIWorldLocationFactory>
extern const void* const DAT_142cf0638;

class BSFixedString;

void* FUN_140005480();
void FUN_1406bffb0(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSAIWorldLocationPointRadius, BGSAIWorldLocationFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IAIWorldLocation
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSAIWorldLocationPointRadius(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0618;
    const void* self = creator;
    FUN_1406bffb0(static_cast<char*>(FUN_140005480()) + 8, key, &self);
    *creator = &DAT_142cf0638;
    return creator;
}
}   // namespace f4m_1406b60b0

// @f4 0x1406b6100
namespace f4m_1406b6100 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation>, BGSAIWorldLocationFactory>
extern const void* const DAT_142cf06e8;
// vtable of AutoRegisterCreator<BGSAIWorldLocationPrimitive, BGSAIWorldLocationFactory>
extern const void* const DAT_142cf0708;

class BSFixedString;

void* FUN_140005480();
void FUN_1406bffb0(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSAIWorldLocationPrimitive, BGSAIWorldLocationFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IAIWorldLocation
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSAIWorldLocationPrimitive(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf06e8;
    const void* self = creator;
    FUN_1406bffb0(static_cast<char*>(FUN_140005480()) + 8, key, &self);
    *creator = &DAT_142cf0708;
    return creator;
}
}   // namespace f4m_1406b6100

// @f4 0x1406b6150
namespace f4m_1406b6150 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>
extern const void* const DAT_142cf05b0;
// vtable of AutoRegisterCreator<BGSAIWorldLocationRefRadius, BGSAIWorldLocationFactory>
extern const void* const DAT_142cf05d0;

class BSFixedString;

void* FUN_140005480();
void FUN_1406bffb0(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSAIWorldLocationRefRadius, BGSAIWorldLocationFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IAIWorldLocation
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSAIWorldLocationRefRadius(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf05b0;
    const void* self = creator;
    FUN_1406bffb0(static_cast<char*>(FUN_140005480()) + 8, key, &self);
    *creator = &DAT_142cf05d0;
    return creator;
}
}   // namespace f4m_1406b6150

// @f4 0x1406b61a0
namespace f4m_1406b61a0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureAcquireExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0b30;
// vtable of AutoRegisterCreator<BGSProcedureAcquireExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0b50;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureAcquireExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureAcquireExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0b30;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf0b50;
    return creator;
}
}   // namespace f4m_1406b61a0

// @f4 0x1406b61f0
namespace f4m_1406b61f0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureActivateExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0b90;
// vtable of AutoRegisterCreator<BGSProcedureActivateExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0bb0;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureActivateExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureActivateExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0b90;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf0bb0;
    return creator;
}
}   // namespace f4m_1406b61f0

// @f4 0x1406b6240
namespace f4m_1406b6240 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0c08;
// vtable of AutoRegisterCreator<BGSProcedureDialogueActivateExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0c28;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureDialogueActivateExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureDialogueActivateExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0c08;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf0c28;
    return creator;
}
}   // namespace f4m_1406b6240

// @f4 0x1406b6290
namespace f4m_1406b6290 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0c78;
// vtable of AutoRegisterCreator<BGSProcedureDialogueExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0c98;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureDialogueExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureDialogueExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0c78;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf0c98;
    return creator;
}
}   // namespace f4m_1406b6290

// @f4 0x1406b62e0
namespace f4m_1406b62e0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDoneExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0cd8;
// vtable of AutoRegisterCreator<BGSProcedureDoneExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0cf8;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureDoneExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureDoneExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0cd8;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf0cf8;
    return creator;
}
}   // namespace f4m_1406b62e0

// @f4 0x1406b6330
namespace f4m_1406b6330 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEatExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0d40;
// vtable of AutoRegisterCreator<BGSProcedureEatExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0d60;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureEatExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureEatExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0d40;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf0d60;
    return creator;
}
}   // namespace f4m_1406b6330

// @f4 0x1406b6380
namespace f4m_1406b6380 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEscortExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0da8;
// vtable of AutoRegisterCreator<BGSProcedureEscortExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0dc8;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureEscortExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureEscortExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0da8;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf0dc8;
    return creator;
}
}   // namespace f4m_1406b6380

// @f4 0x1406b63d0
namespace f4m_1406b63d0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFindExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0e10;
// vtable of AutoRegisterCreator<BGSProcedureFindExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0e30;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureFindExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureFindExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0e10;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf0e30;
    return creator;
}
}   // namespace f4m_1406b63d0

// @f4 0x1406b6420
namespace f4m_1406b6420 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFleeExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0e70;
// vtable of AutoRegisterCreator<BGSProcedureFleeExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0e90;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureFleeExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureFleeExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0e70;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf0e90;
    return creator;
}
}   // namespace f4m_1406b6420

// @f4 0x1406b6470
namespace f4m_1406b6470 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlightGrabExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0ee0;
// vtable of AutoRegisterCreator<BGSProcedureFlightGrabExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0f00;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureFlightGrabExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureFlightGrabExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0ee0;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf0f00;
    return creator;
}
}   // namespace f4m_1406b6470

// @f4 0x1406b64c0
namespace f4m_1406b64c0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0f40;
// vtable of AutoRegisterCreator<BGSProcedureFollowExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0f60;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureFollowExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureFollowExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0f40;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf0f60;
    return creator;
}
}   // namespace f4m_1406b64c0

// @f4 0x1406b6510
namespace f4m_1406b6510 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0fa8;
// vtable of AutoRegisterCreator<BGSProcedureGuardExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0fc8;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureGuardExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureGuardExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0fa8;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf0fc8;
    return creator;
}
}   // namespace f4m_1406b6510

// @f4 0x1406b6560
namespace f4m_1406b6560 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrackExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1008;
// vtable of AutoRegisterCreator<BGSProcedureHeadtrackExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1028;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureHeadtrackExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureHeadtrackExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf1008;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf1028;
    return creator;
}
}   // namespace f4m_1406b6560

// @f4 0x1406b65b0
namespace f4m_1406b65b0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoldPositionExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1078;
// vtable of AutoRegisterCreator<BGSProcedureHoldPositionExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1098;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureHoldPositionExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureHoldPositionExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf1078;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf1098;
    return creator;
}
}   // namespace f4m_1406b65b0

// @f4 0x1406b6600
namespace f4m_1406b6600 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoverExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf10e0;
// vtable of AutoRegisterCreator<BGSProcedureHoverExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1100;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureHoverExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureHoverExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf10e0;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf1100;
    return creator;
}
}   // namespace f4m_1406b6600

// @f4 0x1406b6650
namespace f4m_1406b6650 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1150;
// vtable of AutoRegisterCreator<BGSProcedureKeepAnEyeOnExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1170;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureKeepAnEyeOnExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureKeepAnEyeOnExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf1150;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf1170;
    return creator;
}
}   // namespace f4m_1406b6650

// @f4 0x1406b66a0
namespace f4m_1406b66a0 {
struct ProcedureName
{
    const char* text;
};
struct ProcedureCreatorTable;
struct ProcedureCreator
{
    const ProcedureCreatorTable* vtable;
};
struct ProcedureRegistry
{
    uint32_t capacity;
};
struct ProcedureFactory
{
    void* factoryState;
    ProcedureRegistry registry;
};

extern const ProcedureCreatorTable DAT_142cf11c0;
extern const ProcedureCreatorTable DAT_142cf11e0;

ProcedureFactory* FUN_1406bf130();
bool FUN_1406c0040(ProcedureRegistry* registry, const ProcedureName* name,
                   ProcedureCreator** creator);

ProcedureCreator* FUN_1406b66a0(ProcedureCreator* creator, const ProcedureName* name)
{
    creator->vtable = &DAT_142cf11c0;
    ProcedureCreator* registration = creator;
    ProcedureFactory* factory = FUN_1406bf130();
    FUN_1406c0040(&factory->registry, name, &registration);
    creator->vtable = &DAT_142cf11e0;
    return creator;
}
}   // namespace f4m_1406b66a0

// @f4 0x1406b66f0
namespace f4m_1406b66f0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureOrbitExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1228;
// vtable of AutoRegisterCreator<BGSProcedureOrbitExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1248;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureOrbitExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureOrbitExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf1228;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf1248;
    return creator;
}
}   // namespace f4m_1406b66f0

// @f4 0x1406b6740
namespace f4m_1406b6740 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePatrolExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1290;
// vtable of AutoRegisterCreator<BGSProcedurePatrolExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf12b0;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedurePatrolExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedurePatrolExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf1290;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf12b0;
    return creator;
}
}   // namespace f4m_1406b6740

// @f4 0x1406b6790
namespace f4m_1406b6790 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePlayIdleExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf12f0;
// vtable of AutoRegisterCreator<BGSProcedurePlayIdleExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1310;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedurePlayIdleExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedurePlayIdleExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf12f0;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf1310;
    return creator;
}
}   // namespace f4m_1406b6790

// @f4 0x1406b67e0
namespace f4m_1406b67e0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRangeExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1750;
// vtable of AutoRegisterCreator<BGSProcedureRangeExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1770;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureRangeExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureRangeExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf1750;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf1770;
    return creator;
}
}   // namespace f4m_1406b67e0

// @f4 0x1406b6830
namespace f4m_1406b6830 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandboxExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1358;
// vtable of AutoRegisterCreator<BGSProcedureSandboxExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1378;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureSandboxExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureSandboxExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf1358;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf1378;
    return creator;
}
}   // namespace f4m_1406b6830

// @f4 0x1406b6880
namespace f4m_1406b6880 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSayExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf13b8;
// vtable of AutoRegisterCreator<BGSProcedureSayExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf13d8;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureSayExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureSayExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf13b8;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf13d8;
    return creator;
}
}   // namespace f4m_1406b6880

// @f4 0x1406b68d0
namespace f4m_1406b68d0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSitSleepExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1428;
// vtable of AutoRegisterCreator<BGSProcedureSitSleepExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1448;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureSitSleepExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureSitSleepExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf1428;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf1448;
    return creator;
}
}   // namespace f4m_1406b68d0

// @f4 0x1406b6920
namespace f4m_1406b6920 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureStayAwayExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1488;
// vtable of AutoRegisterCreator<BGSProcedureStayAwayExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf14a8;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureStayAwayExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureStayAwayExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf1488;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf14a8;
    return creator;
}
}   // namespace f4m_1406b6920

// @f4 0x1406b6970
namespace f4m_1406b6970 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTravelExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf14e8;
// vtable of AutoRegisterCreator<BGSProcedureTravelExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1508;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTravelExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTravelExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf14e8;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf1508;
    return creator;
}
}   // namespace f4m_1406b6970

// @f4 0x1406b69c0
namespace f4m_1406b69c0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeProcedure, IProcedureTreeItem>, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const DAT_142cf0778;
// vtable of AutoRegisterCreator<BGSProcedureTreeProcedure, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const DAT_142cf0798;

class BSFixedString;

void* FUN_1406bf210();
void FUN_1406c00d0(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeProcedure, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// IProcedureTreeItem factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeProcedure(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0778;
    const void* self = creator;
    FUN_1406c00d0(static_cast<char*>(FUN_1406bf210()) + 8, key, &self);
    *creator = &DAT_142cf0798;
    return creator;
}
}   // namespace f4m_1406b69c0

// @f4 0x1406b6a10
namespace f4m_1406b6a10 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeRandom, IProcedureTreeItem>, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const DAT_142cf0928;
// vtable of AutoRegisterCreator<BGSProcedureTreeRandom, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const DAT_142cf0948;

class BSFixedString;

void* FUN_1406bf210();
void FUN_1406c00d0(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeRandom, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// IProcedureTreeItem factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeRandom(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0928;
    const void* self = creator;
    FUN_1406c00d0(static_cast<char*>(FUN_1406bf210()) + 8, key, &self);
    *creator = &DAT_142cf0948;
    return creator;
}
}   // namespace f4m_1406b6a10

// @f4 0x1406b6a60
namespace f4m_1406b6a60 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeRandomExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0ac8;
// vtable of AutoRegisterCreator<BGSProcedureTreeRandomExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0ae8;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeRandomExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeRandomExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0ac8;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf0ae8;
    return creator;
}
}   // namespace f4m_1406b6a60

// @f4 0x1406b6ab0
namespace f4m_1406b6ab0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeSequence, IProcedureTreeItem>, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const DAT_142cf07e8;
// vtable of AutoRegisterCreator<BGSProcedureTreeSequence, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const DAT_142cf0808;

class BSFixedString;

void* FUN_1406bf210();
void FUN_1406c00d0(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeSequence, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// IProcedureTreeItem factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeSequence(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf07e8;
    const void* self = creator;
    FUN_1406c00d0(static_cast<char*>(FUN_1406bf210()) + 8, key, &self);
    *creator = &DAT_142cf0808;
    return creator;
}
}   // namespace f4m_1406b6ab0

// @f4 0x1406b6b00
namespace f4m_1406b6b00 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeSequenceExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf09a8;
// vtable of AutoRegisterCreator<BGSProcedureTreeSequenceExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf09c8;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeSequenceExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeSequenceExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf09a8;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf09c8;
    return creator;
}
}   // namespace f4m_1406b6b00

// @f4 0x1406b6b50
namespace f4m_1406b6b50 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeSimultaneous, IProcedureTreeItem>, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const DAT_142cf08c0;
// vtable of AutoRegisterCreator<BGSProcedureTreeSimultaneous, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const DAT_142cf08e0;

class BSFixedString;

void* FUN_1406bf210();
void FUN_1406c00d0(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeSimultaneous, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// IProcedureTreeItem factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeSimultaneous(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf08c0;
    const void* self = creator;
    FUN_1406c00d0(static_cast<char*>(FUN_1406bf210()) + 8, key, &self);
    *creator = &DAT_142cf08e0;
    return creator;
}
}   // namespace f4m_1406b6b50

// @f4 0x1406b6ba0
namespace f4m_1406b6ba0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeSimultaneousExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0a68;
// vtable of AutoRegisterCreator<BGSProcedureTreeSimultaneousExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0a88;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeSimultaneousExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeSimultaneousExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0a68;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf0a88;
    return creator;
}
}   // namespace f4m_1406b6ba0

// @f4 0x1406b6bf0
namespace f4m_1406b6bf0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeStacked, IProcedureTreeItem>, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const DAT_142cf0850;
// vtable of AutoRegisterCreator<BGSProcedureTreeStacked, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const DAT_142cf0870;

class BSFixedString;

void* FUN_1406bf210();
void FUN_1406c00d0(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeStacked, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// IProcedureTreeItem factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeStacked(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0850;
    const void* self = creator;
    FUN_1406c00d0(static_cast<char*>(FUN_1406bf210()) + 8, key, &self);
    *creator = &DAT_142cf0870;
    return creator;
}
}   // namespace f4m_1406b6bf0

// @f4 0x1406b6c40
namespace f4m_1406b6c40 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeStackedExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0a08;
// vtable of AutoRegisterCreator<BGSProcedureTreeStackedExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0a28;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeStackedExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeStackedExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0a08;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf0a28;
    return creator;
}
}   // namespace f4m_1406b6c40

// @f4 0x1406b6c90
namespace f4m_1406b6c90 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseIdleMarkerExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1558;
// vtable of AutoRegisterCreator<BGSProcedureUseIdleMarkerExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1578;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureUseIdleMarkerExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureUseIdleMarkerExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf1558;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf1578;
    return creator;
}
}   // namespace f4m_1406b6c90

// @f4 0x1406b6ce0
namespace f4m_1406b6ce0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagicExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf15c8;
// vtable of AutoRegisterCreator<BGSProcedureUseMagicExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf15e8;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureUseMagicExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureUseMagicExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf15c8;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf15e8;
    return creator;
}
}   // namespace f4m_1406b6ce0

// @f4 0x1406b6d30
namespace f4m_1406b6d30 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseWeaponExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1628;
// vtable of AutoRegisterCreator<BGSProcedureUseWeaponExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1648;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureUseWeaponExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureUseWeaponExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf1628;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf1648;
    return creator;
}
}   // namespace f4m_1406b6d30

// @f4 0x1406b6d80
namespace f4m_1406b6d80 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWaitExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1688;
// vtable of AutoRegisterCreator<BGSProcedureWaitExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf16a8;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureWaitExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureWaitExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf1688;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf16a8;
    return creator;
}
}   // namespace f4m_1406b6d80

// @f4 0x1406b6dd0
namespace f4m_1406b6dd0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWanderExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf16f0;
// vtable of AutoRegisterCreator<BGSProcedureWanderExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1710;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureWanderExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureWanderExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf16f0;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    *creator = &DAT_142cf1710;
    return creator;
}
}   // namespace f4m_1406b6dd0

// @f4 0x1406b6e20
namespace f4m_1406b6e20 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation>, BGSAIWorldLocationFactory>
extern const void* const DAT_142cf0680;

class BSFixedString;

void* FUN_140005480();
void FUN_1406bffb0(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation>, BGSAIWorldLocationFactory>
// (constructor): registers the creator under its key with the BGSAIWorldLocationFactory.
const void** AutoRegisterFactory_BGSAIWorldLocationInteriorCell(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0680;
    const void* self = creator;
    FUN_1406bffb0(static_cast<char*>(FUN_140005480()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406b6e20

// @f4 0x1406b6e70
namespace f4m_1406b6e70 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>
extern const void* const DAT_142cf0618;

class BSFixedString;

void* FUN_140005480();
void FUN_1406bffb0(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>
// (constructor): registers the creator under its key with the BGSAIWorldLocationFactory.
const void** AutoRegisterFactory_BGSAIWorldLocationPointRadius(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0618;
    const void* self = creator;
    FUN_1406bffb0(static_cast<char*>(FUN_140005480()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406b6e70

// @f4 0x1406b6ec0
namespace f4m_1406b6ec0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation>, BGSAIWorldLocationFactory>
extern const void* const DAT_142cf06e8;

class BSFixedString;

void* FUN_140005480();
void FUN_1406bffb0(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation>, BGSAIWorldLocationFactory>
// (constructor): registers the creator under its key with the BGSAIWorldLocationFactory.
const void** AutoRegisterFactory_BGSAIWorldLocationPrimitive(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf06e8;
    const void* self = creator;
    FUN_1406bffb0(static_cast<char*>(FUN_140005480()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406b6ec0

// @f4 0x1406b6f10
namespace f4m_1406b6f10 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>
extern const void* const DAT_142cf05b0;

class BSFixedString;

void* FUN_140005480();
void FUN_1406bffb0(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>
// (constructor): registers the creator under its key with the BGSAIWorldLocationFactory.
const void** AutoRegisterFactory_BGSAIWorldLocationRefRadius(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf05b0;
    const void* self = creator;
    FUN_1406bffb0(static_cast<char*>(FUN_140005480()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406b6f10

// @f4 0x1406b6f60
namespace f4m_1406b6f60 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureAcquireExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0b30;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSProcedureAcquireExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// (constructor): registers the creator under its key with the BGSProcedureTreeExecStateFactory.
const void** AutoRegisterFactory_BGSProcedureAcquireExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0b30;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406b6f60

// @f4 0x1406b6fb0
namespace f4m_1406b6fb0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureActivateExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0b90;

class BSFixedString;

void* FUN_1406bf130();
void FUN_1406c0040(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSProcedureActivateExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// (constructor): registers the creator under its key with the BGSProcedureTreeExecStateFactory.
const void** AutoRegisterFactory_BGSProcedureActivateExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0b90;
    const void* self = creator;
    FUN_1406c0040(static_cast<char*>(FUN_1406bf130()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406b6fb0
