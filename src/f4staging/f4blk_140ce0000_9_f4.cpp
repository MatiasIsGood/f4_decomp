// src/f4staging/f4blk_140ce0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x140ce9d60
namespace f4m_140ce9d60 {
class BGSSaveLoadFile;
class BGSSaveLoadBuffer {public:char*pBuffer;};
class BGSSaveGameBuffer {
public:BGSSaveGameBuffer();virtual ~BGSSaveGameBuffer();
 BGSSaveLoadBuffer Buffer;unsigned iBufferSize,iBufferPosition;
 void SaveString(const char*,unsigned);void Save(BGSSaveLoadFile*);
 void SaveDataEndian(const void*,unsigned,unsigned,unsigned);
 void SaveData(const int*data,unsigned bytes,unsigned metadata){
  if(bytes==sizeof(int)){
   int value=*data;
   unsigned end=iBufferPosition+bytes;
   if(end>iBufferSize)ExpandBuffer(end);
   *reinterpret_cast<int*>(Buffer.pBuffer+iBufferPosition)=value;
   iBufferPosition=end;
  }else SaveDataEndian(data,bytes,sizeof(int),metadata);
 }protected:void ExpandBuffer(unsigned);
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {public:const T&operator[](unsigned i)const{return static_cast<const T*>(this->data)[i];}};
class BGSSaveLoadHistory {BSTArray<char*> Notes;public:void Save(BGSSaveLoadFile*);};
// src: PC_PDB_2019 0x140ce9d60
void BGSSaveLoadHistory::Save(BGSSaveLoadFile*apFile){
 BGSSaveGameBuffer saveBuffer;
 int icount=Notes.size;
 saveBuffer.SaveData(&icount,sizeof(icount),0);
 for(unsigned i=0;i<static_cast<unsigned>(icount);++i)saveBuffer.SaveString(Notes[i],0);
 saveBuffer.Save(apFile);
}


}   // namespace f4m_140ce9d60
