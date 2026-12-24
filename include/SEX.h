// SEX.h: enum SEX, the sex of an actor
// src: PC_PDB_2019 name (the type of BSFaceGenAnimationData::eSex and of TESNPC's sex, 4 bytes). The enumerators are
// not in the PDB facts; they are the modding community's, as 31 units of the tree spell them (SEX_MALE 0, SEX_FEMALE 1,
// e.g. src/f4staging/f4blk_140680000_6_f4.cpp, whose copy also carries SEX_NONE and SEX_COUNT).
#pragma once

enum SEX {
    SEX_NONE = -1,
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2
};
