/* ZEDA - Elementary Data and Algorithms
 * Copyright (C) 1998 Tomomichi Sugihara (Zhidao)
 */
/*! \file zeda_binfile.h
 * \brief binary data file manipulation.
 * \author Zhidao
 */

#ifndef __ZEDA_BINFILE_H__
#define __ZEDA_BINFILE_H__

#include <zeda/zeda_bit.h>

/*! binary file operations are not available in the kernel space */
#ifndef __KERNEL__

__BEGIN_DECLS

/*! \brief endian-conversion-friendly I/O functions.
 *
 * fread_<type>() and fwrite_<type>() read and write a value of <type> from and to a file \a fp as it is,
 * where <type> is int8, int16, int32, int64, byte, word, dword, ubyte, uword, udword, float or double.
 * fread_<type>_rev() and fwrite_<type>_rev() read and write a value with the byte order reversed.
 * The readers store the value read to \a val, which is not modified if they fail.
 * \return
 * They return the number of values read or written, namely, 1 if they succeed, or 0 otherwise.
 */

#define ZEDA_BINFILE_DEF_FREAD_PROTOTYPE( bit ) \
  size_t fread_int##bit(FILE *fp, int##bit##_t *val)
#define ZEDA_BINFILE_DEF_FREAD_REV_PROTOTYPE( bit ) \
  size_t fread_int##bit##_rev(FILE *fp, int##bit##_t *val)
#define ZEDA_BINFILE_DEF_FWRITE_PROTOTYPE( bit ) \
  size_t fwrite_int##bit(FILE *fp, int##bit##_t *val)
#define ZEDA_BINFILE_DEF_FWRITE_REV_PROTOTYPE( bit ) \
  size_t fwrite_int##bit##_rev(FILE *fp, int##bit##_t *val)

__ZEDA_EXPORT ZEDA_BINFILE_DEF_FREAD_PROTOTYPE(       8 );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FWRITE_PROTOTYPE(      8 );

__ZEDA_EXPORT ZEDA_BINFILE_DEF_FREAD_PROTOTYPE(      16 );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FREAD_REV_PROTOTYPE(  16 );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FWRITE_PROTOTYPE(     16 );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FWRITE_REV_PROTOTYPE( 16 );

__ZEDA_EXPORT ZEDA_BINFILE_DEF_FREAD_PROTOTYPE(      32 );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FREAD_REV_PROTOTYPE(  32 );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FWRITE_PROTOTYPE(     32 );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FWRITE_REV_PROTOTYPE( 32 );

__ZEDA_EXPORT ZEDA_BINFILE_DEF_FREAD_PROTOTYPE(      64 );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FREAD_REV_PROTOTYPE(  64 );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FWRITE_PROTOTYPE(     64 );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FWRITE_REV_PROTOTYPE( 64 );

#define ZEDA_BINFILE_DEF_FREAD_TYPE_PROTOTYPE( type ) \
  size_t fread_##type(FILE *fp, type *val)
#define ZEDA_BINFILE_DEF_FREAD_REV_TYPE_PROTOTYPE( type ) \
  size_t fread_##type##_rev(FILE *fp, type *val)
#define ZEDA_BINFILE_DEF_FWRITE_TYPE_PROTOTYPE( type ) \
  size_t fwrite_##type(FILE *fp, type val)
#define ZEDA_BINFILE_DEF_FWRITE_REV_TYPE_PROTOTYPE( type ) \
  size_t fwrite_##type##_rev(FILE *fp, type val)

__ZEDA_EXPORT ZEDA_BINFILE_DEF_FREAD_TYPE_PROTOTYPE(      byte );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FWRITE_TYPE_PROTOTYPE(     byte );

__ZEDA_EXPORT ZEDA_BINFILE_DEF_FREAD_TYPE_PROTOTYPE(      word );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FREAD_REV_TYPE_PROTOTYPE(  word );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FWRITE_TYPE_PROTOTYPE(     word );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FWRITE_REV_TYPE_PROTOTYPE( word );

