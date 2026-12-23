// src/f4staging/f4blk_140290000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140292230
namespace f4m_140292230 {
// Reference: saved FNV tesregionlist.cpp last-owner paired-cache teardown; target has eight pairs and an embedded list.
struct Cache {virtual ~Cache();};struct CachePair {Cache* first;Cache* second;};extern CachePair DAT_1458e2880[8];extern unsigned DAT_1458e2900;
struct List_FUN_140292ec0 {void* first;void* last;~List_FUN_140292ec0();};
// src: original RTTI TESRegionList.
struct TESRegionList {virtual ~TESRegionList();List_FUN_140292ec0 regions;bool ownsCache;void FUN_1402925f0();};
TESRegionList::~TESRegionList(){FUN_1402925f0();if(ownsCache && --DAT_1458e2900==0){Cache* second=0;Cache* first=0;for(unsigned i=0;i<8;++i){first=DAT_1458e2880[i].first;if(first){DAT_1458e2880[i].first=0;delete first;}second=DAT_1458e2880[i].second;if(second){DAT_1458e2880[i].second=0;delete second;}}}}
}   // namespace f4m_140292230
