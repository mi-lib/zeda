#ifndef __WINDOWS__
#include <unistd.h>
#endif /* __WINDOWS__ */

#include <zeda/zeda.h>

void assert_strchr(void)
{
  const char *str = ".,;:/abcde.,;:/abcde.,;:/abcde";

  zAssert( zStrChar (true case), strcmp( zStrChar( str, strlen(str), 'a' ), "abcde.,;:/abcde.,;:/abcde" ) == 0 );
  zAssert( zStrChar (false case1), !zStrChar( str, 5, 'a' ) );
  zAssert( zStrChar (false case2), !zStrChar( str, strlen(str), '+' ) );
  zAssert( zStrrChar (true case), strcmp( zStrrChar( str, strlen(str), 'a' ), "abcde" ) == 0 );
  zAssert( zStrrChar (false case1), !zStrrChar( str, 5, 'a' ) );
  zAssert( zStrrChar (false case2), !zStrrChar( str, strlen(str), '+' ) );
  zAssert( zStrrChar (false case3), !zStrrChar( str+6, 4, 'a' ) ); /* 'a' precedes the string */
  zAssert( zStrCharNul (true case), strcmp( zStrCharNul( str, strlen(str), 'a' ), "abcde.,;:/abcde.,;:/abcde" ) == 0 );
  zAssert( zStrCharNul (false case), !*zStrCharNul( str, strlen(str), '+' ) );
}

void assert_strmanip(void)
{
  char str1[BUFSIZ], str2[BUFSIZ], *strp;

  zStrCopy( str1, "abcdefg", BUFSIZ );
  zStrCopy( str2, str1, BUFSIZ );
  zAssert( zStrCopy, strcmp( str1, str2 ) == 0 );
  zAssert( zStrClone (null case), zStrClone( NULL ) == NULL );
  strp = zStrClone( str1 );
  zAssert( zStrClone, strcmp( strp, str2 ) == 0 );
  free( strp );

  zStrCopy( str2, "hijklmn", BUFSIZ );
  zStrCat( str1, str2, BUFSIZ );
  zAssert( zStrCat, strcmp( str1, "abcdefghijklmn" ) == 0 );
  zStrAddChar( str1, BUFSIZ, 'o' );
  zAssert( zStrAddChar, strcmp( str1, "abcdefghijklmno" ) == 0 );
  zStrInsChar( str1, BUFSIZ, 7, '*' );
  zAssert( zStrInsChar, strcmp( str1, "abcdefg*hijklmno" ) == 0 );
  zStrOvrChar( str1, BUFSIZ, 7, '-' );
  zAssert( zStrOvrChar, strcmp( str1, "abcdefg-hijklmno" ) == 0 );
  zStrDelChar( str1, 7 );
  zAssert( zStrDelChar, strcmp( str1, "abcdefghijklmno" ) == 0 );
  zStrBSChar( str1, 100 );
  zAssert( zStrBSChar, strcmp( str1, "abcdefghijklmn" ) == 0 );
  zAssert( zIsIncludedChar, zIsIncludedChar('a',str1) && !zIsIncludedChar('z',str1) );
  zStrToUpper( str1, BUFSIZ, str2 );
  zAssert( zStrToUpper, strcmp( str2, "ABCDEFGHIJKLMN" ) == 0 );
  zStrToLower( str2, BUFSIZ, str1 );
  zAssert( zStrToLower, strcmp( str1, "abcdefghijklmn" ) == 0 );
}

#define TEST_TXT "string_test.txt"
#define WS_TEST_TXT "string_ws_test.txt"
#define NUM_TEST_TXT "string_num_test.txt"

void assert_sskipdelimiter(void)
{
  char *string1 = " ,;:|(){}\t\v\f\n\ra";
  char *string2 = " ,;:|(){}\t\v\f\n\r";

  zAssert( zSSkipDelimiter (regular case), *zSSkipDelimiter( string1 ) == 'a' );
  zAssert( zSSkipDelimiter (irregular case), *zSSkipDelimiter( string2 ) == '\0' );
}

