// src/f4staging/f4blk_140fd0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140fd1ee0
namespace f4m_140fd1ee0 {
// src: PC_PDB_2019 0x140fd1ee0
extern __declspec(thread) int DAT_146a8c9c0;
struct MemoryCategory{int old;MemoryCategory():old(DAT_146a8c9c0){DAT_146a8c9c0=0x37;}~MemoryCategory(){DAT_146a8c9c0=old;}};
union PackedReferenceCount{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;};
class hknpSphereShape{public:virtual void slot0();virtual void slot1();virtual void slot2();virtual void DeleteThis();PackedReferenceCount count;static hknpSphereShape*createSphereShape(const class hkVector4f&,float);};
inline void Adopt(hknpSphereShape*&dst,hknpSphereShape*value){hknpSphereShape*old=dst;if(old&&old!=value){if(old->count.words.size){long before,after;do{before=old->count.bits;PackedReferenceCount next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&old->count.bits,after,before)!=before);if((unsigned short)after==0)old->DeleteThis();}}dst=value;}
class hkVector4f{public:__m128 quad;};extern const hkVector4f DAT_143828470;extern const float DAT_145ad6ef8;extern float DAT_1437b2ea0,DAT_1437b2eb8,DAT_1437b2ed0;extern hknpSphereShape*DAT_145ad6f18,*DAT_145ad6f20,*DAT_145ad6f28;
class Projectile{public:static void PreCacheCollisionShapes();};
void Projectile::PreCacheCollisionShapes(){MemoryCategory category;Adopt(DAT_145ad6f18,hknpSphereShape::createSphereShape(DAT_143828470,DAT_145ad6ef8*DAT_1437b2ea0));Adopt(DAT_145ad6f20,hknpSphereShape::createSphereShape(DAT_143828470,DAT_145ad6ef8*DAT_1437b2eb8));Adopt(DAT_145ad6f28,hknpSphereShape::createSphereShape(DAT_143828470,DAT_145ad6ef8*DAT_1437b2ed0));}
}   // namespace f4m_140fd1ee0
