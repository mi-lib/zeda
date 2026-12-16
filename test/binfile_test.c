#ifdef __unix__
#include <unistd.h>
#endif /* __unix__ */
#include <zeda/zeda.h>

#define N 100

#define FILENAME "endian_test.dat"

void read_write_float_test(void)
{
  FILE *fp;
  float data[N], val;
  int i;
  bool result = true;

  if( !( fp = fopen( FILENAME, "w" ) ) ){
    ZOPENERROR( FILENAME );
    abort();
  }
  for( i=0; i<N; i++ ){
    data[i] = zRandF(-1.0e6,1.0e6);
    fwrite_float( fp, data[i] );
  }
  fclose( fp );

  if( !( fp = fopen( FILENAME, "r" ) ) ){
    ZOPENERROR( FILENAME );
    abort();
  }
  for( i=0; i<N; i++ ){
    if( fread_float( fp, &val ) != 1 ) result = false;
    if( data[i] != val ) result = false;
  }
  fclose( fp );

  unlink( FILENAME );
  zAssert( fread_float + fwrite_float, result );
}

void read_write_rev_float_test(void)
{
  FILE *fp;
  float data[N], val;
  int i;
  bool result = true;

  if( !( fp = fopen( FILENAME, "w" ) ) ){
    ZOPENERROR( FILENAME );
    abort();
  }
  for( i=0; i<N; i++ ){
    data[i] = zRandF(-1.0e6,1.0e6);
    fwrite_float_rev( fp, data[i] );
  }
  fclose( fp );

  if( !( fp = fopen( FILENAME, "r" ) ) ){
    ZOPENERROR( FILENAME );
    abort();
  }
  for( i=0; i<N; i++ ){
    if( fread_float_rev( fp, &val ) != 1 ) result = false;
    if( data[i] != val ) result = false;
  }
  fclose( fp );

  unlink( FILENAME );
  zAssert( fread_float_rev + fwrite_float_rev, result );
}

void read_write_double_test(void)
{
  FILE *fp;
  double data[N], val;
  int i;
  bool result = true;

  if( !( fp = fopen( FILENAME, "w" ) ) ){
    ZOPENERROR( FILENAME );
    abort();
  }
  for( i=0; i<N; i++ ){
    data[i] = zRandF(-1.0e10,1.0e10);
    fwrite_double( fp, data[i] );
  }
  fclose( fp );

  if( !( fp = fopen( FILENAME, "r" ) ) ){
    ZOPENERROR( FILENAME );
    abort();
  }
  for( i=0; i<N; i++ ){
    if( fread_double( fp, &val ) != 1 ) result = false;
    if( data[i] != val ) result = false;
  }
  fclose( fp );

  unlink( FILENAME );
  zAssert( fread_double + fwrite_double, result );
}

void read_write_rev_double_test(void)
{
  FILE *fp;
  double data[N], val;
  int i;
  bool result = true;

  if( !( fp = fopen( FILENAME, "w" ) ) ){
    ZOPENERROR( FILENAME );
    abort();
  }
  for( i=0; i<N; i++ ){
    data[i] = zRandF(-1.0e10,1.0e10);
    fwrite_double_rev( fp, data[i] );
  }
  fclose( fp );

  if( !( fp = fopen( FILENAME, "r" ) ) ){
    ZOPENERROR( FILENAME );
    abort();
  }
  for( i=0; i<N; i++ ){
    if( fread_double_rev( fp, &val ) != 1 ) result = false;
    if( data[i] != val ) result = false;
  }
  fclose( fp );

  unlink( FILENAME );
  zAssert( fread_double_rev + fwrite_double_rev, result );
}

