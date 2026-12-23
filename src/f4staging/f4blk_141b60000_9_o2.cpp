// src/f4staging/f4blk_141b60000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdint.h>
#include <windows.h>

// @f4 0x141b690a0
#pragma push_macro("Assert")
#pragma push_macro("Bytef")
#pragma push_macro("DEF_MEM_LEVEL")
#pragma push_macro("DEF_WBITS")
#pragma push_macro("DYN_TREES")
#pragma push_macro("ENOUGH")
#pragma push_macro("ENOUGH_DISTS")
#pragma push_macro("ENOUGH_LENS")
#pragma push_macro("ERR_MSG")
#pragma push_macro("ERR_RETURN")
#pragma push_macro("FAR")
#pragma push_macro("F_OPEN")
#pragma push_macro("GUNZIP")
#pragma push_macro("HAVE_MEMCPY")
#pragma push_macro("MAXSEG_64K")
#pragma push_macro("MAX_MATCH")
#pragma push_macro("MAX_MEM_LEVEL")
#pragma push_macro("MAX_WBITS")
#pragma push_macro("MIN_MATCH")
#pragma push_macro("MSDOS")
#pragma push_macro("NO_DUMMY_DECL")
#pragma push_macro("NO_MEMCPY")
#pragma push_macro("OFF")
#pragma push_macro("OS2")
#pragma push_macro("OS_CODE")
#pragma push_macro("PRESET_DICT")
#pragma push_macro("PUP")
#pragma push_macro("SEEK_CUR")
#pragma push_macro("SEEK_END")
#pragma push_macro("SEEK_SET")
#pragma push_macro("SMALL_MEDIUM")
#pragma push_macro("STATIC_TREES")
#pragma push_macro("STDC")
#pragma push_macro("STDC99")
#pragma push_macro("STORED_BLOCK")
#pragma push_macro("SYS16BIT")
#pragma push_macro("TRY_FREE")
#pragma push_macro("Trace")
#pragma push_macro("Tracec")
#pragma push_macro("Tracecv")
#pragma push_macro("Tracev")
#pragma push_macro("Tracevv")
#pragma push_macro("UNALIGNED_OK")
#pragma push_macro("WIN32")
#pragma push_macro("WINDOWS")
#pragma push_macro("ZALLOC")
#pragma push_macro("ZCONF_H")
#pragma push_macro("ZEXPORT")
#pragma push_macro("ZEXPORTVA")
#pragma push_macro("ZEXTERN")
#pragma push_macro("ZFREE")
#pragma push_macro("ZLIB_H")
#pragma push_macro("ZLIB_INTERNAL")
#pragma push_macro("ZLIB_VERNUM")
#pragma push_macro("ZLIB_VERSION")
#pragma push_macro("ZLIB_VER_MAJOR")
#pragma push_macro("ZLIB_VER_MINOR")
#pragma push_macro("ZLIB_VER_REVISION")
#pragma push_macro("ZLIB_VER_SUBREVISION")
#pragma push_macro("ZSWAP32")
#pragma push_macro("ZUTIL_H")
#pragma push_macro("Z_ARG")
#pragma push_macro("Z_ASCII")
#pragma push_macro("Z_BEST_COMPRESSION")
#pragma push_macro("Z_BEST_SPEED")
#pragma push_macro("Z_BINARY")
#pragma push_macro("Z_BLOCK")
#pragma push_macro("Z_BUF_ERROR")
#pragma push_macro("Z_DATA_ERROR")
#pragma push_macro("Z_DEFAULT_COMPRESSION")
#pragma push_macro("Z_DEFAULT_STRATEGY")
#pragma push_macro("Z_DEFLATED")
#pragma push_macro("Z_ERRNO")
#pragma push_macro("Z_FILTERED")
#pragma push_macro("Z_FINISH")
#pragma push_macro("Z_FIXED")
#pragma push_macro("Z_FULL_FLUSH")
#pragma push_macro("Z_HAVE_STDARG_H")
#pragma push_macro("Z_HAVE_UNISTD_H")
#pragma push_macro("Z_HUFFMAN_ONLY")
#pragma push_macro("Z_LARGE64")
#pragma push_macro("Z_LFS64")
#pragma push_macro("Z_MEM_ERROR")
#pragma push_macro("Z_NEED_DICT")
#pragma push_macro("Z_NO_COMPRESSION")
#pragma push_macro("Z_NO_FLUSH")
#pragma push_macro("Z_NULL")
#pragma push_macro("Z_OK")
#pragma push_macro("Z_PARTIAL_FLUSH")
#pragma push_macro("Z_RLE")
#pragma push_macro("Z_STREAM_END")
#pragma push_macro("Z_STREAM_ERROR")
#pragma push_macro("Z_SYNC_FLUSH")
#pragma push_macro("Z_TEXT")
#pragma push_macro("Z_TREES")
#pragma push_macro("Z_U4")
#pragma push_macro("Z_UNKNOWN")
#pragma push_macro("Z_VERSION_ERROR")
#pragma push_macro("Z_WANT64")
#pragma push_macro("_PTRDIFF_T_DEFINED")
#pragma push_macro("adler32_combine")
#pragma push_macro("const")
#pragma push_macro("crc32_combine")
#pragma push_macro("deflateInit")
#pragma push_macro("deflateInit2")
#pragma push_macro("fdopen")
#pragma push_macro("gzgetc")
#pragma push_macro("gzoffset")
#pragma push_macro("gzopen")
#pragma push_macro("gzseek")
#pragma push_macro("gztell")
#pragma push_macro("inflateBackInit")
#pragma push_macro("inflateInit")
#pragma push_macro("inflateInit2")
#pragma push_macro("local")
#pragma push_macro("z_adler32_combine")
#pragma push_macro("z_const")
#pragma push_macro("z_crc32_combine")
#pragma push_macro("z_gzgetc")
#pragma push_macro("z_gzoffset")
#pragma push_macro("z_gzopen")
#pragma push_macro("z_gzseek")
#pragma push_macro("z_gztell")
#pragma push_macro("z_off64_t")
#pragma push_macro("z_off_t")
#pragma push_macro("zlib_version")
#pragma push_macro("zmemcmp")
#pragma push_macro("zmemcpy")
#pragma push_macro("zmemzero")
namespace f4m_141b690a0 {
// inflate_fast  // src: zlib 1.2.7 inffast.c (version string "1.2.7" in the executable)
 

#ifndef ZUTIL_H
#define ZUTIL_H

#ifdef HAVE_HIDDEN
#  define ZLIB_INTERNAL __attribute__((visibility ("hidden")))
#else
#  define ZLIB_INTERNAL
#endif

#ifndef ZLIB_H
#define ZLIB_H

#ifndef ZCONF_H
#define ZCONF_H

#if defined(__MSDOS__) && !defined(MSDOS)
#  define MSDOS
#endif
#if (defined(OS_2) || defined(__OS2__)) && !defined(OS2)
#  define OS2
#endif
#if defined(_WINDOWS) && !defined(WINDOWS)
#  define WINDOWS
#endif
#if defined(_WIN32) || defined(_WIN32_WCE) || defined(__WIN32__)
#  ifndef WIN32
#    define WIN32
#  endif
#endif
#if (defined(MSDOS) || defined(OS2) || defined(WINDOWS)) && !defined(WIN32)
#  if !defined(__GNUC__) && !defined(__FLAT__) && !defined(__386__)
#    ifndef SYS16BIT
#      define SYS16BIT
#    endif
#  endif
#endif

#ifdef SYS16BIT
#  define MAXSEG_64K
#endif
#ifdef MSDOS
#  define UNALIGNED_OK
#endif

#ifdef __STDC_VERSION__
#  ifndef STDC
#    define STDC
#  endif
#  if __STDC_VERSION__ >= 199901L
#    ifndef STDC99
#      define STDC99
#    endif
#  endif
#endif
#if !defined(STDC) && (defined(__STDC__) || defined(__cplusplus))
#  define STDC
#endif
#if !defined(STDC) && (defined(__GNUC__) || defined(__BORLANDC__))
#  define STDC
#endif
#if !defined(STDC) && (defined(MSDOS) || defined(WINDOWS) || defined(WIN32))
#  define STDC
#endif
#if !defined(STDC) && (defined(OS2) || defined(__HOS_AIX__))
#  define STDC
#endif

#if defined(__OS400__) && !defined(STDC)     
#  define STDC
#endif

#ifndef STDC
#  ifndef const  
#    define const        
#  endif
#endif

#if defined(ZLIB_CONST) && !defined(z_const)
#  define z_const const
#else
#  define z_const
#endif

#if defined(__MWERKS__)||defined(applec)||defined(THINK_C)||defined(__SC__)
#  define NO_DUMMY_DECL
#endif

#ifndef MAX_MEM_LEVEL
#  ifdef MAXSEG_64K
#    define MAX_MEM_LEVEL 8
#  else
#    define MAX_MEM_LEVEL 9
#  endif
#endif

#ifndef MAX_WBITS
#  define MAX_WBITS   15  
#endif

#ifndef OF  
#  ifdef STDC

#  else

#  endif
#endif

#ifndef Z_ARG  
#  if defined(STDC) || defined(Z_HAVE_STDARG_H)
#    define Z_ARG(args)  args
#  else
#    define Z_ARG(args)  ()
#  endif
#endif

#ifdef SYS16BIT
#  if defined(M_I86SM) || defined(M_I86MM)
      
#    define SMALL_MEDIUM
#    ifdef _MSC_VER
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#  if (defined(__SMALL__) || defined(__MEDIUM__))
      
#    define SMALL_MEDIUM
#    ifdef __BORLANDC__
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#endif

#if defined(WINDOWS) || defined(WIN32)
    
#  ifdef ZLIB_DLL
#    if defined(WIN32) && (!defined(__BORLANDC__) || (__BORLANDC__ >= 0x500))
#      ifdef ZLIB_INTERNAL
#        define ZEXTERN extern __declspec(dllexport)
#      else
#        define ZEXTERN extern __declspec(dllimport)
#      endif
#    endif
#  endif   
    
#  ifdef ZLIB_WINAPI
#    ifdef FAR
#      undef FAR
#    endif

#    define ZEXPORT WINAPI
#    ifdef WIN32
#      define ZEXPORTVA WINAPIV
#    else
#      define ZEXPORTVA FAR CDECL
#    endif
#  endif
#endif

#if defined (__BEOS__)
#  ifdef ZLIB_DLL
#    ifdef ZLIB_INTERNAL
#      define ZEXPORT   __declspec(dllexport)
#      define ZEXPORTVA __declspec(dllexport)
#    else
#      define ZEXPORT   __declspec(dllimport)
#      define ZEXPORTVA __declspec(dllimport)
#    endif
#  endif
#endif

#ifndef ZEXTERN
#  define ZEXTERN extern
#endif
#ifndef ZEXPORT
#  define ZEXPORT
#endif
#ifndef ZEXPORTVA
#  define ZEXPORTVA
#endif

#ifndef FAR
#  define FAR
#endif

#if !defined(__MACTYPES__)
typedef unsigned char  Byte;   
#endif
typedef unsigned int   uInt;   
typedef unsigned long  uLong;  

#ifdef SMALL_MEDIUM
    
#  define Bytef Byte FAR
#else
   typedef Byte  FAR Bytef;
#endif
typedef char  FAR charf;
typedef int   FAR intf;
typedef uInt  FAR uIntf;
typedef uLong FAR uLongf;

#ifdef STDC
   typedef void const *voidpc;
   typedef void FAR   *voidpf;
   typedef void       *voidp;
#else
   typedef Byte const *voidpc;
   typedef Byte FAR   *voidpf;
   typedef Byte       *voidp;
#endif

#if !defined(Z_U4) && !defined(Z_SOLO) && defined(STDC)
#  if (UINT_MAX == 0xffffffffUL)
#    define Z_U4 unsigned
#  else
#    if (ULONG_MAX == 0xffffffffUL)
#      define Z_U4 unsigned long
#    else
#      if (USHRT_MAX == 0xffffffffUL)
#        define Z_U4 unsigned short
#      endif
#    endif
#  endif
#endif

#ifdef Z_U4
   typedef Z_U4 z_crc_t;
#else
   typedef unsigned long z_crc_t;
#endif

#ifdef HAVE_UNISTD_H     
#  define Z_HAVE_UNISTD_H
#endif

#ifdef HAVE_STDARG_H     
#  define Z_HAVE_STDARG_H
#endif

#ifdef STDC
#endif

#ifdef _WIN32
#endif

#if defined(LARGEFILE64_SOURCE) && -_LARGEFILE64_SOURCE - -1 == 1
#  undef _LARGEFILE64_SOURCE
#endif

#if defined(__WATCOMC__) && !defined(Z_HAVE_UNISTD_H)
#  define Z_HAVE_UNISTD_H
#endif
#  if defined(Z_HAVE_UNISTD_H) || defined(LARGEFILE64_SOURCE)
#    ifdef VMS
#    endif
#    ifndef z_off_t
#      define z_off_t off_t
#    endif
#  endif

#if defined(_LFS64_LARGEFILE) && _LFS64_LARGEFILE-0
#  define Z_LFS64
#endif

#if defined(_LARGEFILE64_SOURCE) && defined(Z_LFS64)
#  define Z_LARGE64
#endif

#if defined(_FILE_OFFSET_BITS) && _FILE_OFFSET_BITS-0 == 64 && defined(Z_LFS64)
#  define Z_WANT64
#endif

#if !defined(SEEK_SET) && !defined(Z_SOLO)
#  define SEEK_SET        0        
#  define SEEK_CUR        1        
#  define SEEK_END        2        
#endif

#ifndef z_off_t
#  define z_off_t long
#endif

#if !defined(_WIN32) && defined(Z_LARGE64)
#  define z_off64_t off64_t
#else
#  if defined(_WIN32) && !defined(__GNUC__) && !defined(Z_SOLO)
#    define z_off64_t __int64
#  else
#    define z_off64_t z_off_t
#  endif
#endif

#if defined(__MVS__)
#endif

#endif  

#ifdef __cplusplus
extern "C" {
#endif

#define ZLIB_VERSION "1.2.7"
#define ZLIB_VERNUM 0x1270
#define ZLIB_VER_MAJOR 1
#define ZLIB_VER_MINOR 2
#define ZLIB_VER_REVISION 7
#define ZLIB_VER_SUBREVISION 0

typedef voidpf (*alloc_func) (voidpf opaque, uInt items, uInt size);
typedef void   (*free_func)  (voidpf opaque, voidpf address);

struct internal_state;

typedef struct z_stream_s {
    z_const Bytef *next_in;      
    uInt     avail_in;   
    uLong    total_in;   

    Bytef    *next_out;  
    uInt     avail_out;  
    uLong    total_out;  

    z_const char *msg;   
    struct internal_state FAR *state;  

    alloc_func zalloc;   
    free_func  zfree;    
    voidpf     opaque;   

    int     data_type;   
    uLong   adler;       
    uLong   reserved;    
} z_stream;

typedef z_stream FAR *z_streamp;

typedef struct gz_header_s {
    int     text;        
    uLong   time;        
    int     xflags;      
    int     os;          
    Bytef   *extra;      
    uInt    extra_len;   
    uInt    extra_max;   
    Bytef   *name;       
    uInt    name_max;    
    Bytef   *comment;    
    uInt    comm_max;    
    int     hcrc;        
    int     done;        
} gz_header;

typedef gz_header FAR *gz_headerp;

#define Z_NO_FLUSH      0
#define Z_PARTIAL_FLUSH 1
#define Z_SYNC_FLUSH    2
#define Z_FULL_FLUSH    3
#define Z_FINISH        4
#define Z_BLOCK         5
#define Z_TREES         6

#define Z_OK            0
#define Z_STREAM_END    1
#define Z_NEED_DICT     2
#define Z_ERRNO        (-1)
#define Z_STREAM_ERROR (-2)
#define Z_DATA_ERROR   (-3)
#define Z_MEM_ERROR    (-4)
#define Z_BUF_ERROR    (-5)
#define Z_VERSION_ERROR (-6)

#define Z_NO_COMPRESSION         0
#define Z_BEST_SPEED             1
#define Z_BEST_COMPRESSION       9
#define Z_DEFAULT_COMPRESSION  (-1)

#define Z_FILTERED            1
#define Z_HUFFMAN_ONLY        2
#define Z_RLE                 3
#define Z_FIXED               4
#define Z_DEFAULT_STRATEGY    0

#define Z_BINARY   0
#define Z_TEXT     1
#define Z_ASCII    Z_TEXT    
#define Z_UNKNOWN  2

#define Z_DEFLATED   8

#define Z_NULL  0   

#define zlib_version zlibVersion()

ZEXTERN const char * ZEXPORT zlibVersion (void);

ZEXTERN int ZEXPORT deflate (z_streamp strm, int flush);

ZEXTERN int ZEXPORT deflateEnd (z_streamp strm);

ZEXTERN int ZEXPORT inflate (z_streamp strm, int flush);

ZEXTERN int ZEXPORT inflateEnd (z_streamp strm);

ZEXTERN int ZEXPORT deflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT deflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT deflateReset (z_streamp strm);

ZEXTERN int ZEXPORT deflateParams (z_streamp strm,
                                      int level,
                                      int strategy);

ZEXTERN int ZEXPORT deflateTune (z_streamp strm,
                                    int good_length,
                                    int max_lazy,
                                    int nice_length,
                                    int max_chain);

ZEXTERN uLong ZEXPORT deflateBound (z_streamp strm,
                                       uLong sourceLen);

ZEXTERN int ZEXPORT deflatePending (z_streamp strm,
                                       unsigned *pending,
                                       int *bits);

ZEXTERN int ZEXPORT deflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN int ZEXPORT deflateSetHeader (z_streamp strm,
                                         gz_headerp head);

ZEXTERN int ZEXPORT inflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT inflateSync (z_streamp strm);

ZEXTERN int ZEXPORT inflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT inflateReset (z_streamp strm);

ZEXTERN int ZEXPORT inflateReset2 (z_streamp strm,
                                      int windowBits);

ZEXTERN int ZEXPORT inflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN long ZEXPORT inflateMark (z_streamp strm);

ZEXTERN int ZEXPORT inflateGetHeader (z_streamp strm,
                                         gz_headerp head);

typedef unsigned (*in_func) (void FAR *, unsigned char FAR * FAR *);
typedef int (*out_func) (void FAR *, unsigned char FAR *, unsigned);

ZEXTERN int ZEXPORT inflateBack (z_streamp strm,
                                    in_func in, void FAR *in_desc,
                                    out_func out, void FAR *out_desc);

ZEXTERN int ZEXPORT inflateBackEnd (z_streamp strm);

ZEXTERN uLong ZEXPORT zlibCompileFlags (void);

ZEXTERN int ZEXPORT compress (Bytef *dest,   uLongf *destLen,
                                 const Bytef *source, uLong sourceLen);

ZEXTERN int ZEXPORT compress2 (Bytef *dest,   uLongf *destLen,
                                  const Bytef *source, uLong sourceLen,
                                  int level);

ZEXTERN uLong ZEXPORT compressBound (uLong sourceLen);

ZEXTERN int ZEXPORT uncompress (Bytef *dest,   uLongf *destLen,
                                   const Bytef *source, uLong sourceLen);

typedef struct gzFile_s *gzFile;     

ZEXTERN gzFile ZEXPORT gzdopen (int fd, const char *mode);

ZEXTERN int ZEXPORT gzbuffer (gzFile file, unsigned size);

ZEXTERN int ZEXPORT gzsetparams (gzFile file, int level, int strategy);

ZEXTERN int ZEXPORT gzread (gzFile file, voidp buf, unsigned len);

ZEXTERN int ZEXPORT gzwrite (gzFile file,
                                voidpc buf, unsigned len);

ZEXTERN int ZEXPORTVA gzprintf Z_ARG((gzFile file, const char *format, ...));

ZEXTERN int ZEXPORT gzputs (gzFile file, const char *s);

ZEXTERN char * ZEXPORT gzgets (gzFile file, char *buf, int len);

ZEXTERN int ZEXPORT gzputc (gzFile file, int c);

ZEXTERN int ZEXPORT gzgetc (gzFile file);

ZEXTERN int ZEXPORT gzungetc (int c, gzFile file);

ZEXTERN int ZEXPORT gzflush (gzFile file, int flush);

ZEXTERN int ZEXPORT    gzrewind (gzFile file);

ZEXTERN int ZEXPORT gzeof (gzFile file);

ZEXTERN int ZEXPORT gzdirect (gzFile file);

ZEXTERN int ZEXPORT    gzclose (gzFile file);

ZEXTERN int ZEXPORT gzclose_r (gzFile file);
ZEXTERN int ZEXPORT gzclose_w (gzFile file);

ZEXTERN const char * ZEXPORT gzerror (gzFile file, int *errnum);

ZEXTERN void ZEXPORT gzclearerr (gzFile file);

ZEXTERN uLong ZEXPORT adler32 (uLong adler, const Bytef *buf, uInt len);

ZEXTERN uLong ZEXPORT crc32   (uLong crc, const Bytef *buf, uInt len);

ZEXTERN int ZEXPORT deflateInit_ (z_streamp strm, int level,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateInit_ (z_streamp strm,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT deflateInit2_ (z_streamp strm, int  level, int  method,
                                      int windowBits, int memLevel,
                                      int strategy, const char *version,
                                      int stream_size);
ZEXTERN int ZEXPORT inflateInit2_ (z_streamp strm, int  windowBits,
                                      const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateBackInit_ (z_streamp strm, int windowBits,
                                         unsigned char FAR *window,
                                         const char *version,
                                         int stream_size);
#define deflateInit(strm, level) deflateInit_((strm), (level), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit(strm) inflateInit_((strm), ZLIB_VERSION, (int)sizeof(z_stream))
#define deflateInit2(strm, level, method, windowBits, memLevel, strategy) deflateInit2_((strm),(level),(method),(windowBits),(memLevel), (strategy), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit2(strm, windowBits) inflateInit2_((strm), (windowBits), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateBackInit(strm, windowBits, window) inflateBackInit_((strm), (windowBits), (window), ZLIB_VERSION, (int)sizeof(z_stream))

struct gzFile_s {
    unsigned have;
    unsigned char *next;
    z_off64_t pos;
};
ZEXTERN int ZEXPORT gzgetc_ (gzFile file);   
#ifdef Z_PREFIX_SET
#  undef z_gzgetc
#  define z_gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#else
#  define gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#endif

#ifdef Z_LARGE64
   ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
   ZEXTERN z_off64_t ZEXPORT gzseek64 (gzFile, z_off64_t, int);
   ZEXTERN z_off64_t ZEXPORT gztell64 (gzFile);
   ZEXTERN z_off64_t ZEXPORT gzoffset64 (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off64_t);
   ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off64_t);
#endif

#if !defined(ZLIB_INTERNAL) && defined(Z_WANT64)
#  ifdef Z_PREFIX_SET
#    define z_gzopen z_gzopen64
#    define z_gzseek z_gzseek64
#    define z_gztell z_gztell64
#    define z_gzoffset z_gzoffset64
#    define z_adler32_combine z_adler32_combine64
#    define z_crc32_combine z_crc32_combine64
#  else
#    define gzopen gzopen64
#    define gzseek gzseek64
#    define gztell gztell64
#    define gzoffset gzoffset64
#    define adler32_combine adler32_combine64
#    define crc32_combine crc32_combine64
#  endif
#  ifndef Z_LARGE64
     ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
     ZEXTERN z_off_t ZEXPORT gzseek64 (gzFile, z_off_t, int);
     ZEXTERN z_off_t ZEXPORT gztell64 (gzFile);
     ZEXTERN z_off_t ZEXPORT gzoffset64 (gzFile);
     ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
     ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#  endif
#else
   ZEXTERN gzFile ZEXPORT gzopen (const char *, const char *);
   ZEXTERN z_off_t ZEXPORT gzseek (gzFile, z_off_t, int);
   ZEXTERN z_off_t ZEXPORT gztell (gzFile);
   ZEXTERN z_off_t ZEXPORT gzoffset (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine (uLong, uLong, z_off_t);
   ZEXTERN uLong ZEXPORT crc32_combine (uLong, uLong, z_off_t);
#endif

#if !defined(ZUTIL_H) && !defined(NO_DUMMY_DECL)
    struct internal_state {int dummy;};
#endif

ZEXTERN const char   * ZEXPORT zError           (int);
ZEXTERN int            ZEXPORT inflateSyncPoint (z_streamp);
ZEXTERN const z_crc_t FAR * ZEXPORT get_crc_table    (void);
ZEXTERN int            ZEXPORT inflateUndermine (z_streamp, int);
ZEXTERN int            ZEXPORT inflateResetKeep (z_streamp);
ZEXTERN int            ZEXPORT deflateResetKeep (z_streamp);
#if defined(_WIN32) && !defined(Z_SOLO)
ZEXTERN gzFile         ZEXPORT gzopen_w (const wchar_t *path,
                                            const char *mode);
#endif

#ifdef __cplusplus
}
#endif

#endif  

#if defined(STDC) && !defined(Z_SOLO)
#  if !(defined(_WIN32_WCE) && defined(_MSC_VER))
#  endif
#endif

#ifndef local
#  define local static
#endif

typedef unsigned char  uch;
typedef uch FAR uchf;
typedef unsigned short ush;
typedef ush FAR ushf;
typedef unsigned long  ulg;

extern const char * const z_errmsg[10];  

#define ERR_MSG(err) z_errmsg[Z_NEED_DICT-(err)]

#define ERR_RETURN(strm,err) return (strm->msg = (char*)ERR_MSG(err), (err))

#ifndef DEF_WBITS
#  define DEF_WBITS MAX_WBITS
#endif

#if MAX_MEM_LEVEL >= 8
#  define DEF_MEM_LEVEL 8
#else
#  define DEF_MEM_LEVEL  MAX_MEM_LEVEL
#endif

#define STORED_BLOCK 0
#define STATIC_TREES 1
#define DYN_TREES    2

#define MIN_MATCH  3
#define MAX_MATCH  258

#define PRESET_DICT 0x20  

#if defined(MSDOS) || (defined(WINDOWS) && !defined(WIN32))
#  define OS_CODE  0x00
#    if defined(__TURBOC__) || defined(__BORLANDC__)
#      if (__STDC__ == 1) && (defined(__LARGE__) || defined(__COMPACT__))
          
         void _Cdecl farfree( void *block );
         void *_Cdecl farmalloc( unsigned long nbytes );
#      else
#      endif
#    else  
#    endif
#endif

#ifdef AMIGA
#  define OS_CODE  0x01
#endif

#if defined(VAXC) || defined(VMS)
#  define OS_CODE  0x02
#  define F_OPEN(name, mode) fopen((name), (mode), "mbc=60", "ctx=stm", "rfm=fix", "mrs=512")
#endif

#if defined(ATARI) || defined(atarist)
#  define OS_CODE  0x05
#endif

#ifdef OS2
#  define OS_CODE  0x06
#  if defined(M_I86) && !defined(Z_SOLO)
#  endif
#endif

#if defined(MACOS) || defined(TARGET_OS_MAC)
#  define OS_CODE  0x07
#    if defined(__MWERKS__) && __dest_os != __be_os && __dest_os != __win32_os
#    else
#      ifndef fdopen
#        define fdopen(fd,mode) NULL  
#      endif
#    endif
#endif

#ifdef TOPS20
#  define OS_CODE  0x0a
#endif

#ifdef WIN32
#  ifndef __CYGWIN__   
#    define OS_CODE  0x0b
#  endif
#endif

#ifdef __50SERIES  
#  define OS_CODE  0x0f
#endif

#if defined(_BEOS_) || defined(RISCOS)
#  define fdopen(fd,mode) NULL  
#endif

#if (defined(_MSC_VER) && (_MSC_VER > 600)) && !defined __INTERIX
#  if defined(_WIN32_WCE)
#    define fdopen(fd,mode) NULL  
#    ifndef _PTRDIFF_T_DEFINED
       typedef int ptrdiff_t;
#      define _PTRDIFF_T_DEFINED
#    endif
#  else
#    define fdopen(fd,type)  _fdopen(fd,type)
#  endif
#endif

#if defined(__BORLANDC__) && !defined(MSDOS)
#endif

#if !defined(_WIN32) && (!defined(_LARGEFILE64_SOURCE) || _LFS64_LARGEFILE-0 == 0)
    ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
    ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#endif

#ifndef OS_CODE
#  define OS_CODE  0x03   
#endif

#ifndef F_OPEN
#  define F_OPEN(name, mode) fopen((name), (mode))
#endif

#if defined(pyr) || defined(Z_SOLO)
#  define NO_MEMCPY
#endif
#if defined(SMALL_MEDIUM) && !defined(_MSC_VER) && !defined(__SC__)
  
#  define NO_MEMCPY
#endif
#if defined(STDC) && !defined(HAVE_MEMCPY) && !defined(NO_MEMCPY)
#  define HAVE_MEMCPY
#endif
#ifdef HAVE_MEMCPY
#  ifdef SMALL_MEDIUM  
#    define zmemcpy _fmemcpy
#    define zmemcmp _fmemcmp
#    define zmemzero(dest, len) _fmemset(dest, 0, len)
#  else
#    define zmemcpy memcpy
#    define zmemcmp memcmp
#    define zmemzero(dest, len) memset(dest, 0, len)
#  endif
#else
   void ZLIB_INTERNAL zmemcpy (Bytef* dest, const Bytef* source, uInt len);
   int ZLIB_INTERNAL zmemcmp (const Bytef* s1, const Bytef* s2, uInt len);
   void ZLIB_INTERNAL zmemzero (Bytef* dest, uInt len);
#endif

#  define Assert(cond,msg)
#  define Trace(x)
#  define Tracev(x)
#  define Tracevv(x)
#  define Tracec(c,x)
#  define Tracecv(c,x)

   voidpf ZLIB_INTERNAL zcalloc (voidpf opaque, unsigned items,
                                    unsigned size);
   void ZLIB_INTERNAL zcfree  (voidpf opaque, voidpf ptr);

#define ZALLOC(strm, items, size) (*((strm)->zalloc))((strm)->opaque, (items), (size))
#define ZFREE(strm, addr)  (*((strm)->zfree))((strm)->opaque, (voidpf)(addr))
#define TRY_FREE(s, p) {if (p) ZFREE(s, p);}

#define ZSWAP32(q) ((((q) >> 24) & 0xff) + (((q) >> 8) & 0xff00) + (((q) & 0xff00) << 8) + (((q) & 0xff) << 24))

#endif  

typedef struct {
    unsigned char op;            
    unsigned char bits;          
    unsigned short val;          
} code;

#define ENOUGH_LENS 852
#define ENOUGH_DISTS 592
#define ENOUGH (ENOUGH_LENS+ENOUGH_DISTS)

typedef enum {
    CODES,
    LENS,
    DISTS
} codetype;

int ZLIB_INTERNAL inflate_table (codetype type, unsigned short FAR *lens,
                             unsigned codes, code FAR * FAR *table,
                             unsigned FAR *bits, unsigned short FAR *work);

#  define GUNZIP

typedef enum {
    HEAD,        
    FLAGS,       
    TIME,        
    OS,          
    EXLEN,       
    EXTRA,       
    NAME,        
    COMMENT,     
    HCRC,        
    DICTID,      
    DICT,        
        TYPE,        
        TYPEDO,      
        STORED,      
        COPY_,       
        COPY,        
        TABLE,       
        LENLENS,     
        CODELENS,    
            LEN_,        
            LEN,         
            LENEXT,      
            DIST,        
            DISTEXT,     
            MATCH,       
            LIT,         
    CHECK,       
    LENGTH,      
    DONE,        
    BAD,         
    MEM,         
    SYNC         
} inflate_mode;

struct inflate_state {
    inflate_mode mode;           
    int last;                    
    int wrap;                    
    int havedict;                
    int flags;                   
    unsigned dmax;               
    unsigned long check;         
    unsigned long total;         
    gz_headerp head;             
         
    unsigned wbits;              
    unsigned wsize;              
    unsigned whave;              
    unsigned wnext;              
    unsigned char FAR *window;   
         
    unsigned long hold;          
    unsigned bits;               
         
    unsigned length;             
    unsigned offset;             
         
    unsigned extra;              
         
    code const FAR *lencode;     
    code const FAR *distcode;    
    unsigned lenbits;            
    unsigned distbits;           
         
    unsigned ncode;              
    unsigned nlen;               
    unsigned ndist;              
    unsigned have;               
    code FAR *next;              
    unsigned short lens[320];    
    unsigned short work[288];    
    code codes[ENOUGH];          
    int sane;                    
    int back;                    
    unsigned was;                
};

void ZLIB_INTERNAL inflate_fast (z_streamp strm, unsigned start);

#ifndef ASMINF

#ifdef POSTINC
#  define OFF 0
#  define PUP(a) *(a)++
#else
#  define OFF 1
#  define PUP(a) *++(a)
#endif

void ZLIB_INTERNAL inflate_fast(z_streamp strm, unsigned start)

{
    struct inflate_state FAR *state;
    unsigned char FAR *in;       
    unsigned char FAR *last;     
    unsigned char FAR *out;      
    unsigned char FAR *beg;      
    unsigned char FAR *end;      
    unsigned wsize;              
    unsigned whave;              
    unsigned wnext;              
    unsigned char FAR *window;   
    unsigned long hold;          
    unsigned bits;               
    code const FAR *lcode;       
    code const FAR *dcode;       
    unsigned lmask;              
    unsigned dmask;              
    code here;                   
    unsigned op;                 
                                 
    unsigned len;                
    unsigned dist;               
    unsigned char FAR *from;     

    state = (struct inflate_state FAR *)strm->state;
    in = strm->next_in - OFF;
    last = in + (strm->avail_in - 5);
    out = strm->next_out - OFF;
    beg = out - (start - strm->avail_out);
    end = out + (strm->avail_out - 257);
    wsize = state->wsize;
    whave = state->whave;
    wnext = state->wnext;
    window = state->window;
    hold = state->hold;
    bits = state->bits;
    lcode = state->lencode;
    dcode = state->distcode;
    lmask = (1U << state->lenbits) - 1;
    dmask = (1U << state->distbits) - 1;

    do {
        if (bits < 15) {
            hold += (unsigned long)(PUP(in)) << bits;
            bits += 8;
            hold += (unsigned long)(PUP(in)) << bits;
            bits += 8;
        }
        here = lcode[hold & lmask];
      dolen:
        op = (unsigned)(here.bits);
        hold >>= op;
        bits -= op;
        op = (unsigned)(here.op);
        if (op == 0) {                           
            Tracevv((stderr, here.val >= 0x20 && here.val < 0x7f ?
                    "inflate:         literal '%c'\n" :
                    "inflate:         literal 0x%02x\n", here.val));
            PUP(out) = (unsigned char)(here.val);
        }
        else if (op & 16) {                      
            len = (unsigned)(here.val);
            op &= 15;                            
            if (op) {
                if (bits < op) {
                    hold += (unsigned long)(PUP(in)) << bits;
                    bits += 8;
                }
                len += (unsigned)hold & ((1U << op) - 1);
                hold >>= op;
                bits -= op;
            }
            Tracevv((stderr, "inflate:         length %u\n", len));
            if (bits < 15) {
                hold += (unsigned long)(PUP(in)) << bits;
                bits += 8;
                hold += (unsigned long)(PUP(in)) << bits;
                bits += 8;
            }
            here = dcode[hold & dmask];
          dodist:
            op = (unsigned)(here.bits);
            hold >>= op;
            bits -= op;
            op = (unsigned)(here.op);
            if (op & 16) {                       
                dist = (unsigned)(here.val);
                op &= 15;                        
                if (bits < op) {
                    hold += (unsigned long)(PUP(in)) << bits;
                    bits += 8;
                    if (bits < op) {
                        hold += (unsigned long)(PUP(in)) << bits;
                        bits += 8;
                    }
                }
                dist += (unsigned)hold & ((1U << op) - 1);
                hold >>= op;
                bits -= op;
                Tracevv((stderr, "inflate:         distance %u\n", dist));
                op = (unsigned)(out - beg);      
                if (dist > op) {                 
                    op = dist - op;              
                    if (op > whave) {
                        if (state->sane) {
                            strm->msg =
                                (char *)"invalid distance too far back";
                            state->mode = BAD;
                            break;
                        }
#ifdef INFLATE_ALLOW_INVALID_DISTANCE_TOOFAR_ARRR
                        if (len <= op - whave) {
                            do {
                                PUP(out) = 0;
                            } while (--len);
                            continue;
                        }
                        len -= op - whave;
                        do {
                            PUP(out) = 0;
                        } while (--op > whave);
                        if (op == 0) {
                            from = out - dist;
                            do {
                                PUP(out) = PUP(from);
                            } while (--len);
                            continue;
                        }
#endif
                    }
                    from = window - OFF;
                    if (wnext == 0) {            
                        from += wsize - op;
                        if (op < len) {          
                            len -= op;
                            do {
                                PUP(out) = PUP(from);
                            } while (--op);
                            from = out - dist;   
                        }
                    }
                    else if (wnext < op) {       
                        from += wsize + wnext - op;
                        op -= wnext;
                        if (op < len) {          
                            len -= op;
                            do {
                                PUP(out) = PUP(from);
                            } while (--op);
                            from = window - OFF;
                            if (wnext < len) {   
                                op = wnext;
                                len -= op;
                                do {
                                    PUP(out) = PUP(from);
                                } while (--op);
                                from = out - dist;       
                            }
                        }
                    }
                    else {                       
                        from += wnext - op;
                        if (op < len) {          
                            len -= op;
                            do {
                                PUP(out) = PUP(from);
                            } while (--op);
                            from = out - dist;   
                        }
                    }
                    while (len > 2) {
                        PUP(out) = PUP(from);
                        PUP(out) = PUP(from);
                        PUP(out) = PUP(from);
                        len -= 3;
                    }
                    if (len) {
                        PUP(out) = PUP(from);
                        if (len > 1)
                            PUP(out) = PUP(from);
                    }
                }
                else {
                    from = out - dist;           
                    do {                         
                        PUP(out) = PUP(from);
                        PUP(out) = PUP(from);
                        PUP(out) = PUP(from);
                        len -= 3;
                    } while (len > 2);
                    if (len) {
                        PUP(out) = PUP(from);
                        if (len > 1)
                            PUP(out) = PUP(from);
                    }
                }
            }
            else if ((op & 64) == 0) {           
                here = dcode[here.val + (hold & ((1U << op) - 1))];
                goto dodist;
            }
            else {
                strm->msg = (char *)"invalid distance code";
                state->mode = BAD;
                break;
            }
        }
        else if ((op & 64) == 0) {               
            here = lcode[here.val + (hold & ((1U << op) - 1))];
            goto dolen;
        }
        else if (op & 32) {                      
            Tracevv((stderr, "inflate:         end of block\n"));
            state->mode = TYPE;
            break;
        }
        else {
            strm->msg = (char *)"invalid literal/length code";
            state->mode = BAD;
            break;
        }
    } while (in < last && out < end);

    len = bits >> 3;
    in -= len;
    bits -= len << 3;
    hold &= (1U << bits) - 1;

    strm->next_in = in + OFF;
    strm->next_out = out + OFF;
    strm->avail_in = (unsigned)(in < last ? 5 + (last - in) : 5 - (in - last));
    strm->avail_out = (unsigned)(out < end ?
                                 257 + (end - out) : 257 - (out - end));
    state->hold = hold;
    state->bits = bits;
    return;
}

#endif  
}   // namespace f4m_141b690a0
#pragma pop_macro("Assert")
#pragma pop_macro("Bytef")
#pragma pop_macro("DEF_MEM_LEVEL")
#pragma pop_macro("DEF_WBITS")
#pragma pop_macro("DYN_TREES")
#pragma pop_macro("ENOUGH")
#pragma pop_macro("ENOUGH_DISTS")
#pragma pop_macro("ENOUGH_LENS")
#pragma pop_macro("ERR_MSG")
#pragma pop_macro("ERR_RETURN")
#pragma pop_macro("FAR")
#pragma pop_macro("F_OPEN")
#pragma pop_macro("GUNZIP")
#pragma pop_macro("HAVE_MEMCPY")
#pragma pop_macro("MAXSEG_64K")
#pragma pop_macro("MAX_MATCH")
#pragma pop_macro("MAX_MEM_LEVEL")
#pragma pop_macro("MAX_WBITS")
#pragma pop_macro("MIN_MATCH")
#pragma pop_macro("MSDOS")
#pragma pop_macro("NO_DUMMY_DECL")
#pragma pop_macro("NO_MEMCPY")
#pragma pop_macro("OFF")
#pragma pop_macro("OS2")
#pragma pop_macro("OS_CODE")
#pragma pop_macro("PRESET_DICT")
#pragma pop_macro("PUP")
#pragma pop_macro("SEEK_CUR")
#pragma pop_macro("SEEK_END")
#pragma pop_macro("SEEK_SET")
#pragma pop_macro("SMALL_MEDIUM")
#pragma pop_macro("STATIC_TREES")
#pragma pop_macro("STDC")
#pragma pop_macro("STDC99")
#pragma pop_macro("STORED_BLOCK")
#pragma pop_macro("SYS16BIT")
#pragma pop_macro("TRY_FREE")
#pragma pop_macro("Trace")
#pragma pop_macro("Tracec")
#pragma pop_macro("Tracecv")
#pragma pop_macro("Tracev")
#pragma pop_macro("Tracevv")
#pragma pop_macro("UNALIGNED_OK")
#pragma pop_macro("WIN32")
#pragma pop_macro("WINDOWS")
#pragma pop_macro("ZALLOC")
#pragma pop_macro("ZCONF_H")
#pragma pop_macro("ZEXPORT")
#pragma pop_macro("ZEXPORTVA")
#pragma pop_macro("ZEXTERN")
#pragma pop_macro("ZFREE")
#pragma pop_macro("ZLIB_H")
#pragma pop_macro("ZLIB_INTERNAL")
#pragma pop_macro("ZLIB_VERNUM")
#pragma pop_macro("ZLIB_VERSION")
#pragma pop_macro("ZLIB_VER_MAJOR")
#pragma pop_macro("ZLIB_VER_MINOR")
#pragma pop_macro("ZLIB_VER_REVISION")
#pragma pop_macro("ZLIB_VER_SUBREVISION")
#pragma pop_macro("ZSWAP32")
#pragma pop_macro("ZUTIL_H")
#pragma pop_macro("Z_ARG")
#pragma pop_macro("Z_ASCII")
#pragma pop_macro("Z_BEST_COMPRESSION")
#pragma pop_macro("Z_BEST_SPEED")
#pragma pop_macro("Z_BINARY")
#pragma pop_macro("Z_BLOCK")
#pragma pop_macro("Z_BUF_ERROR")
#pragma pop_macro("Z_DATA_ERROR")
#pragma pop_macro("Z_DEFAULT_COMPRESSION")
#pragma pop_macro("Z_DEFAULT_STRATEGY")
#pragma pop_macro("Z_DEFLATED")
#pragma pop_macro("Z_ERRNO")
#pragma pop_macro("Z_FILTERED")
#pragma pop_macro("Z_FINISH")
#pragma pop_macro("Z_FIXED")
#pragma pop_macro("Z_FULL_FLUSH")
#pragma pop_macro("Z_HAVE_STDARG_H")
#pragma pop_macro("Z_HAVE_UNISTD_H")
#pragma pop_macro("Z_HUFFMAN_ONLY")
#pragma pop_macro("Z_LARGE64")
#pragma pop_macro("Z_LFS64")
#pragma pop_macro("Z_MEM_ERROR")
#pragma pop_macro("Z_NEED_DICT")
#pragma pop_macro("Z_NO_COMPRESSION")
#pragma pop_macro("Z_NO_FLUSH")
#pragma pop_macro("Z_NULL")
#pragma pop_macro("Z_OK")
#pragma pop_macro("Z_PARTIAL_FLUSH")
#pragma pop_macro("Z_RLE")
#pragma pop_macro("Z_STREAM_END")
#pragma pop_macro("Z_STREAM_ERROR")
#pragma pop_macro("Z_SYNC_FLUSH")
#pragma pop_macro("Z_TEXT")
#pragma pop_macro("Z_TREES")
#pragma pop_macro("Z_U4")
#pragma pop_macro("Z_UNKNOWN")
#pragma pop_macro("Z_VERSION_ERROR")
#pragma pop_macro("Z_WANT64")
#pragma pop_macro("_PTRDIFF_T_DEFINED")
#pragma pop_macro("adler32_combine")
#pragma pop_macro("const")
#pragma pop_macro("crc32_combine")
#pragma pop_macro("deflateInit")
#pragma pop_macro("deflateInit2")
#pragma pop_macro("fdopen")
#pragma pop_macro("gzgetc")
#pragma pop_macro("gzoffset")
#pragma pop_macro("gzopen")
#pragma pop_macro("gzseek")
#pragma pop_macro("gztell")
#pragma pop_macro("inflateBackInit")
#pragma pop_macro("inflateInit")
#pragma pop_macro("inflateInit2")
#pragma pop_macro("local")
#pragma pop_macro("z_adler32_combine")
#pragma pop_macro("z_const")
#pragma pop_macro("z_crc32_combine")
#pragma pop_macro("z_gzgetc")
#pragma pop_macro("z_gzoffset")
#pragma pop_macro("z_gzopen")
#pragma pop_macro("z_gzseek")
#pragma pop_macro("z_gztell")
#pragma pop_macro("z_off64_t")
#pragma pop_macro("z_off_t")
#pragma pop_macro("zlib_version")
#pragma pop_macro("zmemcmp")
#pragma pop_macro("zmemcpy")
#pragma pop_macro("zmemzero")

// @f4 0x141b69580
namespace f4m_141b69580 {
class BSHash
{
public:
	// src: reasoned names (0 = file name and extension, 1 = directory, 2 = string as is)
	enum HASHPROCESS
	{
		HASH_FILE = 0,
		HASH_DIRECTORY = 1,
		HASH_NONE = 2
	};

	BSHash(const char* apString, HASHPROCESS aeProcess);

	// src: PC_PDB_2019 0x141b696a0
	static void Create(const char* apString, const char* apExtension, BSHash& arHash);

	uint32_t unk00;
	uint32_t unk04;
	uint32_t unk08;
};

// src: PC_PDB_2019 0x141b69580
BSHash::BSHash(const char* apString, HASHPROCESS aeProcess)
{
	const char* pExtension = 0;
	char drive[16];
	char dir[260];
	char path[260];
	char ext[16];
	if (aeProcess != HASH_NONE)
	{
		drive[0] = 0;
		dir[0] = 0;
		path[0] = 0;
		ext[0] = 0;
		_splitpath_s(apString, drive, 16, dir, 260, path, 260, ext, 16);
		if (aeProcess == HASH_FILE)
		{
			pExtension = ext;
		}
		else
		{
			strcpy_s(path, 260, drive);
			strcat_s(path, 260, dir);
			if (path[0] == 0)
			{
				path[0] = '.';
				path[1] = 0;
			}
			size_t len = strlen(path);
			if (path[len - 1] == '\\')
			{
				path[len - 1] = 0;
			}
		}
		apString = path;
	}
	Create(apString, pExtension, *this);
}
}   // namespace f4m_141b69580

// @f4 0x141b696a0
namespace f4m_141b696a0 {
struct FileNameHash { unsigned char unk00,unk01,unk02,unk03; unsigned int unk04; };
extern "C" __declspec(dllimport) int __cdecl tolower(int);
extern char DAT_143847048[6][10];
void __cdecl FUN_141b696a0(const unsigned char* name, const unsigned char* extension, FileNameHash* out)
{
    const unsigned char* p;
    unsigned int hash4;
    int c3;
    out->unk03 = (unsigned char)tolower(name[0]);
    out->unk04 = 0;
    hash4 = 0;
    if (!out->unk03)
    {
        out->unk02 = 0;
        out->unk01 = 0;
        out->unk00 = 0;
        return;
    }
    p = name + 1;
    if (p[0] && p[1])
    {
        unsigned int count4 = 3;
        const unsigned char* aEnd2 = p + 2;
        while (*aEnd2)
        {
            c3 = tolower(*p);
            hash4 = c3 + (hash4 << 6) + (hash4 << 16) - hash4;
            ++count4;
            ++p;
            ++aEnd2;
        }
        out->unk02 = (unsigned char)count4;
        out->unk04 = hash4;
        out->unk01 = (unsigned char)tolower(p[0]);
        out->unk00 = (unsigned char)tolower(p[1]);
    }
    else
    {
        if (p[0])
        {
            out->unk00 = (unsigned char)tolower(p[0]);
            out->unk02 = 2;
        }
        else
        {
            out->unk02 = 1;
            out->unk00 = out->unk03;
        }
        out->unk01 = 0;
    }
    if (extension)
    {
        char ext[16];
        char* dest6 = ext;
        p = extension;
        hash4 = 0;
        while (*p)
        {
            c3 = tolower(*p);
            *dest6 = (char)c3;
            ++dest6;
            hash4 = c3 + (hash4 << 6) + (hash4 << 16) - hash4;
            ++p;
        }
        *dest6 = 0;
        out->unk04 += hash4;
        unsigned int code7 = *(unsigned int*)ext;
        for (unsigned int i4 = 0; i4 < 6; ++i4)
        {
            unsigned int test3 = *(unsigned int*)DAT_143847048[i4];
            if (test3 == code7)
            {
                out->unk03 = out->unk03 + (unsigned char)((i4 << 5) & 0x80);
                out->unk00 = out->unk00 + (unsigned char)((i4 << 6) & 0x80);
                out->unk01 = out->unk01 + (unsigned char)((i4 << 7) & 0x80);
                break;
            }
        }
    }
}
}   // namespace f4m_141b696a0

// @f4 0x141b69800
namespace f4m_141b69800 {
class BSHash {
public:
    unsigned char cLast;
    unsigned char cLast2;
    unsigned char cLength;
    unsigned char cFirst;
    unsigned int iCRC;

    static void Create(char const* apString, char const* apExt, BSHash& arHash);
    static void MakeDirAndFile(char const* apString, BSHash& arDirHash, BSHash& arFileHash);
};

// src: PC_PDB_2019 0x141b69800
void BSHash::MakeDirAndFile(char const* apString, BSHash& arDirHash, BSHash& arFileHash)
{
    char pdrive[0x10];
    char pdir[0x104];
    char pfile[0x104];
    char pext[0x10];

    pdrive[0] = 0;
    pdir[0] = 0;
    pfile[0] = 0;
    pext[0] = 0;

    _splitpath_s(apString, pdrive, 0x10, pdir, 0x104, pfile, 0x104, pext, 0x10);

    Create(pfile, pext, arFileHash);

    strcpy_s(pfile, 0x104, pdrive);
    strcat_s(pfile, 0x104, pdir);

    if (pfile[0] == 0)
    {
        pfile[0] = '.';
        pfile[1] = 0;
    }

    size_t len = strlen(pfile);
    if (pfile[len - 1] == '\\')
    {
        pfile[len - 1] = 0;
    }

    unsigned char first = (unsigned char)tolower((unsigned char)pfile[0]);
    arDirHash.cFirst = first;
    arDirHash.iCRC = 0;

    if (first == 0)
    {
        arDirHash.cLength = 0;
        arDirHash.cLast2 = 0;
        arDirHash.cLast = 0;
        return;
    }

    char* q = pfile + 1;
    unsigned char c1 = (unsigned char)q[0];
    unsigned char last = first;
    unsigned int crc;

    if (c1 != 0)
    {
        if ((unsigned char)q[1] != 0)
        {
            unsigned int length = 3;
            crc = 0;
            if ((unsigned char)q[2] != 0)
            {
                do
                {
                    crc = crc * 0x1003f + (unsigned int)tolower((unsigned char)q[0]);
                    ++q;
                    ++length;
                } while ((unsigned char)q[2] != 0);
            }
            arDirHash.cLength = (unsigned char)length;
            arDirHash.iCRC = crc;
            arDirHash.cLast2 = (unsigned char)tolower((unsigned char)q[0]);
            last = (unsigned char)tolower((unsigned char)q[1]);
            goto common;
        }
        else
        {
            last = (unsigned char)tolower(c1);
            arDirHash.cLength = 2;
        }
    }
    else
    {
        arDirHash.cLength = 1;
    }

    arDirHash.cLast2 = 0;

common:
    arDirHash.cLast = last;
}
}   // namespace f4m_141b69800

// @f4 0x141b699d0
namespace f4m_141b699d0 {
uint64_t FUN_1400431d0(uint64_t, uint32_t, uint64_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142e12860[];

void FUN_141b699d0(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint8_t value101 = *reinterpret_cast<const uint8_t*>(arg1);
        const uint32_t value141 = *reinterpret_cast<const uint32_t*>(arg1 + 0x4);
        const uint8_t value171 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
        const uint8_t value221 = *reinterpret_cast<const uint8_t*>(arg1 + 0x2);
        const uint8_t value271 = *reinterpret_cast<const uint8_t*>(arg1 + 0x3);
        FUN_1400431d0(arg2, 0x20, reinterpret_cast<uintptr_t>(DAT_142e12860), static_cast<uint32_t>(value271), static_cast<uint32_t>(value221), static_cast<uint32_t>(value171), static_cast<uint32_t>(value101), value141);
    }
}
}   // namespace f4m_141b699d0

// @f4 0x141b69a30
namespace f4m_141b69a30 {
struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned short u20;
};


Object* FUN_141b69a30(Object* apThis)
{
	apThis->u8 = 0x24;
	apThis->u0 = 0x415342;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u4 = 0x68;
	return apThis;
}
}   // namespace f4m_141b69a30

// @f4 0x141b69a60
namespace f4m_141b69a60 {
// src: reasoned; a 16-byte entry
struct Entry_141b69a60 {
    void* unk[2];
};

struct Table_141b69a60 {
    void* unk00;                // 00
    unsigned int count;         // 08
    unsigned int unk0c;         // 0c
    Entry_141b69a60* entries;   // 10
};

// src: reasoned; true when the entry pointer lies inside the table. Name unknown.
bool FUN_141b69a60(const Table_141b69a60* table, const Entry_141b69a60* entry)
{
    return entry >= table->entries && entry < table->entries + table->count;
}
}   // namespace f4m_141b69a60

// @f4 0x141b69a90
namespace f4m_141b69a90 {
class BSFileEntry { public: uint64_t hash; unsigned iSize, iOffset; };
struct BSDirectoryEntry { uint64_t hash; unsigned fileCount; BSFileEntry* files; };
class BSArchive {
public:
    uint64_t archiveHeader[2];
    unsigned directoryCount;
    unsigned archiveCounts[5];
    BSDirectoryEntry* pDirectories;
    bool IsFileEntryInArchive(BSFileEntry*) const;
};
// src: PC_PDB_2019 0x141b69a90
bool BSArchive::IsFileEntryInArchive(BSFileEntry* file) const {
    for (unsigned i = 0; i < directoryCount; ++i) {
        const BSDirectoryEntry& dir = pDirectories[i];
        unsigned count = dir.fileCount;
        BSFileEntry* first = dir.files;
        if (file >= first && file < first + count)
            return true;
    }
    return false;
}
}   // namespace f4m_141b69a90

// @f4 0x141b69ad0
namespace f4m_141b69ad0 {
struct Integer {
    int value;
};

Integer* FUN_141b69ad0(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace f4m_141b69ad0

// @f4 0x141b69ae0
namespace f4m_141b69ae0 {
const char* FUN_141b69ae0(const char* path)
{
    if (*path == '\\')
        ++path;

    return strncmp(path, "Data\\", 5) == 0 || strncmp(path, "data\\", 5) == 0
        ? path + 5
        : path;
}
}   // namespace f4m_141b69ae0

// @f4 0x141b69b40
namespace f4m_141b69b40 {
extern char DAT_142e12870;
extern char DAT_142c4bc50;

struct Object_141b69b40;
struct Hash_141b69b40;

void FUN_141b69580(Hash_141b69b40* hash, const char* text, uint32_t process);
bool FUN_141b5d700(Object_141b69b40* archive, Hash_141b69b40& hash, uint64_t& directory, const char* name);
bool FUN_141b5de40(Object_141b69b40* archive, uint64_t directory, Hash_141b69b40& hash, const char* name);

struct Hash_141b69b40 {
    Hash_141b69b40(const char* text, uint32_t process) { FUN_141b69580(this, text, process); }
    uint64_t unk00;              
};

unsigned int FUN_141b69b40(Object_141b69b40* archive, const char* rootPath, const char* subPath, FILETIME* cutoff)
{
    unsigned int invalidated = 0;

    char path[260];
    strcpy_s(path, 260, rootPath);
    strcat_s(path, 260, subPath);
    strcat_s(path, 260, &DAT_142e12870);

    WIN32_FIND_DATAA findData;
    HANDLE findHandle = FindFirstFileA(path, &findData);
    if (findHandle == INVALID_HANDLE_VALUE)
        return 0;

    char directoryPath[260];
    strcpy_s(directoryPath, 260, subPath);
    uint8_t length = static_cast<uint8_t>(strlen(directoryPath));
    if (length > 1)
        directoryPath[length - 1] = '\0';

    Hash_141b69b40 directoryHash(directoryPath, 2);
    uint64_t directoryHandle;
    bool hasDirectory = false;
    if (FUN_141b5d700(archive, directoryHash, directoryHandle, 0))
        hasDirectory = true;

    do {
        if ((findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && findData.cFileName[0] != '.')
        {
            strcpy_s(path, 260, subPath);
            strcat_s(path, 260, findData.cFileName);
            strcat_s(path, 260, &DAT_142c4bc50);
            invalidated += FUN_141b69b40(archive, rootPath, path, cutoff);
        }
        else if (hasDirectory && CompareFileTime(&findData.ftLastWriteTime, cutoff) > 0)
        {
            Hash_141b69b40 fileHash(findData.cFileName, 0);
            if (FUN_141b5de40(archive, directoryHandle, fileHash, 0))
                ++invalidated;
        }
    } while (FindNextFileA(findHandle, &findData));

    FindClose(findHandle);
    return invalidated;
}
}   // namespace f4m_141b69b40

// @f4 0x141b69d40
namespace f4m_141b69d40 {
extern "C" void* DAT_142c17568;
extern "C" void* DAT_142c17570;

extern "C" bool FUN_141b69d40(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t data[0x138];
    void* handle = reinterpret_cast<void*(__stdcall*)(const char*, void*)>(DAT_142c17568)(reinterpret_cast<const char*>(p + 0x6C), data);
    if (handle == reinterpret_cast<void*>(-1)) {
        return false;
    }
    reinterpret_cast<int(__stdcall*)(void*)>(DAT_142c17570)(handle);
    return true;
}
}   // namespace f4m_141b69d40

// @f4 0x141b69d80
namespace f4m_141b69d80 {
// src: PC_PDB_2019 (BSFile, reduced to the read buffer fields; names reasoned from Gamebryo NiFile)
class BSFile
{
public:
    virtual ~BSFile();

    unsigned __int64 uiAbsoluteCurrentPos;  // 08 (NiBinaryStream, not used here)
    unsigned __int64 uiBufferAllocSize; // 10
    unsigned __int64 uiBufferReadSize;  // 18
    unsigned __int64 uiBufferOffset;    // 20
    unsigned __int64 uiSwapBufferSize;  // 28
    char* pBuffer;                      // 30
};

// src: PC_PDB_2019 (ArchiveFile)
class ArchiveFile : public BSFile
{
public:
    unsigned __int64 ReadFromBuffer(void* apReadBuffer, unsigned __int64 auiByteCount);
    unsigned __int64 ReadFromArchive(void* apReadBuffer, unsigned __int64 auiByteCount, __int64 aiOffset);
};

// src: PC_PDB_2019 0x141b69d80 (BSSystem/Win32/Archive_Win32.cpp)
// Reads from the file's buffer, refilling it from the archive (or reading straight into the caller's buffer when the
// request is larger than the buffer); returns the number of bytes read.
unsigned __int64 ArchiveFile::ReadFromBuffer(void* apReadBuffer, unsigned __int64 auiByteCount)
{
    unsigned __int64 uiAvailable = uiBufferReadSize - uiBufferOffset;
    unsigned __int64 uiCopied = 0;
    if (auiByteCount > uiAvailable)
    {
        if (uiAvailable)
        {
            memcpy_s(apReadBuffer, uiAvailable, pBuffer + uiBufferOffset, uiAvailable);
            apReadBuffer = (char*)apReadBuffer + uiAvailable;
            auiByteCount -= uiAvailable;
            uiCopied = uiAvailable;
        }
        uiBufferReadSize = 0;
        uiBufferOffset = 0;
        if (auiByteCount > uiBufferAllocSize)
            return ReadFromArchive(apReadBuffer, auiByteCount, uiCopied) + uiCopied;
        uiBufferReadSize = ReadFromArchive(pBuffer, uiBufferAllocSize, uiCopied);
        if (uiBufferReadSize < auiByteCount)
            auiByteCount = uiBufferReadSize;
    }
    memcpy_s(apReadBuffer, auiByteCount, pBuffer + uiBufferOffset, auiByteCount);
    uiBufferOffset += auiByteCount;
    return uiCopied + auiByteCount;
}
}   // namespace f4m_141b69d80

// @f4 0x141b69e60
#pragma push_macro("Assert")
#pragma push_macro("BL_CODES")
#pragma push_macro("BUSY_STATE")
#pragma push_macro("Buf_size")
#pragma push_macro("Bytef")
#pragma push_macro("COMMENT_STATE")
#pragma push_macro("Code")
#pragma push_macro("DEFLATE_H")
#pragma push_macro("DEF_MEM_LEVEL")
#pragma push_macro("DEF_WBITS")
#pragma push_macro("DIST_CODE_LEN")
#pragma push_macro("DYN_TREES")
#pragma push_macro("D_CODES")
#pragma push_macro("Dad")
#pragma push_macro("END_BLOCK")
#pragma push_macro("ERR_MSG")
#pragma push_macro("ERR_RETURN")
#pragma push_macro("EXTRA_STATE")
#pragma push_macro("FAR")
#pragma push_macro("FINISH_STATE")
#pragma push_macro("F_OPEN")
#pragma push_macro("Freq")
#pragma push_macro("GZIP")
#pragma push_macro("HAVE_MEMCPY")
#pragma push_macro("HCRC_STATE")
#pragma push_macro("HEAP_SIZE")
#pragma push_macro("INIT_STATE")
#pragma push_macro("LENGTH_CODES")
#pragma push_macro("LITERALS")
#pragma push_macro("L_CODES")
#pragma push_macro("Len")
#pragma push_macro("MAXSEG_64K")
#pragma push_macro("MAX_BITS")
#pragma push_macro("MAX_BL_BITS")
#pragma push_macro("MAX_DIST")
#pragma push_macro("MAX_MATCH")
#pragma push_macro("MAX_MEM_LEVEL")
#pragma push_macro("MAX_WBITS")
#pragma push_macro("MIN_LOOKAHEAD")
#pragma push_macro("MIN_MATCH")
#pragma push_macro("MSDOS")
#pragma push_macro("NAME_STATE")
#pragma push_macro("NO_DUMMY_DECL")
#pragma push_macro("NO_MEMCPY")
#pragma push_macro("OS2")
#pragma push_macro("OS_CODE")
#pragma push_macro("PRESET_DICT")
#pragma push_macro("REPZ_11_138")
#pragma push_macro("REPZ_3_10")
#pragma push_macro("REP_3_6")
#pragma push_macro("SEEK_CUR")
#pragma push_macro("SEEK_END")
#pragma push_macro("SEEK_SET")
#pragma push_macro("SMALLEST")
#pragma push_macro("SMALL_MEDIUM")
#pragma push_macro("STATIC_TREES")
#pragma push_macro("STDC")
#pragma push_macro("STDC99")
#pragma push_macro("STORED_BLOCK")
#pragma push_macro("SYS16BIT")
#pragma push_macro("TRY_FREE")
#pragma push_macro("Trace")
#pragma push_macro("Tracec")
#pragma push_macro("Tracecv")
#pragma push_macro("Tracev")
#pragma push_macro("Tracevv")
#pragma push_macro("UNALIGNED_OK")
#pragma push_macro("WIN32")
#pragma push_macro("WINDOWS")
#pragma push_macro("WIN_INIT")
#pragma push_macro("ZALLOC")
#pragma push_macro("ZCONF_H")
#pragma push_macro("ZEXPORT")
#pragma push_macro("ZEXPORTVA")
#pragma push_macro("ZEXTERN")
#pragma push_macro("ZFREE")
#pragma push_macro("ZLIB_H")
#pragma push_macro("ZLIB_INTERNAL")
#pragma push_macro("ZLIB_VERNUM")
#pragma push_macro("ZLIB_VERSION")
#pragma push_macro("ZLIB_VER_MAJOR")
#pragma push_macro("ZLIB_VER_MINOR")
#pragma push_macro("ZLIB_VER_REVISION")
#pragma push_macro("ZLIB_VER_SUBREVISION")
#pragma push_macro("ZSWAP32")
#pragma push_macro("ZUTIL_H")
#pragma push_macro("Z_ARG")
#pragma push_macro("Z_ASCII")
#pragma push_macro("Z_BEST_COMPRESSION")
#pragma push_macro("Z_BEST_SPEED")
#pragma push_macro("Z_BINARY")
#pragma push_macro("Z_BLOCK")
#pragma push_macro("Z_BUF_ERROR")
#pragma push_macro("Z_DATA_ERROR")
#pragma push_macro("Z_DEFAULT_COMPRESSION")
#pragma push_macro("Z_DEFAULT_STRATEGY")
#pragma push_macro("Z_DEFLATED")
#pragma push_macro("Z_ERRNO")
#pragma push_macro("Z_FILTERED")
#pragma push_macro("Z_FINISH")
#pragma push_macro("Z_FIXED")
#pragma push_macro("Z_FULL_FLUSH")
#pragma push_macro("Z_HAVE_STDARG_H")
#pragma push_macro("Z_HAVE_UNISTD_H")
#pragma push_macro("Z_HUFFMAN_ONLY")
#pragma push_macro("Z_LARGE64")
#pragma push_macro("Z_LFS64")
#pragma push_macro("Z_MEM_ERROR")
#pragma push_macro("Z_NEED_DICT")
#pragma push_macro("Z_NO_COMPRESSION")
#pragma push_macro("Z_NO_FLUSH")
#pragma push_macro("Z_NULL")
#pragma push_macro("Z_OK")
#pragma push_macro("Z_PARTIAL_FLUSH")
#pragma push_macro("Z_RLE")
#pragma push_macro("Z_STREAM_END")
#pragma push_macro("Z_STREAM_ERROR")
#pragma push_macro("Z_SYNC_FLUSH")
#pragma push_macro("Z_TEXT")
#pragma push_macro("Z_TREES")
#pragma push_macro("Z_U4")
#pragma push_macro("Z_UNKNOWN")
#pragma push_macro("Z_VERSION_ERROR")
#pragma push_macro("Z_WANT64")
#pragma push_macro("_PTRDIFF_T_DEFINED")
#pragma push_macro("_tr_tally_dist")
#pragma push_macro("_tr_tally_lit")
#pragma push_macro("adler32_combine")
#pragma push_macro("const")
#pragma push_macro("crc32_combine")
#pragma push_macro("d_code")
#pragma push_macro("deflateInit")
#pragma push_macro("deflateInit2")
#pragma push_macro("fdopen")
#pragma push_macro("gzgetc")
#pragma push_macro("gzoffset")
#pragma push_macro("gzopen")
#pragma push_macro("gzseek")
#pragma push_macro("gztell")
#pragma push_macro("inflateBackInit")
#pragma push_macro("inflateInit")
#pragma push_macro("inflateInit2")
#pragma push_macro("local")
#pragma push_macro("max_insert_length")
#pragma push_macro("pqremove")
#pragma push_macro("put_byte")
#pragma push_macro("put_short")
#pragma push_macro("send_bits")
#pragma push_macro("send_code")
#pragma push_macro("smaller")
#pragma push_macro("z_adler32_combine")
#pragma push_macro("z_const")
#pragma push_macro("z_crc32_combine")
#pragma push_macro("z_gzgetc")
#pragma push_macro("z_gzoffset")
#pragma push_macro("z_gzopen")
#pragma push_macro("z_gzseek")
#pragma push_macro("z_gztell")
#pragma push_macro("z_off64_t")
#pragma push_macro("z_off_t")
#pragma push_macro("zlib_version")
#pragma push_macro("zmemcmp")
#pragma push_macro("zmemcpy")
#pragma push_macro("zmemzero")
namespace f4m_141b69e60 {
// _tr_align  // src: zlib 1.2.7 trees.c (version string "1.2.7" in the executable)
 

#ifndef DEFLATE_H
#define DEFLATE_H

#ifndef ZUTIL_H
#define ZUTIL_H

#ifdef HAVE_HIDDEN
#  define ZLIB_INTERNAL __attribute__((visibility ("hidden")))
#else
#  define ZLIB_INTERNAL
#endif

#ifndef ZLIB_H
#define ZLIB_H

#ifndef ZCONF_H
#define ZCONF_H

#if defined(__MSDOS__) && !defined(MSDOS)
#  define MSDOS
#endif
#if (defined(OS_2) || defined(__OS2__)) && !defined(OS2)
#  define OS2
#endif
#if defined(_WINDOWS) && !defined(WINDOWS)
#  define WINDOWS
#endif
#if defined(_WIN32) || defined(_WIN32_WCE) || defined(__WIN32__)
#  ifndef WIN32
#    define WIN32
#  endif
#endif
#if (defined(MSDOS) || defined(OS2) || defined(WINDOWS)) && !defined(WIN32)
#  if !defined(__GNUC__) && !defined(__FLAT__) && !defined(__386__)
#    ifndef SYS16BIT
#      define SYS16BIT
#    endif
#  endif
#endif

#ifdef SYS16BIT
#  define MAXSEG_64K
#endif
#ifdef MSDOS
#  define UNALIGNED_OK
#endif

#ifdef __STDC_VERSION__
#  ifndef STDC
#    define STDC
#  endif
#  if __STDC_VERSION__ >= 199901L
#    ifndef STDC99
#      define STDC99
#    endif
#  endif
#endif
#if !defined(STDC) && (defined(__STDC__) || defined(__cplusplus))
#  define STDC
#endif
#if !defined(STDC) && (defined(__GNUC__) || defined(__BORLANDC__))
#  define STDC
#endif
#if !defined(STDC) && (defined(MSDOS) || defined(WINDOWS) || defined(WIN32))
#  define STDC
#endif
#if !defined(STDC) && (defined(OS2) || defined(__HOS_AIX__))
#  define STDC
#endif

#if defined(__OS400__) && !defined(STDC)     
#  define STDC
#endif

#ifndef STDC
#  ifndef const  
#    define const        
#  endif
#endif

#if defined(ZLIB_CONST) && !defined(z_const)
#  define z_const const
#else
#  define z_const
#endif

#if defined(__MWERKS__)||defined(applec)||defined(THINK_C)||defined(__SC__)
#  define NO_DUMMY_DECL
#endif

#ifndef MAX_MEM_LEVEL
#  ifdef MAXSEG_64K
#    define MAX_MEM_LEVEL 8
#  else
#    define MAX_MEM_LEVEL 9
#  endif
#endif

#ifndef MAX_WBITS
#  define MAX_WBITS   15  
#endif

#ifndef OF  
#  ifdef STDC

#  else

#  endif
#endif

#ifndef Z_ARG  
#  if defined(STDC) || defined(Z_HAVE_STDARG_H)
#    define Z_ARG(args)  args
#  else
#    define Z_ARG(args)  ()
#  endif
#endif

#ifdef SYS16BIT
#  if defined(M_I86SM) || defined(M_I86MM)
      
#    define SMALL_MEDIUM
#    ifdef _MSC_VER
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#  if (defined(__SMALL__) || defined(__MEDIUM__))
      
#    define SMALL_MEDIUM
#    ifdef __BORLANDC__
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#endif

#if defined(WINDOWS) || defined(WIN32)
    
#  ifdef ZLIB_DLL
#    if defined(WIN32) && (!defined(__BORLANDC__) || (__BORLANDC__ >= 0x500))
#      ifdef ZLIB_INTERNAL
#        define ZEXTERN extern __declspec(dllexport)
#      else
#        define ZEXTERN extern __declspec(dllimport)
#      endif
#    endif
#  endif   
    
#  ifdef ZLIB_WINAPI
#    ifdef FAR
#      undef FAR
#    endif

#    define ZEXPORT WINAPI
#    ifdef WIN32
#      define ZEXPORTVA WINAPIV
#    else
#      define ZEXPORTVA FAR CDECL
#    endif
#  endif
#endif

#if defined (__BEOS__)
#  ifdef ZLIB_DLL
#    ifdef ZLIB_INTERNAL
#      define ZEXPORT   __declspec(dllexport)
#      define ZEXPORTVA __declspec(dllexport)
#    else
#      define ZEXPORT   __declspec(dllimport)
#      define ZEXPORTVA __declspec(dllimport)
#    endif
#  endif
#endif

#ifndef ZEXTERN
#  define ZEXTERN extern
#endif
#ifndef ZEXPORT
#  define ZEXPORT
#endif
#ifndef ZEXPORTVA
#  define ZEXPORTVA
#endif

#ifndef FAR
#  define FAR
#endif

#if !defined(__MACTYPES__)
typedef unsigned char  Byte;   
#endif
typedef unsigned int   uInt;   
typedef unsigned long  uLong;  

#ifdef SMALL_MEDIUM
    
#  define Bytef Byte FAR
#else
   typedef Byte  FAR Bytef;
#endif
typedef char  FAR charf;
typedef int   FAR intf;
typedef uInt  FAR uIntf;
typedef uLong FAR uLongf;

#ifdef STDC
   typedef void const *voidpc;
   typedef void FAR   *voidpf;
   typedef void       *voidp;
#else
   typedef Byte const *voidpc;
   typedef Byte FAR   *voidpf;
   typedef Byte       *voidp;
#endif

#if !defined(Z_U4) && !defined(Z_SOLO) && defined(STDC)
#  if (UINT_MAX == 0xffffffffUL)
#    define Z_U4 unsigned
#  else
#    if (ULONG_MAX == 0xffffffffUL)
#      define Z_U4 unsigned long
#    else
#      if (USHRT_MAX == 0xffffffffUL)
#        define Z_U4 unsigned short
#      endif
#    endif
#  endif
#endif

#ifdef Z_U4
   typedef Z_U4 z_crc_t;
#else
   typedef unsigned long z_crc_t;
#endif

#ifdef HAVE_UNISTD_H     
#  define Z_HAVE_UNISTD_H
#endif

#ifdef HAVE_STDARG_H     
#  define Z_HAVE_STDARG_H
#endif

#ifdef STDC
#endif

#ifdef _WIN32
#endif

#if defined(LARGEFILE64_SOURCE) && -_LARGEFILE64_SOURCE - -1 == 1
#  undef _LARGEFILE64_SOURCE
#endif

#if defined(__WATCOMC__) && !defined(Z_HAVE_UNISTD_H)
#  define Z_HAVE_UNISTD_H
#endif
#  if defined(Z_HAVE_UNISTD_H) || defined(LARGEFILE64_SOURCE)
#    ifdef VMS
#    endif
#    ifndef z_off_t
#      define z_off_t off_t
#    endif
#  endif

#if defined(_LFS64_LARGEFILE) && _LFS64_LARGEFILE-0
#  define Z_LFS64
#endif

#if defined(_LARGEFILE64_SOURCE) && defined(Z_LFS64)
#  define Z_LARGE64
#endif

#if defined(_FILE_OFFSET_BITS) && _FILE_OFFSET_BITS-0 == 64 && defined(Z_LFS64)
#  define Z_WANT64
#endif

#if !defined(SEEK_SET) && !defined(Z_SOLO)
#  define SEEK_SET        0        
#  define SEEK_CUR        1        
#  define SEEK_END        2        
#endif

#ifndef z_off_t
#  define z_off_t long
#endif

#if !defined(_WIN32) && defined(Z_LARGE64)
#  define z_off64_t off64_t
#else
#  if defined(_WIN32) && !defined(__GNUC__) && !defined(Z_SOLO)
#    define z_off64_t __int64
#  else
#    define z_off64_t z_off_t
#  endif
#endif

#if defined(__MVS__)
#endif

#endif  

#ifdef __cplusplus
extern "C" {
#endif

#define ZLIB_VERSION "1.2.7"
#define ZLIB_VERNUM 0x1270
#define ZLIB_VER_MAJOR 1
#define ZLIB_VER_MINOR 2
#define ZLIB_VER_REVISION 7
#define ZLIB_VER_SUBREVISION 0

typedef voidpf (*alloc_func) (voidpf opaque, uInt items, uInt size);
typedef void   (*free_func)  (voidpf opaque, voidpf address);

struct internal_state;

typedef struct z_stream_s {
    z_const Bytef *next_in;      
    uInt     avail_in;   
    uLong    total_in;   

    Bytef    *next_out;  
    uInt     avail_out;  
    uLong    total_out;  

    z_const char *msg;   
    struct internal_state FAR *state;  

    alloc_func zalloc;   
    free_func  zfree;    
    voidpf     opaque;   

    int     data_type;   
    uLong   adler;       
    uLong   reserved;    
} z_stream;

typedef z_stream FAR *z_streamp;

typedef struct gz_header_s {
    int     text;        
    uLong   time;        
    int     xflags;      
    int     os;          
    Bytef   *extra;      
    uInt    extra_len;   
    uInt    extra_max;   
    Bytef   *name;       
    uInt    name_max;    
    Bytef   *comment;    
    uInt    comm_max;    
    int     hcrc;        
    int     done;        
} gz_header;

typedef gz_header FAR *gz_headerp;

#define Z_NO_FLUSH      0
#define Z_PARTIAL_FLUSH 1
#define Z_SYNC_FLUSH    2
#define Z_FULL_FLUSH    3
#define Z_FINISH        4
#define Z_BLOCK         5
#define Z_TREES         6

#define Z_OK            0
#define Z_STREAM_END    1
#define Z_NEED_DICT     2
#define Z_ERRNO        (-1)
#define Z_STREAM_ERROR (-2)
#define Z_DATA_ERROR   (-3)
#define Z_MEM_ERROR    (-4)
#define Z_BUF_ERROR    (-5)
#define Z_VERSION_ERROR (-6)

#define Z_NO_COMPRESSION         0
#define Z_BEST_SPEED             1
#define Z_BEST_COMPRESSION       9
#define Z_DEFAULT_COMPRESSION  (-1)

#define Z_FILTERED            1
#define Z_HUFFMAN_ONLY        2
#define Z_RLE                 3
#define Z_FIXED               4
#define Z_DEFAULT_STRATEGY    0

#define Z_BINARY   0
#define Z_TEXT     1
#define Z_ASCII    Z_TEXT    
#define Z_UNKNOWN  2

#define Z_DEFLATED   8

#define Z_NULL  0   

#define zlib_version zlibVersion()

ZEXTERN const char * ZEXPORT zlibVersion (void);

ZEXTERN int ZEXPORT deflate (z_streamp strm, int flush);

ZEXTERN int ZEXPORT deflateEnd (z_streamp strm);

ZEXTERN int ZEXPORT inflate (z_streamp strm, int flush);

ZEXTERN int ZEXPORT inflateEnd (z_streamp strm);

ZEXTERN int ZEXPORT deflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT deflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT deflateReset (z_streamp strm);

ZEXTERN int ZEXPORT deflateParams (z_streamp strm,
                                      int level,
                                      int strategy);

ZEXTERN int ZEXPORT deflateTune (z_streamp strm,
                                    int good_length,
                                    int max_lazy,
                                    int nice_length,
                                    int max_chain);

ZEXTERN uLong ZEXPORT deflateBound (z_streamp strm,
                                       uLong sourceLen);

ZEXTERN int ZEXPORT deflatePending (z_streamp strm,
                                       unsigned *pending,
                                       int *bits);

ZEXTERN int ZEXPORT deflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN int ZEXPORT deflateSetHeader (z_streamp strm,
                                         gz_headerp head);

ZEXTERN int ZEXPORT inflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT inflateSync (z_streamp strm);

ZEXTERN int ZEXPORT inflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT inflateReset (z_streamp strm);

ZEXTERN int ZEXPORT inflateReset2 (z_streamp strm,
                                      int windowBits);

ZEXTERN int ZEXPORT inflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN long ZEXPORT inflateMark (z_streamp strm);

ZEXTERN int ZEXPORT inflateGetHeader (z_streamp strm,
                                         gz_headerp head);

typedef unsigned (*in_func) (void FAR *, unsigned char FAR * FAR *);
typedef int (*out_func) (void FAR *, unsigned char FAR *, unsigned);

ZEXTERN int ZEXPORT inflateBack (z_streamp strm,
                                    in_func in, void FAR *in_desc,
                                    out_func out, void FAR *out_desc);

ZEXTERN int ZEXPORT inflateBackEnd (z_streamp strm);

ZEXTERN uLong ZEXPORT zlibCompileFlags (void);

ZEXTERN int ZEXPORT compress (Bytef *dest,   uLongf *destLen,
                                 const Bytef *source, uLong sourceLen);

ZEXTERN int ZEXPORT compress2 (Bytef *dest,   uLongf *destLen,
                                  const Bytef *source, uLong sourceLen,
                                  int level);

ZEXTERN uLong ZEXPORT compressBound (uLong sourceLen);

ZEXTERN int ZEXPORT uncompress (Bytef *dest,   uLongf *destLen,
                                   const Bytef *source, uLong sourceLen);

typedef struct gzFile_s *gzFile;     

ZEXTERN gzFile ZEXPORT gzdopen (int fd, const char *mode);

ZEXTERN int ZEXPORT gzbuffer (gzFile file, unsigned size);

ZEXTERN int ZEXPORT gzsetparams (gzFile file, int level, int strategy);

ZEXTERN int ZEXPORT gzread (gzFile file, voidp buf, unsigned len);

ZEXTERN int ZEXPORT gzwrite (gzFile file,
                                voidpc buf, unsigned len);

ZEXTERN int ZEXPORTVA gzprintf Z_ARG((gzFile file, const char *format, ...));

ZEXTERN int ZEXPORT gzputs (gzFile file, const char *s);

ZEXTERN char * ZEXPORT gzgets (gzFile file, char *buf, int len);

ZEXTERN int ZEXPORT gzputc (gzFile file, int c);

ZEXTERN int ZEXPORT gzgetc (gzFile file);

ZEXTERN int ZEXPORT gzungetc (int c, gzFile file);

ZEXTERN int ZEXPORT gzflush (gzFile file, int flush);

ZEXTERN int ZEXPORT    gzrewind (gzFile file);

ZEXTERN int ZEXPORT gzeof (gzFile file);

ZEXTERN int ZEXPORT gzdirect (gzFile file);

ZEXTERN int ZEXPORT    gzclose (gzFile file);

ZEXTERN int ZEXPORT gzclose_r (gzFile file);
ZEXTERN int ZEXPORT gzclose_w (gzFile file);

ZEXTERN const char * ZEXPORT gzerror (gzFile file, int *errnum);

ZEXTERN void ZEXPORT gzclearerr (gzFile file);

ZEXTERN uLong ZEXPORT adler32 (uLong adler, const Bytef *buf, uInt len);

ZEXTERN uLong ZEXPORT crc32   (uLong crc, const Bytef *buf, uInt len);

ZEXTERN int ZEXPORT deflateInit_ (z_streamp strm, int level,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateInit_ (z_streamp strm,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT deflateInit2_ (z_streamp strm, int  level, int  method,
                                      int windowBits, int memLevel,
                                      int strategy, const char *version,
                                      int stream_size);
ZEXTERN int ZEXPORT inflateInit2_ (z_streamp strm, int  windowBits,
                                      const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateBackInit_ (z_streamp strm, int windowBits,
                                         unsigned char FAR *window,
                                         const char *version,
                                         int stream_size);
#define deflateInit(strm, level) deflateInit_((strm), (level), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit(strm) inflateInit_((strm), ZLIB_VERSION, (int)sizeof(z_stream))
#define deflateInit2(strm, level, method, windowBits, memLevel, strategy) deflateInit2_((strm),(level),(method),(windowBits),(memLevel), (strategy), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit2(strm, windowBits) inflateInit2_((strm), (windowBits), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateBackInit(strm, windowBits, window) inflateBackInit_((strm), (windowBits), (window), ZLIB_VERSION, (int)sizeof(z_stream))

struct gzFile_s {
    unsigned have;
    unsigned char *next;
    z_off64_t pos;
};
ZEXTERN int ZEXPORT gzgetc_ (gzFile file);   
#ifdef Z_PREFIX_SET
#  undef z_gzgetc
#  define z_gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#else
#  define gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#endif

#ifdef Z_LARGE64
   ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
   ZEXTERN z_off64_t ZEXPORT gzseek64 (gzFile, z_off64_t, int);
   ZEXTERN z_off64_t ZEXPORT gztell64 (gzFile);
   ZEXTERN z_off64_t ZEXPORT gzoffset64 (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off64_t);
   ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off64_t);
#endif

#if !defined(ZLIB_INTERNAL) && defined(Z_WANT64)
#  ifdef Z_PREFIX_SET
#    define z_gzopen z_gzopen64
#    define z_gzseek z_gzseek64
#    define z_gztell z_gztell64
#    define z_gzoffset z_gzoffset64
#    define z_adler32_combine z_adler32_combine64
#    define z_crc32_combine z_crc32_combine64
#  else
#    define gzopen gzopen64
#    define gzseek gzseek64
#    define gztell gztell64
#    define gzoffset gzoffset64
#    define adler32_combine adler32_combine64
#    define crc32_combine crc32_combine64
#  endif
#  ifndef Z_LARGE64
     ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
     ZEXTERN z_off_t ZEXPORT gzseek64 (gzFile, z_off_t, int);
     ZEXTERN z_off_t ZEXPORT gztell64 (gzFile);
     ZEXTERN z_off_t ZEXPORT gzoffset64 (gzFile);
     ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
     ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#  endif
#else
   ZEXTERN gzFile ZEXPORT gzopen (const char *, const char *);
   ZEXTERN z_off_t ZEXPORT gzseek (gzFile, z_off_t, int);
   ZEXTERN z_off_t ZEXPORT gztell (gzFile);
   ZEXTERN z_off_t ZEXPORT gzoffset (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine (uLong, uLong, z_off_t);
   ZEXTERN uLong ZEXPORT crc32_combine (uLong, uLong, z_off_t);
#endif

#if !defined(ZUTIL_H) && !defined(NO_DUMMY_DECL)
    struct internal_state {int dummy;};
#endif

ZEXTERN const char   * ZEXPORT zError           (int);
ZEXTERN int            ZEXPORT inflateSyncPoint (z_streamp);
ZEXTERN const z_crc_t FAR * ZEXPORT get_crc_table    (void);
ZEXTERN int            ZEXPORT inflateUndermine (z_streamp, int);
ZEXTERN int            ZEXPORT inflateResetKeep (z_streamp);
ZEXTERN int            ZEXPORT deflateResetKeep (z_streamp);
#if defined(_WIN32) && !defined(Z_SOLO)
ZEXTERN gzFile         ZEXPORT gzopen_w (const wchar_t *path,
                                            const char *mode);
#endif

#ifdef __cplusplus
}
#endif

#endif  

#if defined(STDC) && !defined(Z_SOLO)
#  if !(defined(_WIN32_WCE) && defined(_MSC_VER))
#  endif
#endif

#ifndef local
#  define local static
#endif

typedef unsigned char  uch;
typedef uch FAR uchf;
typedef unsigned short ush;
typedef ush FAR ushf;
typedef unsigned long  ulg;

extern const char * const z_errmsg[10];  

#define ERR_MSG(err) z_errmsg[Z_NEED_DICT-(err)]

#define ERR_RETURN(strm,err) return (strm->msg = (char*)ERR_MSG(err), (err))

#ifndef DEF_WBITS
#  define DEF_WBITS MAX_WBITS
#endif

#if MAX_MEM_LEVEL >= 8
#  define DEF_MEM_LEVEL 8
#else
#  define DEF_MEM_LEVEL  MAX_MEM_LEVEL
#endif

#define STORED_BLOCK 0
#define STATIC_TREES 1
#define DYN_TREES    2

#define MIN_MATCH  3
#define MAX_MATCH  258

#define PRESET_DICT 0x20  

#if defined(MSDOS) || (defined(WINDOWS) && !defined(WIN32))
#  define OS_CODE  0x00
#    if defined(__TURBOC__) || defined(__BORLANDC__)
#      if (__STDC__ == 1) && (defined(__LARGE__) || defined(__COMPACT__))
          
         void _Cdecl farfree( void *block );
         void *_Cdecl farmalloc( unsigned long nbytes );
#      else
#      endif
#    else  
#    endif
#endif

#ifdef AMIGA
#  define OS_CODE  0x01
#endif

#if defined(VAXC) || defined(VMS)
#  define OS_CODE  0x02
#  define F_OPEN(name, mode) fopen((name), (mode), "mbc=60", "ctx=stm", "rfm=fix", "mrs=512")
#endif

#if defined(ATARI) || defined(atarist)
#  define OS_CODE  0x05
#endif

#ifdef OS2
#  define OS_CODE  0x06
#  if defined(M_I86) && !defined(Z_SOLO)
#  endif
#endif

#if defined(MACOS) || defined(TARGET_OS_MAC)
#  define OS_CODE  0x07
#    if defined(__MWERKS__) && __dest_os != __be_os && __dest_os != __win32_os
#    else
#      ifndef fdopen
#        define fdopen(fd,mode) NULL  
#      endif
#    endif
#endif

#ifdef TOPS20
#  define OS_CODE  0x0a
#endif

#ifdef WIN32
#  ifndef __CYGWIN__   
#    define OS_CODE  0x0b
#  endif
#endif

#ifdef __50SERIES  
#  define OS_CODE  0x0f
#endif

#if defined(_BEOS_) || defined(RISCOS)
#  define fdopen(fd,mode) NULL  
#endif

#if (defined(_MSC_VER) && (_MSC_VER > 600)) && !defined __INTERIX
#  if defined(_WIN32_WCE)
#    define fdopen(fd,mode) NULL  
#    ifndef _PTRDIFF_T_DEFINED
       typedef int ptrdiff_t;
#      define _PTRDIFF_T_DEFINED
#    endif
#  else
#    define fdopen(fd,type)  _fdopen(fd,type)
#  endif
#endif

#if defined(__BORLANDC__) && !defined(MSDOS)
#endif

#if !defined(_WIN32) && (!defined(_LARGEFILE64_SOURCE) || _LFS64_LARGEFILE-0 == 0)
    ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
    ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#endif

#ifndef OS_CODE
#  define OS_CODE  0x03   
#endif

#ifndef F_OPEN
#  define F_OPEN(name, mode) fopen((name), (mode))
#endif

#if defined(pyr) || defined(Z_SOLO)
#  define NO_MEMCPY
#endif
#if defined(SMALL_MEDIUM) && !defined(_MSC_VER) && !defined(__SC__)
  
#  define NO_MEMCPY
#endif
#if defined(STDC) && !defined(HAVE_MEMCPY) && !defined(NO_MEMCPY)
#  define HAVE_MEMCPY
#endif
#ifdef HAVE_MEMCPY
#  ifdef SMALL_MEDIUM  
#    define zmemcpy _fmemcpy
#    define zmemcmp _fmemcmp
#    define zmemzero(dest, len) _fmemset(dest, 0, len)
#  else
#    define zmemcpy memcpy
#    define zmemcmp memcmp
#    define zmemzero(dest, len) memset(dest, 0, len)
#  endif
#else
   void ZLIB_INTERNAL zmemcpy (Bytef* dest, const Bytef* source, uInt len);
   int ZLIB_INTERNAL zmemcmp (const Bytef* s1, const Bytef* s2, uInt len);
   void ZLIB_INTERNAL zmemzero (Bytef* dest, uInt len);
#endif

#  define Assert(cond,msg)
#  define Trace(x)
#  define Tracev(x)
#  define Tracevv(x)
#  define Tracec(c,x)
#  define Tracecv(c,x)

   voidpf ZLIB_INTERNAL zcalloc (voidpf opaque, unsigned items,
                                    unsigned size);
   void ZLIB_INTERNAL zcfree  (voidpf opaque, voidpf ptr);

#define ZALLOC(strm, items, size) (*((strm)->zalloc))((strm)->opaque, (items), (size))
#define ZFREE(strm, addr)  (*((strm)->zfree))((strm)->opaque, (voidpf)(addr))
#define TRY_FREE(s, p) {if (p) ZFREE(s, p);}

#define ZSWAP32(q) ((((q) >> 24) & 0xff) + (((q) >> 8) & 0xff00) + (((q) & 0xff00) << 8) + (((q) & 0xff) << 24))

#endif  

#  define GZIP

#define LENGTH_CODES 29

#define LITERALS  256

#define L_CODES (LITERALS+1+LENGTH_CODES)

#define D_CODES   30

#define BL_CODES  19

#define HEAP_SIZE (2*L_CODES+1)

#define MAX_BITS 15

#define Buf_size 16

#define INIT_STATE    42
#define EXTRA_STATE   69
#define NAME_STATE    73
#define COMMENT_STATE 91
#define HCRC_STATE   103
#define BUSY_STATE   113
#define FINISH_STATE 666

typedef struct ct_data_s {
    union {
        ush  freq;        
        ush  code;        
    } fc;
    union {
        ush  dad;         
        ush  len;         
    } dl;
} FAR ct_data;

#define Freq fc.freq
#define Code fc.code
#define Dad  dl.dad
#define Len  dl.len

typedef struct static_tree_desc_s  static_tree_desc;

typedef struct tree_desc_s {
    ct_data *dyn_tree;            
    int     max_code;             
    static_tree_desc *stat_desc;  
} FAR tree_desc;

typedef ush Pos;
typedef Pos FAR Posf;
typedef unsigned IPos;

typedef struct internal_state {
    z_streamp strm;       
    int   status;         
    Bytef *pending_buf;   
    ulg   pending_buf_size;  
    Bytef *pending_out;   
    uInt   pending;       
    int   wrap;           
    gz_headerp  gzhead;   
    uInt   gzindex;       
    Byte  method;         
    int   last_flush;     

    uInt  w_size;         
    uInt  w_bits;         
    uInt  w_mask;         

    Bytef *window;

    ulg window_size;

    Posf *prev;

    Posf *head;  

    uInt  ins_h;           
    uInt  hash_size;       
    uInt  hash_bits;       
    uInt  hash_mask;       

    uInt  hash_shift;

    long block_start;

    uInt match_length;            
    IPos prev_match;              
    int match_available;          
    uInt strstart;                
    uInt match_start;             
    uInt lookahead;               

    uInt prev_length;

    uInt max_chain_length;

    uInt max_lazy_match;
     
#   define max_insert_length  max_lazy_match

    int level;     
    int strategy;  

    uInt good_match;

    int nice_match;  

    struct ct_data_s dyn_ltree[HEAP_SIZE];    
    struct ct_data_s dyn_dtree[2*D_CODES+1];  
    struct ct_data_s bl_tree[2*BL_CODES+1];   

    struct tree_desc_s l_desc;                
    struct tree_desc_s d_desc;                
    struct tree_desc_s bl_desc;               

    ush bl_count[MAX_BITS+1];

    int heap[2*L_CODES+1];       
    int heap_len;                
    int heap_max;                

    uch depth[2*L_CODES+1];

    uchf *l_buf;           

    uInt  lit_bufsize;

    uInt last_lit;       

    ushf *d_buf;

    ulg opt_len;         
    ulg static_len;      
    uInt matches;        
    uInt insert;         

    ush bi_buf;
     
    int bi_valid;

    ulg high_water;

} FAR deflate_state;

#define put_byte(s, c) {s->pending_buf[s->pending++] = (c);}

#define MIN_LOOKAHEAD (MAX_MATCH+MIN_MATCH+1)

#define MAX_DIST(s)  ((s)->w_size-MIN_LOOKAHEAD)

#define WIN_INIT MAX_MATCH

void ZLIB_INTERNAL _tr_init (deflate_state *s);
int ZLIB_INTERNAL _tr_tally (deflate_state *s, unsigned dist, unsigned lc);
void ZLIB_INTERNAL _tr_flush_block (deflate_state *s, charf *buf,
                        ulg stored_len, int last);
void ZLIB_INTERNAL _tr_flush_bits (deflate_state *s);
void ZLIB_INTERNAL _tr_align (deflate_state *s);
void ZLIB_INTERNAL _tr_stored_block (deflate_state *s, charf *buf,
                        ulg stored_len, int last);

#define d_code(dist) ((dist) < 256 ? (int)DAT_142e12980[dist] : (int)DAT_142e12980[256+((dist)>>7)])

#if defined(GEN_TREES_H) || !defined(STDC)
  extern uch ZLIB_INTERNAL DAT_142e12880[];
  extern uch ZLIB_INTERNAL DAT_142e12980[];
#else
  extern const uch ZLIB_INTERNAL DAT_142e12880[];
  extern const uch ZLIB_INTERNAL DAT_142e12980[];
#endif

# define _tr_tally_lit(s, c, flush) { uch cc = (c); s->d_buf[s->last_lit] = 0; s->l_buf[s->last_lit++] = cc; s->dyn_ltree[cc].Freq++; flush = (s->last_lit == s->lit_bufsize-1); }
# define _tr_tally_dist(s, distance, length, flush) { uch len = (length); ush dist = (distance); s->d_buf[s->last_lit] = dist; s->l_buf[s->last_lit++] = len; dist--; s->dyn_ltree[DAT_142e12880[len]+LITERALS+1].Freq++; s->dyn_dtree[d_code(dist)].Freq++; flush = (s->last_lit == s->lit_bufsize-1); }

#endif  

#define MAX_BL_BITS 7

#define END_BLOCK 256

#define REP_3_6      16

#define REPZ_3_10    17

#define REPZ_11_138  18

extern const int DAT_142e12b80[LENGTH_CODES];

extern const int DAT_142e12c00[D_CODES];

local const int extra_blbits[BL_CODES] 
   = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,3,7};

extern const uch DAT_142e12cd0[BL_CODES];

#define DIST_CODE_LEN  512  

#if defined(GEN_TREES_H) || !defined(STDC)

local ct_data static_ltree[L_CODES+2];

extern ct_data DAT_142e13170[D_CODES];

extern uch DAT_142e12980[DIST_CODE_LEN];

extern uch DAT_142e12880[MAX_MATCH-MIN_MATCH+1];

extern int DAT_142e131f0[LENGTH_CODES];

extern int DAT_142e13270[D_CODES];

#else

local const ct_data static_ltree[L_CODES+2] = {
{{ 12},{  8}}, {{140},{  8}}, {{ 76},{  8}}, {{204},{  8}}, {{ 44},{  8}},
{{172},{  8}}, {{108},{  8}}, {{236},{  8}}, {{ 28},{  8}}, {{156},{  8}},
{{ 92},{  8}}, {{220},{  8}}, {{ 60},{  8}}, {{188},{  8}}, {{124},{  8}},
{{252},{  8}}, {{  2},{  8}}, {{130},{  8}}, {{ 66},{  8}}, {{194},{  8}},
{{ 34},{  8}}, {{162},{  8}}, {{ 98},{  8}}, {{226},{  8}}, {{ 18},{  8}},
{{146},{  8}}, {{ 82},{  8}}, {{210},{  8}}, {{ 50},{  8}}, {{178},{  8}},
{{114},{  8}}, {{242},{  8}}, {{ 10},{  8}}, {{138},{  8}}, {{ 74},{  8}},
{{202},{  8}}, {{ 42},{  8}}, {{170},{  8}}, {{106},{  8}}, {{234},{  8}},
{{ 26},{  8}}, {{154},{  8}}, {{ 90},{  8}}, {{218},{  8}}, {{ 58},{  8}},
{{186},{  8}}, {{122},{  8}}, {{250},{  8}}, {{  6},{  8}}, {{134},{  8}},
{{ 70},{  8}}, {{198},{  8}}, {{ 38},{  8}}, {{166},{  8}}, {{102},{  8}},
{{230},{  8}}, {{ 22},{  8}}, {{150},{  8}}, {{ 86},{  8}}, {{214},{  8}},
{{ 54},{  8}}, {{182},{  8}}, {{118},{  8}}, {{246},{  8}}, {{ 14},{  8}},
{{142},{  8}}, {{ 78},{  8}}, {{206},{  8}}, {{ 46},{  8}}, {{174},{  8}},
{{110},{  8}}, {{238},{  8}}, {{ 30},{  8}}, {{158},{  8}}, {{ 94},{  8}},
{{222},{  8}}, {{ 62},{  8}}, {{190},{  8}}, {{126},{  8}}, {{254},{  8}},
{{  1},{  8}}, {{129},{  8}}, {{ 65},{  8}}, {{193},{  8}}, {{ 33},{  8}},
{{161},{  8}}, {{ 97},{  8}}, {{225},{  8}}, {{ 17},{  8}}, {{145},{  8}},
{{ 81},{  8}}, {{209},{  8}}, {{ 49},{  8}}, {{177},{  8}}, {{113},{  8}},
{{241},{  8}}, {{  9},{  8}}, {{137},{  8}}, {{ 73},{  8}}, {{201},{  8}},
{{ 41},{  8}}, {{169},{  8}}, {{105},{  8}}, {{233},{  8}}, {{ 25},{  8}},
{{153},{  8}}, {{ 89},{  8}}, {{217},{  8}}, {{ 57},{  8}}, {{185},{  8}},
{{121},{  8}}, {{249},{  8}}, {{  5},{  8}}, {{133},{  8}}, {{ 69},{  8}},
{{197},{  8}}, {{ 37},{  8}}, {{165},{  8}}, {{101},{  8}}, {{229},{  8}},
{{ 21},{  8}}, {{149},{  8}}, {{ 85},{  8}}, {{213},{  8}}, {{ 53},{  8}},
{{181},{  8}}, {{117},{  8}}, {{245},{  8}}, {{ 13},{  8}}, {{141},{  8}},
{{ 77},{  8}}, {{205},{  8}}, {{ 45},{  8}}, {{173},{  8}}, {{109},{  8}},
{{237},{  8}}, {{ 29},{  8}}, {{157},{  8}}, {{ 93},{  8}}, {{221},{  8}},
{{ 61},{  8}}, {{189},{  8}}, {{125},{  8}}, {{253},{  8}}, {{ 19},{  9}},
{{275},{  9}}, {{147},{  9}}, {{403},{  9}}, {{ 83},{  9}}, {{339},{  9}},
{{211},{  9}}, {{467},{  9}}, {{ 51},{  9}}, {{307},{  9}}, {{179},{  9}},
{{435},{  9}}, {{115},{  9}}, {{371},{  9}}, {{243},{  9}}, {{499},{  9}},
{{ 11},{  9}}, {{267},{  9}}, {{139},{  9}}, {{395},{  9}}, {{ 75},{  9}},
{{331},{  9}}, {{203},{  9}}, {{459},{  9}}, {{ 43},{  9}}, {{299},{  9}},
{{171},{  9}}, {{427},{  9}}, {{107},{  9}}, {{363},{  9}}, {{235},{  9}},
{{491},{  9}}, {{ 27},{  9}}, {{283},{  9}}, {{155},{  9}}, {{411},{  9}},
{{ 91},{  9}}, {{347},{  9}}, {{219},{  9}}, {{475},{  9}}, {{ 59},{  9}},
{{315},{  9}}, {{187},{  9}}, {{443},{  9}}, {{123},{  9}}, {{379},{  9}},
{{251},{  9}}, {{507},{  9}}, {{  7},{  9}}, {{263},{  9}}, {{135},{  9}},
{{391},{  9}}, {{ 71},{  9}}, {{327},{  9}}, {{199},{  9}}, {{455},{  9}},
{{ 39},{  9}}, {{295},{  9}}, {{167},{  9}}, {{423},{  9}}, {{103},{  9}},
{{359},{  9}}, {{231},{  9}}, {{487},{  9}}, {{ 23},{  9}}, {{279},{  9}},
{{151},{  9}}, {{407},{  9}}, {{ 87},{  9}}, {{343},{  9}}, {{215},{  9}},
{{471},{  9}}, {{ 55},{  9}}, {{311},{  9}}, {{183},{  9}}, {{439},{  9}},
{{119},{  9}}, {{375},{  9}}, {{247},{  9}}, {{503},{  9}}, {{ 15},{  9}},
{{271},{  9}}, {{143},{  9}}, {{399},{  9}}, {{ 79},{  9}}, {{335},{  9}},
{{207},{  9}}, {{463},{  9}}, {{ 47},{  9}}, {{303},{  9}}, {{175},{  9}},
{{431},{  9}}, {{111},{  9}}, {{367},{  9}}, {{239},{  9}}, {{495},{  9}},
{{ 31},{  9}}, {{287},{  9}}, {{159},{  9}}, {{415},{  9}}, {{ 95},{  9}},
{{351},{  9}}, {{223},{  9}}, {{479},{  9}}, {{ 63},{  9}}, {{319},{  9}},
{{191},{  9}}, {{447},{  9}}, {{127},{  9}}, {{383},{  9}}, {{255},{  9}},
{{511},{  9}}, {{  0},{  7}}, {{ 64},{  7}}, {{ 32},{  7}}, {{ 96},{  7}},
{{ 16},{  7}}, {{ 80},{  7}}, {{ 48},{  7}}, {{112},{  7}}, {{  8},{  7}},
{{ 72},{  7}}, {{ 40},{  7}}, {{104},{  7}}, {{ 24},{  7}}, {{ 88},{  7}},
{{ 56},{  7}}, {{120},{  7}}, {{  4},{  7}}, {{ 68},{  7}}, {{ 36},{  7}},
{{100},{  7}}, {{ 20},{  7}}, {{ 84},{  7}}, {{ 52},{  7}}, {{116},{  7}},
{{  3},{  8}}, {{131},{  8}}, {{ 67},{  8}}, {{195},{  8}}, {{ 35},{  8}},
{{163},{  8}}, {{ 99},{  8}}, {{227},{  8}}
};

extern const ct_data DAT_142e13170[D_CODES];

extern const uch ZLIB_INTERNAL DAT_142e12980[DIST_CODE_LEN];

extern const uch ZLIB_INTERNAL DAT_142e12880[MAX_MATCH-MIN_MATCH+1];

extern const int DAT_142e131f0[LENGTH_CODES];

extern const int DAT_142e13270[D_CODES];

#endif  

struct static_tree_desc_s {
    const ct_data *static_tree;   
    const intf *extra_bits;       
    int     extra_base;           
    int     elems;                
    int     max_length;           
};

extern static_tree_desc  DAT_143847088;

extern static_tree_desc  DAT_1438470a8;

extern static_tree_desc  DAT_1438470c8;

local void tr_static_init (void);
local void init_block     (deflate_state *s);
local void pqdownheap     (deflate_state *s, ct_data *tree, int k);
local void gen_bitlen     (deflate_state *s, tree_desc *desc);
local void gen_codes      (ct_data *tree, int max_code, ushf *bl_count);
local void build_tree     (deflate_state *s, tree_desc *desc);
local void scan_tree      (deflate_state *s, ct_data *tree, int max_code);
local void send_tree      (deflate_state *s, ct_data *tree, int max_code);
local int  build_bl_tree  (deflate_state *s);
local void send_all_trees (deflate_state *s, int lcodes, int dcodes,
                              int blcodes);
local void compress_block (deflate_state *s, ct_data *ltree,
                              ct_data *dtree);
local int  detect_data_type (deflate_state *s);
local unsigned bi_reverse (unsigned value, int length);
local void bi_windup      (deflate_state *s);
void FUN_141b6a3c0       (deflate_state *s);
local void copy_block     (deflate_state *s, charf *buf, unsigned len,
                              int header);

#  define send_code(s, c, tree) send_bits(s, tree[c].Code, tree[c].Len)

#define put_short(s, w) { put_byte(s, (uch)((w) & 0xff)); put_byte(s, (uch)((ush)(w) >> 8)); }

#define send_bits(s, value, length) { int len = length; if (s->bi_valid > (int)Buf_size - len) { int val = value; s->bi_buf |= (ush)val << s->bi_valid; put_short(s, s->bi_buf); s->bi_buf = (ush)val >> (Buf_size - s->bi_valid); s->bi_valid += len - Buf_size; } else { s->bi_buf |= (ush)(value) << s->bi_valid; s->bi_valid += len; } }

inline void tr_static_init()
{
#if defined(GEN_TREES_H) || !defined(STDC)
    static int static_init_done = 0;
    int n;         
    int bits;      
    int length;    
    int code;      
    int dist;      
    ush bl_count[MAX_BITS+1];

    if (static_init_done) return;

#ifdef NO_INIT_GLOBAL_POINTERS
extern DAT_143847088.static_tree;
extern DAT_143847088.extra_bits;
extern DAT_1438470a8.static_tree;
extern DAT_1438470a8.extra_bits;
extern DAT_1438470c8.extra_bits;
#endif

    length = 0;
    for (code = 0; code < LENGTH_CODES-1; code++) {
extern DAT_142e131f0[code];
        for (n = 0; n < (1<<DAT_142e12b80[code]); n++) {
            DAT_142e12880[length++] = (uch)code;
        }
    }
    Assert (length == 256, "tr_static_init: length != 256");
     
    DAT_142e12880[length-1] = (uch)code;

    dist = 0;
    for (code = 0 ; code < 16; code++) {
extern DAT_142e13270[code];
        for (n = 0; n < (1<<DAT_142e12c00[code]); n++) {
            DAT_142e12980[dist++] = (uch)code;
        }
    }
    Assert (dist == 256, "tr_static_init: dist != 256");
    dist >>= 7;  
    for ( ; code < D_CODES; code++) {
extern DAT_142e13270[code];
        for (n = 0; n < (1<<(DAT_142e12c00[code]-7)); n++) {
            DAT_142e12980[256 + dist++] = (uch)code;
        }
    }
    Assert (dist == 256, "tr_static_init: 256+dist != 512");

    for (bits = 0; bits <= MAX_BITS; bits++) bl_count[bits] = 0;
    n = 0;
    while (n <= 143) static_ltree[n++].Len = 8, bl_count[8]++;
    while (n <= 255) static_ltree[n++].Len = 9, bl_count[9]++;
    while (n <= 279) static_ltree[n++].Len = 7, bl_count[7]++;
    while (n <= 287) static_ltree[n++].Len = 8, bl_count[8]++;
     
    gen_codes((ct_data *)static_ltree, L_CODES+1, bl_count);

    for (n = 0; n < D_CODES; n++) {
extern DAT_142e13170[n].Len;
        DAT_142e13170[n].Code = bi_reverse((unsigned)n, 5);
    }
    static_init_done = 1;

#endif  
}

inline void init_block(deflate_state *s)
{
    int n;  

    for (n = 0; n < L_CODES;  n++) s->dyn_ltree[n].Freq = 0;
    for (n = 0; n < D_CODES;  n++) s->dyn_dtree[n].Freq = 0;
    for (n = 0; n < BL_CODES; n++) s->bl_tree[n].Freq = 0;

    s->dyn_ltree[END_BLOCK].Freq = 1;
    s->opt_len = s->static_len = 0L;
    s->last_lit = s->matches = 0;
}

#define SMALLEST 1

#define pqremove(s, tree, top) { top = s->heap[SMALLEST]; s->heap[SMALLEST] = s->heap[s->heap_len--]; pqdownheap(s, tree, SMALLEST); }

#define smaller(tree, n, m, depth) (tree[n].Freq < tree[m].Freq || (tree[n].Freq == tree[m].Freq && depth[n] <= depth[m]))

inline void pqdownheap(deflate_state *s, ct_data *tree, int k)
{
    int v = s->heap[k];
    int j = k << 1;   
    while (j <= s->heap_len) {
         
        if (j < s->heap_len &&
            smaller(tree, s->heap[j+1], s->heap[j], s->depth)) {
            j++;
        }
         
        if (smaller(tree, v, s->heap[j], s->depth)) break;

        s->heap[k] = s->heap[j];  k = j;

        j <<= 1;
    }
    s->heap[k] = v;
}

inline void gen_bitlen(deflate_state *s, tree_desc *desc)
{
    ct_data *tree        = desc->dyn_tree;
    int max_code         = desc->max_code;
    const ct_data *stree = desc->stat_desc->static_tree;
    const intf *extra    = desc->stat_desc->extra_bits;
    int base             = desc->stat_desc->extra_base;
    int max_length       = desc->stat_desc->max_length;
    int h;               
    int n, m;            
    int bits;            
    int xbits;           
    ush f;               
    int overflow = 0;    

    for (bits = 0; bits <= MAX_BITS; bits++) s->bl_count[bits] = 0;

    tree[s->heap[s->heap_max]].Len = 0;  

    for (h = s->heap_max+1; h < HEAP_SIZE; h++) {
        n = s->heap[h];
        bits = tree[tree[n].Dad].Len + 1;
        if (bits > max_length) bits = max_length, overflow++;
        tree[n].Len = (ush)bits;

        if (n > max_code) continue;  

        s->bl_count[bits]++;
        xbits = 0;
        if (n >= base) xbits = extra[n-base];
        f = tree[n].Freq;
        s->opt_len += (ulg)f * (bits + xbits);
        if (stree) s->static_len += (ulg)f * (stree[n].Len + xbits);
    }
    if (overflow == 0) return;

    Trace((stderr,"\nbit length overflow\n"));

    do {
        bits = max_length-1;
        while (s->bl_count[bits] == 0) bits--;
        s->bl_count[bits]--;       
        s->bl_count[bits+1] += 2;  
        s->bl_count[max_length]--;
         
        overflow -= 2;
    } while (overflow > 0);

    for (bits = max_length; bits != 0; bits--) {
        n = s->bl_count[bits];
        while (n != 0) {
            m = s->heap[--h];
            if (m > max_code) continue;
            if ((unsigned) tree[m].Len != (unsigned) bits) {
                Trace((stderr,"code %d bits %d->%d\n", m, tree[m].Len, bits));
                s->opt_len += ((long)bits - (long)tree[m].Len)
                              *(long)tree[m].Freq;
                tree[m].Len = (ush)bits;
            }
            n--;
        }
    }
}

inline void gen_codes(ct_data *tree, int max_code, ushf *bl_count)
{
    ush next_code[MAX_BITS+1];  
    ush code = 0;               
    int bits;                   
    int n;                      

    for (bits = 1; bits <= MAX_BITS; bits++) {
        next_code[bits] = code = (code + bl_count[bits-1]) << 1;
    }
     
    Assert (code + bl_count[MAX_BITS]-1 == (1<<MAX_BITS)-1,
            "inconsistent bit counts");
    Tracev((stderr,"\ngen_codes: max_code %d ", max_code));

    for (n = 0;  n <= max_code; n++) {
        int len = tree[n].Len;
        if (len == 0) continue;
         
        tree[n].Code = bi_reverse(next_code[len]++, len);

        Tracecv(tree != static_ltree, (stderr,"\nn %3d %c l %2d c %4x (%x) ",
             n, (isgraph(n) ? n : ' '), len, tree[n].Code, next_code[len]-1));
    }
}

inline void build_tree(deflate_state *s, tree_desc *desc)
{
    ct_data *tree         = desc->dyn_tree;
    const ct_data *stree  = desc->stat_desc->static_tree;
    int elems             = desc->stat_desc->elems;
    int n, m;           
    int max_code = -1;  
    int node;           

    s->heap_len = 0, s->heap_max = HEAP_SIZE;

    for (n = 0; n < elems; n++) {
        if (tree[n].Freq != 0) {
            s->heap[++(s->heap_len)] = max_code = n;
            s->depth[n] = 0;
        } else {
            tree[n].Len = 0;
        }
    }

    while (s->heap_len < 2) {
        node = s->heap[++(s->heap_len)] = (max_code < 2 ? ++max_code : 0);
        tree[node].Freq = 1;
        s->depth[node] = 0;
        s->opt_len--; if (stree) s->static_len -= stree[node].Len;
         
    }
    desc->max_code = max_code;

    for (n = s->heap_len/2; n >= 1; n--) pqdownheap(s, tree, n);

    node = elems;               
    do {
        pqremove(s, tree, n);   
        m = s->heap[SMALLEST];  

        s->heap[--(s->heap_max)] = n;  
        s->heap[--(s->heap_max)] = m;

        tree[node].Freq = tree[n].Freq + tree[m].Freq;
        s->depth[node] = (uch)((s->depth[n] >= s->depth[m] ?
                                (int)s->depth[n] : (int)s->depth[m]) + 1);
        tree[n].Dad = tree[m].Dad = (ush)node;
#ifdef DUMP_BL_TREE
        if (tree == s->bl_tree) {
            fprintf(stderr,"\nnode %d(%d), sons %d(%d) %d(%d)",
                    node, tree[node].Freq, n, tree[n].Freq, m, tree[m].Freq);
        }
#endif
         
        s->heap[SMALLEST] = node++;
        pqdownheap(s, tree, SMALLEST);

    } while (s->heap_len >= 2);

    s->heap[--(s->heap_max)] = s->heap[SMALLEST];

    gen_bitlen(s, (tree_desc *)desc);

    gen_codes ((ct_data *)tree, max_code, s->bl_count);
}

inline void scan_tree(deflate_state *s, ct_data *tree, int max_code)
{
    int n;                      
    int prevlen = -1;           
    int curlen;                 
    int nextlen = tree[0].Len;  
    int count = 0;              
    int max_count = 7;          
    int min_count = 4;          

    if (nextlen == 0) max_count = 138, min_count = 3;
    tree[max_code+1].Len = (ush)0xffff;  

    for (n = 0; n <= max_code; n++) {
        curlen = nextlen; nextlen = tree[n+1].Len;
        if (++count < max_count && curlen == nextlen) {
            continue;
        } else if (count < min_count) {
            s->bl_tree[curlen].Freq += count;
        } else if (curlen != 0) {
            if (curlen != prevlen) s->bl_tree[curlen].Freq++;
            s->bl_tree[REP_3_6].Freq++;
        } else if (count <= 10) {
            s->bl_tree[REPZ_3_10].Freq++;
        } else {
            s->bl_tree[REPZ_11_138].Freq++;
        }
        count = 0; prevlen = curlen;
        if (nextlen == 0) {
            max_count = 138, min_count = 3;
        } else if (curlen == nextlen) {
            max_count = 6, min_count = 3;
        } else {
            max_count = 7, min_count = 4;
        }
    }
}

inline void send_tree(deflate_state *s, ct_data *tree, int max_code)
{
    int n;                      
    int prevlen = -1;           
    int curlen;                 
    int nextlen = tree[0].Len;  
    int count = 0;              
    int max_count = 7;          
    int min_count = 4;          

    if (nextlen == 0) max_count = 138, min_count = 3;

    for (n = 0; n <= max_code; n++) {
        curlen = nextlen; nextlen = tree[n+1].Len;
        if (++count < max_count && curlen == nextlen) {
            continue;
        } else if (count < min_count) {
            do { send_code(s, curlen, s->bl_tree); } while (--count != 0);

        } else if (curlen != 0) {
            if (curlen != prevlen) {
                send_code(s, curlen, s->bl_tree); count--;
            }
            Assert(count >= 3 && count <= 6, " 3_6?");
            send_code(s, REP_3_6, s->bl_tree); send_bits(s, count-3, 2);

        } else if (count <= 10) {
            send_code(s, REPZ_3_10, s->bl_tree); send_bits(s, count-3, 3);

        } else {
            send_code(s, REPZ_11_138, s->bl_tree); send_bits(s, count-11, 7);
        }
        count = 0; prevlen = curlen;
        if (nextlen == 0) {
            max_count = 138, min_count = 3;
        } else if (curlen == nextlen) {
            max_count = 6, min_count = 3;
        } else {
            max_count = 7, min_count = 4;
        }
    }
}

inline int build_bl_tree(deflate_state *s)
{
    int max_blindex;   

    scan_tree(s, (ct_data *)s->dyn_ltree, s->l_desc.max_code);
    scan_tree(s, (ct_data *)s->dyn_dtree, s->d_desc.max_code);

    build_tree(s, (tree_desc *)(&(s->bl_desc)));

    for (max_blindex = BL_CODES-1; max_blindex >= 3; max_blindex--) {
        if (s->bl_tree[DAT_142e12cd0[max_blindex]].Len != 0) break;
    }
     
    s->opt_len += 3*(max_blindex+1) + 5+5+4;
    Tracev((stderr, "\ndyn trees: dyn %ld, stat %ld",
            s->opt_len, s->static_len));

    return max_blindex;
}

inline void send_all_trees(deflate_state *s, int lcodes, int dcodes, int blcodes)
{
    int rank;                     

    Assert (lcodes >= 257 && dcodes >= 1 && blcodes >= 4, "not enough codes");
    Assert (lcodes <= L_CODES && dcodes <= D_CODES && blcodes <= BL_CODES,
            "too many codes");
    Tracev((stderr, "\nbl counts: "));
    send_bits(s, lcodes-257, 5);  
    send_bits(s, dcodes-1,   5);
    send_bits(s, blcodes-4,  4);  
    for (rank = 0; rank < blcodes; rank++) {
        Tracev((stderr, "\nbl code %2d ", DAT_142e12cd0[rank]));
        send_bits(s, s->bl_tree[DAT_142e12cd0[rank]].Len, 3);
    }
    Tracev((stderr, "\nbl tree: sent %ld", s->bits_sent));

    send_tree(s, (ct_data *)s->dyn_ltree, lcodes-1);  
    Tracev((stderr, "\nlit tree: sent %ld", s->bits_sent));

    send_tree(s, (ct_data *)s->dyn_dtree, dcodes-1);  
    Tracev((stderr, "\ndist tree: sent %ld", s->bits_sent));
}

void ZLIB_INTERNAL _tr_align(deflate_state *s)

{
    send_bits(s, STATIC_TREES<<1, 3);
    send_code(s, END_BLOCK, static_ltree);
    FUN_141b6a3c0(s);
}

inline void compress_block(deflate_state *s, ct_data *ltree, ct_data *dtree)
{
    unsigned dist;       
    int lc;              
    unsigned lx = 0;     
    unsigned code;       
    int extra;           

    if (s->last_lit != 0) do {
        dist = s->d_buf[lx];
        lc = s->l_buf[lx++];
        if (dist == 0) {
            send_code(s, lc, ltree);  
            Tracecv(isgraph(lc), (stderr," '%c' ", lc));
        } else {
             
            code = DAT_142e12880[lc];
            send_code(s, code+LITERALS+1, ltree);  
            extra = DAT_142e12b80[code];
            if (extra != 0) {
                lc -= DAT_142e131f0[code];
                send_bits(s, lc, extra);        
            }
            dist--;  
            code = d_code(dist);
            Assert (code < D_CODES, "bad d_code");

            send_code(s, code, dtree);        
            extra = DAT_142e12c00[code];
            if (extra != 0) {
                dist -= DAT_142e13270[code];
                send_bits(s, dist, extra);    
            }
        }  

        Assert((uInt)(s->pending) < s->lit_bufsize + 2*lx,
               "pendingBuf overflow");

    } while (lx < s->last_lit);

    send_code(s, END_BLOCK, ltree);
}

inline int detect_data_type(deflate_state *s)
{
     
    unsigned long black_mask = 0xf3ffc07fUL;
    int n;

    for (n = 0; n <= 31; n++, black_mask >>= 1)
        if ((black_mask & 1) && (s->dyn_ltree[n].Freq != 0))
            return Z_BINARY;

    if (s->dyn_ltree[9].Freq != 0 || s->dyn_ltree[10].Freq != 0
            || s->dyn_ltree[13].Freq != 0)
        return Z_TEXT;
    for (n = 32; n < LITERALS; n++)
        if (s->dyn_ltree[n].Freq != 0)
            return Z_TEXT;

    return Z_BINARY;
}

inline unsigned bi_reverse(unsigned code, int len)
{
    register unsigned res = 0;
    do {
        res |= code & 1;
        code >>= 1, res <<= 1;
    } while (--len > 0);
    return res >> 1;
}

inline void bi_windup(deflate_state *s)
{
    if (s->bi_valid > 8) {
        put_short(s, s->bi_buf);
    } else if (s->bi_valid > 0) {
        put_byte(s, (Byte)s->bi_buf);
    }
    s->bi_buf = 0;
    s->bi_valid = 0;
}

inline void copy_block(deflate_state *s, charf *buf, unsigned len, int header)
{
    bi_windup(s);         

    if (header) {
        put_short(s, (ush)len);
        put_short(s, (ush)~len);
    }
    while (len--) {
        put_byte(s, *buf++);
    }
}
}   // namespace f4m_141b69e60
#pragma pop_macro("Assert")
#pragma pop_macro("BL_CODES")
#pragma pop_macro("BUSY_STATE")
#pragma pop_macro("Buf_size")
#pragma pop_macro("Bytef")
#pragma pop_macro("COMMENT_STATE")
#pragma pop_macro("Code")
#pragma pop_macro("DEFLATE_H")
#pragma pop_macro("DEF_MEM_LEVEL")
#pragma pop_macro("DEF_WBITS")
#pragma pop_macro("DIST_CODE_LEN")
#pragma pop_macro("DYN_TREES")
#pragma pop_macro("D_CODES")
#pragma pop_macro("Dad")
#pragma pop_macro("END_BLOCK")
#pragma pop_macro("ERR_MSG")
#pragma pop_macro("ERR_RETURN")
#pragma pop_macro("EXTRA_STATE")
#pragma pop_macro("FAR")
#pragma pop_macro("FINISH_STATE")
#pragma pop_macro("F_OPEN")
#pragma pop_macro("Freq")
#pragma pop_macro("GZIP")
#pragma pop_macro("HAVE_MEMCPY")
#pragma pop_macro("HCRC_STATE")
#pragma pop_macro("HEAP_SIZE")
#pragma pop_macro("INIT_STATE")
#pragma pop_macro("LENGTH_CODES")
#pragma pop_macro("LITERALS")
#pragma pop_macro("L_CODES")
#pragma pop_macro("Len")
#pragma pop_macro("MAXSEG_64K")
#pragma pop_macro("MAX_BITS")
#pragma pop_macro("MAX_BL_BITS")
#pragma pop_macro("MAX_DIST")
#pragma pop_macro("MAX_MATCH")
#pragma pop_macro("MAX_MEM_LEVEL")
#pragma pop_macro("MAX_WBITS")
#pragma pop_macro("MIN_LOOKAHEAD")
#pragma pop_macro("MIN_MATCH")
#pragma pop_macro("MSDOS")
#pragma pop_macro("NAME_STATE")
#pragma pop_macro("NO_DUMMY_DECL")
#pragma pop_macro("NO_MEMCPY")
#pragma pop_macro("OS2")
#pragma pop_macro("OS_CODE")
#pragma pop_macro("PRESET_DICT")
#pragma pop_macro("REPZ_11_138")
#pragma pop_macro("REPZ_3_10")
#pragma pop_macro("REP_3_6")
#pragma pop_macro("SEEK_CUR")
#pragma pop_macro("SEEK_END")
#pragma pop_macro("SEEK_SET")
#pragma pop_macro("SMALLEST")
#pragma pop_macro("SMALL_MEDIUM")
#pragma pop_macro("STATIC_TREES")
#pragma pop_macro("STDC")
#pragma pop_macro("STDC99")
#pragma pop_macro("STORED_BLOCK")
#pragma pop_macro("SYS16BIT")
#pragma pop_macro("TRY_FREE")
#pragma pop_macro("Trace")
#pragma pop_macro("Tracec")
#pragma pop_macro("Tracecv")
#pragma pop_macro("Tracev")
#pragma pop_macro("Tracevv")
#pragma pop_macro("UNALIGNED_OK")
#pragma pop_macro("WIN32")
#pragma pop_macro("WINDOWS")
#pragma pop_macro("WIN_INIT")
#pragma pop_macro("ZALLOC")
#pragma pop_macro("ZCONF_H")
#pragma pop_macro("ZEXPORT")
#pragma pop_macro("ZEXPORTVA")
#pragma pop_macro("ZEXTERN")
#pragma pop_macro("ZFREE")
#pragma pop_macro("ZLIB_H")
#pragma pop_macro("ZLIB_INTERNAL")
#pragma pop_macro("ZLIB_VERNUM")
#pragma pop_macro("ZLIB_VERSION")
#pragma pop_macro("ZLIB_VER_MAJOR")
#pragma pop_macro("ZLIB_VER_MINOR")
#pragma pop_macro("ZLIB_VER_REVISION")
#pragma pop_macro("ZLIB_VER_SUBREVISION")
#pragma pop_macro("ZSWAP32")
#pragma pop_macro("ZUTIL_H")
#pragma pop_macro("Z_ARG")
#pragma pop_macro("Z_ASCII")
#pragma pop_macro("Z_BEST_COMPRESSION")
#pragma pop_macro("Z_BEST_SPEED")
#pragma pop_macro("Z_BINARY")
#pragma pop_macro("Z_BLOCK")
#pragma pop_macro("Z_BUF_ERROR")
#pragma pop_macro("Z_DATA_ERROR")
#pragma pop_macro("Z_DEFAULT_COMPRESSION")
#pragma pop_macro("Z_DEFAULT_STRATEGY")
#pragma pop_macro("Z_DEFLATED")
#pragma pop_macro("Z_ERRNO")
#pragma pop_macro("Z_FILTERED")
#pragma pop_macro("Z_FINISH")
#pragma pop_macro("Z_FIXED")
#pragma pop_macro("Z_FULL_FLUSH")
#pragma pop_macro("Z_HAVE_STDARG_H")
#pragma pop_macro("Z_HAVE_UNISTD_H")
#pragma pop_macro("Z_HUFFMAN_ONLY")
#pragma pop_macro("Z_LARGE64")
#pragma pop_macro("Z_LFS64")
#pragma pop_macro("Z_MEM_ERROR")
#pragma pop_macro("Z_NEED_DICT")
#pragma pop_macro("Z_NO_COMPRESSION")
#pragma pop_macro("Z_NO_FLUSH")
#pragma pop_macro("Z_NULL")
#pragma pop_macro("Z_OK")
#pragma pop_macro("Z_PARTIAL_FLUSH")
#pragma pop_macro("Z_RLE")
#pragma pop_macro("Z_STREAM_END")
#pragma pop_macro("Z_STREAM_ERROR")
#pragma pop_macro("Z_SYNC_FLUSH")
#pragma pop_macro("Z_TEXT")
#pragma pop_macro("Z_TREES")
#pragma pop_macro("Z_U4")
#pragma pop_macro("Z_UNKNOWN")
#pragma pop_macro("Z_VERSION_ERROR")
#pragma pop_macro("Z_WANT64")
#pragma pop_macro("_PTRDIFF_T_DEFINED")
#pragma pop_macro("_tr_tally_dist")
#pragma pop_macro("_tr_tally_lit")
#pragma pop_macro("adler32_combine")
#pragma pop_macro("const")
#pragma pop_macro("crc32_combine")
#pragma pop_macro("d_code")
#pragma pop_macro("deflateInit")
#pragma pop_macro("deflateInit2")
#pragma pop_macro("fdopen")
#pragma pop_macro("gzgetc")
#pragma pop_macro("gzoffset")
#pragma pop_macro("gzopen")
#pragma pop_macro("gzseek")
#pragma pop_macro("gztell")
#pragma pop_macro("inflateBackInit")
#pragma pop_macro("inflateInit")
#pragma pop_macro("inflateInit2")
#pragma pop_macro("local")
#pragma pop_macro("max_insert_length")
#pragma pop_macro("pqremove")
#pragma pop_macro("put_byte")
#pragma pop_macro("put_short")
#pragma pop_macro("send_bits")
#pragma pop_macro("send_code")
#pragma pop_macro("smaller")
#pragma pop_macro("z_adler32_combine")
#pragma pop_macro("z_const")
#pragma pop_macro("z_crc32_combine")
#pragma pop_macro("z_gzgetc")
#pragma pop_macro("z_gzoffset")
#pragma pop_macro("z_gzopen")
#pragma pop_macro("z_gzseek")
#pragma pop_macro("z_gztell")
#pragma pop_macro("z_off64_t")
#pragma pop_macro("z_off_t")
#pragma pop_macro("zlib_version")
#pragma pop_macro("zmemcmp")
#pragma pop_macro("zmemcpy")
#pragma pop_macro("zmemzero")

// @f4 0x141b69f80
namespace f4m_141b69f80 {
void FUN_141b6a3c0();

void FUN_141b69f80(void)
{
    FUN_141b6a3c0();
    return;
}
}   // namespace f4m_141b69f80

// @f4 0x141b69f90
#pragma push_macro("BL_CODES")
#pragma push_macro("Buf_size")
#pragma push_macro("Code")
#pragma push_macro("DYN_TREES")
#pragma push_macro("D_CODES")
#pragma push_macro("Dad")
#pragma push_macro("END_BLOCK")
#pragma push_macro("Freq")
#pragma push_macro("HEAP_SIZE")
#pragma push_macro("LENGTH_CODES")
#pragma push_macro("LITERALS")
#pragma push_macro("L_CODES")
#pragma push_macro("Len")
#pragma push_macro("MAX_BITS")
#pragma push_macro("STATIC_TREES")
#pragma push_macro("Z_FIXED")
#pragma push_macro("Z_UNKNOWN")
#pragma push_macro("put_byte")
#pragma push_macro("put_short")
#pragma push_macro("send_bits")
namespace f4m_141b69f90 {
// src: zlib 1.2.7 trees.c (zlib licence)
/* trees.c -- output deflated data using Huffman coding
 * Copyright (C) 1995-2012 Jean-loup Gailly
 * detect_data_type() function provided freely by Cosmin Truta, 2006
 * For conditions of distribution and use, see copyright notice in zlib.h
 * (zlib licence: this software is provided 'as-is', without any express or implied warranty;
 *  the origin must not be misrepresented; altered versions must be plainly marked; the notice may not be removed.)
 */

typedef unsigned char uch;
typedef unsigned short ush;
typedef unsigned long ulg;
typedef unsigned char Byte;
typedef unsigned int uInt;
typedef unsigned long uLong;
typedef Byte Bytef;
typedef uch uchf;
typedef ush ushf;
typedef char charf;
typedef void* voidpf;
typedef voidpf (*alloc_func)(voidpf opaque, uInt items, uInt size);
typedef void (*free_func)(voidpf opaque, voidpf address);

struct internal_state;

typedef struct z_stream_s {
    const Bytef *next_in;
    uInt     avail_in;
    uLong    total_in;
    Bytef    *next_out;
    uInt     avail_out;
    uLong    total_out;
    const char *msg;
    struct internal_state *state;
    alloc_func zalloc;
    free_func  zfree;
    voidpf     opaque;
    int     data_type;
    uLong   adler;
    uLong   reserved;
} z_stream;

typedef z_stream *z_streamp;

typedef struct gz_header_s {
    int     text;
    uLong   time;
    int     xflags;
    int     os;
    Bytef   *extra;
    uInt    extra_len;
    uInt    extra_max;
    Bytef   *name;
    uInt    name_max;
    Bytef   *comment;
    uInt    comm_max;
    int     hcrc;
    int     done;
} gz_header;

typedef gz_header *gz_headerp;

#define Z_FIXED               4
#define Z_UNKNOWN  2
#define STATIC_TREES 1
#define DYN_TREES    2

#define LENGTH_CODES 29
#define LITERALS  256
#define L_CODES (LITERALS+1+LENGTH_CODES)
#define D_CODES   30
#define BL_CODES  19
#define HEAP_SIZE (2*L_CODES+1)
#define MAX_BITS 15
#define Buf_size 16
#define END_BLOCK 256

typedef struct ct_data_s {
    union {
        ush  freq;
        ush  code;
    } fc;
    union {
        ush  dad;
        ush  len;
    } dl;
} ct_data;

#define Freq fc.freq
#define Code fc.code
#define Dad  dl.dad
#define Len  dl.len

typedef struct static_tree_desc_s  static_tree_desc;

typedef struct tree_desc_s {
    ct_data *dyn_tree;
    int     max_code;
    static_tree_desc *stat_desc;
} tree_desc;

typedef ush Pos;
typedef Pos Posf;
typedef unsigned IPos;

typedef struct internal_state {
    z_streamp strm;
    int   status;
    Bytef *pending_buf;
    ulg   pending_buf_size;
    Bytef *pending_out;
    uInt   pending;
    int   wrap;
    gz_headerp  gzhead;
    uInt   gzindex;
    Byte  method;
    int   last_flush;

    uInt  w_size;
    uInt  w_bits;
    uInt  w_mask;

    Bytef *window;
    ulg window_size;

    Posf *prev;
    Posf *head;

    uInt  ins_h;
    uInt  hash_size;
    uInt  hash_bits;
    uInt  hash_mask;

    uInt  hash_shift;

    long block_start;

    uInt match_length;
    IPos prev_match;
    int match_available;
    uInt strstart;
    uInt match_start;
    uInt lookahead;

    uInt prev_length;
    uInt max_chain_length;
    uInt max_lazy_match;

    int level;
    int strategy;

    uInt good_match;

    int nice_match;

    struct ct_data_s dyn_ltree[HEAP_SIZE];
    struct ct_data_s dyn_dtree[2*D_CODES+1];
    struct ct_data_s bl_tree[2*BL_CODES+1];

    struct tree_desc_s l_desc;
    struct tree_desc_s d_desc;
    struct tree_desc_s bl_desc;

    ush bl_count[MAX_BITS+1];

    int heap[2*L_CODES+1];
    int heap_len;
    int heap_max;

    uch depth[2*L_CODES+1];

    uchf *l_buf;

    uInt  lit_bufsize;

    uInt last_lit;

    ushf *d_buf;

    ulg opt_len;
    ulg static_len;
    uInt matches;
    uInt insert;

    ush bi_buf;
    int bi_valid;

    ulg high_water;

} deflate_state;

#define put_byte(s, c) {s->pending_buf[s->pending++] = (c);}
#define put_short(s, w) { put_byte(s, (uch)((w) & 0xff)); put_byte(s, (uch)((ush)(w) >> 8)); }
#define send_bits(s, value, length) { int len = length; if (s->bi_valid > (int)Buf_size - len) { int val = value; s->bi_buf |= (ush)val << s->bi_valid; put_short(s, s->bi_buf); s->bi_buf = (ush)val >> (Buf_size - s->bi_valid); s->bi_valid += len - Buf_size; } else { s->bi_buf |= (ush)(value) << s->bi_valid; s->bi_valid += len; } }

extern "C" {
extern ct_data DAT_142e12cf0[L_CODES+2];
extern ct_data DAT_142e13170[D_CODES];
void FUN_141b6a280(deflate_state *s, charf *buf, ulg stored_len, int last);
}
static inline int detect_data_type(deflate_state *s);
void build_tree(deflate_state *s, tree_desc *desc);
int build_bl_tree(deflate_state *s);
void compress_block(deflate_state *s, ct_data *ltree, ct_data *dtree);
void send_all_trees(deflate_state *s, int lcodes, int dcodes, int blcodes);
void init_block(deflate_state *s);

// src: zlib 1.2.7 trees.c, _tr_flush_block
void _tr_flush_block(deflate_state *s, charf *buf, ulg stored_len, int last)
{
    ulg opt_lenb, static_lenb;
    int max_blindex = 0;

    if (s->level > 0) {

        if (s->strm->data_type == Z_UNKNOWN)
            s->strm->data_type = detect_data_type(s);

        build_tree(s, (tree_desc *)(&(s->l_desc)));

        build_tree(s, (tree_desc *)(&(s->d_desc)));

        max_blindex = build_bl_tree(s);

        opt_lenb = (s->opt_len+3+7)>>3;
        static_lenb = (s->static_len+3+7)>>3;

        if (static_lenb <= opt_lenb) opt_lenb = static_lenb;

    } else {
        opt_lenb = static_lenb = stored_len + 5;
    }

    if (stored_len+4 <= opt_lenb && buf != (char*)0) {
        FUN_141b6a280(s, buf, stored_len, last);

    } else if (s->strategy == Z_FIXED || static_lenb == opt_lenb) {
        send_bits(s, (STATIC_TREES<<1)+last, 3);
        compress_block(s, (ct_data *)DAT_142e12cf0, (ct_data *)DAT_142e13170);
    } else {
        send_bits(s, (DYN_TREES<<1)+last, 3);
        send_all_trees(s, s->l_desc.max_code+1, s->d_desc.max_code+1,
                       max_blindex+1);
        compress_block(s, (ct_data *)s->dyn_ltree, (ct_data *)s->dyn_dtree);
    }
    init_block(s);

    if (last) {
        if (s->bi_valid > 8) {
            put_short(s, s->bi_buf);
        } else if (s->bi_valid > 0) {
            put_byte(s, (Byte)s->bi_buf);
        }
        s->bi_buf = 0;
        s->bi_valid = 0;
    }
}

// src: zlib 1.2.7 trees.c, detect_data_type
static inline int detect_data_type(deflate_state *s)
{
    unsigned long black_mask = 0xf3ffc07fUL;
    int n;

    for (n = 0; n <= 31; n++, black_mask >>= 1)
        if ((black_mask & 1) && (s->dyn_ltree[n].Freq != 0))
            return 0;

    if (s->dyn_ltree[9].Freq != 0 || s->dyn_ltree[10].Freq != 0
            || s->dyn_ltree[13].Freq != 0)
        return 1;
    for (n = 32; n < LITERALS; n++)
        if (s->dyn_ltree[n].Freq != 0)
            return 1;

    return 0;
}
}   // namespace f4m_141b69f90
#pragma pop_macro("BL_CODES")
#pragma pop_macro("Buf_size")
#pragma pop_macro("Code")
#pragma pop_macro("DYN_TREES")
#pragma pop_macro("D_CODES")
#pragma pop_macro("Dad")
#pragma pop_macro("END_BLOCK")
#pragma pop_macro("Freq")
#pragma pop_macro("HEAP_SIZE")
#pragma pop_macro("LENGTH_CODES")
#pragma pop_macro("LITERALS")
#pragma pop_macro("L_CODES")
#pragma pop_macro("Len")
#pragma pop_macro("MAX_BITS")
#pragma pop_macro("STATIC_TREES")
#pragma pop_macro("Z_FIXED")
#pragma pop_macro("Z_UNKNOWN")
#pragma pop_macro("put_byte")
#pragma pop_macro("put_short")
#pragma pop_macro("send_bits")