void assert_stris(void)
{
  char buf[BUFSIZ];

  zAssert( zStrIsHex,
    zStrIsHex( "0123456789abcdef" ) &&
    zStrIsHex( "0123456789ABCDEF" ) &&
    !zStrIsHex( "0 1 2 3 4 5 6 7 8 9 A B C D E F" ) &&
    !zStrIsHex( "abcdefg" ) );
  zAssert( zStrIsTag, zStrIsTag( "[tag]" ) );
  zAssert( zExtractTag, zExtractTag( "[tag]", buf ) && !strcmp( buf, "tag" ) );
}

void assert_ftoken_newline(void)
{
#ifndef __WINDOWS__
  FILE *fp;
  const char *newline_test_filename = "newline_test.txt";
  char token[BUFSIZ];
  bool result = true;

  if( !( fp = fopen( newline_test_filename, "wt" ) ) ){
    ZOPENERROR( newline_test_filename );
    return;
  }
  fputc( '\r', fp );
  fputc( '\n', fp );
  fputs( " test1", fp );
  fputc( '\r', fp );
  fputc( '\n', fp );
  fputc( '\%', fp );
  fputc( '\r', fp );
  fputc( '\n', fp );
  fputs( "test2", fp );
  fputc( '\n', fp );
  fputc( '\%', fp );
  fputc( ' ',  fp );
  fputc( '\r', fp );
  fputc( '\n', fp );
  fputs( "test3\n", fp );
  fputc( '\%', fp );
  fputc( '\n', fp );
  fputc( '\%', fp );
  fputc( ' ',  fp );
  fputc( '\n', fp );
  fputs( "test4\n", fp );
  fclose( fp );

  fp = fopen( newline_test_filename, "rt" );
  zFToken( fp, token, BUFSIZ ); if( strcmp( token, "test1" ) != 0 ) result = false;
  zFToken( fp, token, BUFSIZ ); if( strcmp( token, "test2" ) != 0 ) result = false;
  zFToken( fp, token, BUFSIZ ); if( strcmp( token, "test3" ) != 0 ) result = false;
  zFToken( fp, token, BUFSIZ ); if( strcmp( token, "test4" ) != 0 ) result = false;
  fclose( fp );
  unlink( newline_test_filename );
  zAssert( zFToken (for CR+LF), result );
#endif /* __WINDOWS__ */
}

void assert_ftoken(void)
{
  FILE *fp;
  char buf[BUFSIZ];

  fp = fopen( TEST_TXT, "r" );
  zAssert( zFSkipComment,
    zFSkipComment( fp ) && zFToken( fp, buf, BUFSIZ ) && !strcmp( buf, "string1" ) &&
    zFSkipComment( fp ) && zFToken( fp, buf, BUFSIZ ) && !strcmp( buf, "string2" ) &&
    zFSkipComment( fp ) && zFToken( fp, buf, BUFSIZ ) && !strcmp( buf, "separated string 3" ) &&
    zFSkipComment( fp ) && zFToken( fp, buf, BUFSIZ ) && !strcmp( buf, "string4" ) );
  fclose( fp );

  fp = fopen( WS_TEST_TXT, "r" );
  zAssert( zFSkipWS,
    zFSkipWS( fp ) && zFToken( fp, buf, BUFSIZ ) && !strcmp( buf, "abcde" ) &&
    zFSkipWS( fp ) && zFToken( fp, buf, BUFSIZ ) && !strcmp( buf, "fghij" ) &&
    zFSkipWS( fp ) && zFToken( fp, buf, BUFSIZ ) && !strcmp( buf, "klmno" ) &&
    zFSkipWS( fp ) && zFToken( fp, buf, BUFSIZ ) && !strcmp( buf, "p" ) );
  fclose( fp );
}