void read_failure_test(void)
{
  FILE *fp;
  byte bval = 1;
  word wval = 1;
  dword dval = 1;
  float fval = 1;
  double dblval = 1;
  bool result = true;

  /* a file which has only one byte */
  if( !( fp = fopen( FILENAME, "w" ) ) ){
    ZOPENERROR( FILENAME );
    abort();
  }
  fwrite_byte( fp, 0 );
  fclose( fp );
  if( !( fp = fopen( FILENAME, "r" ) ) ){
    ZOPENERROR( FILENAME );
    abort();
  }
  if( fread_byte( fp, &bval ) != 1 || bval != 0 ) result = false;
  bval = 1;
  if( fread_byte( fp, &bval ) != 0 || bval != 1 ||
      fread_word( fp, &wval ) != 0 || wval != 1 ||
      fread_word_rev( fp, &wval ) != 0 || wval != 1 ||
      fread_dword( fp, &dval ) != 0 || dval != 1 ||
      fread_dword_rev( fp, &dval ) != 0 || dval != 1 ||
      fread_float( fp, &fval ) != 0 || fval != 1 ||
      fread_float_rev( fp, &fval ) != 0 || fval != 1 ||
      fread_double( fp, &dblval ) != 0 || dblval != 1 ||
      fread_double_rev( fp, &dblval ) != 0 || dblval != 1 ) result = false;
  fclose( fp );

  unlink( FILENAME );
  zAssert( fread_<type> (failure), result );
}

void read_write_unsigned_test(void)
{
  FILE *fp;
  ubyte ub[] = { 0xff, 0x80, 0x7f, 0x00, 0x12 };
  uword uw[] = { 0xffff, 0x8000, 0x7fff, 0x0000, 0x1234 };
  udword ud[] = { 0xffffffff, 0x80000000, 0x7fffffff, 0x00000000, 0x12345678 };
  ubyte ub_out;
  uword uw_out;
  udword ud_out;
  /* byte sequences of uw[4] and ud[4] in the file in the order of the architecture and in the reverse order */
  uint8_t seq_uw[2], seq_uw_rev[2] = { 0x34, 0x12 };
  uint8_t seq_ud[4], seq_ud_rev[4] = { 0x78, 0x56, 0x34, 0x12 };
  uint8_t buf[4];
  int i, n = sizeof(ub) / sizeof(ubyte);
  bool result = true, result_rev = true;

  if( endian_check() == Z_ENDIAN_BIG ){
    seq_uw[0] = 0x12; seq_uw[1] = 0x34;
    seq_ud[0] = 0x12; seq_ud[1] = 0x34; seq_ud[2] = 0x56; seq_ud[3] = 0x78;
  } else{
    memcpy( seq_uw, seq_uw_rev, 2 );
    memcpy( seq_ud, seq_ud_rev, 4 );
    seq_uw_rev[0] = 0x12; seq_uw_rev[1] = 0x34;
    seq_ud_rev[0] = 0x12; seq_ud_rev[1] = 0x34; seq_ud_rev[2] = 0x56; seq_ud_rev[3] = 0x78;
  }
  /* in the order of the architecture */
  if( !( fp = fopen( FILENAME, "wb" ) ) ){
    ZOPENERROR( FILENAME );
    abort();
  }
  for( i=0; i<n; i++ ) if( fwrite_ubyte( fp, ub[i] ) != 1 ) result = false;
  for( i=0; i<n; i++ ) if( fwrite_uword( fp, uw[i] ) != 1 ) result = false;
  for( i=0; i<n; i++ ) if( fwrite_udword( fp, ud[i] ) != 1 ) result = false;
  fclose( fp );
  if( !( fp = fopen( FILENAME, "rb" ) ) ){
    ZOPENERROR( FILENAME );
    abort();
  }
  for( i=0; i<n; i++ ) if( fread_ubyte( fp, &ub_out ) != 1 || ub_out != ub[i] ) result = false;
  for( i=0; i<n; i++ ) if( fread_uword( fp, &uw_out ) != 1 || uw_out != uw[i] ) result = false;
  for( i=0; i<n; i++ ) if( fread_udword( fp, &ud_out ) != 1 || ud_out != ud[i] ) result = false;
  if( fread_ubyte( fp, &ub_out ) != 0 || fread_uword( fp, &uw_out ) != 0 || fread_udword( fp, &ud_out ) != 0 ) result = false;
  /* byte sequences in the file */
  fseek( fp, n + sizeof(uword) * ( n - 1 ), SEEK_SET );
  if( fread( buf, 1, 2, fp ) != 2 || memcmp( buf, seq_uw, 2 ) != 0 ) result = false;
  fseek( fp, n + sizeof(uword) * n + sizeof(udword) * ( n - 1 ), SEEK_SET );
  if( fread( buf, 1, 4, fp ) != 4 || memcmp( buf, seq_ud, 4 ) != 0 ) result = false;
  fclose( fp );
  /* in the reverse order */
  if( !( fp = fopen( FILENAME, "wb" ) ) ){
    ZOPENERROR( FILENAME );
    abort();
  }
  for( i=0; i<n; i++ ) if( fwrite_uword_rev( fp, uw[i] ) != 1 ) result_rev = false;
  for( i=0; i<n; i++ ) if( fwrite_udword_rev( fp, ud[i] ) != 1 ) result_rev = false;
  fclose( fp );
  if( !( fp = fopen( FILENAME, "rb" ) ) ){
    ZOPENERROR( FILENAME );
    abort();
  }
  for( i=0; i<n; i++ ) if( fread_uword_rev( fp, &uw_out ) != 1 || uw_out != uw[i] ) result_rev = false;
  for( i=0; i<n; i++ ) if( fread_udword_rev( fp, &ud_out ) != 1 || ud_out != ud[i] ) result_rev = false;
  if( fread_uword_rev( fp, &uw_out ) != 0 || fread_udword_rev( fp, &ud_out ) != 0 ) result_rev = false;
  fseek( fp, sizeof(uword) * ( n - 1 ), SEEK_SET );
  if( fread( buf, 1, 2, fp ) != 2 || memcmp( buf, seq_uw_rev, 2 ) != 0 ) result_rev = false;
  fseek( fp, sizeof(uword) * n + sizeof(udword) * ( n - 1 ), SEEK_SET );
  if( fread( buf, 1, 4, fp ) != 4 || memcmp( buf, seq_ud_rev, 4 ) != 0 ) result_rev = false;
  fclose( fp );

  unlink( FILENAME );
  zAssert( fread_ubyte + fread_uword + fread_udword + fwrite_ubyte + fwrite_uword + fwrite_udword, result );
  zAssert( fread_uword_rev + fread_udword_rev + fwrite_uword_rev + fwrite_udword_rev, result_rev );
}

