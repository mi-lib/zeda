#include <zeda/zeda.h>

#define assert_defs( type, size ) zAssert( type, sizeof(type) == size )

void assert_int_max(void)
{
  int int_val;
  uint uint_val;

  int_val = INT_MAX;
  uint_val = UINT_MAX;
  zAssert( INT_MAX, int_val > 0 && (uint)int_val * 2 + 1 == UINT_MAX ); /* not to overflow a signed integer */
  zAssert( UINT_MAX, uint_val + 1 == 0 );
}

#define __TEST_EXPORT

/* a struct and a union declared in advance and defined afterward */
ZDECL_STRUCT( declared_struct_t );
ZDECL_UNION( declared_union_t );

ZDEF_DECLED_STRUCT( __TEST_EXPORT, declared_struct_t ){
  declared_struct_t *next;
  int val;
};

ZDEF_DECLED_UNION( __TEST_EXPORT, declared_union_t ){
  int ival;
  double dval;
};

ZDEF_STRUCT( __TEST_EXPORT, defined_struct_t ){
  defined_struct_t *next;
  int val;
};

void assert_declared_struct(void)
{
  declared_struct_t ds1, ds2;
  declared_union_t du;
  defined_struct_t fs1, fs2;

  ds1.next = &ds2; ds2.next = NULL; ds2.val = 1;
  du.ival = 2;
  fs1.next = &fs2; fs2.next = NULL; fs2.val = 3;
  zAssert( ZDEF_DECLED_STRUCT, ds1.next->val == 1 && ds1.next->next == NULL );
  zAssert( ZDEF_DECLED_UNION, du.ival == 2 && sizeof(declared_union_t) == sizeof(double) );
  zAssert( ZDEF_STRUCT, fs1.next->val == 3 && fs1.next->next == NULL );
}

int main(void)
{
  assert_defs( int8_t, 1 );
  assert_defs( uint8_t, 1 );
  assert_defs( int16_t, 2 );
  assert_defs( uint16_t, 2 );
  assert_defs( int32_t, 4 );
  assert_defs( uint32_t, 4 );
  assert_defs( int64_t, 8 );
  assert_defs( uint64_t, 8 );
  assert_defs( byte, 1 );
  assert_defs( ubyte, 1 );
  assert_defs( word, 2 );
  assert_defs( uword, 2 );
  assert_defs( uint, sizeof(int) );
  assert_defs( ulong, sizeof(long) );

  assert_int_max();
  assert_declared_struct();

  zAssert( zBoolStr,
    strcmp( zBoolStr( true ), "true" ) == 0 &&
    strcmp( zBoolStr( false ), "false" ) == 0 );
  return EXIT_SUCCESS;
}