void assert_stoken(void)
{
  char string[BUFSIZ];
  char token[BUFSIZ];
  bool result[6];

  strcpy( string, "test1 test2\ttest3|\"test4 test5\";test6:\"test7 test8 " );
  result[0] = strcmp( zSToken( string, token, BUFSIZ ), "test1" ) == 0;
  result[1] = strcmp( zSToken( string, token, BUFSIZ ), "test2" ) == 0;
  result[2] = strcmp( zSToken( string, token, BUFSIZ ), "test3" ) == 0;
  result[3] = strcmp( zSToken( string, token, BUFSIZ ), "test4 test5" ) == 0;
  result[4] = strcmp( zSToken( string, token, BUFSIZ ), "test6" ) == 0;
  result[5] = strcmp( zSToken( string, token, BUFSIZ ), "test7 test8 " ) == 0;
  zAssert( zSToken, result[0] && result[1] && result[2] && result[3] && result[4] && result[5] );
  strcpy( string, "\"" );
  result[0] = !*zSToken( string, token, BUFSIZ );
  strcpy( string, "\"\"" );
  result[1] = !*zSToken( string, token, BUFSIZ );
  zAssert( zSToken (empty string case), result[0] && result[1] );
  strcpy( string, "abcdefghijklmnopqrstuvwxyz" );
  result[0] = strcmp( zSToken( string, token, 4 ), "abc" ) == 0;
  result[1] = strcmp( zSToken( string, token, 4 ), "def" ) == 0;
  result[2] = strcmp( zSToken( string, token, 4 ), "ghi" ) == 0;
  zAssert( zSToken (short buffer case), result[0] && result[1] && result[2] );
}

void assert_num_token(void)
{
  FILE *fp;
  char buf[BUFSIZ], tkn[BUFSIZ];
  int i;
  bool result;
  double answer[] = {
    1234.0,
       0.01234,
       0.1234,
      -0.1234,
       0.0,
       0.0,
       0.12,
       0.12e34,
      -0.12e34,
      -0.1e-34,
       0.12e-34,
       0.12e-34,
      -0.12e-34,
      -0.12e-34,
      -0.12e-34,
       0.0,
       0.0,
       0.0,
    1234.0,
  };

  fp = fopen( NUM_TEST_TXT, "r" );
  for( result=true, i=0; ; i++ ){
    zFNumToken( fp, tkn, BUFSIZ );
    if( !fgets( buf, BUFSIZ, fp ) ) break;
    if( atof(tkn) != answer[i] ) result = false;
    if( !zFSkipDelimiter( fp ) ) break;
  }
  zAssert( zFNumToken, result );

  rewind( fp );
  for( result=true, i=0; ; i++ ){
    if( !fgets( buf, BUFSIZ, fp ) ) break;
    zCutNL( buf );
    zSNumToken( buf, tkn, BUFSIZ );
    if( atof(tkn) != answer[i] ) result = false;
  }
  zAssert( zSNumToken, result );

  fclose( fp );
}

void assert_value_stoken(void)
{
  int ival;
  double dval;
  char buf[BUFSIZ];
  const char *string_int = "0 1 2";
  const char *string_double = "-0.1 0.2 0.3e+12";
  bool result = true;

  strcpy( buf, string_int );
  if( !zSInt( buf, &ival ) ){ result = false; } if( ival != 0 ){ result = false; }
  if( !zSInt( buf, &ival ) ){ result = false; } if( ival != 1 ){ result = false; }
  if( !zSInt( buf, &ival ) ){ result = false; } if( ival != 2 ){ result = false; }
  if(  zSInt( buf, &ival ) ){ result = false; }
  zAssert( zSInt, result );

  strcpy( buf, string_double );
  if( !zSDouble( buf, &dval ) ){ result = false; } if( dval != -0.1   ){ result = false; }
  if( !zSDouble( buf, &dval ) ){ result = false; } if( dval != 0.2    ){ result = false; }
  if( !zSDouble( buf, &dval ) ){ result = false; } if( dval != 0.3e12 ){ result = false; }
  if(  zSDouble( buf, &dval ) ){ result = false; }
  zAssert( zSDouble, result );
}