void assert_read_write_float_double(void)
{
  zRandInit();
  read_write_float_test();
  read_write_rev_float_test();
  read_write_double_test();
  read_write_rev_double_test();
  read_failure_test();
  read_write_unsigned_test();
}

#define TEST_ZBD_FILE "test.zbd"

void binfile_write_test(zBinFile *bf, int ival[], long lval[], float fval[], double dval[])
{
  int i;

  zRandInit();
  for( i=0; i<N; i++ ){
    ival[i] = zRandI( -32767, 32767 );
    zBinFileIntFWrite( bf, ival[i] );
  }
  for( i=0; i<N; i++ ){
    lval[i] = zRandI( -32767, 32767 );
    zBinFileLongFWrite( bf, lval[i] );
  }
  for( i=0; i<N; i++ ){
    fval[i] = zRandF( -1.0e10, 1.0e10 );
    zBinFileFloatFWrite( bf, fval[i] );
  }
  for( i=0; i<N; i++ ){
    dval[i] = zRandF( -1.0e10, 1.0e10 );
    zBinFileDoubleFWrite( bf, dval[i] );
  }
}

bool binfile_read_test(zBinFile *bf, int ival[], long lval[], float fval[], double dval[])
{
  int i;
  byte bval = 1;
  bool ret = true;

  for( i=0; i<N; i++ ){
    if( zBinFileIntFRead( bf, &ival[i] ) != 1 ) ret = false;
  }
  for( i=0; i<N; i++ ){
    if( zBinFileLongFRead( bf, &lval[i] ) != 1 ) ret = false;
  }
  for( i=0; i<N; i++ ){
    if( zBinFileFloatFRead( bf, &fval[i] ) != 1 ) ret = false;
  }
  for( i=0; i<N; i++ ){
    if( zBinFileDoubleFRead( bf, &dval[i] ) != 1 ) ret = false;
  }
  /* no more data; the destinations are not modified */
  if( zBinFileByteFRead( bf, &bval ) != 0 || bval != 1 ) ret = false;
  if( zBinFileIntFRead( bf, &ival[0] ) != 0 ||
      zBinFileLongFRead( bf, &lval[0] ) != 0 ||
      zBinFileFloatFRead( bf, &fval[0] ) != 0 ||
      zBinFileDoubleFRead( bf, &dval[0] ) != 0 ) ret = false;
  return ret;
}

