#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern char DAT_142dc3e70;
// src: PC_PDB_2019 0x14174d4c0
hkOstream& hkOstream::operator<<(hkMatrix3d const& m){
 for(int row=0;row<3;++row)printf(&DAT_142dc3e70,m(row,0),m(row,1),m(row,2));
 return *this;
}