void assert_check_utf_bom(void)
{
#ifndef __WINDOWS__
#define NKF_PATH              "/usr/bin/nkf"

#define UTF_BOM_TEST_STRING           "あいうえお"
#define UTF_BOM_TEST_FILENAME_ORG     "test_ja.txt"
#define UTF_BOM_TEST_FILENAME_UTF8    "test_ja_utf8.txt"
#define UTF_BOM_TEST_FILENAME_UTF16B  "test_ja_utf16b.txt"
#define UTF_BOM_TEST_FILENAME_UTF16L  "test_ja_utf16l.txt"
  char cmd[BUFSIZ];
  FILE *fp;

  if( access( NKF_PATH, X_OK ) != 0 ){
    ZRUNWARN( "%s is not found. skipped", NKF_PATH );
    return;
  }
  /* generate test files */
  sprintf( cmd, "echo %s > %s", UTF_BOM_TEST_STRING, UTF_BOM_TEST_FILENAME_ORG );
  if( system( cmd ) );
  sprintf( cmd, "%s -w8 %s > %s", NKF_PATH, UTF_BOM_TEST_FILENAME_ORG, UTF_BOM_TEST_FILENAME_UTF8 );
  if( system( cmd ) );
  sprintf( cmd, "%s -w16B %s > %s", NKF_PATH, UTF_BOM_TEST_FILENAME_ORG, UTF_BOM_TEST_FILENAME_UTF16B );
  if( system( cmd ) );
  sprintf( cmd, "%s -w16L %s > %s", NKF_PATH, UTF_BOM_TEST_FILENAME_ORG, UTF_BOM_TEST_FILENAME_UTF16L );
  if( system( cmd ) );
  /* assert */
  fp = fopen( UTF_BOM_TEST_FILENAME_UTF8, "r" );
  zAssert( zFCheckUTFBOM (UTF-8), zFCheckUTFBOM( fp ) == ZUTF_TYPE_UTF8 );
  fclose( fp );
  fp = fopen( UTF_BOM_TEST_FILENAME_UTF16B, "r" );
  zAssert( zFCheckUTFBOM (UTF-16 big endian), zFCheckUTFBOM( fp ) == ZUTF_TYPE_UTF16BE );
  fclose( fp );
  fp = fopen( UTF_BOM_TEST_FILENAME_UTF16L, "r" );
  zAssert( zFCheckUTFBOM (UTF-16 little endian), zFCheckUTFBOM( fp ) == ZUTF_TYPE_UTF16LE );
  fclose( fp );
  fp = fopen( UTF_BOM_TEST_FILENAME_ORG, "r" );
  zAssert( zFCheckUTFBOM (unknown case), zFCheckUTFBOM( fp ) == ZUTF_TYPE_NONE );
  fclose( fp );
  /* delete test files */
  unlink( UTF_BOM_TEST_FILENAME_ORG );
  unlink( UTF_BOM_TEST_FILENAME_UTF8 );
  unlink( UTF_BOM_TEST_FILENAME_UTF16B );
  unlink( UTF_BOM_TEST_FILENAME_UTF16L );
#endif /* __WINDOWS__ */
}

bool test_getdirfilename(char *pathname, char *dir, char *file, int ret)
{
  char dirname[BUFSIZ], filename[BUFSIZ];
  int retval;

  retval = zGetDirFilename( pathname, dirname, filename, BUFSIZ );
  return strncmp( dirname, dir, BUFSIZ ) == 0 && strncmp( filename, file, BUFSIZ ) == 0 && retval == ret;
}

