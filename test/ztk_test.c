#include <zeda/zeda.h>

void *assert_ztk_prp_eval_test(void *obj, int i, void *arg, ZTK *ztk){ return NULL; /* dummy */ }
bool assert_ztk_prp_print_test(FILE *fp, int i, const void *obj){ return true; }

bool assert_ztk_prp_cmp(const ZTKPrp *prp1, const ZTKPrp *prp2)
{
  return strcmp( prp1->str, prp2->str ) == 0 &&
         prp1->num == prp2->num &&
         prp1->_eval == prp2->_eval &&
         prp1->_fprint == prp2->_fprint ? true : false;
}

void assert_ztk_prp_set_num(void)
{
  const ZTKPrp ztk_prp[] = {
    { "prp1", 1, assert_ztk_prp_eval_test, assert_ztk_prp_print_test },
    { "prp2", -1, assert_ztk_prp_eval_test, assert_ztk_prp_print_test },
  };
  ZTKPrp *prp;
  int n;

  n = _ZTKPrpNum( ztk_prp );
  if( !( prp = ZTKPrpDup( ztk_prp, n ) ) ) return;
  zAssert( ZTKPrpDup,
    assert_ztk_prp_cmp( &ztk_prp[0], &prp[0] ) &&
    assert_ztk_prp_cmp( &ztk_prp[1], &prp[1] ) );
  ZTKPrpSetNum( prp, n, "prp1", 2 );
  ZTKPrpSetNum( prp, n, "prp2", 2 );
  zAssert( ZTKPrpSetNum (permitted case), prp[0].num == 1 );
  zAssert( ZTKPrpSetNum (unpermitted case), prp[1].num == 2 );
  free( prp );
}

/* a test object, of which a member equal to the default value is not printed out. */
typedef struct{
  double a, b, c;
  double v[2];
} ztk_test_t;

#define ZTK_TEST_DEFAULT_A 1.0
#define ZTK_TEST_DEFAULT_B 2.0
#define ZTK_TEST_DEFAULT_C 3.0
#define ZTK_TEST_DEFAULT_V 4.0

void ztk_test_init(ztk_test_t *obj)
{
  obj->a = ZTK_TEST_DEFAULT_A;
  obj->b = ZTK_TEST_DEFAULT_B;
  obj->c = ZTK_TEST_DEFAULT_C;
  obj->v[0] = obj->v[1] = ZTK_TEST_DEFAULT_V;
}

bool ztk_test_equal(const ztk_test_t *obj1, const ztk_test_t *obj2)
{
  return obj1->a == obj2->a && obj1->b == obj2->b && obj1->c == obj2->c &&
         obj1->v[0] == obj2->v[0] && obj1->v[1] == obj2->v[1];
}

void *ztk_test_a_fromZTK(void *obj, int i, void *arg, ZTK *ztk){ ((ztk_test_t*)obj)->a = ZTKDouble(ztk); return obj; }
void *ztk_test_b_fromZTK(void *obj, int i, void *arg, ZTK *ztk){ ((ztk_test_t*)obj)->b = ZTKDouble(ztk); return obj; }
void *ztk_test_c_fromZTK(void *obj, int i, void *arg, ZTK *ztk){ ((ztk_test_t*)obj)->c = ZTKDouble(ztk); return obj; }
void *ztk_test_v_fromZTK(void *obj, int i, void *arg, ZTK *ztk){ ((ztk_test_t*)obj)->v[i] = ZTKDouble(ztk); return obj; }

bool ztk_test_a_fprintZTK(FILE *fp, int i, const void *obj){
  if( ((ztk_test_t*)obj)->a == ZTK_TEST_DEFAULT_A ) return false;
  fprintf( fp, "%g\n", ((ztk_test_t*)obj)->a );
  return true;
}
bool ztk_test_b_fprintZTK(FILE *fp, int i, const void *obj){
  if( ((ztk_test_t*)obj)->b == ZTK_TEST_DEFAULT_B ) return false;
  fprintf( fp, "%g\n", ((ztk_test_t*)obj)->b );
  return true;
}
bool ztk_test_c_fprintZTK(FILE *fp, int i, const void *obj){
  if( ((ztk_test_t*)obj)->c == ZTK_TEST_DEFAULT_C ) return false;
  fprintf( fp, "%g\n", ((ztk_test_t*)obj)->c );
  return true;
}
bool ztk_test_v_fprintZTK(FILE *fp, int i, const void *obj){
  if( ((ztk_test_t*)obj)->v[i] == ZTK_TEST_DEFAULT_V ) return false;
  fprintf( fp, "%g\n", ((ztk_test_t*)obj)->v[i] );
  return true;
}

static const ZTKPrp __ztk_prp_test[] = {
  { "a", 1, ztk_test_a_fromZTK, ztk_test_a_fprintZTK },
  { "b", 1, ztk_test_b_fromZTK, ztk_test_b_fprintZTK },
  { "c", 1, ztk_test_c_fromZTK, ztk_test_c_fprintZTK },
  { "v", 2, ztk_test_v_fromZTK, ztk_test_v_fprintZTK },
};

#define ZTK_TEST_FILE "ztk_test_tmp.ztk"

