// src/f4staging/f4blk_141630000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1416395d0
namespace f4m_1416395d0 {
struct Allocator;extern Allocator DAT_14382a4d0;
class hkStringPtr{public:const char*data;void FUN_1414b0180(const hkStringPtr&);void FUN_1414b01c0();void FUN_1414b0210(const hkStringPtr&);hkStringPtr(const hkStringPtr&o){FUN_1414b0180(o);}~hkStringPtr(){FUN_1414b01c0();}hkStringPtr&operator=(const hkStringPtr&o){FUN_1414b0210(o);return *this;}};
class hkaSkeleton{public:struct Partition{hkStringPtr name;unsigned short startBone,numBones;};};struct hkContainerHeapAllocator{};
template<class T,class Alloc>class hkArray{public:T*data;int count,capacity;hkArray&operator=(const hkArray&);};
typedef hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator>PartitionArray;
void FUN_1414d7140(int*,Allocator*,PartitionArray*,int,int);
// src: PC_PDB_2019 0x1416395d0
template<>PartitionArray&PartitionArray::operator=(const PartitionArray&other){
 int n=other.count;int old=count;int common=n>old?old:n;int cap=capacity&0x3fffffff;
 if(cap<n){int twice=cap*2;int next=n<twice?twice:n;int status;FUN_1414d7140(&status,&DAT_14382a4d0,this,next,16);}
 int removed=old-n;hkaSkeleton::Partition*end=data+n;while(--removed>=0)end[removed].~Partition();
 const hkaSkeleton::Partition*copySource=other.data;hkaSkeleton::Partition*copyDest=data;for(int i=0;i<common;++i)copyDest[i]=copySource[i];
 const hkaSkeleton::Partition*source=other.data+common;hkaSkeleton::Partition*first=data+common;
 int added=n-common;for(int i=0;i<added;++i)new(first+i)hkaSkeleton::Partition(source[i]);count=n;return *this;
}
}   // namespace f4m_1416395d0

// @f4 0x141639930
namespace f4m_141639930 {
struct Allocator;extern Allocator DAT_14382a4d0;
class hkStringPtr{public:const char*data;void FUN_1414b0100();hkStringPtr(){FUN_1414b0100();}void FUN_1414b0180(const hkStringPtr&);void FUN_1414b01c0();void FUN_1414b0210(const hkStringPtr&);hkStringPtr(const hkStringPtr&o){FUN_1414b0180(o);}~hkStringPtr(){FUN_1414b01c0();}hkStringPtr&operator=(const hkStringPtr&o){FUN_1414b0210(o);return *this;}};
class hkaBone{public:hkStringPtr name;char lockTranslation;hkaBone(const hkaBone&o){*this=o;}hkaBone&operator=(const hkaBone&o){if(this!=&o){name=o.name;lockTranslation=o.lockTranslation;}return *this;}};struct hkContainerHeapAllocator{};
template<class T,class Alloc>class hkArray{public:T*data;int count,capacity;hkArray&operator=(const hkArray&);};
typedef hkArray<hkaBone,hkContainerHeapAllocator>BoneArray;
void FUN_1414d7140(int*,Allocator*,BoneArray*,int,int);
// src: PC_PDB_2019 0x141639930
template<>BoneArray&BoneArray::operator=(const BoneArray&other){
 int n=other.count;int old=count;int common=n>old?old:n;int cap=capacity&0x3fffffff;
 if(cap<n){int twice=cap*2;int next=n<twice?twice:n;int status;FUN_1414d7140(&status,&DAT_14382a4d0,this,next,16);}
 int removed=old-n;hkaBone*end=data+n;while(--removed>=0)end[removed].~hkaBone();
 const hkaBone*copySource=other.data;hkaBone*copyDest=data;for(int i=0;i<common;++i)copyDest[i]=copySource[i];
 hkaBone*first=data+common;const hkaBone*source=other.data+common;
 int added=n-common;for(int i=0;i<added;++i)new(first+i)hkaBone(source[i]);count=n;return *this;
}
}   // namespace f4m_141639930
