// BSResource_RHandleType.h: the shape of BSResource's resource handles, so that a class can hold one by value (header of
// 23 Dec 2026). BSResource::RHandleType<Entry, DB> is 8 bytes: the pointer to the database entry. Only that is declared here,
// with the templates its type arguments name, declared but not defined; the BSResource headers will bring the rest, and the
// methods (IsReady, operator->, the assignment 0x140427400) stay in the units that use them until then.
// src: the decorated names the tree binds for 0x140668e70 (BSFaceGenAnimationData::SetLipSynchAnimResource):
// BSResource::RHandleType<BSResource::Entry<LipSynchAnim*, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,
// BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >.
#pragma once
#include "f4_common.h"

namespace BSResource {
    template <class Traits> class EntryDB;
    template <class Traits, class DB> struct EntryDBTraits {
        struct CArgs;
    };
    template <class Data, class Args> class Entry;

    template <class EntryT, class DB> class RHandleType {
    public:
        EntryT* pEntry;   // 0x0
    };
}