void assert_pathname(void)
{
  char str1[BUFSIZ], str2[BUFSIZ];

  zAssert( zGetSuffix, strcmp( zGetSuffix( "path/test.dummy.suffix" ), "suffix" ) == 0 );
  zAssert( zAddSuffix, strcmp( zAddSuffix( "path/test.dummy", "suffix", str1, BUFSIZ ), "path/test.dummy.suffix" ) == 0 &&
                       strcmp( zAddSuffix( "path/test.suffix", "suffix", str2, BUFSIZ ), "path/test.suffix" ) == 0 );
  zAssert( zReplaceSuffix, strcmp( zReplaceSuffix( str2, "sfx", str1, BUFSIZ ), "path/test.sfx" ) == 0 );
  { /* short buffers (the destination must not be modified) */
    char buf[12];
    bool result = true;
    memset( buf, 'x', sizeof(buf) );
    if( zAddSuffix( "abc", "suffix", buf, 10 ) || buf[0] != 'x' ) result = false;
    if( zAddSuffix( "abc.suffix", "suffix", buf, 10 ) || buf[0] != 'x' ) result = false;
    if( !zAddSuffix( "abc", "suffix", buf, 11 ) || strcmp( buf, "abc.suffix" ) != 0 || buf[11] != 'x' ) result = false;
    memset( buf, 'x', sizeof(buf) );
    if( !zAddSuffix( "abc.suffix", "suffix", buf, 11 ) || strcmp( buf, "abc.suffix" ) != 0 || buf[11] != 'x' ) result = false;
    zAssert( zAddSuffix (short buffer), result );
    result = true;
    memset( buf, 'x', sizeof(buf) );
    if( zReplaceSuffix( "abc.d", "suffix", buf, 10 ) || buf[0] != 'x' ) result = false;
    if( !zReplaceSuffix( "abcdefg.d", "sfx", buf, 12 ) || strcmp( buf, "abcdefg.sfx" ) != 0 ) result = false;
    memset( buf, 'x', sizeof(buf) );
    if( !zReplaceSuffix( "abc", "suffix", buf, 11 ) || strcmp( buf, "abc.suffix" ) != 0 || buf[11] != 'x' ) result = false;
    zAssert( zReplaceSuffix (short buffer), result );
  }
  { /* zAppendSuffix */
    char buf[12];
    bool result = true;
    if( !zAppendSuffix( "a", "r", buf, sizeof(buf) ) || strcmp( buf, "a.r" ) != 0 ) result = false;
    if( !zAppendSuffix( "a.r", "r", buf, sizeof(buf) ) || strcmp( buf, "a.r.r" ) != 0 ) result = false;
    if( !zAppendSuffix( "a.b", "r", buf, sizeof(buf) ) || strcmp( buf, "a.b.r" ) != 0 ) result = false;
    zAssert( zAppendSuffix, result );
    result = true;
    memset( buf, 'x', sizeof(buf) );
    if( !zAppendSuffix( "abc.r", "zvs", buf, 10 ) || strcmp( buf, "abc.r.zvs" ) != 0 || buf[10] != 'x' ) result = false;
    memset( buf, 'x', sizeof(buf) );
    if( zAppendSuffix( "abc.r", "zvs", buf, 9 ) || buf[0] != 'x' ) result = false;
    zAssert( zAppendSuffix (short buffer), result );
    strcpy( buf, "a.r" );
    zAssert( zAppendSuffix (same buffer), zAppendSuffix( buf, "r", buf, sizeof(buf) ) && strcmp( buf, "a.r.r" ) == 0 );
  }
  strcpy( str1, "path/test" );
  zAssert( zAddSuffix (same buffer), strcmp( zAddSuffix( str1, "suffix", str1, BUFSIZ ), "path/test.suffix" ) == 0 );
  zAssert( zReplaceSuffix (same buffer), strcmp( zReplaceSuffix( str1, "sfx", str1, BUFSIZ ), "path/test.sfx" ) == 0 );

  zGetBasename( "C:\\user\\foo\\baa.d\\woo\\yeah.sfx", str1, BUFSIZ );
  zGetBasename( "C:\\user\\foo\\baa.d\\woo\\yeah", str2, BUFSIZ );
  zAssert( zGetBasename, strcmp( str1, "yeah" ) == 0 && strcmp( str2, "yeah" ) == 0 );
  zAssert( zGetBasename (slash delimiter), strcmp( zGetBasename( "/home/user/dummy.suf", str1, BUFSIZ ), "dummy" ) == 0 );
  zAssert( zGetBasename (double suffix), strcmp( zGetBasename( "dir/a.r.zvs", str1, BUFSIZ ), "a.r" ) == 0 );
  zAssert( zGetBasename (no directory), strcmp( zGetBasename( "foo", str1, BUFSIZ ), "foo" ) == 0 );
  { /* short buffers */
    char buf[8];
    bool result = true;
    memset( buf, 'x', sizeof(buf) );
    if( !zGetBasename( "dir/abcd.efghij", buf, 5 ) || strcmp( buf, "abcd" ) != 0 || buf[5] != 'x' ) result = false;
    memset( buf, 'x', sizeof(buf) );
    if( zGetBasename( "dir/abcde.f", buf, 5 ) || buf[0] != 'x' ) result = false;
    zAssert( zGetBasename (short buffer), result );
  }
  zStrCopy( str1, "C:\\user\\foo\\baa.d\\woo\\yeah.sfx", BUFSIZ );
  zGetBasenameDRC( str1 );
  zStrCopy( str2, "foo", BUFSIZ );
  zGetBasenameDRC( str2 );
  zAssert( zGetBasenameDRC, strcmp( str1, "yeah" ) == 0 && strcmp( str2, "foo" ) == 0 );
  zStrCopy( str1, "foo.sfx", BUFSIZ );
  zGetBasenameDRC( str1 );
  zStrCopy( str2, "dir/a.r.zvs", BUFSIZ );
  zGetBasenameDRC( str2 );
  zAssert( zGetBasenameDRC (suffix only), strcmp( str1, "foo" ) == 0 && strcmp( str2, "a.r" ) == 0 );
  zAssert( zGetDirFilename,
    test_getdirfilename( "C:\\abcde\\fghij\\klmno\\pqr.stu", "C:\\abcde\\fghij\\klmno\\", "pqr.stu", 3 ) &&
    test_getdirfilename( "/usr/local/src/", "/usr/local/src/", "", 2 ) &&
    test_getdirfilename( "/etc/passwd", "/etc/", "passwd", 3 ) &&
    test_getdirfilename( "/root", "/", "root", 3 ) &&
    test_getdirfilename( "vmlinuz-5.4.0-100-generic", "", "vmlinuz-5.4.0-100-generic", 1 ) &&
    test_getdirfilename( "", "", "", 0 ) );
  zStrCopy( str1, "path/test.dummy.suffix", BUFSIZ );
  zCutSuffix( str1 );
  zAssert( zCutSuffix, strcmp( str1, "path/test.dummy" ) == 0 );
}