bool binfile_check(int ival_src[], int ival_out[], long lval_src[], long lval_out[], float fval_src[], float fval_out[], double dval_src[], double dval_out[])
{
  int i;

  for( i=0; i<N; i++ ){
    if( ival_src[i] != ival_out[i] ||
        lval_src[i] != lval_out[i] ||
        fval_src[i] != fval_out[i] ||
        dval_src[i] != dval_out[i] ) return false;
  }
  return true;
}

bool assert_binfile_IO(zBinFile *bf)
{
  int ival_src[N], ival_out[N];
  long lval_src[N], lval_out[N];
  float fval_src[N], fval_out[N];
  double dval_src[N], dval_out[N];
  bool ret;

  zBinFileOpen( bf, TEST_ZBD_FILE, "wb" );
  zBinFileHeaderFWrite( bf );
  binfile_write_test( bf, ival_src, lval_src, fval_src, dval_src );
  zBinFileClose( bf );

  zBinFileOpen( bf, TEST_ZBD_FILE, "rb" );
  zBinFileHeaderFRead( bf );
  ret = binfile_read_test( bf, ival_out, lval_out, fval_out, dval_out );
  zBinFileClose( bf );

  unlink( TEST_ZBD_FILE );
  return ret && binfile_check( ival_src, ival_out, lval_src, lval_out, fval_src, fval_out, dval_src, dval_out );
}

/* write the given values to a ZBD file or a buffer on memory. */
void binfile_write_values(zBinFile *bf, int ival[], long lval[], float fval[], double dval[])
{
  int i;

  for( i=0; i<N; i++ ) zBinFileIntFWrite( bf, ival[i] );
  for( i=0; i<N; i++ ) zBinFileLongFWrite( bf, lval[i] );
  for( i=0; i<N; i++ ) zBinFileFloatFWrite( bf, fval[i] );
  for( i=0; i<N; i++ ) zBinFileDoubleFWrite( bf, dval[i] );
}

/* check if the contents of a buffer on memory are the same with those of a file. */
bool binfile_mem_equal_file(zBinFile *bf, const char *filename)
{
  FILE *fp;
  byte *buf;
  long size;
  bool ret = false;

  if( !( fp = fopen( filename, "rb" ) ) ) return false;
  fseek( fp, 0, SEEK_END );
  size = ftell( fp );
  rewind( fp );
  if( size == zBinFileMemSize(bf) && ( buf = zAlloc( byte, size ) ) ){
    ret = fread( buf, 1, size, fp ) == (size_t)size && memcmp( buf, zBinFileMemBuf(bf), size ) == 0;
    zFree( buf );
  }
  fclose( fp );
  return ret;
}

bool assert_binfile_mem_IO(zBinFile *bf)
{
  int ival_src[N], ival_out[N];
  long lval_src[N], lval_out[N];
  float fval_src[N], fval_out[N];
  double dval_src[N], dval_out[N];
  zBinFile fbf;
  bool ret = true;

  if( !zBinFileOpenMem( bf ) || zBinFileMemSize(bf) != 0 ) return false;
  zBinFileHeaderFWrite( bf );
  binfile_write_test( bf, ival_src, lval_src, fval_src, dval_src );
  /* the same bytes as a file */
  zBinFileInfoSet( &fbf, bf->version, bf->_endian_type, bf->_size_int, bf->_size_long );
  zBinFileOpen( &fbf, TEST_ZBD_FILE, "wb" );
  zBinFileHeaderFWrite( &fbf );
  binfile_write_values( &fbf, ival_src, lval_src, fval_src, dval_src );
  zBinFileClose( &fbf );
  if( !binfile_mem_equal_file( bf, TEST_ZBD_FILE ) ) ret = false;
  unlink( TEST_ZBD_FILE );
  /* read after rewinding */
  zBinFileRewind( bf );
  if( !zBinFileHeaderFRead( bf ) ) ret = false;
  if( !binfile_read_test( bf, ival_out, lval_out, fval_out, dval_out ) ) ret = false;
  if( !binfile_check( ival_src, ival_out, lval_src, lval_out, fval_src, fval_out, dval_src, dval_out ) ) ret = false;
  /* read again */
  zBinFileRewind( bf );
  if( !zBinFileHeaderFRead( bf ) ) ret = false;
  if( !binfile_read_test( bf, ival_out, lval_out, fval_out, dval_out ) ) ret = false;
  /* the buffer is freed */
  if( zBinFileClose( bf ) != 0 || zBinFileMemBuf(bf) != NULL || zBinFileMemSize(bf) != 0 ) ret = false;
  if( zBinFileClose( bf ) != EOF ) ret = false;
  return ret;
}

