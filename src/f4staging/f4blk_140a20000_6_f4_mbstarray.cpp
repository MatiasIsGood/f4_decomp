// src/f4staging/f4blk_140a20000_6_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTEventSource.h"
#include <new>

// @f4 0x140a26db0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140a26db0 {
#define BSTARRAY_SPECIAL_MEMBERS

struct HUDModeEvent;
class TESHitEvent;
class DirectionalHitIndicatorResultEvent;

// src: PC_PDB_2019 (class key, ctor 0x140a28d00); size 0x30
template <class T>
class BSTValueEventSource
{
public:
    BSTValueEventSource();
    ~BSTValueEventSource();

    char acData[0x30];
};

// the queued hit sources (BSTArray<BSTTuple<unsigned __int64, ActorHandle> >); only what this function needs
struct QueuedHitSourceArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct HUDModeInitParams;

// src: PC_PDB_2019 (class key, ctor 0x140a4eef0); size 0x20
class HUDModes
{
public:
    HUDModes(const HUDModeInitParams& arParams);
    ~HUDModes();

    char acData[0x20];
};

const HUDModeInitParams& FUN_140a4f760();   // nsHUDModes::QDirectionalHitIndicatorsModesA

namespace BSTGlobalEvent {
// src: PC_PDB_2019 (class key); only what this function needs
class KillSDMEventSource
{
    char acData[0x8];
};

// src: PC_PDB_2019 (class key, ctor 0x140a28d70); only what this function needs
template <class T>
class EventSource
{
public:
    EventSource(KillSDMEventSource* apKillSource);

    char acUnknown00[0x10];
    BSTEventSource<T> kSource;   // 0x10
};
}

extern BSTGlobalEvent::EventSource<HUDModeEvent>* DAT_145a60e70;   // the HUD-mode global event source, made on first use
extern char DAT_145a60e90[];                                        // its storage
// the singleton that owns the global events' kill source (only what this function needs)
struct GlobalEventKillOwner
{
    char acUnknown00[0x10];
    BSTGlobalEvent::KillSDMEventSource kKillSource;   // 0x10
};
extern GlobalEventKillOwner* DAT_1458cec18;

void FUN_140a2ac40(BSTEventSource<HUDModeEvent>* apSource, BSTEventSink<HUDModeEvent>* apSink);   // BSTEventSource<HUDModeEvent>::RegisterSink
void FUN_140436010(BSTEventSink<TESHitEvent>* apSink);                                            // TESObjectREFR_Events hit-sink registration

// src: PC_PDB_2019 (class key and layout)
class HUDDirectionalHitIndicatorDataModel : public BSTEventSink<HUDModeEvent>, public BSTEventSink<TESHitEvent>
{
public:
    HUDDirectionalHitIndicatorDataModel();

    BSTValueEventSource<DirectionalHitIndicatorResultEvent> CurrentDirectionalHitIndicators;   // 0x10
    QueuedHitSourceArray QueuedHitSourcesA;                                                     // 0x40
    HUDModes ValidHUDModes;                                                                     // 0x58
};

// src: PC_PDB_2019 0x140a26db0
HUDDirectionalHitIndicatorDataModel::HUDDirectionalHitIndicatorDataModel()
    : ValidHUDModes(FUN_140a4f760())
{
    if (!DAT_145a60e70)
        DAT_145a60e70 = new (DAT_145a60e90) BSTGlobalEvent::EventSource<HUDModeEvent>(&DAT_1458cec18->kKillSource);
    FUN_140a2ac40(&DAT_145a60e70->kSource, this);
    FUN_140436010(this);
}
}   // namespace f4m_140a26db0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
