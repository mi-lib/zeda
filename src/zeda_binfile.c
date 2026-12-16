/* ZEDA - Elementary Data and Algorithms
 * Copyright (C) 1998 Tomomichi Sugihara (Zhidao)
 *
 * zeda_binfile - binary data file manipulation
 */

#include <zeda/zeda_binfile.h>

#ifndef __KERNEL__

/* endian-conversion-friendly I/O functions */

#define ZEDA_BINFILE_DEF_FREAD( bit ) \
ZEDA_BINFILE_DEF_FREAD_PROTOTYPE( bit ){\
  return fread( val, sizeof(int##bit##_t), 1, fp );\
}

#define ZEDA_BINFILE_DEF_FREAD_REV( bit ) \
ZEDA_BINFILE_DEF_FREAD_REV_PROTOTYPE( bit ){\
  int##bit##_t __tmp;\
  size_t size;\
  if( ( size = fread( &__tmp, sizeof(int##bit##_t), 1, fp ) ) > 0 )\
    *val = endian_reverse##bit( __tmp );\
  return size;\
}

#define ZEDA_BINFILE_DEF_FWRITE( bit ) \
ZEDA_BINFILE_DEF_FWRITE_PROTOTYPE( bit ){\
  return fwrite( val, sizeof(int##bit##_t), 1, fp );\
}

#define ZEDA_BINFILE_DEF_FWRITE_REV( bit ) \
ZEDA_BINFILE_DEF_FWRITE_REV_PROTOTYPE( bit ){\
  int##bit##_t __tmp;\
  __tmp = endian_reverse##bit( *val );\
  return fwrite( &__tmp, sizeof(int##bit##_t), 1, fp );\
}

ZEDA_BINFILE_DEF_FREAD(       8 )
ZEDA_BINFILE_DEF_FWRITE(      8 )

ZEDA_BINFILE_DEF_FREAD(      16 )
ZEDA_BINFILE_DEF_FREAD_REV(  16 )
ZEDA_BINFILE_DEF_FWRITE(     16 )
ZEDA_BINFILE_DEF_FWRITE_REV( 16 )

ZEDA_BINFILE_DEF_FREAD(      32 )
ZEDA_BINFILE_DEF_FREAD_REV(  32 )
ZEDA_BINFILE_DEF_FWRITE(     32 )
ZEDA_BINFILE_DEF_FWRITE_REV( 32 )

ZEDA_BINFILE_DEF_FREAD(      64 )
ZEDA_BINFILE_DEF_FREAD_REV(  64 )
ZEDA_BINFILE_DEF_FWRITE(     64 )
ZEDA_BINFILE_DEF_FWRITE_REV( 64 )

/* (the bit patterns are copied by memcpy() in order not to access a value through a pointer to another type.) */
#define ZEDA_BINFILE_DEF_FREAD_TYPE( type, bit ) \
ZEDA_BINFILE_DEF_FREAD_TYPE_PROTOTYPE( type ){\
  int##bit##_t __tmp;\
  if( fread_int##bit( fp, &__tmp ) < 1 ) return 0;\
  memcpy( val, &__tmp, sizeof(type) );\
  return 1;\
}

#define ZEDA_BINFILE_DEF_FREAD_REV_TYPE( type, bit ) \
ZEDA_BINFILE_DEF_FREAD_REV_TYPE_PROTOTYPE( type ){\
  int##bit##_t __tmp;\
  if( fread_int##bit##_rev( fp, &__tmp ) < 1 ) return 0;\
  memcpy( val, &__tmp, sizeof(type) );\
  return 1;\
}

#define ZEDA_BINFILE_DEF_FWRITE_TYPE( type, bit ) \
ZEDA_BINFILE_DEF_FWRITE_TYPE_PROTOTYPE( type ){\
  int##bit##_t __tmp;\
  memcpy( &__tmp, &val, sizeof(type) );\
  return fwrite_int##bit( fp, &__tmp );\
}

#define ZEDA_BINFILE_DEF_FWRITE_REV_TYPE( type, bit ) \
ZEDA_BINFILE_DEF_FWRITE_REV_TYPE_PROTOTYPE( type ){\
  int##bit##_t __tmp;\
  memcpy( &__tmp, &val, sizeof(type) );\
  return fwrite_int##bit##_rev( fp, &__tmp );\
}

ZEDA_BINFILE_DEF_FREAD_TYPE(      byte, 8 )
ZEDA_BINFILE_DEF_FWRITE_TYPE(     byte, 8 )

ZEDA_BINFILE_DEF_FREAD_TYPE(      word, 16 )
ZEDA_BINFILE_DEF_FREAD_REV_TYPE(  word, 16 )
ZEDA_BINFILE_DEF_FWRITE_TYPE(     word, 16 )
ZEDA_BINFILE_DEF_FWRITE_REV_TYPE( word, 16 )

ZEDA_BINFILE_DEF_FREAD_TYPE(      dword, 32 )
ZEDA_BINFILE_DEF_FREAD_REV_TYPE(  dword, 32 )
ZEDA_BINFILE_DEF_FWRITE_TYPE(     dword, 32 )
ZEDA_BINFILE_DEF_FWRITE_REV_TYPE( dword, 32 )

ZEDA_BINFILE_DEF_FREAD_TYPE(      ubyte, 8 )
ZEDA_BINFILE_DEF_FWRITE_TYPE(     ubyte, 8 )

ZEDA_BINFILE_DEF_FREAD_TYPE(      uword, 16 )
ZEDA_BINFILE_DEF_FREAD_REV_TYPE(  uword, 16 )
ZEDA_BINFILE_DEF_FWRITE_TYPE(     uword, 16 )
ZEDA_BINFILE_DEF_FWRITE_REV_TYPE( uword, 16 )

ZEDA_BINFILE_DEF_FREAD_TYPE(      udword, 32 )
ZEDA_BINFILE_DEF_FREAD_REV_TYPE(  udword, 32 )
ZEDA_BINFILE_DEF_FWRITE_TYPE(     udword, 32 )
ZEDA_BINFILE_DEF_FWRITE_REV_TYPE( udword, 32 )

ZEDA_BINFILE_DEF_FREAD_TYPE(      float, 32 )
ZEDA_BINFILE_DEF_FREAD_REV_TYPE(  float, 32 )
ZEDA_BINFILE_DEF_FWRITE_TYPE(     float, 32 )
ZEDA_BINFILE_DEF_FWRITE_REV_TYPE( float, 32 )

ZEDA_BINFILE_DEF_FREAD_TYPE(      double, 64 )
ZEDA_BINFILE_DEF_FREAD_REV_TYPE(  double, 64 )
ZEDA_BINFILE_DEF_FWRITE_TYPE(     double, 64 )
ZEDA_BINFILE_DEF_FWRITE_REV_TYPE( double, 64 )

/* binary-file manipulator */

/* the initial capacity of a buffer on memory. */
#define ZBINFILE_MEM_CAPACITY_MIN 256

/* read n elements of size bytes from a file or a buffer on memory. */
static size_t _zBinFileRawFRead(zBinFile *bf, void *ptr, size_t size, size_t n)
{
  size_t n_avail;

  if( bf->_fp ) return fread( ptr, size, n, bf->_fp );
  if( !zArrayIsAllocated( &bf->_buf ) || size == 0 ) return 0;
  if( ( n_avail = (size_t)( zArraySize(&bf->_buf) - bf->_pos ) / size ) < n ) n = n_avail;
  memcpy( ptr, zArrayBuf(&bf->_buf) + bf->_pos, size * n );
  bf->_pos += (int)( size * n );
  return n;
}

/* write n elements of size bytes to a file or a buffer on memory. */
static size_t _zBinFileRawFWrite(zBinFile *bf, const void *ptr, size_t size, size_t n)
{
  int pos_next;

  if( bf->_fp ) return fwrite( ptr, size, n, bf->_fp );
  if( !zArrayIsAllocated( &bf->_buf ) || size == 0 || n == 0 ) return 0;
  if( n > (size_t)( INT_MAX - bf->_pos ) / size ){
    ZRUNERROR( ZEDA_ERR_ZBD_MEM_TOOLARGE );
    return 0;
  }
  if( ( pos_next = bf->_pos + (int)( size * n ) ) > zArraySize(&bf->_buf) ){
    zArrayExpand( &bf->_buf, byte, pos_next );
    if( zArraySize(&bf->_buf) != pos_next ) return 0;
  }
  memcpy( zArrayBuf(&bf->_buf) + bf->_pos, ptr, size * n );
  bf->_pos = pos_next;
  return n;
}

/* read and write an integer of bit bits as it is or with the byte order reversed. */
#define ZBINFILE_DEF_RAW_INT_FREAD( bit ) \
static size_t _zBinFileInt##bit##FRead(zBinFile *bf, int##bit##_t *val){\
  return _zBinFileRawFRead( bf, val, sizeof(int##bit##_t), 1 );\
}\
static size_t _zBinFileInt##bit##FReadRev(zBinFile *bf, int##bit##_t *val){\
  int##bit##_t __tmp;\
  if( _zBinFileRawFRead( bf, &__tmp, sizeof(int##bit##_t), 1 ) < 1 ) return 0;\
  *val = endian_reverse##bit( __tmp );\
  return 1;\
}

#define ZBINFILE_DEF_RAW_INT_FWRITE( bit ) \
static size_t _zBinFileInt##bit##FWrite(zBinFile *bf, int##bit##_t *val){\
  return _zBinFileRawFWrite( bf, val, sizeof(int##bit##_t), 1 );\
}\
static size_t _zBinFileInt##bit##FWriteRev(zBinFile *bf, int##bit##_t *val){\
  int##bit##_t __tmp;\
  __tmp = endian_reverse##bit( *val );\
  return _zBinFileRawFWrite( bf, &__tmp, sizeof(int##bit##_t), 1 );\
}

ZBINFILE_DEF_RAW_INT_FREAD(  16 )
ZBINFILE_DEF_RAW_INT_FWRITE( 16 )
ZBINFILE_DEF_RAW_INT_FREAD(  32 )
ZBINFILE_DEF_RAW_INT_FWRITE( 32 )
ZBINFILE_DEF_RAW_INT_FREAD(  64 )
ZBINFILE_DEF_RAW_INT_FWRITE( 64 )

#define ZBINFILE_DEF_INT_FREAD( bit, type ) \
static size_t _zBinFile_##type##_fread##bit(zBinFile *bf, type *val){\
  int##bit##_t __tmp;\
  if( bf->_fread_int##bit( bf, &__tmp ) < 1 ) return 0;\
  *val = __tmp;\
  return 1;\
}

#define ZBINFILE_DEF_INT_FWRITE( bit, type ) \
static size_t _zBinFile_##type##_fwrite##bit(zBinFile *bf, type val){\
  int##bit##_t __tmp;\
  __tmp = val;\
  return bf->_fwrite_int##bit( bf, &__tmp );\
}

ZBINFILE_DEF_INT_FREAD(  16, int )
ZBINFILE_DEF_INT_FWRITE( 16, int )
ZBINFILE_DEF_INT_FREAD(  32, int )
ZBINFILE_DEF_INT_FWRITE( 32, int )
ZBINFILE_DEF_INT_FREAD(  64, int )
ZBINFILE_DEF_INT_FWRITE( 64, int )

ZBINFILE_DEF_INT_FREAD(  16, long )
ZBINFILE_DEF_INT_FWRITE( 16, long )
ZBINFILE_DEF_INT_FREAD(  32, long )
ZBINFILE_DEF_INT_FWRITE( 32, long )
ZBINFILE_DEF_INT_FREAD(  64, long )
ZBINFILE_DEF_INT_FWRITE( 64, long )

size_t zBinFileByteFRead(zBinFile *bf, byte *val){ return _zBinFileRawFRead( bf, val, sizeof(byte), 1 ); }
size_t zBinFileByteFWrite(zBinFile *bf, byte val){ return _zBinFileRawFWrite( bf, &val, sizeof(byte), 1 ); }

bool zBinFileOpen(zBinFile *bf, const char *filename, const char *mode)
{
  zArrayInit( &bf->_buf );
  bf->_pos = 0;
  if( !( bf->_fp = fopen( filename, mode ) ) ){
    ZOPENERROR( filename );
    return false;
  }
  return true;
}

bool zBinFileOpenMem(zBinFile *bf)
{
  bf->_fp = NULL;
  bf->_pos = 0;
  zArrayAlloc( &bf->_buf, byte, ZBINFILE_MEM_CAPACITY_MIN );
  if( !zArrayIsAllocated( &bf->_buf ) ) return false;
  zArraySetSize( &bf->_buf, 0 );
  return true;
}

void zBinFileRewind(zBinFile *bf)
{
  if( bf->_fp )
    rewind( bf->_fp );
  else
    bf->_pos = 0;
}

int zBinFileClose(zBinFile *bf)
{
  int ret;

  if( bf->_fp ){
    ret = fclose( bf->_fp );
    bf->_fp = NULL;
    return ret;
  }
  if( zArrayIsAllocated( &bf->_buf ) ){
    zArrayFree( &bf->_buf );
    bf->_pos = 0;
    return 0;
  }
  return EOF;
}

/* check if the endian type of a file is the same with that of the current architecture. */
static bool _zBinFileEndianIsSame(zBinFile *bf)
{
  return bf->_endian_type == endian_check() ? true : false;
}

/* byte sequence of the endian checker in a file of the specified endian type. */
/* (a little-endian file has aa bb cc dd, and a big-endian file has dd cc bb aa, which are compared
 * byte by byte in order not to depend on the endian type of the current architecture.) */
#define ZBINFILE_ENDIAN_CHECKER_SIZE 4
static bool _zBinFileEndianChecker(int16_t endian_type, uint8_t checker[ZBINFILE_ENDIAN_CHECKER_SIZE])
{
  int i;

  switch( endian_type ){
  case Z_ENDIAN_LITTLE:
    for( i=0; i<ZBINFILE_ENDIAN_CHECKER_SIZE; i++ )
      checker[i] = ( ZBINFILE_ENDIAN_CHECKER >> ( 8 * ( ZBINFILE_ENDIAN_CHECKER_SIZE - 1 - i ) ) ) & 0xff;
    return true;
  case Z_ENDIAN_BIG:
    for( i=0; i<ZBINFILE_ENDIAN_CHECKER_SIZE; i++ )
      checker[i] = ( ZBINFILE_ENDIAN_CHECKER >> ( 8 * i ) ) & 0xff;
    return true;
  default: ;
  }
  return false;
}

/* identify the endian type of a file from the endian checker. */
static int16_t _zBinFileEndianIdent(uint8_t checker[ZBINFILE_ENDIAN_CHECKER_SIZE])
{
  uint8_t checker_ref[ZBINFILE_ENDIAN_CHECKER_SIZE];

  _zBinFileEndianChecker( Z_ENDIAN_LITTLE, checker_ref );
  if( memcmp( checker, checker_ref, ZBINFILE_ENDIAN_CHECKER_SIZE ) == 0 ) return Z_ENDIAN_LITTLE;
  _zBinFileEndianChecker( Z_ENDIAN_BIG, checker_ref );
  if( memcmp( checker, checker_ref, ZBINFILE_ENDIAN_CHECKER_SIZE ) == 0 ) return Z_ENDIAN_BIG;
  return Z_ENDIAN_UNKNOWN; /* middle endian not supported. */
}

bool zBinFileHeaderFRead(zBinFile *bf)
{
  char id[sizeof(ZBINFILE_ID)];
  size_t id_len;
  uint8_t checker[ZBINFILE_ENDIAN_CHECKER_SIZE];
  bool ret = true;

  /* check if the file is ZBD */
  id_len = strlen( ZBINFILE_ID );
  if( _zBinFileRawFRead( bf, id, sizeof(char), id_len ) < id_len ||
      strncmp( id, ZBINFILE_ID, id_len ) != 0 ){
    ZRUNERROR( ZEDA_ERR_NOT_ZBD );
    return false;
  }
  /* check endian */
  if( _zBinFileRawFRead( bf, checker, sizeof(uint8_t), ZBINFILE_ENDIAN_CHECKER_SIZE ) < ZBINFILE_ENDIAN_CHECKER_SIZE ){
    ZRUNERROR( ZEDA_ERR_ENDIAN_CHK_NOT_FOUND );
    return false;
  }
  if( ( bf->_endian_type = _zBinFileEndianIdent( checker ) ) == Z_ENDIAN_UNKNOWN ){
    ZRUNWARN( ZEDA_WARN_ENDIAN_NOT_SUPPORTED );
    return false;
  }
  if( _zBinFileEndianIsSame( bf ) ){
    bf->_fread_int16 = _zBinFileInt16FRead;
    bf->_fread_int32 = _zBinFileInt32FRead;
    bf->_fread_int64 = _zBinFileInt64FRead;
  } else{
    bf->_fread_int16 = _zBinFileInt16FReadRev;
    bf->_fread_int32 = _zBinFileInt32FReadRev;
    bf->_fread_int64 = _zBinFileInt64FReadRev;
  }
  /* read version and byte sizes of some types */
  if( bf->_fread_int16( bf, &bf->version ) < 1 ){
    ZRUNERROR( ZEDA_ERR_VERSION_NOT_FOUND );
    return false;
  }
  if( bf->_fread_int16( bf, &bf->_size_int ) < 1 ){
    ZRUNERROR( ZEDA_ERR_INTSIZ_NOT_FOUND );
    return false;
  }
  if( bf->_fread_int16( bf, &bf->_size_long ) < 1 ){
    ZRUNERROR( ZEDA_ERR_LNGSIZ_NOT_FOUND );
    return false;
  }
  /* assign readers of int and long */
  switch( bf->_size_int ){
  case 2: bf->_fread_int = _zBinFile_int_fread16; break;
  case 4: bf->_fread_int = _zBinFile_int_fread32; break;
  case 8: bf->_fread_int = _zBinFile_int_fread64; break;
  default: ZRUNWARN( ZEDA_WARN_INVALID_INTSIZ, bf->_size_int ); ret = false;
  }
  if( bf->_size_int > (int16_t)sizeof(int) ){
    ZRUNWARN( ZEDA_WARN_INT_SHORTSIZE, bf->_size_int, sizeof(int) );
  }
  switch( bf->_size_long ){
  case 2: bf->_fread_long = _zBinFile_long_fread16; break;
  case 4: bf->_fread_long = _zBinFile_long_fread32; break;
  case 8: bf->_fread_long = _zBinFile_long_fread64; break;
  default: ZRUNWARN( ZEDA_WARN_INVALID_LNGSIZ, bf->_size_long ); ret = false;
  }
  if( bf->_size_long > (int16_t)sizeof(long) ){
    ZRUNWARN( ZEDA_WARN_LNG_SHORTSIZE, bf->_size_long, sizeof(long) );
  }
  return ret;
}

void zBinFileInfoSet(zBinFile *bf, int16_t version, int16_t endian_type, int16_t size_int, int16_t size_long)
{
  bf->version = version;
  bf->_endian_type = endian_type;
  bf->_size_int = size_int;
  bf->_size_long = size_long;
}

void zBinFileInfoSetThis(zBinFile *bf)
{
  zBinFileInfoSet( bf, ZBINFILE_CURRENT_VERSION, endian_check(), sizeof(int), sizeof(long) );
}

size_t zBinFileHeaderFWrite(zBinFile *bf)
{
  uint8_t checker[ZBINFILE_ENDIAN_CHECKER_SIZE];
  size_t header_size = 0;
  bool ret = true;

  if( !_zBinFileEndianChecker( bf->_endian_type, checker ) ){
    ZRUNWARN( ZEDA_WARN_ENDIAN_NOT_SUPPORTED );
    return 0;
  }
  header_size += _zBinFileRawFWrite( bf, ZBINFILE_ID, sizeof(char), strlen(ZBINFILE_ID) );
  header_size += _zBinFileRawFWrite( bf, checker, sizeof(uint8_t), ZBINFILE_ENDIAN_CHECKER_SIZE );
  if( _zBinFileEndianIsSame( bf ) ){
    bf->_fwrite_int16 = _zBinFileInt16FWrite;
    bf->_fwrite_int32 = _zBinFileInt32FWrite;
    bf->_fwrite_int64 = _zBinFileInt64FWrite;
  } else{
    bf->_fwrite_int16 = _zBinFileInt16FWriteRev;
    bf->_fwrite_int32 = _zBinFileInt32FWriteRev;
    bf->_fwrite_int64 = _zBinFileInt64FWriteRev;
  }
  header_size += bf->_fwrite_int16( bf, &bf->version ) * sizeof(int16_t);
  header_size += bf->_fwrite_int16( bf, &bf->_size_int ) * sizeof(int16_t);
  header_size += bf->_fwrite_int16( bf, &bf->_size_long ) * sizeof(int16_t);
  if( header_size < strlen(ZBINFILE_ID) + ZBINFILE_ENDIAN_CHECKER_SIZE + sizeof(int16_t) * 3 ) return 0;
  /* assign writers of int and long */
  switch( bf->_size_int ){
  case 2: bf->_fwrite_int = _zBinFile_int_fwrite16; break;
  case 4: bf->_fwrite_int = _zBinFile_int_fwrite32; break;
  case 8: bf->_fwrite_int = _zBinFile_int_fwrite64; break;
  default: ZRUNWARN( ZEDA_WARN_INVALID_INTSIZ, bf->_size_int ); ret = false;
  }
  if( bf->_size_int < (int16_t)sizeof(int) ){
    ZRUNWARN( ZEDA_WARN_INT_SHORTSIZE, bf->_size_int, sizeof(int) );
  }
  switch( bf->_size_long ){
  case 2: bf->_fwrite_long = _zBinFile_long_fwrite16; break;
  case 4: bf->_fwrite_long = _zBinFile_long_fwrite32; break;
  case 8: bf->_fwrite_long = _zBinFile_long_fwrite64; break;
  default: ZRUNWARN( ZEDA_WARN_INVALID_LNGSIZ, bf->_size_long ); ret = false;
  }
  if( bf->_size_long < (int16_t)sizeof(long) ){
    ZRUNWARN( ZEDA_WARN_LNG_SHORTSIZE, bf->_size_long, sizeof(long) );
  }
  return ret ? header_size : 0;
}

/* readers / writers */

size_t zBinFileFloatFRead(zBinFile *bf, float *val){
  int32_t tmp;
  if( bf->_fread_int32( bf, &tmp ) < 1 ) return 0;
  memcpy( val, &tmp, sizeof(float) );
  return 1;
}

size_t zBinFileFloatFWrite(zBinFile *bf, float val){
  int32_t tmp;
  memcpy( &tmp, &val, sizeof(float) );
  return bf->_fwrite_int32( bf, &tmp );
}

size_t zBinFileDoubleFRead(zBinFile *bf, double *val){
  int64_t tmp;
  if( bf->_fread_int64( bf, &tmp ) < 1 ) return 0;
  memcpy( val, &tmp, sizeof(double) );
  return 1;
}

size_t zBinFileDoubleFWrite(zBinFile *bf, double val){
  int64_t tmp;
  memcpy( &tmp, &val, sizeof(double) );
  return bf->_fwrite_int64( bf, &tmp );
}

/* array readers / writers */

/* reverse the byte order of each of n elements of size bytes in an array. */
static void _zBinFileReverseBytes(uint8_t *buf, size_t size, size_t n)
{
  size_t i, j;
  uint8_t tmp;

  for( ; n>0; n--, buf+=size )
    for( i=0, j=size-1; i<j; i++, j-- ){
      tmp = buf[i]; buf[i] = buf[j]; buf[j] = tmp;
    }
}

/* read n elements of size bytes at once, and reverse their byte order if the endian type differs. */
static size_t _zBinFileArrayFRead(zBinFile *bf, void *buf, size_t size, size_t n)
{
  size_t n_read;

  n_read = _zBinFileRawFRead( bf, buf, size, n );
  if( !_zBinFileEndianIsSame( bf ) )
    _zBinFileReverseBytes( (uint8_t *)buf, size, n_read );
  return n_read;
}

/* write n elements of size bytes at once. If the endian type differs, they are written in chunks
 * through a local buffer with the byte order reversed, so that the array is not modified. */
#define ZBINFILE_ARRAY_BUFSIZ 4096
static size_t _zBinFileArrayFWrite(zBinFile *bf, const void *buf, size_t size, size_t n)
{
  uint8_t tmp[ZBINFILE_ARRAY_BUFSIZ];
  const uint8_t *p;
  size_t n_chunk, n_written, count = 0;

  if( _zBinFileEndianIsSame( bf ) )
    return _zBinFileRawFWrite( bf, buf, size, n );
  for( p=(const uint8_t *)buf; n>0; n-=n_chunk, p+=n_chunk*size ){
    if( ( n_chunk = ZBINFILE_ARRAY_BUFSIZ / size ) > n ) n_chunk = n;
    memcpy( tmp, p, n_chunk*size );
    _zBinFileReverseBytes( tmp, size, n_chunk );
    count += ( n_written = _zBinFileRawFWrite( bf, tmp, size, n_chunk ) );
    if( n_written < n_chunk ) break;
  }
  return count;
}

size_t zBinFileIntArrayFRead(zBinFile *bf, int *buf, size_t n)
{
  size_t i;

  if( bf->_size_int == (int16_t)sizeof(int) )
    return _zBinFileArrayFRead( bf, buf, sizeof(int), n );
  for( i=0; i<n; i++ ) /* converted one by one since the size in the file differs */
    if( zBinFileIntFRead( bf, &buf[i] ) < 1 ) break;
  return i;
}

size_t zBinFileIntArrayFWrite(zBinFile *bf, const int *buf, size_t n)
{
  size_t i;

  if( bf->_size_int == (int16_t)sizeof(int) )
    return _zBinFileArrayFWrite( bf, buf, sizeof(int), n );
  for( i=0; i<n; i++ ) /* converted one by one since the size in the file differs */
    if( zBinFileIntFWrite( bf, buf[i] ) < 1 ) break;
  return i;
}

size_t zBinFileFloatArrayFRead(zBinFile *bf, float *buf, size_t n){
  return _zBinFileArrayFRead( bf, buf, sizeof(float), n );
}

size_t zBinFileFloatArrayFWrite(zBinFile *bf, const float *buf, size_t n){
  return _zBinFileArrayFWrite( bf, buf, sizeof(float), n );
}

size_t zBinFileDoubleArrayFRead(zBinFile *bf, double *buf, size_t n){
  return _zBinFileArrayFRead( bf, buf, sizeof(double), n );
}

size_t zBinFileDoubleArrayFWrite(zBinFile *bf, const double *buf, size_t n){
  return _zBinFileArrayFWrite( bf, buf, sizeof(double), n );
}

#endif /* __KERNEL__ */