bool assert_binfile_version(zBinFile *bf)
{
  int16_t version_src;

  version_src = bf->version;
  zBinFileOpen( bf, TEST_ZBD_FILE, "wb" );
  zBinFileHeaderFWrite( bf );
  zBinFileClose( bf );
  bf->version = 0;
  zBinFileOpen( bf, TEST_ZBD_FILE, "rb" );
  zBinFileHeaderFRead( bf );
  zBinFileClose( bf );
  unlink( TEST_ZBD_FILE );
  return bf->version == version_src;
}

#define NA 2000

bool assert_binfile_array_IO(zBinFile *bf)
{
  int ival_src[NA], ival_out[NA];
  float fval_src[NA], fval_out[NA];
  double dval_src[NA], dval_out[NA];
  int i;
  bool ret = true;

  for( i=0; i<NA; i++ ){
    ival_src[i] = zRandI( -32767, 32767 );
    fval_src[i] = zRandF( -1.0e10, 1.0e10 );
    dval_src[i] = zRandF( -1.0e10, 1.0e10 );
  }
  /* write arrays, and read them by arrays */
  zBinFileOpen( bf, TEST_ZBD_FILE, "wb" );
  zBinFileHeaderFWrite( bf );
  if( zBinFileIntArrayFWrite( bf, ival_src, NA ) != NA ||
      zBinFileFloatArrayFWrite( bf, fval_src, NA ) != NA ||
      zBinFileDoubleArrayFWrite( bf, dval_src, NA ) != NA ) ret = false;
  zBinFileClose( bf );
  zBinFileOpen( bf, TEST_ZBD_FILE, "rb" );
  zBinFileHeaderFRead( bf );
  if( zBinFileIntArrayFRead( bf, ival_out, NA ) != NA ||
      zBinFileFloatArrayFRead( bf, fval_out, NA ) != NA ||
      zBinFileDoubleArrayFRead( bf, dval_out, NA ) != NA ) ret = false;
  /* no more data */
  if( zBinFileDoubleArrayFRead( bf, dval_out, 1 ) != 0 ) ret = false;
  zBinFileClose( bf );
  for( i=0; i<NA; i++ )
    if( ival_src[i] != ival_out[i] || fval_src[i] != fval_out[i] || dval_src[i] != dval_out[i] ) ret = false;
  /* read them one by one (compatible with arrays) */
  zBinFileOpen( bf, TEST_ZBD_FILE, "rb" );
  zBinFileHeaderFRead( bf );
  for( i=0; i<NA; i++ ) if( zBinFileIntFRead( bf, &ival_out[i] ) != 1 || ival_out[i] != ival_src[i] ) ret = false;
  for( i=0; i<NA; i++ ) if( zBinFileFloatFRead( bf, &fval_out[i] ) != 1 || fval_out[i] != fval_src[i] ) ret = false;
  for( i=0; i<NA; i++ ) if( zBinFileDoubleFRead( bf, &dval_out[i] ) != 1 || dval_out[i] != dval_src[i] ) ret = false;
  zBinFileClose( bf );
  /* fewer values than requested */
  zBinFileOpen( bf, TEST_ZBD_FILE, "rb" );
  zBinFileHeaderFRead( bf );
  zBinFileIntArrayFRead( bf, ival_out, NA );
  zBinFileFloatArrayFRead( bf, fval_out, NA );
  zBinFileDoubleArrayFRead( bf, dval_out, NA / 2 );
  if( zBinFileDoubleArrayFRead( bf, dval_out, NA ) != NA / 2 ) ret = false;
  zBinFileClose( bf );
  unlink( TEST_ZBD_FILE );
  return ret;
}