__ZEDA_EXPORT ZEDA_BINFILE_DEF_FREAD_TYPE_PROTOTYPE(      dword );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FREAD_REV_TYPE_PROTOTYPE(  dword );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FWRITE_TYPE_PROTOTYPE(     dword );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FWRITE_REV_TYPE_PROTOTYPE( dword );

__ZEDA_EXPORT ZEDA_BINFILE_DEF_FREAD_TYPE_PROTOTYPE(      ubyte );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FWRITE_TYPE_PROTOTYPE(     ubyte );

__ZEDA_EXPORT ZEDA_BINFILE_DEF_FREAD_TYPE_PROTOTYPE(      uword );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FREAD_REV_TYPE_PROTOTYPE(  uword );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FWRITE_TYPE_PROTOTYPE(     uword );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FWRITE_REV_TYPE_PROTOTYPE( uword );

__ZEDA_EXPORT ZEDA_BINFILE_DEF_FREAD_TYPE_PROTOTYPE(      udword );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FREAD_REV_TYPE_PROTOTYPE(  udword );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FWRITE_TYPE_PROTOTYPE(     udword );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FWRITE_REV_TYPE_PROTOTYPE( udword );

__ZEDA_EXPORT ZEDA_BINFILE_DEF_FREAD_TYPE_PROTOTYPE(      float );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FREAD_REV_TYPE_PROTOTYPE(  float );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FWRITE_TYPE_PROTOTYPE(     float );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FWRITE_REV_TYPE_PROTOTYPE( float );

__ZEDA_EXPORT ZEDA_BINFILE_DEF_FREAD_TYPE_PROTOTYPE(      double );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FREAD_REV_TYPE_PROTOTYPE(  double );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FWRITE_TYPE_PROTOTYPE(     double );
__ZEDA_EXPORT ZEDA_BINFILE_DEF_FWRITE_REV_TYPE_PROTOTYPE( double );

__END_DECLS

/* binary-file manipulator */

#define ZBINFILE_CURRENT_VERSION 0x00000001

#define ZBINFILE_ID "ZBD "
#define ZBINFILE_ENDIAN_CHECKER 0xaabbccdd

#define Z_ENDIAN_LITTLE  1234
#define Z_ENDIAN_BIG     4321
#define Z_ENDIAN_UNKNOWN 9999

ZDEF_STRUCT( __ZEDA_CLASS_EXPORT, zBinFile ){
  int16_t version;      /*!< ZBD file version */
  /*! \cond */
  int16_t _endian_type; /* endian type */
  int16_t _size_int;    /* byte size of int */
  int16_t _size_long;   /* byte size of long */
  FILE *_fp;            /* file stream */
  /* I/O methods */
  size_t (* _fread_int16)(FILE*,int16_t*);
  size_t (* _fread_int32)(FILE*,int32_t*);
  size_t (* _fread_int64)(FILE*,int64_t*);
  size_t (* _fread_int)(zBinFile*,int*);
  size_t (* _fread_long)(zBinFile*,long*);

  size_t (* _fwrite_int16)(FILE*,int16_t*);
  size_t (* _fwrite_int32)(FILE*,int32_t*);
  size_t (* _fwrite_int64)(FILE*,int64_t*);
  size_t (* _fwrite_int)(zBinFile*,int);
  size_t (* _fwrite_long)(zBinFile*,long);
  /*! \endcond */
};

__BEGIN_DECLS

__ZEDA_EXPORT bool zBinFileOpen(zBinFile *bf, const char *filename, const char *mode);
__ZEDA_EXPORT int zBinFileClose(zBinFile *bf);

__ZEDA_EXPORT size_t zBinFileByteFRead(zBinFile *bf, byte *val);
__ZEDA_EXPORT size_t zBinFileByteFWrite(zBinFile *bf, byte val);

