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
#include <zeda/zeda_array.h>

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

/*! \cond */
/* buffer of a ZBD data on memory */
ZEDA_DEF_ARRAY_CLASS( _zBinFileBuf, byte );
/*! \endcond */

ZDEF_STRUCT( __ZEDA_CLASS_EXPORT, zBinFile ){
  int16_t version;      /*!< ZBD file version */
  /*! \cond */
  int16_t _endian_type; /* endian type */
  int16_t _size_int;    /* byte size of int */
  int16_t _size_long;   /* byte size of long */
  FILE *_fp;            /* file stream */
  _zBinFileBuf _buf;    /* buffer on memory */
  int _pos;             /* current position in the buffer on memory */
  /* I/O methods */
  size_t (* _fread_int16)(zBinFile*,int16_t*);
  size_t (* _fread_int32)(zBinFile*,int32_t*);
  size_t (* _fread_int64)(zBinFile*,int64_t*);
  size_t (* _fread_int)(zBinFile*,int*);
  size_t (* _fread_long)(zBinFile*,long*);

  size_t (* _fwrite_int16)(zBinFile*,int16_t*);
  size_t (* _fwrite_int32)(zBinFile*,int32_t*);
  size_t (* _fwrite_int64)(zBinFile*,int64_t*);
  size_t (* _fwrite_int)(zBinFile*,int);
  size_t (* _fwrite_long)(zBinFile*,long);
  /*! \endcond */
#ifdef __cplusplus
  zBinFile();
  ~zBinFile();
  bool open(const char *filename, const char *mode);
  bool openMem();
  void rewind();
  int close();
  byte *memBuf();
  int memSize();
  void setInfo(int16_t _version, int16_t endian_type, int16_t size_int, int16_t size_long);
  void setInfoThis();
  bool readHeader();
  size_t writeHeader();
  size_t readByte(byte *val);
  size_t writeByte(byte val);
  size_t readInt(int *val);
  size_t writeInt(int val);
  size_t readLong(long *val);
  size_t writeLong(long val);
  size_t readFloat(float *val);
  size_t writeFloat(float val);
  size_t readDouble(double *val);
  size_t writeDouble(double val);
  size_t readIntArray(int *buf, size_t n);
  size_t writeIntArray(const int *buf, size_t n);
  size_t readFloatArray(float *buf, size_t n);
  size_t writeFloatArray(const float *buf, size_t n);
  size_t readDoubleArray(double *buf, size_t n);
  size_t writeDoubleArray(const double *buf, size_t n);
#endif /* __cplusplus */
};

__BEGIN_DECLS

/*! \brief open and close a ZBD file.
 *
 * zBinFileOpen() opens a file \a filename as a ZBD file \a bf. \a mode is the same with that of fopen().
 *
 * zBinFileOpenMem() opens a buffer on memory as a ZBD file \a bf, instead of a file. The buffer is empty
 * at first, and is expanded automatically as data are written. The data written can be read after
 * zBinFileRewind(). The contents of the buffer are accessible by zBinFileMemBuf() and zBinFileMemSize(),
 * which are the pointer to the head of the buffer and the number of bytes written, respectively.
 * The buffer is valid until \a bf is closed. Its size is limited up to INT_MAX bytes.
 *
 * zBinFileRewind() sets the current position of \a bf to the head of the file or the buffer.
 *
 * zBinFileClose() closes \a bf. If \a bf is opened on memory, the buffer is freed.
 * \return
 * zBinFileOpen() and zBinFileOpenMem() return the true value if they succeed, or the false value otherwise.
 * zBinFileRewind() returns no value.
 * zBinFileClose() returns 0 if it succeeds, or EOF otherwise.
 */
__ZEDA_EXPORT bool zBinFileOpen(zBinFile *bf, const char *filename, const char *mode);
__ZEDA_EXPORT bool zBinFileOpenMem(zBinFile *bf);
__ZEDA_EXPORT void zBinFileRewind(zBinFile *bf);
__ZEDA_EXPORT int zBinFileClose(zBinFile *bf);

#define zBinFileMemBuf(bf)  zArrayBuf( &(bf)->_buf )
#define zBinFileMemSize(bf) zArraySize( &(bf)->_buf )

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

#ifdef __cplusplus
inline zBinFile::zBinFile() : _fp{NULL}, _pos{0} { zBinFileInfoSetThis( this ); }
inline zBinFile::~zBinFile(){ zBinFileClose( this ); }
inline bool zBinFile::open(const char *filename, const char *mode){ return zBinFileOpen( this, filename, mode ); }
inline bool zBinFile::openMem(){ return zBinFileOpenMem( this ); }
inline void zBinFile::rewind(){ zBinFileRewind( this ); }
inline int zBinFile::close(){ return zBinFileClose( this ); }
inline byte *zBinFile::memBuf(){ return zBinFileMemBuf( this ); }
inline int zBinFile::memSize(){ return zBinFileMemSize( this ); }
inline void zBinFile::setInfo(int16_t _version, int16_t endian_type, int16_t size_int, int16_t size_long){ zBinFileInfoSet( this, _version, endian_type, size_int, size_long ); }
inline void zBinFile::setInfoThis(){ zBinFileInfoSetThis( this ); }
inline bool zBinFile::readHeader(){ return zBinFileHeaderFRead( this ); }
inline size_t zBinFile::writeHeader(){ return zBinFileHeaderFWrite( this ); }
inline size_t zBinFile::readByte(byte *val){ return zBinFileByteFRead( this, val ); }
inline size_t zBinFile::writeByte(byte val){ return zBinFileByteFWrite( this, val ); }
inline size_t zBinFile::readInt(int *val){ return zBinFileIntFRead( this, val ); }
inline size_t zBinFile::writeInt(int val){ return zBinFileIntFWrite( this, val ); }
inline size_t zBinFile::readLong(long *val){ return zBinFileLongFRead( this, val ); }
inline size_t zBinFile::writeLong(long val){ return zBinFileLongFWrite( this, val ); }
inline size_t zBinFile::readFloat(float *val){ return zBinFileFloatFRead( this, val ); }
inline size_t zBinFile::writeFloat(float val){ return zBinFileFloatFWrite( this, val ); }
inline size_t zBinFile::readDouble(double *val){ return zBinFileDoubleFRead( this, val ); }
inline size_t zBinFile::writeDouble(double val){ return zBinFileDoubleFWrite( this, val ); }
inline size_t zBinFile::readIntArray(int *buf, size_t n){ return zBinFileIntArrayFRead( this, buf, n ); }
inline size_t zBinFile::writeIntArray(const int *buf, size_t n){ return zBinFileIntArrayFWrite( this, buf, n ); }
inline size_t zBinFile::readFloatArray(float *buf, size_t n){ return zBinFileFloatArrayFRead( this, buf, n ); }
inline size_t zBinFile::writeFloatArray(const float *buf, size_t n){ return zBinFileFloatArrayFWrite( this, buf, n ); }
inline size_t zBinFile::readDoubleArray(double *buf, size_t n){ return zBinFileDoubleArrayFRead( this, buf, n ); }
inline size_t zBinFile::writeDoubleArray(const double *buf, size_t n){ return zBinFileDoubleArrayFWrite( this, buf, n ); }
#endif /* __cplusplus */

#endif /* __KERNEL__ */

#endif /* __ZEDA_BINFILE_H__ */