bool assert_binfile_mem_array_IO(zBinFile *bf)
{
  int ival_src[NA], ival_out[NA];
  float fval_src[NA], fval_out[NA];
  double dval_src[NA], dval_out[NA];
  zBinFile fbf;
  int i;
  bool ret = true;

  for( i=0; i<NA; i++ ){
    ival_src[i] = zRandI( -32767, 32767 );
    fval_src[i] = zRandF( -1.0e10, 1.0e10 );
    dval_src[i] = zRandF( -1.0e10, 1.0e10 );
  }
  /* the buffer is expanded from the initial capacity */
  zBinFileOpenMem( bf );
  zBinFileHeaderFWrite( bf );
  if( zBinFileIntArrayFWrite( bf, ival_src, NA ) != NA ||
      zBinFileFloatArrayFWrite( bf, fval_src, NA ) != NA ||
      zBinFileDoubleArrayFWrite( bf, dval_src, NA ) != NA ) ret = false;
  /* the same bytes as a file */
  zBinFileInfoSet( &fbf, bf->version, bf->_endian_type, bf->_size_int, bf->_size_long );
  zBinFileOpen( &fbf, TEST_ZBD_FILE, "wb" );
  zBinFileHeaderFWrite( &fbf );
  zBinFileIntArrayFWrite( &fbf, ival_src, NA );
  zBinFileFloatArrayFWrite( &fbf, fval_src, NA );
  zBinFileDoubleArrayFWrite( &fbf, dval_src, NA );
  zBinFileClose( &fbf );
  if( !binfile_mem_equal_file( bf, TEST_ZBD_FILE ) ) ret = false;
  unlink( TEST_ZBD_FILE );
  /* read */
  zBinFileRewind( bf );
  zBinFileHeaderFRead( bf );
  if( zBinFileIntArrayFRead( bf, ival_out, NA ) != NA ||
      zBinFileFloatArrayFRead( bf, fval_out, NA ) != NA ) ret = false;
  /* fewer values than requested */
  if( zBinFileDoubleArrayFRead( bf, dval_out, NA / 2 ) != NA / 2 ||
      zBinFileDoubleArrayFRead( bf, dval_out + NA / 2, NA ) != NA / 2 ) ret = false;
  /* no more data */
  if( zBinFileDoubleArrayFRead( bf, dval_out, 1 ) != 0 ) ret = false;
  zBinFileClose( bf );
  for( i=0; i<NA; i++ )
    if( ival_src[i] != ival_out[i] || fval_src[i] != fval_out[i] || dval_src[i] != dval_out[i] ) ret = false;
  return ret;
}