/*! \brief read and write the header of a ZBD file.
 *
 * zBinFileHeaderFRead() reads the header of a ZBD file from the file opened as \a bf, and sets the version,
 * the endian type and the byte sizes of int and long of the file to \a bf.
 *
 * zBinFileHeaderFWrite() writes the header of a ZBD file to the file opened as \a bf. The version, the endian
 * type and the byte sizes of int and long of the file have to be set by zBinFileInfoSet() or
 * zBinFileInfoSetThis() in advance.
 * \return
 * zBinFileHeaderFRead() returns the true value if it succeeds to read the header. Otherwise, the false value
 * is returned.
 * zBinFileHeaderFWrite() returns the number of bytes of the header written, or 0 if it fails.
 */
__ZEDA_EXPORT bool zBinFileHeaderFRead(zBinFile *bf);
__ZEDA_EXPORT size_t zBinFileHeaderFWrite(zBinFile *bf);

__ZEDA_EXPORT void zBinFileInfoSet(zBinFile *bf, int16_t version, int16_t endian_type, int16_t size_int, int16_t size_long);
__ZEDA_EXPORT void zBinFileInfoSetThis(zBinFile *bf);

#define zBinFileIntFRead(bf,val)   ( (bf)->_fread_int( (bf), (val) ) )
#define zBinFileIntFWrite(bf,val)  ( (bf)->_fwrite_int( (bf), (val) ) )

#define zBinFileLongFRead(bf,val)  ( (bf)->_fread_long( (bf), (val) ) )
#define zBinFileLongFWrite(bf,val) ( (bf)->_fwrite_long( (bf), (val) ) )

/*! \brief read and write a value from and to a ZBD file.
 *
 * zBinFileByteFRead(), zBinFileIntFRead(), zBinFileLongFRead(), zBinFileFloatFRead() and zBinFileDoubleFRead()
 * read a byte, an int, a long, a float and a double value from the file opened as \a bf to \a val, respectively.
 * \a val is not modified if they fail.
 * zBinFileByteFWrite(), zBinFileIntFWrite(), zBinFileLongFWrite(), zBinFileFloatFWrite() and
 * zBinFileDoubleFWrite() write \a val to the file, respectively.
 * \return
 * They return the number of values read or written, namely, 1 if they succeed, or 0 otherwise.
 */
__ZEDA_EXPORT size_t zBinFileFloatFRead(zBinFile *bf, float *val);
__ZEDA_EXPORT size_t zBinFileFloatFWrite(zBinFile *bf, float val);
__ZEDA_EXPORT size_t zBinFileDoubleFRead(zBinFile *bf, double *val);
__ZEDA_EXPORT size_t zBinFileDoubleFWrite(zBinFile *bf, double val);

/*! \brief read and write an array of values from and to a ZBD file.
 *
 * zBinFileIntArrayFRead(), zBinFileFloatArrayFRead() and zBinFileDoubleArrayFRead() read \a n int, float and
 * double values from the file opened as \a bf to an array \a buf, respectively.
 * zBinFileIntArrayFWrite(), zBinFileFloatArrayFWrite() and zBinFileDoubleArrayFWrite() write \a n values in
 * an array \a buf to the file, respectively.
 * \return
 * They return the number of values read or written, which is less than \a n if they fail.
 */
__ZEDA_EXPORT size_t zBinFileIntArrayFRead(zBinFile *bf, int *buf, size_t n);
__ZEDA_EXPORT size_t zBinFileIntArrayFWrite(zBinFile *bf, const int *buf, size_t n);
__ZEDA_EXPORT size_t zBinFileFloatArrayFRead(zBinFile *bf, float *buf, size_t n);
__ZEDA_EXPORT size_t zBinFileFloatArrayFWrite(zBinFile *bf, const float *buf, size_t n);
__ZEDA_EXPORT size_t zBinFileDoubleArrayFRead(zBinFile *bf, double *buf, size_t n);
__ZEDA_EXPORT size_t zBinFileDoubleArrayFWrite(zBinFile *bf, const double *buf, size_t n);

__END_DECLS

#endif /* __KERNEL__ */

#endif /* __ZEDA_BINFILE_H__ */