/* compare a string search function with strstr() for random strings of a small alphabet. */
/* generate a random string of a small alphabet including non-ASCII charactors. */
void strsearch_random_str(char *str, int len)
{
  const char alphabet[] = { 'a', 'b', (char)0xe3, (char)0x81 };
  int i;

  for( i=0; i<len; i++ ) str[i] = alphabet[zRandI( 0, sizeof(alphabet)-1 )];
  str[len] = '\0';
}

/* compare a string search function with strstr() for random strings. */
bool check_strsearch_random(char *(* search)(char*,char*))
{
  char text[32], pat[8];
  int k;

  for( k=0; k<10000; k++ ){
    strsearch_random_str( text, zRandI( 0, sizeof(text)-1 ) );
    strsearch_random_str( pat, zRandI( 0, sizeof(pat)-1 ) );
    if( search( text, pat ) != strstr( text, pat ) ) return false;
  }
  return true;
}

/* compare zStrSearchBMH() with zStrSearchKMP() for random strings. */
bool check_strsearch_bm_kmp(void)
{
  char text[64], pat[8];
  int k;

  for( k=0; k<10000; k++ ){
    strsearch_random_str( text, zRandI( 0, sizeof(text)-1 ) );
    strsearch_random_str( pat, zRandI( 0, sizeof(pat)-1 ) );
    if( zStrSearchBMH( text, pat ) != zStrSearchKMP( text, pat ) ) return false;
  }
  return true;
}