/* read a whole file into a string. */
char *ztk_test_read_file(const char *filename, char *buf, size_t size)
{
  FILE *fp;
  size_t n;

  if( !( fp = fopen( filename, "rb" ) ) ) return NULL;
  n = fread( buf, 1, size-1, fp );
  buf[n] = '\0';
  fclose( fp );
  return buf;
}

/* read an object from a file. */
bool ztk_test_read_obj(const char *filename, ztk_test_t *obj)
{
  ZTK ztk;
  bool ret = false;

  ztk_test_init( obj );
  ZTKInit( &ztk );
  if( ZTKParse( &ztk, filename ) && ZTKTagRewind( &ztk ) )
    ret = _ZTKEvalKey( obj, NULL, &ztk, __ztk_prp_test ) ? true : false;
  ZTKDestroy( &ztk );
  return ret;
}

/* print out an object to a file, and check the output and the read-back object. */
bool ztk_test_print_and_read(ztk_test_t *src, const char *expected)
{
  FILE *fp;
  char buf[BUFSIZ];
  ztk_test_t dest;
  bool ret;

  if( !( fp = fopen( ZTK_TEST_FILE, "w" ) ) ) return false;
  fprintf( fp, "[test]\n" );
  ret = _ZTKPrpKeyFPrint( fp, src, __ztk_prp_test );
  fclose( fp );
  if( !ret ) return false;
  if( !ztk_test_read_file( ZTK_TEST_FILE, buf, BUFSIZ ) ) return false;
  if( strcmp( buf, expected ) != 0 ) return false;
  /* if all keys are skipped, the tag is empty and nothing is read. */
  ret = ztk_test_read_obj( ZTK_TEST_FILE, &dest );
  remove( ZTK_TEST_FILE );
  if( !ret ) ztk_test_init( &dest );
  return ztk_test_equal( src, &dest );
}

void assert_ztk_prp_key_fprint(void)
{
  ztk_test_t obj;

  ztk_test_init( &obj );
  obj.a = 5; obj.b = 6; obj.c = 7; obj.v[0] = 8; obj.v[1] = 9;
  zAssert( ZTKPrpKeyFPrint (no key skipped), ztk_test_print_and_read( &obj, "[test]\na: 5\nb: 6\nc: 7\nv: 8\nv: 9\n" ) );
  ztk_test_init( &obj );
  obj.a = 5; obj.b = 6;
  zAssert( ZTKPrpKeyFPrint (last keys skipped), ztk_test_print_and_read( &obj, "[test]\na: 5\nb: 6\n" ) );
  ztk_test_init( &obj );
  obj.a = 5; obj.c = 7; obj.v[0] = 8;
  zAssert( ZTKPrpKeyFPrint (intermediate keys skipped), ztk_test_print_and_read( &obj, "[test]\na: 5\nc: 7\nv: 8\n" ) );
  ztk_test_init( &obj );
  zAssert( ZTKPrpKeyFPrint (all keys skipped), ztk_test_print_and_read( &obj, "[test]\n" ) );
}

void assert_ztk_count_empty(void)
{
  FILE *fp;
  ZTK ztk;
  int count_tag, count_key1, count_key2;

  if( !( fp = fopen( ZTK_TEST_FILE, "w" ) ) ) return;
  fprintf( fp, "[test]\na: \nb: 1\na: 2\nc:\n" );
  fprintf( fp, "[test]\na: \nb: \n" );
  fprintf( fp, "[test]\n" );
  fprintf( fp, "[test]\nc: 3\n" );
  fclose( fp );
  ZTKInit( &ztk );
  ZTKParse( &ztk, ZTK_TEST_FILE );
  remove( ZTK_TEST_FILE );
  count_tag = ZTKCountTag( &ztk, "test" );
  ZTKTagRewind( &ztk );
  count_key1 = ZTKCountKey( &ztk, "a" );
  count_key2 = ZTKCountKey( &ztk, "c" );
  ZTKDestroy( &ztk );
  zAssert( ZTKCountTag (empty tags), count_tag == 2 );
  zAssert( ZTKCountKey (empty keys), count_key1 == 1 && count_key2 == 0 );
}

/* stdout is redirected to a file, and is not restored. */
void assert_ztk_prp_key_fprint_stdout(void)
{
  ztk_test_t obj, dest;
  char buf[BUFSIZ];
  bool result1, result2;

  ztk_test_init( &obj );
  obj.b = 6; obj.v[0] = 8;
  if( !freopen( ZTK_TEST_FILE, "w", stdout ) ) return;
  printf( "[test]\n" );
  _ZTKPrpKeyFPrint( stdout, &obj, __ztk_prp_test );
  fclose( stdout );
  result1 = ztk_test_read_file( ZTK_TEST_FILE, buf, BUFSIZ ) &&
            strcmp( buf, "[test]\nb: 6\nv: 8\n" ) == 0;
  result2 = ztk_test_read_obj( ZTK_TEST_FILE, &dest ) && ztk_test_equal( &obj, &dest );
  remove( ZTK_TEST_FILE );
  zAssert( ZTKPrpKeyFPrint (redirected stdout), result1 );
  zAssert( ZTKPrpKeyFPrint (read back from redirected stdout), result2 );
}

int main(void)
{
  assert_ztk_prp_set_num();
  assert_ztk_prp_key_fprint();
  assert_ztk_count_empty();
  assert_ztk_prp_key_fprint_stdout(); /* has to be the last one */
  return 0;
}
