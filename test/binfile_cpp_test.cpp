#include <zeda/zeda.h>
#include <type_traits>

#define N 100
#define TEST_ZBD_FILE "test_cpp.zbd"

bool write_values(zBinFile &bf, int ival[], long lval[], float fval[], double dval[])
{
  bool ret = true;

  if( bf.writeHeader() == 0 ) ret = false;
  for(int i=0; i<N; i++ ){
    if( bf.writeByte( (byte)i ) != 1 ||
        bf.writeInt( ival[i] ) != 1 ||
        bf.writeLong( lval[i] ) != 1 ||
        bf.writeFloat( fval[i] ) != 1 ||
        bf.writeDouble( dval[i] ) != 1 ) ret = false;
  }
  if( bf.writeIntArray( ival, N ) != N ||
      bf.writeFloatArray( fval, N ) != N ||
      bf.writeDoubleArray( dval, N ) != N ) ret = false;
  return ret;
}

bool read_values(zBinFile &bf, int ival[], long lval[], float fval[], double dval[])
{
  int iout[N];
  long lout;
  float fout[N];
  double dout[N];
  byte bout;
  bool ret = true;

  if( !bf.readHeader() ) ret = false;
  for(int i=0; i<N; i++ ){
    if( bf.readByte( &bout ) != 1 || bout != (byte)i ||
        bf.readInt( &iout[i] ) != 1 || iout[i] != ival[i] ||
        bf.readLong( &lout ) != 1 || lout != lval[i] ||
        bf.readFloat( &fout[i] ) != 1 || fout[i] != fval[i] ||
        bf.readDouble( &dout[i] ) != 1 || dout[i] != dval[i] ) ret = false;
  }
  if( bf.readIntArray( iout, N ) != N ||
      bf.readFloatArray( fout, N ) != N ||
      bf.readDoubleArray( dout, N ) != N ) ret = false;
  for(int i=0; i<N; i++ )
    if( iout[i] != ival[i] || fout[i] != fval[i] || dout[i] != dval[i] ) ret = false;
  /* no more data */
  if( bf.readByte( &bout ) != 0 ) ret = false;
  return ret;
}

void assert_binfile_methods(void)
{
  int ival[N];
  long lval[N];
  float fval[N];
  double dval[N];
  bool result_file = true, result_mem = true, result_same = true, result_info = true;

  for(int i=0; i<N; i++ ){
    ival[i] = zRandI( -32767, 32767 );
    lval[i] = zRandI( -32767, 32767 );
    fval[i] = zRandF( -1.0e10, 1.0e10 );
    dval[i] = zRandF( -1.0e10, 1.0e10 );
  }
  /* file */
  zBinFile fbf;
  fbf.setInfo( 1, Z_ENDIAN_BIG, 4, 8 );
  if( !fbf.open( TEST_ZBD_FILE, "wb" ) || !write_values( fbf, ival, lval, fval, dval ) ) result_file = false;
  fbf.close();
  if( !fbf.open( TEST_ZBD_FILE, "rb" ) || !read_values( fbf, ival, lval, fval, dval ) ) result_file = false;
  fbf.rewind();
  if( !read_values( fbf, ival, lval, fval, dval ) ) result_file = false;
  fbf.close();
  /* memory */
  zBinFile mbf;
  mbf.setInfo( 1, Z_ENDIAN_BIG, 4, 8 );
  if( !mbf.openMem() || !write_values( mbf, ival, lval, fval, dval ) ) result_mem = false;
  mbf.rewind();
  if( !read_values( mbf, ival, lval, fval, dval ) ) result_mem = false;
  /* the same bytes as the file */
  FILE *fp = fopen( TEST_ZBD_FILE, "rb" );
  byte *buf = zAlloc( byte, mbf.memSize() + 1 );
  if( !fp || !buf || fread( buf, 1, mbf.memSize() + 1, fp ) != (size_t)mbf.memSize() ||
      memcmp( buf, mbf.memBuf(), mbf.memSize() ) != 0 ) result_same = false;
  zFree( buf );
  if( fp ) fclose( fp );
  remove( TEST_ZBD_FILE );
  if( mbf.close() != 0 || mbf.memBuf() != NULL || mbf.memSize() != 0 ) result_mem = false;
  /* the constructor sets the information of this architecture */
  zBinFile bf;
  if( bf.version != ZBINFILE_CURRENT_VERSION || bf._endian_type != endian_check() ||
      bf._size_int != (int16_t)sizeof(int) || bf._size_long != (int16_t)sizeof(long) ) result_info = false;
  zAssert( C++::zBinFile (constructor), result_info );
  zAssert( C++::zBinFile (file), result_file );
  zAssert( C++::zBinFile (memory), result_mem );
  zAssert( C++::zBinFile (memory and file have the same bytes), result_same );
}

void assert_binfile_destructor(void)
{
  /* the buffer is freed by the destructor (check it with AddressSanitizer). */
  zBinFile *bf = new zBinFile;
  bool result = bf->openMem() && bf->writeHeader() > 0 && bf->writeDouble( 1.0 ) == 1;
  delete bf;
  zAssert( C++::zBinFile (destructor), result );
  zAssert( C++::zBinFile (copy not available),
    !std::is_copy_constructible<zBinFile>::value && !std::is_copy_assignable<zBinFile>::value );
}

int main(void)
{
  zRandInit();
  assert_binfile_methods();
  assert_binfile_destructor();
  return EXIT_SUCCESS;
}