void assert_strsearch(void)
{
  char *str = "abcdefgabcdefeabcedfg";
  char *rep = "aabaabaaab";

  zAssert( zStrSearchKMP,
    zStrSearchKMP( str, "def" ) == &str[3] &&
    zStrSearchKMP( str, "defe" ) == &str[10] &&
    zStrSearchKMP( str, "gabd" ) == NULL );
  zAssert( zStrSearchKMP (special cases),
    zStrSearchKMP( rep, "aabaaab" ) == &rep[3] &&
    zStrSearchKMP( "abababc", "ababc" ) != NULL &&
    zStrSearchKMP( "abc", "abcd" ) == NULL &&
    zStrSearchKMP( "", "a" ) == NULL &&
    zStrSearchKMP( str, "" ) == str );
  zAssert( zStrSearchKMP (random), check_strsearch_random( zStrSearchKMP ) );
  zAssert( zStrSearchBMH,
    zStrSearchBMH( str, "def" ) == &str[3] &&
    zStrSearchBMH( str, "defe" ) == &str[10] &&
    zStrSearchBMH( str, "gabd" ) == NULL );
  zAssert( zStrSearchBMH (special cases),
    zStrSearchBMH( rep, "aabaaab" ) == &rep[3] &&
    zStrSearchBMH( "abababc", "ababc" ) != NULL &&
    zStrSearchBMH( "abc", "abcd" ) == NULL &&
    zStrSearchBMH( "", "a" ) == NULL &&
    zStrSearchBMH( str, "" ) == str );
  zAssert( zStrSearchBMH (random), check_strsearch_random( zStrSearchBMH ) );
  { /* patterns longer than 255 charactors (shifts are clamped) */
    char text[1001], pat1[301], pat2[301];
    /* text: 'a' x 1000 except text[600] = text[700] = 'b' */
    memset( text, 'a', 1000 ); text[1000] = '\0';
    text[600] = text[700] = 'b';
    /* pat1: 'a' x 300, pat2: 'a' x 299 + 'b' */
    memset( pat1, 'a', 300 ); pat1[300] = '\0';
    strcpy( pat2, pat1 ); pat2[299] = 'b';
    zAssert( zStrSearchBMH (long pattern),
      zStrSearchBMH( text, pat1 ) == &text[0] &&
      zStrSearchBMH( text+601, pat1 ) == NULL &&
      zStrSearchBMH( text, pat2 ) == &text[301] &&
      zStrSearchBMH( text+302, pat2 ) == NULL &&
      zStrSearchKMP( text, pat2 ) == &text[301] &&
      zStrSearchKMP( text+302, pat2 ) == NULL );
  }
  zAssert( zStrSearchBMH (compared with zStrSearchKMP), check_strsearch_bm_kmp() );
}

int main(void)
{
  assert_strchr();
  assert_strmanip();
  assert_sskipdelimiter();
  assert_stris();
  assert_ftoken();
  assert_ftoken_newline();
  assert_stoken();
  assert_num_token();
  assert_value_stoken();
  assert_check_utf_bom();
  assert_pathname();
  assert_strsearch();
  return EXIT_SUCCESS;
}