/* a ZBD file written byte by byte: version 1, 4-byte int, 8-byte long, then an int -2, a float 1.5 and a double -0.25. */
static const uint8_t zbd_little[] = {
  'Z', 'B', 'D', ' ', 0xaa, 0xbb, 0xcc, 0xdd, 0x01, 0x00, 0x04, 0x00, 0x08, 0x00,
  0xfe, 0xff, 0xff, 0xff,
  0x00, 0x00, 0xc0, 0x3f,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xd0, 0xbf,
};
static const uint8_t zbd_big[] = {
  'Z', 'B', 'D', ' ', 0xdd, 0xcc, 0xbb, 0xaa, 0x00, 0x01, 0x00, 0x04, 0x00, 0x08,
  0xff, 0xff, 0xff, 0xfe,
  0x3f, 0xc0, 0x00, 0x00,
  0xbf, 0xd0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

bool assert_binfile_bytes(const uint8_t *bytes, size_t size, int16_t endian_type)
{
  zBinFile bf;
  FILE *fp;
  uint8_t buf[sizeof(zbd_little)];
  int ival;
  float fval;
  double dval;
  bool ret = true;

  /* read */
  fp = fopen( TEST_ZBD_FILE, "wb" );
  fwrite( bytes, 1, size, fp );
  fclose( fp );
  zBinFileOpen( &bf, TEST_ZBD_FILE, "rb" );
  if( !zBinFileHeaderFRead( &bf ) ) ret = false;
  if( bf._endian_type != endian_type || bf.version != 1 ) ret = false;
  if( zBinFileIntArrayFRead( &bf, &ival, 1 ) != 1 || ival != -2 ) ret = false;
  if( zBinFileFloatArrayFRead( &bf, &fval, 1 ) != 1 || fval != 1.5 ) ret = false;
  if( zBinFileDoubleArrayFRead( &bf, &dval, 1 ) != 1 || dval != -0.25 ) ret = false;
  zBinFileClose( &bf );
  /* write */
  ival = -2; fval = 1.5; dval = -0.25;
  zBinFileInfoSet( &bf, 1, endian_type, 4, 8 );
  zBinFileOpen( &bf, TEST_ZBD_FILE, "wb" );
  if( zBinFileHeaderFWrite( &bf ) != 14 ) ret = false;
  zBinFileIntArrayFWrite( &bf, &ival, 1 );
  zBinFileFloatArrayFWrite( &bf, &fval, 1 );
  zBinFileDoubleArrayFWrite( &bf, &dval, 1 );
  zBinFileClose( &bf );
  fp = fopen( TEST_ZBD_FILE, "rb" );
  if( fread( buf, 1, sizeof(buf), fp ) != size || memcmp( buf, bytes, size ) != 0 ) ret = false;
  fclose( fp );
  unlink( TEST_ZBD_FILE );
  return ret;
}

/* read and write a ZBD data on memory written byte by byte. */
bool assert_binfile_mem_bytes(const uint8_t *bytes, size_t size, int16_t endian_type)
{
  zBinFile bf;
  int ival = -2;
  float fval = 1.5;
  double dval = -0.25;
  bool ret = true;

  zBinFileInfoSet( &bf, 1, endian_type, 4, 8 );
  zBinFileOpenMem( &bf );
  if( zBinFileHeaderFWrite( &bf ) != 14 ) ret = false;
  zBinFileIntArrayFWrite( &bf, &ival, 1 );
  zBinFileFloatArrayFWrite( &bf, &fval, 1 );
  zBinFileDoubleArrayFWrite( &bf, &dval, 1 );
  if( zBinFileMemSize(&bf) != (int)size || memcmp( zBinFileMemBuf(&bf), bytes, size ) != 0 ) ret = false;
  ival = 0; fval = dval = 0;
  bf._endian_type = Z_ENDIAN_UNKNOWN;
  zBinFileRewind( &bf );
  if( !zBinFileHeaderFRead( &bf ) || bf._endian_type != endian_type ) ret = false;
  if( zBinFileIntFRead( &bf, &ival ) != 1 || ival != -2 ) ret = false;
  if( zBinFileFloatFRead( &bf, &fval ) != 1 || fval != 1.5 ) ret = false;
  if( zBinFileDoubleFRead( &bf, &dval ) != 1 || dval != -0.25 ) ret = false;
  zBinFileClose( &bf );
  return ret;
}

/* rewind a file. */
bool assert_binfile_rewind(void)
{
  zBinFile bf;
  int ival;
  bool ret = true;

  zBinFileInfoSetThis( &bf );
  zBinFileOpen( &bf, TEST_ZBD_FILE, "wb" );
  zBinFileHeaderFWrite( &bf );
  zBinFileIntFWrite( &bf, 7 );
  zBinFileClose( &bf );
  zBinFileOpen( &bf, TEST_ZBD_FILE, "rb" );
  if( !zBinFileHeaderFRead( &bf ) || zBinFileIntFRead( &bf, &ival ) != 1 || ival != 7 ) ret = false;
  zBinFileRewind( &bf );
  ival = 0;
  if( !zBinFileHeaderFRead( &bf ) || zBinFileIntFRead( &bf, &ival ) != 1 || ival != 7 ) ret = false;
  zBinFileClose( &bf );
  unlink( TEST_ZBD_FILE );
  return ret;
}

int main(int argc, char *argv[])
{
  zBinFile bf;

  assert_read_write_float_double();

  zAssert( zBinFileHeaderFRead + zBinFileArrayFRead/FWrite (little endian file), assert_binfile_bytes( zbd_little, sizeof(zbd_little), Z_ENDIAN_LITTLE ) );
  zAssert( zBinFileHeaderFRead + zBinFileArrayFRead/FWrite (big endian file), assert_binfile_bytes( zbd_big, sizeof(zbd_big), Z_ENDIAN_BIG ) );

  zBinFileInfoSet( &bf, 3, Z_ENDIAN_BIG, 4, 8 );
  zAssert( zBinFileHeaderFRead (version), assert_binfile_version( &bf ) );

  zBinFileInfoSetThis( &bf );
  zAssert( zBinFileArrayFRead/FWrite (default), assert_binfile_array_IO( &bf ) );
  zBinFileInfoSet( &bf, 1, Z_ENDIAN_BIG, 4, 8 );
  zAssert( zBinFileArrayFRead/FWrite (big endian: 32bit int), assert_binfile_array_IO( &bf ) );
  zBinFileInfoSet( &bf, 1, Z_ENDIAN_BIG, 2, 8 );
  zAssert( zBinFileArrayFRead/FWrite (big endian: 16bit int), assert_binfile_array_IO( &bf ) );
  zBinFileInfoSet( &bf, 1, Z_ENDIAN_LITTLE, 8, 8 );
  zAssert( zBinFileArrayFRead/FWrite (little endian: 64bit int), assert_binfile_array_IO( &bf ) );

  zBinFileInfoSetThis( &bf );
  zAssert( zBinFile (default), assert_binfile_IO( &bf ) );

  zBinFileInfoSet( &bf, 1, Z_ENDIAN_BIG, 4, 8 );
  zAssert( zBinFile (big endian: 32bit int: 64bit long), assert_binfile_IO( &bf ) );

  zBinFileInfoSet( &bf, 1, Z_ENDIAN_BIG, 2, 4 );
  zAssert( zBinFile (big endian: 16bit int: 32bit long), assert_binfile_IO( &bf ) );

  zBinFileInfoSet( &bf, 1, Z_ENDIAN_LITTLE, 4, 8 );
  zAssert( zBinFile (little endian: 32bit int: 64bit long), assert_binfile_IO( &bf ) );

  zBinFileInfoSet( &bf, 1, Z_ENDIAN_LITTLE, 2, 4 );
  zAssert( zBinFile (little endian: 16bit int: 32bit long), assert_binfile_IO( &bf ) );

  zAssert( zBinFileRewind (file), assert_binfile_rewind() );
  zAssert( zBinFileOpenMem (little endian bytes), assert_binfile_mem_bytes( zbd_little, sizeof(zbd_little), Z_ENDIAN_LITTLE ) );
  zAssert( zBinFileOpenMem (big endian bytes), assert_binfile_mem_bytes( zbd_big, sizeof(zbd_big), Z_ENDIAN_BIG ) );
  zBinFileInfoSetThis( &bf );
  zAssert( zBinFileOpenMem (default), assert_binfile_mem_IO( &bf ) );
  zBinFileInfoSet( &bf, 1, Z_ENDIAN_BIG, 2, 4 );
  zAssert( zBinFileOpenMem (big endian: 16bit int: 32bit long), assert_binfile_mem_IO( &bf ) );
  zBinFileInfoSetThis( &bf );
  zAssert( zBinFileOpenMem + zBinFileArrayFRead/FWrite (default), assert_binfile_mem_array_IO( &bf ) );
  zBinFileInfoSet( &bf, 1, Z_ENDIAN_BIG, 2, 8 );
  zAssert( zBinFileOpenMem + zBinFileArrayFRead/FWrite (big endian: 16bit int), assert_binfile_mem_array_IO( &bf ) );

  return 0;
}
